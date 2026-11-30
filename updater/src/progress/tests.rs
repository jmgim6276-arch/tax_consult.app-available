use super::ProgressWindow;
use std::{
    ptr, thread,
    time::{Duration, Instant},
};
use windows_sys::{
    core::w,
    Win32::{
        Foundation::{HWND, POINT, RECT},
        UI::{
            Controls::{PBM_GETPOS, PROGRESS_CLASSW},
            WindowsAndMessaging::*,
        },
    },
};

struct Cover(HWND);

impl Drop for Cover {
    fn drop(&mut self) {
        unsafe { DestroyWindow(self.0) };
    }
}

fn wait_for<T>(timeout: Duration, mut inspect: impl FnMut() -> Option<T>) -> T {
    let deadline = Instant::now() + timeout;
    loop {
        if let Some(value) = inspect() {
            return value;
        }
        assert!(
            Instant::now() < deadline,
            "timed out waiting for the expected Windows UI"
        );
        thread::sleep(Duration::from_millis(15));
    }
}

unsafe fn progress_controls() -> Option<(HWND, HWND, HWND)> {
    let mut window = ptr::null_mut();
    loop {
        window = FindWindowExW(
            ptr::null_mut(),
            window,
            w!("STATIC"),
            w!("税参谋2.0 · 正在升级"),
        );
        if window.is_null() {
            return None;
        }
        let mut owner = 0;
        GetWindowThreadProcessId(window, &mut owner);
        if owner == std::process::id() && IsWindowVisible(window) != 0 {
            let label = FindWindowExW(window, ptr::null_mut(), w!("STATIC"), ptr::null());
            let bar = FindWindowExW(window, ptr::null_mut(), PROGRESS_CLASSW, ptr::null());
            if !label.is_null() && !bar.is_null() {
                return Some((window, label, bar));
            }
        }
    }
}

unsafe fn text(label: HWND) -> String {
    let mut data = [0_u16; 128];
    let len = GetWindowTextW(label, data.as_mut_ptr(), data.len() as i32);
    String::from_utf16_lossy(&data[..len as usize])
}

unsafe fn root_at(point: POINT) -> HWND {
    GetAncestor(WindowFromPoint(point), GA_ROOT)
}

#[test]
#[ignore = "requires an unlocked interactive Windows desktop for the short occlusion check"]
fn progress_starts_exposed_and_yields_to_other_windows() {
    // A small, non-activating window models an obstructed launch. Only this fixture is moved.
    unsafe {
        let center_x = GetSystemMetrics(SM_CXSCREEN) / 2;
        let center_y = GetSystemMetrics(SM_CYSCREEN) / 2;
        let cover = Cover(CreateWindowExW(
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST,
            w!("BUTTON"),
            w!("QA"),
            WS_POPUP,
            center_x - 48,
            center_y - 15,
            96,
            54,
            ptr::null_mut(),
            ptr::null_mut(),
            ptr::null_mut(),
            ptr::null(),
        ));
        assert!(!cover.0.is_null());
        ShowWindow(cover.0, SW_SHOWNOACTIVATE);
        let progress = ProgressWindow::open();
        let (window, label, bar) = wait_for(Duration::from_secs(3), || progress_controls());
        let mut rect = RECT::default();
        assert_ne!(GetWindowRect(bar, &mut rect), 0);
        let point = POINT {
            x: (rect.left + rect.right) / 2,
            y: (rect.top + rect.bottom) / 2,
        };
        let mut covering = RECT::default();
        assert_ne!(GetWindowRect(cover.0, &mut covering), 0);
        assert!(
            point.x >= covering.left
                && point.x < covering.right
                && point.y >= covering.top
                && point.y < covering.bottom,
            "invalid fixture location"
        );
        let initial_text = text(label);
        let initial_value = SendMessageW(bar, PBM_GETPOS, 0, 0);
        let exposed = root_at(point) == window;
        println!("initial label={initial_text}, value={initial_value}, exposed={exposed}");
        assert!(
            exposed,
            "another window covered the first visible progress frame"
        );
        assert_eq!(initial_text, "正在准备升级　0%");
        assert_eq!(initial_value, 0);
        assert_ne!(
            GetForegroundWindow(),
            window,
            "progress stole keyboard focus"
        );

        let opened = Instant::now();
        progress.report(12, "正在准备新版文件");
        wait_for(Duration::from_millis(800), || {
            (text(label) == "正在准备新版文件　12%" && SendMessageW(bar, PBM_GETPOS, 0, 0) == 12)
                .then_some(())
        });
        assert_eq!(
            root_at(point),
            window,
            "first numerical progress was covered"
        );
        println!("visible label=正在准备新版文件　12%, value=12");
        wait_for(Duration::from_secs(3), || {
            (GetWindowLongW(window, GWL_EXSTYLE) as u32 & WS_EX_TOPMOST == 0
                && root_at(point) == cover.0)
                .then_some(())
        });
        println!(
            "returned to normal window order after {} ms",
            opened.elapsed().as_millis()
        );
        for percent in [28, 76, 100] {
            progress.report(percent, "正在核对新版文件");
            let expected = format!("正在核对新版文件　{percent}%");
            wait_for(Duration::from_secs(1), || {
                (text(label) == expected && SendMessageW(bar, PBM_GETPOS, 0, 0) == percent as isize)
                    .then_some(())
            });
            assert_eq!(
                root_at(point),
                cover.0,
                "progress updates raised the window again"
            );
            assert_ne!(GetForegroundWindow(), window);
            println!("updated label={expected}, underlying fixture remains exposed");
        }
        drop(progress);
        assert_eq!(IsWindow(window), 0);
    }
}
