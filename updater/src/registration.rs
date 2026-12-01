//! Maintain the Windows installer's per-copy record after an atomic release switch.
use super::Updater;
use anyhow::{ensure, Context, Result};
use std::{ffi::OsStr, os::windows::ffi::OsStrExt, path::Path, ptr};
use windows_sys::Win32::{
    Foundation::{CloseHandle, GetLastError, ERROR_ALREADY_EXISTS, ERROR_FILE_NOT_FOUND, HANDLE},
    System::{Registry::*, Threading::CreateMutexW, WindowsProgramming::GetPrivateProfileStringW},
};

fn wide(value: impl AsRef<OsStr>) -> Vec<u16> {
    value.as_ref().encode_wide().chain(Some(0)).collect()
}

struct Mutex(HANDLE);
impl Drop for Mutex {
    fn drop(&mut self) {
        unsafe {
            CloseHandle(self.0);
        }
    }
}

struct Key(HKEY);
impl Drop for Key {
    fn drop(&mut self) {
        unsafe {
            RegCloseKey(self.0);
        }
    }
}
impl Key {
    fn open(path: &str) -> Result<Option<Self>> {
        let mut key = ptr::null_mut();
        let code = unsafe {
            RegOpenKeyExW(
                HKEY_CURRENT_USER,
                wide(path).as_ptr(),
                0,
                KEY_QUERY_VALUE | KEY_SET_VALUE | KEY_WOW64_32KEY,
                &mut key,
            )
        };
        if code == ERROR_FILE_NOT_FOUND {
            return Ok(None);
        }
        ensure!(code == 0, "cannot open installation registration ({code})");
        Ok(Some(Self(key)))
    }
    fn get(&self, name: &str) -> Result<String> {
        let mut text = vec![0u16; 32768];
        let mut bytes = (text.len() * 2) as u32;
        let code = unsafe {
            RegGetValueW(
                self.0,
                ptr::null(),
                wide(name).as_ptr(),
                RRF_RT_REG_SZ,
                ptr::null_mut(),
                text.as_mut_ptr().cast(),
                &mut bytes,
            )
        };
        ensure!(
            code == 0 && bytes >= 2 && bytes % 2 == 0,
            "invalid installation registration ({code})"
        );
        Ok(String::from_utf16(&text[..(bytes as usize / 2) - 1])?)
    }
    fn owns(&self, root: &Path) -> Result<bool> {
        Ok(Path::new(&self.get("InstallLocation")?)
            .canonicalize()
            .ok()
            .as_deref()
            == Some(root))
    }
    fn set_version(&self, version: &str) -> Result<()> {
        if self.get("DisplayVersion")? == version {
            return Ok(());
        }
        let data = wide(version);
        let code = unsafe {
            RegSetValueExW(
                self.0,
                wide("DisplayVersion").as_ptr(),
                0,
                REG_SZ,
                data.as_ptr().cast(),
                (data.len() * 2) as u32,
            )
        };
        ensure!(code == 0, "cannot record active version ({code})");
        Ok(())
    }
}

fn ini(file: &Path, section: &str, key: &str) -> Result<String> {
    let mut out = [0u16; 128];
    let n = unsafe {
        GetPrivateProfileStringW(
            wide(section).as_ptr(),
            wide(key).as_ptr(),
            ptr::null(),
            out.as_mut_ptr(),
            out.len() as u32,
            wide(file).as_ptr(),
        )
    } as usize;
    ensure!(n < out.len() - 1, "invalid installation metadata");
    Ok(String::from_utf16(&out[..n])?)
}

pub(crate) fn sync(updater: &Updater) -> Result<()> {
    let file = updater.path("installation.ini")?;
    if !file.try_exists()? {
        return Ok(());
    }
    let product = ini(&file, "managed", "product")?;
    if product.is_empty() {
        return Ok(());
    } // Older/standalone installs have no registrar.
    ensure!(
        product.len() <= 64
            && product
                .bytes()
                .all(|b| b.is_ascii_alphanumeric() || b == b'-' || b == b'_'),
        "invalid installer product"
    );
    let base = ini(&file, "managed", "installerVersion")?;
    ensure!(
        base.split('.').count() == 4
            && base.split('.').all(|n| !n.is_empty()
                && n.bytes().all(|b| b.is_ascii_digit())
                && n.parse::<u16>().is_ok()),
        "invalid installer version"
    );
    let index: u32 = ini(&file, "copy", "index")?.parse()?;
    ensure!(index > 0, "invalid install copy index");
    // NSIS holds this same named object throughout installation and removal.
    let handle = unsafe {
        CreateMutexW(
            ptr::null(),
            0,
            wide(format!(r"Local\Install-{product}")).as_ptr(),
        )
    };
    let exists = unsafe { GetLastError() } == ERROR_ALREADY_EXISTS;
    ensure!(!handle.is_null(), "cannot lock installation registration");
    let _guard = Mutex(handle);
    if exists {
        return Ok(());
    }
    // Read current again *under* the product gate. A prior launch might have waited
    // while another root became the default or this release rolled back.
    let release = updater.state()?.active;
    let manifest = updater.release_manifest(&release, false)?;
    ensure!(manifest.schema == 2, "managed inventory required");
    let copy = if index == 1 {
        format!("{product}-{base}")
    } else {
        format!("{product}-{base}-copy-{index}")
    };
    let key = Key::open(&format!(
        r"Software\Microsoft\Windows\CurrentVersion\Uninstall\{copy}"
    ))?
    .context("missing installation registration")?;
    ensure!(
        key.owns(&updater.root)?,
        "copy registration belongs to another directory"
    );
    key.set_version(&release.version)?;
    if let Some(global) = Key::open(&format!(r"Software\CaishuiAnalysis\Desktop\{product}"))? {
        if global.owns(&updater.root)? {
            global.set_version(&release.version)?;
        }
    }
    synchronize_guide(updater, &manifest, false)?;
    Ok(())
}

fn synchronize_guide(updater: &Updater, manifest: &super::Manifest, remove: bool) -> Result<()> {
    let file = updater.path("installation.ini")?;
    if !file.try_exists()? || ini(&file, "installer", "ownsManagedGuide")? != "1" {
        return Ok(());
    }
    let initial = ini(&file, "managed", "initialGuideSha256")?;
    if !initial.is_empty() {
        let branded = ini(&file, "managed", "guideName")? == "使用说明.txt";
        super::guide::synchronize(updater, manifest, &initial, remove, branded)?;
    }
    Ok(())
}

pub(crate) fn remove_owned_guide(updater: &Updater) -> Result<()> {
    let file = updater.path("installation.ini")?;
    if !file.try_exists()? || ini(&file, "managed", "initialGuideSha256")?.is_empty() {
        return Ok(());
    }
    let manifest = updater.release_manifest(&updater.state()?.active, false)?;
    synchronize_guide(updater, &manifest, true)
}
