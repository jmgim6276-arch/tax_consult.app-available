#ifndef DESKTOPACTIVATION_H
#define DESKTOPACTIVATION_H
#include <QApplication>
#include <QCryptographicHash>
#include <QElapsedTimer>
#include <QStandardPaths>
#include <QWidget>
#include <QThread>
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
    return nullptr;
}
// Only called in response to startup, successful login, or a repeated launch.
inline bool Present(QWidget* target){
    if(!target)return false;
    QWidget* root=target;
    while(root->parentWidget())root=root->parentWidget()->window();
    if(root->isMinimized())root->setWindowState(root->windowState()&~Qt::WindowMinimized);
    if(target->isMinimized())target->setWindowState(target->windowState()&~Qt::WindowMinimized);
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
    enum Result{Primary,Notified,Unresponsive,Unavailable};
    explicit Instance(const QString& identity=QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)){
        setObjectName("desktopActivationBroker");
        setAttribute(Qt::WA_DontShowOnScreen);
        m_key="CaishuiActivation_"+QString::fromLatin1(QCryptographicHash::hash(identity.toUtf8(),QCryptographicHash::Sha256).toHex());
    }
    ~Instance(){
#ifdef Q_OS_WIN
        if(m_primary){RemovePropW(reinterpret_cast<HWND>(winId()),reinterpret_cast<LPCWSTR>(m_key.utf16()));ReleaseMutex(m_mutex);}
        if(m_mutex)CloseHandle(m_mutex);
#endif
    }
    Result Start(){
#ifdef Q_OS_WIN
        if(m_primary)return Primary;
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
        if(process)AllowSetForegroundWindow(process);
        DWORD_PTR response=0;
        const auto sent=SendMessageTimeoutW(found,m_message,0,0,SMTO_ABORTIFHUNG|SMTO_BLOCK,1500,&response);
        return sent&&response?Notified:Unresponsive;
#else
        return Unavailable;
#endif
    }
protected:
    bool nativeEvent(const QByteArray& type,void* message,long* result)override{
#ifdef Q_OS_WIN
        auto* event=static_cast<MSG*>(message);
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
    static BOOL CALLBACK FindWindow(HWND window,LPARAM value){
        auto* search=reinterpret_cast<Search*>(value);
        if(GetPropW(window,search->key)){search->window=window;return FALSE;}return TRUE;
    }
    HANDLE m_mutex=nullptr;
    UINT m_message=0;
#endif
};
}
#endif
