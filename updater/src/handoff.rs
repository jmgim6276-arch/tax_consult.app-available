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
impl Ready {
    pub(crate) fn matches(&self, id: &str, sequence: u64, digest: &str) -> bool {
        self.release_id == id && self.sequence == sequence && self.manifest_sha256 == digest
    }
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
        let old_root = self.path(&format!("versions/{}", current.id))?;
        fs::create_dir_all(&release_dir)?;
        // Scan every directory for reparse points before using signed relative paths.
        let original = inventory::Tree::scan(old_root.clone())?;
        let existing = inventory::Tree::scan(release_dir.clone())?;
        existing.unlisted(manifest)?;
        let cache = self.path("state/downloads")?;
        let blobs: HashSet<_> = if cache.is_dir() {
            fs::read_dir(&cache)?
                .filter_map(|e| e.ok())
                .filter_map(|e| {
                    let name = e.file_name().into_string().ok()?;
                    Some(name.strip_suffix(".blob")?.to_owned())
                })
                .collect()
        } else {
            HashSet::new()
        };
        let estimated: u64 = manifest
            .files
            .iter()
            .filter(|f| {
                !existing.contains(&f.path)
                    && (blobs.contains(&f.sha256)
                        || !inventory::immutable(&f.path)
                        || !original.readonly_size(f))
            })
            .map(|f| f.size)
            .sum();
        ensure!(
            fs2::available_space(&release_dir)? >= estimated.saturating_add(64 << 20),
            "insufficient disk space for safe update"
        );
        let tmp = self.path("state/materialize.tmp")?;
        if tmp.try_exists()? {
            ensure!(regular(&tmp)?, "invalid temporary file");
            fs::remove_file(&tmp)?;
        }
        let mut dirs = HashSet::new();
        let mut last = 0;
        for (idx, f) in manifest.files.iter().enumerate() {
            let target = release_dir.join(&f.path);
            let parent = target.parent().context("invalid target parent")?;
            if dirs.insert(parent.to_path_buf()) {
                fs::create_dir_all(parent)?;
            }
            let cached = cache.join(format!("{}.blob", f.sha256));
            let mut present = existing.contains(&f.path);
            if present && !matches(&target, f)? {
                // A stopped or tampered candidate must not poison retries. Preserve
                // customer edits under the same bounded quarantine without replacing them.
                let retained = self.path(&format!(
                    "state/retained-files/{}/{}",
                    manifest.release_id, f.path
                ))?;
                ensure!(
                    !retained.try_exists()?,
                    "changed candidate already retained"
                );
                fs::create_dir_all(retained.parent().context("invalid quarantine path")?)?;
                fs::rename(&target, &retained)?;
                present = false;
            }
            if !present {
                let same = old
                    .get(f.path.as_str())
                    .is_some_and(|a| a.sha256 == f.sha256 && a.size == f.size);
                let src = old_root.join(&f.path);
                let linked = same
                    && !blobs.contains(&f.sha256)
                    && inventory::immutable(&f.path)
                    && original.readonly_size(f)
                    && fs::hard_link(&src, &target).is_ok();
                if !linked {
                    let source = if regular(&cached)? {
                        cached
                    } else {
                        ensure!(same, "missing downloaded file");
                        src
                    };
                    inventory::materialize_copy(&source, &tmp, &target, f)?;
                }
            }
            let percent = (60 * (idx + 1) / manifest.files.len().max(1)) as u32;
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
        self.activate_confirmed(state, ready, progress, false)
    }
    pub(crate) fn activate_confirmed(
        &self,
        state: &mut State,
        ready: Ready,
        progress: Option<&progress::ProgressWindow>,
        automatic: bool,
    ) -> Result<()> {
        let mut channel = source::Confirmation::new(&self.config)?;
        self.activate_ready_with(state, ready, progress, |cfg, id, sha| {
            channel.confirm(cfg, id, sha, automatic)
        })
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
        let tree = inventory::Tree::scan(self.path(&format!("versions/{}", release.id))?)?;
        ensure!(
            manifest
                .files
                .iter()
                .filter(|f| inventory::immutable(&f.path))
                .all(|f| tree.readonly_size(f)),
            "candidate protection changed"
        );
        if let Err(e) = tree.verify(&manifest) {
            let _ = fs::remove_file(self.path("state/v2-index.json")?);
            return Err(e);
        }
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
        if let Err(e) = self.check_health(
            &release,
            release
                .version
                .strip_prefix("2.0.0.")
                .and_then(|n| n.parse::<u32>().ok())
                .is_some_and(|n| n >= 1210),
        ) {
            state.pending = None;
            // A locked runtime or transient quarantined file may recover. The launch
            // retry budget handles this failure and an explicit manual check remains available.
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
        let retired = state.previous.replace(state.active.clone());
        state.active = release;
        state.highest_sequence = ready.sequence;
        state.staged = None;
        state.notice = "updated".into();
        if let Some(ui) = progress {
            ui.report(95, "正在切换到新版");
        }
        if let Some(retired) = retired {
            let _ = self.schedule_retirement(&retired);
        }
        self.save(state)?;
        // Saving the release pointer is the commit point. A missing or stale advisory
        // index always falls back to hashes. Cleanup never undoes a committed switch.
        let _ = tree.save(self, &ready.release_id, ready.manifest_sha256.clone());
        self.refresh_install_registration();
        if let Some(ui) = progress {
            ui.report(100, "升级完成，准备启动");
        }
        Ok(())
    }
}
