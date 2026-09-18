//! Offline publisher. Never ship this executable or the signing seed to customers.
use anyhow::{ensure, Context, Result};
use base64::{engine::general_purpose::STANDARD, Engine};
use caishui_updater::{atomic, manifest::*, State};
use ed25519_dalek::{Signer, SigningKey};
use std::{collections::BTreeMap, fs, path::Path};

fn run(args: &[String]) -> Result<()> {
    match args.first().map(String::as_str) {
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
