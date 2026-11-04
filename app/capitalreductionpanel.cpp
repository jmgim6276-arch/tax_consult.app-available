#include "contentcatalog.h"
#include "capitalreductionpanel.h"
#include "smarttaxtabulario.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QRadioButton>
#include <QLineEdit>
#include <QComboBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QScrollBar>
#include <QPushButton>
#include <QToolButton>
#include <QLabel>
#include <QDialog>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QMenu>
#include <QFileDialog>
#include <QSaveFile>
#include <QFileInfo>
#include <QThread>
#include <QTimer>
#include <QSignalBlocker>
#include <QStyle>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QResizeEvent>
#include <QHideEvent>
#include <cmath>
#include <limits>

namespace {
QString Money(double value) {return QString::number(value,'f',2);}
double Number(const QString& text)
{
    bool ok=false;const double value=text.trimmed().toDouble(&ok);
    return ok && std::isfinite(value)?value:std::numeric_limits<double>::quiet_NaN();
}
class Calculation : public QThread {
public:
    SmartTaxRequest request;SmartTaxResult result;
    Calculation(const SmartTaxRequest& input,QObject* parent):QThread(parent),request(input){}
    void run() override {result=SmartTaxEngine::Calculate(request);}
};
class Import : public QThread {
public:
    QString path,error;SmartTaxScenario scenario;QList<QMap<QString,double>> records;QStringList names;bool ok=false;
    Import(const QString& input,const SmartTaxScenario& definition,QObject* parent):QThread(parent),path(input),scenario(definition){}
    void run() override {ok=SmartTaxTabularIo::Read(path,scenario,records,names,error);}
};
}

SmartTaxScenario CapitalReductionPanel::Scenario()
{
    for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id=="capital-reduction")return scenario;
    return SmartTaxScenario();
}

CapitalReductionPanel::CapitalReductionPanel(QWidget* parent):QWidget(parent)
{
    setObjectName("capitalReductionPanel");setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);
    setStyleSheet(QStringLiteral(
        "QWidget#capitalReductionPanel{background:#FFFFFF;color:#163A5F;}"
        "QLabel,QRadioButton{font-size:13px;color:#163A5F;background:transparent;}"
        "QLabel#reductionTitle{font-size:18px;font-weight:700;color:#164B82;}"
        "QLabel#reductionSection{font-size:15px;font-weight:600;}"
        "QLabel#reductionNotice{color:#A32920;}QLabel#reductionHint{color:#176B35;}"
        "QLineEdit,QComboBox{background:#FFFFFF;color:#24313E;border:1px solid #BFC9D5;border-radius:4px;padding:3px 6px;font-size:13px;min-height:24px;}"
        "QLineEdit:focus,QComboBox:focus{border:1px solid #1F6FEB;}QLineEdit:disabled{background:#F3F5F7;color:#7B8590;}"
        "QPushButton{background:#FFFFFF;color:#185FAF;border:1px solid #9EC3E8;border-radius:4px;padding:4px 14px;font-size:13px;min-height:25px;}"
        "QPushButton:hover{background:#E8F1FF;}QPushButton:pressed{background:#C9DEFF;}QPushButton:focus{border:2px solid #1F6FEB;}"
        "QPushButton:disabled{background:#F3F5F7;color:#7B8590;border-color:#D6DCE3;}"
        "QPushButton#reductionCalculate,QPushButton#reductionExport{background:#1F6FEB;color:white;border-color:#1F6FEB;}"
        "QPushButton#reductionCalculate:disabled,QPushButton#reductionExport:disabled{background:#E1E5EA;color:#596572;border-color:#D6DCE3;}"
        "QPushButton#reductionFooter{border:0;background:transparent;text-decoration:underline;padding:2px;font-size:13px;}"
        "QPushButton#reductionFooter:disabled{color:#65717F;}"
        "QTableWidget{background:#F7FBFF;alternate-background-color:#EDF4FB;color:#163A5F;border:1px solid #C7D9EE;gridline-color:#C7D9EE;selection-background-color:#DDEBFA;selection-color:#163A5F;font-size:13px;}"
        "QHeaderView::section{background:#164B82;color:white;border:0;border-right:1px solid #C7D9EE;padding:4px 2px;font-size:13px;font-weight:600;}"
        "QToolButton{border:0;background:transparent;padding:0;}"));
    auto root=new QVBoxLayout(this);root->setContentsMargins(10,8,10,8);root->setSpacing(8);
    auto button=[this](const QString& text,const char* name,QHBoxLayout* row){
        auto b=new QPushButton(text,this);b->setObjectName(name);b->setCursor(Qt::PointingHandCursor);row->addWidget(b);return b;};
    auto info=[this](int index,QHBoxLayout* row){auto b=new QToolButton(this);b->setObjectName("reductionInfo"+QString::number(index));
        b->setIcon(style()->standardIcon(QStyle::SP_MessageBoxInformation));b->setIconSize(QSize(18,18));b->setFixedSize(22,24);
        b->setAccessibleName(QStringLiteral("查看原版输入说明"));b->setToolTip(b->accessibleName());row->addWidget(b);
        connect(b,&QToolButton::clicked,this,[this,index](){ShowOriginalHelp(index);});};
    auto title=new QHBoxLayout;title->addStretch();
    auto heading=new QLabel(QStringLiteral("录入各股东投资信息以及减资方式，测算需要缴纳的税费"),this);heading->setObjectName("reductionTitle");
    title->addWidget(heading);info(0,title);title->addStretch();root->addLayout(title);
    auto mode=new QHBoxLayout;mode->setSpacing(8);mode->addWidget(new QLabel(QStringLiteral("减资方式"),this));
    m_equal=new QRadioButton(QStringLiteral("等比例减资，即所有股东按同等比例减资"),this);m_equal->setObjectName("reductionEqual");m_equal->setChecked(true);mode->addWidget(m_equal);
    mode->addWidget(new QLabel(QStringLiteral("减资比例"),this));m_rate=new QLineEdit("20",this);m_rate->setObjectName("reductionRate");m_rate->setAccessibleName(QStringLiteral("统一减资比例，百分比"));m_rate->setFixedWidth(72);mode->addWidget(m_rate);mode->addWidget(new QLabel("%",this));
    auto note=new QLabel(QStringLiteral("注意：减资金额根据填写的减资比例自动计算"),this);note->setObjectName("reductionNotice");mode->addWidget(note);mode->addStretch();root->addLayout(mode);
    m_unequal=new QRadioButton(QStringLiteral("不等比例减资，不同股东减资比例不相同，或只有一部分股东减资"),this);m_unequal->setObjectName("reductionUnequal");root->addWidget(m_unequal);
    auto profit=new QHBoxLayout;profit->addWidget(new QLabel(QStringLiteral("账面未分配利润"),this));info(2,profit);
    m_profit=new QLineEdit("100000.00",this);m_profit->setObjectName("reductionRetainedProfit");m_profit->setAccessibleName(QStringLiteral("账面未分配利润，元"));m_profit->setFixedWidth(170);profit->addWidget(m_profit);profit->addWidget(new QLabel(QStringLiteral("元"),this));profit->addStretch();root->addLayout(profit);
    auto separator=new QFrame(this);separator->setFrameShape(QFrame::HLine);root->addWidget(separator);
    auto actions=new QHBoxLayout;auto label=new QLabel(QStringLiteral("请录入减资前各股东投资状况信息"),this);label->setObjectName("reductionSection");actions->addWidget(label);info(1,actions);
    m_add=button(QStringLiteral("新增股东"),"reductionAdd",actions);m_clearInputs=button(QStringLiteral("清空股东"),"reductionClearInputs",actions);
    m_importMenu=button(QStringLiteral("导入 / 模板"),"reductionImportMenu",actions);actions->addStretch();root->addLayout(actions);
    auto hintRow=new QHBoxLayout;auto hint=new QLabel(QStringLiteral("注意：双击某条记录可修改股东信息，右键可删除单条记录"),this);hint->setObjectName("reductionHint");hintRow->addWidget(hint);hintRow->addStretch();m_count=new QLabel(this);m_count->setObjectName("reductionCount");hintRow->addWidget(m_count);root->addLayout(hintRow);
    m_table=new QTableWidget(this);m_table->setObjectName("reductionTable");m_table->setAccessibleName(QStringLiteral("各股东投资及减资测算明细，金额单位元，双击编辑"));
    m_table->setColumnCount(10);m_table->setHorizontalHeaderLabels(QStringLiteral("序号|身份|名称|投资金额|持股比例|实缴金额|实缴比例|减资金额|到手金额|测算结果").split('|'));
    m_table->verticalHeader()->hide();m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);m_table->horizontalHeader()->setMinimumSectionSize(24);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);m_table->setSelectionBehavior(QAbstractItemView::SelectRows);m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setWordWrap(true);m_table->setTextElideMode(Qt::ElideNone);m_table->setAlternatingRowColors(true);
    m_table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);m_table->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_table->setContextMenuPolicy(Qt::CustomContextMenu);m_table->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);root->addWidget(m_table,1);
    auto bottom=new QHBoxLayout;bottom->setSpacing(48);bottom->addStretch();m_calculate=button(QStringLiteral("开始测算"),"reductionCalculate",bottom);
    m_export=button(QStringLiteral("导出测算结果"),"reductionExport",bottom);auto clear=button(QStringLiteral("清空测算结果"),"reductionClearResult",bottom);
    for(auto b:{m_calculate,m_export,clear})b->setFixedWidth(150);bottom->addStretch();root->addLayout(bottom);
    auto links=new QHBoxLayout;const QStringList titles={QStringLiteral("个人股东减资要缴哪些税"),QStringLiteral("法人股东减资要缴哪些税"),QStringLiteral("不能减资的6种情况"),QStringLiteral("查看减资流程")};
    for(int i=0;i<titles.size();++i){if(i)links->addStretch();auto link=button(titles[i],"reductionFooter",links);link->setProperty("reductionLink",i);
        if(i<3){link->setEnabled(false);link->setToolTip(QStringLiteral("尚未提供该入口的原版资料"));}
        else connect(link,&QPushButton::clicked,this,[this](){if(Authorized())emit FlowRequested();});}
    root->addLayout(links);m_status=new QLabel(this);m_status->setObjectName("reductionStatus");m_status->setWordWrap(true);root->addWidget(m_status);
    connect(m_equal,&QRadioButton::toggled,this,[this](bool selected){m_rate->setEnabled(selected);Invalidate();Refresh();});
    connect(m_rate,&QLineEdit::textChanged,this,[this](){Invalidate();Refresh();});connect(m_profit,&QLineEdit::textChanged,this,[this](){Invalidate();Refresh();});
    connect(m_add,&QPushButton::clicked,this,[this](){EditShareholder();});connect(m_clearInputs,&QPushButton::clicked,this,&CapitalReductionPanel::ClearInputs);
    connect(m_calculate,&QPushButton::clicked,this,[this](){Calculate();});connect(clear,&QPushButton::clicked,this,&CapitalReductionPanel::ClearResult);
    connect(m_table,&QTableWidget::cellDoubleClicked,this,[this](int row,int){if(row<m_records.size())EditShareholder(row);});
    connect(m_table,&QTableWidget::customContextMenuRequested,this,[this](const QPoint& point){
        const int row=m_table->rowAt(point.y());m_table->clearSelection();m_table->setCurrentCell(row>=0&&row<m_records.size()?row:-1,0);
        QMenu menu(this);auto edit=menu.addAction(QStringLiteral("修改股东"));auto remove=menu.addAction(QStringLiteral("删除股东"));
        const bool valid=row>=0&&row<m_records.size();edit->setEnabled(valid&&!Busy());remove->setEnabled(valid&&!Busy());
        const auto action=menu.exec(m_table->viewport()->mapToGlobal(point));if(action==edit)EditShareholder(row);else if(action==remove)RemoveShareholder(row);
    });
    connect(m_importMenu,&QPushButton::clicked,this,[this](){
        if(!Authorized())return;QMenu menu(this);auto import=menu.addAction(QStringLiteral("导入 Excel / CSV"));auto download=menu.addAction(QStringLiteral("下载输入模板"));
        const auto action=menu.exec(m_importMenu->mapToGlobal(QPoint(0,m_importMenu->height())));
        if(action==import){const auto path=QFileDialog::getOpenFileName(this,QStringLiteral("导入股东信息"),QString(),QStringLiteral("股东表 (*.xls *.xlsx *.csv)"));if(!path.isEmpty())StartImport(path);}
        else if(action==download){QString path=QFileDialog::getSaveFileName(this,QStringLiteral("下载股东输入模板"),QStringLiteral("企业减资输入模板.csv"),QStringLiteral("CSV (*.csv)"));if(path.isEmpty())return;if(!path.endsWith(".csv",Qt::CaseInsensitive))path+=".csv";
            QSaveFile file(path);const auto bytes=SmartTaxTabularIo::Template(Scenario());if(!file.open(QIODevice::WriteOnly)||file.write(bytes)!=bytes.size()||!file.commit())m_status->setText(QStringLiteral("模板保存失败：")+file.errorString());}
    });
    connect(m_export,&QPushButton::clicked,this,[this](){
        if(!Authorized()||m_resultHtml.isEmpty())return;QString selected;QString path=QFileDialog::getSaveFileName(this,QStringLiteral("导出企业减资测算结果"),QStringLiteral("企业减资测算单.html"),QStringLiteral("HTML (*.html);;CSV (*.csv)"),&selected);
        if(path.isEmpty())return;if(QFileInfo(path).suffix().isEmpty())path+=selected.startsWith("CSV")?".csv":".html";QString error;
        m_status->setText(SaveResult(path,&error)?QStringLiteral("测算结果已完整导出。"):QStringLiteral("导出失败：")+error);
    });
    Invalidate(QStringLiteral("请录入所有股东信息后测算。底部三项说明资料尚未提供。"));Refresh();
}

CapitalReductionPanel::~CapitalReductionPanel() {if(m_calculation)m_calculation->wait();if(m_import)m_import->wait();}
bool CapitalReductionPanel::Authorized() const {return !m_authorized||m_authorized();}
void CapitalReductionPanel::SetActive(bool active)
{
    if(m_active==active)return;m_active=active;++m_revision;
    if(!active&&m_editor)m_editor->reject();
    if(!active) {
        Invalidate(Busy()?QStringLiteral("已离开页面，本次未完成请求的回复不会覆盖输入。"):
            QStringLiteral("股东输入已保留，请重新测算。"));
        Refresh();
    }
}
void CapitalReductionPanel::hideEvent(QHideEvent* event) {SetActive(false);QWidget::hideEvent(event);}
void CapitalReductionPanel::resizeEvent(QResizeEvent* event) {QWidget::resizeEvent(event);FitColumns();}
void CapitalReductionPanel::UpdateControls()
{
    m_add->setEnabled(!Busy()&&m_records.size()<SmartTaxEngine::RecordLimit("capital-reduction"));
    m_clearInputs->setEnabled(!m_records.isEmpty());m_calculate->setEnabled(!Busy());m_importMenu->setEnabled(!Busy());m_export->setEnabled(!m_resultHtml.isEmpty()&&Authorized());
}
void CapitalReductionPanel::Invalidate(const QString& message)
{
    ++m_revision;m_result=SmartTaxResult();m_resultHtml.clear();m_status->setText(message.isEmpty()?QStringLiteral("输入已更新，请重新测算。"):message);UpdateControls();emit ResultChanged();
}
SmartTaxRequest CapitalReductionPanel::Request() const
{
    SmartTaxRequest request;request.scenarioId="capital-reduction";request.unit=SmartTaxRequest::Yuan;
    request.values={{"reductionMode",m_equal->isChecked()?0.0:1.0},{"reductionRate",Number(m_rate->text())},{"retainedProfit",Number(m_profit->text())}};
    if(!m_equal->isChecked())request.values["reductionRate"]=0;
    request.records=m_records;request.recordNames=m_names;return request;
}
void CapitalReductionPanel::SetRecords(const QList<QMap<QString,double>>& records,const QStringList& names)
{
    if(records.size()>SmartTaxEngine::RecordLimit("capital-reduction")||(!names.isEmpty()&&names.size()!=records.size())){m_status->setText(QStringLiteral("股东记录数量不符合原模型要求；原输入已保留。"));return;}
    m_records=records;m_names=names;while(m_names.size()<m_records.size())m_names<<QString();Invalidate();Refresh();
}
void CapitalReductionPanel::ClearResult() {Invalidate(QStringLiteral("测算结果已清空，股东输入保留。"));Refresh();}
void CapitalReductionPanel::ClearInputs()
{
    if(!Authorized()||m_records.isEmpty())return;
    if(QMessageBox::question(this,QStringLiteral("清空股东"),QStringLiteral("清空全部股东及测算结果？减资方式与未分配利润保留。"),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;
    SetRecords({},{});
}
void CapitalReductionPanel::ResetInputs()
{
    if(!Authorized())return;
    if((!m_records.isEmpty()||!m_equal->isChecked()||m_rate->text()!="20"||m_profit->text()!="100000.00"||!m_resultHtml.isEmpty()) &&
       QMessageBox::question(this,QStringLiteral("重置企业减资"),QStringLiteral("恢复减资方式、比例、未分配利润和全部股东的初始状态？"),
           QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;
    {const QSignalBlocker a(m_equal),b(m_rate),c(m_profit);m_equal->setChecked(true);m_rate->setText("20");m_profit->setText("100000.00");}
    m_rate->setEnabled(true);SetRecords({},{});Invalidate(QStringLiteral("已恢复本页初始状态。"));Refresh();
}
void CapitalReductionPanel::RemoveShareholder(int row)
{
    if(!Authorized()||Busy()||row<0||row>=m_records.size())return;
    if(QMessageBox::question(this,QStringLiteral("删除股东"),QStringLiteral("删除第 %1 位股东及其测算结果？").arg(row+1),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;
    m_records.removeAt(row);m_names.removeAt(row);Invalidate();Refresh();
}
void CapitalReductionPanel::EditShareholder(int row)
{
    if(!Authorized()||Busy()||m_editor||row>=m_records.size()||(row<0&&m_records.size()>=SmartTaxEngine::RecordLimit("capital-reduction")))return;
    QDialog dialog(this);m_editor=&dialog;dialog.setObjectName("reductionShareholderDialog");dialog.setWindowTitle(row<0?QStringLiteral("新增股东"):QStringLiteral("修改股东"));
    dialog.setWindowFlag(Qt::WindowContextHelpButtonHint,false);dialog.setMinimumWidth(420);
    auto layout=new QVBoxLayout(&dialog);auto form=new QFormLayout;layout->addLayout(form);
    auto owner=new QComboBox(&dialog);owner->setObjectName("reductionOwnerType");owner->addItems({QStringLiteral("个人"),QStringLiteral("公司")});form->addRow(QStringLiteral("股东身份"),owner);
    auto name=new QLineEdit(&dialog);name->setObjectName("reductionOwnerName");name->setMaxLength(100);form->addRow(QStringLiteral("股东名称（选填）"),name);
    QMap<QString,QLineEdit*> fields;const QStringList ids={"investment","paid","reduction","received"};
    const QStringList titles={QStringLiteral("投资金额（元）"),QStringLiteral("实缴金额（元）"),QStringLiteral("减资金额（元）"),QStringLiteral("到手金额（元）")};
    const SmartTaxScenario scenario=Scenario();
    for(int i=0;i<ids.size();++i){auto edit=new QLineEdit(&dialog);edit->setObjectName("reductionOwner_"+ids[i]);edit->setAccessibleName(titles[i]);fields[ids[i]]=edit;form->addRow(titles[i],edit);
        double initial=0;for(const SmartTaxField& column:scenario.recordColumns)if(column.id==ids[i]&&column.hasDefault){initial=column.defaultValue;break;}
        edit->setText(Money(row>=0?m_records[row].value(ids[i]):initial));}
    if(row>=0){owner->setCurrentIndex(int(m_records[row].value("ownerType")));name->setText(m_names.value(row));}
    auto updateReduction=[this,fields](){if(m_equal->isChecked()){const double value=Number(fields["investment"]->text())*Number(m_rate->text())/100;fields["reduction"]->setText(std::isfinite(value)?Money(value):QString());}};
    fields["reduction"]->setReadOnly(m_equal->isChecked());if(m_equal->isChecked()){fields["reduction"]->setToolTip(QStringLiteral("等比例减资按统一比例自动计算"));connect(fields["investment"],&QLineEdit::textChanged,&dialog,updateReduction);updateReduction();}
    auto error=new QLabel(&dialog);error->setObjectName("reductionDialogError");error->setWordWrap(true);layout->addWidget(error);
    auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dialog);buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("确定"));buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));layout->addWidget(buttons);
    connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
    QMap<QString,double> accepted;
    connect(buttons,&QDialogButtonBox::accepted,&dialog,[&,this](){
        QMap<QString,double> record;record["ownerType"]=owner->currentIndex();
        for(const auto& field:Scenario().recordColumns){if(field.id=="ownerType")continue;const double value=Number(fields[field.id]->text());
            if(!std::isfinite(value)||value<field.minimum||value>field.maximum){error->setText(QStringLiteral("请填写有效的%1（%2 至 %3元）。").arg(field.label).arg(field.minimum,0,'g',12).arg(field.maximum,0,'g',12));fields[field.id]->setFocus();return;}record[field.id]=value;}
        if(record["paid"]>record["investment"]||record["reduction"]>record["investment"]){error->setText(QStringLiteral("实缴金额和减资金额不能超过投资金额。"));return;}
        if(!Authorized()){error->setText(QStringLiteral("智能算税权限已失效，请重新登录。"));return;}accepted=record;dialog.accept();
    });
    const quint64 revision=m_revision;const int result=dialog.exec();m_editor=nullptr;
    if(result!=QDialog::Accepted||revision!=m_revision||!m_active)return;
    if(row<0){m_records<<accepted;m_names<<name->text();}else {m_records[row]=accepted;m_names[row]=name->text();}
    Invalidate();Refresh();
}
bool CapitalReductionPanel::Calculate()
{
    if(Busy()||!m_active||!Authorized())return false;
    Invalidate(QStringLiteral("正在测算…"));Refresh();const quint64 revision=m_revision;
    auto worker=new Calculation(Request(),this);m_calculation=worker;UpdateControls();
    connect(worker,&QThread::finished,this,[this,worker,revision](){
        m_calculation=nullptr;worker->deleteLater();UpdateControls();
        if(revision!=m_revision||!m_active)return;
        if(!Authorized()){Invalidate(QStringLiteral("智能算税权限已失效，请重新登录。"));Refresh();return;}
        if(!worker->result.ok){Invalidate(worker->result.error);Refresh();return;}
        m_result=worker->result;m_resultHtml=m_render?m_render(m_result):m_result.detailHtml;
        m_status->setText(QStringLiteral("测算完成；逐股东说明已完整显示，列表可滚动查看。"));Refresh();UpdateControls();emit ResultChanged();
    });worker->start();return true;
}
bool CapitalReductionPanel::StartImport(const QString& path)
{
    if(Busy()||!m_active||!Authorized())return false;
    Invalidate(QStringLiteral("正在读取股东表…"));Refresh();const quint64 revision=m_revision;
    auto worker=new Import(path,Scenario(),this);m_import=worker;UpdateControls();
    connect(worker,&QThread::finished,this,[this,worker,revision](){
        m_import=nullptr;worker->deleteLater();UpdateControls();if(revision!=m_revision||!m_active)return;
        if(!Authorized()){m_status->setText(QStringLiteral("权限已失效，原股东输入保留。"));return;}
        if(!worker->ok){m_status->setText(QStringLiteral("导入失败，原股东输入保留：")+worker->error);return;}
        SetRecords(worker->records,worker->names);m_status->setText(QStringLiteral("已导入 %1 位股东，请核对后测算。").arg(m_records.size()));
    });worker->start();return true;
}
bool CapitalReductionPanel::SaveResult(const QString& path,QString* error) const
{
    if(m_resultHtml.isEmpty()||!Authorized()){if(error)*error=QStringLiteral("当前没有可导出的有效测算结果。");return false;}
    // QTextDocument turns HTML <br> into U+2028; restore the source prose's LF in CSV.
    const auto bytes=QFileInfo(path).suffix().compare("csv",Qt::CaseInsensitive)==0?
        SmartTaxTabularIo::ResultCsv(m_resultHtml).replace(QByteArray::fromHex("e280a8"),"\n"):m_resultHtml.toUtf8();
    QSaveFile file(path);if(!file.open(QIODevice::WriteOnly)||file.write(bytes)!=bytes.size()||!file.commit()){if(error)*error=file.errorString();return false;}return true;
}
void CapitalReductionPanel::FitColumns()
{
    if(!m_table)return;const int width=m_table->viewport()->width();const int sizes[]={36,50,82,102,72,102,72,102,102};int used=0;
    for(int c=0;c<9;++c){const int size=sizes[c];m_table->setColumnWidth(c,size);used+=size;}
    m_table->setColumnWidth(9,qMax(120,width-used));m_table->resizeRowsToContents();
    for(int r=0;r<m_table->rowCount();++r)m_table->setRowHeight(r,qMax(34,m_table->rowHeight(r)+6));
}
void CapitalReductionPanel::Refresh()
{
    if(m_refreshing)return;m_refreshing=true;const int scroll=m_table->verticalScrollBar()->value();const int selected=m_table->currentRow();
    m_table->setUpdatesEnabled(false);m_table->setRowCount(m_records.size()+1);
    QList<QStringList> rows;
    if(m_result.ok)rows=m_result.capitalReductionTable;
    else {
        double investment=0,paid=0,reduction=0,received=0;
        for(const auto& record:m_records){investment+=record.value("investment");paid+=record.value("paid");}
        for(int i=0;i<m_records.size();++i){const auto record=m_records[i];const double amount=m_equal->isChecked()?record.value("investment")*Number(m_rate->text())/100:record.value("reduction");
            reduction+=std::isfinite(amount)?amount:0;received+=record.value("received");
            rows<<QStringList{QString::number(i+1),record.value("ownerType")==0?QStringLiteral("个人"):QStringLiteral("公司"),m_names.value(i),Money(record.value("investment")),investment>0?Money(record.value("investment")/investment*100)+"%":"0%",Money(record.value("paid")),paid>0?Money(record.value("paid")/paid*100)+"%":"0%",std::isfinite(amount)?Money(amount):QString(),Money(record.value("received")),QString()};}
        rows<<QStringList{QStringLiteral("合计"),QString(),QString(),Money(investment),investment>0?"100%":"0%",Money(paid),paid>0?"100%":"0%",Money(reduction),Money(received),QString()};
    }
    for(int row=0;row<m_table->rowCount();++row)for(int col=0;col<10;++col){const auto cells=rows.value(row);QString text=cells.value(col);if(row==m_records.size()&&col==0)text=QStringLiteral("合计");
        auto item=new QTableWidgetItem(text);item->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);item->setTextAlignment(col==9?Qt::AlignLeft|Qt::AlignTop:Qt::AlignCenter);
        if(row==m_records.size()){item->setBackground(QColor("#DDEBFA"));QFont font=item->font();font.setBold(true);item->setFont(font);}m_table->setItem(row,col,item);}
    if(selected>=0&&selected<m_records.size())m_table->selectRow(selected);
    m_count->setText(QStringLiteral("当前股东数量：%1 个").arg(m_records.size()));FitColumns();m_table->verticalScrollBar()->setValue(scroll);m_table->setUpdatesEnabled(true);m_refreshing=false;UpdateControls();
    QTimer::singleShot(0,this,[this](){FitColumns();});
}
void CapitalReductionPanel::ShowOriginalHelp(int index)
{
    QFile file(ContentCatalog::Path("source-help",":/smart-tax/source-help.json"));QString text;
    if(file.open(QIODevice::ReadOnly)){const QJsonArray help=QJsonDocument::fromJson(file.readAll()).object().value("qjzdlg").toArray();if(index>=0&&index<help.size())text=help.at(index).toString();}
    if(text.isEmpty())text=QStringLiteral("本项原版说明资料尚未提供。");
    QMessageBox::information(this,QStringLiteral("企业减资输入说明"),text);
}
