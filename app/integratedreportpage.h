#ifndef INTEGRATEDREPORTPAGE_H
#define INTEGRATEDREPORTPAGE_H
#include "integratedreportgenerator.h"
#include "fileslotwidget.h"
#include "analysisparameterswidget.h"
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
        auto* layout=new QVBoxLayout(this);layout->setContentsMargins(32,24,32,20);layout->setSpacing(12);
        auto* title=new QLabel(QStringLiteral("报告中心"),this);title->setObjectName("pageTitle");layout->addWidget(title);
        auto* description=new QLabel(QStringLiteral("上传同一企业的资料，填写股权信息，生成 HTML 或 Word 综合报告。未提供的章节会明确标注。"),this);
        description->setObjectName("pageDescription");description->setWordWrap(true);layout->addWidget(description);
        auto* scroll=new QScrollArea(this);scroll->setObjectName("reportCenterInputs");scroll->setWidgetResizable(true);scroll->setFrameShape(QFrame::NoFrame);
        auto* body=new QWidget(scroll);auto* inputs=new QVBoxLayout(body);inputs->setContentsMargins(0,0,12,0);inputs->setSpacing(18);
        auto* financial=new QGroupBox(QStringLiteral("财务报表 · 用于财务、税务与企业科目建议章节"),body);auto* financialLayout=new QVBoxLayout(financial);
        m_financial=new FileSlotWidget(FileRequirement("integrated-financial",QStringLiteral("财务报表"),QStringLiteral("资产负债表与利润表，可同文件；支持 Excel 或文本型 PDF"),{"xlsx","xls","pdf"},false),financial,true);
        m_supplement=new FileSlotWidget(FileRequirement("integrated-supplement",QStringLiteral("补充财务报表（可选）"),QStringLiteral("两张表分开时选择第二份同期间文件；扫描图片 PDF 暂不支持"),{"xlsx","xls","pdf"},false),financial,true);
        financialLayout->addWidget(m_financial);financialLayout->addWidget(m_supplement);inputs->addWidget(financial);
        auto* invoices=new QGroupBox(QStringLiteral("进销项明细 · 用于进销项分析与数据附件"),body);auto* invoicesLayout=new QVBoxLayout(invoices);
        m_purchase=new FileSlotWidget(FileRequirement("integrated-purchase",QStringLiteral("进项发票明细"),QStringLiteral("税务平台导出的进项明细 Excel，进销项至少提供一侧即可"),{"xlsx","xls"},false),invoices,true);
        m_sales=new FileSlotWidget(FileRequirement("integrated-sales",QStringLiteral("销项发票明细"),QStringLiteral("税务平台导出的销项明细 Excel"),{"xlsx","xls"},false),invoices,true);
        invoicesLayout->addWidget(m_purchase);invoicesLayout->addWidget(m_sales);
        inputs->addWidget(invoices);
        m_parameters=new AnalysisParametersWidget(body);m_parameters->setObjectName("integratedParameters");
        AnalysisParameters defaults;defaults.industry="software-internet";defaults.taxpayerType="small-scale";defaults.enterpriseSize="small-micro";defaults.region="town";
        m_parameters->SetParameters(defaults);inputs->addWidget(m_parameters);
        auto* context=new QGroupBox(QStringLiteral("企业与报告外观"),body);auto* contextLayout=new QGridLayout(context);
        m_company=new QLineEdit(context);m_company->setObjectName("integratedCompany");m_company->setPlaceholderText(QStringLiteral("通常从文件识别；仅填股权时可补充企业名称"));
        contextLayout->addWidget(new QLabel(QStringLiteral("企业名称（可选）"),context),0,0);contextLayout->addWidget(m_company,0,1);
        m_theme=new QComboBox(context);m_theme->setObjectName("integratedTheme");for(const auto& theme:FinancialHtmlThemeOptions())m_theme->addItem(theme.label,theme.value);
        const int random=m_theme->findData("random");if(random>=0)m_theme->setCurrentIndex(random);
        contextLayout->addWidget(new QLabel(QStringLiteral("财务／税务图文主题"),context),1,0);contextLayout->addWidget(m_theme,1,1);
        m_format=new QComboBox(context);m_format->setObjectName("integratedFormat");m_format->setAccessibleName(QStringLiteral("报告格式"));m_format->addItem(QStringLiteral("HTML 网页报告"),"html");m_format->addItem(QStringLiteral("Word 文档（.docx）"),"docx");
        contextLayout->addWidget(new QLabel(QStringLiteral("报告格式"),context),2,0);contextLayout->addWidget(m_format,2,1);
        m_wordHelp=new QLabel(QStringLiteral("正文与表格可编辑，图表为图片。使用本机 Microsoft Edge 生成；首次打开 Word／WPS 后请更新整个目录。"),context);m_wordHelp->setObjectName("integratedWordHelp");m_wordHelp->setWordWrap(true);m_wordHelp->hide();contextLayout->addWidget(m_wordHelp,3,0,1,2);
        m_hideCompany=new QCheckBox(QStringLiteral("隐藏公司名称（保留原数据，仅处理报告显示）"),context);m_hideCompany->setChecked(true);contextLayout->addWidget(m_hideCompany,4,0,1,2);inputs->addWidget(context);
        m_equity=new QGroupBox(QStringLiteral("填写股权结构 · 未填写时标注缺少股权资料"),body);m_equity->setObjectName("integratedEquity");m_equity->setCheckable(true);
        auto* equityLayout=new QVBoxLayout(m_equity);auto* help=new QLabel(QStringLiteral("填写 1–10 位直接股东，持股比例合计须为 100%。沿用原股权结构评估。"),m_equity);help->setWordWrap(true);equityLayout->addWidget(help);
        m_target=new QComboBox(m_equity);m_target->setObjectName("integratedTargetType");m_target->addItems({QStringLiteral("有限公司"),QStringLiteral("合伙企业")});equityLayout->addWidget(m_target);
        m_shareholders=new QTableWidget(0,3,m_equity);m_shareholders->setObjectName("integratedShareholders");m_shareholders->setHorizontalHeaderLabels({QStringLiteral("股东身份"),QStringLiteral("持股比例（%）"),QStringLiteral("GP 普通合伙人")});
        m_shareholders->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);m_shareholders->setMinimumHeight(140);m_shareholders->setMaximumHeight(240);equityLayout->addWidget(m_shareholders);
        auto* ownerActions=new QHBoxLayout;auto* add=new QPushButton(QStringLiteral("添加股东"),m_equity);add->setObjectName("integratedAddOwner");
        auto* remove=new QPushButton(QStringLiteral("删除所选股东"),m_equity);remove->setObjectName("integratedRemoveOwner");m_total=new QLabel(m_equity);
        ownerActions->addWidget(add);ownerActions->addWidget(remove);ownerActions->addStretch();ownerActions->addWidget(m_total);equityLayout->addLayout(ownerActions);
        AddOwner();AddOwner();m_equity->setChecked(false);inputs->addWidget(m_equity);inputs->addStretch();scroll->setWidget(body);layout->addWidget(scroll,1);
        m_message=new QLabel(QStringLiteral("可只提供部分资料；报告固定保留八个板块，分别说明生成状态。"),this);m_message->setObjectName("integratedReportStatus");m_message->setWordWrap(true);m_message->setTextInteractionFlags(Qt::TextSelectableByMouse);layout->addWidget(m_message);
        auto* actions=new QHBoxLayout;m_generate=new QPushButton(QStringLiteral("生成综合 HTML 报告"),this);m_generate->setObjectName("integratedGenerate");m_generate->setMinimumHeight(40);
        m_cancel=new QPushButton(QStringLiteral("取消生成"),this);m_cancel->setObjectName("integratedCancel");m_cancel->hide();
        m_open=new QPushButton(QStringLiteral("打开已生成报告"),this);m_open->setObjectName("integratedOpen");m_open->setEnabled(false);
        actions->addWidget(m_generate);actions->addWidget(m_cancel);actions->addStretch();actions->addWidget(m_open);layout->addLayout(actions);
        for(auto* file:{m_financial,m_supplement,m_purchase,m_sales})connect(file,&FileSlotWidget::FileChanged,this,[this]{Changed();});
        connect(m_parameters,&AnalysisParametersWidget::ParametersChanged,this,[this]{Changed();});connect(m_company,&QLineEdit::textChanged,this,[this]{Changed();});
        connect(m_theme,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[this]{Changed();});connect(m_hideCompany,&QCheckBox::toggled,this,[this]{Changed();});
        connect(m_format,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[this]{const bool word=m_format->currentData().toString()=="docx";m_wordHelp->setVisible(word);m_generate->setText(word?QStringLiteral("生成综合 Word 报告"):QStringLiteral("生成综合 HTML 报告"));Changed();});
        connect(m_equity,&QGroupBox::toggled,this,[this]{Changed();});
        connect(m_target,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[this]{UpdateTotal();Changed();});
        connect(add,&QPushButton::clicked,this,[this]{if(m_shareholders->rowCount()<10){AddOwner();Changed();}});
        connect(remove,&QPushButton::clicked,this,[this]{if(m_shareholders->currentRow()>=0){m_shareholders->removeRow(m_shareholders->currentRow());UpdateTotal();Changed();}});
        connect(m_generate,&QPushButton::clicked,this,[this]{Start();});connect(m_cancel,&QPushButton::clicked,this,[this]{Changed();m_message->setText(QStringLiteral("正在取消，本次结果不会保存。"));});
        connect(m_open,&QPushButton::clicked,this,[this]{if(!m_reportPath.isEmpty())OpenReport();});
        auto* timer=new QTimer(this);timer->setInterval(150);m_observedRevision=m_authorization->Revision();
        connect(timer,&QTimer::timeout,this,[this]{
            if(m_authorization->Revision()!=m_observedRevision){m_observedRevision=m_authorization->Revision();Changed();}if(!m_job)return;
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
    void Changed(){++m_sequence;m_reportPath.clear();if(m_open)m_open->setEnabled(false);if(m_job)m_job->cancelled->store(true);else if(m_message)m_message->setText(QStringLiteral("资料或参数已更新，请生成综合报告。"));}
    IntegratedReportRequest Request()const{
        IntegratedReportRequest request;request.financialFiles=QStringList{m_financial->FilePath(),m_supplement->FilePath()};request.invoiceFiles=QStringList{m_purchase->FilePath(),m_sales->FilePath()};
        request.parameters=m_parameters->Parameters();request.company=m_company->text();request.hideCompany=m_hideCompany->isChecked();request.parameters.reportAppearance.financialHtmlTheme=m_theme->currentData().toString();request.parameters.reportAppearance.taxHtmlTheme=m_theme->currentData().toString();
        request.format=m_format->currentData().toString();
        request.includeEquity=m_equity->isChecked();request.targetType=m_target->currentIndex();for(int row=0;row<m_shareholders->rowCount();++row){SmartTaxRequest::Shareholder owner;owner.type=static_cast<QComboBox*>(m_shareholders->cellWidget(row,0))->currentIndex();owner.share=static_cast<QDoubleSpinBox*>(m_shareholders->cellWidget(row,1))->value();owner.generalPartner=m_target->currentIndex()==1&&static_cast<QCheckBox*>(m_shareholders->cellWidget(row,2))->isChecked();request.shareholders<<owner;}
        request.runtimeRoot=QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT"));if(request.runtimeRoot.isEmpty())request.runtimeRoot=QCoreApplication::applicationDirPath();request.authorization=m_authorization;request.authorizationRevision=m_authorization->Revision();return request;
    }
    void Start(){
        if(m_job)return;const auto request=Request();if(m_financial->FilePath().isEmpty()&&m_supplement->FilePath().isEmpty()&&m_purchase->FilePath().isEmpty()&&m_sales->FilePath().isEmpty()&&!request.includeEquity){m_message->setText(QStringLiteral("请先上传财报、进销项明细，或勾选并填写股权结构。"));return;}
        const quint64 sequence=++m_sequence;auto* task=new IntegratedReportTask(this);task->request=request;Run(task,sequence);
    }
    void Run(IntegratedReportTask* task,quint64 sequence){
        m_job=task;m_generate->setEnabled(false);m_cancel->show();m_open->setEnabled(false);setProperty("reportCenterBusy",true);
        connect(task,&QThread::finished,this,[this,task,sequence]{
            m_job=nullptr;m_generate->setEnabled(true);m_cancel->hide();setProperty("reportCenterBusy",false);task->deleteLater();
            if(sequence!=m_sequence||task->cancelled->load()||m_authorization->Revision()!=task->request.authorizationRevision){m_message->setText(QStringLiteral("输入或授权已改变，本次结果作废，请重新生成。"));return;}
            if(task->publishing){if(!task->published){m_message->setText(task->error);return;}m_reportPath=task->destination;m_open->setEnabled(true);m_message->setText(QStringLiteral("已生成 %1 / 8 个板块，其余章节已标注原因。\n%2").arg(task->draft.ReadyCount()).arg(m_reportPath));OpenReport();return;}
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
    FileSlotWidget *m_financial,*m_supplement,*m_purchase,*m_sales;AnalysisParametersWidget* m_parameters;QLineEdit* m_company;QComboBox *m_theme,*m_target,*m_format;QCheckBox* m_hideCompany;QLabel* m_wordHelp;
    QGroupBox* m_equity;QTableWidget* m_shareholders;QLabel *m_total=nullptr,*m_message=nullptr;
    QPushButton *m_generate=nullptr,*m_cancel=nullptr,*m_open=nullptr;IntegratedReportTask* m_job=nullptr;quint64 m_sequence=0,m_observedRevision=0;QString m_outputDirectory,m_reportPath;
};
#endif
