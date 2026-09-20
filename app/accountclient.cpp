#include "accountclient.h"
#include "accounttransport.h"
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QUuid>

namespace {
bool Token(const QString& value) {
    return QRegularExpression("^[A-Za-z0-9_-]{43,128}$").match(value).hasMatch();
}
bool Phone(const QString& value) {
    return QRegularExpression("\\A1[3-9][0-9]{9}\\z").match(value).hasMatch();
}
QDateTime Date(const QJsonValue& value) {
    return QDateTime::fromString(value.toString(), Qt::ISODate);
}
}

AccountClient::AccountClient(const QUrl& origin, const QString& directory, bool allowLoopback,
                             WorkAuthorization* authorization, QObject* parent)
    : QObject(parent), m_origin(origin), m_allowLoopback(allowLoopback), m_store(directory),
      m_lock(QDir(directory).filePath("account.lock")), m_authorization(authorization)
{
    QDir().mkpath(directory);
    m_clock.start();
    m_lock.setStaleLockTime(0);
    m_message = QStringLiteral("已有账号请登录，首次使用请先注册。");
    // Jitter uses OS randomness, never financial input or device host names.
    const uint jitter = qHash(AccountStore::RandomSecret()) % 20001;
    m_timer.setInterval(110000 + int(jitter));
    connect(&m_timer, &QTimer::timeout, this, &AccountClient::Check);
}

AccountClient::~AccountClient() { if (m_transport) m_transport->wait(); }

QString AccountClient::StateDirectory(const QUrl& origin)
{
    const QByteArray hash = QCryptographicHash::hash(origin.toEncoded(), QCryptographicHash::Sha256).toHex();
    return QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)
        + "/CaishuiAnalysis/accounts/" + QString::fromLatin1(hash);
}

bool AccountClient::Start()
{
    if (m_started) return true;
    if (!AccountTransport::ValidOrigin(m_origin, m_allowLoopback)) { Fail("invalid_origin"); return false; }
    if (!m_lock.tryLock(0)) { Fail("already_running"); return false; }
    if (!m_store.Read(&m_state)) { Fail("storage_error"); return false; }
    if (m_state.isEmpty()) {
        m_state.insert("installation_id", QUuid::createUuid().toString().mid(1, 36));
        m_state.insert("device_secret", AccountStore::RandomSecret());
        m_state.insert("origin", m_origin.toString());
        if (!Token(m_state.value("device_secret").toString()) || !Save()) return false;
    }
    if (m_state.value("origin").toString() != m_origin.toString()
        || QUuid(m_state.value("installation_id").toString()).isNull()
        || !Token(m_state.value("device_secret").toString())) { Fail("storage_error"); return false; }
    m_started = true; m_timer.start();
    if (!m_state.value("refresh_token").toString().isEmpty()) Refresh();
    else emit Changed();
    return true;
}

bool AccountClient::Save()
{
    if (m_store.Write(m_state)) return true;
    m_authorization->Deny(); m_access.clear();
    m_message = QStringLiteral("无法安全保存登录凭证。请检查当前 Windows 用户的磁盘和文件权限，再重新打开软件。");
    m_started = false;
    emit Changed(); return false;
}

void AccountClient::Fail(const QString& code, bool clearSession)
{
    m_authorization->Deny();
    if (clearSession) {
        m_access.clear(); m_info = QJsonObject(); m_state.remove("refresh_token");
        if (!Save()) return;
    }
    static const QMap<QString, QString> messages = {
        {"invalid_credentials", QStringLiteral("手机号或密码不正确，或账号已停用。请核对后重试。")},
        {"invalid_phone", QStringLiteral("请输入 11 位中国大陆手机号。")},
        {"registration_not_available", QStringLiteral("该手机号尚未开通或当前无有效权限，暂不能注册。请核对号码并联系管理员。")},
        {"already_registered", QStringLiteral("该手机号已注册，请直接登录。忘记密码请联系管理员重置。")},
        {"reset_required", QStringLiteral("该账号需要重置密码，请联系管理员获取凭证，再进入“重置密码”。")},
        {"reset_token_required", QStringLiteral("请输入管理员提供的重置凭证。")},
        {"invalid_activation", QStringLiteral("手机号或重置凭证不正确，或凭证已过期。请核对或联系管理员重新获取。")},
        {"weak_password", QStringLiteral("密码强度不足。请使用至少 12 位的字母、数字和符号组合，避免常见密码或账号名称。")},
        {"invalid_session", QStringLiteral("登录已失效，请重新登录；如账号已停用，请联系服务人员。")},
        {"expired", QStringLiteral("使用权限已到期，请联系服务人员续期。本地文件仍可打开。")},
        {"not_started", QStringLiteral("使用权限尚未生效，请核对开通时间。")},
        {"not_granted", QStringLiteral("账号尚未开通使用权限，请联系服务人员。")},
        {"account_disabled", QStringLiteral("账号已停用，请联系服务人员。本地文件仍保留。")},
        {"device_limit_reached", QStringLiteral("账号已有 4 台设备。请在其他已登录电脑的“我的”中释放名额，或联系服务人员换机。")},
        {"device_identity_mismatch", QStringLiteral("设备凭证不匹配，请联系服务人员释放原设备名额。")},
        {"rate_limited", QStringLiteral("操作过于频繁，请按页面提示稍后重试。")},
        {"network_unavailable", QStringLiteral("暂时无法连接账号服务，请检查网络后点击“重新连接”。当前不能开始新任务，已导出的本地文件仍可打开。")},
        {"refresh_uncertain", QStringLiteral("登录续期未完成，请重新登录。为保护账号，本次不会重复使用旧凭证。")},
        {"storage_error", QStringLiteral("本机登录凭证无法读取，请检查 Windows 用户和文件权限，或联系服务人员。")},
        {"already_running", QStringLiteral("当前 Windows 用户已打开此账号客户端，请回到已打开的窗口。")},
        {"invalid_origin", QStringLiteral("账号服务地址未正确配置，请联系服务人员获取正确版本。")}
    };
    m_message = messages.value(code, QStringLiteral("账号操作未完成，请检查输入后重试；仍有问题请联系服务人员。"));
    if (code == "rate_limited") m_message += QStringLiteral("请等待 %1 秒。").arg(qMax<qint64>(1, (m_retryDeadline-m_clock.elapsed()+999)/1000));
    emit Changed();
}

void AccountClient::Login(const QString& username, const QString& password, const QString& deviceName)
{
    if (!m_started || Busy() || m_loggedOut) return;
    if (!m_runUsername.isEmpty() && m_runUsername != username) {
        m_message = QStringLiteral("切换账号前请关闭并重新打开软件，以清空上一账号的本轮输入和结果。"); emit Changed(); return;
    }
    if (!Phone(username)) { Fail("invalid_phone"); return; }
    if (password.isEmpty() || password.size() > 128 || deviceName.trimmed().isEmpty() || deviceName.size() > 80) {
        Fail("invalid_request"); return;
    }
    QJsonObject data {{"username", username}, {"password", password},
        {"installation_id", m_state.value("installation_id")}, {"device_secret", m_state.value("device_secret")},
        {"device_name", deviceName.trimmed()}, {"client_version", QCoreApplication::applicationVersion()}};
    m_authorization->Deny(); m_info = QJsonObject(); m_access.clear();
    m_state.remove("refresh_token"); if (!Save()) return;
    Send("login", "/api/v1/auth/login/", data);
}

void AccountClient::Register(const QString& phone, const QString& password)
{
    if (!m_started || Busy() || m_loggedOut || HasSession()) return;
    if (!Phone(phone)) { Fail("invalid_phone"); return; }
    if (password.size() < 12 || password.size() > 128) { Fail("weak_password"); return; }
    m_registerPhone = phone;
    Send("register", "/api/v1/auth/register/", {{"phone", phone}, {"password", password}});
}

void AccountClient::Activate(const QString& token, const QString& password, const QString& phone)
{
    if (!m_started || Busy() || m_loggedOut || HasSession()) return;
    if (!phone.isEmpty() && !Phone(phone)) { Fail("invalid_phone"); return; }
    if (token.isEmpty()) { Fail("reset_token_required"); return; }
    if (token.size() > 128) { Fail("invalid_activation"); return; }
    if (password.size() < 12 || password.size() > 128) {
        Fail("weak_password"); return;
    }
    QJsonObject data {{"activation_token", token}, {"password", password}};
    if (!phone.isEmpty()) data.insert("phone", phone);
    Send("activate", "/api/v1/auth/activate/", data);
}

void AccountClient::Send(const QString& action, const QString& path, const QJsonObject& data, bool get)
{
    if (Busy() || !m_started) return;
    if (m_clock.elapsed() < m_retryDeadline) { Fail("rate_limited"); return; }
    m_requestClock.restart();
    m_message = action == "login" ? QStringLiteral("正在登录…") : QStringLiteral("正在连接账号服务…");
    const bool authenticated = action == "me" || action == "logout" || action == "release";
    m_transport = new AccountTransport(m_origin, path, get ? QByteArray() : QJsonDocument(data).toJson(QJsonDocument::Compact),
                                       authenticated ? m_access : QByteArray(), get, this);
    connect(m_transport, &QThread::finished, this, [this, action]() { Finished(action); });
    m_transport->start(); emit Changed();
}

void AccountClient::Refresh()
{
    if (Busy() || m_clock.elapsed() < m_retryDeadline) return;
    const QString refresh = m_state.value("refresh_token").toString();
    if (!Token(refresh)) { Fail("invalid_session", true); return; }
    // Persist consumption before the network call: crash/ambiguous responses
    // require password login, never replay the consumed refresh token.
    m_state.remove("refresh_token");
    if (!Save()) return;
    Send("refresh", "/api/v1/auth/refresh/", {{"refresh_token", refresh}});
}

void AccountClient::Check()
{
    if (!m_started || Busy() || m_loggedOut) return;
    if (!m_access.isEmpty() && m_clock.elapsed() + 180000 < m_accessDeadline)
        Send("me", "/api/v1/me/", QJsonObject(), true);
    else if (!m_state.value("refresh_token").toString().isEmpty()) Refresh();
    else Fail("invalid_session", true);
}

void AccountClient::Logout()
{
    if (Busy() || !HasSession() || m_clock.elapsed() < m_retryDeadline) return;
    m_authorization->Deny();
    m_state.remove("refresh_token");
    if (!Save()) return;
    emit SessionEnding();
    Send("logout", "/api/v1/auth/logout/");
}

void AccountClient::Release(const QString& deviceId)
{
    if (Busy() || !HasSession() || QUuid(deviceId).isNull()) return;
    if (deviceId == DeviceId()) { Logout(); return; }
    bool found = false;
    for (const auto device : m_info.value("devices").toArray())
        found |= device.toObject().value("id").toString() == deviceId;
    if (found) Send("release", "/api/v1/devices/" + deviceId + "/release/");
}

void AccountClient::Finished(const QString& action)
{
    const AccountReply reply = m_transport->reply;
    m_transport->deleteLater(); m_transport = nullptr;
    const QJsonDocument document = QJsonDocument::fromJson(reply.body);
    const QJsonObject data = document.object();
    if (action == "logout") {
        m_access.clear(); m_info = QJsonObject(); m_loggedOut = true;
        m_message = reply.error.isEmpty() && reply.status == 200
            ? QStringLiteral("已退出并释放本机名额。需要登录或切换账号时，请关闭并重新打开软件。")
            : QStringLiteral("本机已退出，但未确认服务端释放名额。请在其他设备或联系服务人员换机；再次登录请重新打开软件。");
        emit Changed(); return;
    }
    if (!reply.error.isEmpty() || !document.isObject()) {
        Fail(action == "refresh" ? "refresh_uncertain" : (reply.error.isEmpty() ? "invalid_response" : reply.error), action == "refresh"); return;
    }
    if (reply.status < 200 || reply.status >= 300) {
        if (reply.status == 429) m_retryDeadline = m_clock.elapsed() + qMax(60, reply.retryAfter)*1000;
        Fail(action == "refresh" ? "refresh_uncertain" : data.value("code").toString(),
             reply.status == 401 || action == "refresh"); return;
    }
    if (action == "register") {
        if (data.value("code").toString() != "registered") { Fail("invalid_response"); return; }
        m_message = QStringLiteral("注册成功，请使用该手机号和刚设置的密码登录。");
        emit Changed(); emit Registered(m_registerPhone); m_registerPhone.clear(); return;
    }
    if (action == "activate") {
        m_message = QStringLiteral("密码已设置，请返回“登录”，使用手机号和新密码登录。");
        emit Changed(); return;
    }
    if (action == "login" || action == "refresh") {
        if (!Token(data.value("access_token").toString()) || !Token(data.value("refresh_token").toString())
            || data.value("token_type").toString() != "Bearer" || QUuid(data.value("device_id").toString()).isNull()
            || data.value("expires_in").toInt() < 1 || data.value("expires_in").toInt() > 900) {
            Fail("invalid_response", true); return;
        }
        m_state.insert("refresh_token", data.value("refresh_token"));
        m_state.insert("device_id", data.value("device_id"));
        if (!Save()) return;
        m_access = data.value("access_token").toString().toLatin1();
        m_accessDeadline = m_clock.elapsed() + data.value("expires_in").toInt()*1000 - m_requestClock.elapsed();
        Send("me", "/api/v1/me/", QJsonObject(), true); return;
    }
    if (action == "release") { Check(); return; }
    if (action == "me") {
        m_authorization->Deny();
        const QJsonObject entitlement = data.value("entitlement").toObject();
        const QDateTime server = Date(data.value("server_time"));
        const QDateTime end = Date(entitlement.value("expires_at"));
        const QDateTime start = Date(entitlement.value("starts_at"));
        if (QUuid(data.value("account_id").toString()).isNull() || !server.isValid()
            || !data.value("devices").isArray() || data.value("devices").toArray().size() > 4) {
            Fail("invalid_response", true); return;
        }
        m_info = data;
        if (!m_runUsername.isEmpty() && m_runUsername != data.value("username").toString()) {
            Fail("invalid_response", true); return;
        }
        m_runUsername = data.value("username").toString();
        const QString status = data.value("status").toString();
        if (status != "active" || !data.value("can_start_work").toBool() || !start.isValid()
            || !end.isValid() || server < start || server >= end) { Fail(status); return; }
        QSet<QString> modules;
        const QSet<QString> known {"financial-statements", "purchase-sales-invoices", "smart-tax", "tax-library", "contract-library"};
        for (const auto value : entitlement.value("modules").toArray()) if (known.contains(value.toString())) modules.insert(value.toString());
        // This stage is online-only. A short, monotonic freshness window is
        // bounded by server entitlement expiry; changing Windows time adds no time.
        m_authorization->Grant(modules, qMin<qint64>(150000, server.msecsTo(end)) - m_requestClock.elapsed());
        m_message = QStringLiteral("已登录，权限有效至 %1。财务文件与生成报告保存在本机。").arg(end.toLocalTime().toString("yyyy-MM-dd HH:mm"));
    }
    emit Changed();
}
