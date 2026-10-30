#ifndef INTEGRATEDREPORTPAGE_H
#define INTEGRATEDREPORTPAGE_H
#include "integratedreportgenerator.h"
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

// Immutable inputs cross the thread seam; the worker never reads a QWidget.
class IntegratedReportTask : public QThread {
public:
    IntegratedReportRequest request;
    IntegratedReportDraft draft;
    QString destination, error;
    std::shared_ptr<std::atomic<bool>> cancelled{new std::atomic<bool>(false)};
    std::atomic<int> phase{0};
    bool publishing=false, published=false, confirmed=false;
    explicit IntegratedReportTask(QObject* parent) : QThread(parent) {}
protected:
    void run() override {
        if(publishing)published=IntegratedReportGenerator::Publish(request,draft,destination,cancelled,error,confirmed);
        else draft=IntegratedReportGenerator::Build(request,cancelled,[this](int value){phase.store(value);});
    }
};

class ReportCenterPage : public QWidget {
public:
    explicit ReportCenterPage(WorkAuthorization* authorization,QWidget* parent=nullptr)
        : QWidget(parent),m_authorization(authorization?authorization:&m_developmentAuthorization) {
        setObjectName("reportCenterPage");
        auto* layout=new QVBoxLayout(this);layout->setContentsMargins(16,10,16,10);layout->setSpacing(6);
        auto* title=new QLabel(QStringLiteral("报告中心"),this);title->setObjectName("pageTitle");layout->addWidget(title);
        auto* description=new QLabel(QStringLiteral("上传同一企业的资料，填写股权信息，生成 HTML 或 Word 综合报告。未提供的章节会明确标注。"),this);
        description->setObjectName("pageDescription");description->hide();title->setToolTip(description->text());
        auto* body=this;
        m_batch=new ReportBatchPanel(body);m_batch->SetAuthorization(m_authorization);layout->addWidget(m_batch);
        QString runtime=QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT"));if(runtime.isEmpty())runtime=QCoreApplication::applicationDirPath();m_batch->SetRuntime(runtime);
        auto* right=this;auto* inputs=layout;
        auto* groups=new QHBoxLayout;groups->addWidget(new QLabel(QStringLiteral("生成内容"),this));
        const QStringList keys{"financial","tax","invoices","closure","equity"},labels{QStringLiteral("财务分析"),QStringLiteral("税务分析"),QStringLiteral("进销项分析"),QStringLiteral("企业科目建议"),QStringLiteral("股权结构")};
        for(int i=0;i<keys.size();++i){auto* box=new QCheckBox(labels[i],this);box->setObjectName("reportInclude_"+keys[i]);box->setChecked(i<4);m_groups<<box;groups->addWidget(box);}groups->addStretch();layout->addLayout(groups);
        m_parameters=new AnalysisParametersWidget(right);m_parameters->setObjectName("integratedParameters");
        AnalysisParameters defaults;defaults.industry="software-internet";defaults.taxpayerType="small-scale";defaults.enterpriseSize="small-micro";defaults.region="town";
        m_parameters->SetParameters(defaults);inputs->addWidget(m_parameters);
        m_parameters->findChild<QWidget*>("analysisParametersHeader")->hide();m_parameters->findChild<QWidget*>("analysisParametersBody")->layout()->setContentsMargins(8,2,8,6);
        m_parameters->setStyleSheet("QWidget#integratedParameters{background:#f3f7fc;border:1px solid #ceddec;border-radius:6px}");
        m_theme=new QComboBox(this);m_theme->setObjectName("integratedTheme");for(const auto& theme:FinancialHtmlThemeOptions())m_theme->addItem(theme.label,theme.value);
        const int random=m_theme->findData("random");if(random>=0)m_theme->setCurrentIndex(random);
        m_hideCompany=new QCheckBox(QStringLiteral("隐藏公司名称"),this);m_hideCompany->setChecked(true);m_hideCompany->setToolTip(QStringLiteral("仅处理报告显示，保留原始资料。"));
        m_equity=new QGroupBox(QStringLiteral("股权结构 · 勾选后填写"),body);m_equity->setObjectName("integratedEquity");
        auto* equityLayout=new QVBoxLayout(m_equity);equityLayout->setContentsMargins(8,8,8,6);equityLayout->setSpacing(4);m_equity->setToolTip(QStringLiteral("填写1–10位股东，持股比例合计须为100%。"));
        m_equity->setStyleSheet("QGroupBox#integratedEquity{background:#f1f9f8;border:1px solid #c6ddda;border-radius:6px;margin-top:14px}QGroupBox#integratedEquity::title{subcontrol-origin:margin;left:8px;padding:0 4px;color:#255c62}");
        m_target=new QComboBox(m_equity);m_target->setObjectName("integratedTargetType");m_target->addItems({QStringLiteral("有限公司"),QStringLiteral("合伙企业")});
        m_shareholders=new QTableWidget(0,3,m_equity);m_shareholders->setObjectName("integratedShareholders");m_shareholders->setHorizontalHeaderLabels({QStringLiteral("股东身份"),QStringLiteral("持股比例（%）"),QStringLiteral("GP 普通合伙人")});
        m_shareholders->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);m_shareholders->horizontalHeader()->setFixedHeight(24);m_shareholders->verticalHeader()->setDefaultSectionSize(26);m_shareholders->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);m_shareholders->setMinimumHeight(76);equityLayout->addWidget(m_shareholders);
        auto* ownerActions=new QHBoxLayout;auto* add=new QPushButton(QStringLiteral("添加股东"),m_equity);add->setObjectName("integratedAddOwner");
        auto* remove=new QPushButton(QStringLiteral("删除所选股东"),m_equity);remove->setObjectName("integratedRemoveOwner");m_total=new QLabel(m_equity);
        ownerActions->addWidget(new QLabel(QStringLiteral("企业类型"),m_equity));ownerActions->addWidget(m_target);ownerActions->addWidget(add);ownerActions->addWidget(remove);ownerActions->addStretch();ownerActions->addWidget(m_total);equityLayout->insertLayout(0,ownerActions);
        AddOwner();AddOwner();m_equity->setEnabled(false);inputs->addWidget(m_equity,1);
        m_message=new QLabel(QStringLiteral("一次导入可自动识别多个工作表；所有保留资料进入附件，客户交流模板固定置于末尾。"),this);m_message->setObjectName("integratedReportStatus");m_message->setWordWrap(true);m_message->setTextInteractionFlags(Qt::TextSelectableByMouse);layout->addWidget(m_message);
        auto* actions=new QHBoxLayout;actions->addWidget(new QLabel(QStringLiteral("图文主题"),this));actions->addWidget(m_theme);actions->addWidget(m_hideCompany);actions->addStretch();
        m_generate=new QPushButton(QStringLiteral("生成HTML报告"),this);m_generate->setObjectName("integratedGenerate");m_generate->setMinimumHeight(40);
        m_generateWord=new QPushButton(QStringLiteral("生成Word报告"),this);m_generateWord->setObjectName("integratedGenerateWord");m_generateWord->setMinimumHeight(40);
        m_cancel=new QPushButton(QStringLiteral("取消生成"),this);m_cancel->setObjectName("integratedCancel");m_cancel->hide();
        actions->addWidget(m_generate);actions->addWidget(m_generateWord);actions->addWidget(m_cancel);layout->addLayout(actions);
        m_batch->SetChanged([this]{Changed();const bool enabled=!m_job&&!m_batch->Busy();m_generate->setEnabled(enabled);m_generateWord->setEnabled(enabled);});
        connect(m_parameters,&AnalysisParametersWidget::ParametersChanged,this,[this]{Changed();});
        connect(m_theme,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[this]{Changed();});connect(m_hideCompany,&QCheckBox::toggled,this,[this]{Changed();});
        for(auto* box:m_groups)connect(box,&QCheckBox::toggled,this,[this]{
            Changed();m_equity->setEnabled(m_groups[4]->isChecked());QStringList needed;
            if(m_groups[0]->isChecked()||m_groups[1]->isChecked()||m_groups[3]->isChecked())needed<<"balance";
            if(m_groups[0]->isChecked()||m_groups[1]->isChecked())needed<<"profit";
            if(m_groups[2]->isChecked())needed<<"purchase"<<"sales";m_batch->SetAnalysisRoles(needed);
        });
        connect(m_target,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[this]{UpdateTotal();Changed();});
        connect(add,&QPushButton::clicked,this,[this]{if(m_shareholders->rowCount()<10){AddOwner();Changed();}});
        connect(remove,&QPushButton::clicked,this,[this]{if(m_shareholders->currentRow()>=0){m_shareholders->removeRow(m_shareholders->currentRow());UpdateTotal();Changed();}});
        connect(m_generate,&QPushButton::clicked,this,[this]{m_requestedFormat="html";Start();});connect(m_generateWord,&QPushButton::clicked,this,[this]{m_requestedFormat="docx";Start();});connect(m_cancel,&QPushButton::clicked,this,[this]{Changed();m_message->setText(QStringLiteral("正在取消，本次结果不会保存。"));});
        auto* timer=new QTimer(this);timer->setInterval(150);m_observedRevision=m_authorization->Revision();
        connect(timer,&QTimer::timeout,this,[this]{
            if(m_authorization->Revision()!=m_observedRevision){m_observedRevision=m_authorization->Revision();m_batch->Cancel();m_batch->RefreshAuthorization();Changed();}if(!m_job)return;
            const QStringList phases{QStringLiteral("读取财报与分析"),QStringLiteral("生成财税内容"),QStringLiteral("分析进销项"),QStringLiteral("核对资料期间"),QStringLiteral("生成企业科目建议"),QStringLiteral("生成股权章节"),QStringLiteral("展示附件与整合目录")};
            if(!m_job->cancelled->load())m_message->setText(m_job->publishing?(m_job->request.format=="docx"?QStringLiteral("正在转换 Word 正文、表格与图形，可随时取消…"):QStringLiteral("正在保存综合报告…")):phases.value(m_job->phase.load())+QStringLiteral("…"));
        });timer->start();
    }
    ~ReportCenterPage() override{if(m_job){m_job->cancelled->store(true);m_job->wait();}}
    void SetOutputDirectory(const QString& directory){m_outputDirectory=directory;}
private:
    void AddOwner(){
        const int row=m_shareholders->rowCount();m_shareholders->insertRow(row);auto* type=new QComboBox(m_shareholders);type->addItems({QStringLiteral("自然人"),QStringLiteral("有限公司"),QStringLiteral("个人独资企业"),QStringLiteral("合伙企业")});
        auto* share=new QDoubleSpinBox(m_shareholders);share->setRange(0,100);share->setDecimals(2);share->setSuffix(" %");auto* gp=new QCheckBox(m_shareholders);gp->setAccessibleName(QStringLiteral("第%1位股东为GP普通合伙人").arg(row+1));
        m_shareholders->setCellWidget(row,0,type);m_shareholders->setCellWidget(row,1,share);m_shareholders->setCellWidget(row,2,gp);
        connect(type,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[this]{Changed();});
        connect(share,static_cast<void(QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),this,[this]{UpdateTotal();Changed();});connect(gp,&QCheckBox::toggled,this,[this]{Changed();});UpdateTotal();
    }
    void UpdateTotal(){
        double total=0;for(int row=0;row<m_shareholders->rowCount();++row){total+=static_cast<QDoubleSpinBox*>(m_shareholders->cellWidget(row,1))->value();static_cast<QCheckBox*>(m_shareholders->cellWidget(row,2))->setEnabled(m_target->currentIndex()==1);}if(m_total)m_total->setText(QStringLiteral("比例合计：%1%").arg(total,0,'f',2));
    }
    void Changed(){++m_sequence;m_reportPath.clear();if(m_job)m_job->cancelled->store(true);else if(m_message)m_message->setText(QStringLiteral("资料或参数已更新，请生成综合报告。"));}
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
            attachment.module=attachment.invoice?"purchase-sales-invoices":"financial-statements";request.attachments<<attachment;
            const auto info=file.value("inspection").toObject();for(const auto& company:info.value("companies").toArray())if(!company.toString().isEmpty())request.sourceCompanies<<company.toString();
        }
        request.sourceCompanies.clear();for(const auto& name:m_batch->Selection().value("sourceCompanies").toArray())request.sourceCompanies<<name.toString();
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
        if(m_job||m_batch->Busy())return;if(m_batch->HasFiles()&&!m_batch->Ready()){m_message->setText(QStringLiteral("请先核对资料版本、方向和读取状态。"));return;}const auto request=Request();
        const quint64 sequence=++m_sequence;auto* task=new IntegratedReportTask(this);task->request=request;Run(task,sequence);
    }
    void Run(IntegratedReportTask* task,quint64 sequence){
        m_job=task;m_generate->setEnabled(false);m_generateWord->setEnabled(false);m_cancel->show();setProperty("reportCenterBusy",true);
        connect(task,&QThread::finished,this,[this,task,sequence]{
            m_job=nullptr;m_generate->setEnabled(true);m_generateWord->setEnabled(true);m_cancel->hide();setProperty("reportCenterBusy",false);task->deleteLater();
            if(sequence!=m_sequence||task->cancelled->load()||m_authorization->Revision()!=task->request.authorizationRevision){m_message->setText(QStringLiteral("输入或授权已改变，本次结果作废，请重新生成。"));return;}
            if(task->publishing){if(!task->published){m_message->setText(task->error);return;}m_reportPath=task->destination;int analysisCount=0;for(const auto& section:task->draft.sections)if(section.status!="template")++analysisCount;m_message->setText(QStringLiteral("已生成 %1 / %2 个资料板块，交流模板已附于末尾；未就绪章节已标注原因。\n%3").arg(task->draft.ReadyCount()).arg(analysisCount).arg(m_reportPath));OpenReport();return;}
            if(!task->draft.error.isEmpty()){m_message->setText(task->draft.error);return;}
            if(!task->draft.confirmationReasons.isEmpty()){
                const auto request=task->request;const auto draft=task->draft;
                auto* confirmation=new QMessageBox(QMessageBox::Question,QStringLiteral("核对企业与资料期间"),draft.confirmationReasons.join("\n\n")+QStringLiteral("\n\n确认用于同一份综合报告吗？"),QMessageBox::Yes|QMessageBox::Cancel,this);
                confirmation->setObjectName("integratedPeriodConfirmation");confirmation->setDefaultButton(QMessageBox::Cancel);confirmation->setAttribute(Qt::WA_DeleteOnClose);confirmation->setWindowModality(Qt::WindowModal);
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
    void OpenReport(){if(!QDesktopServices::openUrl(QUrl::fromLocalFile(m_reportPath)))m_message->setText(QStringLiteral("报告已保存，默认应用未能打开，请从此位置打开：\n%1").arg(m_reportPath));}
    WorkAuthorization m_developmentAuthorization{false};WorkAuthorization* m_authorization;
    ReportBatchPanel* m_batch;AnalysisParametersWidget* m_parameters;QComboBox *m_theme,*m_target;QCheckBox* m_hideCompany;QString m_requestedFormat="html";
    QList<QCheckBox*> m_groups;QGroupBox* m_equity;QTableWidget* m_shareholders;QLabel *m_total=nullptr,*m_message=nullptr;
    QPushButton *m_generate=nullptr,*m_cancel=nullptr,*m_generateWord=nullptr;IntegratedReportTask* m_job=nullptr;quint64 m_sequence=0,m_observedRevision=0;QString m_outputDirectory,m_reportPath;
};
#endif
