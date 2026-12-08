#pragma once
#include "smarttaxengine.h"
#include <QDialog>
class WorkAuthorization;
class AnnualPlanningController;
class QTimer;
class QLineEdit;
namespace Ui { class QGZCHDlg; }

class QGZCHDlg : public QDialog
{
    Q_OBJECT
public:
    explicit QGZCHDlg(QWidget* parent = nullptr);
    ~QGZCHDlg();
    void SetAuthorization(WorkAuthorization* authorization);
    QMap<QString,double> Values() const;
    void SetValues(const QMap<QString,double>& values);
    QString ResultText() const;
signals:
    void CalculationShown();
    void MonthlyPayrollRequested();
private slots:
    void on_pushButton_calc_clicked();
    void on_pushButton_reset_clicked();
    void on_checkBox_sb_change_clicked();
    void on_checkBox_sbgjj_change_clicked();
    void AdvanceText();
    void ShowAll();
    void Invalidate();
    void ShowResult(const SmartTaxResult& result);
protected:
    void closeEvent(QCloseEvent* event) override;
private:
    void UpdateMode();
    bool ConfigureSocialContribution(int requestedMode);
    void UpdateComputedFields();
    void OpenSocialContribution();
    void OpenDeductionItems();
    Ui::QGZCHDlg* ui;
    AnnualPlanningController* m_controller;
    QMap<QString,QLineEdit*> m_fields;
    QTimer* m_timer;
    QMetaObject::Connection m_authorizationChanged;
    WorkAuthorization* m_authorization = nullptr;
    QStringList m_text;
    int m_line = 0, m_character = 0;
    bool m_updating = false;
    int m_acceptedMode = 0;
    SocialContributionRules m_socialRules;
    DeductionSnapshot m_deductions;
};
