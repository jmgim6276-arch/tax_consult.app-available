#pragma once
#include "smarttaxengine.h"
#include <QObject>
class WorkAuthorization;
class AnnualPlanningJob;

class AnnualPlanningController : public QObject
{
    Q_OBJECT
public:
    explicit AnnualPlanningController(QObject* parent = nullptr);
    ~AnnualPlanningController();
    void SetAuthorization(WorkAuthorization* authorization) { m_authorization = authorization; }
    bool Start(const QMap<QString, double>& values, const SocialContributionRules* socialRules = nullptr,
        const DeductionSnapshot* deductions = nullptr);
    void Invalidate();
    bool IsBusy() const { return m_job != nullptr; }
signals:
    void BusyChanged(bool busy);
    void Completed(const SmartTaxResult& result);
private:
    AnnualPlanningJob* m_job = nullptr;
    WorkAuthorization* m_authorization = nullptr;
    quint64 m_revision = 0;
};
