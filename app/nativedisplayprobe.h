#pragma once
#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QRect>
#include <QLibrary>
#ifdef Q_OS_WIN
#include <windows.h>
#include <wtsapi32.h>
#endif

namespace NativeDisplayProbe {
struct Monitor {
    QString device;
    QRect workAreaPixels;
    int effectiveDpi=0;
};
struct Observation {
    bool reliable=false;
    bool remoteKnown=false;
    bool remote=false;
    QList<Monitor> monitors;
    QString detail;
};
inline QJsonObject ToJson(const Observation& input)
{
    QJsonArray monitors;
    for(const auto& m:input.monitors)monitors.append(QJsonObject{{"device",m.device},{"effectiveDpi",m.effectiveDpi},
        {"workAreaPixels",QJsonArray{m.workAreaPixels.x(),m.workAreaPixels.y(),m.workAreaPixels.width(),m.workAreaPixels.height()}}});
    return QJsonObject{{"reliable",input.reliable},{"remoteKnown",input.remoteKnown},{"remote",input.remote},
        {"detail",input.detail},{"monitors",monitors}};
}
#ifdef Q_OS_WIN
namespace Detail {
typedef HANDLE (WINAPI *SetThreadContext)(HANDLE);
typedef HANDLE (WINAPI *WindowContext)(HWND);
typedef int (WINAPI *Awareness)(HANDLE);
typedef UINT (WINAPI *WindowDpi)(HWND);
struct State {
    Observation observation;
    WindowContext context=nullptr;
    Awareness awareness=nullptr;
    WindowDpi dpi=nullptr;
    bool allValid=true;
};
inline BOOL CALLBACK Monitor(HMONITOR handle,HDC,LPRECT,LPARAM parameter)
{
    auto& state=*reinterpret_cast<State*>(parameter);
    MONITORINFOEXW info={};info.cbSize=sizeof(info);
    if(!GetMonitorInfoW(handle,&info)){state.allValid=false;return TRUE;}
    // An unshown, non-activating owned window queries the monitor's *native*
    // effective DPI in a temporary per-monitor thread context. No screenshots,
    // setting changes, Qt private APIs or second application launch.
    HWND probe=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,L"STATIC",L"",WS_POPUP,
        info.rcMonitor.left+1,info.rcMonitor.top+1,1,1,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    const int mode=probe?state.awareness(state.context(probe)):-1;
    const UINT dpi=probe?state.dpi(probe):0;
    if(probe)DestroyWindow(probe);
    if(!probe || mode!=2 || dpi<48 || dpi>768){state.allValid=false;return TRUE;}
    NativeDisplayProbe::Monitor monitor;monitor.device=QString::fromWCharArray(info.szDevice);
    monitor.workAreaPixels=QRect(info.rcWork.left,info.rcWork.top,
        info.rcWork.right-info.rcWork.left,info.rcWork.bottom-info.rcWork.top);monitor.effectiveDpi=int(dpi);
    if(monitor.workAreaPixels.isEmpty() || monitor.device.isEmpty())state.allValid=false;
    state.observation.monitors.append(monitor);return TRUE;
}
}
#endif
inline Observation Read()
{
    Observation result;
#ifdef Q_OS_WIN
    QLibrary user32(QStringLiteral("user32"));
    auto setContext=reinterpret_cast<Detail::SetThreadContext>(user32.resolve("SetThreadDpiAwarenessContext"));
    Detail::State state;
    state.context=reinterpret_cast<Detail::WindowContext>(user32.resolve("GetWindowDpiAwarenessContext"));
    state.awareness=reinterpret_cast<Detail::Awareness>(user32.resolve("GetAwarenessFromDpiAwarenessContext"));
    state.dpi=reinterpret_cast<Detail::WindowDpi>(user32.resolve("GetDpiForWindow"));
    if(!setContext || !state.context || !state.awareness || !state.dpi){result.detail="native-dpi-api-unavailable";return result;}
    QLibrary wts(QStringLiteral("wtsapi32"));
    typedef BOOL (WINAPI *SessionQuery)(HANDLE,DWORD,WTS_INFO_CLASS,LPWSTR*,DWORD*);
    typedef void (WINAPI *FreeMemory)(PVOID);
    auto query=reinterpret_cast<SessionQuery>(wts.resolve("WTSQuerySessionInformationW"));
    auto freeMemory=reinterpret_cast<FreeMemory>(wts.resolve("WTSFreeMemory"));
    LPWSTR buffer=nullptr;DWORD bytes=0;
    if(query && freeMemory && query(nullptr,DWORD(-1),WTSClientProtocolType,&buffer,&bytes)) {
        if(buffer && bytes>=sizeof(USHORT)) {
            state.observation.remoteKnown=true;
            state.observation.remote=*reinterpret_cast<USHORT*>(buffer)!=0 || GetSystemMetrics(SM_REMOTESESSION)!=0;
        }
        if(buffer)freeMemory(buffer);
    }
    const HANDLE previous=setContext(reinterpret_cast<HANDLE>(-3));
    if(!previous){result.detail="temporary-per-monitor-context-unavailable";return result;}
    const bool enumerated=EnumDisplayMonitors(nullptr,nullptr,Detail::Monitor,reinterpret_cast<LPARAM>(&state));
    const bool restored=setContext(previous)!=nullptr;
    result=state.observation;
    result.reliable=enumerated && restored && state.allValid && !result.monitors.isEmpty();
    result.detail=result.reliable?"native-window-dpi-query/context-restored":"native-query-or-context-restore-failed";
#else
    result.detail="non-windows-system-path";
#endif
    return result;
}
}
