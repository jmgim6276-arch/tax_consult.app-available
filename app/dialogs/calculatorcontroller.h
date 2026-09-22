#pragma once
#include "smarttaxengine.h"
#include <QObject>
class WorkAuthorization;
class CalculatorJob;
class CalculatorController : public QObject
{
    Q_OBJECT
public:
    explicit CalculatorController(QObject* parent = nullptr);
    ~CalculatorController();
    void SetAuthorization(WorkAuthorization* authorization) { m_authorization=authorization; }
    bool Start(const SmartTaxRequest& request);
    void Invalidate() { ++m_revision; }
    bool IsBusy() const { return m_job!=nullptr; }
signals:
    void BusyChanged(bool busy);
    void Completed(const SmartTaxResult& result);
private:
    CalculatorJob* m_job = nullptr;
    WorkAuthorization* m_authorization = nullptr;
    quint64 m_revision = 0;
};
