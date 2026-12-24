#ifndef INTEGRATEDREPORTPAGE_H
#define INTEGRATEDREPORTPAGE_H
#include "integratedreportgenerator.h"
#include "wordinvoiceappendix.h"
#include "invoicenotice.h"
#include "inputfeedback.h"
#include "customererror.h"
#include "wordexportopenpath.h"
#include "fileslotwidget.h"
#include "analysisparameterswidget.h"
#include "reportbatchpanel.h"
#include <QCheckBox>
#include <QComboBox>
#include <QCoreApplication>
#include <QDesktopServices>
#include <QDoubleSpinBox>
#include <QGridLayout>
#include <QGroupBox>
#include <QRadioButton>
#include <QFrame>
#include <QFileDialog>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QStandardPaths>
#include <QTableWidget>
#include <QThread>
#include <QTimer>
#include <QUrl>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSignalBlocker>
#include <QTemporaryFile>

// Validate through the existing readers before offering a chapter. No renderer
// or report export runs here; inputs and storage are owned for the whole job.
class ReportReadinessTask : public QThread {
public:
    IntegratedReportRequest request;
    QString key;
    QStringList reasons{QString(),QString(),QString(),QString()};
    QList<bool> ready{false,false,false,false};
    QString invoiceWarning;
    bool financialComplete=false;
    std::atomic<bool> cancelled{false};
    explicit ReportReadinessTask(QObject* parent):QThread(parent){}
    bool Active()const{return !cancelled.load()&&request.authorization&&request.authorization->Revision()==request.authorizationRevision;}
protected:
    void run()override{
        const bool financial=request.authorization->Allows("financial-statements"),smart=request.authorization->Allows("smart-tax");
        if(!Active())return;
#ifdef CAISHUI_BUSINESS_ENGINE
        if(financial&&financialComplete&&!request.financialFiles.isEmpty()){
            QTemporaryDir output;LegacyBusinessAnalysisAdapter adapter(output.path());
            const auto result=adapter.Review("financial-statements",request.financialFiles,request.parameters);
            ready[0]=ready[1]=result.succeeded;reasons[0]=reasons[1]=result.message;
        }
        if(!Active())return;
        if(smart&&!request.financialFiles.isEmpty()){
            BusinessWorkbookReader reader;FinancialWorkbook combined;QString error;bool valid=true;
            for(const auto& path:request.financialFiles){FinancialWorkbook workbook;if(!Active()||!reader.Read(path,workbook,error)){valid=false;break;}for(int i=0;i<workbook.SheetCount();++i)combined.AddSheet(*workbook.SheetAt(i));}
            SmartTaxRequest closure;closure.scenarioId="company-closure";
            ready[3]=valid&&ClosureBalanceImport::Extract(combined,closure.values,error);reasons[3]=error;
        }
        if(!Active())return;
        if(request.authorization->Allows("purchase-sales-invoices")&&(!request.purchaseFiles.isEmpty()||!request.salesFiles.isEmpty())){
            InvoiceAnalysisResult result;QString error;
            ReportInvoiceBatch::Evidence purchase,sales;
            ready[2]=ReportInvoiceBatch::Read(request.purchaseFiles,request.salesFiles,request.parameters.Summary(),[this]{return Active();},result,error,&purchase,&sales);
            if (ready[2]) {
                invoiceWarning=result.invoiceWarning;
                const int skipped=purchase.duplicateRows+sales.duplicateRows;
                if(skipped)reasons[2]=QStringLiteral("已合并重复%1行").arg(skipped);
            } else reasons[2]=error;
        }
#else
        for(int i=0;i<4;++i)reasons[i]=QStringLiteral("需要完整业务版");
#endif
    }
};

// Immutable inputs cross the thread seam; the worker never reads a QWidget.
class IntegratedReportTask : public QThread {
public:
    IntegratedReportRequest request;
    IntegratedReportDraft draft;
    QString destination, error, preflightRoot;
    std::shared_ptr<std::atomic<bool>> cancelled{new std::atomic<bool>(false)};
    std::atomic<int> phase{0};
    bool publishing=false, published=false, confirmed=false;
    bool savePreflightFailure=false;
    WordExportDiagnostics::Error prepareError=WordExportDiagnostics::Input;
    explicit IntegratedReportTask(QObject* parent) : QThread(parent) {}
protected:
    void run() override {
        if(request.format!="docx"){RunTask();return;}
        QElapsedTimer time;time.start();
        try{
            RunTask();
            if(!publishing&&!draft.error.isEmpty())
                WordExportDiagnostics::Record(WordExportDiagnostics::Prepare,time.elapsed(),savePreflightFailure?WordExportDiagnostics::Storage:prepareError);
        }catch(const std::bad_alloc&){
            WordExportDiagnostics::Record(WordExportDiagnostics::Prepare,time.elapsed(),WordExportDiagnostics::Memory);
            draft.error=error=WordExportDiagnostics::RetryMessage();
        }catch(...){
            WordExportDiagnostics::Record(WordExportDiagnostics::Prepare,time.elapsed(),WordExportDiagnostics::Conversion);
            draft.error=error=WordExportDiagnostics::RetryMessage();
        }
    }
    void RunTask() {
        if(publishing)published=IntegratedReportGenerator::Publish(request,draft,destination,cancelled,error,confirmed);
        else {
            if(!preflightRoot.isEmpty()){
                QTemporaryFile probe(QDir(preflightRoot).filePath(".report-write-check-XXXXXX"));
                if(!QDir().mkpath(preflightRoot)||!probe.open()||probe.write("check")!=5||!probe.flush()){
                    savePreflightFailure=true;draft.error=QStringLiteral("报告保存位置不可写，请更换保存位置后重试。");return;
                }
            }
            draft=IntegratedReportGenerator::Build(request,cancelled,[this](int value){phase.store(value);},&prepareError);
        }
    }
};

class ReportCenterPage : public QWidget {
public:
    explicit ReportCenterPage(WorkAuthorization* authorization,QWidget* parent=nullptr)
        : QWidget(parent),m_authorization(authorization?authorization:&m_developmentAuthorization) {
        setObjectName("reportCenterPage");
        setStyleSheet("QPushButton{background:#1f6feb;color:white;border:1px solid #1f6feb;border-radius:5px;padding:6px 14px}QPushButton:hover{background:#195fc9}QPushButton:focus{border:2px solid #163a5f}QPushButton:disabled{background:#e1e5ea;color:#596572;border-color:#d6dce3}");
        auto* layout=new QVBoxLayout(this);layout->setContentsMargins(22,12,22,10);layout->setSpacing(8);
        auto* title=new QLabel(QStringLiteral("报告中心"),this);title->setObjectName("pageTitle");layout->addWidget(title);
        m_inputs=new QWidget(this);auto* inputs=new QVBoxLayout(m_inputs);inputs->setContentsMargins(0,0,0,0);inputs->setSpacing(6);layout->addWidget(m_inputs);
        m_batch=new ReportBatchPanel(m_inputs);m_batch->SetAuthorization(m_authorization);inputs->addWidget(m_batch);
        QString runtime=QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT"));if(runtime.isEmpty())runtime=QCoreApplication::applicationDirPath();m_batch->SetRuntime(runtime);
        auto* groupsPanel=new QWidget(m_inputs);auto* groupLayout=new QVBoxLayout(groupsPanel);groupLayout->setContentsMargins(0,0,0,0);groupLayout->setSpacing(4);
        auto* groupTitle=new QHBoxLayout;auto* groupLabel=new QLabel(QStringLiteral("报告内容"),groupsPanel);groupLabel->setProperty("workspaceTextRole","sectionTitle");groupTitle->addWidget(groupLabel);groupTitle->addStretch();auto* fixed=new QLabel(QStringLiteral("附件、客户交流固定保留"),groupsPanel);fixed->setProperty("workspaceTextRole","hint");fixed->setStyleSheet("color:#596572");groupTitle->addWidget(fixed);groupLayout->addLayout(groupTitle);
        auto* groups=new QHBoxLayout;const QStringList keys{"financial","tax","invoices","closure","equity"},labels{QStringLiteral("财务分析"),QStringLiteral("税务分析"),QStringLiteral("进销项分析"),QStringLiteral("企业科目建议"),QStringLiteral("股权结构")};
        for(int i=0;i<keys.size();++i){auto* box=new QCheckBox(labels[i],groupsPanel);box->setObjectName("reportInclude_"+keys[i]);box->setChecked(i==4);m_groups<<box;groups->addWidget(box);}groups->addStretch();groupLayout->addLayout(groups);inputs->addWidget(groupsPanel);
        auto* attachmentHint=new QLabel(QStringLiteral("取消勾选只影响正文，上传资料仍放入附件。"),groupsPanel);attachmentHint->setProperty("workspaceTextRole","hint");attachmentHint->setStyleSheet("color:#596572");attachmentHint->setWordWrap(true);groupLayout->addWidget(attachmentHint);
        auto* parameterRow=new QHBoxLayout;auto* parameterTitle=new QLabel(QStringLiteral("分析参数"),m_inputs);parameterTitle->setProperty("workspaceTextRole","sectionTitle");parameterRow->addWidget(parameterTitle);
        m_parameterSummary=new QLabel(m_inputs);m_parameterSummary->setObjectName("integratedParameterSummary");m_parameterSummary->setWordWrap(true);parameterRow->addWidget(m_parameterSummary,1);
        inputs->addLayout(parameterRow);
        m_parameters=new AnalysisParametersWidget(m_inputs);m_parameters->setObjectName("integratedParameters");AnalysisParameters defaults;defaults.industry="software-internet";defaults.taxpayerType="small-scale";defaults.enterpriseSize="small-micro";defaults.region="town";m_parameters->SetParameters(defaults);
        m_parameters->findChild<QWidget*>("analysisParametersHeader")->hide();inputs->addWidget(m_parameters);
        m_equity=new QGroupBox(QStringLiteral("填写股权"),m_inputs);m_equity->setObjectName("integratedEquity");auto* equityLayout=new QVBoxLayout(m_equity);equityLayout->setContentsMargins(10,8,10,6);equityLayout->setSpacing(4);
        m_equity->setStyleSheet("QGroupBox#integratedEquity{background:#f3f7fc;border:1px solid #ceddec;border-radius:6px;margin-top:12px}QGroupBox#integratedEquity::title{subcontrol-origin:margin;left:10px;padding:0 4px;color:#163a5f}");
        m_target=new QComboBox(m_equity);m_target->setObjectName("integratedTargetType");m_target->addItems({QStringLiteral("有限公司"),QStringLiteral("合伙企业")});m_total=new QLabel(m_equity);
        auto* ownerActions=new QHBoxLayout;ownerActions->addWidget(new QLabel(QStringLiteral("企业类型"),m_equity));ownerActions->addWidget(m_target);ownerActions->addStretch();ownerActions->addWidget(m_total);equityLayout->addLayout(ownerActions);
        m_shareholders=new QTableWidget(0,3,m_equity);m_shareholders->setObjectName("integratedShareholders");m_shareholders->setHorizontalHeaderLabels({QStringLiteral("股东身份"),QStringLiteral("持股比例（%）"),QStringLiteral("GP 普通合伙人")});
        m_shareholders->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);m_shareholders->horizontalHeader()->setFixedHeight(26);m_shareholders->verticalHeader()->setDefaultSectionSize(30);m_shareholders->setMinimumHeight(90);m_shareholders->setMaximumHeight(126);m_shareholders->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);equityLayout->addWidget(m_shareholders);
        auto* ownerButtons=new QHBoxLayout;auto* add=new QPushButton(QStringLiteral("添加股东"),m_equity);add->setObjectName("integratedAddOwner");auto* remove=new QPushButton(QStringLiteral("删除所选股东"),m_equity);remove->setObjectName("integratedRemoveOwner");ownerButtons->addWidget(add);ownerButtons->addWidget(remove);ownerButtons->addStretch();auto* shareHint=new QLabel(QStringLiteral("1–10位，持股比例合计须为100%"),m_equity);shareHint->setProperty("workspaceTextRole","hint");shareHint->setStyleSheet("color:#596572");ownerButtons->addWidget(shareHint);equityLayout->addLayout(ownerButtons);
        AddOwner();AddOwner();inputs->addWidget(m_equity);layout->addStretch(1);
        m_message=new QLabel(QStringLiteral("先上传资料，再生成报告。"),this);m_message->setObjectName("integratedReportStatus");m_message->setTextFormat(Qt::PlainText);m_message->setWordWrap(true);m_message->setTextInteractionFlags(Qt::TextSelectableByMouse);layout->addWidget(m_message);
        auto* actions=new QHBoxLayout;m_controls=new QWidget(this);auto* controlLayout=new QHBoxLayout(m_controls);controlLayout->setContentsMargins(0,0,0,0);
        m_hideCompany=new QCheckBox(QStringLiteral("隐藏公司名称"),m_controls);m_hideCompany->setChecked(true);controlLayout->addWidget(m_hideCompany);
        m_theme=new QComboBox(m_controls);m_theme->setObjectName("integratedTheme");for(const auto& theme:FinancialHtmlThemeOptions())m_theme->addItem(theme.label,theme.value);const int random=m_theme->findData("random");if(random>=0)m_theme->setCurrentIndex(random);controlLayout->addWidget(new QLabel(QStringLiteral("图文主题"),m_controls));controlLayout->addWidget(m_theme);controlLayout->addStretch();
        m_htmlFormat=new QRadioButton("HTML",m_controls);m_htmlFormat->setObjectName("integratedFormatHtml");m_wordFormat=new QRadioButton("Word",m_controls);m_wordFormat->setObjectName("integratedFormatWord");m_htmlFormat->setChecked(true);controlLayout->addWidget(m_htmlFormat);controlLayout->addWidget(m_wordFormat);actions->addWidget(m_controls,1);
        m_generate=new QPushButton(QStringLiteral("生成报告"),this);m_generate->setObjectName("integratedGenerate");m_generate->setMinimumHeight(40);m_generate->setStyleSheet("QPushButton{background:#1f6feb;color:white;border:1px solid #1f6feb;border-radius:6px;padding:8px 24px;font-weight:600}QPushButton:hover{background:#195fc9}QPushButton:disabled{background:#e1e5ea;color:#596572;border-color:#d6dce3}");
        m_cancel=new QPushButton(QStringLiteral("取消生成"),this);m_cancel->setObjectName("integratedCancel");m_cancel->hide();m_retryOutput=new QPushButton(QStringLiteral("更换保存位置"),this);m_retryOutput->setObjectName("integratedRetryLocation");m_retryOutput->hide();actions->addWidget(m_retryOutput);actions->addWidget(m_generate);actions->addWidget(m_cancel);layout->addLayout(actions);
        m_batch->SetChanged([this]{CheckEquitySubject();RefreshReadiness();Changed();});
        connect(m_parameters,&AnalysisParametersWidget::ParametersChanged,this,[this]{m_parametersEdited=true;UpdateParameterSummary();RefreshReadiness();Changed();});
        connect(m_theme,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[this]{Changed();});connect(m_hideCompany,&QCheckBox::toggled,this,[this]{Changed();});
        connect(m_htmlFormat,&QRadioButton::toggled,this,[this](bool checked){if(checked){m_requestedFormat="html";Changed();}});connect(m_wordFormat,&QRadioButton::toggled,this,[this](bool checked){if(checked){m_requestedFormat="docx";Changed();}});
        for(int i=0;i<m_groups.size();++i)connect(m_groups[i],&QCheckBox::toggled,this,[this,i](bool checked){m_groupChoice[i]=checked?1:0;Changed();m_equity->setVisible(m_groups[4]->isChecked());});
        connect(m_target,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[this]{UpdateTotal();Changed();});
        connect(add,&QPushButton::clicked,this,[this]{if(m_shareholders->rowCount()<10){AddOwner();Changed();}});connect(remove,&QPushButton::clicked,this,[this]{if(m_shareholders->currentRow()>=0){m_shareholders->removeRow(m_shareholders->currentRow());UpdateTotal();Changed();}});
        connect(m_generate,&QPushButton::clicked,this,[this]{if(!m_reportPath.isEmpty())OpenReport();else Start();});
        connect(m_cancel,&QPushButton::clicked,this,[this]{
            if(m_job && !m_job->cancelled->exchange(true))
                m_message->setText(QStringLiteral("正在取消，本次结果不会保存。"));
        });
        connect(m_retryOutput,&QPushButton::clicked,this,[this]{const auto directory=QFileDialog::getExistingDirectory(this,QStringLiteral("选择报告保存位置"),m_outputDirectory);if(!directory.isEmpty()){SetOutputDirectory(directory);Start();}});
        UpdateParameterSummary();RefreshReadiness();UpdateActions();
        m_observedRevision=m_authorization->Revision();
        m_authorization->Watch(this,[this]{
            if(m_authorization->Revision()==m_observedRevision)return;
            m_observedRevision=m_authorization->Revision();
            m_batch->Cancel();m_batch->RefreshAuthorization();RefreshReadiness();Changed();
        });
        m_progress=new QTimer(this);m_progress->setInterval(150);
        connect(m_progress,&QTimer::timeout,this,[this]{
            if(!m_job || !isVisible())return;
            const QStringList phases{QStringLiteral("读取财报与分析"),QStringLiteral("生成财税内容"),QStringLiteral("分析进销项"),QStringLiteral("核对资料期间"),QStringLiteral("生成企业科目建议"),QStringLiteral("生成股权章节"),QStringLiteral("展示附件与整合目录")};
            if(!m_job->cancelled->load())m_message->setText(m_job->publishing?(m_job->request.format=="docx"?QStringLiteral("正在转换 Word 正文、表格与图形，可随时取消…"):QStringLiteral("正在保存综合报告…")):phases.value(m_job->phase.load())+QStringLiteral("…"));
        });
    }
    void showEvent(QShowEvent* event) override{QWidget::showEvent(event);if(m_job)m_progress->start();}
    void hideEvent(QHideEvent* event) override{QWidget::hideEvent(event);m_progress->stop();}
    ~ReportCenterPage() override{if(m_readiness){m_readiness->cancelled.store(true);m_readiness->wait();}if(m_job){m_job->cancelled->store(true);m_job->wait();}}
    void SetOutputDirectory(const QString& directory){m_outputDirectory=directory;}
private:
    void CheckEquitySubject(){
        if(m_batch->Busy())return;
        const QString catalog=m_batch->Catalog().value("directory").toString();if(catalog.isEmpty())return;
        QStringList names;for(const auto& value:m_batch->Selection().value("sourceCompanies").toArray()){const QString name=IntegratedReportGenerator::NormalizeCompany(value.toString());if(!name.isEmpty()&&!names.contains(name))names<<name;}
        const bool unknownReplacement=names.size()!=1&&!m_equityCatalog.isEmpty()&&catalog!=m_equityCatalog&&m_batch->Catalog().value("replaced").toBool();
        if(unknownReplacement||(names.size()==1&&!m_equitySubject.isEmpty()&&m_equitySubject!=names.first())){
            for(int i=0;i<m_shareholders->rowCount();++i){auto* share=static_cast<QDoubleSpinBox*>(m_shareholders->cellWidget(i,1));QSignalBlocker block(share);share->setValue(0);}
            UpdateTotal();m_equity->setTitle(unknownReplacement?QStringLiteral("新资料企业未确定，请重新填写股权"):QStringLiteral("企业已切换，请重新填写股权"));
        }
        m_equityCatalog=catalog;if(names.size()==1)m_equitySubject=names.first();
    }
    void ApplyAvailability(){
        const QStringList titles{QStringLiteral("财务分析"),QStringLiteral("税务分析"),
            InvoiceNotice::Scope(!m_batch->Paths("purchase").isEmpty(), !m_batch->Paths("sales").isEmpty()),QStringLiteral("企业科目建议"),QStringLiteral("股权结构")};
        const QStringList modules{"financial-statements","financial-statements","purchase-sales-invoices","smart-tax","smart-tax"};
        const auto selected=m_batch->Selection().value("selected").toObject();
        for(int i=0;i<5;++i){
            const bool permission=m_authorization->Allows(modules[i]);const bool enabled=permission&&(i==4||(!m_readiness&&m_batch->Ready()&&m_ready[i]));
            QString reason;if(!permission)reason=QStringLiteral("无权限");
            else if(i==4)reason=EquityReady()?QStringLiteral("已填写"):QStringLiteral("待填写");
            else if(m_readiness||m_batch->Busy())reason=QStringLiteral("核验中");
            else if(enabled)reason=i==2&&!m_reasons[i].isEmpty()?m_reasons[i]:QStringLiteral("可生成");
            else if(!m_reasons[i].isEmpty())reason=m_reasons[i];
            else if(i==2)reason=m_batch->Selection().value("availabilityProblems").toArray().isEmpty()?QStringLiteral("缺进项或销项"):QStringLiteral("发票明细需补充");
            else if(selected.value("balance").toArray().isEmpty())reason=QStringLiteral("缺资产负债表");
            else if(i<2&&selected.value("profit").toArray().isEmpty())reason=QStringLiteral("缺利润表");
            else reason=QStringLiteral("资料待确认");
            QSignalBlocker block(m_groups[i]);m_groups[i]->setEnabled(permission);m_groups[i]->setChecked(permission&&(m_groupChoice[i]==1||(enabled&&m_groupChoice[i]==-1)));
            const QString shortReason=reason.size()>12&&!enabled?QStringLiteral("资料需补充"):reason;
            m_groups[i]->setText(titles[i]+QStringLiteral(" · ")+shortReason);m_groups[i]->setToolTip(reason);m_groups[i]->setAccessibleDescription(reason);
        }
        m_equity->setVisible(m_groups[4]->isChecked());
    }
    void RefreshReadiness(){
        const auto request=Request();
        const QString key=QString::fromUtf8(QJsonDocument(QJsonObject{{"selection",m_batch->Selection()},{"parameters",request.parameters.Summary()},{"revision",QString::number(request.authorizationRevision)}}).toJson(QJsonDocument::Compact));
        if(!m_batch->Ready()){
            if(m_readiness)m_readiness->cancelled.store(true);m_readinessKey.clear();m_invoiceWarning.clear();m_ready={false,false,false,false};m_reasons=QStringList{QString(),QString(),QString(),QString()};ApplyAvailability();return;
        }
        if(m_readiness){if(m_readiness->key!=key)m_readiness->cancelled.store(true);ApplyAvailability();return;}
        if(m_readinessKey==key){ApplyAvailability();return;}
        auto* task=new ReportReadinessTask(this);task->key=key;task->request=request;
        const auto selected=m_batch->Selection().value("selected").toObject();task->financialComplete=!selected.value("balance").toArray().isEmpty()&&!selected.value("profit").toArray().isEmpty();
        m_readiness=task;m_readinessKey=key;setProperty("reportReadinessBusy",true);ApplyAvailability();
        connect(task,&QThread::finished,this,[this,task]{
            const bool accepted=task->Active();m_readiness=nullptr;setProperty("reportReadinessBusy",false);
            if(accepted){m_ready=task->ready;m_reasons=task->reasons;
                for(auto& reason:m_reasons)if(!reason.isEmpty())reason=CustomerError::Safe(reason);
                m_invoiceWarning=task->invoiceWarning.isEmpty()?QString():CustomerError::Safe(task->invoiceWarning);}else m_readinessKey.clear();
            task->deleteLater();RefreshReadiness();Changed();
        });task->start();
    }
    void AddOwner(){
        const int row=m_shareholders->rowCount();m_shareholders->insertRow(row);auto* type=new QComboBox(m_shareholders);type->addItems({QStringLiteral("自然人"),QStringLiteral("有限公司"),QStringLiteral("个人独资企业"),QStringLiteral("合伙企业")});
        auto* share=new QDoubleSpinBox(m_shareholders);share->setRange(0,100);share->setDecimals(2);share->setSuffix(" %");auto* gp=new QCheckBox(m_shareholders);gp->setAccessibleName(QStringLiteral("第%1位股东为GP普通合伙人").arg(row+1));
        m_shareholders->setCellWidget(row,0,type);m_shareholders->setCellWidget(row,1,share);m_shareholders->setCellWidget(row,2,gp);
        connect(type,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[this]{Changed();});
        connect(share,static_cast<void(QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),this,[this]{UpdateTotal();Changed();});connect(gp,&QCheckBox::toggled,this,[this]{Changed();});UpdateTotal();
    }
    void UpdateTotal(){
        double total=0;for(int row=0;row<m_shareholders->rowCount();++row){total+=static_cast<QDoubleSpinBox*>(m_shareholders->cellWidget(row,1))->value();static_cast<QCheckBox*>(m_shareholders->cellWidget(row,2))->setEnabled(m_target->currentIndex()==1);}if(m_total)m_total->setText(QStringLiteral("比例合计：%1%").arg(total,0,'f',2));m_shareholders->setColumnHidden(2,m_target->currentIndex()!=1);UpdateActions();
    }
    void UpdateParameterSummary(){
        m_parameterSummary->setText(m_parametersEdited?QStringLiteral("已修改参数"):QStringLiteral("当前为默认值，请按企业情况选择"));
        m_parameterSummary->setStyleSheet("color:#596572");
    }
    bool EquityReady()const{
        if(!m_authorization->Allows("smart-tax")||m_shareholders->rowCount()<1)return false;
        double total=0;for(int i=0;i<m_shareholders->rowCount();++i)total+=static_cast<QDoubleSpinBox*>(m_shareholders->cellWidget(i,1))->value();
        return qAbs(total-100)<=0.001;
    }
    bool OtherReportsSelected()const{for(int i=0;i<4;++i)if(m_groups[i]->isEnabled()&&m_groups[i]->isChecked()&&m_ready[i])return true;return false;}
    bool CanGenerate()const{
        if(m_job||m_readiness||m_batch->Busy()||(m_batch->HasFiles()&&!m_batch->Ready()))return false;
        for(int i=0;i<4;++i)if(m_groups[i]->isChecked()&&!m_ready[i])return false;
        bool any=false;for(auto* group:m_groups)any=any||group->isChecked();if(!any)return false;
        if(!m_batch->HasFiles()&&!m_groups[4]->isChecked())return false;
        return OtherReportsSelected()||(m_groups[4]->isChecked()&&EquityReady());
    }
    void UpdateActions(){
        if(!m_generate)return;const bool generating=m_job!=nullptr;
        ApplyAvailability();
        QStringList required;
        if(m_groups.size()>=4){
            if(m_groups[0]->isChecked()||m_groups[1]->isChecked())required<<"balance"<<"profit";
            else if(m_groups[3]->isChecked())required<<"balance";
            if(m_groups[2]->isChecked())required<<"invoice";
        }
        m_batch->SetRequestedMaterials(required);
        m_generate->setEnabled(!m_reportPath.isEmpty()||CanGenerate());m_generate->setText(!m_reportPath.isEmpty()?QStringLiteral("打开报告"):m_lastFailure?QStringLiteral("重试生成"):QStringLiteral("生成报告"));
        m_inputs->setEnabled(!generating);m_controls->setEnabled(!generating);m_cancel->setVisible(generating);m_retryOutput->setVisible(m_saveFailure&&!generating);
    }
    void Changed(){++m_sequence;m_reportPath.clear();m_lastFailure=false;m_saveFailure=false;if(m_job)m_job->cancelled->store(true);else if(m_message){
        QString message=!m_batch->HasFiles()?(CanGenerate()?QString():QStringLiteral("先上传资料，再生成报告。")):!m_batch->Ready()?QStringLiteral("请先处理资料中的待确认项目。"):QString();
        if(m_groups[4]->isChecked()&&!EquityReady())message=OtherReportsSelected()?QStringLiteral("其他报告已就绪；股权待填写，可在生成时选择本次不含股权。"):QStringLiteral("股权待填写；请填写持股比例，或上传资料生成其他报告。");
        for(int i=0;i<4;++i)if(m_groups[i]->isChecked()&&!m_ready[i]){message=InputFeedback::Guidance(m_reasons[i],QStringLiteral("所选报告资料尚未就绪，请按上方说明补充资料，或取消对应报告。"));break;}
        if (m_batch->Ready() && !m_readiness && !m_ready[0] && !m_reasons[0].isEmpty()) {
            const auto hint = InputFeedback::Guidance(m_reasons[0], QString());
            if (!hint.isEmpty() && m_authorization->Allows("financial-statements")) message = hint;
        }
        if(m_readiness)message=QStringLiteral("正在核验哪些报告可以生成…");
        m_message->setText(message);
    }UpdateActions();}

    IntegratedReportRequest Request()const{
        IntegratedReportRequest request;request.financialFiles=m_batch->Paths("financial");request.invoiceFiles=QStringList{m_batch->Paths("purchase").value(0),m_batch->Paths("sales").value(0)};request.inputStorage=m_batch->Storage();
        request.purchaseFiles=m_batch->Paths("purchase");request.salesFiles=m_batch->Paths("sales");
        const auto catalog=m_batch->Catalog();const auto files=catalog.value("files").toArray();
        for(const auto& selected:m_batch->Selection().value("appendix").toArray()){
            const auto file=files[selected.toInt()].toObject();IntegratedReportAttachment attachment;
            attachment.path=file.value("path").toString();attachment.originalPath=file.value("originalPath").toString();
            for(const auto& path:file.value("originalPaths").toArray())attachment.originalPaths<<path.toString();
            attachment.snapshotHash=file.value("sha256").toString();
            const auto names=file.value("sources").toArray();attachment.name=names.isEmpty()?QStringLiteral("资料"):names[0].toString();
            attachment.invoice=file.value("inspection").toObject().contains("invoice");
            attachment.invoiceAppendixCells=WordInvoiceAppendix::PresentationCost(file.value("inspection").toObject());
            attachment.module=attachment.invoice?"purchase-sales-invoices":"financial-statements";request.attachments<<attachment;
            const auto info=file.value("inspection").toObject();for(const auto& company:info.value("companies").toArray())if(!company.toString().isEmpty())request.sourceCompanies<<company.toString();
        }
        request.sourceCompanies.clear();for(const auto& name:m_batch->Selection().value("sourceCompanies").toArray())request.sourceCompanies<<name.toString();
        request.invoiceTableNotices=m_batch->Selection().value("invoiceTableNotices").toArray();
        request.sourceIdentities=m_batch->Selection().value("sourceIdentities").toArray();
        request.analysisSources=m_batch->Selection().value("analysisSources").toArray();for(const auto& value:request.analysisSources){const auto mapping=value.toObject();request.sourceFingerprints[mapping.value("path").toString()]=mapping.value("sha256").toString();request.sourceFingerprints[mapping.value("sourcePath").toString()]=mapping.value("sourceSha256").toString();}
        const auto fingerprints=catalog.value("sourceFingerprints").toObject();
        for(auto it=fingerprints.begin();it!=fingerprints.end();++it)request.sourceFingerprints[it.key()]=it.value().toString();
        request.parameters=m_parameters->Parameters();request.hideCompany=m_hideCompany->isChecked();request.parameters.reportAppearance.financialHtmlTheme=m_theme->currentData().toString();request.parameters.reportAppearance.taxHtmlTheme=m_theme->currentData().toString();
        request.format=m_requestedFormat;
        request.includeFinancial=m_groups[0]->isChecked();request.includeTax=m_groups[1]->isChecked();request.includeInvoices=m_groups[2]->isChecked();request.includeClosure=m_groups[3]->isChecked();
        request.includeEquity=m_groups[4]->isChecked();request.targetType=m_target->currentIndex();for(int row=0;row<m_shareholders->rowCount();++row){SmartTaxRequest::Shareholder owner;owner.type=static_cast<QComboBox*>(m_shareholders->cellWidget(row,0))->currentIndex();owner.share=static_cast<QDoubleSpinBox*>(m_shareholders->cellWidget(row,1))->value();owner.generalPartner=m_target->currentIndex()==1&&static_cast<QCheckBox*>(m_shareholders->cellWidget(row,2))->isChecked();request.shareholders<<owner;}
        request.runtimeRoot=QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT"));if(request.runtimeRoot.isEmpty())request.runtimeRoot=QCoreApplication::applicationDirPath();request.authorization=m_authorization;request.authorizationRevision=m_authorization->Revision();return request;
    }
    void Start(){
        if(!CanGenerate())return;if(m_batch->HasFiles()&&!m_batch->Ready()){m_message->setText(QStringLiteral("请先核对资料版本、方向和读取状态。"));return;}
        if(m_groups[4]->isChecked()&&!EquityReady()){
            if(m_equityConfirmation)return;
            auto* dialog=new QMessageBox(QMessageBox::Question,QStringLiteral("股权待填写"),QStringLiteral("其他报告已就绪。现在填写股权，还是本次只生成其他报告？"),QMessageBox::NoButton,this);
            m_equityConfirmation=dialog;dialog->setObjectName("integratedEquityConfirmation");dialog->setAttribute(Qt::WA_DeleteOnClose);dialog->setWindowModality(Qt::WindowModal);
            auto* fill=dialog->addButton(QStringLiteral("去填写"),QMessageBox::RejectRole);auto* skip=dialog->addButton(QStringLiteral("本次不含股权"),QMessageBox::AcceptRole);dialog->setDefaultButton(fill);
            const quint64 sequence=m_sequence;const quint64 revision=m_authorization->Revision();
            connect(dialog,&QMessageBox::finished,this,[this,dialog,skip,sequence,revision]{
                if(sequence!=m_sequence||revision!=m_authorization->Revision())return;
                if(dialog->clickedButton()==skip&&CanGenerate()&&OtherReportsSelected()){auto request=Request();request.includeEquity=false;StartRequest(request);}
                else if(m_shareholders->rowCount())m_shareholders->cellWidget(0,1)->setFocus();
            });dialog->open();return;
        }
        StartRequest(Request());
    }
    void StartRequest(const IntegratedReportRequest& request){
        if (request.includeInvoices && !m_invoiceWarning.isEmpty()) {
            const auto revision = m_sequence;
            if (!InvoiceNotice::Confirm(this, m_invoiceWarning) || revision != m_sequence
                || m_authorization->Revision() != request.authorizationRevision || !CanGenerate()) return;
        }
        const quint64 sequence=++m_sequence;auto* task=new IntegratedReportTask(this);task->request=request;
        task->preflightRoot=m_outputDirectory.isEmpty()?QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).filePath(QStringLiteral("财税分析报告")):m_outputDirectory;
        Run(task,sequence);
    }
    void ShowFailure(const QString& reason,bool word){
        const auto text=word?WordExportDiagnostics::RetryMessage():CustomerError::Safe(reason);
        m_message->setText(text);
        CustomerError::Show(this,text);
    }
    void Run(IntegratedReportTask* task,quint64 sequence){
        m_job=task;if(isVisible())m_progress->start();m_lastFailure=false;m_saveFailure=false;UpdateActions();setProperty("reportCenterBusy",true);
        connect(task,&QThread::finished,this,[this,task,sequence]{
            m_job=nullptr;m_progress->stop();UpdateActions();setProperty("reportCenterBusy",false);task->deleteLater();
            if(sequence!=m_sequence||m_authorization->Revision()!=task->request.authorizationRevision){m_message->setText(QStringLiteral("输入或授权已改变，本次结果作废，请重新生成。"));return;}
            // Publication may already have committed before the queued finished signal is delivered.
            if(task->cancelled->load() && !task->published){m_message->setText(QStringLiteral("已取消生成"));return;}
            if (task->publishing) {
                if (!task->published) {
                    m_lastFailure=true;
                    m_saveFailure=true;
                    ShowFailure(task->error,task->request.format=="docx");
                    UpdateActions();
                    return;
                }
                m_reportPath=task->destination;
                UpdateActions();
                int analysisCount=0;
                for (const auto& section:task->draft.sections)
                    if (section.status!="template") ++analysisCount;
                if (task->draft.missingAttachments)
                    m_message->setText(QStringLiteral("部分附件未能展示，请查看报告附件中的说明。"));
                else if (task->draft.ReadyCount() < analysisCount)
                    m_message->setText(QStringLiteral("有 %1 个板块资料不全，请查看报告中标注的原因。").arg(analysisCount - task->draft.ReadyCount()));
                else m_message->clear();
                OpenReport();
                return;
            }
            if(!task->draft.error.isEmpty()){m_lastFailure=true;m_saveFailure=task->savePreflightFailure;ShowFailure(task->draft.error,task->request.format=="docx");UpdateActions();return;}
            if(!task->draft.confirmationReasons.isEmpty()){
                const auto request=task->request;const auto draft=task->draft;
                auto* confirmation=new QMessageBox(QMessageBox::Question,QStringLiteral("核对报告资料"),draft.confirmationReasons.join("\n\n")+QStringLiteral("\n\n确认继续生成报告吗？"),QMessageBox::Yes|QMessageBox::Cancel,this);
                confirmation->setTextFormat(Qt::PlainText);confirmation->setObjectName("integratedPeriodConfirmation");confirmation->setDefaultButton(QMessageBox::Cancel);confirmation->setAttribute(Qt::WA_DeleteOnClose);confirmation->setWindowModality(Qt::WindowModal);
                connect(confirmation,&QMessageBox::finished,this,[this,request,draft,sequence](int answer){
                    if(answer!=QMessageBox::Yes){m_message->setText(QStringLiteral("已取消，未保存综合报告。"));return;}
                    if(sequence!=m_sequence||m_authorization->Revision()!=request.authorizationRevision){m_message->setText(QStringLiteral("确认期间输入或授权已改变，请重新生成。"));return;}
                    StartPublish(request,draft,sequence,true);
                });confirmation->open();return;
            }
            StartPublish(task->request,task->draft,sequence);
        });task->start();
    }
    void StartPublish(const IntegratedReportRequest& request,const IntegratedReportDraft& draft,quint64 sequence,bool confirmed=false){
        auto* save=new IntegratedReportTask(this);save->request=request;save->draft=draft;save->publishing=true;save->confirmed=confirmed;
        const QString root=m_outputDirectory.isEmpty()?QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).filePath(QStringLiteral("财税分析报告")):m_outputDirectory;
        save->destination=QDir(root).filePath(QStringLiteral("企业综合分析报告_%1_%2.%3").arg(QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss"),QUuid::createUuid().toString().mid(1,8),request.format));Run(save,sequence);
    }
    void OpenReport(){
        QElapsedTimer elapsed;elapsed.start();
        const bool word=m_reportPath.endsWith(".docx",Qt::CaseInsensitive);
        bool offerShorterLocation=false;
        const QString path=word?WordExportOpenPath(m_reportPath,offerShorterLocation):m_reportPath;
        const bool opened=QDesktopServices::openUrl(QUrl::fromLocalFile(path));
        if(word){
            WordExportDiagnostics::Record(WordExportDiagnostics::Open,elapsed.elapsed(),opened?WordExportDiagnostics::Ok:WordExportDiagnostics::OpenFailed);
            if(!opened)ShowFailure(QString(),true);
            m_saveFailure=!opened || offerShorterLocation;
            UpdateActions();
        }else if(!opened)ShowFailure(QStringLiteral("报告已保存，未能自动打开。请在保存的文件夹中用浏览器打开报告。"),false);
    }
    WorkAuthorization m_developmentAuthorization{false};WorkAuthorization* m_authorization;
    ReportBatchPanel* m_batch;AnalysisParametersWidget* m_parameters;QComboBox *m_theme,*m_target;QCheckBox* m_hideCompany;QString m_requestedFormat="html";
    QList<QCheckBox*> m_groups;QGroupBox* m_equity;QTableWidget* m_shareholders;QLabel *m_total=nullptr,*m_message=nullptr;
    QWidget *m_inputs=nullptr,*m_controls=nullptr;QRadioButton *m_htmlFormat=nullptr,*m_wordFormat=nullptr;QLabel* m_parameterSummary=nullptr;bool m_parametersEdited=false,m_lastFailure=false,m_saveFailure=false;
    QPushButton *m_generate=nullptr,*m_cancel=nullptr,*m_retryOutput=nullptr;QTimer* m_progress=nullptr;IntegratedReportTask* m_job=nullptr;quint64 m_sequence=0,m_observedRevision=0;QString m_outputDirectory,m_reportPath;
    QPointer<QMessageBox> m_equityConfirmation;
    QString m_invoiceWarning;
    ReportReadinessTask* m_readiness=nullptr;QString m_readinessKey;
    QString m_equitySubject,m_equityCatalog;
    QList<bool> m_ready{false,false,false,false};QStringList m_reasons{QString(),QString(),QString(),QString()};
    int m_groupChoice[5]={-1,-1,-1,-1,-1};
};
#endif
