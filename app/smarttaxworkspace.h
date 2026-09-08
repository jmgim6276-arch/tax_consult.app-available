#ifndef SMARTTAXWORKSPACE_H
#define SMARTTAXWORKSPACE_H

#include "smarttaxengine.h"
#include <QWidget>

class QComboBox;
class QFormLayout;
class QLabel;
class QLineEdit;
class QPushButton;
class QTextBrowser;
class SmartTaxCalculationThread;

class SmartTaxWorkspace : public QWidget
{
    Q_OBJECT
public:
    explicit SmartTaxWorkspace(QWidget* parent = 0);
    ~SmartTaxWorkspace();
    QString ResultHtml() const;
    bool SaveResult(const QString& path, QString* error = 0) const;

private slots:
    void ChangeScenario();
    void ChangeUnit(int index);
    void Invalidate();
    void Calculate();
    void CalculationFinished();
    void Reset();
    void Export();

private:
    SmartTaxScenario CurrentScenario() const;
    QString RenderResult(const SmartTaxResult& result) const;
    void ShowError(const QString& message, const QString& field = QString());

    QList<SmartTaxScenario> m_scenarios;
    QComboBox *m_scenario, *m_unit;
    QLabel *m_description, *m_basis, *m_status;
    QFormLayout* m_form;
    QMap<QString,QWidget*> m_inputs;
    QTextBrowser* m_result;
    QPushButton *m_calculate, *m_export, *m_copy;
    SmartTaxCalculationThread* m_worker;
    quint64 m_revision, m_runningRevision;
    SmartTaxRequest::Unit m_currentUnit;
    QString m_resultHtml;
};
#endif
