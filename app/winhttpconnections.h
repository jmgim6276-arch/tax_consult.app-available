#pragma once
#ifdef Q_OS_WIN
#include <QMap>
#include <QMutex>
#include <QSharedPointer>
#include <QUrl>
#include <windows.h>
#include <winhttp.h>

namespace HttpConnections {
// WinHTTP options supported by Windows 10; the Qt 5.9 MinGW SDK predates them.
constexpr DWORD EnableProtocol = 133, Http2 = 1, Decompression = 118, Gzip = 1;
struct Endpoint {
    HINTERNET session = nullptr;
    HINTERNET connection = nullptr;
    ~Endpoint() {
        if (connection) WinHttpCloseHandle(connection);
        if (session) WinHttpCloseHandle(session);
    }
};

inline QSharedPointer<Endpoint> acquire(const QUrl& url, const wchar_t* agent, bool async = false)
{
    const int port = url.port(url.scheme()=="https" ? 443 : 80);
    const QString key = url.scheme() + "|" + url.host() + "|" + QString::number(port) + "|" +
                        QString::fromWCharArray(agent) + (async ? "|async" : "|sync");
    static QMutex mutex;
    static QMap<QString,QSharedPointer<Endpoint>> pool;
    QMutexLocker lock(&mutex);
    auto existing = pool.value(key);
    if (existing) return existing;
    auto endpoint = QSharedPointer<Endpoint>::create();
    const DWORD proxy = url.host()=="127.0.0.1" || url.host()=="localhost" ? WINHTTP_ACCESS_TYPE_NO_PROXY : 4;
    endpoint->session = WinHttpOpen(agent, proxy, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS,
                                    async ? WINHTTP_FLAG_ASYNC : 0);
    if (!endpoint->session) return {};
    DWORD protocol = Http2, attempts = 1;
    // Protocol negotiation is optional. Certificate, redirect and cookie policy remain on each request.
    if (url.scheme()=="https") WinHttpSetOption(endpoint->session,EnableProtocol,&protocol,sizeof(protocol));
    if (!WinHttpSetOption(endpoint->session,WINHTTP_OPTION_CONNECT_RETRIES,&attempts,sizeof(attempts))
        || !WinHttpSetTimeouts(endpoint->session,10000,10000,10000,10000)) return {};
    endpoint->connection = WinHttpConnect(endpoint->session,reinterpret_cast<LPCWSTR>(url.host().utf16()),
                                          INTERNET_PORT(port),0);
    if (!endpoint->connection) return {};
    // Production uses a fixed set of TLS origins and user agents. Outstanding requests retain their own lease.
    if (pool.size()>=12) pool.erase(pool.begin());
    pool.insert(key,endpoint);
    return endpoint;
}

inline void acceptGzip(HINTERNET request)
{
    DWORD gzip = Gzip;
    WinHttpSetOption(request,Decompression,&gzip,sizeof(gzip));
}
}
#endif
