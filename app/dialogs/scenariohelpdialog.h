#pragma once
#include "smarttaxengine.h"
#include <QDialog>
class QTextBrowser;
class ScenarioHelpDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ScenarioHelpDialog(const SmartTaxScenario& scenario,QWidget* parent = nullptr);
    static QString Html(const SmartTaxScenario& scenario);
    void Open(const QString& field = QString());
private:
    QTextBrowser* m_browser;
};
