//! Read-only installation inventory. The local index only schedules network work.
//! Candidate execution always requires verification against the signed manifest.
use super::*;
use sha2::{Digest, Sha256};
use std::{
    collections::HashMap,
    io::{Read, Write},
    time::UNIX_EPOCH,
};

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
struct Stamp {
    size: u64,
    nanos: u128,
    readonly: bool,
}
impl Stamp {
    fn from(meta: &fs::Metadata) -> Result<Self> {
        Ok(Self {
            size: meta.len(),
            nanos: meta.modified()?.duration_since(UNIX_EPOCH)?.as_nanos(),
            readonly: meta.permissions().readonly(),
        })
    }
}
#[derive(Serialize, Deserialize)]
pub(crate) struct Index {
    schema: u8,
    id: String,
    digest: String,
    files: HashMap<String, Stamp>,
}
pub(crate) struct Tree {
    root: PathBuf,
    files: HashMap<String, Stamp>,
}
impl Tree {
    pub fn scan(root: PathBuf) -> Result<Self> {
        let mut files = HashMap::new();
        let mut dirs = vec![root.clone()];
        while let Some(dir) = dirs.pop() {
            for entry in fs::read_dir(&dir)? {
                let entry = entry?;
                let p = entry.path();
                let meta = entry.metadata()?;
                ensure!(
                    !meta.file_type().is_symlink(),
                    "linked file in managed release"
                );
                #[cfg(windows)]
                {
                    use std::os::windows::fs::MetadataExt;
                    ensure!(
                        meta.file_attributes() & 0x400 == 0,
                        "reparse point in managed release"
                    );
                }
                if meta.is_dir() {
                    dirs.push(p);
                    continue;
                }
                ensure!(meta.is_file(), "unexpected object in managed release");
                let rel = p
                    .strip_prefix(&root)?
                    .to_str()
                    .context("invalid release filename")?
                    .replace('\\', "/");
                safe_path(&rel)?;
                ensure!(
                    files.insert(rel, Stamp::from(&meta)?).is_none(),
                    "duplicate installed file"
                );
            }
        }
        Ok(Self { root, files })
    }
    pub fn contains(&self, path: &str) -> bool {
        self.files.contains_key(path)
    }
    pub fn readonly_size(&self, asset: &Asset) -> bool {
        self.files
            .get(&asset.path)
            .is_some_and(|s| s.readonly && s.size == asset.size)
    }
    pub fn unlisted(&self, manifest: &Manifest) -> Result<()> {
        let expected: HashSet<_> = manifest.files.iter().map(|a| a.path.as_str()).collect();
        ensure!(
            self.files.keys().all(|p| expected.contains(p.as_str())),
            "unexpected file in signed program"
        );
        Ok(())
    }
    pub fn reusable(&self, asset: &Asset, index: Option<&Index>) -> Result<bool> {
        let Some(stamp) = self.files.get(&asset.path) else {
            return Ok(false);
        };
        if stamp.size != asset.size {
            return Ok(false);
        }
        if stamp.readonly && index.and_then(|i| i.files.get(&asset.path)) == Some(stamp) {
            return Ok(true);
        }
        Ok(hash(&self.root.join(&asset.path))? == asset.sha256)
    }
    pub fn verify(&self, manifest: &Manifest) -> Result<()> {
        self.unlisted(manifest)?;
        for asset in &manifest.files {
            ensure!(
                self.files
                    .get(&asset.path)
                    .is_some_and(|s| s.size == asset.size),
                "missing or incomplete signed file"
            );
        }
        let count = std::thread::available_parallelism()
            .map(usize::from)
            .unwrap_or(1)
            .min(4);
        std::thread::scope(|scope| -> Result<()> {
            let mut jobs = Vec::new();
            for chunk in manifest
                .files
                .chunks(manifest.files.len().div_ceil(count).max(1))
            {
                jobs.push(scope.spawn(move || -> Result<()> {
                    for asset in chunk {
                        ensure!(
                            hash(&self.root.join(&asset.path))? == asset.sha256,
                            "installed file verification failed: {}",
                            asset.path
                        );
                    }
                    Ok(())
                }));
            }
            for job in jobs {
                job.join()
                    .map_err(|_| anyhow::anyhow!("file verification interrupted"))??;
            }
            Ok(())
        })
    }
    pub fn save(self, u: &Updater, id: &str, digest: String) -> Result<()> {
        let index = Index {
            schema: 1,
            id: id.into(),
            digest,
            files: self.files,
        };
        atomic(
            &u.path("state/v2-index.json")?,
            &serde_json::to_vec(&index)?,
        )
    }
}
impl Index {
    pub fn load(u: &Updater, id: &str, digest: &str) -> Option<Self> {
        let p = u.path("state/v2-index.json").ok()?;
        if !regular(&p).ok()? || p.metadata().ok()?.len() > 16 * 1024 * 1024 {
            return None;
        }
        let index: Self = serde_json::from_slice(&fs::read(p).ok()?).ok()?;
        (index.schema == 1 && index.id == id && index.digest == digest).then_some(index)
    }
}
pub(crate) fn immutable(path: &str) -> bool {
    // Until explicitly classified, payload files receive an independent, writable copy.
    if [
        "program/library/",
        "program/templates/",
        "program/runtime/",
        "program/invoicebatch-deps/",
        "program/payslip-deps/",
        "program/invoicebatch-ofd/",
        "program/third-party/",
    ]
    .iter()
    .any(|prefix| path.starts_with(prefix))
    {
        return true;
    }
    let ext = Path::new(path)
        .extension()
        .and_then(|s| s.to_str())
        .unwrap_or("")
        .to_ascii_lowercase();
    matches!(
        ext.as_str(),
        "dll"
            | "exe"
            | "pyd"
            | "py"
            | "pyc"
            | "rcc"
            | "jar"
            | "jpg"
            | "jpeg"
            | "png"
            | "gif"
            | "svg"
            | "ico"
            | "ttf"
            | "otf"
            | "pptx"
            | "pdf"
            | "html"
            | "css"
            | "js"
            | "zip"
            | "xml"
            | "xsd"
    )
}
pub(crate) fn protect(p: &Path) -> Result<()> {
    let mut perm = fs::metadata(p)?.permissions();
    if !perm.readonly() {
        perm.set_readonly(true);
        fs::set_permissions(p, perm)?
    }
    Ok(())
}
pub(crate) fn materialize_copy(
    source: &Path,
    tmp: &Path,
    target: &Path,
    asset: &Asset,
) -> Result<()> {
    let mut input = File::open(source)?;
    let mut out = File::create(tmp)?;
    let mut sha = Sha256::new();
    let mut total = 0u64;
    let mut buf = [0; 64 * 1024];
    loop {
        let n = input.read(&mut buf)?;
        if n == 0 {
            break;
        }
        total += n as u64;
        ensure!(total <= asset.size, "copy exceeds signed length");
        out.write_all(&buf[..n])?;
        sha.update(&buf[..n]);
    }
    ensure!(
        total == asset.size && format!("{:x}", sha.finalize()) == asset.sha256,
        "candidate file hash mismatch"
    );
    out.sync_all()?;
    drop(out);
    durable_replace(tmp, target)?;
    if immutable(&asset.path) {
        protect(target)?
    }
    Ok(())
}
pub(crate) fn remove_managed(path: &Path) -> Result<()> {
    if !path.metadata()?.permissions().readonly() {
        fs::remove_file(path)?;
        return Ok(());
    }
    #[cfg(windows)]
    {
        use std::os::windows::{fs::OpenOptionsExt, io::AsRawHandle};
        use windows_sys::Win32::Storage::FileSystem::*;
        let file = OpenOptions::new()
            .access_mode(DELETE | FILE_READ_ATTRIBUTES | FILE_WRITE_ATTRIBUTES)
            .share_mode(FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE)
            .open(path)?;
        let h = file.as_raw_handle();
        let info = FILE_DISPOSITION_INFO_EX {
            Flags: FILE_DISPOSITION_FLAG_DELETE
                | FILE_DISPOSITION_FLAG_POSIX_SEMANTICS
                | FILE_DISPOSITION_FLAG_IGNORE_READONLY_ATTRIBUTE,
        };
        if unsafe {
            SetFileInformationByHandle(
                h,
                FileDispositionInfoEx,
                &info as *const _ as _,
                std::mem::size_of_val(&info) as u32,
            )
        } != 0
        {
            return Ok(());
        }
        let mut info: BY_HANDLE_FILE_INFORMATION = unsafe { std::mem::zeroed() };
        ensure!(
            unsafe { GetFileInformationByHandle(h, &mut info) } != 0 && info.nNumberOfLinks == 1,
            "shared read-only file retained"
        );
        let mut basic: FILE_BASIC_INFO = unsafe { std::mem::zeroed() };
        basic.FileAttributes = info.dwFileAttributes & !FILE_ATTRIBUTE_READONLY;
        if basic.FileAttributes == 0 {
            basic.FileAttributes = FILE_ATTRIBUTE_NORMAL
        }
        ensure!(
            unsafe {
                SetFileInformationByHandle(
                    h,
                    FileBasicInfo,
                    &basic as *const _ as _,
                    std::mem::size_of_val(&basic) as u32,
                )
            } != 0,
            "cannot remove read-only file"
        );
        drop(file);
    }
    fs::remove_file(path)?;
    Ok(())
}
impl Updater {
    pub(crate) fn preserve_old_logs(&self, release: &Release) -> Result<()> {
        if !release
            .version
            .strip_prefix("2.0.0.")
            .and_then(|n| n.parse::<u32>().ok())
            .is_some_and(|n| n <= 1208)
        {
            return Ok(());
        }
        let dir = self.version_file(&release.id, "program/syylog")?;
        if !dir.is_dir() {
            return Ok(());
        }
        for entry in fs::read_dir(&dir)? {
            let entry = entry?;
            let name = entry.file_name();
            let Some(name) = name.to_str() else { continue };
            let Some(day) = name.strip_suffix("_bsyycw.log") else {
                continue;
            };
            if day.len() != 8
                || !day.bytes().all(|b| b.is_ascii_digit())
                || !regular(&entry.path())?
            {
                continue;
            }
            let parent = self.path(&format!("state/retained-logs/{}", release.id))?;
            fs::create_dir_all(&parent)?;
            let out = ensure_no_links(&parent, name)?;
            if !out.try_exists()? {
                fs::rename(entry.path(), out)?;
            }
        }
        let _ = fs::remove_dir(dir);
        Ok(())
    }
    fn retire_queue(&self) -> Result<Vec<Release>> {
        let path = self.path("state/retire-versions.json")?;
        if !path.try_exists()? {
            return Ok(Vec::new());
        }
        ensure!(
            regular(&path)? && path.metadata()?.len() <= 65536,
            "invalid retirement queue"
        );
        let releases: Vec<Release> = serde_json::from_slice(&fs::read(path)?)?;
        ensure!(
            releases.len() <= 256 && releases.iter().all(|r| release_id_ok(&r.id)),
            "invalid retirement queue"
        );
        Ok(releases)
    }
    pub(crate) fn schedule_retirement(&self, release: &Release) -> Result<()> {
        let mut list = self.retire_queue()?;
        if !list.contains(release) {
            list.push(release.clone());
        }
        atomic(
            &self.path("state/retire-versions.json")?,
            &serde_json::to_vec(&list)?,
        )
    }
    fn prune_downloads(&self, all: bool) -> Result<()> {
        let dir = self.path("state/downloads")?;
        if !dir.is_dir() {
            return Ok(());
        }
        for entry in fs::read_dir(dir)? {
            let entry = entry?;
            let name = entry.file_name();
            let Some((digest, suffix)) = name.to_str().and_then(|s| s.split_once('.')) else {
                continue;
            };
            if digest.len() != 64
                || !digest
                    .bytes()
                    .all(|v| v.is_ascii_digit() || (b'a'..=b'f').contains(&v))
                || !matches!(
                    suffix,
                    "blob"
                        | "part"
                        | "etag"
                        | "patch.part"
                        | "patch.etag"
                        | "zst.part"
                        | "zst.meta"
                        | "zst.tmp"
                )
            {
                continue;
            }
            let path = entry.path();
            if regular(&path)?
                && (all
                    || entry.metadata()?.modified()?.elapsed().unwrap_or_default()
                        >= Duration::from_secs(14 * 86400))
            {
                remove_managed(&path)?;
            }
        }
        Ok(())
    }
    pub(crate) fn remove_v2_state(&self) -> Result<()> {
        self.prune_downloads(true)?;
        for name in [
            "v2-index.json",
            "cooldown.json",
            "retire-versions.json",
            "startup-update.lock",
        ] {
            let p = self.path(&format!("state/{name}"))?;
            if regular(&p)? {
                fs::remove_file(p)?;
            }
        }
        Ok(())
    }
    pub(crate) fn collect_retired(&self) -> Result<()> {
        let path = self.path("state/retire-versions.json")?;
        if !regular(&path)? {
            return Ok(());
        }
        let _operation = self.lock("operation", false)?;
        let _running = self.lock("running", false)?;
        self.ensure_workers_idle()?;
        let state = self.state()?;
        let mut keep = Vec::new();
        for release in self.retire_queue()? {
            if state.active == release
                || [
                    state.previous.as_ref(),
                    state.pending.as_ref(),
                    state.staged.as_ref(),
                ]
                .contains(&Some(&release))
            {
                continue;
            }
            if self.retire_version(&release).is_err() {
                keep.push(release);
            }
        }
        if keep.is_empty() {
            fs::remove_file(path)?
        } else {
            atomic(&path, &serde_json::to_vec(&keep)?)?;
        }
        if !self.ready_is_new(&state) {
            self.prune_downloads(false)?;
        }
        Ok(())
    }
    pub(crate) fn retire_version(&self, release: &Release) -> Result<()> {
        let manifest = self.release_manifest(release, false)?;
        let root = self.path(&format!("versions/{}", release.id))?;
        if !root.is_dir() {
            return Ok(());
        }
        let mut dirs = HashSet::new();
        for asset in &manifest.files {
            let path = ensure_no_links(&root, &asset.path)?;
            if matches(&path, asset)? {
                remove_managed(&path)?;
            }
            for dir in path
                .ancestors()
                .skip(1)
                .take_while(|d| d.starts_with(&root))
            {
                dirs.insert(dir.to_path_buf());
            }
        }
        let mut dirs: Vec<_> = dirs.into_iter().collect();
        dirs.sort_by_key(|d| std::cmp::Reverse(d.components().count()));
        for dir in dirs {
            let _ = fs::remove_dir(dir);
        }
        if !root.try_exists()? {
            fs::remove_file(self.path(&format!("manifests/{}.json", release.id))?)?
        }
        Ok(())
    }
}
