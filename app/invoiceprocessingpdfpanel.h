#ifndef INVOICEPROCESSINGPDFPANEL_H
#define INVOICEPROCESSINGPDFPANEL_H

#include "pdfhelperpaths.h"
#include "inputfeedback.h"
#include "customererror.h"
#include "invoicenotice.h"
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
#include <QPointer>
#include "invoicebatchcompletion.h"
#include "invoicebatchtasks.h"
#include "invoicebatchdialogs.h"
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
#include <QGroupBox>
#include <QRadioButton>
#include <QButtonGroup>
#include <QCheckBox>
#include <QHideEvent>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QUrl>
#include <QProgressBar>
#include <QDesktopServices>
#include <QHash>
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
        tasks = new InvoiceBatchTasks(this);
        reimbursementOptions.insert("date",QDate::currentDate().toString("yyyy-MM-dd"));
        reimbursementOptions.insert("format","xlsx");reimbursementOptions.insert("landscape",true);
        setObjectName("invoicePdfPanel");
        setAcceptDrops(true);
        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins(8, 8, 8, 8);
        layout->setSpacing(8);
        auto* heading = new QLabel(QStringLiteral("电子票据批量处理"), this);
        layout->addWidget(heading);
        auto* actions = new QHBoxLayout;
        select = new QPushButton(QStringLiteral("选择电子发票文件（支持多选）"), this);
        clear = new QPushButton(QStringLiteral("清空列表"), this);
        cancel = new QPushButton(QStringLiteral("取消处理"), this);
        cancel->setEnabled(false);
        actions->addWidget(select);
        auto* selectionHelp = new QLabel(QStringLiteral("Ctrl+A 全选，Ctrl+单击多选 PDF 文件"), this);
        actions->addWidget(selectionHelp, 1); actions->addWidget(clear); actions->addWidget(cancel);
        layout->addLayout(actions);
        auto* queueActions = new QHBoxLayout;
        remove = new QPushButton(QStringLiteral("移除所选"), this);
        up = new QPushButton(QStringLiteral("上移"), this);
        down = new QPushButton(QStringLiteral("下移"), this);
        remove->setObjectName("invoiceBatchRemove"); up->setObjectName("invoiceBatchUp"); down->setObjectName("invoiceBatchDown");
        queueActions->addWidget(remove); queueActions->addWidget(up); queueActions->addWidget(down);
        queueActions->addWidget(new QLabel(QStringLiteral("支持拖入文件；按列表顺序合并，重复文件默认保留。"), this), 1);
        layout->addLayout(queueActions);
        table = new QTableWidget(0, 6, this);
        table->setObjectName("invoiceBatchFilesTable");
        table->setHorizontalHeaderLabels({QStringLiteral("合并 / 序号"), QStringLiteral("文件类型"), QStringLiteral("文件名"), QStringLiteral("页数"), QStringLiteral("文件路径"), QStringLiteral("检查状态")});
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setSelectionMode(QAbstractItemView::ExtendedSelection);
        table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
        table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
        table->verticalHeader()->hide(); table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        table->setMinimumHeight(120); table->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Ignored); layout->addWidget(table, 1);
        auto* groups = new QHBoxLayout;
        groups->setSpacing(8);
        auto* mergeGroup = new QGroupBox(QStringLiteral("智能合并打印"), this);
        mergeGroup->setObjectName("invoiceBatchMergeGroup");
        auto* mergeLayout = new QVBoxLayout(mergeGroup);
        mergeLayout->setSpacing(4);
        mergeLayout->addWidget(new QLabel(QStringLiteral("合并方式："), mergeGroup));
        sheets = new QComboBox(this);
        sheets->addItem(QStringLiteral("保留原页"), 1); sheets->addItem(QStringLiteral("每页两张"), 2); sheets->addItem(QStringLiteral("每页四张"), 4);
        sheets->hide();
        const QStringList modes{QStringLiteral("保留原页面尺寸"), QStringLiteral("每2页合并至1张 A4"), QStringLiteral("每4页合并至1张 A4")};
        for (int index = 0; index < modes.size(); ++index) {
            auto* radio = new QRadioButton(modes.at(index), mergeGroup);
            radio->setChecked(index == 0);
            connect(radio, &QRadioButton::clicked, this, [this, index] { sheets->setCurrentIndex(index); });
            mergeLayout->addWidget(radio);
        }
        orientation = new QComboBox(this); orientation->addItems({QStringLiteral("纵向"), QStringLiteral("横向")});
        orientation->setEnabled(false);
        connect(sheets, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, [this](int index) { orientation->setEnabled(index != 0); });
        auto* paperRow = new QHBoxLayout;
        paperRow->addWidget(new QLabel(QStringLiteral("纸张方向："), mergeGroup)); paperRow->addWidget(orientation);
        mergeLayout->addLayout(paperRow);
        smartCrop = new QCheckBox(QStringLiteral("智能裁去外围空白"), mergeGroup);
        smartCrop->setObjectName("invoiceBatchSmartCrop");
        smartCrop->setToolTip(QStringLiteral("默认保留原页。开启后检查全部可见像素，并交叉核对对象与文字边界；旋转、批注、边界不明或超出资源上限时保留原页并提示。"));
        mergeLayout->addWidget(smartCrop);
        mergeLayout->addStretch();
        merge = new QPushButton(QStringLiteral("生成合并文件"), this); merge->setEnabled(false); mergeLayout->addWidget(merge);
        groups->addWidget(mergeGroup, 1);
        auto* reimbursementGroup=new QGroupBox(QStringLiteral("一键生成报销单"),this);reimbursementGroup->setObjectName("invoiceBatchReimbursementGroup");auto* reimbursementLayout=new QVBoxLayout(reimbursementGroup);
        auto* directionRow=new QHBoxLayout;auto* directionGroup=new QButtonGroup(this);
        for(int i=0;i<2;++i){auto* radio=new QRadioButton(i==0?QStringLiteral("横向排版"):QStringLiteral("纵向排版"),reimbursementGroup);radio->setObjectName(i==0?"invoiceReimbursementLandscape":"invoiceReimbursementPortrait");directionGroup->addButton(radio);radio->setChecked(i==0);directionRow->addWidget(radio);connect(radio,&QRadioButton::clicked,this,[this,i]{reimbursementOptions.insert("landscape",i==0);});}reimbursementLayout->addLayout(directionRow);
        reimbursementSettingsButton=new QPushButton(QStringLiteral("报销单信息设置"));reimbursementLayout->addWidget(reimbursementSettingsButton);
        auto* summary=new QCheckBox(QStringLiteral("显示每张发票概要"));summary->setChecked(true);reimbursementLayout->addWidget(summary);connect(summary,&QCheckBox::toggled,this,[this](bool checked){reimbursementOptions.insert("summaries",checked);});
        auto* formatGroup=new QButtonGroup(this);
        for(int i=0;i<2;++i){auto* radio=new QRadioButton(i==0?QStringLiteral("Excel 报销单"):QStringLiteral("PDF 报销单（附发票）"),reimbursementGroup);radio->setObjectName(i==0?"invoiceReimbursementXlsx":"invoiceReimbursementPdf");formatGroup->addButton(radio);radio->setChecked(i==0);reimbursementLayout->addWidget(radio);connect(radio,&QRadioButton::clicked,this,[this,i]{reimbursementOptions.insert("format",i==0?"xlsx":"pdf");});}
        reimbursementLayout->addStretch();reimbursementButton=new QPushButton(QStringLiteral("生成报销单"));reimbursementLayout->addWidget(reimbursementButton);
        reimbursed=new QCheckBox(QStringLiteral("本批已报销（人工登记）"));reimbursementLayout->addWidget(reimbursed);groups->addWidget(reimbursementGroup,1);
        connect(reimbursementSettingsButton,&QPushButton::clicked,this,[this]{InvoiceBatchReimbursementSettings(this,reimbursementOptions);});
        connect(reimbursementButton,&QPushButton::clicked,this,[this]{Recognize("reimbursement");});
        auto* excelGroup = new QGroupBox(QStringLiteral("全量导出 Excel"),this);excelGroup->setObjectName("invoiceBatchExcelGroup");
        auto* excelLayout = new QVBoxLayout(excelGroup);excelLayout->setSpacing(4);
        for(int i=0;i<3;++i){auto* button=new QPushButton(QStringList{QStringLiteral("传统电票（29项）设置"),QStringLiteral("数电票（19项）设置"),QStringLiteral("自定义列设置")}.at(i));excelSettingsButtons.append(button);excelLayout->addWidget(button);connect(button,&QPushButton::clicked,this,[this,i]{InvoiceBatchExcelSettings(this,excelOptions,i);});}
        auto* itemGroup=new QButtonGroup(this);
        for(int i=0;i<2;++i){auto* radio=new QRadioButton(i==0?QStringLiteral("导出全部商品"):QStringLiteral("只导出首项商品"),excelGroup);radio->setObjectName(i==0?"invoiceExcelAllItems":"invoiceExcelFirstItem");itemGroup->addButton(radio);radio->setChecked(i==0);excelLayout->addWidget(radio);connect(radio,&QRadioButton::clicked,this,[this,i]{excelOptions.insert("allItems",i==0);});}
        excelLayout->addStretch();excelButton=new QPushButton(QStringLiteral("导出 Excel"));excelLayout->addWidget(excelButton);groups->addWidget(excelGroup,1);
        reviewButton=new QPushButton(QStringLiteral("修正识别信息（可选）"),this);queueActions->insertWidget(3,reviewButton);connect(reviewButton,&QPushButton::clicked,this,[this]{Recognize(QString());});
        connect(excelButton,&QPushButton::clicked,this,[this]{Recognize("excel");});
        auto* convertGroup=new QGroupBox(QStringLiteral("批量转格式"),this);convertGroup->setObjectName("invoiceBatchConvertGroup");auto* convertLayout=new QVBoxLayout(convertGroup);
        imageSize=new QComboBox;imageSize->addItems({QStringLiteral("大尺寸 · 宽2382像素"),QStringLiteral("小尺寸 · 宽1191像素")});convertLayout->addWidget(imageSize);
        imageFormat=new QComboBox;imageFormat->addItems({"PNG","JPEG"});convertLayout->addWidget(imageFormat);
        imageCrop=new QCheckBox(QStringLiteral("裁去图片外围空白"));imageCrop->setChecked(true);convertLayout->addWidget(imageCrop);convertLayout->addStretch();
        imageButton=new QPushButton(QStringLiteral("全部转图片"));convertLayout->addWidget(imageButton);ofdButton=new QPushButton(QStringLiteral("OFD 格式转 PDF"));ofdButton->setEnabled(false);convertLayout->addWidget(ofdButton);groups->addWidget(convertGroup,1);
        connect(imageButton,&QPushButton::clicked,this,[this]{ConvertImages();});
        connect(ofdButton,&QPushButton::clicked,this,[this]{ConvertOfd();});
        layout->addLayout(groups);
        status = new QLabel(QStringLiteral("请选择 PDF 票据，每批最多 100 个文件、200 页。"), this);
        status->setObjectName("invoicePdfStatus"); status->setTextFormat(Qt::PlainText); status->setWordWrap(true); layout->addWidget(status);
        // Operational feedback stays above the list; no persistent generated-file area.
        layout->removeWidget(status);layout->insertWidget(3,status);
        progress=new QProgressBar(this);progress->setObjectName("invoiceBatchProgress");progress->setRange(0,1);progress->setValue(0);progress->hide();layout->insertWidget(4,progress);
        connect(select, &QPushButton::clicked, this, [this] {
            const QStringList added = QFileDialog::getOpenFileNames(this, QStringLiteral("选择 PDF 票据"), QString(), QStringLiteral("PDF (*.pdf)"));
            if (!added.isEmpty()) SetFiles(files + added);
        });
        connect(clear, &QPushButton::clicked, this, [this] { SetFiles({}); });
        connect(remove, &QPushButton::clicked, this, [this] {
            QStringList retained; QList<bool> choices;
            for (int row = 0; row < files.size(); ++row) if (!table->selectionModel()->isRowSelected(row, QModelIndex())) { retained.append(files.at(row)); choices.append(included.at(row)); }
            SetQueue(retained, choices);
        });
        connect(table, &QTableWidget::itemChanged, this, [this](QTableWidgetItem* item) {
            if (changingRows || item->column() != 0 || !inspected) return;
            included[item->row()] = item->checkState() == Qt::Checked;
            // A merge-only selection change must not discard financial edits or
            // cancel an independent reimbursement/Excel/image snapshot.
            if(process)Cancel(QString());else Refresh();
            if(!tasks->Busy())status->setText(SelectionSummary());
        });
        connect(up, &QPushButton::clicked, this, [this] { MoveSelected(-1); });
        connect(down, &QPushButton::clicked, this, [this] { MoveSelected(1); });
        connect(cancel, &QPushButton::clicked, this, [this] { Cancel(QString()); });
        connect(merge, &QPushButton::clicked, this, [this] {
            const QString path = QFileDialog::getSaveFileName(this, QStringLiteral("保存合并 PDF（请选择新文件名）"), QString(), QStringLiteral("PDF (*.pdf)"));
            if (!path.isEmpty()) StartMerge(path);
        });
    }
    ~InvoiceProcessingPdfPanel() { Stop(); }
    void SetAuthorization(WorkAuthorization* value) {
        if (authorization != value) { Cancel(QStringLiteral("账号授权已变更，请重新处理。"));batchRecords=QJsonArray();reimbursed->setChecked(false); }
        QObject::disconnect(authorizationChanged);
        authorization = value;
        if(value)authorizationChanged=value->Watch(this,[this] {
            if(process && !JobAuthorized())StopWithFailure(QStringLiteral("账号授权已失效，请重新登录后再试。"));
            Refresh();
        });
        Refresh();
    }
    void SetWorkerPath(const QString& value) { workerPath = value; }
    void SetBatchRuntime(const QString& value) { tasks->SetRuntime(value); }
    void SetTimeout(int milliseconds) { timeoutMs = qMax(1, milliseconds); }
    void SetFiles(const QStringList& value) {
        if (value.size() > 100) {
            status->setText(QStringLiteral("每批最多 100 个 PDF 文件，请分批添加。当前列表保持不变。"));
            InputFeedback::Show(this, status->text());
            return;
        }
        QHash<QString, QList<bool>> previous;
        for (int i = 0; i < files.size(); ++i) previous[files.at(i)].append(included.at(i));
        QList<bool> choices;
        for (const QString& path : value) choices.append(previous[path].isEmpty() ? true : previous[path].takeFirst());
        SetQueue(value, choices);
    }
    void SetQueue(const QStringList& value, const QList<bool>& choices) {
        changingRows = true; inspected = false;
        Cancel(QString()); batchRecords=QJsonArray(); reimbursed->setChecked(false); files = value; included = choices; hashes = QJsonArray(); pageCounts.clear(); fileBytes.clear();
        lastOutput.clear();
        Refresh(); table->setRowCount(files.size());
        for (int row = 0; row < files.size(); ++row) {
            QFileInfo info(files.at(row));
            QStringList cells{QString::number(row + 1), info.suffix().toUpper(), info.fileName(), QStringLiteral("待检查"), info.absoluteFilePath(), QStringLiteral("未登记")};
            for (int col = 0; col < cells.size(); ++col) { auto* item = new QTableWidgetItem(cells.at(col)); item->setToolTip(cells.at(col)); table->setItem(row, col, item); }
            table->item(row, 0)->setFlags(table->item(row, 0)->flags() & ~Qt::ItemIsUserCheckable);
        }
        changingRows = false;
        if (files.isEmpty()) status->clear(); else Start(QStringLiteral("inspectBatch"));
    }
    void StartMerge(const QString& output) {
        if (!CanMerge() || IsBusy()) { if (!IsBusy()) status->setText(SelectionSummary()); return; }
        if (output.isEmpty()) return;
        if (QFileInfo::exists(output) || QFileInfo(output).suffix().compare("pdf", Qt::CaseInsensitive)) {
            status->setText(QStringLiteral("请使用新的 PDF 文件名，避免覆盖已有文件。"));
            InputFeedback::Show(this, status->text());
            return;
        }
        destination = output; Start(QStringLiteral("merge"));
    }
    void Cancel(const QString& message) { ++sequence; Stop(); progress->setRange(0, 1); progress->setValue(0); progress->setFormat(QStringLiteral("未处理")); Refresh(); status->setText(message.isEmpty() ? QString() : CustomerError::Safe(message)); }
    bool IsBusy() const { return process != nullptr || tasks->Busy(); }
protected:
    void dragEnterEvent(QDragEnterEvent* event) override {
        if (event->mimeData()->hasUrls() && event->possibleActions().testFlag(Qt::CopyAction)) {
            event->setDropAction(Qt::CopyAction);
            event->accept();
        }
    }
    void dropEvent(QDropEvent* event) override {
        event->ignore();
        if (!event->possibleActions().testFlag(Qt::CopyAction) || IsBusy() || !Allowed()) return;
        QStringList added;
        for (const QUrl& url : event->mimeData()->urls()) {
            const QFileInfo item(url.toLocalFile());
            if (!url.isLocalFile() || item.isDir() || item.suffix().compare("pdf", Qt::CaseInsensitive)) {
                InputFeedback::Show(this, QStringLiteral("请在此处导入本地 PDF 票据。OFD 请使用“OFD 格式转 PDF”，Excel 请到进销项分析导入。"));
                return;
            }
            added.append(url.toLocalFile());
        }
        if (added.isEmpty()) return;
        const auto next = files + added;
        SetFiles(next);
        if (files == next) {
            event->setDropAction(Qt::CopyAction);
            event->accept();
        }
    }
    void hideEvent(QHideEvent* event) override { if (completionPrompt) completionPrompt->reject(); if (IsBusy()) Cancel(QString()); QWidget::hideEvent(event); }
private:
    void ShowFailure(const QString& reason) {
        const QString hint = CustomerError::Safe(reason, QStringLiteral("票据处理未完成，请检查所选文件后重试。"));
        status->setText(hint);
        CustomerError::Show(this, hint);
    }
    void StopWithFailure(const QString& reason) {
        Cancel(QString());
        ShowFailure(reason);
    }
    QJsonArray BatchInputs() const {
        QJsonArray inputs;for(int row=0;row<files.size();++row)if(row<hashes.size()&&!hashes.at(row).toString().isEmpty())inputs.append(QJsonObject{{"path",QFileInfo(files[row]).absoluteFilePath()},{"sha256",hashes.at(row)},{"sourceIndex",row}});return inputs;
    }
    void DataTask(QJsonObject request,const std::function<void(const QJsonObject&,const QString&)>& done) {
        if(IsBusy()||!Allowed())return;
        const bool usesRecords=request.value("operation").toString()=="excel"||request.value("operation").toString()=="reimbursement";
        WorkAuthorization* const expectedAuthorization=usesRecords?batchAuthorization:authorization;
        const quint64 expectedRevision=usesRecords?batchRevision:authorization->Revision();
        if(usesRecords&&!RecordsCurrent()){ShowFailure(QStringLiteral("账号授权已变更，请重新生成以获取当前票据信息。"));return;}
        Cancel(QString());jobAuthorization=expectedAuthorization;jobRevision=expectedRevision;const quint64 token=sequence;
        if(!JobAuthorized()||(usesRecords&&!RecordsCurrent())){ShowFailure(QStringLiteral("账号授权已变更，请重新生成。"));return;}
        status->setText(QStringLiteral("正在处理票据，请稍候；可以取消。"));progress->setRange(0,0);
        const bool reportFailure=request.value("operation").toString()=="reimbursement";
        tasks->Start(request,authorization,[this,token]{return sequence==token&&JobAuthorized();},
            [this,done](const QJsonObject& result,const QString& path){progress->setRange(0,1);progress->setValue(1);progress->setFormat(QStringLiteral("处理完成"));Refresh();done(result,path);},
            [this,token,reportFailure](const QString& error){
                if (token != sequence) return;
                progress->setRange(0,1);progress->setValue(0);progress->setFormat(QStringLiteral("未完成"));Refresh();
                if (!reportFailure || !JobAuthorized()) { ShowFailure(error); return; }
                const auto hint = CustomerError::Safe(error, QStringLiteral("报销单未能生成，请核对票据后重试。"));
                status->setText(hint);
                if(isVisible() && !window()->isMinimized()){
                    auto* box=new QMessageBox(QMessageBox::Warning,QStringLiteral("报销单未生成"),hint,QMessageBox::Ok,this);
                    box->setObjectName("invoiceBatchFailurePrompt");box->setTextFormat(Qt::PlainText);box->setAttribute(Qt::WA_DeleteOnClose);box->setWindowModality(Qt::WindowModal);
                    box->button(QMessageBox::Ok)->setText(QStringLiteral("知道了"));
                    auto* timer=new QTimer(box);
                    connect(timer,&QTimer::timeout,box,[this,token,box]{if(sequence!=token||!JobAuthorized()||!isVisible())box->reject();});
                    timer->start(100);completionPrompt=box;box->open();
                }
            });Refresh();
    }
    void Recognize(const QString& next) {
        if(!CanProcessAll()||IsBusy()||!Allowed())return;
        if(!batchRecords.isEmpty()&&RecordsCurrent()) { if(next.isEmpty())ReviewRecords(batchRecords,next);else ExportData(next);return; }
        batchRecords=QJsonArray();
        const QJsonArray inputs=BatchInputs();
        DataTask(QJsonObject{{"operation","recognize"},{"inputs",inputs}},[this,next](const QJsonObject& result,const QString&){
            batchRecords=result.value("records").toArray();batchAuthorization=authorization;batchRevision=authorization->Revision();
            status->setText(SelectionSummary());
            for(const auto& value:batchRecords){const auto record=value.toObject();const int row=record.value("sourceIndex").toInt(-1);if(row<0||row>=table->rowCount())continue;QStringList warnings;for(const auto& warning:record.value("warnings").toArray())warnings.append(CustomerError::Safe(warning.toString(),QStringLiteral("请核对原票内容。")));table->item(row,5)->setText(warnings.isEmpty()?QStringLiteral("已识别"):warnings.join(QStringLiteral("；")));table->item(row,5)->setToolTip(warnings.join('\n'));}
            if(next.isEmpty())ReviewRecords(batchRecords,next);else ExportData(next);
        });
    }
    void ReviewRecords(const QJsonArray& records,const QString& next) {
            const quint64 token=sequence;InvoiceBatchReview review(records,this,true);
            if(review.exec()==QDialog::Accepted && token==sequence && JobAuthorized()){
                batchRecords=review.Records();batchAuthorization=authorization;batchRevision=authorization->Revision();status->setText(SelectionSummary());
                if(!next.isEmpty())ExportData(next);
            }else if (token==sequence) status->setText(SelectionSummary());
    }
    void ExportData(const QString& operation) {
        if(IsBusy()||batchRecords.isEmpty()||!Allowed())return;
        if(!RecordsCurrent()){batchRecords=QJsonArray();Recognize(operation);return;}
        const quint64 before=sequence;
        QJsonObject options=operation=="reimbursement"?reimbursementOptions:excelOptions;
        if(operation=="reimbursement"){
            QStringList labels, buyerIds;const QStringList companies=InvoiceBatchCompanies(batchRecords,labels,&buyerIds);
            QString company=options.value("company").toString();
            int selected=-1;
            if(!InvoiceBatchChooseCompany(this,companies,company,labels,&selected)||before!=sequence||!RecordsCurrent())return;
            const auto warning=InvoiceBatchReimbursementWarning(batchRecords,company,buyerIds.value(selected),reimbursed->isChecked());
            if(!InvoiceNotice::Confirm(this,warning)||before!=sequence||!RecordsCurrent())return;
            options.insert("company",company);
        }
        const QString folder=QFileDialog::getExistingDirectory(this,QStringLiteral("选择保存文件夹"));
        if(folder.isEmpty()||before!=sequence)return;
        if(!RecordsCurrent()){batchRecords=QJsonArray();ShowFailure(QStringLiteral("账号授权已变更，请重新点击生成或导出。"));return;}
        QJsonArray inputs,records;for(const auto& value:batchRecords){auto record=value.toObject();record.insert("included",true);records.append(record);inputs.append(QJsonObject{{"path",record.value("path")},{"sha256",record.value("sha256")},{"sourceIndex",record.value("sourceIndex")}});}
        DataTask(QJsonObject{{"operation",operation},{"inputs",inputs},{"records",records},{"destinationDirectory",folder},{"options",options}},[this](const QJsonObject&,const QString& path){
            ShowGenerated(path);
        });
    }
    void ShowGenerated(const QString& path) {
        lastOutput=path;status->clear();const quint64 token=sequence;
        completionPrompt=InvoiceBatchAskOpen(this,path,[this,token,path]{return token==sequence&&JobAuthorized()&&lastOutput==path;},[this]{OpenResult(false);});
    }
    void ConvertImages() {
        if(IsBusy()||!CanProcessAll()||!Allowed())return;const quint64 before=sequence;
        const QString folder=QFileDialog::getExistingDirectory(this,QStringLiteral("选择图片保存文件夹"));if(folder.isEmpty()||sequence!=before||!Allowed())return;
        const QJsonObject options{{"large",imageSize->currentIndex()==0},{"format",imageFormat->currentText()},{"crop",imageCrop->isChecked()}};
        DataTask(QJsonObject{{"operation","images"},{"inputs",BatchInputs()},{"destinationDirectory",folder},{"options",options}},[this](const QJsonObject&,const QString& path){ShowGenerated(path);});
    }
    void ConvertOfd() {
        if(IsBusy()||!Allowed())return;const quint64 before=sequence;
        const QStringList paths=QFileDialog::getOpenFileNames(this,QStringLiteral("选择需要转换的 OFD 文件"),QString(),QStringLiteral("OFD 文件 (*.ofd)"));
        if(paths.isEmpty()||before!=sequence||!Allowed())return;
        if(paths.size()>100){status->setText(QStringLiteral("OFD 每批最多 100 个文件，请分批添加。"));InputFeedback::Show(this, status->text());return;}
        QJsonArray inputs;qint64 total=0;
        for(const QString& path:paths){QFile file(path);const qint64 size=QFileInfo(path).size();total+=size;if(size>50*1024*1024||total>100*1024*1024){status->setText(QStringLiteral("请分批选择 OFD，单个文件不超过 50 MiB，每批不超过 100 MiB。"));InputFeedback::Show(this, status->text());return;}QCryptographicHash hash(QCryptographicHash::Sha256);if(!file.open(QIODevice::ReadOnly)||!hash.addData(&file)){status->setText(QStringLiteral("第 %1 份 OFD 文件无法读取，请检查文件是否可正常打开。").arg(inputs.size()+1));InputFeedback::Show(this, status->text());return;}inputs.append(QJsonObject{{"path",QFileInfo(path).absoluteFilePath()},{"sha256",QString::fromLatin1(hash.result().toHex())}});}
        const QString folder=QFileDialog::getExistingDirectory(this,QStringLiteral("选择转换 PDF 的保存文件夹"));if(folder.isEmpty()||before!=sequence||!Allowed())return;
        DataTask(QJsonObject{{"operation","ofd"},{"inputs",inputs},{"destinationDirectory",folder}},[this](const QJsonObject&,const QString& path){ShowGenerated(path);});
    }
    void OpenResult(bool folder) {
        if (lastOutput.isEmpty() || !QFileInfo::exists(lastOutput)) { ShowFailure(QStringLiteral("输出文件已移动或删除，请重新生成。")); return; }
        const QString path = folder && !QFileInfo(lastOutput).isDir() ? QFileInfo(lastOutput).absolutePath() : lastOutput;
        if (!QDesktopServices::openUrl(QUrl::fromLocalFile(path))) ShowFailure(QStringLiteral("文件已生成，但未能自动打开。请在保存文件夹中手动打开。"));
    }
    void MoveSelected(int delta) {
        const auto selected = table->selectionModel()->selectedRows();
        if (selected.size() != 1) { ShowFailure(QStringLiteral("请选中一个文件后调整顺序。")); return; }
        const int from = selected.first().row(), to = from + delta;
        if (to < 0 || to >= files.size()) return;
        QStringList reordered = files; reordered.move(from, to); QList<bool> choices = included; choices.move(from, to); SetQueue(reordered, choices); table->selectRow(to);
    }
    bool Allowed() const { return authorization && authorization->Allows(QStringLiteral("purchase-sales-invoices")); }
    bool RecordsCurrent() const {return Allowed()&&batchAuthorization==authorization&&batchRevision==authorization->Revision();}
    bool JobAuthorized() const { return Allowed() && authorization == jobAuthorization && authorization->Revision() == jobRevision; }
    bool Publish(const QString& source) {
        if (!JobAuthorized() || QFileInfo::exists(destination)) return false;
        QFile input(source);
        QTemporaryFile target(destination + QStringLiteral(".XXXXXX"));
        if (!input.open(QIODevice::ReadOnly) || input.size() <= 0 || !target.open()) return false;
        while (!input.atEnd()) {
            const QByteArray bytes = input.read(1024 * 1024);
            if (!JobAuthorized() || bytes.isEmpty() || target.write(bytes) != bytes.size()) return false;
        }
        if (!target.flush()) return false;
        target.close();
        if (!JobAuthorized() || !target.rename(destination)) return false;
        target.setAutoRemove(false); return true;
    }
    int SelectedCount(int* pages = nullptr, qint64* bytes = nullptr) const {
        int count = 0, totalPages = 0; qint64 totalBytes = 0;
        for (int i = 0; i < hashes.size(); ++i) if (included.value(i) && hashes.at(i).toString().size() == 64) { ++count; totalPages += pageCounts.value(i); totalBytes += fileBytes.value(i); }
        if (pages) *pages = totalPages; if (bytes) *bytes = totalBytes; return count;
    }
    bool CanMerge() const { int pages; qint64 bytes; return inspected && SelectedCount(&pages, &bytes) > 0 && pages <= 200 && bytes <= 100 * 1024 * 1024; }
    QString SelectionSummary() const {
        int pages; const int count = SelectedCount(&pages);
        return QStringLiteral("合并勾选 %1 个文件、%2 页，排除 %3 项。报销、Excel、图片使用全部导入文件；有错误请先移除或重新导入。最多 200 页 / 100 MB。").arg(count).arg(pages).arg(files.size() - count);
    }
    QString InspectionProblems(bool& requiresAction) const {
        int invalid=0, duplicates=0, pages=0;
        QSet<QString> seen;
        for(int i=0;i<hashes.size();++i) {
            const QString hash=hashes.at(i).toString();
            if(hash.size()!=64) {++invalid;continue;}
            if(seen.contains(hash))++duplicates;
            seen.insert(hash);
            pages+=pageCounts.value(i);
        }
        QStringList problems;
        requiresAction=invalid>0||pages>200;
        if(invalid)problems<<QStringLiteral("无法使用 %1 个，请查看列表中的“不参与”原因，移除或重新导入").arg(invalid);
        if(duplicates)problems<<QStringLiteral("重复 %1 个，默认保留，请核对后移除多余文件").arg(duplicates);
        if(pages>200)problems<<QStringLiteral("共 %1 页，超过每批 200 页，请分批处理").arg(pages);
        return problems.join(QStringLiteral("。"));
    }
    bool CanProcessAll() const {
        if(!inspected||files.isEmpty()||hashes.size()!=files.size())return false;
        int pages=0;qint64 bytes=0;for(int i=0;i<files.size();++i){if(hashes[i].toString().size()!=64)return false;pages+=pageCounts.value(i);bytes+=fileBytes.value(i);}return pages<=200&&bytes<=100*1024*1024;
    }
    void Refresh() { const bool busy=IsBusy();select->setEnabled(!busy); clear->setEnabled(!files.isEmpty()); cancel->setEnabled(busy); merge->setEnabled(CanMerge() && !busy); merge->setText(QStringLiteral("生成合并文件（%1 项）").arg(SelectedCount())); remove->setEnabled(!files.isEmpty()); up->setEnabled(!busy && files.size() > 1); down->setEnabled(!busy && files.size() > 1);reviewButton->setEnabled(!busy&&Allowed()&&CanProcessAll());excelButton->setEnabled(!busy&&Allowed()&&CanProcessAll());for(auto* button:excelSettingsButtons)button->setEnabled(!busy);reimbursementButton->setEnabled(!busy&&Allowed()&&CanProcessAll());reimbursementSettingsButton->setEnabled(!busy);reimbursed->setEnabled(!busy&&!files.isEmpty());imageButton->setEnabled(!busy&&Allowed()&&CanProcessAll());progress->setVisible(busy);imageSize->setEnabled(!busy);imageFormat->setEnabled(!busy);imageCrop->setEnabled(!busy);ofdButton->setEnabled(!busy&&Allowed()); }
    void Stop() {
        tasks->Cancel();
        if (completionPrompt) completionPrompt->reject();
        if (process) { process->disconnect(this); process->kill(); process->waitForFinished(1000); process->deleteLater(); process = nullptr; }
        staging.reset();
    }
    void Start(const QString& operation) {
        if (IsBusy()) return;
        if (!Allowed()) { ShowFailure(QStringLiteral("当前账号未授权票据处理，请重新登录后重试。")); return; }
        jobAuthorization = authorization; jobRevision = authorization->Revision();
        const QString executable = workerPath.isEmpty() ? PdfHelperPaths::Directory(QDir(QCoreApplication::applicationDirPath())).filePath("invoice-processing-pdf-worker.exe") : workerPath;
        if (!QFileInfo(executable).isFile()) { ShowFailure(CustomerError::Repair()); return; }
        staging.reset(new QTemporaryDir);
        if (!staging->isValid()) { ShowFailure(CustomerError::Save()); staging.reset(); return; }
        const QString temporaryOutput = staging->filePath("merged.pdf");
        const quint64 id = ++sequence;
        QJsonArray inputs, selectedHashes; jobRows.clear();
        for (int i = 0; i < files.size(); ++i) if (operation != "merge" || (included.value(i) && hashes.at(i).toString().size() == 64)) {
            inputs.append(files.at(i)); jobRows.append(i); if (operation == "merge") selectedHashes.append(hashes.at(i));
        }
        progressBuffer.clear(); progress->setRange(0, inputs.size()); progress->setValue(0);
        progress->setFormat(operation == "merge" ? QStringLiteral("读取页面 %v / %m") : QStringLiteral("检查文件 %v / %m"));
        QJsonObject request{{"schemaVersion", 1}, {"requestId", QString::number(id)}, {"operation", operation}, {"inputs", inputs}, {"output", temporaryOutput}, {"pagesPerSheet", sheets->currentData().toInt()}, {"landscape", orientation->currentIndex() == 1}};
        if (operation == "merge") { request.insert("expectedHashes", selectedHashes); request.insert("allowDuplicates", true); request.insert("smartCrop", smartCrop->isChecked()); }
        request.insert("progress", true);
        process = new QProcess(this); QProcess* current = process;
        connect(current, &QProcess::readyReadStandardError, this, [this, current, id, operation] {
            if (id != sequence || current != process) return;
            progressBuffer += current->readAllStandardError();
            int end;
            while ((end = progressBuffer.indexOf('\n')) >= 0) {
                const QJsonObject event = QJsonDocument::fromJson(progressBuffer.left(end)).object(); progressBuffer.remove(0, end + 1);
                if (event.value("requestId").toString() != QString::number(id) || event.value("event").toString() != "progress") continue;
                const int done = event.value("completed").toInt(), total = event.value("total").toInt();
                if (total != jobRows.size() || done < progress->value() || done > total) continue;
                progress->setValue(done);
                if (operation == "merge" && done == total) { progress->setRange(0, 0); progress->setFormat(QStringLiteral("正在拼版并保存")); }
            }
            if (progressBuffer.size() > 65536) progressBuffer.clear();
        });
        connect(current, &QProcess::started, this, [current, request] { current->write(QJsonDocument(request).toJson(QJsonDocument::Compact)); current->closeWriteChannel(); });
        connect(current, &QProcess::errorOccurred, this, [this, id](QProcess::ProcessError error) {
            if (id == sequence && error == QProcess::FailedToStart) StopWithFailure(QStringLiteral("PDF 处理组件无法启动。"));
        });
        connect(current, static_cast<void(QProcess::*)(int, QProcess::ExitStatus)>(&QProcess::finished), this, [this, current, id, operation, temporaryOutput](int code, QProcess::ExitStatus exitStatus) {
            if (id != sequence || current != process) return;
            const QJsonObject result = QJsonDocument::fromJson(current->readAllStandardOutput()).object();
            QString message, inspectionProblems;
            bool requiresAction=false;
            bool ok = JobAuthorized() && exitStatus == QProcess::NormalExit && code == 0 && result.value("ok").toBool() && result.value("requestId").toString() == QString::number(id);
            if (!JobAuthorized()) message = QStringLiteral("账号授权已失效，未发布输出文件。");
            else if (!ok) {
                message = CustomerError::Safe(result.value("error").toString(),
                    QStringLiteral("PDF 处理失败，请确认文件可以正常打开后重试。"));
                const int index = result.value("fileIndex").toInt(-1);
                if (index >= 0 && index < jobRows.size()) {
                    const int row = jobRows.at(index);
                    const int page = result.value("page").toInt();
                    message = QStringLiteral("列表第 %1 项%2：%3").arg(row + 1)
                        .arg(page > 0 ? QStringLiteral("第 %1 页").arg(page) : QString()).arg(message);
                }
            }
            else if (operation == "inspectBatch") {
                const QJsonArray rows = result.value("files").toArray();
                ok = rows.size() == files.size();
                if (ok) {
                    changingRows = true; hashes = QJsonArray(); pageCounts.clear(); fileBytes.clear();
                    for (int row = 0; row < rows.size(); ++row) {
                        const QJsonObject detail = rows.at(row).toObject();
                        const bool valid = detail.value("ok").toBool() && detail.value("pages").toInt() > 0;
                        table->item(row, 3)->setText(valid ? QString::number(detail.value("pages").toInt()) : QStringLiteral("—"));
                        const QString state = !valid ? QStringLiteral("不参与：") + CustomerError::Safe(detail.value("error").toString(), QStringLiteral("检查失败，请核对文件。")) : detail.contains("duplicateOf") ? QStringLiteral("与第 %1 项重复，默认保留").arg(detail.value("duplicateOf").toInt() + 1) : QStringLiteral("可合并");
                        table->item(row, 5)->setText(state); table->item(row, 5)->setToolTip(state);
                        const QString hash = detail.value("sha256").toString();
                        hashes.append(valid ? hash : QString()); pageCounts.append(detail.value("pages").toInt()); fileBytes.append(qint64(detail.value("bytes").toDouble()));
                        table->item(row, 0)->setCheckState(valid && included.value(row) ? Qt::Checked : Qt::Unchecked);
                        if (valid) table->item(row, 0)->setFlags(table->item(row, 0)->flags() | Qt::ItemIsUserCheckable);
                        else table->item(row, 0)->setFlags(table->item(row, 0)->flags() & ~Qt::ItemIsUserCheckable);
                    }
                    inspected = true; changingRows = false;
                }
                if (inspected) {
                    inspectionProblems = InspectionProblems(requiresAction);
                    message = inspectionProblems.isEmpty() ? SelectionSummary() : inspectionProblems;
                } else message = QStringLiteral("检查结果无效，请重新检查。");
            } else {
                ok = Publish(temporaryOutput);
                if (ok) { lastOutput = destination; }
                message = ok ? QString() : QStringLiteral("保存失败：目录不可写或目标文件已存在。");
                if (ok && !result.value("cropResults").toArray().isEmpty()) {
                    int retained = 0;
                    QStringList summaries;
                    for (int i = 0; i < files.size(); ++i) summaries.append(QString());
                    for (const QJsonValue& value : result.value("cropResults").toArray()) {
                        const QJsonObject crop = value.toObject();
                        const int sourceIndex = crop.value("fileIndex").toInt(-1);
                        const int index = sourceIndex >= 0 && sourceIndex < jobRows.size() ? jobRows.at(sourceIndex) : -1;
                        const QString text = CustomerError::Safe(crop.value("message").toString(), QStringLiteral("请核对裁剪结果。"));
                        if (text.contains(QStringLiteral("保留原页"))) ++retained;
                        if (index >= 0 && index < summaries.size()) summaries[index] += QStringLiteral("第 %1 页：%2\n").arg(crop.value("page").toInt()).arg(text);
                    }
                    for (int i = 0; i < summaries.size(); ++i) {
                        if (summaries.at(i).isEmpty()) continue;
                        table->item(i, 5)->setText(summaries.at(i).contains(QStringLiteral("保留原页")) ? QStringLiteral("部分或全部保留原页，详见提示") : QStringLiteral("已裁去外围空白"));
                        table->item(i, 5)->setToolTip(summaries.at(i));
                    }
                    message += QStringLiteral("\n裁剪结果：%1 页保留原页；逐页原因可查看“检查状态”提示。请打开文件核对后打印。").arg(retained);
                }
            }
            progress->setRange(0, 1); progress->setValue(ok ? 1 : 0); progress->setFormat(ok ? QStringLiteral("处理完成") : QStringLiteral("未完成"));
            current->deleteLater(); process = nullptr; staging.reset(); Refresh();
            if (!ok) { ShowFailure(message); return; }
            status->setText(message);
            if (operation == "inspectBatch" && JobAuthorized() && requiresAction)
                CustomerError::Show(this, inspectionProblems);
            if (operation != "inspectBatch") {
                const QString published = lastOutput;
                completionPrompt = InvoiceBatchAskOpen(this, published,
                    [this, id, published] { return id == sequence && JobAuthorized() && lastOutput == published; },
                    [this] { OpenResult(false); });
            }
        });
        QTimer::singleShot(timeoutMs, this, [this, id] { if (id == sequence && process) StopWithFailure(QStringLiteral("票据处理超时，请减少本次处理的文件数量后重试。")); });
        status->setText(QStringLiteral("正在处理 PDF…")); Refresh();
        current->start(executable, QStringList());
    }
    QMetaObject::Connection authorizationChanged;
    WorkAuthorization* authorization = nullptr;
    WorkAuthorization* jobAuthorization = nullptr;
    quint64 jobRevision = 0;
    QJsonArray hashes;
    QList<bool> included;
    QVector<int> pageCounts, jobRows;
    QVector<qint64> fileBytes;
    bool changingRows = false;
    QByteArray progressBuffer;
    QString lastOutput;
    InvoiceBatchTasks* tasks;
    QJsonArray batchRecords;
    WorkAuthorization* batchAuthorization=nullptr;
    quint64 batchRevision=0;
    QJsonObject excelOptions;
    QJsonObject reimbursementOptions;
    QPushButton *reimbursementSettingsButton,*reimbursementButton;
    QCheckBox* reimbursed;
    QComboBox *imageSize,*imageFormat;
    QCheckBox* imageCrop;
    QPushButton *imageButton,*ofdButton;
    QPushButton *reviewButton,*excelButton;
    QList<QPushButton*> excelSettingsButtons;
    QPointer<QMessageBox> completionPrompt;
    QProgressBar* progress;
    QProcess* process = nullptr;
    std::unique_ptr<QTemporaryDir> staging;
    quint64 sequence = 0;
    int timeoutMs = 60000;
    bool inspected = false;
    QStringList files;
    QString destination, workerPath;
    QTableWidget* table;
    QLabel* status;
    QPushButton *select, *clear, *cancel, *merge, *remove, *up, *down;
    QComboBox *sheets, *orientation;
    QCheckBox* smartCrop;
};
#endif
