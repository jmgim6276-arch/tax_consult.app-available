#pragma once
#include "smarttaxengine.h"
#include <QObject>
class WorkAuthorization;
class QTabWidget;
class CalculatorDialogSession : public QObject
{
    Q_OBJECT
public:
    CalculatorDialogSession(QTabWidget* tabs,const QStringList& scenarios,QObject* parent);
    ~CalculatorDialogSession();
    void SetAuthorization(WorkAuthorization* authorization);
    void CancelPending();
    bool Activate(const QString& scenario);
    void SetValues(const QString& scenario,const QMap<QString,double>& values);
    QMap<QString,double> Values(const QString& scenario) const;
    QString ResultHtml(const QString& scenario) const;
    bool SaveResult(const QString& scenario,const QString& path,QString& error) const;
signals:
    void CalculationShown(const QString& scenario);
private:
    struct Page;
    QList<Page*> m_pages;
    QTabWidget* m_tabs;
    WorkAuthorization* m_authorization = nullptr;
    void Invalidate(Page* page);
    void Calculate(Page* page);
    void OpenHelp(Page* page,const QString& anchor = QString());
    void Show(Page* page,const SmartTaxResult& result);
};
