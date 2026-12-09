//! Same-origin transport for a signed v3 release. No cookies, credentials or redirects.
use crate::manifest::{matches, Asset, Config, MAX_FEED};
use anyhow::{bail, ensure, Context, Result};
use reqwest::{
    blocking::{Client, Response},
    header, StatusCode, Url,
};
use serde::Deserialize;
use std::{
    fs::{self, File, OpenOptions},
    io::{Read, Write},
    path::Path,
    thread,
    time::{Duration, SystemTime, UNIX_EPOCH},
};

#[derive(Deserialize)]
#[serde(rename_all = "camelCase")]
pub(super) struct Discovery {
    pub schema_version: u32,
    pub product: String,
    pub channel: String,
    pub release_id: String,
    pub version: String,
    pub manifest_url: String,
    pub receipt_url: String,
    pub blob_url_template: String,
    pub full_installer_url: String,
    pub notes: String,
    pub sequence: Option<u64>,
    pub manifest_sha256: Option<String>,
    pub bootstrap_sha256: Option<String>,
    pub launch_update_policy: Option<String>,
    pub patches_url: Option<String>,
    pub patch_url_template: Option<String>,
    pub zstd_blob_url_template: Option<String>,
}

pub(super) struct Feed {
    pub url: Url,
    client: Client,
}
impl Feed {
    pub fn new(config: &Config) -> Result<Self> {
        let url = Url::parse(&config.feed)?;
        ensure!(
            url.scheme() == "https"
                && url.host_str().is_some()
                && url.port_or_known_default() == Some(443)
                && url.username().is_empty()
                && url.password().is_none()
                && url.query().is_none()
                && url.fragment().is_none()
                && config.product == "caishui-expert"
                && matches!(config.channel.as_str(), "stable" | "test")
                && url.path() == format!("/api/v3/updates/{}/latest.json", config.channel),
            "invalid update configuration"
        );
        let builder = Client::builder();
        // local-source is never enabled in shipped binaries. Isolated QA can
        // trust its own loopback CA per process without changing Windows trust.
        #[cfg(feature = "local-source")]
        let builder = if url.host_str() == Some("localhost")
            && config.channel == "test"
            && option_env!("SHUICANMOU_UPDATE_CONFIG_SHA256").is_none()
        {
            match std::env::var_os("CAISHUI_QA_LOOPBACK_CA") {
                Some(path) => builder
                    .no_proxy()
                    .tls_certs_only([reqwest::Certificate::from_pem(&fs::read(path)?)?]),
                None => builder,
            }
        } else {
            builder
        };
        let client = builder
            .https_only(true)
            .redirect(reqwest::redirect::Policy::none())
            .connect_timeout(Duration::from_secs(2))
            .timeout(Duration::from_secs(180))
            .user_agent("CaishuiUpdater/4")
            .build()?;
        Ok(Self { url, client })
    }
    #[cfg(test)]
    pub fn loopback(url: Url, timeout: Duration) -> Self {
        assert_eq!(url.host_str(), Some("127.0.0.1"));
        Self {
            url,
            client: Client::builder()
                .no_proxy()
                .redirect(reqwest::redirect::Policy::none())
                .timeout(timeout)
                .build()
                .unwrap(),
        }
    }
    pub fn compressed(
        &self,
        url: Url,
        maximum: u64,
        part: &Path,
        metadata: &Path,
        progress: &mut impl FnMut(u64),
    ) -> Result<Vec<u8>> {
        // The compressed wire length is not part of the signed manifest. Reuse
        // bytes only while the same strong ETag and total representation length hold.
        let cached = File::open(metadata)
            .ok()
            .and_then(|f| serde_json::from_reader::<_, (String, u64)>(f.take(1024)).ok())
            .filter(|(tag, total)| strong_tag(tag) && *total > 0 && *total <= maximum);
        let offset = part.metadata().map(|m| m.len()).unwrap_or(0);
        if cached.as_ref().is_some_and(|(_, total)| offset == *total) {
            return Ok(fs::read(part)?);
        }
        let resume = cached
            .as_ref()
            .filter(|(_, total)| offset > 0 && offset < *total);
        let mut reply = self.get(
            url.clone(),
            resume.map(|(e, _)| (offset, e.as_str())),
            false,
        )?;
        if reply.status() == StatusCode::RANGE_NOT_SATISFIABLE {
            reply = self.get(url, None, false)?;
        }
        check_expired(&reply)?;
        let start = if reply.status() == StatusCode::PARTIAL_CONTENT {
            let (tag, total) = resume.context("unexpected compressed range")?;
            ensure!(
                reply
                    .headers()
                    .get(header::ETAG)
                    .and_then(|v| v.to_str().ok())
                    == Some(tag.as_str())
                    && reply
                        .headers()
                        .get(header::CONTENT_RANGE)
                        .and_then(|v| v.to_str().ok())
                        == Some(format!("bytes {}-{}/{}", offset, total - 1, total).as_str()),
                "invalid compressed range"
            );
            offset
        } else {
            ensure!(
                reply.status() == StatusCode::OK,
                "unexpected compressed response"
            );
            0
        };
        let expected = reply.content_length().and_then(|n| n.checked_add(start));
        ensure!(
            expected.is_none_or(|n| n <= maximum),
            "compressed object too large"
        );
        let mut output = OpenOptions::new()
            .write(true)
            .create(true)
            .truncate(start == 0)
            .append(start > 0)
            .open(part)?;
        if let (Some(tag), Some(total)) = (
            reply
                .headers()
                .get(header::ETAG)
                .and_then(|v| v.to_str().ok())
                .filter(|v| strong_tag(v)),
            expected,
        ) {
            crate::atomic(metadata, &serde_json::to_vec(&(tag, total))?)?;
        } else if metadata.try_exists()? {
            fs::remove_file(metadata)?;
        }
        let mut read = start;
        let mut buffer = [0u8; 65536];
        loop {
            let n = reply
                .read(&mut buffer)
                .context("compressed download interrupted")?;
            if n == 0 {
                break;
            }
            read += n as u64;
            ensure!(
                read <= maximum && expected.is_none_or(|len| read <= len),
                "compressed length exceeded"
            );
            output.write_all(&buffer[..n])?;
            progress(n as u64);
        }
        output.sync_all()?;
        drop(output);
        ensure!(
            expected.is_none_or(|len| read == len),
            "compressed download incomplete"
        );
        Ok(fs::read(part)?)
    }
    fn trusted(&self, value: &str) -> Result<Url> {
        let url = Url::parse(value)?;
        ensure!(
            url.origin() == self.url.origin()
                && url.username().is_empty()
                && url.password().is_none()
                && url.fragment().is_none(),
            "untrusted download address"
        );
        Ok(url)
    }
    fn get(&self, url: Url, range: Option<(u64, &str)>, metadata: bool) -> Result<Response> {
        for attempt in 0..4 {
            let mut request = self
                .client
                .get(url.clone())
                .header(header::CACHE_CONTROL, "no-cache")
                .header(
                    header::ACCEPT_ENCODING,
                    if metadata { "gzip" } else { "identity" },
                );
            if let Some((offset, etag)) = range {
                request = request
                    .header(header::RANGE, format!("bytes={offset}-"))
                    .header(header::IF_RANGE, etag);
            }
            let response = request.send().context("network unavailable")?;
            if response.status() != StatusCode::TOO_MANY_REQUESTS {
                return Ok(response);
            }
            let delay = retry_delay(
                response
                    .headers()
                    .get(header::RETRY_AFTER)
                    .and_then(|v| v.to_str().ok()),
                attempt,
            );
            ensure!(attempt < 3 && delay <= 10, "server busy; retry later");
            println!(
                "{}",
                serde_json::json!({"status":"retrying","retryAfter":delay})
            );
            let mut noise = [0; 1];
            getrandom::fill(&mut noise).map_err(|_| anyhow::anyhow!("retry timer unavailable"))?;
            thread::sleep(Duration::from_millis(
                delay * 1000 + 25 + u64::from(noise[0]),
            ));
        }
        bail!("server busy; retry later")
    }
    pub fn discover(&self, config: &Config) -> Result<Option<Discovery>> {
        let r = self
            .client
            .get(self.url.clone())
            .timeout(Duration::from_secs(3))
            .header(header::CACHE_CONTROL, "no-cache")
            .header(header::ACCEPT_ENCODING, "gzip")
            .send()
            .context("release discovery unavailable")?;
        if r.status() == StatusCode::NO_CONTENT {
            return Ok(None);
        }
        let d: Discovery = serde_json::from_slice(&bounded(r, 128 * 1024)?)?;
        ensure!(
            d.schema_version == 3
                && d.product == config.product
                && d.channel == config.channel
                && d.notes.len() <= 16000
                && d.blob_url_template.matches("{sha256}").count() == 1,
            "invalid release discovery"
        );
        self.trusted(&d.manifest_url)?;
        self.trusted(&d.receipt_url)?;
        self.trusted(&d.full_installer_url)?;
        self.blob_url(&d, &"0".repeat(64))?;
        Ok(Some(d))
    }
    fn blob_url(&self, d: &Discovery, hash: &str) -> Result<Url> {
        let raw = d.blob_url_template.replace("{sha256}", hash);
        ensure!(!raw.contains(['{', '}']), "invalid object address template");
        self.trusted(&raw)
    }
    pub fn metadata(&self, url: &str) -> Result<Vec<u8>> {
        bounded(self.get(self.trusted(url)?, None, true)?, MAX_FEED)
    }
    pub fn fetch(
        &self,
        d: &Discovery,
        asset: &Asset,
        part: &Path,
        etag_file: &Path,
        progress: &mut impl FnMut(u64, u64),
    ) -> Result<()> {
        self.fetch_object(
            self.blob_url(d, &asset.sha256)?,
            asset,
            part,
            etag_file,
            progress,
        )
    }
    pub fn object_url(&self, template: &str, placeholder: &str, hash: &str) -> Result<Url> {
        ensure!(
            template.matches(placeholder).count() == 1,
            "invalid object address template"
        );
        let value = template.replace(placeholder, hash);
        ensure!(
            !value.contains(['{', '}']),
            "invalid object address template"
        );
        self.trusted(&value)
    }
    pub fn fetch_object(
        &self,
        url: Url,
        asset: &Asset,
        part: &Path,
        etag_file: &Path,
        progress: &mut impl FnMut(u64, u64),
    ) -> Result<()> {
        let mut offset = fs::metadata(part).map(|m| m.len()).or_else(|e| {
            if e.kind() == std::io::ErrorKind::NotFound {
                Ok(0)
            } else {
                Err(e)
            }
        })?;
        if offset == asset.size && matches(part, asset)? {
            progress(offset, 0);
            return Ok(());
        }
        if offset >= asset.size {
            File::create(part)?.sync_all()?;
            offset = 0;
        }
        if asset.size == 0 {
            ensure!(matches(part, asset)?, "invalid empty file");
            return Ok(());
        }
        let stored = File::open(etag_file).ok().and_then(|f| {
            let mut s = String::new();
            f.take(512).read_to_string(&mut s).ok()?;
            Some(s)
        });
        let fallback = format!("\"{}\"", asset.sha256);
        let tag = stored
            .as_deref()
            .filter(|s| strong_tag(s))
            .unwrap_or(&fallback);
        let mut r = self.get(url.clone(), (offset > 0).then_some((offset, tag)), false)?;
        if r.status() == StatusCode::RANGE_NOT_SATISFIABLE {
            if matches(part, asset)? {
                progress(asset.size, 0);
                return Ok(());
            }
            File::create(part)?.sync_all()?;
            offset = 0;
            r = self.get(url, None, false)?;
        }
        check_expired(&r)?;
        match r.status() {
            StatusCode::PARTIAL_CONTENT => {
                let expected = format!("bytes {}-{}/{}", offset, asset.size - 1, asset.size);
                ensure!(
                    r.headers()
                        .get(header::CONTENT_RANGE)
                        .and_then(|s| s.to_str().ok())
                        == Some(expected.as_str()),
                    "invalid range response"
                );
                if offset > 0 && stored.is_some() {
                    ensure!(
                        r.headers().get(header::ETAG).and_then(|s| s.to_str().ok()) == Some(tag),
                        "range entity changed"
                    );
                }
            }
            StatusCode::OK => offset = 0,
            _ => bail!("unexpected download response"),
        }
        ensure!(
            r.content_length().is_none_or(|n| n == asset.size - offset),
            "blob length mismatch"
        );
        let mut out = OpenOptions::new()
            .create(true)
            .write(true)
            .truncate(offset == 0)
            .append(offset > 0)
            .open(part)?;
        let new_tag = r
            .headers()
            .get(header::ETAG)
            .and_then(|s| s.to_str().ok())
            .filter(|s| strong_tag(s))
            .unwrap_or(&fallback);
        fs::write(etag_file, new_tag)?;
        progress(offset, 0);
        let mut buf = [0; 64 * 1024];
        loop {
            let n = r.read(&mut buf).context("download interrupted")?;
            if n == 0 {
                break;
            }
            offset += n as u64;
            ensure!(offset <= asset.size, "blob exceeds signed length");
            out.write_all(&buf[..n])?;
            progress(offset, n as u64);
        }
        out.sync_all()?;
        drop(out);
        ensure!(offset == asset.size, "download interrupted");
        if !matches(part, asset)? {
            File::create(part)?.sync_all()?;
            bail!("download hash mismatch")
        }
        Ok(())
    }
}
fn strong_tag(s: &str) -> bool {
    s.len() >= 2
        && s.len() <= 256
        && s.starts_with('"')
        && s.ends_with('"')
        && s[1..s.len() - 1]
            .bytes()
            .all(|c| c == 0x21 || (0x23..=0x7e).contains(&c))
}
#[derive(Debug)]
pub(super) struct Expired;
impl std::fmt::Display for Expired {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "download address expired")
    }
}
impl std::error::Error for Expired {}
fn check_expired(r: &Response) -> Result<()> {
    if matches!(r.status().as_u16(), 401 | 403 | 404 | 410) {
        return Err(Expired.into());
    }
    Ok(())
}
fn bounded(r: Response, limit: u64) -> Result<Vec<u8>> {
    check_expired(&r)?;
    ensure!(
        r.status() == StatusCode::OK && r.content_length().is_none_or(|n| n <= limit),
        "invalid metadata response"
    );
    let mut bytes = Vec::new();
    r.take(limit + 1).read_to_end(&mut bytes)?;
    ensure!(bytes.len() as u64 <= limit, "metadata exceeds size limit");
    Ok(bytes)
}
fn retry_delay(value: Option<&str>, attempt: u32) -> u64 {
    if let Some(value) = value {
        if let Ok(s) = value.trim().parse::<u64>() {
            return s;
        }
        if let Ok(t) = httpdate_value(value) {
            return t.saturating_sub(
                SystemTime::now()
                    .duration_since(UNIX_EPOCH)
                    .unwrap_or_default()
                    .as_secs(),
            );
        }
    }
    1 << attempt
}
// IMF-fixdate (RFC 9110). A UTC civil date converted to days since 1970-01-01.
fn httpdate_value(value: &str) -> Result<u64> {
    let fields: Vec<_> = value.split_ascii_whitespace().collect();
    ensure!(fields.len() == 6 && fields[5] == "GMT", "invalid HTTP date");
    let m = "Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec"
        .split(' ')
        .position(|x| x == fields[2])
        .context("month")? as i64
        + 1;
    let day = fields[1].parse::<i64>()?;
    let y = fields[3].parse::<i64>()?;
    let t = fields[4]
        .split(':')
        .map(str::parse::<u64>)
        .collect::<Result<Vec<_>, _>>()?;
    ensure!(
        (1970..=9999).contains(&y)
            && (1..=31).contains(&day)
            && t.len() == 3
            && t[0] < 24
            && t[1] < 60
            && t[2] < 60,
        "invalid HTTP date"
    );
    let y = y - i64::from(m <= 2);
    let era = y / 400;
    let year = y % 400;
    let month = if m > 2 { m - 3 } else { m + 9 };
    let days = era * 146097 + year * 365 + year / 4 - year / 100 + (153 * month + 2) / 5 + day
        - 1
        - 719468;
    Ok((days.max(0) as u64) * 86400 + t[0] * 3600 + t[1] * 60 + t[2])
}
