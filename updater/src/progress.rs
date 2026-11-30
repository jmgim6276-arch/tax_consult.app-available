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
        time::{Duration, Instant},
    };
    use windows_sys::core::w;
    use windows_sys::Win32::{
        Graphics::Gdi::{GetStockObject, DEFAULT_GUI_FONT},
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
            WS_EX_APPWINDOW | WS_EX_DLGMODALFRAME | WS_EX_TOPMOST,
            w!("STATIC"),
            w!("税参谋2.0 · 正在升级"),
            WS_POPUP | WS_CAPTION,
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
        // Show the completed first frame even when the launching process has no activation rights.
        // Leave keyboard focus where the user put it. Subsequent progress messages never raise us.
        let opening_foreground = GetForegroundWindow();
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
        let mut opening_hint = true;
        let hint_deadline = Instant::now() + Duration::from_millis(1200);
        let mut msg: MSG = mem::zeroed();
        loop {
            while PeekMessageW(&mut msg, ptr::null_mut(), 0, 0, PM_REMOVE) != 0 {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            if opening_hint
                && (Instant::now() >= hint_deadline || GetForegroundWindow() != opening_foreground)
            {
                opening_hint =
                    SetWindowPos(window, HWND_NOTOPMOST, 0, 0, 0, 0, position_flags) == 0;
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
