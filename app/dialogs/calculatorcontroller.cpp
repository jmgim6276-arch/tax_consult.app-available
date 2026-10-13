#include "calculatorcontroller.h"
#include "workauthorization.h"
#include <QThread>
class CalculatorJob : public QThread
{
public:
    SmartTaxRequest request;
    SmartTaxResult result;
    void run() override { result=SmartTaxEngine::Calculate(request); }
};
CalculatorController::CalculatorController(QObject* parent):QObject(parent) {}
CalculatorController::~CalculatorController() { if(m_job){m_job->wait();delete m_job;} }
bool CalculatorController::Start(const SmartTaxRequest& request)
{
    if(m_job || (m_authorization && !m_authorization->Allows("smart-tax")))return false;
    const auto revision=++m_revision;m_job=new CalculatorJob;m_job->request=request;auto job=m_job;
    connect(job,&QThread::finished,this,[this,job,revision](){
        const auto result=job->result;m_job=nullptr;job->deleteLater();emit BusyChanged(false);
        if(revision==m_revision && (!m_authorization || m_authorization->Allows("smart-tax")))emit Completed(result);
    });
    emit BusyChanged(true);job->start();return true;
}
