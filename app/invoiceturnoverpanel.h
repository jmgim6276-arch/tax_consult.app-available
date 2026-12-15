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
#include <QPointer>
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
// and authorization revision. Tests supply a destination to run without dialogs.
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
            if (process && !Current()) Fail(QStringLiteral("源文件或授权已改变，请重新生成。"));
            else if (!pendingOutput.isEmpty() && !window()->isMinimized()) SaveResult();
        });
        idle = new QTimer(this); idle->setSingleShot(true);
        connect(idle, &QTimer::timeout, this, [this] {
            if (process) Fail(QStringLiteral("长时间没有处理进展，生成超时。请检查源文件，或分批导入后重试。"));
        });
        Refresh();
    }
    ~InvoiceTurnoverPanel() { Stop(); }
    void SetFiles(const QStringList& value) {
        if (files == value) return;
        files = value;
        if (process) Fail(QStringLiteral("选择的文件已改变，请重新生成。"));
        else Cancel(QString());
    }
    void SetAuthorization(WorkAuthorization* value) {
        if (authorization == value) return;
        authorization = value;
        if (process) Fail(QStringLiteral("账号授权已改变，请重新生成。"));
        else Cancel(QString());
    }
    void SetRuntime(const QString& root, const QString& script) { runtime = root; worker = script; }
    void SetTimeout(int value) { timeoutMs = qMax(1, value); }
    bool IsBusy() const { return process != nullptr; }
    QString LastMessage() const { return message; }
    bool LastSucceeded() const { return succeeded; }
    void SetOptions(const QList<bool>& value) {
        if (value.size() != 6 || value == options) return;
        options = value;
        if (process) Fail(QStringLiteral("商品区分条件已改变，请重新生成。"));
        else Cancel(QString());
    }
    void Cancel(const QString& text) { ++sequence; Stop(); succeeded = false; message = text; Refresh(); }
    void Start(const QString& testDestination = QString()) {
        if (process) return;
        interactive = testDestination.isEmpty();
        succeeded = false;
        if (!Allowed()) { Fail(QStringLiteral("当前账号未授权票据处理。")); return; }
        if (files.size() != 2 || (files[0].isEmpty() && files[1].isEmpty())) { Fail(QStringLiteral("请至少选择一侧进销项文件。")); return; }
        const QDir base(runtime.isEmpty() ? QCoreApplication::applicationDirPath() : runtime);
        const QString python = base.filePath("runtime/python/python.exe");
        const QString script = worker.isEmpty() ? base.filePath("invoice-turnover-worker.py") : worker;
        const QString parser = base.filePath("excel-parser.exe");
        const QString sourceTemplate = base.filePath("invoice-turnover-template.xlsx");
        const QString reader = QFileInfo(script).dir().filePath("report-center-batch.py");
        if (!QFileInfo(python).isFile() || !QFileInfo(script).isFile() || !QFileInfo(reader).isFile()
                || !QFileInfo(parser).isFile() || !QFileInfo(sourceTemplate).isFile()) {
            Fail(QStringLiteral("商品周转组件不完整，请使用完整运行包。")); return;
        }
        staging.reset(new QTemporaryDir);
        if (!staging->isValid()) { Fail(QStringLiteral("无法创建临时目录，请检查磁盘空间和写入权限。")); return; }
        revision = authorization->Revision(); versions = Versions();
        const quint64 id = ++sequence;
        const QString output = staging->filePath("turnover.xlsx");
        QJsonArray dimensions; for (int i = 0; i < 4; ++i) dimensions.append(options[i]);
        QJsonObject request{{"requestId", QString::number(id)}, {"files", QJsonArray::fromStringList(files)},
            {"parser", parser}, {"template", sourceTemplate}, {"output", output}, {"progress", true},
            {"dimensions", dimensions}, {"purchaseOnly", options[4]}, {"salesOnly", options[5]}};
        process = new QProcess(this); QProcess* current = process;
        current->setStandardErrorFile(QProcess::nullDevice());
        result = QJsonObject();
        connect(current, &QProcess::readyReadStandardOutput, this, [this, current, id] {
            if (id == sequence && process == current && !ReadMessages(current, id, false))
                Fail(QStringLiteral("商品周转组件返回异常，请重新生成。"));
        });
        connect(current, &QProcess::started, this, [current, request] {
            current->write(QJsonDocument(request).toJson(QJsonDocument::Compact) + '\n'); current->closeWriteChannel();
        });
        connect(current, &QProcess::errorOccurred, this, [this, id](QProcess::ProcessError error) {
            if (id == sequence && error == QProcess::FailedToStart) Fail(QStringLiteral("商品周转组件无法启动，请检查安装是否完整。"));
        });
        connect(current, static_cast<void(QProcess::*)(int, QProcess::ExitStatus)>(&QProcess::finished), this,
            [this, current, id, output, testDestination](int code, QProcess::ExitStatus status) {
                if (id != sequence || process != current) return;
                idle->stop();
                if (!Current()) { Fail(QStringLiteral("源文件或授权已改变，未保存文件。")); return; }
                if (!ReadMessages(current, id, true) || status != QProcess::NormalExit
                        || code || result.value("status").toString() != "ok") {
                    Fail(result.value("message").toString(QStringLiteral("商品周转导出失败，请检查文件后重试。")));
                    return;
                }
                pendingOutput = output;
                pendingDestination = testDestination;
                if (window()->isMinimized()) {
                    message = QStringLiteral("已生成，等待保存");
                    generate->setText(message);
                    generate->setToolTip(message);
                } else {
                    SaveResult();
                }
            });
        message = QStringLiteral("正在生成商品周转 Excel…"); Refresh();
        timer->start(); idle->start(timeoutMs);
        current->start(python, {"-I", "-B", "-S", script});
    }
protected:
    void hideEvent(QHideEvent* event) override {
        // The window manager sends spontaneous hides for minimized children.
        // Only explicit page navigation invalidates an active request.
        if (process && !event->spontaneous()) {
            Cancel(QStringLiteral("离开页面已停止生成，请重新生成。"));
            generate->setText(QStringLiteral("已停止，点击重新生成"));
        }
        QWidget::hideEvent(event);
    }
private:
    void SaveResult() {
        // Neither a minimized window nor time spent in the chooser counts as
        // worker inactivity. The chooser may run a nested event loop.
        timer->stop();
        const quint64 id = sequence;
        const QPointer<InvoiceTurnoverPanel> guard(this);
        QString destination = pendingDestination;
        if (destination.isEmpty()) destination = QFileDialog::getSaveFileName(this, QStringLiteral("保存商品周转 Excel（请使用新文件名）"),
            QStringLiteral("商品转售进销存结果导出_%1.xlsx").arg(QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss")), QStringLiteral("Excel (*.xlsx)"));
        if (!guard || id != sequence) return;
        if (destination.isEmpty()) { Cancel(QStringLiteral("已取消保存。")); return; }
        if (!destination.endsWith(".xlsx", Qt::CaseInsensitive)) destination += ".xlsx";
        if (!Publish(pendingOutput, destination)) {
            if (!Current()) Fail(QStringLiteral("源文件或授权已改变，请重新生成。"));
            else if (QFileInfo::exists(destination)) Fail(QStringLiteral("该文件已存在，请使用新文件名保存。"));
            else Fail(QStringLiteral("保存失败，请检查磁盘空间或换到可写目录后重试。"));
            return;
        }
        Cancel(QStringLiteral("已生成商品周转 Excel：%1").arg(destination));
        succeeded = true;
        if (interactive) QMessageBox::information(this, QStringLiteral("商品周转分析"), message);
    }
    // Progress lines can arrive split between reads or together with the final
    // result. Only a single terminal message belonging to this request is valid.
    bool ReadMessages(QProcess* current, quint64 id, bool finished) {
        const int maxLine = 64 * 1024;
        while (current->canReadLine() || (finished && current->bytesAvailable())) {
            const QByteArray line = current->readLine(maxLine + 2);
            if (line.isEmpty() || line.size() > maxLine || !result.isEmpty()) return false;
            const auto item = QJsonDocument::fromJson(line).object();
            if (item.value("requestId").toString() != QString::number(id)) return false;
            const auto status = item.value("status").toString();
            if (status == "ok" || status == "error") {
                result = item;
                continue;
            }
            const auto stage = item.value("stage").toString();
            const int rows = item.value("rows").toInt(-1);
            if (status != "progress" || rows < 0) return false;
            QString text;
            if (stage == "read") text = QStringLiteral("读取 %1 行").arg(rows);
            else if (stage == "group") text = QStringLiteral("汇总 %1 行").arg(rows);
            else if (stage == "write") text = QStringLiteral("写入 %1 组").arg(rows);
            else return false;
            if (message != text) {
                if (!finished) idle->start(timeoutMs);
                message = text;
                generate->setText(text);
                generate->setToolTip(text);
            }
        }
        return current->bytesAvailable() <= maxLine && (!finished || !result.isEmpty());
    }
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
        timer->stop(); idle->stop();
        pendingOutput.clear(); pendingDestination.clear();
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
    void Fail(const QString& text) {
        Cancel(text);
        if (interactive) {
            auto* alert = new QMessageBox(QMessageBox::Information, QStringLiteral("商品周转分析"), text, QMessageBox::Ok, this);
            alert->setAttribute(Qt::WA_DeleteOnClose);
            alert->setTextFormat(Qt::PlainText);
            alert->open();
        }
    }
    void Refresh() {
        generate->setEnabled(!process && files.size() == 2 && (!files[0].isEmpty() || !files[1].isEmpty()));
        generate->setText(process ? QStringLiteral("正在生成…") : QStringLiteral("生成商品周转分析报告"));
        generate->setToolTip(message); cancel->setVisible(process != nullptr); settings->setVisible(!process);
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
    QTimer *timer=nullptr, *idle=nullptr;
    QJsonObject result;
    WorkAuthorization* authorization = nullptr;
    QProcess* process = nullptr;
    std::unique_ptr<QTemporaryDir> staging;
    QStringList files, versions;
    QList<bool> options{true, true, true, true, true, true};
    QString runtime, worker, message, pendingOutput, pendingDestination;
    quint64 sequence = 0, revision = 0;
    int timeoutMs = 5 * 60 * 1000;
    bool succeeded = false, interactive = false;
    QPushButton *generate, *settings, *cancel;
};
#endif
