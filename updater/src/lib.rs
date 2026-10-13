pub mod manifest;
mod source;
use anyhow::{bail, ensure, Context, Result};
use fs2::FileExt;
use manifest::*;
use serde::{Deserialize, Serialize};
use source::Source;
use std::{
    fs::{self, File, OpenOptions},
    io::Write,
    path::{Path, PathBuf},
    process::Command,
    time::{Duration, Instant},
};
use wait_timeout::ChildExt;

#[derive(Serialize, Deserialize, Clone, Debug, PartialEq)]
#[serde(deny_unknown_fields)]
pub struct Release {
    pub id: String,
    pub version: String,
    pub sequence: u64,
}
impl From<&Manifest> for Release {
    fn from(m: &Manifest) -> Self {
        Self {
            id: m.release_id.clone(),
            version: m.version.clone(),
            sequence: m.sequence,
        }
    }
}
#[derive(Serialize, Deserialize, Clone, Debug)]
#[serde(deny_unknown_fields)]
pub struct State {
    pub active: Release,
    pub previous: Option<Release>,
    pub staged: Option<Release>,
    pub pending: Option<Release>,
    pub highest_sequence: u64,
    pub rejected: Vec<String>,
    pub notice: String,
}
pub fn atomic(path: &Path, data: &[u8]) -> Result<()> {
    let temporary = path.with_extension("tmp");
    if let Some(parent) = path.parent() {
        fs::create_dir_all(parent)?;
    }
    if temporary.exists() {
        let _ = regular(&temporary)?;
    }
    let mut file = File::create(&temporary)?;
    file.write_all(data)?;
    file.sync_all()?;
    drop(file);
    #[cfg(windows)]
    {
        use std::os::windows::ffi::OsStrExt;
        use windows_sys::Win32::Storage::FileSystem::{
            MoveFileExW, MOVEFILE_REPLACE_EXISTING, MOVEFILE_WRITE_THROUGH,
        };
        let from: Vec<u16> = temporary.as_os_str().encode_wide().chain(Some(0)).collect();
        let to: Vec<u16> = path.as_os_str().encode_wide().chain(Some(0)).collect();
        if unsafe {
            MoveFileExW(
                from.as_ptr(),
                to.as_ptr(),
                MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH,
            )
        } == 0
        {
            return Err(std::io::Error::last_os_error().into());
        }
    }
    #[cfg(not(windows))]
    fs::rename(temporary, path)?;
    Ok(())
}
pub struct Updater {
    pub root: PathBuf,
    pub config: Config,
}
impl Updater {
    pub fn open(root: &Path) -> Result<Self> {
        let root = root.canonicalize()?;
        let config: Config =
            serde_json::from_slice(&fs::read(ensure_no_links(&root, "update-config.json")?)?)?;
        // Production binaries refuse local/plain HTTP even before downloading.
        let _ = Source::new(&root, &config.feed)?;
        Ok(Self { root, config })
    }
    pub fn path(&self, relative: &str) -> Result<PathBuf> {
        ensure_no_links(&self.root, relative)
    }
    pub fn lock(&self, name: &str, shared: bool) -> Result<File> {
        let path = self.path(&format!("state/{name}.lock"))?;
        fs::create_dir_all(path.parent().unwrap())?;
        let file = OpenOptions::new()
            .read(true)
            .write(true)
            .create(true)
            .truncate(false)
            .open(path)?;
        if shared {
            FileExt::try_lock_shared(&file)
        } else {
            FileExt::try_lock_exclusive(&file)
        }
        .context("application or another update is running")?;
        Ok(file)
    }
    pub fn state(&self) -> Result<State> {
        let state: State = serde_json::from_slice(&fs::read(self.path("state/current.json")?)?)?;
        for r in [&state.active]
            .into_iter()
            .chain(state.previous.iter())
            .chain(state.staged.iter())
            .chain(state.pending.iter())
        {
            ensure!(
                !r.id.is_empty()
                    && r.id.len() <= 48
                    && r.id
                        .bytes()
                        .all(|c| c.is_ascii_alphanumeric() || c == b'-' || c == b'_'),
                "invalid state release id"
            );
        }
        ensure!(
            state.highest_sequence >= state.active.sequence,
            "invalid sequence state"
        );
        Ok(state)
    }
    pub fn save(&self, state: &State) -> Result<()> {
        atomic(
            &self.path("state/current.json")?,
            &serde_json::to_vec_pretty(state)?,
        )
    }
    fn release_manifest(&self, release: &Release, expiry: bool) -> Result<Manifest> {
        let m = verify(
            &fs::read(self.path(&format!("manifests/{}.json", release.id))?)?,
            &self.config,
            expiry,
        )?;
        ensure!(
            Release::from(&m) == *release,
            "installed manifest/state mismatch"
        );
        Ok(m)
    }
    fn verify_release(&self, release: &Release, expiry: bool) -> Result<()> {
        let m = self.release_manifest(release, expiry)?;
        for asset in &m.files {
            ensure!(
                matches(
                    &self.path(&format!("versions/{}/{}", release.id, asset.path))?,
                    asset
                )?,
                "installed file verification failed: {}",
                asset.path
            );
        }
        Ok(())
    }
    pub fn stage(&self) -> Result<&'static str> {
        let _operation = self.lock("operation", false)?;
        let mut state = self.state()?;
        ensure!(
            state.pending.is_none(),
            "interrupted activation must recover before staging"
        );
        let source = Source::new(&self.root, &self.config.feed)?;
        let bytes = source.manifest()?;
        let m = verify(&bytes, &self.config, true)?;
        if m.sequence <= state.highest_sequence {
            if state
                .staged
                .as_ref()
                .is_some_and(|s| *s == Release::from(&m))
            {
                return Ok("staged");
            }
            ensure!(
                m.sequence == state.active.sequence && m.release_id == state.active.id,
                "stale or rejected release"
            );
            return Ok("current");
        }
        ensure!(
            !state.rejected.contains(&m.release_id)
                && m.release_id != state.active.id
                && !state
                    .previous
                    .as_ref()
                    .is_some_and(|r| r.id == m.release_id),
            "release id cannot be reused"
        );
        let old = self.release_manifest(&state.active, false)?;
        let inventory_path = self.path(&format!("manifests/{}.json", m.release_id))?;
        if inventory_path.exists() {
            ensure!(
                fs::read(&inventory_path)? == bytes,
                "release id already used by another manifest"
            );
        } else {
            ensure!(
                !self.path(&format!("versions/{}", m.release_id))?.exists(),
                "untracked version directory"
            );
            atomic(&inventory_path, &bytes)?;
        }
        let downloads = self.path("downloads")?;
        let required = m.files.iter().map(|f| f.size).sum::<u64>();
        ensure!(
            fs2::available_space(&self.root)?
                > required.saturating_mul(2).saturating_add(64 * 1024 * 1024),
            "insufficient disk space for safe update"
        );
        let mut reused = 0;
        let mut fetched = 0;
        for (index, asset) in m.files.iter().enumerate() {
            let target = self.path(&format!("versions/{}/{}", m.release_id, asset.path))?;
            if matches(&target, asset)? {
                continue;
            }
            fs::create_dir_all(target.parent().unwrap())?;
            let old_file = self.path(&format!("versions/{}/{}", state.active.id, asset.path))?;
            let copy_from =
                if old.files.iter().any(|f| {
                    f.path == asset.path && f.sha256 == asset.sha256 && f.size == asset.size
                }) && matches(&old_file, asset)?
                {
                    reused += 1;
                    old_file
                } else {
                    let mut attempt = 0;
                    let file = loop {
                        match source.fetch(&downloads, asset) {
                            Ok(file) => break file,
                            Err(error) => {
                                attempt += 1;
                                if attempt >= 3 {
                                    return Err(error);
                                }
                                std::thread::sleep(Duration::from_millis(500 * attempt));
                            }
                        }
                    };
                    fetched += 1;
                    file
                };
            fs::copy(copy_from, &target)?;
            // FlushFileBuffers requires a writable handle on Windows.
            OpenOptions::new()
                .write(true)
                .open(&target)?
                .sync_all()
                .context("cannot flush staged file")?;
            ensure!(matches(&target, asset)?, "staged file hash mismatch");
            if index % 100 == 0 {
                println!(
                    "{}",
                    serde_json::json!({"status":"downloading", "done":index+1,"total":m.files.len()})
                );
            }
        }
        atomic(
            &self.path(&format!("manifests/{}.json", m.release_id))?,
            &bytes,
        )?;
        state.staged = Some(Release::from(&m));
        state.highest_sequence = m.sequence;
        state.notice = format!("staged; copied {reused}, downloaded {fetched}");
        self.save(&state)?;
        Ok("staged")
    }
    fn recover(&self, state: &mut State) -> Result<()> {
        if let Some(candidate) = state.pending.take() {
            state.rejected.push(candidate.id);
            state.staged = None;
            state.notice = "interrupted activation recovered; previous version retained".into();
            self.save(state)?;
        }
        Ok(())
    }
    fn health(&self, release: &Release) -> Result<()> {
        let exe = self.path(&format!("versions/{}/{}", release.id, APP))?;
        let mut cmd = Command::new(&exe);
        cmd.current_dir(exe.parent().unwrap())
            .arg("--update-health-check")
            .arg(&release.version);
        cmd.env("QT_QPA_PLATFORM", "offscreen");
        quiet(&mut cmd);
        let mut child = cmd.spawn().context("new application cannot start")?;
        match child.wait_timeout(Duration::from_secs(45))? {
            Some(status) => ensure!(status.success(), "new application startup self-test failed"),
            None => {
                child.kill()?;
                child.wait()?;
                bail!("new application startup self-test timed out");
            }
        }
        Ok(())
    }
    fn activate(&self, state: &mut State) -> Result<()> {
        self.recover(state)?;
        let Some(candidate) = state.staged.clone() else {
            return Ok(());
        };
        state.pending = Some(candidate.clone());
        self.save(state)?;
        let checked = self
            .verify_release(&candidate, true)
            .and_then(|_| self.health(&candidate));
        state.pending = None;
        state.staged = None;
        match checked {
            Ok(()) => {
                state.previous = Some(state.active.clone());
                state.active = candidate;
                state.notice = "updated".into();
                self.save(state)
            }
            Err(error) => {
                state.rejected.push(candidate.id);
                state.notice = "startup verification failed; previous version retained".into();
                self.save(state)?;
                Err(error)
            }
        }
    }
    pub fn apply(&self) -> Result<()> {
        let _operation = self.lock("operation", false)?;
        let _running = self.lock("running", false)?;
        self.activate(&mut self.state()?)
    }
    pub fn rollback(&self) -> Result<()> {
        let _operation = self.lock("operation", false)?;
        let _running = self.lock("running", false)?;
        let mut state = self.state()?;
        self.recover(&mut state)?;
        let previous = state.previous.clone().context("no previous release")?;
        self.verify_release(&previous, false)?;
        self.health(&previous)?;
        state.rejected.push(state.active.id.clone());
        state.active = previous;
        state.previous = None;
        state.staged = None;
        state.notice = "rolled back".into();
        self.save(&state)
    }
    pub fn launch(&self, args: &[String]) -> Result<i32> {
        let _instance = self.lock("launcher", false)?;
        let operation = self.lock("operation", false)?;
        let running = self.lock("running", false)?;
        let mut state = self.state()?;
        if let Err(error) = self.activate(&mut state) {
            eprintln!("Update deferred: {error:#}");
            // A failed durable commit must never make the launcher use only its
            // in-memory candidate. Re-read the last committed pointer first.
            state = self.state()?;
            self.recover(&mut state)?;
        }
        drop(running);
        let _running = self.lock("running", true)?;
        let manifest = self.release_manifest(&state.active, false)?;
        let exe = self.path(&format!("versions/{}/{}", state.active.id, APP))?;
        let asset = manifest
            .files
            .iter()
            .find(|f| f.path == APP)
            .context("missing application")?;
        ensure!(
            matches(&exe, asset)?,
            "active application damaged; use rollback or reinstall"
        );
        let mut cmd = Command::new(&exe);
        cmd.current_dir(exe.parent().unwrap()).args(args);
        let mut child = match cmd.spawn() {
            Ok(child) => child,
            Err(error) => {
                drop(operation);
                drop(_running);
                if state.previous.is_some() {
                    let _ = self.rollback();
                }
                return Err(error).context("application cannot start; recovery attempted");
            }
        };
        drop(operation);
        let started = Instant::now();
        let status = child.wait()?;
        drop(_running);
        if !status.success()
            && started.elapsed() < Duration::from_secs(60)
            && state.previous.is_some()
        {
            // Keep a failed launch reviewable; the next click starts the retained version.
            let _ = self.rollback();
        }
        Ok(status.code().unwrap_or(1))
    }
    pub fn uninstall(&self) -> Result<()> {
        let _operation = self.lock("operation", false)?;
        let _running = self.lock("running", false)?;
        let manifests = self.path("manifests")?;
        // Delete only files authenticated by an installed manifest, and only if
        // they still match. Unknown/customer files and changed files are retained.
        for entry in fs::read_dir(&manifests)? {
            let entry = entry?;
            let path = entry.path();
            if !regular(&path)? || path.extension().and_then(|s| s.to_str()) != Some("json") {
                continue;
            }
            let m = verify(&fs::read(&path)?, &self.config, false)?;
            ensure!(
                entry.file_name().to_string_lossy() == format!("{}.json", m.release_id),
                "manifest filename mismatch"
            );
            let version_root = self.path(&format!("versions/{}", m.release_id))?;
            for asset in &m.files {
                let file = ensure_no_links(&version_root, &asset.path)?;
                if matches(&file, asset)? {
                    fs::remove_file(&file)?;
                    let mut parent = file.parent();
                    while let Some(directory) = parent {
                        if !directory.starts_with(&version_root) {
                            break;
                        }
                        if fs::remove_dir(directory).is_err() {
                            break;
                        }
                        parent = directory.parent();
                    }
                }
            }
            fs::remove_file(path)?;
        }
        let cache = self.path("downloads")?;
        if cache.exists() {
            for entry in fs::read_dir(&cache)? {
                let path = entry?.path();
                let name = path.file_name().unwrap().to_string_lossy();
                if name.len() == 69
                    && name.ends_with(".part")
                    && name.as_bytes()[..64].iter().all(|c| c.is_ascii_hexdigit())
                    && regular(&path)?
                {
                    fs::remove_file(path)?;
                }
            }
        }
        // The installer owns the root launcher and initial configuration. Empty
        // directory removal intentionally leaves customer additions in place.
        for name in ["versions", "manifests", "downloads"] {
            let _ = fs::remove_dir(self.path(name)?);
        }
        Ok(())
    }
}
pub fn quiet(command: &mut Command) {
    #[cfg(windows)]
    {
        use std::os::windows::process::CommandExt;
        command.creation_flags(0x08000000);
    }
}
