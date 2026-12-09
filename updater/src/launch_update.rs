//! Launch checks are opportunistic. No failure to obtain a newer signed release prevents ordinary work.
use super::*;
use serde::{Deserialize, Serialize};
use std::io::{BufRead, BufReader};
use std::process::Stdio;
use std::sync::mpsc;

#[derive(Default, Serialize, Deserialize)]
struct Cooldown {
    id: String,
    failures: u32,
    until: u64,
}
impl Updater {
    fn cooldown(&self) -> Cooldown {
        self.path("state/cooldown.json")
            .ok()
            .and_then(|p| {
                if !regular(&p).ok()? || p.metadata().ok()?.len() > 1024 {
                    return None;
                }
                serde_json::from_slice(&fs::read(p).ok()?).ok()
            })
            .unwrap_or_default()
    }
    fn mark_failure(&self, id: &str) -> Result<()> {
        let now = manifest::now();
        let mut c = self.cooldown();
        if c.id != id || (c.until != 0 && c.until <= now) {
            c = Cooldown {
                id: id.into(),
                failures: 0,
                until: 0,
            }
        }
        c.failures = c.failures.saturating_add(1);
        if c.failures >= 3 {
            c.until = now + 2 * 3600;
        }
        atomic(&self.path("state/cooldown.json")?, &serde_json::to_vec(&c)?)
    }
    pub fn launch_without_update(&self, args: &[String]) -> Result<i32> {
        self.launch_with_recovery(args, true, false)
    }
    pub fn launch_checked(&self, args: &[String]) -> Result<i32> {
        if !self.config.feed.ends_with("/latest.json") {
            return self.launch(args);
        }
        let foreground = match self.lock("startup-update", false) {
            Ok(lock) => lock,
            Err(_) => {
                progress::focus_existing(&self.root);
                return Ok(0);
            }
        };
        if self.lock("running", false).is_err() {
            drop(foreground);
            // Shared running leases pin this process to exactly the active version.
            // Stage never changes the live pointer. Concurrent prefetches are serialized.
            if let Ok(exe) = std::env::current_exe() {
                let mut command = Command::new(exe);
                command
                    .arg("--root")
                    .arg(&self.root)
                    .arg("stage")
                    .stdin(Stdio::null())
                    .stdout(Stdio::null())
                    .stderr(Stdio::null());
                quiet(&mut command);
                let _ = command.spawn();
            }
            return self.launch_without_update(args);
        }
        let state = self.state()?;
        let config = self.config.clone();
        let (tx, rx) = mpsc::sync_channel(1);
        std::thread::spawn(move || {
            let _ = tx.send(source::launch_offer(&config));
        });
        // Includes DNS, proxy discovery, TLS setup, slow headers and the response body.
        let target = rx
            .recv_timeout(Duration::from_secs(3))
            .ok()
            .and_then(Result::ok)
            .flatten();
        let Some((id, sequence, digest, version)) = target else {
            drop(foreground);
            return self.launch_without_update(args);
        };
        let cooldown = self.cooldown();
        if sequence <= state.highest_sequence
            || state.rejected.contains(&id)
            || cooldown.id == id && cooldown.until > manifest::now()
        {
            drop(foreground);
            return self.launch_without_update(args);
        }
        if self.ensure_workers_idle().is_err() {
            drop(foreground);
            return self.launch_without_update(args);
        }
        let ui = progress::ProgressWindow::for_launch(&self.root, &version);
        let result = (|| -> Result<bool> {
            if !self
                .ready()?
                .is_some_and(|r| r.matches(&id, sequence, &digest))
            {
                let mut cmd = Command::new(std::env::current_exe()?);
                cmd.args(["--root"]).arg(&self.root).arg("stage");
                cmd.stdout(Stdio::piped()).stderr(Stdio::null());
                quiet(&mut cmd);
                let mut child = cmd.spawn()?;
                let stdout = child.stdout.take().unwrap();
                let (tx, rx) = mpsc::channel();
                let reader = std::thread::spawn(move || {
                    for line in BufReader::new(stdout)
                        .lines()
                        .map_while(std::result::Result::ok)
                    {
                        if let Ok(v) = serde_json::from_str::<serde_json::Value>(&line) {
                            if tx.send(v).is_err() {
                                break;
                            }
                        }
                    }
                });
                let status = loop {
                    if ui.cancelled() {
                        if child.try_wait()?.is_none() {
                            let _ = child.kill();
                        }
                        child.wait()?;
                        drop(rx);
                        let _ = reader.join();
                        return Ok(false);
                    }
                    while let Ok(v) = rx.try_recv() {
                        if v["status"] == "downloading" {
                            let n = v["receivedBytes"].as_u64().unwrap_or(0) / 1024;
                            let speed = v["bytesPerSecond"].as_u64().unwrap_or(0) / 1024;
                            let done = v["doneBytes"].as_u64().unwrap_or(0);
                            let total = v["totalBytes"].as_u64().unwrap_or(1).max(1);
                            ui.report(
                                (done.saturating_mul(45) / total).min(45) as u32,
                                &format!("正在下载更新（已收 {n} KB，{speed} KB/s）"),
                            );
                        }
                    }
                    if let Some(status) = child.try_wait()? {
                        break status;
                    }
                    std::thread::sleep(Duration::from_millis(35));
                };
                drop(rx);
                let _ = reader.join();
                ensure!(status.success(), "staging failed");
            }
            if ui.cancelled() {
                return Ok(false);
            }
            let _operation = self.lock("operation", false)?;
            let Ok(_running) = self.lock("running", false) else {
                return Ok(false);
            };
            self.ensure_workers_idle()?;
            if !ui.begin_activation() {
                return Ok(false);
            }
            let mut state = self.state()?;
            let ready = self.ready()?.context("candidate unavailable")?;
            ensure!(ready.matches(&id, sequence, &digest), "candidate changed");
            self.activate_confirmed(&mut state, ready, Some(&ui), true)?;
            Ok(true)
        })();
        if result.is_err() {
            let _ = self.mark_failure(&id);
        }
        drop(ui);
        drop(foreground);
        self.launch_without_update(args)
    }
}
