//! Keep the root guide current while preserving any customer-edited bytes.
use super::{
    atomic,
    manifest::{hash, regular, Manifest},
    Updater,
};
use anyhow::{ensure, Context, Result};
use std::{fs, path::Path};

const LEGACY_GUIDE: &str = "测试说明.txt";
const CUSTOMER_GUIDE: &str = "使用说明.txt";
const MAX_GUIDE: u64 = 1024 * 1024;

// This code never replaces a name another writer created in the meantime.
fn move_if_absent(from: &Path, to: &Path) -> Result<()> {
    #[cfg(windows)]
    {
        use std::os::windows::ffi::OsStrExt;
        use windows_sys::Win32::Storage::FileSystem::{MoveFileExW, MOVEFILE_WRITE_THROUGH};
        let a: Vec<_> = from.as_os_str().encode_wide().chain(Some(0)).collect();
        let b: Vec<_> = to.as_os_str().encode_wide().chain(Some(0)).collect();
        if unsafe { MoveFileExW(a.as_ptr(), b.as_ptr(), MOVEFILE_WRITE_THROUGH) } == 0 {
            return Err(std::io::Error::last_os_error().into());
        }
    }
    #[cfg(not(windows))]
    {
        fs::hard_link(from, to)?;
        fs::remove_file(from)?;
    }
    Ok(())
}

fn small_hash(file: &Path) -> Result<Option<String>> {
    if !regular(file)? || fs::metadata(file)?.len() > MAX_GUIDE {
        return Ok(None);
    }
    Ok(Some(hash(file)?))
}

fn valid_sha(s: &str) -> bool {
    s.len() == 64
        && s.bytes()
            .all(|b| b.is_ascii_digit() || (b'a'..=b'f').contains(&b))
}

pub(crate) fn synchronize(
    u: &Updater,
    m: &Manifest,
    initial: &str,
    remove: bool,
    branded: bool,
) -> Result<()> {
    ensure!(valid_sha(initial), "invalid installer guide identity");
    let name = if branded { CUSTOMER_GUIDE } else { LEGACY_GUIDE };
    let root = u.path(name)?;
    let owner = u.path("state/guide-owner.json")?;
    let backup = u.path("state/guide-prior.txt")?;
    let staged = u.path("state/guide-next.txt")?;
    let mut owned = vec![initial.to_owned()];
    if regular(&owner)? {
        ensure!(fs::metadata(&owner)?.len() < 256, "invalid guide journal");
        owned = serde_json::from_slice(&fs::read(&owner)?)?;
        ensure!(
            !owned.is_empty() && owned.len() <= 2 && owned.iter().all(|s| valid_sha(s)),
            "invalid guide journal"
        );
    }
    // Recover a rename interrupted before the replacement was published.
    if regular(&backup)? {
        if !root.try_exists()? {
            move_if_absent(&backup, &root)?;
        } else if small_hash(&backup)?.is_some_and(|h| owned.contains(&h)) {
            fs::remove_file(&backup)?;
        } else {
            anyhow::bail!("concurrently edited guide retained in state/guide-prior.txt");
        }
    }
    let actual = small_hash(&root)?;
    let ours = actual.as_ref().is_some_and(|h| owned.contains(h));
    if remove {
        if ours {
            move_if_absent(&root, &backup)?;
            if small_hash(&backup)?.as_ref() == actual.as_ref() {
                fs::remove_file(&backup)?;
            } else {
                move_if_absent(&backup, &root)?;
            }
        }
        for file in [&staged, &owner] {
            if regular(file)? {
                fs::remove_file(file)?;
            }
        }
        return Ok(());
    }
    if root.try_exists()? && !ours {
        return Ok(());
    }
    let asset = m
        .files
        .iter()
        .find(|f| f.path == name)
        .context("signed guide missing")?;
    if actual.as_deref() == Some(asset.sha256.as_str()) {
        return Ok(());
    }
    let source = u.version_file(&m.release_id, name)?;
    ensure!(
        asset.size <= MAX_GUIDE && regular(&source)? && fs::metadata(&source)?.len() == asset.size,
        "invalid signed guide size"
    );
    let bytes = fs::read(&source)?;
    use sha2::{Digest, Sha256};
    ensure!(
        format!("{:x}", Sha256::digest(&bytes)) == asset.sha256,
        "signed guide changed"
    );
    atomic(&staged, &bytes)?;
    let mut pending: Vec<_> = actual.iter().cloned().collect();
    pending.push(asset.sha256.clone());
    atomic(&owner, &serde_json::to_vec(&pending)?)?;
    if actual.is_some() {
        move_if_absent(&root, &backup)?;
        if small_hash(&backup)?.as_ref() != actual.as_ref() {
            move_if_absent(&backup, &root)?;
            return Ok(());
        }
    }
    if let Err(e) = move_if_absent(&staged, &root) {
        if regular(&backup)? && !root.try_exists()? {
            move_if_absent(&backup, &root)?;
        }
        return Err(e);
    }
    if regular(&backup)? {
        fs::remove_file(&backup)?;
    }
    atomic(&owner, &serde_json::to_vec(&[&asset.sha256])?)?;
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::manifest::{Asset, Config};
    use std::collections::BTreeMap;
    use tempfile::TempDir;

    #[test]
    fn differing_guide_bytes_follow_active_release_and_custom_edits_survive() {
        for (name, branded) in [(LEGACY_GUIDE, false), (CUSTOMER_GUIDE, true)] {
            exercise(name, branded);
        }
    }

    fn exercise(name: &str, branded: bool) {
        let workspace = TempDir::new().unwrap();
        let root = workspace.path();
        fs::create_dir(root.join("state")).unwrap();
        let u = Updater {
            root: root.to_path_buf(),
            config: Config {
                product: "guide-test".into(),
                channel: "test".into(),
                feed: "local:feed".into(),
                public_keys: BTreeMap::new(),
            },
        };
        let version = |id: &str, bytes: &[u8]| {
            let dir = root.join("versions").join(id);
            fs::create_dir_all(&dir).unwrap();
            let guide = dir.join(name);
            fs::write(&guide, bytes).unwrap();
            Manifest {
                schema: 2,
                product: "guide-test".into(),
                channel: "test".into(),
                platform: "windows-x64".into(),
                sequence: 1,
                release_id: id.into(),
                version: "2.0.0.1".into(),
                min_updater: 2,
                source_commit: "a".repeat(40),
                expires_at: 1,
                files: vec![Asset {
                    path: name.into(),
                    size: bytes.len() as u64,
                    sha256: hash(&guide).unwrap(),
                }],
            }
        };
        let old = version("base", b"First guide");
        let new = version("next", b"Actually changed guide");
        let first = &old.files[0].sha256;
        let alias = root.join(name);
        fs::write(&alias, b"First guide").unwrap();
        synchronize(&u, &new, first, false, branded).unwrap();
        assert_eq!(fs::read(&alias).unwrap(), b"Actually changed guide");
        synchronize(&u, &old, first, false, branded).unwrap();
        assert_eq!(fs::read(&alias).unwrap(), b"First guide");
        synchronize(&u, &new, first, false, branded).unwrap();
        synchronize(&u, &new, first, true, branded).unwrap();
        assert!(!alias.exists());
        fs::write(&alias, b"customer annotations").unwrap();
        synchronize(&u, &old, first, false, branded).unwrap();
        synchronize(&u, &old, first, true, branded).unwrap();
        assert_eq!(fs::read(&alias).unwrap(), b"customer annotations");
    }
}
