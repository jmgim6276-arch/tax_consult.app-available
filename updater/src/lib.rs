mod handoff;
#[cfg(any(windows, test))]
mod guide;
pub mod manifest;
mod progress;
#[cfg(windows)]
mod registration;
mod source;
mod workers;
use anyhow::{bail, ensure, Context, Result};
use fs2::FileExt;
use manifest::*;
use serde::{Deserialize, Serialize};
use source::Source;
use std::{
    collections::HashSet,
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
    durable_replace(&temporary, path)
}
fn durable_replace(temporary: &Path, path: &Path) -> Result<()> {
    #[cfg(windows)]
    {
        use std::os::windows::ffi::OsStrExt;
        use windows_sys::Win32::Storage::FileSystem::{
            MoveFileExW, MOVEFILE_REPLACE_EXISTING, MOVEFILE_WRITE_THROUGH,
        };
        let from: Vec<u16> = temporary.as_os_str().encode_wide().chain(Some(0)).collect();
        let to: Vec<u16> = path.as_os_str().encode_wide().chain(Some(0)).collect();
        let mut delays = [45, 125, 320, 650].into_iter();
        loop {
            if unsafe {
                MoveFileExW(
                    from.as_ptr(),
                    to.as_ptr(),
                    MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH,
                )
            } != 0
            {
                break;
            }
            let error = std::io::Error::last_os_error();
            if matches!(error.raw_os_error(), Some(5 | 32 | 33)) {
                if let Some(delay) = delays.next() {
                    std::thread::sleep(Duration::from_millis(delay));
                    continue;
                }
            }
            return Err(error.into());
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
fn release_id_ok(id: &str) -> bool {
    !id.is_empty()
        && id.len() <= 48
        && id
            .bytes()
            .all(|c| c.is_ascii_alphanumeric() || c == b'-' || c == b'_')
}
fn entry_path(manifest: &Manifest) -> &'static str {
    if manifest.schema >= 2 {
        "program/caishui-ui-shell.exe"
    } else {
        APP
    }
}
impl Updater {
    pub fn open(root: &Path) -> Result<Self> {
        ensure_no_links(root, "update-config.json")?;
        let root = root.canonicalize()?;
        let config_path = ensure_no_links(&root, "update-config.json")?;
        ensure!(
            regular(&config_path)? && fs::metadata(&config_path)?.len() <= 65536,
            "invalid launcher configuration"
        );
        let bytes = fs::read(config_path)?;
        let pinned = option_env!("SHUICANMOU_UPDATE_CONFIG_SHA256");
        if let Some(expected) = pinned {
            use sha2::{Digest, Sha256};
            ensure!(
                format!("{:x}", Sha256::digest(&bytes)) == expected,
                "launcher trust configuration changed"
            );
        }
        let config: Config = serde_json::from_slice(&bytes)?;
        // Production binaries refuse local/plain HTTP even before downloading.
        if config.feed.ends_with("/latest.json") {
            ensure!(
                pinned.is_some() || cfg!(feature = "local-source"),
                "managed bootstrap trust not configured"
            );
            let feed = reqwest::Url::parse(&config.feed)?;
            ensure!(
                feed.scheme() == "https"
                    && feed.host_str().is_some()
                    && feed.port_or_known_default() == Some(443)
                    && feed.username().is_empty()
                    && feed.password().is_none()
                    && feed.query().is_none()
                    && feed.fragment().is_none()
                    && config.product == "caishui-expert"
                    && matches!(config.channel.as_str(), "stable" | "test")
                    && feed.path() == format!("/api/v3/updates/{}/latest.json", config.channel),
                "invalid managed update endpoint"
            );
        } else {
            let _ = Source::new(&root, &config.feed)?;
        }
        Ok(Self { root, config })
    }
    pub fn path(&self, relative: &str) -> Result<PathBuf> {
        ensure_no_links(&self.root, relative)
    }
    fn version_file(&self, id: &str, relative: &str) -> Result<PathBuf> {
        ensure!(release_id_ok(id), "invalid version folder");
        ensure_no_links(&self.path(&format!("versions/{id}"))?, relative)
    }
    pub fn ensure_workers_idle(&self) -> Result<()> {
        ensure!(
            !workers::under(&self.path("versions")?)?,
            "installed work is still running"
        );
        Ok(())
    }
    fn lock_file(&self, name: &str) -> Result<File> {
        let path = self.path(&format!("state/{name}.lock"))?;
        fs::create_dir_all(path.parent().unwrap())?;
        Ok(OpenOptions::new()
            .read(true)
            .write(true)
            .create(true)
            .truncate(false)
            .open(path)?)
    }
    pub fn lock(&self, name: &str, shared: bool) -> Result<File> {
        let file = self.lock_file(name)?;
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
            ensure!(release_id_ok(&r.id), "invalid state release id");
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
    pub fn installed_release(&self) -> Result<Release> {
        let release = self.state()?.active;
        self.release_manifest(&release, false)?;
        Ok(release)
    }
    pub fn healthy_installed_release(&self) -> Result<Release> {
        let _running = self.lock("running", true)?;
        let release = self.state()?.active;
        self.verify_release(&release, false)?;
        self.health(&release)?;
        Ok(release)
    }
    fn refresh_install_registration(&self) {
        // The durable activation record is authoritative. A subsequent launch
        // retries an interrupted HKCU write without blocking access to reports.
        #[cfg(windows)]
        if let Err(e) = registration::sync(self) {
            eprintln!("Cannot refresh installation registration: {e}");
        }
    }
    fn release_manifest(&self, release: &Release, expiry: bool) -> Result<Manifest> {
        let m = verify(
            &fs::read(self.path(&format!("manifests/{}.json", release.id))?)?,
            &self.config,
            expiry,
        )?;
        if m.schema >= 2 {
            ensure!(
                option_env!("SHUICANMOU_UPDATE_CONFIG_SHA256").is_some()
                    || cfg!(feature = "local-source"),
                "managed bootstrap trust not configured"
            );
        }
        ensure!(
            Release::from(&m) == *release,
            "installed manifest/state mismatch"
        );
        Ok(m)
    }
    fn verify_release(&self, release: &Release, expiry: bool) -> Result<()> {
        self.verify_release_progress(release, expiry, |_| {})
    }
    fn reject_unlisted_files(&self, manifest: &Manifest) -> Result<()> {
        let base = self.path(&format!("versions/{}", manifest.release_id))?;
        let expected: HashSet<_> = manifest
            .files
            .iter()
            .map(|f| f.path.to_lowercase())
            .collect();
        let mut dirs = vec![base.clone()];
        while let Some(directory) = dirs.pop() {
            for entry in fs::read_dir(&directory)? {
                let path = entry?.path();
                let relative = path
                    .strip_prefix(&base)?
                    .to_str()
                    .context("invalid installed path")?
                    .replace('\\', "/");
                safe_path(&relative)?;
                if regular(&path)? {
                    ensure!(
                        expected.contains(&relative.to_lowercase()),
                        "unexpected file in signed program"
                    );
                } else {
                    ensure!(path.is_dir(), "unexpected object in signed program");
                    dirs.push(path);
                }
            }
        }
        Ok(())
    }
    fn verify_release_progress(
        &self,
        release: &Release,
        expiry: bool,
        mut verified: impl FnMut(u32),
    ) -> Result<()> {
        let m = self.release_manifest(release, expiry)?;
        if m.schema >= 2 {
            self.reject_unlisted_files(&m)?;
        }
        let mut last = 0;
        for (index, asset) in m.files.iter().enumerate() {
            ensure!(
                matches(&self.version_file(&release.id, &asset.path)?, asset)?,
                "installed file verification failed: {}",
                asset.path
            );
            let percent = (80 * (index + 1) / m.files.len()) as u32;
            if percent != last {
                verified(percent);
                last = percent;
            }
        }
        Ok(())
    }
    pub fn init_install(&self, id: &str) -> Result<()> {
        ensure!(release_id_ok(id), "invalid initial release");
        let _operation = self.lock("operation", false)?;
        let _running = self.lock("running", false)?;
        let path = self.path(&format!("manifests/{id}.json"))?;
        ensure!(
            regular(&path)? && fs::metadata(&path)?.len() <= MAX_FEED,
            "invalid initial inventory"
        );
        let manifest = verify(&fs::read(path)?, &self.config, true)?;
        ensure!(
            id == manifest.release_id && manifest.schema == 2,
            "unexpected initial inventory"
        );
        let release = Release::from(&manifest);
        self.verify_release(&release, true)?;
        self.health(&release)?;
        if self.path("state/current.json")?.exists() {
            ensure!(
                self.state()?.active == release,
                "installation already points to another version"
            );
            return Ok(());
        }
        self.save(&State {
            active: release,
            previous: None,
            staged: None,
            pending: None,
            highest_sequence: manifest.sequence,
            rejected: Vec::new(),
            notice: "installed".into(),
        })
    }
    pub fn launcher_health(&self) -> Result<()> {
        let _running = self.lock("running", true)?;
        let active = self.state()?.active;
        self.verify_release(&active, false)?;
        self.health(&active)
    }
    pub fn stage(&self) -> Result<&'static str> {
        if self.config.feed.ends_with("/latest.json") {
            return source::stage_v3(self);
        }
        let _operation = self.lock("operation", false)?;
        let mut state = self.state()?;
        ensure!(
            state.pending.is_none(),
            "interrupted activation must recover before staging"
        );
        let source = Source::new(&self.root, &self.config.feed)?;
        let bytes = source.manifest()?;
        let m = verify(&bytes, &self.config, true)?;
        ensure!(
            m.schema == 1,
            "signed managed release requires a download handoff"
        );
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
            let target = self.version_file(&m.release_id, &asset.path)?;
            if matches(&target, asset)? {
                continue;
            }
            fs::create_dir_all(target.parent().unwrap())?;
            let old_file = self.version_file(&state.active.id, &asset.path)?;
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
        let manifest = self.release_manifest(release, false)?;
        let exe = self.version_file(&release.id, entry_path(&manifest))?;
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
    fn activate(
        &self,
        state: &mut State,
        progress: Option<&progress::ProgressWindow>,
    ) -> Result<()> {
        self.recover(state)?;
        let Some(candidate) = state.staged.clone() else {
            return Ok(());
        };
        ensure!(
            self.release_manifest(&candidate, true)?.schema == 1,
            "managed activation requires a verified release handoff"
        );
        state.pending = Some(candidate.clone());
        self.save(state)?;
        let checked = self
            .verify_release_progress(&candidate, true, |percent| {
                if let Some(progress) = progress {
                    progress.report(percent, "正在核对新版文件");
                }
            })
            .and_then(|()| {
                if let Some(progress) = progress {
                    progress.report(85, "正在检查新版能否启动");
                }
                self.health(&candidate)
            });
        state.pending = None;
        state.staged = None;
        match checked {
            Ok(()) => {
                state.previous = Some(state.active.clone());
                state.active = candidate;
                state.notice = "updated".into();
                if let Some(progress) = progress {
                    progress.report(95, "正在登记新版");
                }
                self.save(state)?;
                if let Some(progress) = progress {
                    progress.report(100, "升级完成，准备启动");
                }
                Ok(())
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
        self.ensure_workers_idle()?;
        self.activate(&mut self.state()?, None)
    }
    pub fn rollback(&self) -> Result<()> {
        self.rollback_if_active(None)
    }
    fn rollback_if_active(&self, failed: Option<&Release>) -> Result<()> {
        let _operation = self.lock("operation", false)?;
        let _running = self.lock("running", false)?;
        self.ensure_workers_idle()?;
        let mut state = self.state()?;
        self.recover(&mut state)?;
        if failed.is_some_and(|release| release != &state.active) {
            return Ok(());
        }
        let previous = state.previous.clone().context("no previous release")?;
        self.verify_release(&previous, false)?;
        self.health(&previous)?;
        state.rejected.push(state.active.id.clone());
        state.active = previous;
        state.previous = None;
        state.staged = None;
        state.notice = "rolled back".into();
        self.save(&state)?;
        self.refresh_install_registration();
        Ok(())
    }
    pub fn launch(&self, args: &[String]) -> Result<i32> {
        self.launch_with_recovery(args, true)
    }
    fn launch_with_recovery(&self, args: &[String], allow_recovery: bool) -> Result<i32> {
        // A running lease protects the chosen version throughout the child lifetime.
        // Taking it shared lets ordinary launches proceed while another window is open.
        let running = self.lock_file("running")?;
        FileExt::lock_shared(&running)?;
        let snapshot = self.state()?;
        if snapshot.pending.is_some() || snapshot.staged.is_some() || self.ready_is_new(&snapshot) {
            FileExt::unlock(&running)?;
            if let Ok(_operation) = self.lock("operation", false) {
                if let Ok(_exclusive) = self.lock("running", false) {
                    let mut current = self.state()?;
                    let new_ready = self.ready_is_new(&current);
                    let progress = (current.staged.is_some() || new_ready)
                        .then(progress::ProgressWindow::open);
                    let previous_notice = current.notice.clone();
                    let mut activate = || -> Result<()> {
                        self.ensure_workers_idle()?;
                        if current.pending.is_some() {
                            self.recover(&mut current)?;
                        }
                        if self.ready_is_new(&current) {
                            if let Some(ready) = self.ready()? {
                                return self.activate_ready(&mut current, ready, progress.as_ref());
                            }
                        }
                        self.activate(&mut current, progress.as_ref())
                    };
                    if let Err(error) = (activate)() {
                        eprintln!("Update deferred: {error}");
                        if current.notice == previous_notice && current.pending.is_none() {
                            current.notice =
                                "update verification incomplete; previous version retained".into();
                            let _ = self.save(&current);
                        }
                    }
                }
            }
            // Another launcher may have activated or rolled back while unlocked.
            FileExt::lock_shared(&running)?;
        }
        let state = self.state()?;
        let spawn = || -> Result<std::process::Child> {
            self.refresh_install_registration();
            let manifest = self.release_manifest(&state.active, false)?;
            let entry = entry_path(&manifest);
            let exe = self.version_file(&state.active.id, entry)?;
            let asset = manifest
                .files
                .iter()
                .find(|f| f.path == entry)
                .context("missing application")?;
            ensure!(matches(&exe, asset)?, "active application damaged");
            Ok(Command::new(&exe)
                .current_dir(exe.parent().unwrap())
                .args(args)
                .spawn()?)
        };
        let mut child = match spawn() {
            Ok(child) => child,
            Err(error) => {
                drop(running);
                if allow_recovery
                    && state.previous.is_some()
                    && self.rollback_if_active(Some(&state.active)).is_ok()
                {
                    return self.launch_with_recovery(args, false);
                }
                return Err(error).context("application cannot start; recovery attempted");
            }
        };
        let started = Instant::now();
        let status = child.wait()?;
        drop(running);
        // Business exits 27/28/30 (busy, account/session or local work denied)
        // do not imply a bad software release.
        let startup_fault = status.code().is_none_or(|code| code < 0 || code == 1);
        if allow_recovery
            && startup_fault
            && started.elapsed() < Duration::from_secs(60)
            && state.previous.is_some()
            && self.rollback_if_active(Some(&state.active)).is_ok()
        {
            return self.launch_with_recovery(args, false);
        }
        Ok(status.code().unwrap_or(1))
    }
    /// Only the explicit restart choice starts this mode. Normal exit and
    /// Windows session shutdown must never start the application again.
    pub fn restart_ready(&self, manifest_sha256: &str) -> Result<i32> {
        ensure!(
            manifest_sha256.len() == 64
                && manifest_sha256
                    .bytes()
                    .all(|c| c.is_ascii_digit() || (b'a'..=b'f').contains(&c)),
            "invalid restart identity"
        );
        let started = Instant::now();
        loop {
            #[cfg(windows)]
            if unsafe {
                windows_sys::Win32::UI::WindowsAndMessaging::GetSystemMetrics(
                    windows_sys::Win32::UI::WindowsAndMessaging::SM_SHUTTINGDOWN,
                )
            } != 0
            {
                return Ok(0);
            }
            let marker = self.path("state/staged-ready.json")?;
            if !regular(&marker)? {
                return Ok(0);
            }
            ensure!(
                fs::metadata(&marker)?.len() <= 4096,
                "invalid restart marker"
            );
            let intent: serde_json::Value = serde_json::from_slice(&fs::read(&marker)?)?;
            if intent["intent"] != "restart-now"
                || intent["manifestSha256"] != manifest_sha256
                || intent["channel"] != self.config.channel
                || intent["product"] != self.config.product
                || intent["schemaVersion"] != 1
            {
                return Ok(0);
            }
            let running = self.lock_file("running")?;
            match FileExt::try_lock_exclusive(&running) {
                Ok(()) => {
                    drop(running);
                    break;
                }
                Err(error)
                    if error.raw_os_error() == fs2::lock_contended_error().raw_os_error() => {}
                Err(error) => return Err(error.into()),
            }
            if started.elapsed() > Duration::from_secs(90) {
                return Ok(0);
            }
            std::thread::sleep(Duration::from_millis(150));
        }
        self.launch(&[])
    }
    pub fn uninstall(&self) -> Result<()> {
        let _operation = self.lock("operation", false)?;
        let _running = self.lock("running", false)?;
        self.ensure_workers_idle()?;
        #[cfg(windows)]
        registration::remove_owned_guide(self)?;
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
