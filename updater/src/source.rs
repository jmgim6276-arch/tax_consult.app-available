#[path = "desktopdelta.rs"]
mod desktopdelta;
#[path = "desktopdelta_http.rs"]
mod desktopdelta_http;
pub(crate) use desktopdelta::stage_v3;
pub(crate) struct Confirmation(desktopdelta_http::Feed);
impl Confirmation {
    pub fn new(config: &crate::manifest::Config) -> anyhow::Result<Self> {
        Ok(Self(desktopdelta_http::Feed::new(config)?))
    }
    pub fn confirm(
        &mut self,
        cfg: &crate::manifest::Config,
        id: &str,
        sha: &str,
        automatic: bool,
    ) -> anyhow::Result<bool> {
        desktopdelta::confirm_policy(&self.0, cfg, id, sha, automatic)
    }
}
pub(crate) fn launch_offer(
    config: &crate::manifest::Config,
) -> anyhow::Result<Option<(String, u64, String, String)>> {
    let feed = desktopdelta_http::Feed::new(config)?;
    let Some(d) = feed.discover(config)? else {
        return Ok(None);
    };
    let (Some(seq), Some(hash), Some("auto")) = (
        d.sequence,
        d.manifest_sha256,
        d.launch_update_policy.as_deref(),
    ) else {
        return Ok(None);
    };
    anyhow::ensure!(
        crate::release_id_ok(&d.release_id)
            && hash.len() == 64
            && hash
                .bytes()
                .all(|b| b.is_ascii_digit() || (b'a'..=b'f').contains(&b))
            && d.version.len() <= 32
            && d.version.bytes().all(|b| b.is_ascii_digit() || b == b'.'),
        "invalid release hints"
    );
    Ok(Some((d.release_id, seq, hash, d.version)))
}
use crate::manifest::{ensure_no_links, matches, Asset, MAX_FEED};
use anyhow::{ensure, Context, Result};
use reqwest::{blocking::Client, redirect::Policy, Url};
#[cfg(feature = "local-source")]
use std::io::{Seek, SeekFrom};
use std::{
    fs::{self, File, OpenOptions},
    io::{Read, Write},
    path::{Path, PathBuf},
    time::Duration,
};

pub enum Source {
    Https {
        base: Url,
        client: Client,
    },
    #[cfg(feature = "local-source")]
    Local(PathBuf),
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn rejects_insecure_or_ambiguous_origins() {
        for url in [
            "http://example.com/",
            "https://user:password@example.com/",
            "https://example.com/feed?key=x",
            "https://example.com/feed#x",
            "file:///C:/feed",
            "https://example.com/feed",
        ] {
            assert!(Source::new(Path::new("."), url).is_err(), "{url}");
        }
        #[cfg(not(feature = "local-source"))]
        assert!(Source::new(Path::new("."), "local:feed").is_err());
        assert!(Source::new(Path::new("."), "https://example.com/releases/").is_ok());
    }
}
impl Source {
    pub fn new(root: &Path, source: &str) -> Result<Self> {
        #[cfg(feature = "local-source")]
        if let Some(relative) = source.strip_prefix("local:") {
            return Ok(Self::Local(ensure_no_links(root, relative)?));
        }
        let _ = root;
        let base = Url::parse(source).context("update feed must be an HTTPS directory URL")?;
        ensure!(
            base.scheme() == "https"
                && base.username().is_empty()
                && base.password().is_none()
                && base.query().is_none()
                && base.fragment().is_none()
                && base.path().ends_with('/'),
            "invalid HTTPS feed URL"
        );
        let client = Client::builder()
            .https_only(true)
            .redirect(Policy::none())
            .connect_timeout(Duration::from_secs(10))
            .timeout(Duration::from_secs(180))
            .user_agent("CaishuiUpdater/1")
            .build()?;
        Ok(Self::Https { base, client })
    }
    pub fn manifest(&self) -> Result<Vec<u8>> {
        let mut reader: Box<dyn Read> = match self {
            Self::Https { base, client } => Box::new(
                client
                    .get(base.join("feed.json")?)
                    .send()?
                    .error_for_status()?,
            ),
            #[cfg(feature = "local-source")]
            Self::Local(root) => Box::new(File::open(ensure_no_links(root, "feed.json")?)?),
        };
        let mut bytes = Vec::new();
        reader.by_ref().take(MAX_FEED + 1).read_to_end(&mut bytes)?;
        ensure!(
            bytes.len() as u64 <= MAX_FEED,
            "manifest exceeds size limit"
        );
        Ok(bytes)
    }
    pub fn fetch(&self, downloads: &Path, asset: &Asset) -> Result<PathBuf> {
        fs::create_dir_all(downloads)?;
        let part = ensure_no_links(downloads, &format!("{}.part", asset.sha256))?;
        if matches(&part, asset)? {
            return Ok(part);
        }
        let mut offset = if part.exists() {
            part.metadata()?.len()
        } else {
            0
        };
        if offset >= asset.size {
            offset = 0;
        }
        let mut reader: Box<dyn Read> = match self {
            Self::Https { base, client } => {
                let mut request = client.get(base.join(&format!("blobs/{}", asset.sha256))?);
                if offset > 0 {
                    request = request.header("Range", format!("bytes={offset}-"));
                }
                let response = request.send()?.error_for_status()?;
                if response.status() == reqwest::StatusCode::PARTIAL_CONTENT {
                    let range = format!(
                        "bytes {}-{}/{}",
                        offset,
                        asset.size.saturating_sub(1),
                        asset.size
                    );
                    ensure!(
                        response
                            .headers()
                            .get("Content-Range")
                            .and_then(|s| s.to_str().ok())
                            == Some(&range),
                        "invalid range response"
                    );
                } else {
                    ensure!(
                        response.status() == reqwest::StatusCode::OK,
                        "invalid blob response"
                    );
                    offset = 0;
                }
                ensure!(
                    response
                        .content_length()
                        .is_none_or(|n| n == asset.size - offset),
                    "blob length mismatch"
                );
                Box::new(response)
            }
            #[cfg(feature = "local-source")]
            Self::Local(root) => {
                let mut input =
                    File::open(ensure_no_links(root, &format!("blobs/{}", asset.sha256))?)?;
                input.seek(SeekFrom::Start(offset))?;
                Box::new(input)
            }
        };
        let mut output = OpenOptions::new()
            .create(true)
            .write(true)
            .truncate(offset == 0)
            .append(offset > 0)
            .open(&part)?;
        let mut copied = offset;
        let mut block = [0u8; 65536];
        loop {
            let n = reader.read(&mut block)?;
            if n == 0 {
                break;
            }
            copied += n as u64;
            ensure!(copied <= asset.size, "blob exceeds signed size");
            output.write_all(&block[..n])?;
        }
        output.sync_all()?;
        drop(output);
        ensure!(
            copied == asset.size,
            "incomplete download; retained for resume"
        );
        if !matches(&part, asset)? {
            // Only truncate our own hash-named cache file. Never touch customer files.
            File::create(&part)?.sync_all()?;
            anyhow::bail!("download hash rejected");
        }
        Ok(part)
    }
}
