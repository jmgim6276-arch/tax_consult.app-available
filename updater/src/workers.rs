use anyhow::Result;
use std::path::Path;

#[cfg(windows)]
pub(crate) fn under(versions: &Path) -> Result<bool> {
    use std::{ffi::OsString, io, mem, os::windows::ffi::OsStringExt, path::PathBuf};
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
    let prefix = format!("{}\\", norm(versions));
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
            let process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, 0, entry.th32ProcessID);
            if !process.is_null() {
                let process = Handle(process);
                let mut len = path.len() as u32;
                if QueryFullProcessImageNameW(process.0, 0, path.as_mut_ptr(), &mut len) != 0 {
                    let image = PathBuf::from(OsString::from_wide(&path[..len as usize]));
                    if norm(&image).starts_with(&prefix) {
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
pub(crate) fn under(_: &Path) -> Result<bool> {
    Ok(false)
}
