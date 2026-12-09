//! Optional signed accelerators. Only a signed manifest establishes the output identity.
use crate::manifest::{safe_path, verified_payload, Config, MAX_FEED};
use anyhow::{ensure, Context, Result};
use base64::{engine::general_purpose::STANDARD, Engine};
use serde::Deserialize;
use sha2::{Digest, Sha256};

pub(crate) const MAX_PATCH_FILE: u64 = 128 * 1024 * 1024;
#[derive(Deserialize)]
#[serde(deny_unknown_fields)]
pub(crate) struct Index {
    schema: u32,
    kind: String,
    product: String,
    channel: String,
    release_id: String,
    sequence: u64,
    manifest_sha256: String,
    manifest_patches: Vec<ManifestDelta>,
    pub patches: Vec<BinaryDelta>,
}
#[derive(Deserialize)]
#[serde(deny_unknown_fields)]
struct ManifestDelta {
    algo: String,
    from_manifest_sha256: String,
    to_manifest_sha256: String,
    to_size: usize,
    patch_base64: String,
}
#[derive(Deserialize)]
#[serde(deny_unknown_fields)]
pub(crate) struct BinaryDelta {
    algo: String,
    pub path: String,
    pub from_sha256: String,
    pub from_size: u64,
    pub to_sha256: String,
    pub to_size: u64,
    pub patch_sha256: String,
    pub patch_size: u64,
}
fn digest_ok(s: &str) -> bool {
    s.len() == 64
        && s.bytes()
            .all(|x| x.is_ascii_digit() || (b'a'..=b'f').contains(&x))
}
pub(crate) fn digest(data: &[u8]) -> String {
    format!("{:x}", Sha256::digest(data))
}
impl Index {
    pub fn read(data: &[u8], config: &Config, id: &str, seq: u64, dst: &str) -> Result<Self> {
        ensure!(data.len() as u64 <= MAX_FEED, "patch index too large");
        let s: Self = serde_json::from_slice(&verified_payload(data, config)?)?;
        ensure!(
            s.schema == 1
                && s.kind == "release-patches"
                && s.product == config.product
                && s.channel == config.channel
                && s.release_id == id
                && s.sequence == seq
                && s.manifest_sha256 == dst
                && digest_ok(dst),
            "wrong patch index identity"
        );
        ensure!(
            s.manifest_patches.len() <= 32 && s.patches.len() <= 20_000,
            "too many patches"
        );
        for p in &s.manifest_patches {
            ensure!(
                p.algo == "zstd-prefix-v1"
                    && p.to_manifest_sha256 == dst
                    && digest_ok(&p.from_manifest_sha256)
                    && p.to_size > 0
                    && p.to_size as u64 <= MAX_FEED
                    && p.patch_base64.len() as u64 <= MAX_FEED,
                "invalid manifest delta"
            );
        }
        for p in &s.patches {
            safe_path(&p.path)?;
            ensure!(
                p.algo == "bsdiff-zstd-v1"
                    && p.patch_size > 32
                    && p.patch_size <= MAX_PATCH_FILE
                    && p.from_size <= MAX_PATCH_FILE
                    && p.to_size <= MAX_PATCH_FILE
                    && [&p.from_sha256, &p.to_sha256, &p.patch_sha256]
                        .iter()
                        .all(|x| digest_ok(x)),
                "invalid binary delta"
            );
        }
        Ok(s)
    }
    pub fn restore_manifest(&self, old: &[u8]) -> Result<Vec<u8>> {
        let old_hash = digest(old);
        let p = self
            .manifest_patches
            .iter()
            .find(|p| p.from_manifest_sha256 == old_hash)
            .context("no matching manifest delta")?;
        let frame = STANDARD.decode(&p.patch_base64)?;
        let decoded = decode(
            &frame,
            p.to_size,
            Some(&old[old.len().saturating_sub(1 << 22)..]),
        )?;
        ensure!(
            decoded.len() == p.to_size && digest(&decoded) == self.manifest_sha256,
            "restored manifest integrity failed"
        );
        Ok(decoded)
    }
}
fn decode(frame: &[u8], capacity: usize, prefix: Option<&[u8]>) -> Result<Vec<u8>> {
    ensure!(
        zstd::zstd_safe::find_frame_compressed_size(frame).ok() == Some(frame.len()),
        "invalid zstd frame length"
    );
    let mut codec = zstd::bulk::Decompressor::with_dictionary(prefix.unwrap_or_default())?;
    codec.set_parameter(zstd::zstd_safe::DParameter::WindowLogMax(
        if prefix.is_some() { 22 } else { 27 },
    ))?;
    Ok(codec.decompress(frame, capacity)?)
}
pub(crate) fn inflate(frame: &[u8], size: u64) -> Result<Vec<u8>> {
    ensure!(
        size <= MAX_PATCH_FILE,
        "file too large for compressed acceleration"
    );
    let out = decode(frame, size as usize, None)?;
    ensure!(out.len() as u64 == size, "wrong decoded size");
    Ok(out)
}
fn number(s: &[u8]) -> i64 {
    let n = u64::from_le_bytes(s.try_into().expect("eight-byte bsdiff offset"));
    let magnitude = (n & i64::MAX as u64) as i64;
    if n >> 63 != 0 {
        -magnitude
    } else {
        magnitude
    }
}
pub(crate) fn apply(old: &[u8], bytes: &[u8], size: u64) -> Result<Vec<u8>> {
    ensure!(
        size <= MAX_PATCH_FILE
            && old.len() as u64 <= MAX_PATCH_FILE
            && bytes.len() as u64 <= MAX_PATCH_FILE
            && bytes.get(..8) == Some(b"CSBSDZ01")
            && bytes.len() >= 32,
        "invalid patch header"
    );
    let word = |pos| u64::from_le_bytes(bytes[pos..pos + 8].try_into().unwrap());
    let c = usize::try_from(word(8))?;
    let d = usize::try_from(word(16))?;
    ensure!(
        word(24) == size && c <= bytes.len() - 32 && d <= bytes.len() - 32 - c,
        "invalid patch dimensions"
    );
    let size = size as usize;
    let ctrl = decode(
        &bytes[32..32 + c],
        size.saturating_add(1)
            .saturating_mul(24)
            .min(16 * 1024 * 1024),
        None,
    )?;
    let diff = decode(&bytes[32 + c..32 + c + d], size, None)?;
    let extra = decode(&bytes[32 + c + d..], size, None)?;
    ensure!(
        ctrl.len() % 24 == 0 && diff.len() + extra.len() == size,
        "invalid patch streams"
    );
    let (mut cursor, mut di, mut ei) = (0i64, 0usize, 0usize);
    let mut output = Vec::with_capacity(size);
    for record in ctrl.chunks_exact(24) {
        let add = usize::try_from(number(&record[..8]))?;
        let copy = usize::try_from(number(&record[8..16]))?;
        let seek = number(&record[16..]);
        ensure!(
            add <= diff.len() - di && copy <= extra.len() - ei,
            "patch offsets out of range"
        );
        for &byte in &diff[di..di + add] {
            let prior = usize::try_from(cursor)
                .ok()
                .and_then(|p| old.get(p))
                .copied()
                .unwrap_or(0);
            output.push(byte.wrapping_add(prior));
            cursor = cursor.checked_add(1).context("patch position overflow")?;
        }
        output.extend_from_slice(&extra[ei..ei + copy]);
        di += add;
        ei += copy;
        cursor = cursor.checked_add(seek).context("patch seek overflow")?;
    }
    ensure!(
        di == diff.len() && ei == extra.len() && output.len() == size,
        "incomplete patch reconstruction"
    );
    Ok(output)
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::manifest::{verify, verify_receipt};

    #[test]
    fn publisher_signature_prefix_and_negative_bsdiff_seek_are_interoperable() {
        let keys = include_bytes!("../tests/fixtures/publisher-p1/key.json");
        let keyset: std::collections::BTreeMap<String, std::collections::BTreeMap<String, String>> =
            serde_json::from_slice(keys).unwrap();
        let config = Config {
            product: "caishui-expert".into(),
            channel: "test".into(),
            feed: String::new(),
            public_keys: keyset["test"].clone(),
        };
        let receipt = verify_receipt(
            include_bytes!("../tests/fixtures/publisher-p1/receipt.json"),
            &config,
        )
        .unwrap();
        let raw = include_bytes!("../tests/fixtures/publisher-p1/patches.json");
        let index = Index::read(
            raw,
            &config,
            &receipt.release_id,
            receipt.sequence,
            &receipt.manifest_sha256,
        )
        .unwrap();
        let rebuilt = index
            .restore_manifest(include_bytes!(
                "../tests/fixtures/publisher-p1/old-manifest.json"
            ))
            .unwrap();
        assert_eq!(
            rebuilt,
            include_bytes!("../tests/fixtures/publisher-p1/manifest.json")
        );
        let manifest = verify(&rebuilt, &config, true).unwrap();
        let patch = include_bytes!("../tests/fixtures/publisher-p1/binary.patch");
        let base: Vec<u8> = (0..3072)
            .flat_map(|i| Sha256::digest(i.to_string().as_bytes()))
            .collect();
        assert_eq!(digest(&base), index.patches[0].from_sha256);
        assert_eq!(digest(patch), index.patches[0].patch_sha256);
        let out = apply(&base, patch, manifest.files[0].size).unwrap();
        assert_eq!(digest(&out), manifest.files[0].sha256);
        assert!(apply(&base, &patch[..patch.len() - 1], out.len() as u64).is_err());
        assert!(apply(&base, patch, 3).is_err());
        let mut malformed = patch.to_vec();
        malformed[8..16].fill(255);
        assert!(apply(&base, &malformed, out.len() as u64).is_err());
        assert!(index.restore_manifest(b"different signed release").is_err());
        assert!(Index::read(
            raw,
            &config,
            &receipt.release_id,
            receipt.sequence + 1,
            &receipt.manifest_sha256
        )
        .is_err());
    }
}
