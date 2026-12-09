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
pub const UPDATER_PROTOCOL: u32 = 2;
pub const PRODUCT: &str = "caishui-expert";
pub const VERSIONED_APP: &str = "program/caishui-ui-shell.exe";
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
    pub size: u64,
    pub sha256: String,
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
    #[serde(default, skip_serializing_if = "String::is_empty")]
    pub source_commit: String,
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

#[derive(Serialize, Deserialize, Debug)]
#[serde(deny_unknown_fields)]
pub struct ReleaseReceipt {
    pub schema: u32,
    #[serde(rename = "type")]
    pub kind: String,
    pub product: String,
    pub channel: String,
    pub platform: String,
    pub version: String,
    pub release_id: String,
    pub sequence: u64,
    pub source_commit: String,
    pub manifest_sha256: String,
    pub installer_sha256: String,
    pub installer_bytes: u64,
    pub bootstrap_sha256: String,
}

fn lower_hex(value: &str, length: usize) -> bool {
    value.len() == length && value.bytes().all(|b| b.is_ascii_digit() || (b'a'..=b'f').contains(&b))
}

fn valid_id(id: &str) -> bool {
    !id.is_empty() && id.len() <= 48 && id.bytes().all(|c| c.is_ascii_alphanumeric() || c == b'-' || c == b'_')
}

fn validate_identity(config: &Config, product: &str, channel: &str, platform: &str,
                     version: &str, release_id: &str, sequence: u64, commit: &str) -> Result<()> {
    ensure!(product == PRODUCT && product == config.product && channel == config.channel
        && matches!(channel, "test" | "stable") && platform == "windows-x64", "wrong release target");
    ensure!(valid_id(release_id) && sequence > 0 && lower_hex(commit, 40), "invalid release identity");
    let parts: Vec<_> = version.split('.').collect();
    ensure!(parts.len() == 4 && parts.iter().all(|v| !v.is_empty() && v.bytes().all(|b| b.is_ascii_digit()) && v.parse::<u16>().is_ok()), "invalid four-part version");
    Ok(())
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
        let stem = component.split('.').next().unwrap().trim_end_matches(' ').to_uppercase();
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
    match m.schema {
        2 => {
            ensure!((1..=UPDATER_PROTOCOL).contains(&m.min_updater), "updater protocol unsupported");
            validate_identity(config, &m.product, &m.channel, &m.platform, &m.version, &m.release_id, m.sequence, &m.source_commit)?;
            ensure!(m.files.windows(2).all(|w| w[0].path.as_bytes() < w[1].path.as_bytes()), "unsorted paths");
        }
        1 if config.product != PRODUCT => {
            ensure!(m.min_updater <= 1 && m.source_commit.is_empty() && valid_id(&m.release_id)
                && m.product == config.product && m.channel == config.channel && m.platform == "windows-x64"
                && m.sequence > 0 && !m.version.is_empty() && m.version.len() <= 50, "invalid legacy release");
        }
        _ => bail!("unsupported release schema"),
    }
    if check_expiry {
        ensure!(m.expires_at > now(), "release manifest expired");
    }
    ensure!(
        !m.files.is_empty() && m.files.len() <= 20000,
        "invalid file count"
    );
    let mut paths = HashSet::new();
    let mut directories = BTreeMap::new();
    let mut total = 0u64;
    for f in &m.files {
        safe_path(&f.path)?;
        let folded = f.path.to_uppercase();
        ensure!(paths.insert(folded), "duplicate file path");
        if m.schema == 2 {
            let top = f.path.split('/').next().unwrap().to_lowercase();
            ensure!(!matches!(top.as_str(), "state" | "manifests" | "versions" | "税参谋2.0.exe" |
                "卸载测试版.exe" | "卸载税参谋2.0.exe" | "uninstall.exe" | "update-config.json" | "manifest.json" | "receipt.json"), "reserved release path");
        }
        let mut parent = f.path.as_str();
        while let Some((p, _)) = parent.rsplit_once('/') {
            if let Some(previous) = directories.insert(p.to_uppercase(), p) {
                ensure!(p == previous, "directory spelling collision");
            }
            parent = p;
        }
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
    ensure!(m.files.iter().any(|f| f.path == if m.schema == 2 {VERSIONED_APP} else {APP}), "missing application");
    Ok(())
}
pub(crate) fn verified_payload(bytes: &[u8], config: &Config) -> Result<Vec<u8>> {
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
    Ok(payload)
}
pub fn verify(bytes: &[u8], config: &Config, check_expiry: bool) -> Result<Manifest> {
    let manifest: Manifest = serde_json::from_slice(&verified_payload(bytes, config)?)?;
    validate(&manifest, config, check_expiry)?;
    Ok(manifest)
}
pub fn verify_receipt(bytes: &[u8], config: &Config) -> Result<ReleaseReceipt> {
    let r: ReleaseReceipt = serde_json::from_slice(&verified_payload(bytes, config)?)?;
    validate_identity(config, &r.product, &r.channel, &r.platform, &r.version, &r.release_id, r.sequence, &r.source_commit)?;
    ensure!(r.schema == 1 && r.kind == "release-receipt" && r.installer_bytes > 0
        && [&r.manifest_sha256, &r.installer_sha256, &r.bootstrap_sha256].iter().all(|h| lower_hex(h, 64)), "invalid release receipt");
    Ok(r)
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
