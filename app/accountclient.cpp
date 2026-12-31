#include "accountclient.h"
#include "trialfingerprint.h"
#include "accounttransport.h"
#include "payslipmailtransport.h"
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QUuid>
#include <QVector>

AccountTransport* AccountClient::ContentRequest(const QString& path,QObject* parent)
{
    if (path!="/api/v2/content/public" && path!="/api/v2/content/manifest" &&
        !QRegularExpression("^/api/v2/content/versions/[1-9][0-9]*$").match(path).hasMatch()) return nullptr;
    if (m_verificationPending && path!="/api/v2/content/public") return nullptr;
    return new AccountTransport(m_origin,path,QByteArray(),path=="/api/v2/content/public" ? QByteArray() : m_access,true,parent,16*1024*1024);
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
    m_diagnosticPath = QDir(directory).filePath("account-requests.jsonl");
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
    return generation == m_payrollGeneration && m_started && !m_loggedOut && !m_verificationPending
        && !m_access.isEmpty() && m_support.isEmpty() && m_clock.elapsed() < m_accessDeadline
        && !m_info.value("account_id").toString().isEmpty();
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
    if (!m_lock.tryLock(0)) {
        Fail(m_lock.error() == QLockFile::LockFailedError ? "already_running" : "storage_error");
        return false;
    }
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
    InvalidatePayrollContext();
    if (!m_localWork) m_authorization->Deny();
    m_access.clear();
    m_message = m_localWork
        ? QStringLiteral("无法安全保存联网凭证，请检查磁盘和文件权限。本次本地功能仍可使用，联网操作暂不可用。")
        : QStringLiteral("无法安全保存登录凭证。请检查当前 Windows 用户的磁盘和文件权限，再重新打开软件。");
    m_started = false;
    emit Changed(); return false;
}

void AccountClient::SetRememberPassword(bool remember)
{
    m_state.insert("remember_password", remember);
    Save();
}

void AccountClient::Fail(const QString& code, bool clearSession, const QString& detail)
{
    InvalidatePayrollContext();
    if (!m_localWork) m_authorization->Deny();
    if (clearSession) {
        m_verificationPending = false;
        if (!m_localWork && !m_runUsername.isEmpty()) m_loggedOut = true;
        m_access.clear(); m_support.clear();
        if (!m_localWork) m_info = QJsonObject();
        m_state.remove("refresh_token");
        if (!Save()) return;
    }
    static const QMap<QString, QString> messages = {
        {"invalid_credentials", QStringLiteral("手机号或密码不正确，或账号已停用。请核对后重试。")},
        {"trial_device_used", QStringLiteral("这台电脑已使用过试用。请使用已开通的账号登录，或联系客服。")},
        {"trial_device_unverified", QStringLiteral("暂时无法验证这台电脑的试用资格，请联系客服。")},
        {"invalid_phone", QStringLiteral("请输入 11 位中国大陆手机号。")},
        {"account_exists", QStringLiteral("该手机号已注册，请直接登录。忘记密码可在登录页申请重置。")},
        {"invalid_password", QStringLiteral("请输入密码，密码不能为空。")},
        {"request_too_large", QStringLiteral("输入内容超过单次请求容量，请减少后重试；密码没有被截断。")},
        {"pending_review", QStringLiteral("重新注册后需由客服核实身份，恢复原剩余权益。请联系客服。")},
        {"deleted", QStringLiteral("登录账号已删除，请用原手机号重新注册并联系客服核实身份。")},
        {"session_invalid", QStringLiteral("登录已失效，请重新登录；如有账号使用问题请联系客服。")},
        {"invalid_session", QStringLiteral("登录已失效，请重新登录；如账号已停用，请联系客服。")},
        {"expired", QStringLiteral("使用权限已到期，请联系客服续期。本地文件仍可打开。")},
        {"not_started", QStringLiteral("使用权限尚未生效，请核对开通时间。")},
        {"not_granted", QStringLiteral("账号尚未开通使用权限，请联系客服。")},
        {"pending", QStringLiteral("账号尚未开通使用权限，请联系客服。")},
        {"account_disabled", QStringLiteral("账号已停用，请联系客服。本地文件仍保留。")},
        {"disabled", QStringLiteral("账号已停用，请联系客服。本地文件仍保留。")},
        {"device_limit_reached", QStringLiteral("设备已达上限，请联系客服。")},
        {"device_released", QStringLiteral("本机登录授权已由客服重置，请重新登录或联系客服确认。")},
        {"device_identity_mismatch", QStringLiteral("本机安全校验异常，请联系客服协助处理。")},
        {"rate_limited", QStringLiteral("操作过于频繁，请按页面提示稍后重试。")},
        {"retry_later", QStringLiteral("账号服务正在处理其他请求，请稍后重新连接或登录。")},
        {"upgrade_required", QStringLiteral("当前版本需要升级，请更新至新版软件或联系客服获取安装包。")},
        {"network_unavailable", QStringLiteral("未能连接账号服务，请检查网络后重试。")},
        {"network_timeout", QStringLiteral("账号服务响应超时，请稍后重试。")},
        {"name_resolution", QStringLiteral("无法解析账号服务地址，请检查网络或 DNS 设置。")},
        {"proxy_error", QStringLiteral("无法连接网络代理，请检查 Windows 代理设置。")},
        {"tls_error", QStringLiteral("账号服务的安全连接未通过验证，请核对系统日期、时间和网络证书。")},
        {"incomplete_response", QStringLiteral("账号服务响应中断，请稍后重试。")},
        {"service_busy", QStringLiteral("账号服务暂时繁忙，请稍后重试。")},
        {"access_denied", QStringLiteral("当前账号或设备未获准执行此操作，请联系客服核实。")},
        {"invalid_response", QStringLiteral("账号服务返回了无法识别的响应，请稍后重试或联系客服。")},
        {"refresh_uncertain", QStringLiteral("登录续期未完成，请重新登录。为保护账号，本次不会重复使用旧凭证。")},
        {"storage_error", QStringLiteral("本机登录凭证无法读取，请检查 Windows 用户和文件权限，或联系客服。")},
        {"already_running", QStringLiteral("当前 Windows 用户已打开此账号客户端，请回到已打开的窗口。")},
        {"invalid_origin", QStringLiteral("账号服务地址未正确配置，请联系客服获取正确版本。")}
    };
    m_message = messages.value(code, QStringLiteral("账号操作未完成，请检查输入后重试；仍有问题请联系客服。"));
    if (m_localWork) m_message = QStringLiteral("联网操作未完成，本次本地功能仍可使用；下次登录将重新核验权限。");
    if (code == "rate_limited") m_message += QStringLiteral("请等待 %1 秒。").arg(qMax<qint64>(1, (m_retryDeadline-m_clock.elapsed()+999)/1000));
    m_message += detail;
    emit Changed();
}

void AccountClient::Login(const QString& username, const QString& password, const QString& deviceName)
{
    if (m_localWork && username != m_runUsername) {
        m_message = QStringLiteral("本次本地会话仍可使用。切换账号请先退出登录。");
        emit Changed(); return;
    }
    if (!m_started || Busy() || m_loggedOut) return;
    if (m_verificationPending) { RetryVerification(); return; }
    if (!CanRetryNow()) { Fail("rate_limited"); return; }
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
    if (!m_localWork) { m_authorization->Deny(); m_info = QJsonObject(); }
    m_access.clear(); m_support.clear();
    const QByteArray fingerprint = TrialFingerprint::read();
    if (!fingerprint.isEmpty()) {
        data.insert("device_fingerprint", QString::fromLatin1(fingerprint));
        data.insert("device_fingerprint_version", 1);
    }
    if (m_windowSlot) data.insert("window_slot", m_windowSlot);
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

void AccountClient::RequestPasswordReset(const QString& phone, const QString& password, ResetMethod method)
{
    if (!m_started || Busy() || m_loggedOut || HasSession() || HasSupport()
            || m_verificationPending || m_localWork || !m_runUsername.isEmpty()) return;
    if (!Phone(phone)) { Fail("invalid_phone"); return; }
    if (password.isEmpty()) { Fail("invalid_password"); return; }
    // Never save the new password or repeat a write. Only an explicit second
    // action can send the legacy request, and that request carries no device secret.
    if (method==ResetMethod::CustomerService) {
        Send("password-reset", "/api/v2/password-reset/request", {{"phone",phone},{"password",password}});
        return;
    }
    m_resetPhone=phone;
    Send("device-reset", "/api/v2/password-reset/device", {{"phone",phone},{"password",password},
        {"installation_id",m_state.value("installation_id")},{"device_secret",m_state.value("device_secret")}});
    if (!Busy()) m_resetPhone.clear();
}

void AccountClient::Send(const QString& action, const QString& path, const QJsonObject& data, bool get)
{
    if (Busy() || !m_started) return;
    const QByteArray body = QJsonDocument(data).toJson(QJsonDocument::Compact);
    if (!get && body.size() > 65536) { Fail("request_too_large"); return; }
    if (m_clock.elapsed() < m_retryDeadline) { Fail("rate_limited"); return; }
    m_requestClock.restart();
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

void AccountClient::ApplyRetryAfter(int seconds)
{
    const int wait = seconds > 0 ? seconds : 60;
    m_retryDeadline = m_clock.elapsed() + wait * 1000;
    QTimer::singleShot(wait * 1000 + 1, this, [this] { emit Changed(); });
}

void AccountClient::StartVerification()
{
    m_verificationPending = true;
    RetryVerification();
}

void AccountClient::RetryVerification()
{
    if (!m_started || m_loggedOut || Busy() || !m_verificationPending) return;
    if (m_access.isEmpty() || m_clock.elapsed() >= m_accessDeadline) { Fail("invalid_session", true); return; }
    Send("me", "/api/v2/session", QJsonObject(), true);
}

void AccountClient::RecordRequest(const QString& action, const AccountReply& reply)
{
    // The per-window account directory already holds this user's protected session.
    // Never include remote text, URLs, credentials, phone, device, or response bodies here.
    QFile file(m_diagnosticPath);
    if (file.size() >= 64 * 1024) {
        const QString previous = m_diagnosticPath + ".1";
        if (QFile::exists(previous) && !QFile::remove(previous)) return;
        if (!file.rename(previous)) return;
        file.setFileName(m_diagnosticPath);
    }
    if (!file.open(QIODevice::Append)) return;
    const QJsonObject record{{"utc", QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs)},
        {"operation", action}, {"request_id", reply.requestId}, {"stage", reply.stage},
        {"http", reply.status}, {"win32", qint64(reply.systemError)}, {"elapsed_ms", reply.elapsedMs >= 0 ? reply.elapsedMs : m_requestClock.elapsed()}};
    file.write(QJsonDocument(record).toJson(QJsonDocument::Compact) + '\n');
}

void AccountClient::Check()
{
    if (m_localWork) return;
    if (!m_started || Busy() || m_loggedOut) return;
    if (m_verificationPending) return;
    if (!m_support.isEmpty()) {
        if (!HasSupport()) { m_support.clear(); m_info = QJsonObject(); m_message = QStringLiteral("客服会话已到期，请重新登录。"); emit Changed(); }
        return;
    }
    if (!m_access.isEmpty() && m_clock.elapsed() + 180000 < m_accessDeadline)
        StartVerification();
    else if (!m_state.value("refresh_token").toString().isEmpty()) Refresh();
    else Fail("invalid_session", true);
}

void AccountClient::Logout()
{
    if (Busy() || (!m_localWork && !HasSession() && m_support.isEmpty())) return;
    m_localWork = false;
    InvalidatePayrollContext();
    m_authorization->Deny();
    if (!HasSession() && m_support.isEmpty()) {
        m_loggedOut=true; m_state.remove("refresh_token");
        Save(); emit Changed(); return;
    }
    m_state.remove("refresh_token");
    if (!Save()) {
        m_access.clear(); m_support.clear(); m_info = QJsonObject(); m_loggedOut = true;
        emit Changed(); return;
    }
    // Local sign-out always completes, even during a server retry window.
    m_retryDeadline = 0;
    Send(HasSession() ? "logout" : "support-logout", HasSession() ? "/api/v2/logout" : "/api/v2/support/logout");
}

bool AccountClient::BeginLocalWork()
{
    if (!m_started || Busy() || m_loggedOut || !HasSession() || m_verificationPending
        || !m_info.value("can_start_work").toBool() || !m_authorization->BeginSession()) return false;
    m_localWork = true;
    m_timer.stop();
    m_message = QStringLiteral("本次登录已核验，本地功能可离线使用；下次登录重新核验权限。");
    emit Changed();
    return true;
}

void AccountClient::SubmitFeedback(const QString& submissionId, const QString& content)
{
    if (Busy() || !m_started || m_loggedOut) return;
    if (m_verificationPending) { emit FeedbackFinished(false, QStringLiteral("请先完成联网身份验证，再提交反馈。")); return; }
    if (!HasSession() && !HasSupport()) { emit FeedbackFinished(false, QStringLiteral("请重新登录后提交反馈。")); return; }
    if (QUuid(submissionId).isNull() || content.trimmed().isEmpty() || content.toUcs4().size() > 200) {
        emit FeedbackFinished(false, QStringLiteral("请填写1至200字的意见或建议。")); return;
    }
    if (m_clock.elapsed() < m_retryDeadline) { emit FeedbackFinished(false, QStringLiteral("操作较频繁，请稍后重试；填写内容已保留。")); return; }
    Send("feedback", "/api/v2/feedback", {{"submission_id", submissionId}, {"content", content}});
}

void AccountClient::Finished(const QString& action)
{
    for (const auto& attempt:m_transport->retryDiagnostics) RecordRequest(action,attempt);
    const AccountReply reply = m_transport->reply;
    m_transport->deleteLater(); m_transport = nullptr;
    RecordRequest(action, reply);
    const QJsonDocument document = QJsonDocument::fromJson(reply.body);
    const QJsonObject data = document.object();
    if (action=="device-reset" || action=="password-reset") {
        const bool device=action=="device-reset";
        const QString phone=m_resetPhone;
        m_resetPhone.clear();
        const auto status=data.value("status").toString();
        ResetResult result=ResetResult::Unconfirmed;
        if (device && reply.error.isEmpty() && reply.status==200 && status=="reset") {
            // "Remember password" stores a revocable refresh token, not the
            // password. Do not change other users, window slots or device keys.
            const bool forget=!phone.isEmpty() && RememberedPhone()==phone &&
                    m_state.contains("refresh_token");
            if (forget) m_state.remove("refresh_token");
            if (forget && !Save()) {
                m_message=QStringLiteral("密码已重置。本机凭证未能更新，请重新打开软件，用新密码登录。");
            } else {
                m_message=QStringLiteral("密码已重置，请使用新密码登录。");
            }
            result=ResetResult::Reset;
        } else if (device && reply.error.isEmpty() &&
                   ((reply.status==202 && status=="review_required") || reply.status==404 || reply.status==405)) {
            m_message=QStringLiteral("本机暂不能自助重置，提交客服审核通过后新密码生效。");
            result=ResetResult::OfferReview;
        } else if (!device && reply.error.isEmpty() && reply.status==202 && status=="pending"
                   && data.value("expires_in").toInt()==86400) {
            m_message=QStringLiteral("客服核实通过后，新密码才会生效。");
            result=ResetResult::Pending;
        } else if (reply.status==429) {
            ApplyRetryAfter(reply.retryAfter);
            Fail("rate_limited");
            emit PasswordResetFinished(result);
            return;
        } else if (!device && (reply.status==404 || reply.status==405))
            m_message=QStringLiteral("暂时无法在线申请，请联系客服。");
        else if (reply.status>=500)
            m_message=QStringLiteral("账号服务暂时繁忙，请稍后再试或联系客服。");
        else if (reply.status==400 && data.value("code").toString()=="invalid_phone")
            m_message=QStringLiteral("请输入 11 位中国大陆手机号。");
        else if (reply.status==413)
            m_message=QStringLiteral("输入内容过长，请缩短新密码后再提交。");
        else if (device)
            m_message=QStringLiteral("未能确认重置结果，请先尝试用新密码登录，仍有问题请联系客服。");
        else
            m_message=QStringLiteral("未能确认申请结果，请联系客服核实。");
        emit Changed();
        emit PasswordResetFinished(result);
        return;
    }
    if (action == "logout" || action == "support-logout") {
        InvalidatePayrollContext();
        m_access.clear(); m_support.clear(); m_info = QJsonObject(); m_loggedOut = true;
        m_message = reply.error.isEmpty() && reply.status == 200
            ? QStringLiteral("已退出登录。")
            : QStringLiteral("本机凭证已移除，服务端退出尚未确认。请重新登录，如有账号使用问题请联系客服。");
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
            if (reply.status == 429) ApplyRetryAfter(reply.retryAfter);
            Fail(reply.status == 429 ? "rate_limited" : (reply.error.isEmpty() ? "invalid_session" : reply.error), true); return;
        }
        m_support = data.value("support_token").toString().toLatin1();
        m_supportDeadline = m_clock.elapsed() + 900000 - m_requestClock.elapsed();
        m_info = account; Fail(status); return;
    }
    if (!reply.error.isEmpty() || !document.isObject() || reply.status < 200 || reply.status >= 300) {
        m_pendingPassword.clear();
        QString cause = reply.error;
        if (reply.status == 429) { ApplyRetryAfter(reply.retryAfter); cause = "rate_limited"; }
        else if (reply.status == 401) cause = action == "login" ? "invalid_credentials" : "invalid_session";
        else if (reply.status == 403) {
            cause = data.value("code").toString("access_denied");
            if (cause == "forbidden") cause = "access_denied";
        }
        else if (reply.status >= 500 && reply.status < 600) cause = "service_busy";
        else if (reply.status == 407) cause = "proxy_error";
        else if (cause.isEmpty()) cause = data.value("code").toString("invalid_response");
        const bool transient = cause == "service_busy" || cause == "network_timeout" || cause == "network_unavailable"
                            || cause == "name_resolution" || cause == "incomplete_response";
        const bool retryVerification = action == "me" && (transient || cause == "tls_error" || cause == "proxy_error" || cause == "rate_limited")
                                && m_clock.elapsed() < m_accessDeadline;
        QString detail;
        if (retryVerification) detail = QStringLiteral("登录后的权限核验尚未完成，可点击“重试验证”。");
        else if (action == "refresh" && cause != "invalid_session") detail = QStringLiteral("本次续期凭证已使用，请重新登录。");
        else if (action == "login" && !reply.error.isEmpty() && (reply.stage == "headers" || reply.stage == "body"))
            detail = QStringLiteral("尚未收到完整登录结果，需要时请手动登录。");
        if (cause != "device_limit_reached")
            detail += QStringLiteral(" 请求号 %1").arg(reply.requestId);
        Fail(cause, action == "refresh" || (action == "me" && !retryVerification) || reply.status == 401, detail);
        return;
    }
    if (action == "register") {
        if (data.value("account_id").toString().isEmpty() || data.value("username").toString() != m_registerPhone) { Fail("invalid_response"); return; }
        const QDateTime expiry = Date(data.value("expires_at"));
        if (data.value("status").toString() == "active" && data.value("authorization_kind").toString() == "trial" && expiry.isValid())
            m_message = QStringLiteral("注册成功，可试用24小时，有效至 %1。请使用刚设置的密码登录。").arg(expiry.toLocalTime().toString("yyyy-MM-dd HH:mm"));
        else if (data.value("trial_eligible").toBool())
            m_message = QStringLiteral("注册成功，请使用刚设置的密码登录。符合试用条件时，从首次登录起开始24小时试用。");
        else if (data.value("status").toString() == "pending_review")
            m_message = QStringLiteral("重新注册成功，请联系客服核实身份后恢复原剩余权益，试用时间不会重新计算。");
        else m_message = QStringLiteral("注册成功，请登录查看账号状态；开通或恢复权限请联系客服。");
        emit Changed(); emit Registered(m_registerPhone); m_registerPhone.clear(); return;
    }
    if (action == "login" || action == "refresh") {
        if (action == "login" && data.value("status").toString() != "active" && !data.value("can_use").toBool()) {
            const QString status = data.value("status").toString();
            if (!m_localWork && (status == "expired" || status == "pending_review" || status == "pending") && !m_pendingPassword.isEmpty()) {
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
        StartVerification(); return;
    }
    if (action == "me") {
        m_verificationPending = false;
        if (!m_localWork) m_authorization->Deny();
        const QJsonObject entitlement = data.value("entitlement").toObject();
        const QDateTime server = Date(data.value("server_time"));
        const QDateTime end = Date(entitlement.value("expires_at"));
        const QDateTime start = Date(entitlement.value("starts_at"));
        const QString accountId = data.value("account_id").toString();
        if (accountId.isEmpty() || accountId.size() > 128 || !server.isValid()
            || (m_localWork && accountId != m_info.value("account_id").toString())
            || data.value("device_limit").toInt() != 2 || !Phone(data.value("username").toString())
            || (!m_expectedPhone.isEmpty() && m_expectedPhone != data.value("username").toString())
            || !data.value("devices").isArray() || data.value("devices").toArray().size() > 2) {
            Fail("invalid_response", true); return;
        }
        if (m_info.value("account_id") != data.value("account_id")
            || m_info.value("authorization_revision") != data.value("authorization_revision")
            || m_info.value("status") != data.value("status")) InvalidatePayrollContext();
        if (!m_localWork) m_info = data;
        if (!m_runUsername.isEmpty() && m_runUsername != data.value("username").toString()) {
            Fail("invalid_response", true); return;
        }
        m_runUsername = data.value("username").toString();
        if (m_state.value("remembered_phone").toString() != m_runUsername) {
            m_state.insert("remembered_phone", m_runUsername);
            if (!Save()) return;
        }
        const QString status = data.value("status").toString();
        if (status != "active" || !data.value("can_start_work").toBool()) { Fail(status, m_localWork); return; }
        if ((!entitlement.value("starts_at").isNull() && !start.isValid())
            || (!entitlement.value("expires_at").isNull() && !end.isValid())
            || (start.isValid() && server < start) || (end.isValid() && server >= end)
            || !entitlement.value("modules").isArray()) { Fail("invalid_response", true); return; }
        QSet<QString> modules;
        const QSet<QString> known {"financial-statements", "purchase-sales-invoices", "smart-tax", "tax-library", "contract-library"};
        for (const auto value : entitlement.value("modules").toArray()) if (known.contains(value.toString())) modules.insert(value.toString());
        // Before entering the workspace, require a fresh verified grant.
        // BeginLocalWork freezes its module scope for this process session.
        if (!m_localWork) m_authorization->Grant(modules, qMin<qint64>(150000, end.isValid() ? server.msecsTo(end) : 150000) - m_requestClock.elapsed());
        const QString kind = data.value("authorization_kind").toString() == "trial" ? QStringLiteral("试用") : QStringLiteral("使用");
        m_message = end.isValid() ? QStringLiteral("已登录，%1有效至 %2。财务文件与报告保存在本机。").arg(kind, end.toLocalTime().toString("yyyy-MM-dd HH:mm"))
                                 : QStringLiteral("已登录，沿用历史授权，持续联网核验。财务文件与报告保存在本机。");
        if (m_localWork) m_message = QStringLiteral("联网身份已重新核验，可以继续联网操作；本次本地使用权限保持不变。");
    }
    emit Changed();
}
