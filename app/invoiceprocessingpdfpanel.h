#ifndef INVOICEPROCESSINGPDFPANEL_H
#define INVOICEPROCESSINGPDFPANEL_H

#include "workauthorization.h"
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QComboBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QCoreApplication>
#include <QDir>
#include <QProcess>
#include <QTimer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTemporaryDir>
#include <QTemporaryFile>
#include <QHideEvent>
#include <memory>

inline WorkAuthorization* InvoicePdfAuthorization(WorkAuthorization* authorization) {
#ifndef CAISHUI_ACCOUNT_CLIENT
    static WorkAuthorization localDevelopment(false);
    if (!authorization) return &localDevelopment;
#endif
    return authorization;
}

// The child process writes only into a private staging directory. Publication
// occurs on the UI thread after request identity and account authorization checks.
class InvoiceProcessingPdfPanel : public QWidget
{
public:
    explicit InvoiceProcessingPdfPanel(QWidget* parent = nullptr) : QWidget(parent) {
        setObjectName("invoicePdfPanel");
        auto* layout = new QVBoxLayout(this);
        auto* actions = new QHBoxLayout;
        select = new QPushButton(QStringLiteral("添加 PDF 票据"), this);
        clear = new QPushButton(QStringLiteral("清空列表"), this);
        cancel = new QPushButton(QStringLiteral("取消处理"), this);
        cancel->setEnabled(false);
        actions->addWidget(select); actions->addWidget(clear); actions->addStretch(); actions->addWidget(cancel);
        layout->addLayout(actions);
        table = new QTableWidget(0, 6, this);
        table->setObjectName("invoiceBatchFilesTable");
        table->setHorizontalHeaderLabels({QStringLiteral("序号"), QStringLiteral("文件类型"), QStringLiteral("文件名"), QStringLiteral("页数"), QStringLiteral("文件路径"), QStringLiteral("报销状态")});
        table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
        table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
        table->verticalHeader()->hide(); table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        table->setMinimumHeight(280); table->setMaximumHeight(360); layout->addWidget(table);
        auto* options = new QHBoxLayout;
        options->addWidget(new QLabel(QStringLiteral("合并打印版式"), this));
        sheets = new QComboBox(this);
        sheets->addItem(QStringLiteral("保留原页"), 1); sheets->addItem(QStringLiteral("每页两张"), 2); sheets->addItem(QStringLiteral("每页四张"), 4);
        orientation = new QComboBox(this); orientation->addItems({QStringLiteral("纵向"), QStringLiteral("横向")});
        merge = new QPushButton(QStringLiteral("生成合并 PDF"), this); merge->setEnabled(false);
        options->addWidget(sheets); options->addWidget(orientation); options->addStretch(); options->addWidget(merge); layout->addLayout(options);
        status = new QLabel(QStringLiteral("请选择 PDF 票据，每批最多 100 个文件、200 页。"), this);
        status->setObjectName("invoicePdfStatus"); status->setTextFormat(Qt::PlainText); status->setWordWrap(true); layout->addWidget(status);
        auto* limits = new QLabel(QStringLiteral("报销单、票据明细 Excel、OFD 转换尚未接入；报销状态未登记。合并按列表顺序保留页面内容，生成后可用 PDF 阅读器打印。"), this);
        limits->setWordWrap(true); layout->addWidget(limits);
        layout->addStretch();
        auto* authorizationTimer = new QTimer(this);
        authorizationTimer->setInterval(100);
        connect(authorizationTimer, &QTimer::timeout, this, [this] {
            if (process && !Allowed()) Cancel(QStringLiteral("账号授权已失效，已停止处理，未发布输出文件。"));
        });
        authorizationTimer->start();
        connect(select, &QPushButton::clicked, this, [this] {
            const QStringList added = QFileDialog::getOpenFileNames(this, QStringLiteral("选择 PDF 票据"), QString(), QStringLiteral("PDF (*.pdf)"));
            if (!added.isEmpty()) SetFiles(files + added);
        });
        connect(clear, &QPushButton::clicked, this, [this] { SetFiles({}); });
        connect(cancel, &QPushButton::clicked, this, [this] { Cancel(QStringLiteral("已取消，未发布输出文件。")); });
        connect(merge, &QPushButton::clicked, this, [this] {
            const QString path = QFileDialog::getSaveFileName(this, QStringLiteral("保存合并 PDF（请选择新文件名）"), QString(), QStringLiteral("PDF (*.pdf)"));
            if (!path.isEmpty()) StartMerge(path);
        });
    }
    ~InvoiceProcessingPdfPanel() { Stop(); }
    void SetAuthorization(WorkAuthorization* value) { authorization = value; }
    void SetWorkerPath(const QString& value) { workerPath = value; }
    void SetTimeout(int milliseconds) { timeoutMs = qMax(1, milliseconds); }
    void SetFiles(const QStringList& value) {
        Cancel(QString()); files = value; inspected = false; Refresh(); table->setRowCount(files.size());
        for (int row = 0; row < files.size(); ++row) {
            QFileInfo info(files.at(row));
            QStringList cells{QString::number(row + 1), info.suffix().toUpper(), info.fileName(), QStringLiteral("待检查"), info.absoluteFilePath(), QStringLiteral("未登记")};
            for (int col = 0; col < cells.size(); ++col) { auto* item = new QTableWidgetItem(cells.at(col)); item->setToolTip(cells.at(col)); table->setItem(row, col, item); }
        }
        if (files.isEmpty()) status->setText(QStringLiteral("列表已清空。")); else Start(QStringLiteral("inspect"));
    }
    void StartMerge(const QString& output) {
        if (!inspected || process) return;
        if (QFileInfo::exists(output) || QFileInfo(output).suffix().compare("pdf", Qt::CaseInsensitive)) { status->setText(QStringLiteral("请选择尚不存在的 PDF 文件名。")); return; }
        destination = output; Start(QStringLiteral("merge"));
    }
    void Cancel(const QString& message) { ++sequence; Stop(); Refresh(); if (!message.isEmpty()) status->setText(message); }
    bool IsBusy() const { return process != nullptr; }
protected:
    void hideEvent(QHideEvent* event) override { if (process) Cancel(QStringLiteral("已停止处理，未发布输出文件。")); QWidget::hideEvent(event); }
private:
    bool Allowed() const { return authorization && authorization->Allows(QStringLiteral("purchase-sales-invoices")); }
    bool Publish(const QString& source) {
        if (!Allowed() || QFileInfo::exists(destination)) return false;
        QFile input(source);
        QTemporaryFile target(destination + QStringLiteral(".XXXXXX"));
        if (!input.open(QIODevice::ReadOnly) || input.size() <= 0 || !target.open()) return false;
        while (!input.atEnd()) {
            const QByteArray bytes = input.read(1024 * 1024);
            if (!Allowed() || bytes.isEmpty() || target.write(bytes) != bytes.size()) return false;
        }
        if (!target.flush()) return false;
        target.close();
        if (!Allowed() || !target.rename(destination)) return false;
        target.setAutoRemove(false); return true;
    }
    void Refresh() { select->setEnabled(!process); clear->setEnabled(!files.isEmpty()); cancel->setEnabled(process); merge->setEnabled(inspected && !process); }
    void Stop() {
        if (process) { process->disconnect(this); process->kill(); process->waitForFinished(1000); process->deleteLater(); process = nullptr; }
        staging.reset();
    }
    void Start(const QString& operation) {
        if (process) return;
        if (!Allowed()) { status->setText(QStringLiteral("当前账号未授权票据处理，请重新登录后重试。")); return; }
        const QString executable = workerPath.isEmpty() ? QDir(QCoreApplication::applicationDirPath()).filePath("invoice-processing-pdf-worker.exe") : workerPath;
        if (!QFileInfo(executable).isFile()) { status->setText(QStringLiteral("PDF 处理组件缺失，请使用完整安装包。")); return; }
        staging.reset(new QTemporaryDir);
        if (!staging->isValid()) { status->setText(QStringLiteral("无法创建临时工作目录。")); staging.reset(); return; }
        const QString temporaryOutput = staging->filePath("merged.pdf");
        const quint64 id = ++sequence;
        QJsonArray inputs; for (const QString& path : files) inputs.append(path);
        QJsonObject request{{"schemaVersion", 1}, {"requestId", QString::number(id)}, {"operation", operation}, {"inputs", inputs}, {"output", temporaryOutput}, {"pagesPerSheet", sheets->currentData().toInt()}, {"landscape", orientation->currentIndex() == 1}};
        process = new QProcess(this); QProcess* current = process;
        connect(current, &QProcess::started, this, [current, request] { current->write(QJsonDocument(request).toJson(QJsonDocument::Compact)); current->closeWriteChannel(); });
        connect(current, &QProcess::errorOccurred, this, [this, id](QProcess::ProcessError error) {
            if (id == sequence && error == QProcess::FailedToStart) Cancel(QStringLiteral("PDF 处理组件无法启动。"));
        });
        connect(current, static_cast<void(QProcess::*)(int, QProcess::ExitStatus)>(&QProcess::finished), this, [this, current, id, operation, temporaryOutput](int code, QProcess::ExitStatus exitStatus) {
            if (id != sequence || current != process) return;
            const QJsonObject result = QJsonDocument::fromJson(current->readAllStandardOutput()).object();
            QString message;
            bool ok = Allowed() && exitStatus == QProcess::NormalExit && code == 0 && result.value("ok").toBool() && result.value("requestId").toString() == QString::number(id);
            if (!Allowed()) message = QStringLiteral("账号授权已失效，未发布输出文件。");
            else if (!ok) message = result.value("error").toString(QStringLiteral("PDF 处理失败或返回数据无效。"));
            else if (operation == "inspect") {
                const QJsonArray rows = result.value("files").toArray();
                ok = rows.size() == files.size();
                for (int row = 0; ok && row < rows.size(); ++row) ok = rows.at(row).toObject().value("pages").toInt() > 0;
                if (ok) { for (int row = 0; row < rows.size(); ++row) table->item(row, 3)->setText(QString::number(rows.at(row).toObject().value("pages").toInt())); inspected = true; }
                message = ok ? QStringLiteral("已检查 %1 个文件，共 %2 页。").arg(files.size()).arg(result.value("pages").toInt()) : QStringLiteral("PDF 页数返回无效。");
            } else {
                ok = Publish(temporaryOutput);
                message = ok ? QStringLiteral("已生成：%1").arg(destination) : QStringLiteral("保存失败：目录不可写或目标文件已存在。");
            }
            current->deleteLater(); process = nullptr; staging.reset(); Refresh(); status->setText(message);
        });
        QTimer::singleShot(timeoutMs, this, [this, id] { if (id == sequence && process) Cancel(QStringLiteral("处理超时，未发布输出文件。")); });
        status->setText(QStringLiteral("正在处理 PDF…")); Refresh();
        current->start(executable, QStringList());
    }
    WorkAuthorization* authorization = nullptr;
    QProcess* process = nullptr;
    std::unique_ptr<QTemporaryDir> staging;
    quint64 sequence = 0;
    int timeoutMs = 60000;
    bool inspected = false;
    QStringList files;
    QString destination, workerPath;
    QTableWidget* table;
    QLabel* status;
    QPushButton *select, *clear, *cancel, *merge;
    QComboBox *sheets, *orientation;
};
#endif
