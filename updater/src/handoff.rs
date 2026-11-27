//! Consume only the fixed P0.1 handoff under the installation's exclusive lease.
use super::*;
use sha2::{Digest, Sha256};

#[derive(Deserialize, PartialEq, Eq)]
#[serde(rename_all = "kebab-case")]
enum Intent {
    Deferred,
    RestartNow,
}
#[derive(Deserialize, PartialEq, Eq)]
#[serde(rename_all = "camelCase", deny_unknown_fields)]
pub(crate) struct Ready {
    schema_version: u32,
    product: String,
    channel: String,
    release_id: String,
    version: String,
    sequence: u64,
    manifest_sha256: String,
    intent: Intent,
}
fn bounded(path: &Path, limit: u64) -> Result<Vec<u8>> {
    use std::io::Read;
    ensure!(regular(path)?, "signed update file missing");
    let mut bytes = Vec::new();
    File::open(path)?.take(limit + 1).read_to_end(&mut bytes)?;
    ensure!(
        bytes.len() as u64 <= limit,
        "update metadata exceeds size limit"
    );
    Ok(bytes)
}

impl Updater {
    pub(crate) fn ready(&self) -> Result<Option<Ready>> {
        let path = self.path("state/staged-ready.json")?;
        if !path.try_exists()? {
            return Ok(None);
        }
        let ready: Ready = serde_json::from_slice(&bounded(&path, 4096)?)?;
        ensure!(
            ready.schema_version == 1
                && ready.product == self.config.product
                && ready.channel == self.config.channel
                && release_id_ok(&ready.release_id)
                && ready.sequence > 0
                && ready.manifest_sha256.len() == 64
                && ready
                    .manifest_sha256
                    .bytes()
                    .all(|c| c.is_ascii_digit() || (b'a'..=b'f').contains(&c)),
            "invalid update handoff"
        );
        Ok(Some(ready))
    }
    pub(crate) fn ready_is_new(&self, snapshot: &State) -> bool {
        self.ready().ok().flatten().is_some_and(|m| {
            m.sequence > snapshot.highest_sequence
                && m.release_id != snapshot.active.id
                && !snapshot.rejected.contains(&m.release_id)
        })
    }

    fn materialize(
        &self,
        manifest: &Manifest,
        envelope: &[u8],
        current: &Release,
        progress: Option<&progress::ProgressWindow>,
    ) -> Result<()> {
        let release_dir = self.path(&format!("versions/{}", manifest.release_id))?;
        let inventory_path = self.path(&format!("manifests/{}.json", manifest.release_id))?;
        if inventory_path.try_exists()? {
            ensure!(
                bounded(&inventory_path, MAX_FEED)? == envelope,
                "release id already bound"
            );
        } else {
            ensure!(!release_dir.try_exists()?, "untracked candidate directory");
            atomic(&inventory_path, envelope)?;
        }
        let active = self.release_manifest(current, false)?;
        let old: std::collections::HashMap<_, _> =
            active.files.iter().map(|f| (f.path.as_str(), f)).collect();
        let mut missing = Vec::new();
        let mut remaining = 0u64;
        for f in &manifest.files {
            let target = self.version_file(&manifest.release_id, &f.path)?;
            if target.try_exists()? {
                ensure!(matches(&target, f)?, "candidate contains modified file");
            } else {
                missing.push((f, target));
                remaining = remaining.checked_add(f.size).context("size overflow")?;
            }
        }
        ensure!(
            fs2::available_space(&self.root)? >= remaining.saturating_add(64 * 1024 * 1024),
            "insufficient disk space for safe update"
        );
        let tmp = self.path("state/materialize.tmp")?;
        let count = missing.len().max(1);
        let mut last = 0;
        for (index, (f, target)) in missing.into_iter().enumerate() {
            let cached = self.path(&format!("state/downloads/{}.blob", f.sha256))?;
            let source = if matches(&cached, f)? {
                cached
            } else {
                let old_entry = old
                    .get(f.path.as_str())
                    .context("missing downloaded file")?;
                ensure!(
                    old_entry.sha256 == f.sha256 && old_entry.size == f.size,
                    "missing downloaded file"
                );
                self.version_file(&current.id, &f.path)?
            };
            if tmp.try_exists()? {
                ensure!(regular(&tmp)?, "invalid temporary file");
            }
            fs::copy(source, &tmp)?;
            ensure!(matches(&tmp, f)?, "candidate file hash mismatch");
            OpenOptions::new().write(true).open(&tmp)?.sync_all()?;
            fs::create_dir_all(target.parent().unwrap())?;
            durable_replace(&tmp, &target)?;
            let percent = (60 * (index + 1) / count) as u32;
            if percent != last {
                if let Some(ui) = progress {
                    ui.report(percent, "正在准备新版文件");
                }
                last = percent;
            }
        }
        Ok(())
    }

    pub(crate) fn activate_ready(
        &self,
        state: &mut State,
        ready: Ready,
        progress: Option<&progress::ProgressWindow>,
    ) -> Result<()> {
        self.activate_ready_with(state, ready, progress, source::confirm_current)
    }
    fn activate_ready_with(
        &self,
        state: &mut State,
        ready: Ready,
        progress: Option<&progress::ProgressWindow>,
        mut current: impl FnMut(&Config, &str, &str) -> Result<bool>,
    ) -> Result<()> {
        ensure!(
            ready.sequence > state.highest_sequence
                && ready.release_id != state.active.id
                && !state
                    .previous
                    .as_ref()
                    .is_some_and(|v| v.id == ready.release_id)
                && !state.rejected.contains(&ready.release_id),
            "candidate is stale or reused"
        );
        let staging = format!("state/staging/{}", ready.release_id);
        let envelope = bounded(&self.path(&format!("{staging}/manifest.json"))?, MAX_FEED)?;
        ensure!(
            format!("{:x}", Sha256::digest(&envelope)) == ready.manifest_sha256,
            "candidate manifest changed"
        );
        let manifest = verify(&envelope, &self.config, true)?;
        let receipt = verify_receipt(
            &bounded(&self.path(&format!("{staging}/receipt.json"))?, MAX_FEED)?,
            &self.config,
        )?;
        ensure!(
            manifest.schema == 2
                && manifest.release_id == ready.release_id
                && manifest.version == ready.version
                && manifest.sequence == ready.sequence
                && receipt.release_id == manifest.release_id
                && receipt.channel == manifest.channel
                && receipt.version == manifest.version
                && receipt.sequence == manifest.sequence
                && receipt.product == manifest.product
                && receipt.platform == manifest.platform
                && receipt.source_commit == manifest.source_commit
                && receipt.manifest_sha256 == ready.manifest_sha256,
            "signed release and handoff identities differ"
        );
        let bootstrap = self.path("税参谋2.0.exe")?;
        if !regular(&bootstrap)? || hash(&bootstrap)? != receipt.bootstrap_sha256 {
            state.notice = "full installer required: launcher changed".into();
            self.save(state)?;
            bail!("new release requires full installer");
        }
        let confirm = |check: Result<bool>, state: &mut State| -> Result<()> {
            match check {
                Ok(true) => Ok(()),
                Ok(false) => {
                    state.rejected.push(ready.release_id.clone());
                    state.notice = "release withdrawn; previous version retained".into();
                    self.save(state)?;
                    bail!("candidate is no longer published")
                }
                Err(_) => {
                    state.notice = "cannot confirm release; previous version retained".into();
                    self.save(state)?;
                    bail!("cannot confirm current release")
                }
            }
        };
        if let Some(ui) = progress {
            ui.report(0, "正在确认新版仍可安装");
        }
        confirm(
            current(&self.config, &ready.release_id, &ready.manifest_sha256),
            state,
        )?;
        self.materialize(&manifest, &envelope, &state.active, progress)?;
        let release = Release::from(&manifest);
        self.verify_release_progress(&release, true, |num| {
            if let Some(ui) = progress {
                ui.report(60 + num / 4, "正在核对新版文件");
            }
        })?;
        if let Some(ui) = progress {
            ui.report(82, "正在确认发布状态");
        }
        confirm(
            current(&self.config, &ready.release_id, &ready.manifest_sha256),
            state,
        )?;
        ensure!(
            self.ready()?.as_ref() == Some(&ready),
            "download request changed"
        );
        // Journal before executing any byte from the newly materialized version.
        state.pending = Some(release.clone());
        self.save(state)?;
        if let Some(ui) = progress {
            ui.report(86, "正在验证新版能否启动");
        }
        if let Err(e) = self.health(&release) {
            state.pending = None;
            state.rejected.push(release.id);
            state.notice = "startup verification failed; previous version retained".into();
            self.save(state)?;
            return Err(e);
        }
        state.pending = None;
        // If confirmation became unavailable during the probe, retain a retryable
        // candidate. Never publish a pointer on withdrawal, offline, or a new handoff.
        confirm(
            current(&self.config, &ready.release_id, &ready.manifest_sha256),
            state,
        )?;
        if self.ready()?.as_ref() != Some(&ready) {
            state.notice = "download request changed; previous version retained".into();
            self.save(state)?;
            bail!("download request changed");
        }
        state.previous = Some(state.active.clone());
        state.active = release;
        state.highest_sequence = ready.sequence;
        state.staged = None;
        state.notice = "updated".into();
        if let Some(ui) = progress {
            ui.report(95, "正在切换到新版");
        }
        self.save(state)?;
        self.refresh_install_registration();
        if let Some(ui) = progress {
            ui.report(100, "升级完成，准备启动");
        }
        Ok(())
    }
}
