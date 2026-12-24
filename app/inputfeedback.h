#pragma once

#include "financialimportfeedback.h"
#include "customermessage.h"
#include "customerpromptstyle.h"
#include <QApplication>
#include <QDialog>
#include <QDialogButtonBox>
#include <QEvent>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QRegularExpression>
#include <QStyle>

// Use only for user-initiated input problems. Never pass file names, parser
// output or report contents into a prompt. Existing review dialogs take priority.
namespace InputFeedback {
class Prompt final : public QDialog {
public:
    Prompt(QWidget* owner, const QString& text) : QDialog(owner)
    {
        setObjectName("inputFeedback");
        setWindowTitle(QStringLiteral("提示"));
        setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
        setWindowModality(Qt::WindowModal);
        setAttribute(Qt::WA_DeleteOnClose);
        auto* layout = new QGridLayout(this);
        auto* icon = new QLabel(this);
        icon->setObjectName("inputFeedbackIcon");
        icon->setPixmap(CustomerPromptStyle::symbol(QMessageBox::Warning, devicePixelRatioF()));
        layout->addWidget(icon, 0, 0, Qt::AlignTop | Qt::AlignLeft);
        layout->setColumnStretch(1, 1);
        auto* body = new QLabel(this);
        body->setObjectName("inputFeedbackText");
        body->setTextFormat(Qt::PlainText);
        body->setWordWrap(true);
        body->setText(text);
        layout->addWidget(body, 0, 1);
        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok, this);
        buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("知道了"));
        connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
        layout->addWidget(buttons, 1, 0, 1, 2);
        owner->installEventFilter(this);
        CustomerPromptStyle::prepare(this);
        CustomerPromptStyle::finish(this);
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
    auto* prompt = new Prompt(owner, CustomerError::Safe(text));
    prompt->open();
}

// Select only known row errors. Worker diagnostics may contain paths, sheet names or values.
inline QString PayrollGuidance(const QString& reason)
{
    const auto row = QRegularExpression(QStringLiteral("^第 ([0-9]{1,7}) 行")).match(reason);
    if (row.hasMatch()) {
        const auto prefix = QStringLiteral("第 %1 行").arg(row.captured(1));
        const auto issue = reason.mid(row.capturedLength());
        if (issue.startsWith(QStringLiteral("同时填写发放工资和到手工资")))
            return prefix + QStringLiteral("同时填写了“发放工资”和“到手工资”，请保留其中一项再导入。");
        if (issue.startsWith(QStringLiteral("姓名缺失或过长")))
            return prefix + QStringLiteral("姓名缺失或过长，请核对后重新导入。");
        if (issue.startsWith(QStringLiteral("含非零或无效")))
            return prefix + QStringLiteral("含当前表格不支持的扣除项，请核对后重新导入。");
        if (issue.contains(QStringLiteral("金额")))
            return prefix + QStringLiteral("金额格式有误，请填写非负金额，最多保留两位小数。");
    }
    if (reason.startsWith(QStringLiteral("本页导入金额单位为元")))
        return QStringLiteral("表格以万元为单位，请先换算为元再导入。");
    if (reason.startsWith(QStringLiteral("多个工作表均符合表头")))
        return QStringLiteral("多个工作表均符合表头，请只保留一个待导入工作表。");
    return QString();
}

inline QString PayslipIssue(int row, bool missingName, bool invalidCell)
{
    const auto issue = missingName ? QStringLiteral("姓名为空") :
        invalidCell ? QStringLiteral("含无效单元格，请核对原表") : QStringLiteral("邮箱格式有误");
    return QStringLiteral("第 %1 行%2，请修正后再试。").arg(row).arg(issue);
}

// Map the existing validation result to actions without quoting the file or
// exception message. A single file can contain both financial statements.
inline QString Guidance(const QString& reason, const QString& fallback)
{
    const auto specific = FinancialImportFeedback::Guidance(reason);
    if (!specific.isEmpty()) return specific;
    if (reason == CustomerError::Repair() || reason.contains(QStringLiteral("程序组件不完整"))
            || reason.contains(QStringLiteral("运行组件缺失")) || reason.contains(QStringLiteral("未找到 Excel 解析组件")))
        return CustomerError::Repair();
    if (reason.contains(QStringLiteral("文件正被其他程序占用")))
        return QStringLiteral("文件正被其他程序占用，请在 Excel、WPS 或其他程序中关闭这份文件后重试。");
    if (reason.contains(QStringLiteral("请检查读取权限")))
        return QStringLiteral("无法读取文件，请检查读取权限或另存到可访问的位置。");
    if (reason.contains(QStringLiteral("所选发票包含不同企业")))
        return QStringLiteral("请核对进项的购买方和销项的销售方，每次只导入一家企业的发票。");
    if (reason.contains(QStringLiteral("报告期间不匹配")))
        return QStringLiteral("资产负债表与利润表的报告期间不同，请选择同一期间的两张报表。");
    if (reason.contains(QStringLiteral("报告期间缺失")))
        return QStringLiteral("未识别到完整的报告期间，请核对两张报表表头的日期。");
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
