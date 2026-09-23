#include "hostedaccountclient.h"
#include "hostedaccountorigin.h"

#include <QJsonDocument>
#ifdef Q_OS_WIN
#include <windows.h>
#include <winhttp.h>
#else
#include <QEventLoop>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QTimer>
#endif

namespace
{
#ifdef Q_OS_WIN
class InternetHandle
{
public:
    explicit InternetHandle(HINTERNET value = 0) : m_value(value) {}
    ~InternetHandle() { if (m_value) WinHttpCloseHandle(m_value); }
    HINTERNET Get() const { return m_value; }
private:
    HINTERNET m_value;
};

bool SendHttps(const QUrl& url, const QByteArray& method,
               const QByteArray& payload, const QByteArray& token,
               QByteArray* body, int* statusCode, QString* error)
{
    const std::wstring host = url.host().toStdWString();
    const std::wstring path = url.path(QUrl::FullyEncoded).toStdWString();
    const std::wstring methodName =
        QString::fromLatin1(method).toStdWString();

    InternetHandle session(WinHttpOpen(
        L"CaishuiAnalysis/0.1", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
        WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
    if (!session.Get())
    {
        *error = QStringLiteral("无法初始化 Windows HTTPS 连接");
        return false;
    }
    if (!WinHttpSetTimeouts(session.Get(), 8000, 8000, 8000, 8000))
    {
        *error = QStringLiteral("无法设置账号服务连接超时");
        return false;
    }
    InternetHandle connection(WinHttpConnect(
        session.Get(), host.c_str(), url.port(443), 0));
    if (!connection.Get())
    {
        *error = QStringLiteral("无法连接账号服务器");
        return false;
    }
    InternetHandle request(WinHttpOpenRequest(
        connection.Get(), methodName.c_str(), path.c_str(), 0,
        WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE));
    if (!request.Get())
    {
        *error = QStringLiteral("无法创建 HTTPS 请求");
        return false;
    }
    DWORD disabledFeatures = WINHTTP_DISABLE_REDIRECTS;
    if (!WinHttpSetOption(request.Get(), WINHTTP_OPTION_DISABLE_FEATURE,
                          &disabledFeatures, sizeof(disabledFeatures)))
    {
        *error = QStringLiteral("无法禁止账号服务跨站跳转");
        return false;
    }
    const std::wstring headers = L"Accept: application/json\r\n"
                                 L"Content-Type: application/json\r\n"
                                 L"Cache-Control: no-store\r\n";
    if (!WinHttpAddRequestHeaders(request.Get(), headers.c_str(), -1,
                                  WINHTTP_ADDREQ_FLAG_ADD))
    {
        *error = QStringLiteral("无法设置 HTTPS 请求头");
        return false;
    }
    if (!token.isEmpty())
    {
        const std::wstring authorization =
            QString::fromLatin1("Authorization: Bearer " + token).toStdWString();
        if (!WinHttpAddRequestHeaders(request.Get(), authorization.c_str(), -1,
                                      WINHTTP_ADDREQ_FLAG_ADD))
        {
            *error = QStringLiteral("无法设置登录凭证");
            return false;
        }
    }
    LPVOID requestData = payload.isEmpty()
        ? WINHTTP_NO_REQUEST_DATA
        : static_cast<LPVOID>(const_cast<char*>(payload.constData()));
    if (!WinHttpSendRequest(request.Get(), WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                            requestData, payload.size(), payload.size(), 0)
        || !WinHttpReceiveResponse(request.Get(), 0))
    {
        *error = QStringLiteral("账号服务连接或证书校验失败（Windows 错误 %1）")
            .arg(GetLastError());
        return false;
    }
    DWORD code = 0;
    DWORD codeSize = sizeof(code);
    if (!WinHttpQueryHeaders(request.Get(),
                             WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                             WINHTTP_HEADER_NAME_BY_INDEX, &code, &codeSize,
                             WINHTTP_NO_HEADER_INDEX))
    {
        *error = QStringLiteral("无法读取账号服务状态");
        return false;
    }
    *statusCode = static_cast<int>(code);
    char buffer[4096];
    DWORD read = 0;
    do
    {
        if (!WinHttpReadData(request.Get(), buffer, sizeof(buffer), &read))
        {
            *error = QStringLiteral("无法读取账号服务响应");
            return false;
        }
        if (body->size() + static_cast<int>(read) > 65536)
        {
            *error = QStringLiteral("账号服务响应过大");
            return false;
        }
        body->append(buffer, read);
    } while (read != 0);
    return true;
}
#else
bool SendHttps(const QUrl& url, const QByteArray& method,
               const QByteArray& payload, const QByteArray& token,
               QByteArray* body, int* statusCode, QString* error)
{
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Accept", "application/json");
    request.setRawHeader("Cache-Control", "no-store");
    if (!token.isEmpty())
        request.setRawHeader("Authorization", "Bearer " + token);
    QNetworkAccessManager manager;
    QNetworkReply* reply = method == "GET"
        ? manager.get(request) : manager.post(request, payload);
    QEventLoop loop;
    QTimer timeout;
    timeout.setSingleShot(true);
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    QObject::connect(&timeout, &QTimer::timeout, reply, &QNetworkReply::abort);
    timeout.start(8000);
    loop.exec();
    const bool timedOut = !timeout.isActive();
    timeout.stop();
    *statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    *body = reply->readAll();
    const QNetworkReply::NetworkError networkError = reply->error();
    delete reply;
    if (timedOut || (networkError != QNetworkReply::NoError && *statusCode == 0))
    {
        *error = QStringLiteral("账号服务连接或证书校验失败");
        return false;
    }
    return true;
}
#endif
}

HostedAccountClient::HostedAccountClient()
{
    const QString configured = QString::fromUtf8(CAISHUI_ACCOUNT_API_ORIGIN).trimmed();
    m_baseUrl = QUrl(configured);
    if (configured.isEmpty())
    {
        m_configurationError = QStringLiteral("尚未配置账号服务地址，请联系管理员");
    }
    else if (!m_baseUrl.isValid() || m_baseUrl.scheme() != QStringLiteral("https")
             || m_baseUrl.host().isEmpty() || !m_baseUrl.userInfo().isEmpty()
             || m_baseUrl.hasQuery() || m_baseUrl.hasFragment()
             || (m_baseUrl.path() != QString() && m_baseUrl.path() != QStringLiteral("/")))
    {
        m_configurationError = QStringLiteral("账号服务地址必须是有效的 HTTPS 域名");
    }
}

bool HostedAccountClient::IsConfigured() const
{
    return m_configurationError.isEmpty();
}

QString HostedAccountClient::ConfigurationError() const
{
    return m_configurationError;
}

bool HostedAccountClient::Request(const QByteArray& method, const QString& path,
                            const QJsonObject& input, bool authenticated,
                            QJsonObject* output, QString* error) const
{
    if (!IsConfigured())
    {
        *error = m_configurationError;
        return false;
    }

    QString base = m_baseUrl.toString();
    if (base.endsWith('/'))
        base.chop(1);
    const QUrl url(base + path);
    if (authenticated)
    {
        if (m_token.isEmpty())
        {
            *error = QStringLiteral("请重新登录");
            return false;
        }
    }
    QByteArray rawBody;
    int code = 0;
    const QByteArray payload = method == "GET"
        ? QByteArray() : QJsonDocument(input).toJson(QJsonDocument::Compact);
    if (!SendHttps(url, method, payload,
                    authenticated ? m_token.toLatin1() : QByteArray(),
                    &rawBody, &code, error))
        return false;
    const QJsonDocument body = QJsonDocument::fromJson(rawBody);
    if (!body.isObject())
    {
        *error = QStringLiteral("账号服务返回了无效响应");
        return false;
    }
    *output = body.object();
    if (code >= 200 && code < 300)
        return true;

    const QString serverError = output->value("error").toString();
    if (serverError == QStringLiteral("invalid_credentials"))
        *error = QStringLiteral("手机号或密码错误");
    else if (serverError == QStringLiteral("account_exists"))
        *error = QStringLiteral("该手机号已注册，请切换到“已有账号登录”；忘记密码请联系管理员");
    else if (serverError == QStringLiteral("weak_password"))
        *error = QStringLiteral("密码至少 10 位，不能使用常见或纯数字密码");
    else if (serverError == QStringLiteral("invalid_phone"))
        *error = QStringLiteral("请输入有效的 11 位手机号");
    else if (serverError == QStringLiteral("rate_limited"))
        *error = QStringLiteral("操作过于频繁，请稍后重试");
    else if (serverError == QStringLiteral("session_invalid"))
        *error = QStringLiteral("登录已在另一台设备使用或已失效，请重新登录");
    else
        *error = QStringLiteral("账号服务请求失败（%1）").arg(code);
    return false;
}

bool HostedAccountClient::Register(const QString& phone, const QString& password,
                             QString* error) const
{
    QJsonObject output;
    QJsonObject input;
    input.insert("phone", phone);
    input.insert("password", password);
    return Request("POST", "/api/v1/register", input, false, &output, error);
}

bool HostedAccountClient::Login(const QString& phone, const QString& password,
                          QString* status, QString* error)
{
    QJsonObject output;
    QJsonObject input;
    input.insert("phone", phone);
    input.insert("password", password);
    if (!Request("POST", "/api/v1/login", input, false, &output, error))
        return false;
    const QString receivedToken = output.value("token").toString();
    *status = output.value("status").toString();
    if (receivedToken.isEmpty() || status->isEmpty())
    {
        *error = QStringLiteral("账号服务返回了不完整的登录信息");
        return false;
    }
    m_token = receivedToken;
    return true;
}

QString HostedAccountClient::StateMessage(const QString& status) const
{
    if (status == QStringLiteral("pending"))
        return QStringLiteral("已登录，等待管理员开通权限");
    if (status == QStringLiteral("disabled"))
        return QStringLiteral("账号已停用，请联系管理员");
    if (status == QStringLiteral("expired"))
        return QStringLiteral("试用或使用期限已到，请联系管理员继续开通");
    return QStringLiteral("账号权限不可用");
}

bool HostedAccountClient::CheckAccess(QString* status, QString* error) const
{
    QJsonObject output;
    if (!Request("GET", "/api/v1/session", QJsonObject(), true, &output, error))
        return false;
    *status = output.value("status").toString();
    if (output.value("can_use").toBool() && *status == QStringLiteral("active"))
        return true;
    *error = StateMessage(*status);
    return false;
}

void HostedAccountClient::Logout() const
{
    QJsonObject output;
    QString ignoredError;
    Request("POST", "/api/v1/logout", QJsonObject(), true, &output, &ignoredError);
}
