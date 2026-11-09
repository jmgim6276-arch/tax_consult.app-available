#include "accountclient.h"
#include "accounttransport.h"
#include "payslipmailtransport.h"
#include "payslipauthorizationcontext.h"
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QUuid>
#include <QVector>

AccountTransport* AccountClient::ContentRequest(const QString& path,QObject* parent)
{
    if (path!="/api/v2/content/public" && path!="/api/v2/content/manifest" &&
        !QRegularExpression("^/api/v2/content/versions/[1-9][0-9]*$").match(path).hasMatch()) return nullptr;
    return new AccountTransport(m_origin,path,QByteArray(),m_access,true,parent,16*1024*1024);
}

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

AccountClient::~AccountClient() {
    // QObject emits destroyed after derived members have been destroyed. A
    // service may then delete its controllers; their destroyed callbacks must
    // no longer reach this object's already-destroyed request set.
    const auto requests=m_payrollRequests;
    for(auto* request:requests)disconnect(request,nullptr,this,nullptr);
    InvalidatePayrollContext();m_payrollRequests.clear();
    if(m_transport)m_transport->wait();
}

bool AccountClient::PayrollContextCurrent(quint64 generation) const
{
    return generation == m_payrollGeneration && m_started && !m_loggedOut
        && !m_access.isEmpty() && m_support.isEmpty() && m_clock.elapsed() < m_accessDeadline
        && !m_info.value("account_id").toString().isEmpty();
}

QJsonObject AccountClient::PayrollAuthorizationContext() const
{
    auto result=m_payrollAuthorization;
    if(!result.isEmpty()){
        result["networkGeneration"]=QString::number(m_payrollGeneration);
        if(result.value("active").toBool()&&(result.value("authorizationAfter").toString()!=QString::number(m_authorization->Revision())
            ||!m_authorization->Allows("purchase-sales-invoices")||!PayrollContextCurrent(m_payrollGeneration))){
            result["kind"]="invalidated";result["active"]=false;result["identity"]=QJsonObject();
        }
    }
    return result;
}

void AccountClient::ObservePayrollAuthorization(const QString& requestedKind,quint64 before,const QJsonObject& identity)
{
    const auto after=m_authorization->Revision();
    const bool active=requestedKind!="invalidated"&&!identity.isEmpty()&&after==before+1
        &&identity.value("modules").toArray().contains(QJsonValue("purchase-sales-invoices"))
        &&m_authorization->Allows("purchase-sales-invoices")&&PayrollContextCurrent(m_payrollGeneration);
    m_observedAccessDeadline=active?m_accessDeadline:0;
    m_payrollAuthorization={{"sequence",QString::number(++m_payrollObservationSequence)},
        {"kind",active?requestedKind:QString("invalidated")},{"identity",active?identity:QJsonObject()},
        {"authorizationBefore",QString::number(before)},{"authorizationAfter",QString::number(after)},
        {"networkGeneration",QString::number(m_payrollGeneration)},{"active",active}};
    const auto observation=m_payrollAuthorization;
    emit PayrollAuthorizationObserved(observation);
}

bool AccountClient::DenyPayrollAuthorization()
{
    const QPointer<AccountClient> self(this);
    const auto before=m_authorization->Revision();m_authorization->Deny();
    ObservePayrollAuthorization("invalidated",before);
    return !self.isNull();
}

void AccountClient::InvalidatePayrollContext()
{
    ++m_payrollGeneration;
    const auto requests=m_payrollRequests;
    for (auto* request:requests) request->Cancel();
}

PayslipMailTransport* AccountClient::PayrollRequest(PayslipWireRequest request, QObject* parent)
{
    // This entry never exposes access credentials, accepts support credentials,
    // or changes the general account/content request budgets.
    if (QThread::currentThread()!=thread() || Busy() || !PayrollContextCurrent(m_payrollGeneration)
        || !request.Validate().isEmpty() || PayslipMailTransport::LiveStates()>=4
        || PayslipMailTransport::AttachmentBytesInFlight()+request.attachment.size()>100LL*1024*1024) return nullptr;
    auto* transport=new PayslipMailTransport(m_origin,std::move(request),m_access,
        m_accessDeadline-m_clock.elapsed(),m_payrollGeneration,parent);
    const QPointer<AccountClient> self(this);const auto generation=m_payrollGeneration;
    transport->m_contextCurrent=[self,generation]{return self&&self->PayrollContextCurrent(generation);};
    m_payrollRequests.insert(transport);
    connect(transport,&QObject::destroyed,this,[this,transport]{m_payrollRequests.remove(transport);});
    return transport;
}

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
    if (m_state.value("protocol_version").toInt() != 2) {
        // Keep the installation identity, but never replay a legacy credential
        // against a different protocol. Upgrade requires one password login.
        m_state.remove("refresh_token"); m_state.remove("device_id");
        m_state.insert("protocol_version", 2);
        if (!Save()) return false;
    }
    m_started = true; m_timer.start();
    if (!m_state.value("refresh_token").toString().isEmpty()) Refresh();
    else emit Changed();
    return true;
}

bool AccountClient::Save()
{
    QJsonObject persisted = m_state;
    if (!RememberPassword()) { persisted.remove("refresh_token"); persisted.remove("remembered_phone"); }
    if (m_store.Write(persisted)) return true;
    InvalidatePayrollContext(); if(!DenyPayrollAuthorization())return false; m_access.clear();
    m_message = QStringLiteral("无法安全保存登录凭证。请检查当前 Windows 用户的磁盘和文件权限，再重新打开软件。");
    m_started = false;
    emit Changed(); return false;
}

void AccountClient::SetRememberPassword(bool remember)
{
    m_state.insert("remember_password", remember);
    Save();
}

void AccountClient::Fail(const QString& code, bool clearSession)
{
    InvalidatePayrollContext();
    if(!DenyPayrollAuthorization())return;
    if (clearSession) {
        if (!m_runUsername.isEmpty()) m_loggedOut = true;
        m_access.clear(); m_support.clear(); m_info = QJsonObject(); m_state.remove("refresh_token");
        if (!Save()) return;
    }
    static const QMap<QString, QString> messages = {
        {"invalid_credentials", QStringLiteral("手机号或密码不正确，或账号已停用。请核对后重试。")},
        {"invalid_phone", QStringLiteral("请输入 11 位中国大陆手机号。")},
        {"account_exists", QStringLiteral("该手机号已注册，请直接登录。忘记密码请联系管理员删除登录账号后重新注册。")},
        {"invalid_password", QStringLiteral("请输入密码，密码不能为空。")},
        {"request_too_large", QStringLiteral("输入内容超过单次请求容量，请减少后重试；密码没有被截断。")},
        {"pending_review", QStringLiteral("重新注册后需由管理员核实身份，恢复原剩余权益。请联系管理员。")},
        {"deleted", QStringLiteral("登录账号已删除，请用原手机号重新注册并联系管理员核实身份。")},
        {"session_invalid", QStringLiteral("登录已失效，请重新登录；换机或账号问题请联系管理员。")},
        {"invalid_session", QStringLiteral("登录已失效，请重新登录；如账号已停用，请联系服务人员。")},
        {"expired", QStringLiteral("使用权限已到期，请联系服务人员续期。本地文件仍可打开。")},
        {"not_started", QStringLiteral("使用权限尚未生效，请核对开通时间。")},
        {"not_granted", QStringLiteral("账号尚未开通使用权限，请联系服务人员。")},
        {"pending", QStringLiteral("账号尚未开通使用权限，请联系管理员。")},
        {"account_disabled", QStringLiteral("账号已停用，请联系服务人员。本地文件仍保留。")},
        {"disabled", QStringLiteral("账号已停用，请联系管理员。本地文件仍保留。")},
        {"device_limit_reached", QStringLiteral("账号已登记两台设备。需要换机请联系管理员；退出不会释放登记名额。")},
        {"device_released", QStringLiteral("本机登记已由后台释放，请联系管理员核实换机安排。")},
        {"device_identity_mismatch", QStringLiteral("设备凭证不匹配，请联系服务人员释放原设备名额。")},
        {"rate_limited", QStringLiteral("操作过于频繁，请按页面提示稍后重试。")},
        {"retry_later", QStringLiteral("账号服务正在处理其他请求，请稍后重新连接或登录。")},
        {"upgrade_required", QStringLiteral("账号服务要求升级，请联系管理员获取新版软件。")},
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
    InvalidatePayrollContext();
    if (!m_runUsername.isEmpty() && m_runUsername != username) {
        m_message = QStringLiteral("切换账号前请关闭并重新打开软件，以清空上一账号的本轮输入和结果。"); emit Changed(); return;
    }
    if (!Phone(username)) { Fail("invalid_phone"); return; }
    if (password.isEmpty()) { Fail("invalid_password"); return; }
    if (deviceName.trimmed().isEmpty() || deviceName.size() > 80) {
        Fail("invalid_request"); return;
    }
    QJsonObject data {{"phone", username}, {"password", password},
        {"installation_id", m_state.value("installation_id")}, {"device_secret", m_state.value("device_secret")},
        {"device_name", deviceName.trimmed()}, {"client_version", QCoreApplication::applicationVersion()}};
    if(!DenyPayrollAuthorization())return; m_info = QJsonObject(); m_access.clear(); m_support.clear();
    m_state.remove("refresh_token"); if (!Save()) return;
    m_expectedPhone = username;
    m_pendingPassword = password;
    Send("login", "/api/v2/login", data);
    if (!Busy()) m_pendingPassword.clear();
}

void AccountClient::Register(const QString& phone, const QString& password)
{
    if (!m_started || Busy() || m_loggedOut || HasSession()) return;
    if (!Phone(phone)) { Fail("invalid_phone"); return; }
    if (password.isEmpty()) { Fail("invalid_password"); return; }
    m_registerPhone = phone;
    Send("register", "/api/v2/register", {{"phone", phone}, {"password", password}});
}

void AccountClient::Send(const QString& action, const QString& path, const QJsonObject& data, bool get)
{
    if (Busy() || !m_started) return;
    const QByteArray body = QJsonDocument(data).toJson(QJsonDocument::Compact);
    if (!get && body.size() > 65536) { Fail("request_too_large"); return; }
    if (m_clock.elapsed() < m_retryDeadline) { Fail("rate_limited"); return; }
    m_requestClock.restart();
    if(action=="me"){
        m_meAuthorizationRevision=m_authorization->Revision();m_meObservationSequence=m_payrollObservationSequence;m_meGeneration=m_payrollGeneration;
    }
    m_message = action == "login" ? QStringLiteral("正在登录…") : QStringLiteral("正在连接账号服务…");
    QByteArray credential;
    if (action == "me" || action == "logout") credential = m_access;
    if (action == "support-logout" || action == "feedback") credential = HasSession() ? m_access : m_support;
    m_transport = new AccountTransport(m_origin, path, get ? QByteArray() : body,
                                       credential, get, this);
    connect(m_transport, &QThread::finished, this, [this, action]() { Finished(action); });
    m_transport->start(); emit Changed();
}

void AccountClient::Refresh()
{
    if (Busy() || m_clock.elapsed() < m_retryDeadline) return;
    InvalidatePayrollContext();
    const QString refresh = m_state.value("refresh_token").toString();
    if (!Token(refresh)) { Fail("invalid_session", true); return; }
    // Persist consumption before the network call: crash/ambiguous responses
    // require password login, never replay the consumed refresh token.
    m_state.remove("refresh_token");
    if (!Save()) return;
    Send("refresh", "/api/v2/refresh", {{"refresh_token", refresh}});
}

void AccountClient::Check()
{
    if (!m_started || Busy() || m_loggedOut) return;
    if (!m_support.isEmpty()) {
        if (!HasSupport()) { m_support.clear(); m_info = QJsonObject(); m_message = QStringLiteral("客服会话已到期，请重新登录。"); emit Changed(); }
        return;
    }
    if (!m_access.isEmpty() && m_clock.elapsed() + 180000 < m_accessDeadline)
        Send("me", "/api/v2/session", QJsonObject(), true);
    else if (!m_state.value("refresh_token").toString().isEmpty()) Refresh();
    else Fail("invalid_session", true);
}

void AccountClient::Logout()
{
    if (Busy() || (!HasSession() && m_support.isEmpty())) return;
    InvalidatePayrollContext();
    if(!DenyPayrollAuthorization())return;
    m_state.remove("refresh_token");
    if (!Save()) return;
    // Local sign-out always completes, even during a server retry window.
    m_retryDeadline = 0;
    Send(HasSession() ? "logout" : "support-logout", HasSession() ? "/api/v2/logout" : "/api/v2/support/logout");
}

void AccountClient::SubmitFeedback(const QString& submissionId, const QString& content)
{
    if (Busy() || !m_started || m_loggedOut) return;
    if (!HasSession() && !HasSupport()) { emit FeedbackFinished(false, QStringLiteral("请重新登录后提交反馈。")); return; }
    if (QUuid(submissionId).isNull() || content.trimmed().isEmpty() || content.toUcs4().size() > 200) {
        emit FeedbackFinished(false, QStringLiteral("请填写1至200字的意见或建议。")); return;
    }
    if (m_clock.elapsed() < m_retryDeadline) { emit FeedbackFinished(false, QStringLiteral("操作较频繁，请稍后重试；填写内容已保留。")); return; }
    Send("feedback", "/api/v2/feedback", {{"submission_id", submissionId}, {"content", content}});
}

void AccountClient::Finished(const QString& action)
{
    const AccountReply reply = m_transport->reply;
    m_transport->deleteLater(); m_transport = nullptr;
    const QJsonDocument document = QJsonDocument::fromJson(reply.body);
    const QJsonObject data = document.object();
    if (action == "logout" || action == "support-logout") {
        InvalidatePayrollContext();
        m_access.clear(); m_support.clear(); m_info = QJsonObject(); m_loggedOut = true;
        m_message = reply.error.isEmpty() && reply.status == 200
            ? QStringLiteral("已退出，保留本机设备登记。")
            : QStringLiteral("本机凭证已移除，服务端退出尚未确认。请重新登录；换机请联系管理员。");
        emit Changed(); return;
    }
    if (action == "feedback") {
        const bool success = reply.error.isEmpty() && reply.status == 201 && data.value("code").toString() == "feedback_submitted"
            && !QUuid(data.value("feedback_id").toString()).isNull();
        QString message = success ? QStringLiteral("提交成功，客服将在后台查看并处理您的意见。")
            : QStringLiteral("提交未完成，请检查网络后重试；填写内容已保留。");
        if (reply.status == 429) message = QStringLiteral("反馈提交较频繁，请稍后再试；填写内容已保留。");
        if (data.value("code").toString() == "submission_conflict") message = QStringLiteral("提交内容已变化，请修改内容后重新提交。");
        if (reply.status == 401) { Fail("session_invalid", true); message = QStringLiteral("登录已失效，请重新登录后提交。"); }
        emit FeedbackFinished(success, message); emit Changed(); return;
    }
    if (action == "support-login") {
        m_pendingPassword.clear();
        const QJsonObject account = data.value("account").toObject();
        const QString status = account.value("status").toString();
        if (!reply.error.isEmpty() || reply.status != 200 || data.value("scope").toString() != "support"
            || !Token(data.value("support_token").toString()) || data.value("expires_in").toInt() != 900
            || account.value("username").toString() != m_expectedPhone || account.value("account_id").toString().isEmpty()
            || (status != "expired" && status != "pending_review" && status != "pending")
            || account.value("can_start_work").toBool()) {
            if (reply.status == 429) m_retryDeadline = m_clock.elapsed() + qMax(60, reply.retryAfter)*1000;
            Fail(reply.status == 429 ? "rate_limited" : (reply.error.isEmpty() ? "invalid_session" : reply.error), true); return;
        }
        m_support = data.value("support_token").toString().toLatin1();
        m_supportDeadline = m_clock.elapsed() + 900000 - m_requestClock.elapsed();
        m_info = account; Fail(status); return;
    }
    if (!reply.error.isEmpty() || !document.isObject()) {
        m_pendingPassword.clear();
        Fail(action == "refresh" ? "refresh_uncertain" : (reply.error.isEmpty() ? "invalid_response" : reply.error), action == "refresh"); return;
    }
    if (reply.status < 200 || reply.status >= 300) {
        m_pendingPassword.clear();
        if (reply.status == 429) m_retryDeadline = m_clock.elapsed() + qMax(60, reply.retryAfter)*1000;
        Fail(data.value("code").toString(),
             reply.status == 401 || action == "refresh"); return;
    }
    if (action == "register") {
        if (data.value("account_id").toString().isEmpty() || data.value("username").toString() != m_registerPhone) { Fail("invalid_response"); return; }
        const QDateTime expiry = Date(data.value("expires_at"));
        if (data.value("status").toString() == "active" && data.value("authorization_kind").toString() == "trial" && expiry.isValid())
            m_message = QStringLiteral("注册成功，可试用24小时，有效至 %1。请使用刚设置的密码登录。").arg(expiry.toLocalTime().toString("yyyy-MM-dd HH:mm"));
        else if (data.value("status").toString() == "pending_review")
            m_message = QStringLiteral("重新注册成功，请联系管理员核实身份后恢复原剩余权益，试用时间不会重新计算。");
        else m_message = QStringLiteral("注册成功，请登录查看账号状态；开通或恢复权限请联系管理员。");
        emit Changed(); emit Registered(m_registerPhone); m_registerPhone.clear(); return;
    }
    if (action == "login" || action == "refresh") {
        if (action == "login" && data.value("status").toString() != "active" && !data.value("can_use").toBool()) {
            const QString status = data.value("status").toString();
            if ((status == "expired" || status == "pending_review" || status == "pending") && !m_pendingPassword.isEmpty()) {
                const QString password = m_pendingPassword; m_pendingPassword.clear();
                Send("support-login", "/api/v2/support/login", {{"phone", m_expectedPhone}, {"password", password}}); return;
            }
            m_pendingPassword.clear();
            Fail(data.value("status").toString(), true); return;
        }
        m_pendingPassword.clear();
        if (!Token(data.value("access_token").toString()) || !Token(data.value("refresh_token").toString())
            || data.value("token_type").toString() != "Bearer" || QUuid(data.value("device_id").toString()).isNull()
            || data.value("expires_in").toInt() < 1 || data.value("expires_in").toInt() > 900) {
            Fail("invalid_response", true); return;
        }
        m_state.insert("refresh_token", data.value("refresh_token"));
        m_state.insert("device_id", data.value("device_id"));
        if (!Save()) return;
        InvalidatePayrollContext();
        m_access = data.value("access_token").toString().toLatin1();
        m_accessDeadline = m_clock.elapsed() + data.value("expires_in").toInt()*1000 - m_requestClock.elapsed();
        Send("me", "/api/v2/session", QJsonObject(), true); return;
    }
    if (action == "me") {
        // Parse a complete temporary result before deciding whether this is a
        // continuous renewal. Every rejected or changed result keeps the Deny
        // path; an old response never re-grants after its request was invalidated.
        const QPointer<AccountClient> self(this);
        const QElapsedTimer requestClock=m_requestClock;
        const auto requestGeneration=m_meGeneration,requestRevision=m_meAuthorizationRevision,requestObservation=m_meObservationSequence;
        auto expectedGeneration=requestGeneration;
        const auto responseCurrent=[this,self,&expectedGeneration]{return self&&m_started&&!m_loggedOut
            &&m_payrollGeneration==expectedGeneration&&!m_access.isEmpty()&&m_support.isEmpty()&&m_clock.elapsed()<m_accessDeadline;};
        if(!responseCurrent()){if(DenyPayrollAuthorization())emit Changed();return;}
        const QJsonObject entitlement = data.value("entitlement").toObject();
        const QDateTime server = Date(data.value("server_time"));
        const QDateTime end = Date(entitlement.value("expires_at"));
        const QDateTime start = Date(entitlement.value("starts_at"));
        const QString accountId = data.value("account_id").toString();
        if (accountId.isEmpty() || accountId.size() > 128 || !server.isValid()
            || data.value("device_limit").toInt() != 2 || !Phone(data.value("username").toString())
            || (!m_expectedPhone.isEmpty() && m_expectedPhone != data.value("username").toString())
            || !data.value("devices").isArray() || data.value("devices").toArray().size() > 2) {
            if(!DenyPayrollAuthorization())return;
            Fail("invalid_response", true); return;
        }
        if (!m_runUsername.isEmpty() && m_runUsername != data.value("username").toString()) {
            if(!DenyPayrollAuthorization())return;
            Fail("invalid_response", true); return;
        }
        const QString status = data.value("status").toString();
        const bool active=status=="active"&&data.value("can_start_work").toBool();
        const bool validEntitlement=(!entitlement.value("starts_at").isNull()?start.isValid():true)
            &&(!entitlement.value("expires_at").isNull()?end.isValid():true)
            &&(!start.isValid()||server>=start)&&(!end.isValid()||server<end)&&entitlement.value("modules").isArray();
        QSet<QString> modules;bool moduleFieldsValid=entitlement.value("modules").isArray();
        const QSet<QString> known {"financial-statements", "purchase-sales-invoices", "smart-tax", "tax-library", "contract-library"};
        for(const auto value:entitlement.value("modules").toArray()){
            if(known.contains(value.toString()))modules.insert(value.toString());
            else moduleFieldsValid=false;
        }
        const auto permissions=PayslipAuthorizationContext::Revision(data.value("authorization_revision"));
        QJsonObject identity;
        if(!permissions.isEmpty()&&moduleFieldsValid&&!QUuid(DeviceId()).isNull())
            identity={{"ownerHash",PayslipAuthorizationContext::Hash(accountId)},{"deviceHash",PayslipAuthorizationContext::Hash(DeviceId())},
                {"permissionsRevision",permissions},{"modules",PayslipAuthorizationContext::Modules(modules)}};
        const auto rawBefore=m_authorization->Revision();const auto observedBefore=m_payrollObservationSequence;
        const bool sameAccount=m_info.value("account_id")==data.value("account_id")
            &&m_info.value("authorization_revision")==data.value("authorization_revision")&&m_info.value("status")==data.value("status");
        bool renewal=active&&validEntitlement&&!identity.isEmpty()&&sameAccount
            &&m_payrollAuthorization.value("active").toBool()&&m_payrollAuthorization.value("identity").toObject()==identity
            &&m_payrollAuthorization.value("authorizationAfter").toString()==QString::number(rawBefore)
            &&requestRevision==rawBefore&&requestObservation==observedBefore
            &&m_observedAccessDeadline>m_clock.elapsed()&&m_authorization->Allows("purchase-sales-invoices")
            &&PayrollContextCurrent(m_payrollGeneration)
            &&qMin<qint64>(150000,end.isValid()?server.msecsTo(end):150000)-requestClock.elapsed()>0;
        if(!renewal){if(!DenyPayrollAuthorization())return;if(!responseCurrent()){emit Changed();return;}}
        if(!sameAccount||m_payrollAuthorization.value("identity").toObject()!=identity){
            InvalidatePayrollContext();++expectedGeneration;
            if(!responseCurrent()){emit Changed();return;}
        }
        m_info=data;
        m_runUsername = data.value("username").toString();
        if (m_state.value("remembered_phone").toString() != m_runUsername) {
            m_state.insert("remembered_phone", m_runUsername);
            if (!Save()) return;
        }
        if(!active){Fail(status);return;}
        if(!validEntitlement){Fail("invalid_response",true);return;}
        // A synchronous observer or a monotonic expiry may have invalidated the
        // old grant while a protected local save was in progress.
        if(renewal&&(m_authorization->Revision()!=rawBefore||m_payrollObservationSequence!=observedBefore
            ||!m_authorization->Allows("purchase-sales-invoices")||m_observedAccessDeadline<=m_clock.elapsed())){
            if(!DenyPayrollAuthorization())return;renewal=false;
        }
        if(!responseCurrent()){if(DenyPayrollAuthorization())emit Changed();return;}
        // This stage is online-only. A short, monotonic freshness window is
        // bounded by server entitlement expiry; changing Windows time adds no time.
        const auto window=qMin<qint64>(150000,end.isValid()?server.msecsTo(end):150000)-requestClock.elapsed();
        if(renewal&&window<=0){if(!DenyPayrollAuthorization())return;renewal=false;}
        if(!responseCurrent()){emit Changed();return;}
        const auto grantBefore=m_authorization->Revision();
        m_authorization->Grant(modules,window);
        const QString kind = data.value("authorization_kind").toString() == "trial" ? QStringLiteral("试用") : QStringLiteral("使用");
        m_message = end.isValid() ? QStringLiteral("已登录，%1有效至 %2。财务文件与报告保存在本机。").arg(kind, end.toLocalTime().toString("yyyy-MM-dd HH:mm"))
                                 : QStringLiteral("已登录，沿用历史授权，持续联网核验。财务文件与报告保存在本机。");
        ObservePayrollAuthorization(renewal?QString("verified_renewal"):QString("verified_initial"),renewal?rawBefore:grantBefore,identity);
        if(!self)return;
    }
    emit Changed();
}
