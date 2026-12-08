#ifndef INVOICETURNOVERPANEL_H
#define INVOICETURNOVERPANEL_H

#include "workauthorization.h"
#include <QWidget>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDialog>
#include <QDialogButtonBox>
#include <QCheckBox>
#include <QLabel>
#include <QFileDialog>
#include <QFileInfo>
#include <QDateTime>
#include <QCoreApplication>
#include <QProcess>
#include <QTimer>
#include <QTemporaryDir>
#include <QTemporaryFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QMessageBox>
#include <QHideEvent>
#include <memory>

// Owns the isolated worker and publishes only after revalidating the same input
// and authorization revision. Test destinations bypass only the save dialog.
class InvoiceTurnoverPanel : public QWidget
{
public:
    explicit InvoiceTurnoverPanel(QWidget* parent = nullptr) : QWidget(parent) {
        auto* row = new QHBoxLayout(this); row->setContentsMargins(0, 0, 0, 0); row->setSpacing(4);
        generate = new QPushButton(QStringLiteral("生成商品周转分析报告"), this);
        generate->setObjectName("invoiceTurnoverReport"); generate->setMinimumHeight(34);
        settings = new QPushButton(QStringLiteral("设置"), this); settings->setObjectName("invoiceTurnoverSettings");
        settings->setToolTip(QStringLiteral("商品区分条件及单侧商品展示设置"));
        cancel = new QPushButton(QStringLiteral("取消"), this); cancel->hide();
        row->addWidget(generate); row->addWidget(settings); row->addWidget(cancel);
        connect(generate, &QPushButton::clicked, this, [this] { Start(); });
        connect(cancel, &QPushButton::clicked, this, [this] { Cancel(QStringLiteral("已取消，未保存文件。")); });
        connect(settings, &QPushButton::clicked, this, [this] { ShowSettings(); });
        timer = new QTimer(this); timer->setInterval(100);
        connect(timer, &QTimer::timeout, this, [this] {
            if (process && !Current()) Cancel(QStringLiteral("文件或授权已改变，请重新生成。"));
        }); Refresh();
    }
    ~InvoiceTurnoverPanel() { Stop(); }
    void SetFiles(const QStringList& value) { if (files != value) { Cancel(QString()); files = value; Refresh(); } }
    void SetAuthorization(WorkAuthorization* value) { if (authorization != value) Cancel(QString()); authorization = value; }
    void SetRuntime(const QString& root, const QString& script) { runtime = root; worker = script; }
    void SetTimeout(int value) { timeoutMs = qMax(1, value); }
    bool IsBusy() const { return process != nullptr; }
    QString LastMessage() const { return message; }
    bool LastSucceeded() const { return succeeded; }
    void SetOptions(const QList<bool>& value) { if (value.size() == 6 && value != options) { Cancel(QString()); options = value; } }
    void Cancel(const QString& text) { ++sequence; Stop(); succeeded = false; message = text; Refresh(); }
    void Start(const QString& testDestination = QString()) {
        if (process) return;
        succeeded = false;
        if (!Allowed()) { FinishMessage(QStringLiteral("当前账号未授权票据处理。")); return; }
        if (files.size() != 2 || (files[0].isEmpty() && files[1].isEmpty())) { FinishMessage(QStringLiteral("请至少选择一侧进销项文件。")); return; }
        const QDir base(runtime.isEmpty() ? QCoreApplication::applicationDirPath() : runtime);
        const QString python = base.filePath("runtime/python/python.exe");
        const QString script = worker.isEmpty() ? base.filePath("invoice-turnover-worker.py") : worker;
        const QString parser = base.filePath("excel-parser.exe");
        const QString sourceTemplate = base.filePath("invoice-turnover-template.xlsx");
        if (!QFileInfo::exists(python) || !QFileInfo::exists(script) || !QFileInfo::exists(parser) || !QFileInfo::exists(sourceTemplate)) {
            FinishMessage(QStringLiteral("商品周转组件不完整，请使用完整运行包。")); return;
        }
        staging.reset(new QTemporaryDir);
        if (!staging->isValid()) { Cancel(QStringLiteral("无法创建临时目录。")); return; }
        revision = authorization->Revision(); versions = Versions();
        const quint64 id = ++sequence;
        const QString output = staging->filePath("turnover.xlsx");
        QJsonArray dimensions; for (int i = 0; i < 4; ++i) dimensions.append(options[i]);
        QJsonObject request{{"requestId", QString::number(id)}, {"files", QJsonArray::fromStringList(files)},
            {"parser", parser}, {"template", sourceTemplate}, {"output", output},
            {"dimensions", dimensions}, {"purchaseOnly", options[4]}, {"salesOnly", options[5]}};
        process = new QProcess(this); QProcess* current = process;
        connect(current, &QProcess::started, this, [current, request] {
            current->write(QJsonDocument(request).toJson(QJsonDocument::Compact) + '\n'); current->closeWriteChannel();
        });
        connect(current, &QProcess::errorOccurred, this, [this, id](QProcess::ProcessError error) {
            if (id == sequence && error == QProcess::FailedToStart) Cancel(QStringLiteral("商品周转组件无法启动。"));
        });
        connect(current, static_cast<void(QProcess::*)(int, QProcess::ExitStatus)>(&QProcess::finished), this,
            [this, current, id, output, testDestination](int code, QProcess::ExitStatus status) {
                if (id != sequence || process != current) return;
                const QJsonObject result = QJsonDocument::fromJson(current->readAllStandardOutput()).object();
                if (!Current()) { Cancel(QStringLiteral("文件或授权已改变，未保存文件。")); return; }
                if (status != QProcess::NormalExit || code || result.value("status").toString() != "ok"
                        || result.value("requestId").toString() != QString::number(id)) {
                    const QString detail = result.value("message").toString(QStringLiteral("商品周转导出失败。"));
                    Cancel(detail);
                    if (testDestination.isEmpty()) QMessageBox::information(this, QStringLiteral("商品周转分析"), detail);
                    return;
                }
                QString destination = testDestination;
                if (destination.isEmpty()) destination = QFileDialog::getSaveFileName(this, QStringLiteral("保存商品周转 Excel（请使用新文件名）"),
                    QStringLiteral("商品转售进销存结果导出.xlsx"), QStringLiteral("Excel (*.xlsx)"));
                // A nested save dialog may deliver cancellation, file changes or
                // expiry, so the request must be checked again before publication.
                if (id != sequence || process != current) return;
                if (destination.isEmpty()) { Cancel(QStringLiteral("已取消保存。")); return; }
                if (!destination.endsWith(".xlsx", Qt::CaseInsensitive)) destination += ".xlsx";
                const bool ok = Current() && Publish(output, destination);
                Cancel(ok ? QStringLiteral("已生成商品周转 Excel：%1").arg(destination)
                          : QStringLiteral("保存失败：文件或授权已改变，目标已存在，或目录不可写。"));
                succeeded = ok;
                if (testDestination.isEmpty()) QMessageBox::information(this, QStringLiteral("商品周转分析"), message);
            });
        QTimer::singleShot(timeoutMs, this, [this, id] { if (id == sequence && process) Cancel(QStringLiteral("处理超时，未保存文件。")); });
        message = QStringLiteral("正在生成商品周转 Excel…"); Refresh();
        timer->start();
        current->start(python, {"-I", "-B", "-S", script});
    }
protected:
    void hideEvent(QHideEvent* event) override { if (process) Cancel(QStringLiteral("已停止生成。")); QWidget::hideEvent(event); }
private:
    bool Allowed() const { return authorization && authorization->Allows(QStringLiteral("purchase-sales-invoices")); }
    QStringList Versions() const {
        QStringList result;
        for (const QString& path : files) {
            QFileInfo info(path); result << (path.isEmpty() ? QString() : info.absoluteFilePath() + ':' + QString::number(info.size()) + ':' + QString::number(info.lastModified().toMSecsSinceEpoch()));
        }
        return result;
    }
    bool Current() const { return Allowed() && authorization->Revision() == revision && Versions() == versions; }
    bool Publish(const QString& source, const QString& destination) {
        if (!Current() || QFileInfo::exists(destination)) return false;
        QFile input(source); QTemporaryFile target(destination + ".XXXXXX");
        if (!input.open(QIODevice::ReadOnly) || input.size() <= 0 || !target.open()) return false;
        while (!input.atEnd()) {
            const QByteArray bytes = input.read(1024 * 1024);
            if (!Current() || bytes.isEmpty() || target.write(bytes) != bytes.size()) return false;
        }
        if (!target.flush()) return false;
        target.close();
        if (!Current() || !target.rename(destination)) return false;
        target.setAutoRemove(false); return true;
    }
    void Stop() {
        if (process) {
            process->disconnect(this);
            if (process->state() != QProcess::NotRunning) {
#ifdef Q_OS_WIN
                // Stop only this owned worker and its parser child, never a name.
                const qint64 pid = process->processId();
                if (pid > 0) {
                    QProcess terminator;
                    terminator.start(QDir(QString::fromLocal8Bit(qgetenv("SystemRoot"))).filePath("System32/taskkill.exe"),
                        {"/PID", QString::number(pid), "/T", "/F"});
                    terminator.waitForFinished(3000);
                }
#endif
                process->kill(); process->waitForFinished(1000);
            }
            process->deleteLater(); process = nullptr;
        }
        staging.reset();
    }
    void FinishMessage(const QString& text) { message = text; generate->setToolTip(message); QMessageBox::information(this, QStringLiteral("商品周转分析"), text); }
    void Refresh() {
        if(!process && timer)timer->stop();
        generate->setEnabled(!process && files.size() == 2 && (!files[0].isEmpty() || !files[1].isEmpty()));
        generate->setText(process ? QStringLiteral("正在生成…") : QStringLiteral("生成商品周转分析报告"));
        generate->setToolTip(message); cancel->setVisible(process != nullptr);
    }
    void ShowSettings() {
        QDialog dialog(this); dialog.setWindowTitle(QStringLiteral("商品区分条件设置"));
        auto* layout = new QVBoxLayout(&dialog);
        auto* help = new QLabel(QStringLiteral("勾选用于区分不同商品的条件（至少一项）。"), &dialog); layout->addWidget(help);
        const QStringList labels{QStringLiteral("商品／货物或应税劳务名称"), QStringLiteral("规格型号"), QStringLiteral("单位"), QStringLiteral("单价"),
            QStringLiteral("展示只发生进项、未发生销项的商品"), QStringLiteral("展示只发生销项、未发生进项的商品")};
        QList<QCheckBox*> checks;
        for (int i = 0; i < labels.size(); ++i) { auto* box = new QCheckBox(labels[i], &dialog); box->setChecked(options[i]); checks << box; layout->addWidget(box); }
        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog); layout->addWidget(buttons);
        buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("确定")); buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));
        connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
        connect(buttons, &QDialogButtonBox::accepted, &dialog, [&] {
            bool selected = false; for (int i = 0; i < 4; ++i) selected |= checks[i]->isChecked();
            if (selected) dialog.accept(); else QMessageBox::information(&dialog, QStringLiteral("商品区分条件"), QStringLiteral("请至少选择一项。"));
        });
        if (dialog.exec() == QDialog::Accepted) { QList<bool> value; for (auto* box : checks) value << box->isChecked(); SetOptions(value); }
    }
    QTimer* timer=nullptr;
    WorkAuthorization* authorization = nullptr;
    QProcess* process = nullptr;
    std::unique_ptr<QTemporaryDir> staging;
    QStringList files, versions;
    QList<bool> options{true, true, true, true, true, true};
    QString runtime, worker, message;
    quint64 sequence = 0, revision = 0;
    int timeoutMs = 90000;
    bool succeeded = false;
    QPushButton *generate, *settings, *cancel;
};
#endif
