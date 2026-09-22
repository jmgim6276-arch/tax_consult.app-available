#pragma once
#include <QDialog>
class WorkAuthorization;
class CalculatorDialogSession;
namespace Ui { class QKPJSDlg; }
class QKPJSDlg : public QDialog
{
    Q_OBJECT
public:
    explicit QKPJSDlg(QWidget* parent = nullptr);
    ~QKPJSDlg();
    void SetAuthorization(WorkAuthorization* authorization);
    CalculatorDialogSession* Session() const { return m_session; }
protected:
    void closeEvent(QCloseEvent* event) override;
private:
    Ui::QKPJSDlg* ui;
    CalculatorDialogSession* m_session;
};
