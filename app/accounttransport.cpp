#include "accounttransport.h"

#include <QElapsedTimer>
#include <QUuid>
#ifdef Q_OS_WIN
#include <windows.h>
#include <winhttp.h>
#endif

AccountTransport::AccountTransport(const QUrl& origin, const QString& path, const QByteArray& body,
                                   const QByteArray& access, bool get, QObject* parent, int maxBytes)
    : QThread(parent), m_origin(origin), m_path(path), m_body(body), m_access(access), m_get(get),
      m_maxBytes(qBound(1,maxBytes,16*1024*1024)) {
    reply.requestId = QUuid::createUuid().toString().mid(1, 36);
}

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
    struct ClearSecrets {
        QByteArray &body, &access;
        ~ClearSecrets() { body.fill(0); access.fill(0); }
    } clearSecrets{m_body, m_access};
#ifdef Q_OS_WIN
    auto failed = [this](const char* stage) {
        const DWORD code = GetLastError();
        reply.stage = stage; reply.systemError = code;
        switch (code) {
        case ERROR_WINHTTP_TIMEOUT: reply.error = "network_timeout"; break;
        case ERROR_WINHTTP_NAME_NOT_RESOLVED: reply.error = "name_resolution"; break;
        case ERROR_WINHTTP_SECURE_FAILURE:
        case ERROR_WINHTTP_CLIENT_AUTH_CERT_NEEDED: reply.error = "tls_error"; break;
        case ERROR_WINHTTP_AUTODETECTION_FAILED:
        case ERROR_WINHTTP_BAD_AUTO_PROXY_SCRIPT:
        case ERROR_WINHTTP_UNABLE_TO_DOWNLOAD_SCRIPT: reply.error = "proxy_error"; break;
        }
    };
    struct Handle {
        HINTERNET value;
        explicit Handle(HINTERNET v) : value(v) {}
        ~Handle() { if (value) WinHttpCloseHandle(value); }
    };
    // Windows handles TLS and proxies. Never bypass certificate validation or
    // forward a bearer token/password to a redirected origin (Issue #10).
    const DWORD proxyMode = m_origin.host() == "127.0.0.1" ? WINHTTP_ACCESS_TYPE_NO_PROXY : 4;
    const bool verifySession = m_get && m_path == "/api/v2/session";
    QElapsedTimer requestClock; requestClock.start();
    Handle session(WinHttpOpen(L"CaishuiAccounts/1", proxyMode,
                              WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
    const int initialTimeout = verifySession ? 3500 : 10000;
    if (!session.value || !WinHttpSetTimeouts(session.value, initialTimeout, initialTimeout, initialTimeout, 10000)) { failed("open"); return; }
    if (verifySession) {
        DWORD attempts = 1;
        if (!WinHttpSetOption(session.value, WINHTTP_OPTION_CONNECT_RETRIES, &attempts, sizeof(attempts))) { failed("policy"); return; }
    }
    Handle connection(WinHttpConnect(session.value, reinterpret_cast<LPCWSTR>(m_origin.host().utf16()),
                       INTERNET_PORT(m_origin.port(m_origin.scheme() == "https" ? 443 : 80)), 0));
    if (!connection.value) { failed("connect"); return; }
    Handle request(WinHttpOpenRequest(connection.value, m_get ? L"GET" : L"POST",
                       reinterpret_cast<LPCWSTR>(m_path.utf16()), nullptr,
                       WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                       m_origin.scheme() == "https" ? WINHTTP_FLAG_SECURE : 0));
    if (!request.value) { failed("request"); return; }
    auto receiveBudget = [&](const char* stage) {
        if (!verifySession) return true;
        const int remaining = 15000 - int(requestClock.elapsed());
        if (remaining <= 0) { reply.error = "network_timeout"; reply.stage = stage; return false; }
        if (!WinHttpSetTimeouts(request.value, initialTimeout, initialTimeout, initialTimeout, qMin(10000, remaining))) {
            failed(stage); return false;
        }
        return true;
    };
    DWORD redirect = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    DWORD disable = WINHTTP_DISABLE_COOKIES;
    DWORD autoLogon = WINHTTP_AUTOLOGON_SECURITY_LEVEL_HIGH;
    if (!WinHttpSetOption(request.value, WINHTTP_OPTION_REDIRECT_POLICY, &redirect, sizeof(redirect))
        || !WinHttpSetOption(request.value, WINHTTP_OPTION_DISABLE_FEATURE, &disable, sizeof(disable))
        || !WinHttpSetOption(request.value, WINHTTP_OPTION_AUTOLOGON_POLICY, &autoLogon, sizeof(autoLogon))) { failed("policy"); return; }
    QString headers = QStringLiteral("Accept: application/json\r\nContent-Type: application/json\r\n");
    if(m_path.startsWith("/api/v2/content/"))headers+=QStringLiteral("X-Caishui-Social-Schema: 2\r\n");
    headers += QStringLiteral("X-Request-ID: ") + reply.requestId + "\r\n";
    if (!m_access.isEmpty()) headers += QStringLiteral("Authorization: Bearer ") + QString::fromLatin1(m_access) + "\r\n";
    if (!WinHttpSendRequest(request.value, reinterpret_cast<LPCWSTR>(headers.utf16()), DWORD(headers.size()),
            m_body.isEmpty() ? WINHTTP_NO_REQUEST_DATA : m_body.data(), DWORD(m_body.size()), DWORD(m_body.size()), 0)) { failed("send"); return; }
    if (!receiveBudget("headers")) return;
    if (!WinHttpReceiveResponse(request.value, nullptr)) { failed("headers"); return; }
    DWORD status = 0, size = sizeof(status);
    if (!WinHttpQueryHeaders(request.value, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                            WINHTTP_HEADER_NAME_BY_INDEX, &status, &size, WINHTTP_NO_HEADER_INDEX)) { failed("status"); return; }
    reply.status = int(status);
    WCHAR retry[32] = {}; size = sizeof(retry);
    if (WinHttpQueryHeaders(request.value, WINHTTP_QUERY_CUSTOM, L"Retry-After", retry, &size, WINHTTP_NO_HEADER_INDEX)) {
        bool ok = false; const int seconds = QString::fromWCharArray(retry).toInt(&ok);
        if (ok && seconds > 0) reply.retryAfter = qMin(seconds, 3600);
    }
    DWORD expected = 0; size = sizeof(expected);
    const bool sized = WinHttpQueryHeaders(request.value, WINHTTP_QUERY_CONTENT_LENGTH | WINHTTP_QUERY_FLAG_NUMBER,
                        WINHTTP_HEADER_NAME_BY_INDEX, &expected, &size, WINHTTP_NO_HEADER_INDEX);
    QElapsedTimer timer; timer.start();
    while (true) {
        char buffer[8192]; DWORD read = 0;
        if (!receiveBudget("body")) return;
        if (!WinHttpReadData(request.value, buffer, sizeof(buffer), &read)) { failed("body"); return; }
        if (!read) break;
        if (reply.body.size() + int(read) > m_maxBytes || timer.elapsed() > 20000) {
            reply.body.clear(); reply.stage = "body"; reply.error = timer.elapsed() > 20000 ? "network_timeout" : "invalid_response"; return;
        }
        reply.body.append(buffer, int(read));
    }
    if (sized && quint64(reply.body.size()) != expected) { reply.stage = "body"; reply.error = "incomplete_response"; return; }
    reply.stage = "complete"; reply.error.clear();
#endif
}
