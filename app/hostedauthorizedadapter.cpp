#include "hostedauthorizedadapter.h"

#include "hostedaccountclient.h"
#include "workauthorization.h"

HostedAuthorizedAdapter::HostedAuthorizedAdapter(HostedAccountClient* client,
                                                 HostedAccessGate* gate,
                                                 BusinessAnalysisAdapter* delegate)
    : m_client(client), m_gate(gate), m_delegate(delegate) {}

HostedAuthorizedAdapter::~HostedAuthorizedAdapter() { delete m_delegate; }

bool HostedAuthorizedAdapter::Check(QString* error) const
{
    QString status;
    if (m_gate->Revoked()) {
        *error = QStringLiteral("账号权限已失效，请重新打开软件登录。");
        return false;
    }
    if (m_client->CheckAccess(&status, error) && !m_gate->Revoked()) return true;
    m_gate->Revoke();
    return false;
}

AnalysisValidationResult HostedAuthorizedAdapter::Validate(
    const QString& moduleId, const QStringList& paths, const AnalysisParameters& parameters)
{
    QString error;
    if (!Check(&error)) return AnalysisValidationResult(false, error);
    return m_delegate->Validate(moduleId, paths, parameters);
}

AnalysisGenerationResult HostedAuthorizedAdapter::Generate(
    const QString& moduleId, const QStringList& paths, const AnalysisParameters& parameters)
{
    QString error;
    if (!Check(&error)) return AnalysisGenerationResult(false, QString(), error);
    AnalysisGenerationResult result = m_delegate->Generate(moduleId, paths, parameters);
    if (!Check(&error)) return AnalysisGenerationResult(false, QString(), error);
    return result;
}

AnalysisReviewResult HostedAuthorizedAdapter::Review(
    const QString& moduleId, const QStringList& paths, const AnalysisParameters& parameters)
{
    QString error;
    AnalysisReviewResult denied;
    if (!Check(&error)) { denied.message = error; return denied; }
    AnalysisReviewResult result = m_delegate->Review(moduleId, paths, parameters);
    if (!Check(&error)) { denied.message = error; return denied; }
    return result;
}

AnalysisGenerationResult HostedAuthorizedAdapter::Export(
    const QString& moduleId, const AnalysisExportRequest& request)
{
    QString error;
    if (!Check(&error)) return AnalysisGenerationResult(false, QString(), error);
    AnalysisGenerationResult result = m_delegate->Export(moduleId, request);
    if (!Check(&error)) return AnalysisGenerationResult(false, QString(), error);
    return result;
}
