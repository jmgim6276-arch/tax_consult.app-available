#ifndef HOSTEDLOGINDIALOG_H
#define HOSTEDLOGINDIALOG_H

#include <QDialog>

class HostedAccountClient;
class QAction;
class QLabel;
class QLineEdit;
class QPushButton;
class QTabBar;

class HostedLoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit HostedLoginDialog(HostedAccountClient* client, QWidget* parent = 0);

private slots:
    void SubmitCurrent();
    void UpdateMode(int index);
    void RefreshAccess();

private:
    void HidePassword();

    HostedAccountClient* m_client;
    QTabBar* m_modes;
    QLineEdit* m_phone;
    QLineEdit* m_password;
    QAction* m_reveal;
    QLabel* m_passwordLabel;
    QLabel* m_hint;
    QLabel* m_message;
    QPushButton* m_primary;
    QPushButton* m_refresh;
};

#endif // HOSTEDLOGINDIALOG_H
