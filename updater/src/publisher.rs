//! Offline publisher. Never ship this executable or the signing seed to customers.
use anyhow::{ensure, Context, Result};
use base64::{engine::general_purpose::STANDARD, Engine};
use caishui_updater::{atomic, manifest::*, State};
use ed25519_dalek::{Signer, SigningKey};
use std::{collections::{BTreeMap, BTreeSet}, fs, io::{Read, Seek, SeekFrom, Write},
    path::Path, process::{Command, Stdio}};

// The controlled signer accepts the key id as argv[1], reads the raw payload
// on stdin and writes exactly 64 raw Ed25519 signature bytes to stdout.
fn signed(payload: Vec<u8>, config: &Config, key_id: &str, mode: &str, signer: &str) -> Result<Vec<u8>> {
    ensure!(config.public_keys.contains_key(key_id), "untrusted key id");
    let signature = match mode {
        "--test-seed" if config.channel == "test" => {
            let raw: [u8; 32] = STANDARD.decode(fs::read_to_string(signer)?.trim())?.try_into()
                .map_err(|_| anyhow::anyhow!("invalid test key"))?;
            SigningKey::from_bytes(&raw).sign(&payload).to_bytes().to_vec()
        }
        "--signer" => {
            ensure!(Path::new(signer).is_absolute(), "use an absolute controlled signer path");
            let mut child = Command::new(signer).arg(key_id).stdin(Stdio::piped()).stdout(Stdio::piped()).spawn()?;
            child.stdin.take().context("signer stdin")?.write_all(&payload)?;
            let result = child.wait_with_output()?;
            ensure!(result.status.success() && result.stdout.len() == 64, "controlled signer failed");
            result.stdout
        }
        _ => anyhow::bail!("expected --signer or test-channel --test-seed"),
    };
    Ok(serde_json::to_vec(&Envelope { key_id:key_id.into(), payload:STANDARD.encode(payload),
        signature:STANDARD.encode(signature) })?)
}

fn inventory(root: &Path, dir: &Path, names: &mut BTreeSet<String>) -> Result<()> {
    for entry in fs::read_dir(dir)? {
        let path = entry?.path();
        let relative = path.strip_prefix(root)?.to_str().context("non UTF-8 path")?.replace(std::path::MAIN_SEPARATOR, "/");
        let path = ensure_no_links(root, &relative)?;
        if regular(&path)? {
            names.insert(relative);
        } else {
            ensure!(path.is_dir(), "nonregular payload member");
            inventory(root, &path, names)?;
        }
    }
    Ok(())
}

fn publish_manifest(args: &[String]) -> Result<()> {
    ensure!(args.len() == 8, "manifest <versioned-root> <candidate.json> <new-feed-directory> <config> <key-id> <--test-seed|--signer> <path>");
    let payload = Path::new(&args[1]);
    let candidate: Manifest = serde_json::from_slice(&fs::read(&args[2])?)?;
    let config: Config = serde_json::from_slice(&fs::read(&args[4])?)?;
    ensure!(candidate.schema == 2, "expected P0.1 schema");
    validate(&candidate, &config, true)?;
    let envelope = signed(serde_json::to_vec(&candidate)?, &config, &args[5], &args[6], &args[7])?;
    verify(&envelope, &config, true)?;
    let mut actual = BTreeSet::new();
    inventory(payload, payload, &mut actual)?;
    ensure!(actual == candidate.files.iter().map(|f| f.path.clone()).collect(), "candidate inventory differs from staged files");

    let output = Path::new(&args[3]);
    ensure!(!output.try_exists()?, "feed must be new");
    let temp = output.with_file_name(format!(".publish-{}", std::process::id()));
    fs::create_dir(&temp)?;
    let result = (|| -> Result<()> {
        let blobs = temp.join("blobs");
        fs::create_dir(&blobs)?;
        for asset in &candidate.files {
            let source = ensure_no_links(payload, &asset.path)?;
            ensure!(matches(&source, asset)?, "changed payload: {}", asset.path);
            let blob = blobs.join(&asset.sha256);
            if !blob.try_exists()? {
                fs::copy(source, &blob)?;
                ensure!(matches(&blob, asset)?, "blob verification failed");
            }
        }
        fs::write(temp.join("manifest.json"), envelope)?;
        fs::rename(&temp, output)?;
        Ok(())
    })();
    if result.is_err() { let _ = fs::remove_dir_all(&temp); }
    result
}

fn pe(path: &Path) -> Result<()> {
    ensure!(regular(path)?, "missing PE");
    let mut file = fs::File::open(path)?;
    let mut header = [0u8; 64];
    file.read_exact(&mut header)?;
    ensure!(&header[..2] == b"MZ", "missing DOS header");
    file.seek(SeekFrom::Start(u32::from_le_bytes(header[60..64].try_into()?) as u64))?;
    let mut magic = [0u8; 4];
    file.read_exact(&mut magic)?;
    ensure!(magic == *b"PE\0\0", "missing PE header");
    Ok(())
}

fn publish_receipt(args: &[String]) -> Result<()> {
    ensure!(args.len() == 9, "receipt <manifest> <installer.exe> <bootstrap.exe> <new-receipt.json> <config> <key-id> <--test-seed|--signer> <path>");
    let config: Config = serde_json::from_slice(&fs::read(&args[5])?)?;
    let bytes = fs::read(&args[1])?;
    let m = verify(&bytes, &config, true)?;
    ensure!(m.schema == 2, "expected P0.1 manifest");
    let installer = Path::new(&args[2]);
    let bootstrap = Path::new(&args[3]);
    pe(installer)?;
    pe(bootstrap)?;
    use sha2::{Sha256, Digest};
    let r = ReleaseReceipt { schema:1, kind:"release-receipt".into(), product:m.product,
        channel:m.channel, platform:m.platform, version:m.version, release_id:m.release_id,
        sequence:m.sequence, source_commit:m.source_commit, manifest_sha256:format!("{:x}", Sha256::digest(bytes)),
        installer_sha256:hash(installer)?, installer_bytes:installer.metadata()?.len(), bootstrap_sha256:hash(bootstrap)? };
    let bytes = signed(serde_json::to_vec(&r)?, &config, &args[6], &args[7], &args[8])?;
    verify_receipt(&bytes, &config)?;
    let mut file = fs::OpenOptions::new().write(true).create_new(true).open(&args[4])?;
    file.write_all(&bytes)?;
    file.sync_all()?;
    Ok(())
}

fn run(args: &[String]) -> Result<()> {
    match args.first().map(String::as_str) {
        Some("manifest") => return publish_manifest(args),
        Some("receipt") => return publish_receipt(args),
        Some("patches") => {
            ensure!(args.len() >= 4, "patches <absolute-python> <absolute-produce-release-patches.py> <options>");
            let python = Path::new(&args[1]);
            let tool = Path::new(&args[2]);
            ensure!(python.is_absolute() && python.is_file() && tool.is_absolute() && tool.is_file(),
                "publisher interpreter and tool must be existing absolute paths");
            // An independently pinned service-side codec is shared with the importer.
            // The offline publisher passes arguments directly; it does not read the signing seed.
            let result = Command::new(python).arg("-B").arg(tool).args(&args[3..])
                .status().context("start offline patch publisher")?;
            ensure!(result.success(), "patch publisher did not complete");
            return Ok(());
        }
        Some("verify") => {
            ensure!(args.len() == 4, "verify <manifest|receipt> <envelope> <config>");
            let config = serde_json::from_slice(&fs::read(&args[3])?)?;
            let bytes = fs::read(&args[2])?;
            match args[1].as_str() {
                "manifest" => { verify(&bytes, &config, true)?; }
                "receipt" => { verify_receipt(&bytes, &config)?; }
                _ => anyhow::bail!("unknown envelope kind"),
            }
        }
        Some("keygen") => {
            ensure!(
                args.len() == 3,
                "keygen <new-secret-path> <new-public-path>"
            );
            let mut bytes = [0u8; 32];
            getrandom::fill(&mut bytes)
                .map_err(|_| anyhow::anyhow!("OS randomness unavailable"))?;
            let key = SigningKey::from_bytes(&bytes);
            use std::io::Write;
            let mut secret = fs::OpenOptions::new()
                .write(true)
                .create_new(true)
                .open(&args[1])?;
            secret.write_all(STANDARD.encode(bytes).as_bytes())?;
            secret.sync_all()?;
            let mut public = fs::OpenOptions::new()
                .write(true)
                .create_new(true)
                .open(&args[2])?;
            public.write_all(STANDARD.encode(key.verifying_key().as_bytes()).as_bytes())?;
        }
        Some("publish") => {
            ensure!(args.len() == 9, "publish <payload> <new-feed-dir> <secret-path> <key-id> <sequence> <release-id> <version> <channel>");
            let payload = Path::new(&args[1]);
            let output = Path::new(&args[2]);
            ensure!(!output.exists(), "feed output must be new");
            let receipt: serde_json::Value =
                serde_json::from_slice(&fs::read(payload.join("package-manifest.json"))?)?;
            let inventory = receipt["files"]
                .as_object()
                .context("missing curated package inventory")?;
            let mut files = Vec::new();
            for (name, expected) in inventory {
                let source = ensure_no_links(payload, name)?;
                ensure!(regular(&source)?, "missing package file");
                let sha256 = hash(&source)?;
                ensure!(
                    expected.as_str() == Some(&sha256),
                    "curated payload hash mismatch: {name}"
                );
                files.push(Asset {
                    path: name.clone(),
                    sha256,
                    size: source.metadata()?.len(),
                });
            }
            let secret: [u8; 32] = STANDARD
                .decode(fs::read_to_string(&args[3])?.trim())?
                .try_into()
                .map_err(|_| anyhow::anyhow!("invalid secret file"))?;
            let key = SigningKey::from_bytes(&secret);
            let mut public_keys = BTreeMap::new();
            public_keys.insert(
                args[4].clone(),
                STANDARD.encode(key.verifying_key().as_bytes()),
            );
            let config = Config {
                product: "caishui-analysis".into(),
                channel: args[8].clone(),
                feed: "https://example.invalid/releases/".into(),
                public_keys,
            };
            let m = Manifest {
                schema: 1,
                product: config.product.clone(),
                channel: config.channel.clone(),
                platform: "windows-x64".into(),
                sequence: args[5].parse()?,
                release_id: args[6].clone(),
                version: args[7].clone(),
                min_updater: 1,
            source_commit: String::new(),
                expires_at: now() + 90 * 86400,
                files,
            };
            validate(&m, &config, true)?;
            fs::create_dir_all(output.join("blobs"))?;
            for file in &m.files {
                let target = output.join("blobs").join(&file.sha256);
                if !target.exists() {
                    fs::copy(payload.join(&file.path), target)?;
                }
            }
            let bytes = serde_json::to_vec(&m)?;
            let envelope = Envelope {
                key_id: args[4].clone(),
                payload: STANDARD.encode(&bytes),
                signature: STANDARD.encode(key.sign(&bytes).to_bytes()),
            };
            atomic(&output.join("feed.json"), &serde_json::to_vec(&envelope)?)?;
            atomic(
                &output.join("update-config.json"),
                &serde_json::to_vec_pretty(&config)?,
            )?;
            let state = State {
                active: (&m).into(),
                previous: None,
                staged: None,
                pending: None,
                highest_sequence: m.sequence,
                rejected: Vec::new(),
                notice: "installed".into(),
            };
            atomic(
                &output.join("initial-state.json"),
                &serde_json::to_vec_pretty(&state)?,
            )?;
            println!(
                "{}",
                serde_json::json!({"files":m.files.len(), "sequence":m.sequence,"release":m.release_id})
            );
        }
        _ => anyhow::bail!("expected keygen or publish"),
    }
    Ok(())
}
fn main() {
    if let Err(error) = run(&std::env::args().skip(1).collect::<Vec<_>>()) {
        eprintln!("{error}");
        std::process::exit(1);
    }
}
