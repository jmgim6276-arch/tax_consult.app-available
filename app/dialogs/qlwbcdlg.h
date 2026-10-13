#pragma once
#include <QDialog>
class WorkAuthorization;
class CalculatorDialogSession;
namespace Ui { class QLWBCDlg; }
class QLWBCDlg : public QDialog
{
    Q_OBJECT
public:
    explicit QLWBCDlg(QWidget* parent = nullptr);
    ~QLWBCDlg();
    void SetAuthorization(WorkAuthorization* authorization);
    CalculatorDialogSession* Session() const { return m_session; }
protected:
    void closeEvent(QCloseEvent* event) override;
private:
    Ui::QLWBCDlg* ui;
    CalculatorDialogSession* m_session;
    WorkAuthorization* m_authorization = nullptr;
};
