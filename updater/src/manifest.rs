//! Issue #10: signed, bounded inventory. Customer data is never enumerated.
use anyhow::{bail, ensure, Context, Result};
use base64::{engine::general_purpose::STANDARD, Engine};
use ed25519_dalek::{Signature, VerifyingKey};
use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};
use std::{
    collections::{BTreeMap, HashSet},
    fs::File,
    io::Read,
    path::Path,
    time::{SystemTime, UNIX_EPOCH},
};

pub const MAX_FEED: u64 = 8 * 1024 * 1024;
pub const UPDATER_PROTOCOL: u32 = 1;
pub const APP: &str = "caishui-ui-shell.exe";

#[derive(Serialize, Deserialize, Clone)]
#[serde(deny_unknown_fields)]
pub struct Config {
    pub product: String,
    pub channel: String,
    pub feed: String,
    pub public_keys: BTreeMap<String, String>,
}
#[derive(Serialize, Deserialize, Clone, Debug)]
#[serde(deny_unknown_fields)]
pub struct Asset {
    pub path: String,
    pub sha256: String,
    pub size: u64,
}
#[derive(Serialize, Deserialize, Clone, Debug)]
#[serde(deny_unknown_fields)]
pub struct Manifest {
    pub schema: u32,
    pub product: String,
    pub channel: String,
    pub platform: String,
    pub sequence: u64,
    pub release_id: String,
    pub version: String,
    pub min_updater: u32,
    pub expires_at: u64,
    pub files: Vec<Asset>,
}
#[derive(Serialize, Deserialize)]
#[serde(deny_unknown_fields)]
pub struct Envelope {
    pub key_id: String,
    pub payload: String,
    pub signature: String,
}

pub fn now() -> u64 {
    SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .unwrap_or_default()
        .as_secs()
}
pub fn hash(path: &Path) -> Result<String> {
    let mut file = File::open(path)?;
    let mut digest = Sha256::new();
    let mut block = [0u8; 65536];
    loop {
        let n = file.read(&mut block)?;
        if n == 0 {
            break;
        }
        digest.update(&block[..n]);
    }
    Ok(format!("{:x}", digest.finalize()))
}
pub fn regular(path: &Path) -> Result<bool> {
    if !path.try_exists()? {
        return Ok(false);
    }
    let meta = path.symlink_metadata()?;
    #[cfg(windows)]
    {
        use std::os::windows::fs::MetadataExt;
        ensure!(
            meta.file_attributes() & 0x400 == 0,
            "reparse point rejected"
        );
    }
    ensure!(!meta.file_type().is_symlink(), "symbolic link rejected");
    Ok(meta.is_file())
}
pub fn safe_path(path: &str) -> Result<()> {
    ensure!(!path.is_empty() && path.len() <= 220, "invalid path length");
    for component in path.split('/') {
        ensure!(
            !component.is_empty() && component != "." && component != "..",
            "path traversal rejected"
        );
        ensure!(!component.ends_with(['.', ' ']), "ambiguous Windows path");
        ensure!(
            !component
                .chars()
                .any(|c| c < ' ' || "\\:<>\"|?*".contains(c)),
            "invalid path character"
        );
        let stem = component.split('.').next().unwrap().to_uppercase();
        ensure!(
            !["CON", "PRN", "AUX", "NUL", "CLOCK$", "CONIN$", "CONOUT$"].contains(&stem.as_str()),
            "reserved Windows filename"
        );
        let numbered = stem
            .strip_prefix("COM")
            .or_else(|| stem.strip_prefix("LPT"));
        ensure!(
            !numbered.is_some_and(
                |v| ["1", "2", "3", "4", "5", "6", "7", "8", "9", "¹", "²", "³"].contains(&v)
            ),
            "reserved Windows filename"
        );
    }
    Ok(())
}
pub fn validate(m: &Manifest, config: &Config, check_expiry: bool) -> Result<()> {
    ensure!(
        m.schema == 1 && m.min_updater <= UPDATER_PROTOCOL,
        "updater protocol unsupported"
    );
    ensure!(
        m.product == config.product && m.channel == config.channel && m.platform == "windows-x64",
        "release target mismatch"
    );
    ensure!(
        m.sequence > 0 && !m.version.is_empty() && m.version.len() <= 50,
        "invalid release version"
    );
    ensure!(
        !m.release_id.is_empty()
            && m.release_id.len() <= 48
            && m.release_id
                .bytes()
                .all(|c| c.is_ascii_alphanumeric() || c == b'-' || c == b'_'),
        "invalid release id"
    );
    if check_expiry {
        ensure!(m.expires_at > now(), "release manifest expired");
    }
    ensure!(
        !m.files.is_empty() && m.files.len() <= 20000,
        "invalid file count"
    );
    let mut paths = HashSet::new();
    let mut total = 0u64;
    for f in &m.files {
        safe_path(&f.path)?;
        ensure!(paths.insert(f.path.to_lowercase()), "duplicate file path");
        ensure!(
            f.sha256.len() == 64
                && f.sha256
                    .bytes()
                    .all(|c| c.is_ascii_digit() || (b'a'..=b'f').contains(&c)),
            "invalid file hash"
        );
        total = total.checked_add(f.size).context("release size overflow")?;
        ensure!(total <= 5 * 1024 * 1024 * 1024, "release too large");
    }
    for path in &paths {
        let mut parent = path.as_str();
        while let Some((p, _)) = parent.rsplit_once('/') {
            ensure!(!paths.contains(p), "file/directory path collision");
            parent = p;
        }
    }
    ensure!(paths.contains(APP), "missing application");
    Ok(())
}
pub fn verify(bytes: &[u8], config: &Config, check_expiry: bool) -> Result<Manifest> {
    ensure!(bytes.len() as u64 <= MAX_FEED, "manifest too large");
    let envelope: Envelope = serde_json::from_slice(bytes).context("invalid signed envelope")?;
    let key = config
        .public_keys
        .get(&envelope.key_id)
        .context("untrusted signing key")?;
    let key: [u8; 32] = STANDARD
        .decode(key)?
        .try_into()
        .map_err(|_| anyhow::anyhow!("invalid public key"))?;
    let payload = STANDARD.decode(&envelope.payload)?;
    let signature = Signature::from_slice(&STANDARD.decode(&envelope.signature)?)?;
    VerifyingKey::from_bytes(&key)?
        .verify_strict(&payload, &signature)
        .context("release signature rejected")?;
    let manifest: Manifest = serde_json::from_slice(&payload)?;
    validate(&manifest, config, check_expiry)?;
    Ok(manifest)
}
pub fn matches(path: &Path, asset: &Asset) -> Result<bool> {
    if !regular(path)? {
        return Ok(false);
    }
    Ok(path.metadata()?.len() == asset.size && hash(path)? == asset.sha256)
}
pub fn ensure_no_links(root: &Path, relative: &str) -> Result<std::path::PathBuf> {
    safe_path(relative)?;
    let mut current = root.to_path_buf();
    // Check every existing ancestor, including the install root, for junctions.
    for path in root.ancestors() {
        if path.exists() {
            let _ = regular(path)?;
        }
    }
    for part in relative.split('/') {
        current.push(part);
        match current.symlink_metadata() {
            Ok(meta) => {
                if meta.file_type().is_symlink() {
                    bail!("symbolic link rejected");
                }
                let _ = regular(&current)?;
            }
            Err(e) if e.kind() == std::io::ErrorKind::NotFound => (),
            Err(e) => return Err(e.into()),
        }
    }
    Ok(current)
}
