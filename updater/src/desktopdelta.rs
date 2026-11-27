use super::desktopdelta_http::{Discovery, Expired, Feed};
use crate::{
    atomic,
    manifest::{hash, matches, regular, verify, verify_receipt, Config, Manifest, MAX_FEED},
    Updater,
};
use anyhow::{bail, ensure, Context, Result};
use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};
use std::{
    collections::{HashMap, HashSet},
    fs::{self, File},
    io::Read,
    path::Path,
    time::{Duration, Instant},
};

struct Offer {
    discovery: Discovery,
    manifest: Manifest,
    bytes: Vec<u8>,
    receipt: Vec<u8>,
    digest: String,
    bootstrap: String,
}
fn get_offer(feed: &Feed, config: &Config) -> Result<Option<Offer>> {
    for attempt in 0..2 {
        let Some(d) = feed.discover(config)? else {
            return Ok(None);
        };
        let pair = (|| -> Result<_> {
            Ok((
                feed.metadata(&d.manifest_url)?,
                feed.metadata(&d.receipt_url)?,
            ))
        })();
        let (bytes, raw) = match pair {
            Err(e) if attempt == 0 && e.is::<Expired>() => continue,
            other => other?,
        };
        let m = verify(&bytes, config, true).context("release verification failed")?;
        let receipt = verify_receipt(&raw, config).context("receipt verification failed")?;
        let digest = format!("{:x}", Sha256::digest(&bytes));
        ensure!(
            m.schema == 2
                && d.release_id == m.release_id
                && d.version == m.version
                && m.channel == d.channel
                && m.product == d.product
                && receipt.manifest_sha256 == digest
                && receipt.release_id == m.release_id
                && receipt.sequence == m.sequence
                && receipt.version == m.version
                && receipt.platform == m.platform
                && receipt.source_commit == m.source_commit
                && receipt.product == m.product
                && receipt.channel == m.channel,
            "signed release identity mismatch"
        );
        return Ok(Some(Offer {
            discovery: d,
            manifest: m,
            bytes,
            receipt: raw,
            digest,
            bootstrap: receipt.bootstrap_sha256,
        }));
    }
    bail!("download address expired")
}
pub(crate) fn confirm_current(
    config: &Config,
    release_id: &str,
    manifest_sha256: &str,
) -> Result<bool> {
    confirm(&Feed::new(config)?, config, release_id, manifest_sha256)
}
fn confirm(feed: &Feed, config: &Config, id: &str, sha: &str) -> Result<bool> {
    Ok(get_offer(feed, config)?.is_some_and(|o| o.manifest.release_id == id && o.digest == sha))
}
#[derive(Serialize, Deserialize)]
#[serde(rename_all = "camelCase", deny_unknown_fields)]
struct Ready {
    schema_version: u32,
    product: String,
    channel: String,
    release_id: String,
    version: String,
    sequence: u64,
    manifest_sha256: String,
    intent: String,
}
fn bounded(path: &Path, limit: u64) -> Result<Vec<u8>> {
    ensure!(regular(path)?, "missing signed metadata");
    let mut bytes = Vec::new();
    File::open(path)?.take(limit + 1).read_to_end(&mut bytes)?;
    ensure!(bytes.len() as u64 <= limit, "metadata exceeds size limit");
    Ok(bytes)
}
fn existing(path: &Path) -> Result<Option<Ready>> {
    if !path.try_exists()? {
        return Ok(None);
    }
    Ok(Some(serde_json::from_slice(&bounded(path, 4096)?)?))
}
fn validate_ready(old: &Ready, offer: &Offer) -> Result<()> {
    ensure!(
        old.schema_version == 1
            && old.channel == offer.manifest.channel
            && old.product == offer.manifest.product
            && matches!(old.intent.as_str(), "deferred" | "restart-now"),
        "invalid staged marker"
    );
    ensure!(
        old.sequence <= offer.manifest.sequence,
        "older release rejected"
    );
    if old.sequence == offer.manifest.sequence || old.release_id == offer.manifest.release_id {
        ensure!(
            old.manifest_sha256 == offer.digest,
            "staged identity changed"
        );
    }
    Ok(())
}
fn write_ready(u: &Updater, offer: &Offer) -> Result<()> {
    // The caller holds operation.lock across the final compare and replacement.
    let path = u.path("state/staged-ready.json")?;
    if let Some(old) = existing(&path)? {
        validate_ready(&old, offer)?;
        if old.manifest_sha256 == offer.digest && old.intent == "deferred" {
            return Ok(());
        }
    }
    let m = &offer.manifest;
    let ready = Ready {
        schema_version: 1,
        product: m.product.clone(),
        channel: m.channel.clone(),
        release_id: m.release_id.clone(),
        version: m.version.clone(),
        sequence: m.sequence,
        manifest_sha256: offer.digest.clone(),
        intent: "deferred".into(),
    };
    atomic(&path, &serde_json::to_vec(&ready)?)
}
struct Progress {
    complete: u64,
    wire: u64,
    total: u64,
    start: Instant,
    last: Option<Instant>,
}
impl Progress {
    fn update(&mut self, position: u64, received: u64, force: bool) {
        self.wire += received;
        if !force
            && self
                .last
                .is_some_and(|t| t.elapsed() < Duration::from_millis(125))
        {
            return;
        }
        self.last = Some(Instant::now());
        let done = self.complete + position;
        println!(
            "{}",
            serde_json::json!({"status":"downloading","doneBytes":done,"totalBytes":self.total,
            "receivedBytes":self.wire,"bytesPerSecond":self.wire*1000/self.start.elapsed().as_millis().max(1) as u64})
        );
    }
}
pub(crate) fn stage_v3(u: &Updater) -> Result<&'static str> {
    let result = Feed::new(&u.config).and_then(|feed| stage_with(u, &feed));
    if let Err(e) = &result {
        // Only fixed categories reach the UI, never URLs, file paths or request parameters.
        let message = format!("{e:#}");
        let kind = if message.contains("server busy") {
            "busy"
        } else if message.contains("network") || message.contains("interrupted") {
            "network"
        } else if message.contains("space") {
            "disk"
        } else if message.contains("another update") {
            "locked"
        } else if message.contains("published") || message.contains("withdrawn") {
            "withdrawn"
        } else {
            "verification"
        };
        println!("{}", serde_json::json!({"status":"error","reason":kind}));
    }
    result
}
fn stage_with(u: &Updater, feed: &Feed) -> Result<&'static str> {
    let _operation = u.lock("operation", false)?;
    let config = &u.config;
    let state = u.state()?;
    // A live vote releases operation.lock while peer windows save. A crash or
    // an already-consumed marker must never prevent the next release.
    if let Some(old) = existing(&u.path("state/staged-ready.json")?)? {
        if old.intent == "restart-now"
            && old.sequence > state.highest_sequence
            && !state.rejected.contains(&old.release_id)
            && u.lock("update-choice", false).is_err()
        {
            return Ok("restart-pending");
        }
    }
    ensure!(state.pending.is_none(), "pending activation");
    let Some(mut offer) = get_offer(feed, config)? else {
        return Ok("no-release");
    };
    let active_bytes = bounded(
        &u.path(&format!("manifests/{}.json", state.active.id))?,
        MAX_FEED,
    )?;
    let active = verify(&active_bytes, config, false)?;
    ensure!(
        active.release_id == state.active.id
            && active.sequence == state.active.sequence
            && active.version == state.active.version,
        "active inventory mismatch"
    );
    if offer.manifest.sequence <= state.highest_sequence {
        ensure!(
            offer.manifest.sequence == state.active.sequence
                && offer.digest == format!("{:x}", Sha256::digest(&active_bytes)),
            "older release rejected"
        );
        return Ok("current");
    }
    let id = offer.manifest.release_id.clone();
    ensure!(
        id != state.active.id
            && !state.rejected.contains(&id)
            && !state.previous.as_ref().is_some_and(|r| r.id == id),
        "release id reused"
    );
    if let Some(old) = existing(&u.path("state/staged-ready.json")?)? {
        validate_ready(&old, &offer)?
    }
    let staging = format!("state/staging/{id}");
    let manifest_path = u.path(&format!("{staging}/manifest.json"))?;
    if manifest_path.try_exists()? {
        ensure!(
            bounded(&manifest_path, MAX_FEED)? == offer.bytes,
            "candidate identity changed"
        )
    }
    if hash(&u.path("税参谋2.0.exe")?)? != offer.bootstrap {
        return Ok("full-required");
    }
    let cache = u.path("state/downloads")?;
    fs::create_dir_all(&cache)?;
    let old: HashMap<_, _> = active.files.iter().map(|f| (f.path.as_str(), f)).collect();
    let old_hash: HashMap<_, _> = active
        .files
        .iter()
        .map(|f| (f.sha256.as_str(), f))
        .collect();
    let mut planned = HashSet::new();
    let mut missing = Vec::new();
    for asset in &offer.manifest.files {
        if old
            .get(asset.path.as_str())
            .is_some_and(|a| a.sha256 == asset.sha256 && a.size == asset.size)
            && matches(
                &u.path(&format!("versions/{}/{}", active.release_id, asset.path))?,
                asset,
            )?
        {
            continue;
        }
        if !planned.insert(asset.sha256.clone()) {
            continue;
        }
        let blob = u.path(&format!("state/downloads/{}.blob", asset.sha256))?;
        if matches(&blob, asset)? {
            continue;
        }
        if let Some(previous) = old_hash.get(asset.sha256.as_str()) {
            let original = u.path(&format!("versions/{}/{}", active.release_id, previous.path))?;
            if matches(&original, asset)? {
                let tmp = u.path(&format!("state/downloads/{}.part", asset.sha256))?;
                fs::copy(original, &tmp)?;
                File::options().write(true).open(&tmp)?.sync_all()?;
                ensure!(matches(&tmp, asset)?, "copied content changed");
                fs::rename(tmp, blob)?;
                continue;
            }
        }
        missing.push(asset.clone());
    }
    let total = missing.iter().map(|a| a.size).sum::<u64>();
    let mut needed = 0;
    for asset in &missing {
        let part = u.path(&format!("state/downloads/{}.part", asset.sha256))?;
        let have = if regular(&part)? {
            fs::metadata(part)?.len().min(asset.size)
        } else {
            0
        };
        needed += asset.size - have;
    }
    ensure!(
        fs2::available_space(&cache)? >= needed + 64 * 1024 * 1024,
        "insufficient disk space"
    );
    let mut progress = Progress {
        complete: 0,
        wire: 0,
        total,
        start: Instant::now(),
        last: None,
    };
    progress.update(0, 0, true);
    for asset in missing {
        let path = format!("state/downloads/{}", asset.sha256);
        let part = u.path(&format!("{path}.part"))?;
        let etag = u.path(&format!("{path}.etag"))?;
        let mut refresh = 0;
        loop {
            let result = feed.fetch(&offer.discovery, &asset, &part, &etag, &mut |offset, n| {
                progress.update(offset, n, false)
            });
            if result.as_ref().is_err_and(|e| e.is::<Expired>()) && refresh < 1 {
                let next = get_offer(feed, config)?.context("release withdrawn")?;
                ensure!(next.digest == offer.digest, "published candidate changed");
                offer = next;
                refresh += 1;
                continue;
            }
            result?;
            break;
        }
        fs::rename(&part, u.path(&format!("{path}.blob"))?)?;
        if etag.try_exists()? {
            fs::remove_file(etag)?
        }
        progress.complete += asset.size;
        progress.update(0, 0, true);
    }
    ensure!(
        confirm(feed, config, &id, &offer.digest)?,
        "release no longer published"
    );
    atomic(&manifest_path, &offer.bytes)?;
    atomic(&u.path(&format!("{staging}/receipt.json"))?, &offer.receipt)?;
    write_ready(u, &offer)?;
    println!(
        "{}",
        serde_json::json!({"status":"ready","manifestSha256":offer.digest,"receivedBytes":progress.wire})
    );
    Ok("staged")
}

#[cfg(test)]
#[path = "desktopdelta_tests.rs"]
mod tests;
