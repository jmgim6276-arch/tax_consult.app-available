#![cfg(feature = "local-source")]
use base64::{engine::general_purpose::STANDARD, Engine};
use caishui_updater::{atomic, manifest::*, Release, State, Updater};
use ed25519_dalek::{Signer, SigningKey};
use std::{collections::BTreeMap, fs, path::Path};
use tempfile::TempDir;

struct Fixture {
    _temp: TempDir,
    updater: Updater,
    key: SigningKey,
    old: Manifest,
}
fn write(root: &Path, name: &str, bytes: &[u8]) {
    let path = root.join(name);
    fs::create_dir_all(path.parent().unwrap()).unwrap();
    fs::write(path, bytes).unwrap();
}
fn signed(key: &SigningKey, manifest: &Manifest) -> Vec<u8> {
    let payload = serde_json::to_vec(manifest).unwrap();
    serde_json::to_vec(&Envelope {
        key_id: "fixture".into(),
        signature: STANDARD.encode(key.sign(&payload).to_bytes()),
        payload: STANDARD.encode(payload),
    })
    .unwrap()
}
impl Fixture {
    fn new() -> Self {
        let temp = tempfile::tempdir().unwrap();
        let root = temp.path().join("中文 空格 安装");
        fs::create_dir(&root).unwrap();
        // This deterministic seed exists only in tests, never production configuration.
        let key = SigningKey::from_bytes(&[7u8; 32]);
        let mut public_keys = BTreeMap::new();
        public_keys.insert(
            "fixture".into(),
            STANDARD.encode(key.verifying_key().as_bytes()),
        );
        let config = Config {
            product: "test".into(),
            channel: "test".into(),
            feed: "local:feed".into(),
            public_keys,
        };
        write(
            &root,
            "update-config.json",
            &serde_json::to_vec(&config).unwrap(),
        );
        write(
            &root,
            "versions/r1/caishui-ui-shell.exe",
            b"baseline fixture",
        );
        let asset = Asset {
            path: APP.into(),
            size: 16,
            sha256: hash(&root.join("versions/r1/caishui-ui-shell.exe")).unwrap(),
        };
        let old = Manifest {
            schema: 1,
            product: "test".into(),
            channel: "test".into(),
            platform: "windows-x64".into(),
            sequence: 1,
            release_id: "r1".into(),
            version: "1".into(),
            min_updater: 1,
            source_commit: String::new(),
            expires_at: now() + 600,
            files: vec![asset],
        };
        write(&root, "manifests/r1.json", &signed(&key, &old));
        let updater = Updater::open(&root).unwrap();
        updater
            .save(&State {
                active: Release::from(&old),
                previous: None,
                staged: None,
                pending: None,
                highest_sequence: 1,
                rejected: vec![],
                notice: "installed".into(),
            })
            .unwrap();
        Self {
            _temp: temp,
            updater,
            key,
            old,
        }
    }
    fn feed(&self, bytes: &[u8]) -> Manifest {
        let mut m = self.old.clone();
        m.sequence = 2;
        m.release_id = "r2".into();
        m.version = "2".into();
        write(&self.updater.root, "new.bin", bytes);
        m.files[0].size = bytes.len() as u64;
        m.files[0].sha256 = hash(&self.updater.root.join("new.bin")).unwrap();
        write(
            &self.updater.root,
            &format!("feed/blobs/{}", m.files[0].sha256),
            bytes,
        );
        write(&self.updater.root, "feed/feed.json", &signed(&self.key, &m));
        m
    }
}
#[test]
fn rejects_tampering_unknown_key_wrong_target_and_expiry() {
    let f = Fixture::new();
    let mut m = f.feed(b"new version");
    let mut envelope: Envelope = serde_json::from_slice(&signed(&f.key, &m)).unwrap();
    envelope.payload = STANDARD.encode(b"tampered");
    assert!(verify(
        &serde_json::to_vec(&envelope).unwrap(),
        &f.updater.config,
        true
    )
    .is_err());
    envelope.key_id = "unknown".into();
    assert!(verify(
        &serde_json::to_vec(&envelope).unwrap(),
        &f.updater.config,
        true
    )
    .is_err());
    m.channel = "production".into();
    assert!(verify(&signed(&f.key, &m), &f.updater.config, true).is_err());
    m.channel = "test".into();
    m.expires_at = now() - 1;
    assert!(verify(&signed(&f.key, &m), &f.updater.config, true).is_err());
    m.expires_at = now() + 600;
    m.min_updater = 999;
    assert!(verify(&signed(&f.key, &m), &f.updater.config, true).is_err());
}
#[test]
fn rejects_windows_path_aliases_and_conflicts() {
    for path in [
        "../escape",
        "/absolute",
        "C:/evil",
        "dir\\evil",
        "file:ads",
        "COM1.txt",
        "lpt²",
        "dir/.",
        "dir/name.",
        "dir/name ",
        "a//b",
    ] {
        assert!(safe_path(path).is_err(), "{path}");
    }
    safe_path("文库/中文 文件.docx").unwrap();
    let f = Fixture::new();
    let mut m = f.old.clone();
    let mut duplicate = m.files[0].clone();
    duplicate.path = APP.to_uppercase();
    m.files.push(duplicate);
    assert!(validate(&m, &f.updater.config, true).is_err());
    m.files.pop();
    let mut collision = m.files[0].clone();
    collision.path = format!("{APP}/x");
    m.files.push(collision);
    assert!(validate(&m, &f.updater.config, true).is_err());
}
#[test]
fn stages_without_switching_and_rejects_failed_startup() {
    let f = Fixture::new();
    f.feed(b"not a valid executable");
    assert_eq!(f.updater.stage().unwrap(), "staged");
    let state = f.updater.state().unwrap();
    assert_eq!(state.active.id, "r1");
    assert_eq!(state.staged.unwrap().id, "r2");
    assert!(f.updater.apply().is_err());
    let state = f.updater.state().unwrap();
    assert_eq!(state.active.id, "r1");
    assert!(state.staged.is_none());
    assert!(state.pending.is_none());
    assert!(state.rejected.contains(&"r2".into()));
    assert_eq!(state.highest_sequence, 2);
    assert!(f.updater.stage().is_err());
}
#[test]
fn resumes_download_and_keeps_active_on_interruption() {
    let f = Fixture::new();
    let m = f.feed(b"resumable-new-application");
    let blob = format!("feed/blobs/{}", m.files[0].sha256);
    write(&f.updater.root, &blob, b"resumable-");
    assert!(f.updater.stage().is_err());
    assert_eq!(f.updater.state().unwrap().active.id, "r1");
    let partial = f
        .updater
        .root
        .join(format!("downloads/{}.part", m.files[0].sha256));
    assert_eq!(fs::metadata(&partial).unwrap().len(), 10);
    write(&f.updater.root, &blob, b"resumable-new-application");
    assert_eq!(f.updater.stage().unwrap(), "staged");
    assert_eq!(
        fs::read(f.updater.root.join("versions/r2/caishui-ui-shell.exe")).unwrap(),
        b"resumable-new-application"
    );
}
#[test]
fn rejects_corrupt_download_and_preserves_customer_data() {
    let f = Fixture::new();
    let m = f.feed(b"signed bytes");
    write(
        &f.updater.root,
        "reports/customer-sentinel.txt",
        b"must remain local",
    );
    write(
        &f.updater.root,
        &format!("feed/blobs/{}", m.files[0].sha256),
        b"wrong! bytes",
    );
    assert!(f.updater.stage().is_err());
    assert_eq!(f.updater.state().unwrap().active.id, "r1");
    assert_eq!(
        fs::read(f.updater.root.join("reports/customer-sentinel.txt")).unwrap(),
        b"must remain local"
    );
}
#[test]
fn locks_block_activation_but_allow_background_staging() {
    let f = Fixture::new();
    f.feed(b"new");
    let lock = f.updater.lock("running", true).unwrap();
    assert_eq!(f.updater.stage().unwrap(), "staged");
    assert!(f.updater.apply().is_err());
    drop(lock);
    let operation = f.updater.lock("operation", false).unwrap();
    assert!(f.updater.stage().is_err());
    drop(operation);
}
#[test]
fn interrupted_activation_recovers_without_replaying_candidate() {
    let f = Fixture::new();
    let m = f.feed(b"new");
    let mut state = f.updater.state().unwrap();
    state.pending = Some((&m).into());
    state.staged = Some((&m).into());
    state.highest_sequence = 2;
    f.updater.save(&state).unwrap();
    f.updater.apply().unwrap();
    let state = f.updater.state().unwrap();
    assert_eq!(state.active.id, "r1");
    assert!(state.pending.is_none());
    assert!(state.rejected.contains(&"r2".into()));
    assert_eq!(state.highest_sequence, 2);
}
#[test]
fn cannot_reuse_release_id_after_partial_download() {
    let f = Fixture::new();
    let m = f.feed(b"first");
    fs::remove_file(
        f.updater
            .root
            .join(format!("feed/blobs/{}", m.files[0].sha256)),
    )
    .unwrap();
    assert!(f.updater.stage().is_err());
    f.feed(b"different");
    assert!(f
        .updater
        .stage()
        .unwrap_err()
        .to_string()
        .contains("already used"));
}
#[test]
fn reuses_only_verified_files_and_atomic_state_survives_replacement() {
    let f = Fixture::new();
    let m = f.feed(b"baseline fixture");
    fs::remove_file(
        f.updater
            .root
            .join(format!("feed/blobs/{}", m.files[0].sha256)),
    )
    .unwrap();
    assert_eq!(f.updater.stage().unwrap(), "staged");
    assert!(f.updater.state().unwrap().notice.contains("downloaded 0"));
    let path = f.updater.root.join("atomic.json");
    atomic(&path, b"old").unwrap();
    atomic(&path, b"new").unwrap();
    assert_eq!(fs::read(path).unwrap(), b"new");
}
#[test]
fn uninstall_removes_only_authenticated_unchanged_assets() {
    let f = Fixture::new();
    f.feed(b"new version");
    f.updater.stage().unwrap();
    write(
        &f.updater.root,
        "versions/r2/customer-report.txt",
        b"customer-owned",
    );
    write(&f.updater.root, "reports/customer.txt", b"outside-version");
    f.updater.uninstall().unwrap();
    assert!(!f
        .updater
        .root
        .join("versions/r2/caishui-ui-shell.exe")
        .exists());
    assert!(f
        .updater
        .root
        .join("versions/r2/customer-report.txt")
        .exists());
    assert!(f.updater.root.join("reports/customer.txt").exists());
}
