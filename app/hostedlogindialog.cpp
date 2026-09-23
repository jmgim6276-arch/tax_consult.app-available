#include "hostedlogindialog.h"

#include "hostedaccountclient.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

HostedLoginDialog::HostedLoginDialog(HostedAccountClient* client, QWidget* parent)
    : QDialog(parent),
      m_client(client),
      m_phone(new QLineEdit(this)),
      m_password(new QLineEdit(this)),
      m_message(new QLabel(this)),
      m_refresh(new QPushButton(QStringLiteral("刷新开通状态"), this))
{
    setWindowTitle(QStringLiteral("登录财税分析工具"));
    setMinimumWidth(380);
    m_phone->setMaxLength(11);
    m_phone->setPlaceholderText(QStringLiteral("11 位手机号"));
    m_password->setEchoMode(QLineEdit::Password);
    m_password->setPlaceholderText(QStringLiteral("至少 10 位密码"));
    m_message->setWordWrap(true);
    m_message->setObjectName("loginMessage");
    if (!m_client->IsConfigured())
        m_message->setText(m_client->ConfigurationError());

    QFormLayout* fields = new QFormLayout;
    fields->addRow(QStringLiteral("手机号"), m_phone);
    fields->addRow(QStringLiteral("密码"), m_password);

    QPushButton* login = new QPushButton(QStringLiteral("登录"), this);
    QPushButton* registration = new QPushButton(QStringLiteral("设置密码并注册"), this);
    m_refresh->setEnabled(false);
    connect(login, &QPushButton::clicked, this, &HostedLoginDialog::SubmitLogin);
    connect(registration, &QPushButton::clicked, this, &HostedLoginDialog::SubmitRegistration);
    connect(m_refresh, &QPushButton::clicked, this, &HostedLoginDialog::RefreshAccess);
    connect(m_password, &QLineEdit::returnPressed, this, &HostedLoginDialog::SubmitLogin);

    QHBoxLayout* actions = new QHBoxLayout;
    actions->addWidget(login);
    actions->addWidget(registration);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(14);
    layout->addWidget(new QLabel(QStringLiteral("请登录后使用分析模块"), this));
    QLabel* passwordHelp = new QLabel(
        QStringLiteral("密码由你自己设置并保管；管理员只按手机号开通权限，不需要知道密码。"), this);
    passwordHelp->setWordWrap(true);
    layout->addWidget(passwordHelp);
    layout->addLayout(fields);
    layout->addLayout(actions);
    layout->addWidget(m_refresh);
    layout->addWidget(m_message);
}

void HostedLoginDialog::SubmitRegistration()
{
    QString error;
    const bool created = m_client->Register(m_phone->text().trimmed(),
                                            m_password->text(), &error);
    m_password->clear();
    m_message->setText(created
        ? QStringLiteral("注册成功。请用刚设置的密码登录；若显示待开通，请联系管理员按手机号开通。")
        : error);
}

void HostedLoginDialog::SubmitLogin()
{
    QString status;
    QString error;
    const bool loggedIn = m_client->Login(m_phone->text().trimmed(),
                                          m_password->text(), &status, &error);
    m_password->clear();
    if (!loggedIn)
    {
        m_message->setText(error);
        return;
    }
    m_refresh->setEnabled(true);
    if (status == QStringLiteral("active"))
    {
        accept();
        return;
    }
    RefreshAccess();
}

void HostedLoginDialog::RefreshAccess()
{
    QString status;
    QString error;
    if (m_client->CheckAccess(&status, &error))
    {
        accept();
        return;
    }
    m_message->setText(error);
}
