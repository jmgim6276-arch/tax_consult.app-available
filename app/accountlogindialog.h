#ifndef ACCOUNTLOGINDIALOG_H
#define ACCOUNTLOGINDIALOG_H
#include <QDialog>
class AccountClient;
class AccountWidget;
class QCheckBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QStackedWidget;
class AccountLoginDialog : public QDialog {
    Q_OBJECT
public:
    explicit AccountLoginDialog(AccountClient* client, QWidget* parent = nullptr);
    void RefreshPublicContent();
private:
    void Update();
    void ShowForm(int index);
    AccountClient* m_client;
    QStackedWidget* m_pages;
    QWidget *m_loginPage, *m_registerPage, *m_resetPage, *m_resetForm;
    QLineEdit *m_resetPhone, *m_resetPassword, *m_resetConfirm;
    QPushButton *m_forgot, *m_resetSubmit, *m_resetReview;
    QLabel *m_resetNotice;
    AccountWidget* m_helpPage;
    QLineEdit *m_phone, *m_password, *m_registerPhone, *m_registerPassword, *m_confirm;
    QLabel* m_status;
    QCheckBox* m_remember;
    QPushButton *m_login, *m_register, *m_registerLink, *m_back;
    bool m_acceptQueued = false;
};
#endif
