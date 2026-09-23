#ifndef HOSTEDAUTHORIZEDADAPTER_H
#define HOSTEDAUTHORIZEDADAPTER_H

#include "businessanalysisadapter.h"
#include "workauthorization.h"

#include <QSet>
#include <mutex>

class HostedAccountClient;

class HostedAccessGate
{
public:
    explicit HostedAccessGate(WorkAuthorization* authorization)
        : m_authorization(authorization) {}

    bool Renew()
    {
        std::lock_guard<std::mutex> guard(m_mutex);
        if (m_revoked) return false;
        m_authorization->Grant(QSet<QString> {
            "financial-statements", "purchase-sales-invoices", "smart-tax",
            "tax-library", "contract-library"
        }, 12000);
        return true;
    }

    void Revoke()
    {
        std::lock_guard<std::mutex> guard(m_mutex);
        m_revoked = true;
        m_authorization->Deny();
    }

    bool Revoked() const
    {
        std::lock_guard<std::mutex> guard(m_mutex);
        return m_revoked;
    }

private:
    WorkAuthorization* m_authorization;
    mutable std::mutex m_mutex;
    bool m_revoked = false;
};

class HostedAuthorizedAdapter : public BusinessAnalysisAdapter
{
public:
    HostedAuthorizedAdapter(HostedAccountClient* client, HostedAccessGate* gate,
                            BusinessAnalysisAdapter* delegate);
    ~HostedAuthorizedAdapter() override;

    AnalysisValidationResult Validate(const QString& moduleId, const QStringList& paths,
                                      const AnalysisParameters& parameters) override;
    AnalysisGenerationResult Generate(const QString& moduleId, const QStringList& paths,
                                      const AnalysisParameters& parameters) override;
    AnalysisReviewResult Review(const QString& moduleId, const QStringList& paths,
                                const AnalysisParameters& parameters) override;
    AnalysisGenerationResult Export(const QString& moduleId,
                                    const AnalysisExportRequest& request) override;

private:
    bool Check(QString* error) const;
    HostedAccountClient* m_client;
    HostedAccessGate* m_gate;
    BusinessAnalysisAdapter* m_delegate;
};

#endif
