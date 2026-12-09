use std::{env, path::PathBuf, process::Command};

fn main() {
    if env::var("CARGO_CFG_TARGET_OS").as_deref() != Ok("windows") {
        return;
    }
    let dir = PathBuf::from("../packaging/windows");
    for file in ["excel-parser.rc", "helper.manifest", "helper-version.rcinc"] {
        println!("cargo:rerun-if-changed={}", dir.join(file).display());
    }
    println!("cargo:rerun-if-env-changed=SYY_WINDRES");
    let target = match env::var("CARGO_CFG_TARGET_ARCH").unwrap().as_str() {
        "x86_64" => "pe-x86-64",
        "x86" => "pe-i386",
        other => panic!("unsupported Windows build architecture: {other}"),
    };
    let output = PathBuf::from(env::var_os("OUT_DIR").unwrap()).join("excel-resource.o");
    let status = Command::new(env::var_os("SYY_WINDRES").unwrap_or_else(|| "windres".into()))
        .args(["--codepage=65001", "--target", target, "-O", "coff", "-I"])
        .arg(&dir).arg(dir.join("excel-parser.rc")).arg(&output)
        .status().expect("resource compiler is required for Windows builds");
    assert!(status.success(), "failed to compile Excel helper metadata");
    println!("cargo:rustc-link-arg-bin=excel-parser={}", output.display());
    println!("cargo:rustc-link-arg-bin=excel-parser=-pie");
    let entry = if target == "pe-i386" { "_mainCRTStartup" } else { "mainCRTStartup" };
    println!("cargo:rustc-link-arg-bin=excel-parser=-Wl,-e,{entry}");
    println!("cargo:rustc-link-arg-bin=excel-parser=-Wl,--dynamicbase,--nxcompat");
}
