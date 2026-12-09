#![cfg_attr(windows, windows_subsystem = "windows")]
use anyhow::{Context, Result};
use caishui_updater::Updater;
use std::path::PathBuf;
fn run() -> Result<i32> {
    let mut args: Vec<String> = std::env::args().skip(1).collect();
    let root = if args.first().map(String::as_str) == Some("--root") {
        anyhow::ensure!(args.len() >= 2, "missing install root");
        let root = PathBuf::from(args.remove(1));
        args.remove(0);
        root
    } else {
        std::env::current_exe()?
            .parent()
            .context("missing executable directory")?
            .to_path_buf()
    };
    let updater = Updater::open(&root)?;
    let command = if args.is_empty() {
        "launch".to_owned()
    } else {
        args.remove(0)
    };
    match command.as_str() {
        "init-install" => {
            anyhow::ensure!(args.len() == 1, "missing initial release");
            updater.init_install(&args[0])?;
        }
        "--launcher-health-check" => updater.launcher_health()?,
        "installed-version" => print!("{}", updater.installed_release()?.version),
        "installed-identity" => {
            let release = updater.healthy_installed_release()?;
            print!("{}|{}", release.version, release.id);
        }
        "stage" | "check" => println!("{}", serde_json::json!({"status":updater.stage()?})),
        "apply" => {
            updater.apply()?;
            println!("{}", serde_json::json!({"status":"applied"}));
        }
        "rollback" => {
            updater.rollback()?;
            println!("{}", serde_json::json!({"status":"rolled_back"}));
        }
        "status" => println!("{}", serde_json::to_string(&updater.state()?)?),
        "uninstall" => updater.uninstall()?,
        "can-uninstall" => {
            let _operation = updater.lock("operation", false)?;
            let _running = updater.lock("running", false)?;
            updater.ensure_workers_idle()?;
        }
        "launch" => return updater.launch_checked(&args),
        "--skip-update" => return updater.launch_without_update(&args),
        "restart-ready" => {
            anyhow::ensure!(args.len() == 1, "missing restart identity");
            return updater.restart_ready(&args[0]);
        }
        _ => anyhow::bail!("unknown updater command"),
    }
    Ok(0)
}
fn main() {
    match run() {
        Ok(code) => std::process::exit(code),
        Err(error) => {
            // Transport errors may contain endpoint URLs; do not print nested errors or credentials.
            eprintln!(
                "{}",
                serde_json::json!({"status":"error", "message":error.to_string()})
            );
            #[cfg(windows)]
            if std::env::args().len() == 1 {
                use windows_sys::Win32::UI::WindowsAndMessaging::{
                    MessageBoxW, MB_ICONERROR, MB_OK,
                };
                let text: Vec<u16> = "软件启动失败。请重新打开；如仍失败，请联系客服。\0"
                    .encode_utf16()
                    .collect();
                let title: Vec<u16> = "税参谋2.0\0".encode_utf16().collect();
                unsafe {
                    MessageBoxW(
                        std::ptr::null_mut(),
                        text.as_ptr(),
                        title.as_ptr(),
                        MB_OK | MB_ICONERROR,
                    );
                }
            }
            std::process::exit(1);
        }
    }
}
