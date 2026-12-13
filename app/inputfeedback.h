#pragma once

#include <QApplication>
#include <QDialog>
#include <QDialogButtonBox>
#include <QEvent>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QStyle>

// Use only for user-initiated input problems. Never pass file names, parser
// output or report contents into a prompt. Existing review dialogs take priority.
namespace InputFeedback {
class Prompt final : public QDialog {
public:
    Prompt(QWidget* owner, const QString& text) : QDialog(owner)
    {
        setObjectName("inputFeedback");
        setWindowTitle(QStringLiteral("请检查输入"));
        setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
        setWindowModality(Qt::WindowModal);
        setAttribute(Qt::WA_DeleteOnClose);
        auto* layout = new QGridLayout(this);
        layout->setContentsMargins(20, 18, 20, 14);
        layout->setSpacing(14);
        auto* icon = new QLabel(this);
        icon->setPixmap(style()->standardIcon(QStyle::SP_MessageBoxWarning).pixmap(32));
        layout->addWidget(icon, 0, 0, Qt::AlignTop);
        auto* body = new QLabel(this);
        body->setObjectName("inputFeedbackText");
        body->setTextFormat(Qt::PlainText);
        body->setWordWrap(true);
        body->setText(text);
        body->setMinimumWidth(240);
        layout->addWidget(body, 0, 1);
        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok, this);
        buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("知道了"));
        connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
        layout->addWidget(buttons, 1, 0, 1, 2);
        owner->installEventFilter(this);
    }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (watched == parentWidget() && event->type() == QEvent::Hide)
            reject();
        return QDialog::eventFilter(watched, event);
    }
};

inline void Show(QWidget* owner, const QString& text)
{
    if (!owner || !owner->isVisible() || owner->window()->isMinimized() || text.isEmpty()) return;
    auto* modal = QApplication::activeModalWidget();
    if (modal && modal != owner->window()) return;
    for (auto* prompt : owner->window()->findChildren<QDialog*>("inputFeedback"))
        if (prompt->isVisible()) return;
    auto* prompt = new Prompt(owner, text);
    prompt->open();
}

// Map the existing validation result to actions without quoting the file or
// exception message. A single file can contain both financial statements.
inline QString Guidance(const QString& reason, const QString& fallback)
{
    if (reason.contains(QStringLiteral("授权")) || reason.contains(QStringLiteral("登录")))
        return QStringLiteral("请先检查登录状态和模块权限，再重新导入。");
    if (reason.contains(QStringLiteral("加密")) || reason.contains(QStringLiteral("密码")))
        return QStringLiteral("请将文件另存为不需要密码的副本，再重新导入。");
    if (reason.contains(QStringLiteral("扫描件")) || reason.contains(QStringLiteral("可识别的文字")))
        return QStringLiteral("请上传原始 Excel，或可选中文字的 PDF。");
    if (reason.contains(QStringLiteral("超过")) || reason.contains(QStringLiteral("容量"))
            || reason.contains(QStringLiteral("超时")))
        return QStringLiteral("请分批导入资料，或缩小单份文件后重试。");
    if (reason.contains(QStringLiteral("期间")) || reason.contains(QStringLiteral("所属期")))
        return QStringLiteral("请核对资产负债表和利润表的所属期，选择同一期间的报表。");
    if (reason.contains(QStringLiteral("不一致")) || reason.contains(QStringLiteral("不同企业")))
        return QStringLiteral("请核对资料是否属于同一家企业，并检查企业名称和纳税人识别号。");
    if (reason.contains(QStringLiteral("利润表")) || reason.contains(QStringLiteral("资产负债表")))
        return QStringLiteral("请确认报表包含资产负债表和利润表，表名、表头和数据完整。");
    return fallback;
}
}
