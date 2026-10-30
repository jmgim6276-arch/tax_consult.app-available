#include "accountwidget.h"
#include "accountclient.h"
#include <QDesktopServices>
#include <QFileDialog>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpressionValidator>
#include <QTabWidget>
#include <QVBoxLayout>
#include <limits>

namespace {
QLabel* Text(const QString& text, const char* name, QWidget* parent) {
    QLabel* label = new QLabel(text, parent); label->setObjectName(name);
    label->setTextFormat(Qt::PlainText); label->setWordWrap(true); return label;
}
QLineEdit* Field(const QString& label, const char* name, QFormLayout* form, bool secret = false, int limit = 128) {
    QLineEdit* edit = new QLineEdit(form->parentWidget()); edit->setObjectName(name);
    edit->setAccessibleName(label); edit->setMaxLength(secret ? std::numeric_limits<int>::max() : limit); edit->setMinimumHeight(38);
    if (secret) { edit->setEchoMode(QLineEdit::Password); edit->setInputMethodHints(Qt::ImhHiddenText | Qt::ImhNoPredictiveText); }
    form->addRow(label, edit); return edit;
}
QLineEdit* PhoneField(const char* name, QFormLayout* form) {
    QLineEdit* edit = Field(QStringLiteral("手机号"), name, form, false, 11);
    edit->setPlaceholderText(QStringLiteral("请输入 11 位手机号"));
    edit->setInputMethodHints(Qt::ImhDigitsOnly);
    edit->setValidator(new QRegularExpressionValidator(QRegularExpression("1[3-9][0-9]{9}"), edit));
    return edit;
}
}

AccountWidget::AccountWidget(AccountClient* client, QWidget* parent) : QWidget(parent), m_client(client)
{
    setObjectName("accountWorkspace");
    QVBoxLayout* outer = new QVBoxLayout(this); outer->setContentsMargins(48, 36, 48, 32); outer->setSpacing(20);
    outer->addWidget(Text(QStringLiteral("我的"), "pageTitle", this));
    outer->addWidget(Text(QStringLiteral("使用手机号注册，首次注册可试用24小时。正式开通、续期及换机请联系管理员。"), "accountDescription", this));
    m_status = Text(client->Message(), "accountStatus", this); m_status->setAccessibleName(QStringLiteral("账号状态"));
    outer->addWidget(m_status);
    QWidget* content = new QWidget(this); content->setMaximumWidth(660);
    QVBoxLayout* layout = new QVBoxLayout(content); layout->setContentsMargins(0, 0, 0, 0); layout->setSpacing(20);
    m_forms = new QTabWidget(content); m_forms->setObjectName("accountForms");
    QWidget* login = new QWidget(m_forms); QFormLayout* loginForm = new QFormLayout(login);
    loginForm->setContentsMargins(20, 24, 20, 24); loginForm->setSpacing(16);
    m_username = PhoneField("accountPhone", loginForm);
    m_password = Field(QStringLiteral("密码"), "accountPassword", loginForm, true);
    m_login = new QPushButton(QStringLiteral("登录"), login); m_login->setObjectName("accountPrimary"); loginForm->addRow(QString(), m_login);
    loginForm->addRow(QString(), Text(QStringLiteral("忘记密码？请联系管理员删除登录账号后重新注册，再核实恢复原剩余权益。"), "accountDescription", login));
    m_forms->addTab(login, QStringLiteral("登录"));
    QWidget* registration = new QWidget(m_forms); QFormLayout* registrationForm = new QFormLayout(registration);
    registrationForm->setContentsMargins(20, 24, 20, 24); registrationForm->setSpacing(16);
    m_registerPhone = PhoneField("accountRegisterPhone", registrationForm);
    m_registerPassword = Field(QStringLiteral("设置密码"), "accountRegisterPassword", registrationForm, true);
    m_registerConfirm = Field(QStringLiteral("确认密码"), "accountRegisterConfirm", registrationForm, true);
    registrationForm->addRow(QString(), Text(QStringLiteral("密码必填，两次输入须一致。试用时间从首次注册成功时计算；重新注册不会重新赠送试用。"), "accountDescription", registration));
    m_register = new QPushButton(QStringLiteral("注册"), registration); m_register->setObjectName("accountPrimary"); registrationForm->addRow(QString(), m_register);
    m_forms->addTab(registration, QStringLiteral("注册"));
    layout->addWidget(m_forms);
    m_session = new QWidget(content); QVBoxLayout* session = new QVBoxLayout(m_session); session->setContentsMargins(0,0,0,0); session->setSpacing(14);
    m_summary = Text(QString(), "accountSummary", m_session); session->addWidget(m_summary);
    session->addWidget(Text(QStringLiteral("已登记设备（最多两台，可同时使用）"), "accountSectionTitle", m_session));
    m_devices = new QListWidget(m_session); m_devices->setObjectName("accountDevices"); m_devices->setAccessibleName(QStringLiteral("已登记设备")); m_devices->setMinimumHeight(120); m_devices->setMaximumHeight(200); session->addWidget(m_devices);
    QHBoxLayout* sessionActions = new QHBoxLayout();
    m_logout = new QPushButton(QStringLiteral("退出账号"), m_session); m_logout->setObjectName("accountSecondary");
    sessionActions->addWidget(m_logout); sessionActions->addStretch(); session->addLayout(sessionActions);
    session->addWidget(Text(QStringLiteral("退出或关闭软件保留本机登记。需要换机时，请联系管理员释放指定设备。"), "accountDescription", m_session));
    layout->addWidget(m_session);
    QHBoxLayout* recovery = new QHBoxLayout(); m_retry = new QPushButton(QStringLiteral("重新连接"), content); m_retry->setObjectName("accountSecondary");
    QPushButton* files = new QPushButton(QStringLiteral("打开本地文件…"), content); files->setObjectName("accountSecondary");
    recovery->addWidget(m_retry); recovery->addWidget(files); recovery->addStretch(); layout->addLayout(recovery);
    layout->addWidget(Text(QStringLiteral("财务报表、发票和已导出的报告保存在这台电脑。账号登录不会将这些文件上传，也不会同步到其他电脑。"), "accountDescription", content));
    outer->addWidget(content); outer->addStretch();
    connect(client, &AccountClient::Changed, this, &AccountWidget::Update);
    connect(m_login, &QPushButton::clicked, this, [this]() {
        const QString password = m_password->text(); m_password->clear();
        m_client->Login(m_username->text().trimmed(), password, QStringLiteral("我的电脑"));
    });
    connect(m_password, &QLineEdit::returnPressed, m_login, &QPushButton::click);
    connect(m_register, &QPushButton::clicked, this, [this]() {
        if (m_registerPassword->text() != m_registerConfirm->text()) { m_status->setText(QStringLiteral("两次密码不一致，请重新确认。")); m_registerConfirm->setFocus(); return; }
        const QString phone = m_registerPhone->text().trimmed(), password = m_registerPassword->text();
        m_registerPassword->clear(); m_registerConfirm->clear(); m_client->Register(phone, password);
    });
    connect(m_registerConfirm, &QLineEdit::returnPressed, m_register, &QPushButton::click);
    connect(client, &AccountClient::Registered, this, [this](const QString& phone) {
        m_username->setText(phone); m_forms->setCurrentIndex(0); m_password->setFocus();
    });
    connect(m_retry, &QPushButton::clicked, client, &AccountClient::Check);
    connect(m_logout, &QPushButton::clicked, this, [this]() {
        if (QMessageBox::question(this, QStringLiteral("退出账号"), QStringLiteral("请先保存需要保留的结果。退出不会释放设备登记；重新登录或切换账号需关闭并重新打开软件。是否退出？"), QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes) m_client->Logout();
    });
    connect(files, &QPushButton::clicked, this, [this]() {
        const QString path = QFileDialog::getOpenFileName(this, QStringLiteral("打开本机已有报告或资料"), QString(), QStringLiteral("报告与资料 (*.html *.htm *.pdf *.pptx *.docx *.xlsx *.xls *.csv)"));
        if (!path.isEmpty() && !QDesktopServices::openUrl(QUrl::fromLocalFile(path))) m_status->setText(QStringLiteral("文件未能打开，请检查本机对应的文档阅读软件。"));
    });
    Update();
}

void AccountWidget::Update()
{
    const bool busy = m_client->Busy(), logged = m_client->HasSession();
    m_status->setText(m_client->Message());
    m_forms->setVisible(!logged); m_forms->setEnabled(!busy && !m_client->MustReopen());
    m_session->setVisible(logged); m_logout->setEnabled(!busy);
    m_retry->setEnabled(!busy && !m_client->MustReopen());
    if (logged) {
        const QMap<QString,QString> names {{"financial-statements",QStringLiteral("财务报表分析")}, {"purchase-sales-invoices",QStringLiteral("进销项发票分析")}, {"smart-tax",QStringLiteral("智能算税")}, {"tax-library",QStringLiteral("财税文库")}, {"contract-library",QStringLiteral("合同下载")}};
        QStringList modules;
        for (const auto value : m_client->Info().value("entitlement").toObject().value("modules").toArray())
            if (names.contains(value.toString())) modules << names.value(value.toString());
        m_summary->setText(QStringLiteral("手机号：%1\n已开通：%2").arg(m_client->Username(), modules.isEmpty() ? QStringLiteral("暂无") : modules.join(QStringLiteral("、"))));
        m_devices->clear();
        for (const auto value : m_client->Info().value("devices").toArray()) {
            const QJsonObject device = value.toObject();
            QListWidgetItem* item = new QListWidgetItem(device.value("name").toString()
                + (device.value("id").toString() == m_client->DeviceId() ? QStringLiteral("（本机）") : QString()), m_devices);
            item->setData(Qt::UserRole, device.value("id").toString()); item->setSizeHint(QSize(0,36));
        }
    }
}
