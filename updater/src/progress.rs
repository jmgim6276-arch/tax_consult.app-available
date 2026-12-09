//! A native installation-progress window lives on its own message-pump thread.
use std::path::Path;
use std::sync::mpsc::{self, Receiver, Sender};
use std::sync::{
    atomic::{AtomicU8, Ordering},
    Arc,
};
use std::thread::{self, JoinHandle};
fn window_key(root: &Path) -> String {
    use sha2::{Digest, Sha256};
    format!(
        "ScmUpdate-{:x}",
        Sha256::digest(root.to_string_lossy().to_lowercase().as_bytes())
    )
}
#[cfg(windows)]
pub(crate) fn focus_existing(root: &Path) {
    use windows_sys::Win32::{
        Foundation::CloseHandle,
        System::Threading::{
            OpenProcess, QueryFullProcessImageNameW, PROCESS_QUERY_LIMITED_INFORMATION,
        },
        UI::WindowsAndMessaging::*,
    };
    struct OwnedWindow {
        property: Vec<u16>,
        exe: std::path::PathBuf,
    }
    unsafe extern "system" fn find(hwnd: windows_sys::Win32::Foundation::HWND, data: isize) -> i32 {
        let expected = unsafe { &*(data as *const OwnedWindow) };
        if unsafe { GetPropW(hwnd, expected.property.as_ptr()) }.is_null() {
            return 1;
        }
        let mut pid = 0;
        unsafe { GetWindowThreadProcessId(hwnd, &mut pid) };
        let process = unsafe { OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, 0, pid) };
        if process.is_null() {
            return 1;
        }
        let mut path = vec![0u16; 32768];
        let mut len = path.len() as u32;
        let ok = unsafe { QueryFullProcessImageNameW(process, 0, path.as_mut_ptr(), &mut len) };
        unsafe { CloseHandle(process) };
        let owner = std::path::PathBuf::from(String::from_utf16_lossy(&path[..len as usize]));
        if ok == 0 || owner.canonicalize().ok().as_ref() != Some(&expected.exe) {
            return 1;
        }
        unsafe {
            ShowWindow(hwnd, SW_SHOWNORMAL);
            SetForegroundWindow(hwnd)
        };
        0
    }
    let Ok(exe) = std::env::current_exe().and_then(|p| p.canonicalize()) else {
        return;
    };
    let target = OwnedWindow {
        property: window_key(root).encode_utf16().chain(Some(0)).collect(),
        exe,
    };
    unsafe {
        EnumWindows(Some(find), &target as *const _ as isize);
    }
}
#[cfg(not(windows))]
pub(crate) fn focus_existing(_: &Path) {}

#[cfg(all(test, windows))]
mod tests;

pub(crate) struct ProgressWindow {
    messages: Option<Sender<(u32, String)>>,
    thread: Option<JoinHandle<()>>,
    control: Arc<AtomicU8>,
}

impl ProgressWindow {
    pub(crate) fn open() -> Self {
        Self::create(String::new(), String::new(), false)
    }
    pub(crate) fn for_launch(root: &Path, version: &str) -> Self {
        Self::create(window_key(root), version.to_string(), true)
    }
    fn create(key: String, version: String, cancel: bool) -> Self {
        let (messages, receiver) = mpsc::channel();
        let control = Arc::new(AtomicU8::new(if cancel { 0 } else { 2 }));
        let state = control.clone();
        let thread = thread::spawn(move || run(receiver, state, key, version));
        Self {
            messages: Some(messages),
            thread: Some(thread),
            control,
        }
    }
    pub(crate) fn cancelled(&self) -> bool {
        self.control.load(Ordering::Acquire) == 1
    }
    pub(crate) fn begin_activation(&self) -> bool {
        self.control
            .compare_exchange(0, 2, Ordering::AcqRel, Ordering::Acquire)
            .is_ok()
    }

    pub(crate) fn report(&self, percent: u32, text: &str) {
        if let Some(sender) = &self.messages {
            let _ = sender.send((percent.min(100), text.to_owned()));
        }
    }
}

impl Drop for ProgressWindow {
    fn drop(&mut self) {
        self.messages.take();
        if let Some(thread) = self.thread.take() {
            let _ = thread.join();
        }
    }
}

#[cfg(not(windows))]
fn run(messages: Receiver<(u32, String)>, control: Arc<AtomicU8>, key: String, version: String) {
    for _ in messages {}
}

#[cfg(windows)]
fn run(messages: Receiver<(u32, String)>, control: Arc<AtomicU8>, key: String, version: String) {
    use std::{mem, ptr, sync::mpsc::RecvTimeoutError, time::Duration};
    use windows_sys::core::w;
    use windows_sys::Win32::{
        Graphics::Gdi::{GetStockObject, DEFAULT_GUI_FONT},
        System::LibraryLoader::GetModuleHandleW,
        UI::{
            Controls::{
                InitCommonControlsEx, ICC_PROGRESS_CLASS, INITCOMMONCONTROLSEX, PBM_SETPOS,
                PBM_SETRANGE32, PROGRESS_CLASSW,
            },
            WindowsAndMessaging::*,
        },
    };

    // Use Windows logical coordinates. The OS scales this system-dialog surface
    // together with its font on 150% and 300% desktops.
    unsafe {
        let classes = INITCOMMONCONTROLSEX {
            dwSize: mem::size_of::<INITCOMMONCONTROLSEX>() as u32,
            dwICC: ICC_PROGRESS_CLASS,
        };
        if InitCommonControlsEx(&classes) == 0 {
            return;
        }
        unsafe extern "system" fn procedure(
            hwnd: windows_sys::Win32::Foundation::HWND,
            msg: u32,
            wp: usize,
            lp: isize,
        ) -> isize {
            let state = unsafe { GetWindowLongPtrW(hwnd, GWLP_USERDATA) } as *const AtomicU8;
            if !state.is_null() && ((msg == WM_COMMAND && wp & 0xffff == 9101) || msg == WM_CLOSE) {
                let _ =
                    unsafe { &*state }.compare_exchange(0, 1, Ordering::AcqRel, Ordering::Acquire);
                return 0;
            }
            unsafe { DefWindowProcW(hwnd, msg, wp, lp) }
        }
        let class = w!("ScmNativeUpdateWindowV2");
        let inst = GetModuleHandleW(ptr::null());
        let mut wc: WNDCLASSW = mem::zeroed();
        wc.lpfnWndProc = Some(procedure);
        wc.hInstance = inst;
        wc.lpszClassName = class;
        wc.hCursor = LoadCursorW(ptr::null_mut(), IDC_ARROW);
        wc.hbrBackground = (windows_sys::Win32::Graphics::Gdi::COLOR_BTNFACE + 1) as _;
        RegisterClassW(&wc);
        let title: Vec<u16> = if version.is_empty() {
            "税参谋2.0 · 正在升级".into()
        } else {
            format!("税参谋2.0 · 正在自动更新到 {version}")
        }
        .encode_utf16()
        .chain(Some(0))
        .collect();
        let width = 420;
        let height = if version.is_empty() { 142 } else { 174 };
        let window = CreateWindowExW(
            WS_EX_APPWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
            class,
            title.as_ptr(),
            WS_POPUP | WS_CAPTION | WS_SYSMENU,
            (GetSystemMetrics(SM_CXSCREEN) - width) / 2,
            (GetSystemMetrics(SM_CYSCREEN) - height) / 2,
            width,
            height,
            ptr::null_mut(),
            ptr::null_mut(),
            inst,
            ptr::null(),
        );
        if window.is_null() {
            return;
        }
        // Use the launcher icon at the system icon sizes without changing keyboard focus.
        let instance = GetModuleHandleW(ptr::null());
        for (kind, cx, cy) in [
            (ICON_SMALL, SM_CXSMICON, SM_CYSMICON),
            (ICON_BIG, SM_CXICON, SM_CYICON),
        ] {
            let icon = LoadImageW(
                instance,
                1usize as *const u16,
                IMAGE_ICON,
                GetSystemMetrics(cx),
                GetSystemMetrics(cy),
                LR_SHARED,
            );
            if !icon.is_null() {
                SendMessageW(window, WM_SETICON, kind as usize, icon as isize);
            }
        }
        SetWindowLongPtrW(window, GWLP_USERDATA, Arc::as_ptr(&control) as isize);
        let prop: Vec<u16> = key.encode_utf16().chain(Some(0)).collect();
        if !key.is_empty() {
            SetPropW(window, prop.as_ptr(), 1_usize as _);
        }
        let cancel = if version.is_empty() {
            ptr::null_mut()
        } else {
            CreateWindowExW(
                0,
                w!("BUTTON"),
                w!("先用旧版"),
                WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                290,
                96,
                102,
                26,
                window,
                9101usize as _,
                inst,
                ptr::null(),
            )
        };
        let menu = GetSystemMenu(window, 0);
        if !menu.is_null() {
            EnableMenuItem(menu, SC_CLOSE, MF_BYCOMMAND | MF_GRAYED);
        }
        let label = CreateWindowExW(
            0,
            w!("STATIC"),
            w!("正在准备升级　0%"),
            WS_CHILD | WS_VISIBLE,
            20,
            16,
            376,
            26,
            window,
            ptr::null_mut(),
            ptr::null_mut(),
            ptr::null(),
        );
        let bar = CreateWindowExW(
            0,
            PROGRESS_CLASSW,
            ptr::null(),
            WS_CHILD | WS_VISIBLE,
            20,
            54,
            376,
            17,
            window,
            ptr::null_mut(),
            ptr::null_mut(),
            ptr::null(),
        );
        SendMessageW(
            label,
            WM_SETFONT,
            GetStockObject(DEFAULT_GUI_FONT) as usize,
            1,
        );
        SendMessageW(bar, PBM_SETRANGE32, 0, 100);
        // Keep this status window above ordinary windows for the operation's lifetime.
        // Show it once without moving keyboard focus. DestroyWindow releases its place in Z order.
        let position_flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
        if SetWindowPos(
            window,
            HWND_TOPMOST,
            0,
            0,
            0,
            0,
            position_flags | SWP_SHOWWINDOW,
        ) == 0
        {
            ShowWindow(window, SW_SHOWNOACTIVATE);
        }
        let mut shown = 0;
        let mut msg: MSG = mem::zeroed();
        loop {
            if !cancel.is_null() {
                windows_sys::Win32::UI::Input::KeyboardAndMouse::EnableWindow(
                    cancel,
                    i32::from(control.load(Ordering::Acquire) == 0),
                );
            }
            while PeekMessageW(&mut msg, ptr::null_mut(), 0, 0, PM_REMOVE) != 0 {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            match messages.recv_timeout(Duration::from_millis(35)) {
                Ok((percent, text)) => {
                    shown = shown.max(percent);
                    let percent = shown;
                    let label_text: Vec<_> = format!("{text}　{percent}%")
                        .encode_utf16()
                        .chain(Some(0))
                        .collect();
                    SetWindowTextW(label, label_text.as_ptr());
                    SendMessageW(bar, PBM_SETPOS, percent as usize, 0);
                }
                Err(RecvTimeoutError::Disconnected) => break,
                Err(RecvTimeoutError::Timeout) => {}
            }
        }
        if !key.is_empty() {
            RemovePropW(window, prop.as_ptr());
        }
        SetWindowLongPtrW(window, GWLP_USERDATA, 0);
        DestroyWindow(window);
    }
}
