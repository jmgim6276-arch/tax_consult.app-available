#ifndef MANUALUPDATEFETCH_H
#define MANUALUPDATEFETCH_H
#include <QElapsedTimer>
#include <QMutex>
#include <QMutexLocker>
#include <QThread>
#include <QUrl>
#include <QSaveFile>
#include <QCryptographicHash>
#include "automaticupdate.h"
#ifdef Q_OS_WIN
#include <windows.h>
#include <winhttp.h>
#endif

// Anonymous, bounded HTTPS read. No accounts, device identifiers or financial
// inputs are sent. Optional streamed downloads are pinned by size and SHA256;
// this transport never executes an installer.
class ManualUpdateFetch : public QThread {
public:
    explicit ManualUpdateFetch(const QUrl& feed,QObject* parent):QThread(parent),m_feed(feed) {}
    void SetDownload(const QString& path,qint64 size,const QString& hash,const QString& version) {
        m_output=path;m_size=size;m_hash=hash;m_version=version;
    }
    void SetBridge(int limit = 131072) { m_bridge = true; m_limit = limit; }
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
        Internet session(WinHttpOpen(m_bridge ? L"CaishuiBridge/1209" : L"CaishuiReleaseCheck/1",4,WINHTTP_NO_PROXY_NAME,WINHTTP_NO_PROXY_BYPASS,0));
        if(!session.value || !WinHttpSetTimeouts(session.value,10000,10000,10000,m_output.isEmpty()?10000:60000))return;
        Internet connection(WinHttpConnect(session.value,reinterpret_cast<LPCWSTR>(m_feed.host().utf16()),443,0));
        if(!connection.value || isInterruptionRequested())return;
        QString path=m_feed.path(QUrl::FullyEncoded);
        if(m_bridge && m_feed.hasQuery())path += "?" + m_feed.query(QUrl::FullyEncoded);
        HINTERNET request=WinHttpOpenRequest(connection.value,L"GET",reinterpret_cast<LPCWSTR>(path.utf16()),
            nullptr,WINHTTP_NO_REFERER,WINHTTP_DEFAULT_ACCEPT_TYPES,WINHTTP_FLAG_SECURE);
        if(!request)return;
        {QMutexLocker lock(&m_mutex);if(isInterruptionRequested()){WinHttpCloseHandle(request);return;}m_request=request;}
        struct RequestScope {ManualUpdateFetch* owner;~RequestScope(){QMutexLocker lock(&owner->m_mutex);if(owner->m_request){WinHttpCloseHandle(owner->m_request);owner->m_request=nullptr;}}} scope{this};
        DWORD redirect=WINHTTP_OPTION_REDIRECT_POLICY_NEVER,disable=WINHTTP_DISABLE_COOKIES,logon=WINHTTP_AUTOLOGON_SECURITY_LEVEL_HIGH;
        if(!WinHttpSetOption(request,WINHTTP_OPTION_REDIRECT_POLICY,&redirect,sizeof(redirect))||
           !WinHttpSetOption(request,WINHTTP_OPTION_DISABLE_FEATURE,&disable,sizeof(disable))||
           !WinHttpSetOption(request,WINHTTP_OPTION_AUTOLOGON_POLICY,&logon,sizeof(logon)))return;
        if(!WinHttpSendRequest(request,L"Cache-Control: no-cache\r\n",DWORD(-1L),WINHTTP_NO_REQUEST_DATA,0,0,0)||
           !WinHttpReceiveResponse(request,nullptr))return;
        DWORD status=0,length=sizeof(status);
        if(!WinHttpQueryHeaders(request,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,WINHTTP_HEADER_NAME_BY_INDEX,
                                &status,&length,WINHTTP_NO_HEADER_INDEX))return;
        statusCode=int(status);
        if(status!=200 && status!=204)return;
        QSaveFile output(m_output);QCryptographicHash digest(QCryptographicHash::Sha256);qint64 received=0;
        if(!m_output.isEmpty() && (status!=200 || m_size<=0 || m_size>512LL*1024*1024 || !output.open(QIODevice::WriteOnly)))return;
        QElapsedTimer elapsed;elapsed.start();
        while(!isInterruptionRequested()) {
            char block[65536];DWORD count=0;
            if(!WinHttpReadData(request,block,sizeof(block),&count))return;
            if(!count){
                if(!m_output.isEmpty()) {
                    if(received!=m_size || QString::fromLatin1(digest.result().toHex())!=m_hash || !output.commit())return;
                    ManualUpdates::Release release;release.bytes=m_size;release.sha256=m_hash;release.version=m_version;
                    if(!AutomaticUpdate::Verify(m_output,release))return;
                }
                succeeded=true;return;
            }
            if(m_output.isEmpty()) {
                if(bytes.size()+int(count)>m_limit||elapsed.elapsed()>30000){bytes.clear();return;}
                bytes.append(block,int(count));
            } else {
                received+=count;
                if(received>m_size || elapsed.elapsed()>30*60*1000 || output.write(block,count)!=qint64(count))return;
                digest.addData(block,count);
            }
        }
#endif
    }
private:
    bool m_bridge=false;
    int m_limit=131072;
    QUrl m_feed;
    QString m_output,m_hash,m_version;
    qint64 m_size=0;
    QMutex m_mutex;
#ifdef Q_OS_WIN
    HINTERNET m_request=nullptr;
#endif
};
#endif
