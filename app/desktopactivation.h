#ifndef DESKTOPACTIVATION_H
#define DESKTOPACTIVATION_H
#include <QApplication>
#include <QCryptographicHash>
#include <QElapsedTimer>
#include <QStandardPaths>
#include <QWidget>
#include <QThread>
#include <QDesktopWidget>
#include <QFileInfo>
#include <QFile>
#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace DesktopActivation {
inline QWidget* Target(){
    if(auto* modal=QApplication::activeModalWidget())if(modal->isVisible())return modal;
    for(auto* window:QApplication::topLevelWidgets())
        if(window->property("desktopActivationRoot").toBool()&&(window->isVisible()||window->isMinimized()))return window;
    for(auto* window:QApplication::topLevelWidgets())
        if(window->property("desktopActivationRoot").toBool())return window;
    return nullptr;
}
// Only called in response to startup, successful login, or a repeated launch.
inline bool Present(QWidget* target){
    if(!target)return false;
    QWidget* root=target;
    while(root->parentWidget())root=root->parentWidget()->window();
    if(root->isMinimized())root->setWindowState(root->windowState()&~Qt::WindowMinimized);
    if(target->isMinimized())target->setWindowState(target->windowState()&~Qt::WindowMinimized);
    root->show();
    auto desktop=QApplication::desktop();
    bool onScreen=false;
    for(int i=0;i<desktop->screenCount();++i)
        onScreen |= desktop->availableGeometry(i).intersected(target->frameGeometry()).width()>=32
                 && desktop->availableGeometry(i).intersected(target->frameGeometry()).height()>=32;
    if(!onScreen)target->move(desktop->availableGeometry().center()-target->rect().center());
    target->show();target->raise();target->activateWindow();
#ifdef Q_OS_WIN
    const HWND handle=reinterpret_cast<HWND>(target->winId());
    const bool foreground=SetForegroundWindow(handle)!=FALSE || GetForegroundWindow()==handle;
    target->setProperty("desktopActivationAttention",!foreground);
    if(!foreground){
        FLASHWINFO flash={sizeof(FLASHWINFO),handle,FLASHW_TRAY|FLASHW_TIMERNOFG,3,0};FlashWindowEx(&flash);
    }
    return foreground;
#else
    return target->isActiveWindow();
#endif
}
class Instance:public QWidget {
public:
    enum Result{Primary,Notified,Unresponsive,Unavailable,NoWindow,Attention};
    explicit Instance(const QString& identity=QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)){
        setObjectName("desktopActivationBroker");
        setAttribute(Qt::WA_DontShowOnScreen);
        m_key="CaishuiActivation_"+QString::fromLatin1(QCryptographicHash::hash(identity.toUtf8(),QCryptographicHash::Sha256).toHex());
    }
    ~Instance(){
#ifdef Q_OS_WIN
        if(m_primary){RemovePropW(reinterpret_cast<HWND>(winId()),reinterpret_cast<LPCWSTR>(m_key.utf16()));ReleaseMutex(m_mutex);}
        if(m_mutex)CloseHandle(m_mutex);
        if(m_owner)CloseHandle(m_owner);
#endif
    }
    Result Start(){
#ifdef Q_OS_WIN
        if(m_primary)return Primary;
        if(m_owner){CloseHandle(m_owner);m_owner=nullptr;}
        m_broker=nullptr;
        if(!m_mutex){
            const QString mutex="Local\\"+m_key;
            m_mutex=CreateMutexW(nullptr,FALSE,reinterpret_cast<LPCWSTR>(mutex.utf16()));
            if(!m_mutex)return Unavailable;
            m_message=RegisterWindowMessageW(L"CaishuiDesktopActivate_v1");
            if(!m_message)return Unavailable;
        }
        const DWORD ownership=WaitForSingleObject(m_mutex,0);
        if(ownership==WAIT_OBJECT_0||ownership==WAIT_ABANDONED){
            if(!SetPropW(reinterpret_cast<HWND>(winId()),reinterpret_cast<LPCWSTR>(m_key.utf16()),reinterpret_cast<HANDLE>(1))){ReleaseMutex(m_mutex);return Unavailable;}
            m_primary=true;return Primary;
        }
        if(ownership!=WAIT_TIMEOUT)return Unavailable;
        QElapsedTimer timer;timer.start();
        HWND found=nullptr;
        while(!found&&timer.elapsed()<1800){
            Search search{reinterpret_cast<LPCWSTR>(m_key.utf16()),nullptr};
            EnumWindows(&FindWindow,reinterpret_cast<LPARAM>(&search));
            found=search.window;if(!found)QThread::msleep(25);
        }
        if(!found)return Unresponsive;
        DWORD process=0;GetWindowThreadProcessId(found,&process);
        m_broker=found;
        m_owner=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION|SYNCHRONIZE,FALSE,process);
        if(process)AllowSetForegroundWindow(process);
        DWORD_PTR response=0;
        const auto sent=SendMessageTimeoutW(found,m_message,0,0,SMTO_ABORTIFHUNG|SMTO_BLOCK,1500,&response);
        if(!sent)return Unresponsive;
        if(response==1)return Notified;
        if(response==2){
            // The process launched by the shortcut may have foreground rights
            // even when Windows declined its peer's request.
            VisibleWindow visible{process,nullptr};
            EnumWindows(&FindVisible,reinterpret_cast<LPARAM>(&visible));
            if(visible.window){
                SetForegroundWindow(visible.window);
                FlashWindow(visible.window,TRUE);
                return Notified;
            }
        }
        return response==3?NoWindow:Attention;
#else
        return Unavailable;
#endif
    }
    bool requestHandoff(){
#ifdef Q_OS_WIN
        DWORD_PTR reply=0;
        return m_broker && SendMessageTimeoutW(m_broker,RegisterWindowMessageW(L"CaishuiDesktopHandoff_v1"),0,0,
            SMTO_ABORTIFHUNG|SMTO_BLOCK,1200,&reply) && reply==1;
#else
        return false;
#endif
    }
    bool forceReopen(){
#if defined(Q_OS_WIN) && !defined(CAISHUI_ACCOUNT_CLIENT)
        if(!m_owner)return false;
        if(WaitForSingleObject(m_owner,0)==WAIT_OBJECT_0)return true;
        DWORD pid=0;GetWindowThreadProcessId(m_broker,&pid);
        if(pid!=GetProcessId(m_owner) || !GetPropW(m_broker,reinterpret_cast<LPCWSTR>(m_key.utf16())))return false;
        wchar_t path[32768];DWORD count=32768;
        using ImagePath = BOOL (WINAPI*)(HANDLE,DWORD,LPWSTR,PDWORD);
        const auto imagePath=reinterpret_cast<ImagePath>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"QueryFullProcessImageNameW"));
        if(!imagePath||!imagePath(m_owner,0,path,&count))return false;
        const QString image=QString::fromWCharArray(path,count);
        if(QFileInfo(image).canonicalFilePath().compare(QFileInfo(QCoreApplication::applicationFilePath()).canonicalFilePath(),Qt::CaseInsensitive)!=0){
            QFile file(image);
            if(!file.open(QIODevice::ReadOnly))return false;
            QCryptographicHash hash(QCryptographicHash::Sha256);
            if(!hash.addData(&file))return false;
            const auto digest=hash.result().toHex();
            if(digest!="4a0f5fda3ced48f8a71c8c46d5f31ed880909cf063ff34976d1a2a184e25d720"
               && digest!="f4eefebcaea9a841bce51615168af5352ba3ea20dc0d5fc6cb760b413d1ea975")return false;
        }
        // The retained process handle pins the process identity across confirmation.
        HANDLE terminate=OpenProcess(PROCESS_TERMINATE,FALSE,pid);
        if(!terminate)return false;
        const bool ended=TerminateProcess(terminate,29)!=FALSE;
        CloseHandle(terminate);
        return ended && WaitForSingleObject(m_owner,5000)==WAIT_OBJECT_0;
#else
        return false;
#endif
    }
protected:
    bool nativeEvent(const QByteArray& type,void* message,long* result)override{
#ifdef Q_OS_WIN
        auto* event=static_cast<MSG*>(message);
        if(m_primary && event->message==RegisterWindowMessageW(L"CaishuiDesktopHandoff_v1")){
            *result=0;
            if(!Target()){
                qApp->setProperty("desktopHandoffRequested",true);
                *result=1;
            }
            return true;
        }
        if(m_primary&&event->message==m_message){
            QWidget* target=Target();
            // Startup may still be loading public content; the login path presents
            // its window once ready. Acknowledgement never creates a workspace.
            *result=target?(Present(target)?1:2):3;return true;
        }
#endif
        return QWidget::nativeEvent(type,message,result);
    }
private:
    QString m_key;
    bool m_primary=false;
#ifdef Q_OS_WIN
    struct Search{LPCWSTR key;HWND window;};
    struct VisibleWindow{DWORD pid;HWND window;};
    static BOOL CALLBACK FindVisible(HWND window,LPARAM value){
        auto* query=reinterpret_cast<VisibleWindow*>(value);
        DWORD pid=0;GetWindowThreadProcessId(window,&pid);
        if(pid==query->pid && IsWindowVisible(window) && IsWindowEnabled(window)
           && !IsIconic(window) && MonitorFromWindow(window,MONITOR_DEFAULTTONULL)){
            query->window=window;return FALSE;
        }
        return TRUE;
    }
    static BOOL CALLBACK FindWindow(HWND window,LPARAM value){
        auto* search=reinterpret_cast<Search*>(value);
        if(GetPropW(window,search->key)){search->window=window;return FALSE;}return TRUE;
    }
    HANDLE m_mutex=nullptr;
    HANDLE m_owner=nullptr;
    HWND m_broker=nullptr;
    UINT m_message=0;
#endif
};
}
#endif
