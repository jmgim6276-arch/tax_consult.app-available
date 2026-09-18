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

namespace {
QLabel* Text(const QString& text, const char* name, QWidget* parent) {
    QLabel* label = new QLabel(text, parent); label->setObjectName(name);
    label->setTextFormat(Qt::PlainText); label->setWordWrap(true); return label;
}
QLineEdit* Field(const QString& label, const char* name, QFormLayout* form, bool secret = false, int limit = 128) {
    QLineEdit* edit = new QLineEdit(form->parentWidget()); edit->setObjectName(name);
    edit->setAccessibleName(label); edit->setMaxLength(limit); edit->setMinimumHeight(38);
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
    outer->addWidget(Text(QStringLiteral("请使用后台已开通的手机号注册，自行设置密码后登录。"), "accountDescription", this));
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
    loginForm->addRow(QString(), Text(QStringLiteral("忘记密码？请联系管理员获取重置凭证。"), "accountDescription", login));
    m_forms->addTab(login, QStringLiteral("登录"));
    QWidget* registration = new QWidget(m_forms); QFormLayout* registrationForm = new QFormLayout(registration);
    registrationForm->setContentsMargins(20, 24, 20, 24); registrationForm->setSpacing(16);
    m_registerPhone = PhoneField("accountRegisterPhone", registrationForm);
    m_registerPassword = Field(QStringLiteral("设置密码"), "accountRegisterPassword", registrationForm, true);
    m_registerConfirm = Field(QStringLiteral("确认密码"), "accountRegisterConfirm", registrationForm, true);
    registrationForm->addRow(QString(), Text(QStringLiteral("至少 12 位，建议组合字母、数字和符号。未开通的手机号请先联系管理员。"), "accountDescription", registration));
    m_register = new QPushButton(QStringLiteral("注册"), registration); m_register->setObjectName("accountPrimary"); registrationForm->addRow(QString(), m_register);
    m_forms->addTab(registration, QStringLiteral("注册"));
    QWidget* activate = new QWidget(m_forms); QFormLayout* activateForm = new QFormLayout(activate);
    activateForm->setContentsMargins(20, 24, 20, 24); activateForm->setSpacing(16);
    m_resetPhone = PhoneField("accountResetPhone", activateForm);
    m_activation = Field(QStringLiteral("重置凭证"), "accountActivation", activateForm, true);
    m_newPassword = Field(QStringLiteral("设置密码"), "accountNewPassword", activateForm, true);
    m_confirmPassword = Field(QStringLiteral("确认密码"), "accountConfirmPassword", activateForm, true);
    activateForm->addRow(QString(), Text(QStringLiteral("至少 12 位，建议组合字母、数字和符号。"), "accountDescription", activate));
    m_activate = new QPushButton(QStringLiteral("重置密码"), activate); m_activate->setObjectName("accountPrimary"); activateForm->addRow(QString(), m_activate);
    m_forms->addTab(activate, QStringLiteral("重置密码")); layout->addWidget(m_forms);
    m_session = new QWidget(content); QVBoxLayout* session = new QVBoxLayout(m_session); session->setContentsMargins(0,0,0,0); session->setSpacing(14);
    m_summary = Text(QString(), "accountSummary", m_session); session->addWidget(m_summary);
    session->addWidget(Text(QStringLiteral("已登记设备（最多 4 台）"), "accountSectionTitle", m_session));
    m_devices = new QListWidget(m_session); m_devices->setObjectName("accountDevices"); m_devices->setAccessibleName(QStringLiteral("已登记设备")); m_devices->setMinimumHeight(120); m_devices->setMaximumHeight(200); session->addWidget(m_devices);
    QHBoxLayout* sessionActions = new QHBoxLayout();
    m_release = new QPushButton(QStringLiteral("释放所选设备"), m_session); m_release->setObjectName("accountSecondary");
    m_logout = new QPushButton(QStringLiteral("退出并释放本机"), m_session); m_logout->setObjectName("accountSecondary");
    sessionActions->addWidget(m_release); sessionActions->addWidget(m_logout); sessionActions->addStretch(); session->addLayout(sessionActions);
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
    connect(m_activate, &QPushButton::clicked, this, [this]() {
        if (m_newPassword->text() != m_confirmPassword->text()) { m_status->setText(QStringLiteral("两次密码不一致，请重新确认。")); m_confirmPassword->setFocus(); return; }
        if (!m_resetPhone->hasAcceptableInput()) { m_status->setText(QStringLiteral("请输入 11 位中国大陆手机号。")); m_resetPhone->setFocus(); return; }
        const QString token = m_activation->text(), password = m_newPassword->text();
        m_activation->clear(); m_newPassword->clear(); m_confirmPassword->clear(); m_client->Activate(token, password, m_resetPhone->text());
    });
    connect(m_retry, &QPushButton::clicked, client, &AccountClient::Check);
    connect(m_devices, &QListWidget::currentRowChanged, this, [this]() { m_release->setEnabled(!m_client->Busy() && m_devices->currentItem()); });
    connect(m_release, &QPushButton::clicked, this, [this]() {
        if (!m_devices->currentItem()) return;
        const QString deviceId = m_devices->currentItem()->data(Qt::UserRole).toString();
        const QString deviceName = m_devices->currentItem()->text();
        const QString accountId = m_client->Info().value("account_id").toString();
        if (deviceId == m_client->DeviceId()) { m_logout->click(); return; }
        // The modal pumps events: heartbeat updates can rebuild the list.
        // Capture values, never keep/dereference the selected item across it.
        QMessageBox confirmation(QMessageBox::Question, QStringLiteral("释放设备"),
            QStringLiteral("释放“%1”后，该设备需要重新登录。已保存的本地文件不受影响。是否继续？").arg(deviceName),
            QMessageBox::Yes | QMessageBox::No, this);
        confirmation.setTextFormat(Qt::PlainText); confirmation.setDefaultButton(QMessageBox::No);
        if (confirmation.exec() == QMessageBox::Yes && m_client->HasSession()
            && m_client->Info().value("account_id").toString() == accountId) m_client->Release(deviceId);
    });
    connect(m_logout, &QPushButton::clicked, this, [this]() {
        if (QMessageBox::question(this, QStringLiteral("退出账号"), QStringLiteral("请先保存需要保留的结果。退出后，重新登录或切换账号需关闭并重新打开软件。是否退出？"), QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes) m_client->Logout();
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
    m_session->setVisible(logged); m_logout->setEnabled(!busy); m_release->setEnabled(false);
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
