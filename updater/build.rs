use std::{env, path::PathBuf, process::Command};

fn main() {
    println!("cargo:rerun-if-env-changed=SHUICANMOU_UPDATE_CONFIG_SHA256");
    if let Ok(digest) = env::var("SHUICANMOU_UPDATE_CONFIG_SHA256") {
        assert!(digest.len() == 64 && digest.bytes().all(|c| c.is_ascii_digit() || (b'a'..=b'f').contains(&c)),
            "SHUICANMOU_UPDATE_CONFIG_SHA256 must be the SHA256 of the exact trusted public configuration");
        println!("cargo:rustc-env=SHUICANMOU_UPDATE_CONFIG_SHA256={digest}");
    }
    println!("cargo:rerun-if-changed=launcher.rc");
    println!("cargo:rerun-if-changed=../app/assets/caishui.ico");
    println!("cargo:rerun-if-changed=launcher.manifest");
    println!("cargo:rerun-if-env-changed=SYY_WINDRES");
    if env::var("CARGO_CFG_TARGET_OS").as_deref() != Ok("windows") {
        return;
    }
    let resource = PathBuf::from(env::var_os("OUT_DIR").unwrap()).join("launcher-res.o");
    let compiler = env::var_os("SYY_WINDRES").unwrap_or_else(|| "windres".into());
    let status = Command::new(compiler)
        .args([
            "--codepage=65001",
            "--target",
            "pe-x86-64",
            "--input",
            "launcher.rc",
            "--output-format",
            "coff",
            "--output",
        ])
        .arg(&resource)
        .status()
        .expect("Windows resource compiler required; set SYY_WINDRES");
    assert!(status.success(), "launcher resource build failed");
    println!("cargo:rustc-link-arg-bin=Launcher={}", resource.display());
}
