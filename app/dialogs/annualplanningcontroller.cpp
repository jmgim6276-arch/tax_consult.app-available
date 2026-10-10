#include "annualplanningcontroller.h"
#include "workauthorization.h"
#include <QThread>

class AnnualPlanningJob : public QThread
{
public:
    SmartTaxRequest request;
    SmartTaxResult result;
    void run() override { result = SmartTaxEngine::Calculate(request); }
};

AnnualPlanningController::AnnualPlanningController(QObject* parent) : QObject(parent) {}
AnnualPlanningController::~AnnualPlanningController()
{
    if (m_job) { m_job->wait(); delete m_job; }
}
void AnnualPlanningController::Invalidate() { ++m_revision; }
bool AnnualPlanningController::Start(const QMap<QString, double>& values, const SocialContributionRules* socialRules,
    const DeductionSnapshot* deductions)
{
    if (m_job || (m_authorization && !m_authorization->Allows("smart-tax"))) return false;
    const quint64 revision = ++m_revision;
    m_job = new AnnualPlanningJob;
    m_job->request.scenarioId = "annual-planning";
    m_job->request.values = values;
    if(socialRules) {m_job->request.hasSocialRules=true;m_job->request.socialRules=*socialRules;}
    if(deductions)m_job->request.deductions=*deductions;
    AnnualPlanningJob* job = m_job;
    connect(job, &QThread::finished, this, [this, job, revision]() {
        const SmartTaxResult result = job->result;
        m_job = nullptr;
        job->deleteLater();
        emit BusyChanged(false);
        if (revision == m_revision && (!m_authorization || m_authorization->Allows("smart-tax")))
            emit Completed(result);
    });
    emit BusyChanged(true);
    job->start();
    return true;
}
