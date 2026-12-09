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
    patches: Option<crate::patch::Index>,
}
fn get_offer(feed: &Feed, config: &Config) -> Result<Option<Offer>> {
    offer_for(feed, config, None)
}
fn offer_for(feed: &Feed, config: &Config, active: Option<&[u8]>) -> Result<Option<Offer>> {
    for attempt in 0..2 {
        let Some(d) = feed.discover(config)? else {
            return Ok(None);
        };
        if d.launch_update_policy.as_deref() == Some("skip") {
            return Ok(None);
        }
        let mut patches = None;
        let pair = (|| -> Result<_> {
            let raw = feed.metadata(&d.receipt_url)?;
            let signed = verify_receipt(&raw, config)?;
            ensure!(
                signed.release_id == d.release_id
                    && signed.version == d.version
                    && d.sequence.is_none_or(|s| s == signed.sequence)
                    && d.manifest_sha256
                        .as_ref()
                        .is_none_or(|s| s == &signed.manifest_sha256)
                    && d.bootstrap_sha256
                        .as_ref()
                        .is_none_or(|s| s == &signed.bootstrap_sha256),
                "inconsistent release metadata"
            );
            if let (Some(_), Some(url)) = (active, &d.patches_url) {
                patches = feed.metadata(url).ok().and_then(|b| {
                    crate::patch::Index::read(
                        &b,
                        config,
                        &d.release_id,
                        signed.sequence,
                        &signed.manifest_sha256,
                    )
                    .ok()
                });
            }
            let restored = patches
                .as_ref()
                .zip(active)
                .and_then(|(p, bytes)| p.restore_manifest(bytes).ok());
            let bytes = match restored {
                Some(b) => b,
                None => feed.metadata(&d.manifest_url)?,
            };
            Ok((bytes, raw))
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
            patches,
        }));
    }
    bail!("download address expired")
}
pub(super) fn confirm(feed: &Feed, config: &Config, id: &str, sha: &str) -> Result<bool> {
    confirm_policy(feed, config, id, sha, false)
}
pub(super) fn confirm_policy(
    feed: &Feed,
    config: &Config,
    id: &str,
    sha: &str,
    automatic: bool,
) -> Result<bool> {
    let Some(d) = feed.discover(config)? else {
        return Ok(false);
    };
    // Pausing optional updates is reversible. Do not mark this release withdrawn.
    ensure!(
        d.launch_update_policy.as_deref() != Some("skip")
            && (!automatic || d.launch_update_policy.as_deref() == Some("auto")),
        "automatic activation paused"
    );
    if let Some(digest) = d.manifest_sha256 {
        return Ok(d.release_id == id && digest == sha);
    }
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
    positions: HashMap<String, u64>,
    complete: u64,
    wire: u64,
    total: u64,
    start: Instant,
    last: Option<Instant>,
}
type Meter = std::sync::Mutex<Progress>;
struct Transfer<'a> {
    key: &'a str,
    size: u64,
    meter: &'a Meter,
}
impl Transfer<'_> {
    fn update(&mut self, position: u64, received: u64, force: bool) {
        let mut p = self.meter.lock().unwrap_or_else(|e| e.into_inner());
        p.positions
            .insert(self.key.to_owned(), position.min(self.size));
        p.wire += received;
        if !force
            && p.last
                .is_some_and(|t| t.elapsed() < Duration::from_millis(125))
        {
            return;
        }
        p.last = Some(Instant::now());
        let done = p.complete + p.positions.values().sum::<u64>();
        println!(
            "{}",
            serde_json::json!({"status":"downloading","doneBytes":done,"totalBytes":p.total,
            "receivedBytes":p.wire,"bytesPerSecond":p.wire*1000/p.start.elapsed().as_millis().max(1) as u64})
        );
    }
    fn finish(&mut self) {
        self.update(self.size, 0, true);
        let mut p = self.meter.lock().unwrap_or_else(|e| e.into_inner());
        p.positions.remove(self.key);
        p.complete += self.size;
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
    let active_bytes = bounded(
        &u.path(&format!("manifests/{}.json", state.active.id))?,
        MAX_FEED,
    )?;
    let Some(offer) = offer_for(feed, config, Some(&active_bytes))? else {
        return Ok("no-release");
    };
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
    let actual = crate::inventory::Tree::scan(u.path(&format!("versions/{}", active.release_id))?)?;
    let index =
        crate::inventory::Index::load(u, &active.release_id, &crate::patch::digest(&active_bytes));
    let mut planned = HashSet::new();
    let mut missing = Vec::new();
    for asset in &offer.manifest.files {
        if old
            .get(asset.path.as_str())
            .is_some_and(|a| a.sha256 == asset.sha256 && a.size == asset.size)
            && actual.reusable(asset, index.as_ref())?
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
    let meter = Meter::new(Progress {
        positions: HashMap::new(),
        complete: 0,
        wire: 0,
        total,
        start: Instant::now(),
        last: None,
    });
    // A bounded shared connection pool multiplexes the staged objects. Each worker
    // owns one digest's temporary files. Large patches have a bounded memory peak.
    let slots = if missing.iter().any(|a| a.size > 32 * 1024 * 1024) {
        1
    } else {
        3
    };
    std::thread::scope(|scope| -> Result<()> {
        let mut jobs = Vec::new();
        let (offer, active, meter) = (&offer, &active, &meter);
        for group in missing.chunks(missing.len().div_ceil(slots).max(1)) {
            jobs.push(scope.spawn(move || -> Result<()> {
                for asset in group {
                    fetch_asset(u, feed, offer, active, asset, meter)?;
                }
                Ok(())
            }));
        }
        for job in jobs {
            job.join()
                .map_err(|_| anyhow::anyhow!("transfer worker interrupted"))??;
        }
        Ok(())
    })?;
    ensure!(
        confirm(feed, config, &id, &offer.digest)?,
        "release no longer published"
    );
    atomic(&manifest_path, &offer.bytes)?;
    atomic(&u.path(&format!("{staging}/receipt.json"))?, &offer.receipt)?;
    write_ready(u, &offer)?;
    println!(
        "{}",
        serde_json::json!({"status":"ready","manifestSha256":offer.digest,"receivedBytes":meter.lock().unwrap_or_else(|e|e.into_inner()).wire})
    );
    Ok("staged")
}

fn fetch_asset(
    u: &Updater,
    feed: &Feed,
    offer: &Offer,
    active: &Manifest,
    asset: &crate::manifest::Asset,
    meter: &Meter,
) -> Result<()> {
    let path = format!("state/downloads/{}", asset.sha256);
    let part = u.path(&format!("{path}.part"))?;
    let etag = u.path(&format!("{path}.etag"))?;
    let mut progress = Transfer {
        key: &asset.sha256,
        size: asset.size,
        meter,
    };
    if !accelerated(u, feed, offer, active, asset, &part, &mut progress)? {
        let mut transfer = |d: &Discovery| {
            feed.fetch(d, asset, &part, &etag, &mut |offset, n| {
                progress.update(offset, n, false)
            })
        };
        if let Err(e) = transfer(&offer.discovery) {
            if !e.is::<Expired>() {
                return Err(e);
            }
            let refreshed = get_offer(feed, &u.config)?.context("release withdrawn")?;
            ensure!(
                refreshed.digest == offer.digest,
                "published candidate changed"
            );
            transfer(&refreshed.discovery)?;
        }
    }
    fs::rename(part, u.path(&format!("{path}.blob"))?)?;
    if etag.try_exists()? {
        fs::remove_file(etag)?;
    }
    progress.finish();
    Ok(())
}

fn accelerated(
    u: &Updater,
    feed: &Feed,
    offer: &Offer,
    active: &Manifest,
    asset: &crate::manifest::Asset,
    output: &Path,
    progress: &mut Transfer<'_>,
) -> Result<bool> {
    use crate::patch::{self, MAX_PATCH_FILE};
    use std::io::Write;
    if asset.size > MAX_PATCH_FILE || asset.size == 0 {
        return Ok(false);
    }
    let patch = offer.patches.as_ref().and_then(|set| {
        set.patches.iter().find(|p| {
            p.path == asset.path
                && p.to_size == asset.size
                && p.to_sha256 == asset.sha256
                && active.files.iter().any(|old| {
                    old.path == asset.path && old.size == p.from_size && old.sha256 == p.from_sha256
                })
        })
    });
    let patched = (|| -> Result<Vec<u8>> {
        let p = patch.context("no applicable patch")?;
        let url = feed.object_url(
            offer
                .discovery
                .patch_url_template
                .as_ref()
                .context("no patch route")?,
            "{patch_sha256}",
            &p.patch_sha256,
        )?;
        let part = u.path(&format!("state/downloads/{}.patch.part", p.patch_sha256))?;
        let tag = u.path(&format!("state/downloads/{}.patch.etag", p.patch_sha256))?;
        let obj = crate::manifest::Asset {
            path: asset.path.clone(),
            size: p.patch_size,
            sha256: p.patch_sha256.clone(),
        };
        feed.fetch_object(url, &obj, &part, &tag, &mut |offset, n| {
            progress.update(offset, n, false)
        })?;
        let old = bounded(
            &u.version_file(&active.release_id, &asset.path)?,
            p.from_size,
        )?;
        ensure!(patch::digest(&old) == p.from_sha256, "changed patch base");
        let out = patch::apply(&old, &bounded(&part, p.patch_size)?, asset.size)?;
        ensure!(
            patch::digest(&out) == asset.sha256,
            "reconstructed content mismatch"
        );
        Ok(out)
    })();
    let out = match patched {
        Ok(bytes) => bytes,
        Err(_) => {
            let Some(template) = offer.discovery.zstd_blob_url_template.as_ref() else {
                return Ok(false);
            };
            let compressed = (|| -> Result<Vec<u8>> {
                let url = feed.object_url(template, "{sha256}", &asset.sha256)?;
                let wire = u.path(&format!("state/downloads/{}.zst.part", asset.sha256))?;
                let tag = u.path(&format!("state/downloads/{}.zst.meta", asset.sha256))?;
                let data =
                    feed.compressed(url, asset.size + 128 * 1024, &wire, &tag, &mut |count| {
                        progress.update(0, count, false)
                    })?;
                let decoded = patch::inflate(&data, asset.size).and_then(|out| {
                    ensure!(
                        patch::digest(&out) == asset.sha256,
                        "compressed content mismatch"
                    );
                    Ok(out)
                });
                let _ = fs::remove_file(&wire);
                let _ = fs::remove_file(&tag);
                decoded
            })();
            let Ok(bytes) = compressed else {
                return Ok(false);
            };
            bytes
        }
    };
    let mut f = File::create(output)?;
    f.write_all(&out)?;
    f.sync_all()?;
    Ok(true)
}
#[cfg(test)]
#[path = "desktopdelta_tests.rs"]
mod tests;
