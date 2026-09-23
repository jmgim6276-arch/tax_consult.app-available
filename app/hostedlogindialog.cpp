#include "hostedlogindialog.h"

#include "hostedaccountclient.h"

#include <QAction>
#include <QFormLayout>
#include <QIcon>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPushButton>
#include <QRegularExpression>
#include <QTabBar>
#include <QVBoxLayout>

namespace {
QIcon PasswordIcon(bool visible)
{
    QPixmap image(18, 18);
    image.fill(Qt::transparent);
    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing);
    QPen pen(QColor("#596572"), 1.7, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    QPainterPath eye;
    eye.moveTo(1.5, 9);
    eye.cubicTo(5, 3.5, 13, 3.5, 16.5, 9);
    eye.cubicTo(13, 14.5, 5, 14.5, 1.5, 9);
    painter.drawPath(eye);
    painter.drawEllipse(QPointF(9, 9), 2.4, 2.4);
    if (visible) {
        painter.setPen(QPen(QColor("#FFFFFF"), 3.4, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(QPointF(3, 15), QPointF(15, 3));
        painter.setPen(pen);
        painter.drawLine(QPointF(3, 15), QPointF(15, 3));
    }
    return QIcon(image);
}
}

HostedLoginDialog::HostedLoginDialog(HostedAccountClient* client, QWidget* parent)
    : QDialog(parent),
      m_client(client),
      m_modes(new QTabBar(this)),
      m_phone(new QLineEdit(this)),
      m_password(new QLineEdit(this)),
      m_reveal(nullptr),
      m_passwordLabel(new QLabel(this)),
      m_hint(new QLabel(this)),
      m_message(new QLabel(this)),
      m_primary(new QPushButton(this)),
      m_refresh(new QPushButton(QStringLiteral("重新检查使用权限"), this))
{
    setObjectName("hostedLoginDialog");
    setWindowTitle(QStringLiteral("财税分析工具 · 账号登录"));
    setMinimumWidth(440);

    QLabel* title = new QLabel(QStringLiteral("欢迎使用财税分析工具"), this);
    title->setObjectName("hostedLoginTitle");
    QLabel* description = new QLabel(
        QStringLiteral("使用手机号和你自己设置的密码进入软件。"), this);
    description->setObjectName("hostedLoginDescription");
    description->setWordWrap(true);

    m_modes->setObjectName("hostedLoginModes");
    m_modes->setExpanding(true);
    m_modes->setDrawBase(false);
    m_modes->addTab(QStringLiteral("已有账号登录"));
    m_modes->addTab(QStringLiteral("首次使用 · 免费试用"));

    m_phone->setObjectName("hostedLoginField");
    m_phone->setAccessibleName(QStringLiteral("手机号"));
    m_phone->setMaxLength(11);
    m_phone->setMinimumHeight(42);
    m_phone->setInputMethodHints(Qt::ImhDigitsOnly);
    m_phone->setPlaceholderText(QStringLiteral("请输入 11 位手机号"));

    m_password->setObjectName("hostedLoginField");
    m_password->setAccessibleName(QStringLiteral("登录密码"));
    m_password->setMaxLength(128);
    m_password->setMinimumHeight(42);
    m_password->setInputMethodHints(Qt::ImhHiddenText | Qt::ImhNoPredictiveText);
    m_password->setEchoMode(QLineEdit::Password);
    m_password->setPlaceholderText(QStringLiteral("请输入密码"));
    m_reveal = m_password->addAction(PasswordIcon(false), QLineEdit::TrailingPosition);
    m_reveal->setText(QStringLiteral("显示密码"));
    m_reveal->setShortcut(QKeySequence(Qt::ALT + Qt::Key_V));
    m_reveal->setShortcutContext(Qt::WidgetWithChildrenShortcut);
    m_reveal->setToolTip(QStringLiteral("显示密码（Alt+V）"));
    connect(m_reveal, &QAction::triggered, this, [this] {
        const bool visible = m_password->echoMode() == QLineEdit::Password;
        m_password->setEchoMode(visible ? QLineEdit::Normal : QLineEdit::Password);
        m_reveal->setIcon(PasswordIcon(visible));
        m_reveal->setText(visible ? QStringLiteral("隐藏密码") : QStringLiteral("显示密码"));
        m_reveal->setToolTip(m_reveal->text() + QStringLiteral("（Alt+V）"));
        m_password->setFocus();
    });

    QFormLayout* fields = new QFormLayout;
    fields->setSpacing(12);
    fields->addRow(QStringLiteral("手机号"), m_phone);
    fields->addRow(m_passwordLabel, m_password);

    m_hint->setObjectName("hostedLoginHint");
    m_hint->setWordWrap(true);
    m_hint->setTextFormat(Qt::PlainText);
    m_primary->setObjectName("hostedLoginPrimary");
    m_primary->setMinimumHeight(44);
    m_refresh->setObjectName("hostedLoginRefresh");
    m_refresh->setVisible(false);
    m_message->setObjectName("hostedLoginMessage");
    m_message->setWordWrap(true);
    m_message->setTextFormat(Qt::PlainText);
    if (!m_client->IsConfigured())
        m_message->setText(m_client->ConfigurationError());

    connect(m_modes, &QTabBar::currentChanged, this, &HostedLoginDialog::UpdateMode);
    connect(m_primary, &QPushButton::clicked, this, &HostedLoginDialog::SubmitCurrent);
    connect(m_password, &QLineEdit::returnPressed, this, &HostedLoginDialog::SubmitCurrent);
    connect(m_refresh, &QPushButton::clicked, this, &HostedLoginDialog::RefreshAccess);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 30, 32, 28);
    layout->setSpacing(14);
    layout->addWidget(title);
    layout->addWidget(description);
    layout->addSpacing(6);
    layout->addWidget(m_modes);
    layout->addSpacing(4);
    layout->addLayout(fields);
    layout->addWidget(m_hint);
    layout->addSpacing(4);
    layout->addWidget(m_primary);
    layout->addWidget(m_refresh);
    layout->addWidget(m_message);
    UpdateMode(0);
    m_phone->setFocus();
}

void HostedLoginDialog::HidePassword()
{
    m_password->setEchoMode(QLineEdit::Password);
    m_reveal->setIcon(PasswordIcon(false));
    m_reveal->setText(QStringLiteral("显示密码"));
    m_reveal->setToolTip(m_reveal->text() + QStringLiteral("（Alt+V）"));
}

void HostedLoginDialog::UpdateMode(int index)
{
    const bool registration = index == 1;
    m_passwordLabel->setText(registration ? QStringLiteral("设置密码") : QStringLiteral("密码"));
    m_password->setAccessibleName(registration ? QStringLiteral("设置登录密码")
                                               : QStringLiteral("登录密码"));
    m_password->setPlaceholderText(registration ? QStringLiteral("至少 10 位，不能是常见或纯数字密码")
                                                 : QStringLiteral("输入注册时设置的密码"));
    m_hint->setText(registration
        ? QStringLiteral("注册成功后立即进入软件，免费试用 24 小时。到期后可联系管理员继续开通。")
        : QStringLiteral("已有账号请使用自己设置的密码；首次使用请切换到“免费试用”。"));
    m_primary->setText(registration ? QStringLiteral("注册并开始 24 小时试用")
                                    : QStringLiteral("登录并进入软件"));
    m_password->clear();
    HidePassword();
    m_refresh->setVisible(false);
    m_message->clear();
    if (!m_client->IsConfigured())
        m_message->setText(m_client->ConfigurationError());
}

void HostedLoginDialog::SubmitCurrent()
{
    const QString phone = m_phone->text().trimmed();
    const QString password = m_password->text();
    const bool registration = m_modes->currentIndex() == 1;
    if (!QRegularExpression(QStringLiteral("^1[3-9][0-9]{9}$")).match(phone).hasMatch()) {
        m_message->setText(QStringLiteral("请输入有效的 11 位手机号。"));
        m_phone->setFocus();
        return;
    }
    if (password.isEmpty()) {
        m_message->setText(registration ? QStringLiteral("请设置登录密码。")
                                        : QStringLiteral("请输入登录密码。"));
        m_password->setFocus();
        return;
    }
    QString error;
    if (registration && !m_client->Register(phone, password, &error)) {
        m_password->clear();
        HidePassword();
        m_message->setText(error);
        return;
    }
    QString status;
    const bool loggedIn = m_client->Login(phone, password, &status, &error);
    m_password->clear();
    HidePassword();
    if (!loggedIn) {
        m_message->setText(registration
            ? QStringLiteral("注册成功，但自动登录失败：%1。请切换到登录重试。").arg(error)
            : error);
        return;
    }
    if (status == QStringLiteral("active")) {
        accept();
        return;
    }
    m_refresh->setVisible(true);
    RefreshAccess();
}

void HostedLoginDialog::RefreshAccess()
{
    QString status;
    QString error;
    if (m_client->CheckAccess(&status, &error)) {
        accept();
        return;
    }
    m_message->setText(error);
}
