use super::*;
use crate::manifest::{Asset, Envelope};
use base64::{engine::general_purpose::STANDARD, Engine};
use ed25519_dalek::{Signer, SigningKey};
use serde_json::{json, Value};
use std::{
    io::{BufRead, BufReader, Write},
    net::{TcpListener, TcpStream},
    sync::{
        atomic::{AtomicBool, Ordering},
        Arc, Mutex,
    },
    thread,
};
use tempfile::tempdir;

struct Reply {
    code: u16,
    headers: String,
    body: Vec<u8>,
    delay: Duration,
}
fn response(code: u16, b: impl Into<Vec<u8>>) -> Reply {
    Reply {
        code,
        headers: String::new(),
        body: b.into(),
        delay: Duration::ZERO,
    }
}
struct Server {
    url: String,
    stop: Arc<AtomicBool>,
    join: Option<thread::JoinHandle<()>>,
}
impl Server {
    fn new(handler: impl Fn(&str, &str, &str) -> Reply + Send + 'static) -> Self {
        let listener = TcpListener::bind("127.0.0.1:0").unwrap();
        let addr = listener.local_addr().unwrap();
        let url = format!("http://{addr}");
        let stop = Arc::new(AtomicBool::new(false));
        let quit = stop.clone();
        let origin = url.clone();
        let join = thread::spawn(move || {
            for client in listener.incoming() {
                if quit.load(Ordering::Relaxed) {
                    break;
                }
                let mut s = client.unwrap();
                let mut r = BufReader::new(&s);
                let mut lines = String::new();
                loop {
                    let mut line = String::new();
                    if r.read_line(&mut line).unwrap_or(0) == 0 || line == "\r\n" {
                        break;
                    }
                    lines.push_str(&line)
                }
                let path = lines.split_ascii_whitespace().nth(1).unwrap_or("");
                let reply = handler(path, &lines.to_ascii_lowercase(), &origin);
                thread::sleep(reply.delay);
                let length = if reply
                    .headers
                    .to_ascii_lowercase()
                    .contains("content-length:")
                {
                    String::new()
                } else {
                    format!("Content-Length: {}\r\n", reply.body.len())
                };
                let _ = write!(
                    s,
                    "HTTP/1.1 {} Result\r\nConnection: close\r\n{}{}\r\n",
                    reply.code, length, reply.headers
                );
                if reply.body.len() >= 262144 {
                    for block in reply.body.chunks(65536) {
                        if s.write_all(block).is_err() {
                            break;
                        }
                        thread::sleep(Duration::from_millis(180));
                    }
                } else {
                    let _ = s.write_all(&reply.body);
                }
            }
        });
        Self {
            url,
            stop,
            join: Some(join),
        }
    }
    fn feed(&self, ms: u64) -> Feed {
        Feed::loopback(
            format!("{}/latest.json", self.url).parse().unwrap(),
            Duration::from_millis(ms),
        )
    }
}
impl Drop for Server {
    fn drop(&mut self) {
        self.stop.store(true, Ordering::Relaxed);
        let _ = TcpStream::connect(self.url.trim_start_matches("http://"));
        if let Some(j) = self.join.take() {
            j.join().unwrap()
        }
    }
}
fn discovery(origin: &str, ticket: &str) -> Value {
    json!({"schemaVersion":3,"product":"caishui-expert","channel":"test","version":"2.0.0.2","releaseId":"r2",
    "notes":"","manifestUrl":format!("{origin}/manifest"),"receiptUrl":format!("{origin}/receipt"),"fullInstallerUrl":format!("{origin}/setup"),
    "blobUrlTemplate":format!("{origin}/blobs/{{sha256}}?ticket={ticket}")})
}
fn sha(b: &[u8]) -> String {
    format!("{:x}", Sha256::digest(b))
}
fn signed(key: &SigningKey, v: &Value) -> Vec<u8> {
    let raw = serde_json::to_vec(v).unwrap();
    serde_json::to_vec(&Envelope {
        key_id: "qa".into(),
        payload: STANDARD.encode(&raw),
        signature: STANDARD.encode(key.sign(&raw).to_bytes()),
    })
    .unwrap()
}
fn object(b: &[u8], path: &str) -> Value {
    json!({"path":path,"size":b.len(),"sha256":sha(b)})
}
fn file(root: &Path, path: &str, bytes: &[u8]) {
    let f = root.join(path);
    fs::create_dir_all(f.parent().unwrap()).unwrap();
    fs::write(f, bytes).unwrap();
}
#[test]
fn interrupted_then_reopened_resumes_exact_signed_bytes() {
    let count = Arc::new(Mutex::new(0));
    let hit = count.clone();
    let server = Server::new(move |_, headers, _| {
        let mut n = hit.lock().unwrap();
        *n += 1;
        let mut r = if *n == 1 {
            let mut r = response(200, b"abc");
            r.headers = "Content-Length: 6\r\n".into();
            r
        } else {
            assert!(headers.contains("range: bytes=3-") && headers.contains("if-range: \"one\""));
            let mut r = response(206, b"def");
            r.headers = "Content-Range: bytes 3-5/6\r\n".into();
            r
        };
        r.headers.push_str("ETag: \"one\"\r\n");
        r
    });
    let d = serde_json::from_value(discovery(&server.url, "t")).unwrap();
    let a: Asset = serde_json::from_value(object(b"abcdef", "file")).unwrap();
    let tmp = tempdir().unwrap();
    let part = tmp.path().join("data.part");
    let tag = tmp.path().join("etag");
    let mut wire = 0;
    assert!(server
        .feed(2000)
        .fetch(&d, &a, &part, &tag, &mut |_, n| wire += n)
        .is_err());
    assert_eq!(fs::read(&part).unwrap(), b"abc");
    server
        .feed(2000)
        .fetch(&d, &a, &part, &tag, &mut |_, n| wire += n)
        .unwrap();
    assert_eq!(wire, 6);
    assert_eq!(*count.lock().unwrap(), 2);
    assert!(matches(&part, &a).unwrap());
}
#[test]
fn range_fallback_rate_limit_timeout_and_corruption() {
    for mode in ["200", "416", "429", "bad-range", "bad-hash", "timeout"] {
        let hits = Arc::new(Mutex::new(0));
        let counter = hits.clone();
        let server = Server::new(move |_, headers, _| {
            let mut n = counter.lock().unwrap();
            *n += 1;
            if *n == 1 {
                assert!(headers.contains("range: bytes=2-"))
            }
            match (mode, *n) {
                ("416", 1) => response(416, b""),
                ("416", 2) => {
                    assert!(!headers.contains("range: bytes"));
                    response(200, b"abcdef")
                }
                ("429", 1) => {
                    let mut r = response(429, b"");
                    r.headers = "Retry-After: 0\r\n".into();
                    r
                }
                ("bad-range", _) => {
                    let mut r = response(206, b"cdef");
                    r.headers = "Content-Range: bytes 1-4/6\r\n".into();
                    r
                }
                ("bad-hash", _) => response(200, b"badbad"),
                ("timeout", _) => {
                    let mut r = response(200, b"abcdef");
                    r.delay = Duration::from_millis(350);
                    r
                }
                _ => response(200, b"abcdef"),
            }
        });
        let d = serde_json::from_value(discovery(&server.url, "t")).unwrap();
        let a = serde_json::from_value(object(b"abcdef", "file")).unwrap();
        let tmp = tempdir().unwrap();
        let part = tmp.path().join("data.part");
        fs::write(&part, b"ab").unwrap();
        let mut wire = 0;
        let r = server
            .feed(if mode == "timeout" { 100 } else { 2000 })
            .fetch(&d, &a, &part, &tmp.path().join("etag"), &mut |_, n| {
                wire += n
            });
        assert_eq!(
            r.is_ok(),
            matches!(mode, "200" | "416" | "429"),
            "{mode}: {r:?}"
        );
        if r.is_ok() {
            assert_eq!(wire, 6);
            assert!(matches(&part, &a).unwrap())
        }
        if mode == "bad-hash" {
            assert_eq!(fs::metadata(part).unwrap().len(), 0)
        }
        if mode == "429" || mode == "416" {
            assert_eq!(*hits.lock().unwrap(), 2)
        }
    }
}
#[test]
fn staged_from_signed_http_reuses_active_and_cache_refreshes_url_and_rechecks_identity() {
    let tmp = tempdir().unwrap();
    // Optional joint runner supplies only its disposable, marked Qt fixture root.
    let joined = std::env::var_os("SYY_DELTA_QT_FIXTURE_ROOT").map(std::path::PathBuf::from);
    let root = joined.as_deref().unwrap_or(tmp.path());
    if joined.is_some() {
        assert_eq!(
            fs::read(root.join("d-test-only-root")).unwrap(),
            b"desktopdelta fixture"
        );
    }
    let key = SigningKey::from_bytes(&[13u8; 32]);
    let config = Config {
        product: "caishui-expert".into(),
        channel: "test".into(),
        feed: "https://example.test/api/v3/updates/test/latest.json".into(),
        public_keys: [("qa".into(), STANDARD.encode(key.verifying_key().as_bytes()))]
            .into_iter()
            .collect(),
    };
    let u = Updater {
        root: root.to_owned(),
        config,
    };
    let app = "program/caishui-ui-shell.exe";
    let live_path = root.join("versions/r1/program/caishui-ui-shell.exe");
    let shell = if joined.is_some() {
        fs::read(&live_path).unwrap()
    } else {
        b"app".to_vec()
    };
    let bootstrap = if joined.is_some() {
        hash(&root.join("税参谋2.0.exe")).unwrap()
    } else {
        sha(b"boot")
    };
    let content = if joined.is_some() {
        vec![42u8; 262144]
    } else {
        b"new delta".to_vec()
    };
    let old = json!({"schema":2,"product":"caishui-expert","channel":"test","platform":"windows-x64","sequence":1,"release_id":"r1",
        "version":"2.0.0.1","min_updater":2,"expires_at":crate::manifest::now()+3600,"source_commit":"b".repeat(40),"files":[object(&shell,app)]});
    let mut m = old.clone();
    m["sequence"] = json!(2);
    m["release_id"] = json!("r2");
    m["version"] = json!("2.0.0.2");
    m["files"] = json!([
        object(&shell, app),
        object(&content, "program/new.bin"),
        object(b"", "program/zero")
    ]);
    let raw = signed(&key, &m);
    let digest = sha(&raw);
    let receipt = signed(
        &key,
        &json!({"schema":1,"type":"release-receipt","product":"caishui-expert","channel":"test","platform":"windows-x64",
        "version":"2.0.0.2","release_id":"r2","sequence":2,"source_commit":"b".repeat(40),"manifest_sha256":digest,"bootstrap_sha256":bootstrap,
        "installer_sha256":sha(b"installer"),"installer_bytes":9}),
    );
    if joined.is_none() {
        file(root, "税参谋2.0.exe", b"boot");
        file(root, "versions/r1/program/caishui-ui-shell.exe", b"app");
    }
    file(root, "manifests/r1.json", &signed(&key, &old));
    let current=json!({"active":{"id":"r1","version":"2.0.0.1","sequence":1},"previous":null,"staged":null,"pending":null,"highest_sequence":1,"rejected":[],"notice":""}).to_string();
    file(root, "state/current.json", current.as_bytes());
    let counts = Arc::new(Mutex::new((0, 0, 0)));
    let c = counts.clone();
    let mode = Arc::new(Mutex::new(0));
    let setting = mode.clone();
    let served = content.clone();
    let server = Server::new(move |path, _, origin| {
        let mut counter = c.lock().unwrap();
        let mode = *setting.lock().unwrap();
        match path {
            "/latest.json" if mode == 1 => response(204, b""),
            "/latest.json" => {
                counter.0 += 1;
                let mut d = discovery(origin, if counter.0 == 1 { "expired" } else { "fresh" });
                if mode == 3 {
                    d["receiptUrl"] = json!("http://foreign.invalid/receipt")
                }
                response(200, d.to_string())
            }
            "/manifest" => response(200, raw.clone()),
            "/receipt" if mode == 2 => response(200, b"invalid signature"),
            "/receipt" => response(200, receipt.clone()),
            p if p.ends_with("expired") => {
                counter.1 += 1;
                response(403, b"")
            }
            p if p.contains(&sha(&served)) => {
                counter.2 += 1;
                response(200, served.clone())
            }
            _ => panic!("unexpected request {path}"),
        }
    });
    let feed = server.feed(2000);
    assert_eq!(stage_with(&u, &feed).unwrap(), "staged");
    let marker = root.join("state/staged-ready.json");
    let ready = existing(&marker).unwrap().unwrap();
    assert_eq!(ready.intent, "deferred");
    assert_eq!(ready.manifest_sha256, digest);
    assert_eq!(
        fs::read(root.join(format!("state/downloads/{}.blob", sha(&content)))).unwrap(),
        content
    );
    assert_eq!(
        fs::read(root.join("state/current.json")).unwrap(),
        current.as_bytes()
    );
    if joined.is_some() {
        println!("{}", json!({"status":"staged"}));
        return;
    }
    // A live cross-process vote must be left alone, a stale restart request
    // from a previous process is recoverable on a fresh verified check.
    let mut voting = existing(&marker).unwrap().unwrap();
    voting.intent = "restart-now".into();
    atomic(&marker, &serde_json::to_vec(&voting).unwrap()).unwrap();
    let lease = u.lock("update-choice", false).unwrap();
    assert_eq!(stage_with(&u, &feed).unwrap(), "restart-pending");
    drop(lease);
    assert_eq!(stage_with(&u, &feed).unwrap(), "staged");
    assert_eq!(existing(&marker).unwrap().unwrap().intent, "deferred");
    assert_eq!(counts.lock().unwrap().1, 1);
    assert_eq!(counts.lock().unwrap().2, 1);
    assert!(confirm(&feed, &u.config, "r2", &digest).unwrap());
    assert!(!confirm(&feed, &u.config, "different", &digest).unwrap());
    *mode.lock().unwrap() = 1;
    assert!(!confirm(&feed, &u.config, "r2", &digest).unwrap());
    *mode.lock().unwrap() = 2;
    assert!(confirm(&feed, &u.config, "r2", &digest).is_err());
    *mode.lock().unwrap() = 3;
    assert!(confirm(&feed, &u.config, "r2", &digest).is_err());
    drop(server);
    assert!(confirm(&feed, &u.config, "r2", &digest).is_err());
}

#[test]
fn compressed_resume_requires_the_saved_strong_entity() {
    let tmp = tempdir().unwrap();
    let part = tmp.path().join("part");
    let state = tmp.path().join("etag");
    fs::write(&part, b"abc").unwrap();
    fs::write(&state, serde_json::to_vec(&("\"wire-id\"", 6)).unwrap()).unwrap();
    let server = Server::new(|_, headers, _| {
        assert!(headers.contains("range: bytes=3-") && headers.contains("if-range: \"wire-id\""));
        let mut r = response(206, b"def");
        r.headers = "ETag: \"wire-id\"\r\nContent-Range: bytes 3-5/6\r\n".into();
        r
    });
    let feed = server.feed(1000);
    let bytes = feed
        .compressed(feed.url.clone(), 32, &part, &state, &mut |_| {})
        .unwrap();
    assert_eq!(bytes, b"abcdef");
    fs::write(&part, b"ab").unwrap();
    let changed = Server::new(|_, _, _| {
        let mut r = response(206, b"cdef");
        r.headers = "ETag: \"changed\"\r\nContent-Range: bytes 2-5/6\r\n".into();
        r
    });
    let feed = changed.feed(1000);
    assert!(feed
        .compressed(feed.url.clone(), 32, &part, &state, &mut |_| {})
        .is_err());
    assert_eq!(fs::read(part).unwrap(), b"ab");
}
