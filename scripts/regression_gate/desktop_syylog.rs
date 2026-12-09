#[cfg(test)]
#[test]
fn field_retains_only_legacy_analysis_logs_without_overwriting() {
    use crate::{Config, Release, Updater};
    use std::{collections::BTreeMap, fs};
    let tmp = tempfile::tempdir().unwrap();
    let updater = Updater {
        root: tmp.path().to_path_buf(),
        config: Config {
            product: "qa".into(), channel: "test".into(), feed: "local:feed".into(),
            public_keys: BTreeMap::new(),
        },
    };
    for build in [1208, 1209] {
        let release = Release {
            id: format!("r{build}"), version: format!("2.0.0.{build}"), sequence: build,
        };
        let input = tmp.path().join("versions").join(&release.id).join("program/syylog");
        let retained = tmp.path().join("state/retained-logs").join(&release.id);
        fs::create_dir_all(&input).unwrap();
        fs::create_dir_all(&retained).unwrap();
        let moved = "20261208_bsyycw.log";
        let conflict = "20261207_bsyycw.log";
        fs::write(input.join(moved), b"synthetic first").unwrap();
        fs::write(input.join(conflict), b"synthetic second").unwrap();
        fs::write(input.join("unrelated.txt"), b"unrelated").unwrap();
        fs::write(retained.join(conflict), b"must survive").unwrap();
        updater.preserve_old_logs(&release).unwrap();
        updater.preserve_old_logs(&release).unwrap();
        assert_eq!(fs::read(input.join("unrelated.txt")).unwrap(), b"unrelated");
        assert_eq!(fs::read(input.join(conflict)).unwrap(), b"synthetic second");
        assert_eq!(fs::read(retained.join(conflict)).unwrap(), b"must survive");
        if build == 1208 {
            assert_eq!(fs::read(retained.join(moved)).unwrap(), b"synthetic first");
            assert!(!input.join(moved).exists());
        } else {
            assert_eq!(fs::read(input.join(moved)).unwrap(), b"synthetic first");
            assert!(!retained.join(moved).exists());
        }
    }
}
