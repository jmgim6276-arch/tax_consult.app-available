#include "accounttransport.h"

#include <QElapsedTimer>
#ifdef Q_OS_WIN
#include <windows.h>
#include <winhttp.h>
#endif

AccountTransport::AccountTransport(const QUrl& origin, const QString& path, const QByteArray& body,
                                   const QByteArray& access, bool get, QObject* parent, int maxBytes)
    : QThread(parent), m_origin(origin), m_path(path), m_body(body), m_access(access), m_get(get),
      m_maxBytes(qBound(1,maxBytes,16*1024*1024)) {}

bool AccountTransport::ValidOrigin(const QUrl& origin, bool allowLoopback)
{
    if (!origin.isValid() || origin.host().isEmpty() || !origin.userInfo().isEmpty()
        || origin.hasQuery() || origin.hasFragment()
        || (!origin.path().isEmpty() && origin.path() != "/")) return false;
    return origin.scheme() == "https" || (allowLoopback && origin.scheme() == "http"
        && origin.host() == "127.0.0.1");
}

void AccountTransport::run()
{
    reply.error = "network_unavailable";
#ifdef Q_OS_WIN
    struct Handle {
        HINTERNET value;
        explicit Handle(HINTERNET v) : value(v) {}
        ~Handle() { if (value) WinHttpCloseHandle(value); }
    };
    // Windows handles TLS and proxies. Never bypass certificate validation or
    // forward a bearer token/password to a redirected origin (Issue #10).
    const DWORD proxyMode = m_origin.host() == "127.0.0.1" ? WINHTTP_ACCESS_TYPE_NO_PROXY : 4;
    Handle session(WinHttpOpen(L"CaishuiAccounts/1", proxyMode,
                              WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
    if (!session.value || !WinHttpSetTimeouts(session.value, 10000, 10000, 10000, 10000)) return;
    Handle connection(WinHttpConnect(session.value, reinterpret_cast<LPCWSTR>(m_origin.host().utf16()),
                       INTERNET_PORT(m_origin.port(m_origin.scheme() == "https" ? 443 : 80)), 0));
    if (!connection.value) return;
    Handle request(WinHttpOpenRequest(connection.value, m_get ? L"GET" : L"POST",
                       reinterpret_cast<LPCWSTR>(m_path.utf16()), nullptr,
                       WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                       m_origin.scheme() == "https" ? WINHTTP_FLAG_SECURE : 0));
    if (!request.value) return;
    DWORD redirect = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    DWORD disable = WINHTTP_DISABLE_COOKIES;
    DWORD autoLogon = WINHTTP_AUTOLOGON_SECURITY_LEVEL_HIGH;
    if (!WinHttpSetOption(request.value, WINHTTP_OPTION_REDIRECT_POLICY, &redirect, sizeof(redirect))
        || !WinHttpSetOption(request.value, WINHTTP_OPTION_DISABLE_FEATURE, &disable, sizeof(disable))
        || !WinHttpSetOption(request.value, WINHTTP_OPTION_AUTOLOGON_POLICY, &autoLogon, sizeof(autoLogon))) return;
    QString headers = QStringLiteral("Accept: application/json\r\nContent-Type: application/json\r\n");
    if(m_path.startsWith("/api/v2/content/"))headers+=QStringLiteral("X-Caishui-Social-Schema: 2\r\n");
    if (!m_access.isEmpty()) headers += QStringLiteral("Authorization: Bearer ") + QString::fromLatin1(m_access) + "\r\n";
    if (!WinHttpSendRequest(request.value, reinterpret_cast<LPCWSTR>(headers.utf16()), DWORD(headers.size()),
            m_body.isEmpty() ? WINHTTP_NO_REQUEST_DATA : m_body.data(), DWORD(m_body.size()), DWORD(m_body.size()), 0)
        || !WinHttpReceiveResponse(request.value, nullptr)) return;
    DWORD status = 0, size = sizeof(status);
    if (!WinHttpQueryHeaders(request.value, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                            WINHTTP_HEADER_NAME_BY_INDEX, &status, &size, WINHTTP_NO_HEADER_INDEX)) return;
    reply.status = int(status);
    WCHAR retry[32] = {}; size = sizeof(retry);
    if (WinHttpQueryHeaders(request.value, WINHTTP_QUERY_CUSTOM, L"Retry-After", retry, &size, WINHTTP_NO_HEADER_INDEX))
        reply.retryAfter = qBound(1, QString::fromWCharArray(retry).toInt(), 3600);
    QElapsedTimer timer; timer.start();
    while (true) {
        char buffer[8192]; DWORD read = 0;
        if (!WinHttpReadData(request.value, buffer, sizeof(buffer), &read)) return;
        if (!read) break;
        if (reply.body.size() + int(read) > m_maxBytes || timer.elapsed() > 20000) {
            reply.body.clear(); reply.error = "invalid_response"; return;
        }
        reply.body.append(buffer, int(read));
    }
    reply.error.clear();
#endif
    m_body.fill('\0'); m_access.fill('\0');
}
