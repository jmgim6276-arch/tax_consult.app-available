#pragma once
#include <QDialog>

class CalculatorDialogSession;
class WorkAuthorization;
class QLineEdit;
class QComboBox;
class QLabel;
namespace Ui { class QGQDlg; }

class QGQDlg : public QDialog
{
    Q_OBJECT
public:
    explicit QGQDlg(QWidget* parent = nullptr);
    ~QGQDlg();
    void SetAuthorization(WorkAuthorization* authorization);
    CalculatorDialogSession* Session() const { return m_session; }
protected:
    void hideEvent(QHideEvent* event) override;
private:
    void UpdateTransfer();
    QString ValidateTransfer() const;
    Ui::QGQDlg* ui;
    CalculatorDialogSession* m_session;
    QComboBox* m_mode;
    QLineEdit* m_gross;
    QLabel* m_grossLabel;
    QString m_dividendAmount;
    bool m_transfer = false;
};
