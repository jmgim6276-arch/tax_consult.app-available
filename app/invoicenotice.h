#pragma once

#include <QMessageBox>
#include <QPushButton>

namespace InvoiceNotice {
inline QString Scope(bool purchase, bool sales)
{
    if (purchase != sales)
        return purchase ? QStringLiteral("进项分析") : QStringLiteral("销项分析");
    return QStringLiteral("进销项分析");
}

inline QString Action(bool purchase, bool sales)
{
    return QStringLiteral("生成%1报告").arg(Scope(purchase, sales));
}

// Only generated counts and guidance belong here, never raw invoice values.
inline bool Confirm(QWidget* owner, const QString& warning)
{
    if (warning.isEmpty()) return true;
    QMessageBox box(QMessageBox::Warning, QStringLiteral("请核对发票"), warning,
                    QMessageBox::Yes | QMessageBox::No, owner);
    box.setObjectName("invoiceReviewConfirmation");
    box.setTextFormat(Qt::PlainText);
    box.button(QMessageBox::No)->setText(QStringLiteral("返回核对"));
    box.button(QMessageBox::Yes)->setText(QStringLiteral("继续生成"));
    box.setDefaultButton(QMessageBox::No);
    box.setEscapeButton(QMessageBox::No);
    return box.exec() == QMessageBox::Yes;
}
}
