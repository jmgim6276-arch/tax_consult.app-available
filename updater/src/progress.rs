//! A native installation-progress window lives on its own message-pump thread.
use std::sync::mpsc::{self, Receiver, Sender};
use std::thread::{self, JoinHandle};

#[cfg(all(test, windows))]
mod tests;

pub(crate) struct ProgressWindow {
    messages: Option<Sender<(u32, String)>>,
    thread: Option<JoinHandle<()>>,
}

impl ProgressWindow {
    pub(crate) fn open() -> Self {
        let (messages, receiver) = mpsc::channel();
        let thread = thread::spawn(move || run(receiver));
        Self {
            messages: Some(messages),
            thread: Some(thread),
        }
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
fn run(messages: Receiver<(u32, String)>) {
    for _ in messages {}
}

#[cfg(windows)]
fn run(messages: Receiver<(u32, String)>) {
    use std::{
        mem, ptr,
        sync::mpsc::RecvTimeoutError,
        time::Duration,
    };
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
        let width = 420;
        let height = 142;
        let window = CreateWindowExW(
            WS_EX_APPWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
            w!("STATIC"),
            w!("税参谋2.0 · 正在升级"),
            WS_POPUP | WS_CAPTION | WS_SYSMENU,
            (GetSystemMetrics(SM_CXSCREEN) - width) / 2,
            (GetSystemMetrics(SM_CYSCREEN) - height) / 2,
            width,
            height,
            ptr::null_mut(),
            ptr::null_mut(),
            ptr::null_mut(),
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
        let mut msg: MSG = mem::zeroed();
        loop {
            while PeekMessageW(&mut msg, ptr::null_mut(), 0, 0, PM_REMOVE) != 0 {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            match messages.recv_timeout(Duration::from_millis(35)) {
                Ok((percent, text)) => {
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
        DestroyWindow(window);
    }
}
