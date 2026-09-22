#pragma once
#include <QDialog>
class WorkAuthorization;
class CalculatorDialogSession;
namespace Ui { class QGTHDlg; }
class QGTHDlg : public QDialog
{
    Q_OBJECT
public:
    explicit QGTHDlg(QWidget* parent = nullptr);
    ~QGTHDlg();
    void SetAuthorization(WorkAuthorization* authorization);
    CalculatorDialogSession* Session() const { return m_session; }
protected:
    void closeEvent(QCloseEvent* event) override;
private:
    Ui::QGTHDlg* ui;
    CalculatorDialogSession* m_session;
    WorkAuthorization* m_authorization = nullptr;
};
