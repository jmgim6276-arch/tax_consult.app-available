#pragma once
#include "smarttaxengine.h"
#include <QObject>
#include <functional>
class WorkAuthorization;
class QTabWidget;
class CalculatorDialogSession : public QObject
{
    Q_OBJECT
public:
    CalculatorDialogSession(QTabWidget* tabs,const QStringList& scenarios,QObject* parent);
    ~CalculatorDialogSession();
    void SetAuthorization(WorkAuthorization* authorization);
    bool AllowsSmartTax() const;
    void CancelPending();
    bool Activate(const QString& scenario);
    void SetValues(const QString& scenario,const QMap<QString,double>& values);
    QMap<QString,double> Values(const QString& scenario) const;
    QString ResultHtml(const QString& scenario) const;
    bool SaveResult(const QString& scenario,const QString& path,QString& error) const;
    void SetPreflight(const QString& scenario, const std::function<QString()>& check);
    void SetContext(const QString& scenario, const QStringList& context);
signals:
    void CalculationShown(const QString& scenario);
    void AccessDenied();
private:
    struct Page;
    QList<Page*> m_pages;
    QTabWidget* m_tabs;
    QMetaObject::Connection m_authorizationChanged;
    WorkAuthorization* m_authorization = nullptr;
    void Invalidate(Page* page);
    void Calculate(Page* page);
    void OpenHelp(Page* page,const QString& anchor = QString());
    void Show(Page* page,const SmartTaxResult& result);
};
