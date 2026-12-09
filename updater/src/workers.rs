use anyhow::Result;
use crate::Updater;

#[cfg(windows)]
pub(crate) fn under(updater: &Updater) -> Result<bool> {
    use crate::manifest::{regular, verify};
    use std::{collections::HashSet, ffi::OsString, fs, io, mem, os::windows::ffi::OsStringExt, path::{Path, PathBuf}};
    use windows_sys::Win32::{
        Foundation::{CloseHandle, ERROR_NO_MORE_FILES, HANDLE, INVALID_HANDLE_VALUE},
        System::{
            Diagnostics::ToolHelp::{
                CreateToolhelp32Snapshot, Process32FirstW, Process32NextW, PROCESSENTRY32W,
                TH32CS_SNAPPROCESS,
            },
            Threading::{
                OpenProcess, QueryFullProcessImageNameW, PROCESS_QUERY_LIMITED_INFORMATION,
            },
        },
    };
    struct Handle(HANDLE);
    impl Drop for Handle {
        fn drop(&mut self) {
            unsafe {
                CloseHandle(self.0);
            }
        }
    }
    // Only inspect image locations. A detached installed PDF/parser process can
    // still hold resources after Qt exits, whereas an external Word viewer
    // or a helper belonging to a different installation must remain independent.
    let norm = |p: &Path| {
        let path = p.to_string_lossy().replace('/', "\\");
        let path = if let Some(tail) = path.strip_prefix(r"\\?\UNC\") {
            format!(r"\\{tail}")
        } else {
            path.strip_prefix(r"\\?\").unwrap_or(&path).to_owned()
        };
        path.to_lowercase()
    };
    // Read every installed manifest so a detached helper from a previous
    // release is covered even after an upgrade or a partial uninstall.
    let mut names = HashSet::new();
    let mut images = HashSet::new();
    for entry in fs::read_dir(updater.path("manifests")?)? {
        let path = entry?.path();
        if path.extension().and_then(|v| v.to_str()) != Some("json") || !regular(&path)? {
            continue;
        }
        let manifest = verify(&fs::read(&path)?, &updater.config, false)?;
        anyhow::ensure!(path.file_stem().and_then(|v| v.to_str()) == Some(&manifest.release_id), "manifest filename mismatch");
        let root = updater.path(&format!("versions/{}", manifest.release_id))?;
        for asset in manifest.files {
            let image = Path::new(&asset.path);
            if image.extension().is_some_and(|v| v.eq_ignore_ascii_case("exe")) {
                if let Some(name) = image.file_name() {
                    names.insert(name.to_string_lossy().to_lowercase());
                    images.insert(norm(&root.join(image)));
                }
            }
        }
    }
    if names.is_empty() {
        return Ok(false);
    }
    unsafe {
        let raw = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if raw == INVALID_HANDLE_VALUE {
            return Err(io::Error::last_os_error().into());
        }
        let snapshot = Handle(raw);
        let mut entry: PROCESSENTRY32W = mem::zeroed();
        entry.dwSize = mem::size_of::<PROCESSENTRY32W>() as u32;
        let mut more = Process32FirstW(snapshot.0, &mut entry);
        let mut path = vec![0u16; 32768];
        while more != 0 {
            let end = entry.szExeFile.iter().position(|&c| c == 0).unwrap_or(entry.szExeFile.len());
            let basename = String::from_utf16_lossy(&entry.szExeFile[..end]).to_lowercase();
            if !names.contains(&basename) {
                more = Process32NextW(snapshot.0, &mut entry);
                continue;
            }
            let process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, 0, entry.th32ProcessID);
            if !process.is_null() {
                let process = Handle(process);
                let mut len = path.len() as u32;
                if QueryFullProcessImageNameW(process.0, 0, path.as_mut_ptr(), &mut len) != 0 {
                    let image = PathBuf::from(OsString::from_wide(&path[..len as usize]));
                    if images.contains(&norm(&image)) {
                        return Ok(true);
                    }
                }
            }
            more = Process32NextW(snapshot.0, &mut entry);
        }
        let err = io::Error::last_os_error();
        if err.raw_os_error() != Some(ERROR_NO_MORE_FILES as i32) {
            return Err(err.into());
        }
    }
    Ok(false)
}
#[cfg(not(windows))]
pub(crate) fn under(_: &Updater) -> Result<bool> {
    Ok(false)
}
