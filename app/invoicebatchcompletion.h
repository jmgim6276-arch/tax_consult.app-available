#pragma once
#include <QMessageBox>
#include <QPushButton>
#include <QTimer>
#include <functional>

// Shared only by the four invoice batch output actions. Call after publication.
inline QMessageBox* InvoiceBatchAskOpen(QWidget* parent, const QString& output,
    const std::function<bool()>& current, const std::function<void()>& open)
{
    if (!current()) return nullptr;
    auto* box = new QMessageBox(QMessageBox::Information, QStringLiteral("生成完成"),
        QStringLiteral("内容已生成，是否现在打开查看？"), QMessageBox::Yes | QMessageBox::No, parent);
    box->setObjectName("invoiceBatchCompletionPrompt");
    box->setInformativeText(output);
    box->button(QMessageBox::Yes)->setText(QStringLiteral("打开查看"));
    box->button(QMessageBox::No)->setText(QStringLiteral("暂不查看"));
    box->setDefaultButton(QMessageBox::Yes);
    box->setEscapeButton(QMessageBox::No);
    box->setAttribute(Qt::WA_DeleteOnClose);
    QObject::connect(box, &QDialog::finished, box, [current, open](int choice) {
        if (choice == QMessageBox::Yes && current()) open();
    });
    auto* timer = new QTimer(box);
    QObject::connect(timer, &QTimer::timeout, box, [box, current] { if (!current()) box->reject(); });
    timer->start(100);
    box->setWindowModality(Qt::WindowModal); box->show();
    return box;
}
