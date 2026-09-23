#ifndef HOSTEDLOGINDIALOG_H
#define HOSTEDLOGINDIALOG_H

#include <QDialog>

class HostedAccountClient;
class QLabel;
class QLineEdit;
class QPushButton;

class HostedLoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit HostedLoginDialog(HostedAccountClient* client, QWidget* parent = 0);

private slots:
    void SubmitLogin();
    void SubmitRegistration();
    void RefreshAccess();

private:
    HostedAccountClient* m_client;
    QLineEdit* m_phone;
    QLineEdit* m_password;
    QLabel* m_message;
    QPushButton* m_refresh;
};

#endif // HOSTEDLOGINDIALOG_H
