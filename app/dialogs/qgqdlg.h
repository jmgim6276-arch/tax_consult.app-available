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
    void SetEmbedded();
    void reject() override;
signals:
    void BackRequested();
protected:
    void hideEvent(QHideEvent* event) override;
private:
    void BuildReferenceLayout();
    void UpdatePresentation();
    QString ValidateAmount() const;
    Ui::QGQDlg* ui;
    CalculatorDialogSession* m_session;
    QComboBox* m_mode;
    QLineEdit* m_gross;
    QLabel* m_grossLabel;
    QWidget* m_rateRow = nullptr;
    QWidget* m_diagram = nullptr;
    bool m_embedded = false;
};
