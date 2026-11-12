#ifndef MANUALUPDATEFETCH_H
#define MANUALUPDATEFETCH_H
#include <QElapsedTimer>
#include <QMutex>
#include <QMutexLocker>
#include <QThread>
#include <QUrl>
#ifdef Q_OS_WIN
#include <windows.h>
#include <winhttp.h>
#endif

// Anonymous, bounded HTTPS read. No accounts, device identifiers or financial
// inputs are sent, and this class cannot download or execute an installer.
class ManualUpdateFetch : public QThread {
public:
    explicit ManualUpdateFetch(const QUrl& feed,QObject* parent):QThread(parent),m_feed(feed) {}
    QByteArray bytes;
    bool succeeded=false;
    int statusCode=0;
    void Cancel() {
        requestInterruption();
#ifdef Q_OS_WIN
        QMutexLocker lock(&m_mutex);
        if(m_request) {WinHttpCloseHandle(m_request);m_request=nullptr;}
#endif
    }
protected:
    void run() override {
#ifdef Q_OS_WIN
        struct Internet { HINTERNET value; explicit Internet(HINTERNET v):value(v){} ~Internet(){if(value)WinHttpCloseHandle(value);} };
        Internet session(WinHttpOpen(L"CaishuiReleaseCheck/1",4,WINHTTP_NO_PROXY_NAME,WINHTTP_NO_PROXY_BYPASS,0));
        if(!session.value || !WinHttpSetTimeouts(session.value,4000,4000,4000,4000))return;
        Internet connection(WinHttpConnect(session.value,reinterpret_cast<LPCWSTR>(m_feed.host().utf16()),443,0));
        if(!connection.value || isInterruptionRequested())return;
        const QString path=m_feed.path(QUrl::FullyEncoded);
        HINTERNET request=WinHttpOpenRequest(connection.value,L"GET",reinterpret_cast<LPCWSTR>(path.utf16()),
            nullptr,WINHTTP_NO_REFERER,WINHTTP_DEFAULT_ACCEPT_TYPES,WINHTTP_FLAG_SECURE);
        if(!request)return;
        {QMutexLocker lock(&m_mutex);if(isInterruptionRequested()){WinHttpCloseHandle(request);return;}m_request=request;}
        struct RequestScope {ManualUpdateFetch* owner;~RequestScope(){QMutexLocker lock(&owner->m_mutex);if(owner->m_request){WinHttpCloseHandle(owner->m_request);owner->m_request=nullptr;}}} scope{this};
        DWORD redirect=WINHTTP_OPTION_REDIRECT_POLICY_NEVER,disable=WINHTTP_DISABLE_COOKIES,logon=WINHTTP_AUTOLOGON_SECURITY_LEVEL_HIGH;
        if(!WinHttpSetOption(request,WINHTTP_OPTION_REDIRECT_POLICY,&redirect,sizeof(redirect))||
           !WinHttpSetOption(request,WINHTTP_OPTION_DISABLE_FEATURE,&disable,sizeof(disable))||
           !WinHttpSetOption(request,WINHTTP_OPTION_AUTOLOGON_POLICY,&logon,sizeof(logon)))return;
        if(!WinHttpSendRequest(request,L"Accept: application/json\r\nCache-Control: no-cache\r\n",DWORD(-1L),WINHTTP_NO_REQUEST_DATA,0,0,0)||
           !WinHttpReceiveResponse(request,nullptr))return;
        DWORD status=0,length=sizeof(status);
        if(!WinHttpQueryHeaders(request,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,WINHTTP_HEADER_NAME_BY_INDEX,
                                &status,&length,WINHTTP_NO_HEADER_INDEX))return;
        statusCode=int(status);
        if(status!=200 && status!=204)return;
        QElapsedTimer elapsed;elapsed.start();
        while(!isInterruptionRequested()) {
            char block[8192];DWORD count=0;
            if(!WinHttpReadData(request,block,sizeof(block),&count))return;
            if(!count){succeeded=true;return;}
            if(bytes.size()+int(count)>131072||elapsed.elapsed()>12000){bytes.clear();return;}
            bytes.append(block,int(count));
        }
#endif
    }
private:
    QUrl m_feed;
    QMutex m_mutex;
#ifdef Q_OS_WIN
    HINTERNET m_request=nullptr;
#endif
};
#endif
