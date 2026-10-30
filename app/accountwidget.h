#ifndef ACCOUNTWIDGET_H
#define ACCOUNTWIDGET_H
#include <QWidget>
class AccountClient;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;
class QTabWidget;
class AccountWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AccountWidget(AccountClient* client, QWidget* parent = nullptr);
private:
    void Update();
    AccountClient* m_client;
    QLabel *m_status, *m_summary;
    QTabWidget* m_forms;
    QWidget* m_session;
    QLineEdit *m_username, *m_password, *m_registerPhone, *m_registerPassword, *m_registerConfirm;
    QListWidget* m_devices;
    QPushButton *m_login, *m_register, *m_retry, *m_logout;
};
#endif
