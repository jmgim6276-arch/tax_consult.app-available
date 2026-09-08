#include "smarttaxworkspace.h"

#include <QApplication>
#include <QClipboard>
#include <QComboBox>
#include <QDateTime>
#include <QDir>
#include <QFileDialog>
#include <QFormLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSaveFile>
#include <QStandardPaths>
#include <QTextBrowser>
#include <QThread>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QTemporaryDir>
#include <QDesktopServices>
#include <QUrl>
#include <QUuid>
#include <QScrollArea>
#include <QScrollBar>
#include <cmath>

class SmartTaxCalculationThread : public QThread
{
public:
    explicit SmartTaxCalculationThread(const SmartTaxRequest& input, QObject* parent)
        : QThread(parent), request(input) {}
    SmartTaxResult result;
protected:
    void run() override { result=SmartTaxEngine::Calculate(request); }
private:
    const SmartTaxRequest request;
};

namespace {
QLabel* Label(const QString& text, const char* name, QWidget* parent)
{
    QLabel* label=new QLabel(text,parent);
    label->setObjectName(name); label->setWordWrap(true);
    label->setTextFormat(Qt::PlainText);
    return label;
}
QString Amount(double value)
{
    // Normalize sub-cent negative zero without changing calculation values.
    return QLocale(QLocale::English).toString(std::abs(value)<0.0005 ? 0 : value,'f',2);
}
}

SmartTaxWorkspace::SmartTaxWorkspace(QWidget* parent)
    : QWidget(parent), m_shareholders(0), m_shareTotal(0), m_previewDirectory(0), m_worker(0), m_revision(0), m_runningRevision(0), m_currentUnit(SmartTaxRequest::Yuan)
{
    setObjectName("smartTaxWorkspace");
    m_scenarios=SmartTaxEngine::Scenarios();
    QVBoxLayout* root=new QVBoxLayout(this);
    root->setContentsMargins(36,30,36,28); root->setSpacing(16);
    root->addWidget(Label(QStringLiteral("智能算税"),"pageTitle",this));
    root->addWidget(Label(QStringLiteral("选择业务场景，填写金额，查看税费明细与计税口径。"),"pageDescription",this));

    QHBoxLayout* selector=new QHBoxLayout;
    selector->setSpacing(12);
    QLabel* scenarioLabel=Label(QStringLiteral("计算场景"),"smartTaxFieldLabel",this);
    m_scenario=new QComboBox(this); m_scenario->setObjectName("smartTaxScenario");
    m_scenario->setAccessibleName(QStringLiteral("计算场景")); scenarioLabel->setBuddy(m_scenario);
    m_scenario->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_scenario->setMinimumContentsLength(18);
    for(const SmartTaxScenario& scenario : m_scenarios)
        m_scenario->addItem(scenario.category+QStringLiteral(" / ")+scenario.title,scenario.id);
    QLabel* unitLabel=Label(QStringLiteral("金额单位"),"smartTaxFieldLabel",this);
    m_unit=new QComboBox(this); m_unit->setObjectName("smartTaxUnit");
    m_unit->setAccessibleName(QStringLiteral("金额输入单位")); unitLabel->setBuddy(m_unit);
    m_unit->addItems({QStringLiteral("元"),QStringLiteral("万元")});
    selector->addWidget(scenarioLabel); selector->addWidget(m_scenario,1);
    selector->addSpacing(12); selector->addWidget(unitLabel); selector->addWidget(m_unit);
    root->addLayout(selector);
    m_description=Label(QString(),"pageDescription",this); root->addWidget(m_description);

    QHBoxLayout* body=new QHBoxLayout;
    body->setSpacing(22); body->setAlignment(Qt::AlignTop);
    QFrame* inputPanel=new QFrame(this); inputPanel->setObjectName("smartTaxPanel");
    QVBoxLayout* inputLayout=new QVBoxLayout(inputPanel); inputLayout->setContentsMargins(20,20,20,20); inputLayout->setSpacing(14);
    inputLayout->addWidget(Label(QStringLiteral("计算参数"),"smartTaxSectionTitle",inputPanel));
    QWidget* formWidget=new QWidget(inputPanel);
    m_form=new QFormLayout(formWidget); m_form->setContentsMargins(0,0,8,0); m_form->setVerticalSpacing(12); m_form->setHorizontalSpacing(12);
    m_form->setRowWrapPolicy(QFormLayout::WrapAllRows); m_form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    m_inputScroll=new QScrollArea(inputPanel); m_inputScroll->setObjectName("smartTaxInputScroll");
    m_inputScroll->setWidgetResizable(true); m_inputScroll->setFrameShape(QFrame::NoFrame);
    m_inputScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff); m_inputScroll->setWidget(formWidget);
    inputLayout->addWidget(m_inputScroll);
    QHBoxLayout* actions=new QHBoxLayout;
    m_calculate=new QPushButton(QStringLiteral("开始计算"),inputPanel); m_calculate->setObjectName("primaryButton");
    m_calculate->setAccessibleName(QStringLiteral("开始计算"));
    QPushButton* reset=new QPushButton(QStringLiteral("重置"),inputPanel); reset->setObjectName("smartTaxReset");
    actions->addWidget(m_calculate,1); actions->addWidget(reset); inputLayout->addLayout(actions);
    m_status=Label(QStringLiteral("填写收入等必填金额后开始计算。"),"smartTaxStatus",inputPanel);
    m_status->setAccessibleName(QStringLiteral("计算状态")); inputLayout->addWidget(m_status);
    body->addWidget(inputPanel, 5);

    QFrame* resultPanel=new QFrame(this); resultPanel->setObjectName("smartTaxPanel");
    QVBoxLayout* resultLayout=new QVBoxLayout(resultPanel); resultLayout->setContentsMargins(20,20,20,20); resultLayout->setSpacing(12);
    QHBoxLayout* resultHeader=new QHBoxLayout;
    resultHeader->addWidget(Label(QStringLiteral("计算结果"),"smartTaxSectionTitle",resultPanel),1);
    resultHeader->addWidget(Label(QStringLiteral("金额单位：元"),"smartTaxMuted",resultPanel));
    resultLayout->addLayout(resultHeader);
    m_result=new QTextBrowser(resultPanel); m_result->setObjectName("smartTaxResult");
    m_result->setAccessibleName(QStringLiteral("计算结果及税费明细"));
    m_result->setFrameShape(QFrame::NoFrame); m_result->setMinimumHeight(350);
    m_result->setOpenLinks(false); m_result->setOpenExternalLinks(false);
    resultLayout->addWidget(m_result,1);
    QHBoxLayout* resultActions=new QHBoxLayout;
    m_copy=new QPushButton(QStringLiteral("复制结果"),resultPanel); m_copy->setObjectName("smartTaxCopy");
    m_export=new QPushButton(QStringLiteral("保存测算单"),resultPanel); m_export->setObjectName("smartTaxExport");
    resultActions->addWidget(m_copy); resultActions->addWidget(m_export); resultActions->addStretch();
    resultLayout->addLayout(resultActions); body->addWidget(resultPanel,6);
    m_openReport=new QPushButton(QStringLiteral("打开完整报告"),resultPanel); m_openReport->setObjectName("smartTaxOpenReport");
    resultLayout->addWidget(m_openReport);
    root->addLayout(body);
    m_basis=Label(QString(),"smartTaxBasis",this); root->addWidget(m_basis); root->addStretch();

    connect(m_scenario, SIGNAL(currentIndexChanged(int)), this, SLOT(ChangeScenario()));
    connect(m_unit, SIGNAL(currentIndexChanged(int)), this, SLOT(ChangeUnit(int)));
    connect(m_calculate,&QPushButton::clicked,this,&SmartTaxWorkspace::Calculate);
    connect(reset,&QPushButton::clicked,this,&SmartTaxWorkspace::Reset);
    connect(m_export,&QPushButton::clicked,this,&SmartTaxWorkspace::Export);
    connect(m_openReport,&QPushButton::clicked,this,&SmartTaxWorkspace::OpenReport);
    connect(m_copy,&QPushButton::clicked,this,[this]() {
        if(!m_resultHtml.isEmpty()) { QApplication::clipboard()->setText(m_result->toPlainText()); m_status->setText(QStringLiteral("已复制当前测算结果。")); }
    });
    ChangeScenario();
}

SmartTaxWorkspace::~SmartTaxWorkspace()
{
    // Work is bounded (allocation budget <= 10 million); the worker never touches widgets.
    if(m_worker) { disconnect(m_worker,0,this,0); m_worker->wait(); delete m_worker; }
    delete m_previewDirectory;
}

SmartTaxScenario SmartTaxWorkspace::CurrentScenario() const
{
    for(const SmartTaxScenario& scenario : m_scenarios)
        if(scenario.id==m_scenario->currentData().toString()) return scenario;
    return SmartTaxScenario();
}

void SmartTaxWorkspace::ChangeScenario()
{
    m_shareholders=0; m_shareTotal=0;
    m_inputs.clear();
    while(m_form->count()) {
        QLayoutItem* item=m_form->takeAt(0);
        if(item->widget()) delete item->widget();
        delete item;
    }
    const SmartTaxScenario scenario=CurrentScenario();
    m_description->setText(scenario.description);
    m_basis->setText(QStringLiteral("计税口径\n")+scenario.basis);
    const bool report=scenario.id=="equity-structure" || scenario.id=="company-closure";
    m_calculate->setText(report?QStringLiteral("生成分析报告"):QStringLiteral("开始计算"));
    m_calculate->setAccessibleName(m_calculate->text());
    m_export->setText(report?QStringLiteral("保存 HTML 报告"):QStringLiteral("保存测算单"));
    m_openReport->setVisible(report);
    m_unit->setEnabled(scenario.id!="equity-structure");
    for(const SmartTaxField& f : scenario.fields) {
        QWidget* input=0;
        if(f.kind==SmartTaxField::Choice) {
            QComboBox* combo=new QComboBox(this);
            for(int i=0;i<f.options.size();++i) combo->addItem(f.options.at(i),f.optionValues.at(i));
            combo->setCurrentIndex(f.optionValues.indexOf(f.defaultValue));
            connect(combo,SIGNAL(currentIndexChanged(int)),this,SLOT(Invalidate())); input=combo;
        } else {
            QLineEdit* edit=new QLineEdit(this);
            edit->setPlaceholderText(f.hasDefault ? QStringLiteral("可填 0") : QStringLiteral("请输入金额"));
            if(f.hasDefault) edit->setText(QString::number(f.defaultValue,'f',f.kind==SmartTaxField::Money ? 2 : 0));
            edit->setMaxLength(32);
            connect(edit,&QLineEdit::textChanged,this,&SmartTaxWorkspace::Invalidate);
            connect(edit,&QLineEdit::returnPressed,this,&SmartTaxWorkspace::Calculate); input=edit;
        }
        input->setObjectName("smartTaxInput_"+f.id); input->setAccessibleName(f.label);
        input->setToolTip(f.hint); input->setMinimumWidth(180); input->setMinimumHeight(34);
        QLabel* label=Label(f.label+(f.kind==SmartTaxField::Money ? (m_currentUnit==SmartTaxRequest::Yuan ? QStringLiteral("（元）") : QStringLiteral("（万元）")) : QString()),"smartTaxFieldLabel",this);
        label->setWordWrap(false);
        label->setBuddy(input); m_form->addRow(label,input); m_inputs.insert(f.id,input);
    }
    if(scenario.id=="equity-structure") {
        QWidget* panel=new QWidget(this); QVBoxLayout* layout=new QVBoxLayout(panel); layout->setContentsMargins(0,0,0,0);
        layout->addWidget(Label(QStringLiteral("股东信息（按行编号，最多 10 位）"),"smartTaxFieldLabel",panel));
        m_shareholders=new QTableWidget(0,3,panel); m_shareholders->setObjectName("smartTaxShareholders");
        m_shareholders->setAccessibleName(QStringLiteral("股东身份、持股比例及合伙人角色"));
        m_shareholders->setHorizontalHeaderLabels({QStringLiteral("股东身份"),QStringLiteral("比例（%）"),QStringLiteral("合伙角色")});
        m_shareholders->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        m_shareholders->verticalHeader()->setDefaultSectionSize(42);
        m_shareholders->setSelectionBehavior(QAbstractItemView::SelectRows);
        m_shareholders->setSelectionMode(QAbstractItemView::SingleSelection);
        m_shareholders->setMinimumWidth(0); m_shareholders->setFixedHeight(230);
        layout->addWidget(m_shareholders);
        QHBoxLayout* actions=new QHBoxLayout;
        QPushButton* add=new QPushButton(QStringLiteral("添加股东"),panel); add->setObjectName("smartTaxAddShareholder");
        QPushButton* remove=new QPushButton(QStringLiteral("删除选中股东"),panel); remove->setObjectName("smartTaxRemoveShareholder");
        actions->addWidget(add); actions->addWidget(remove); layout->addLayout(actions);
        m_shareTotal=Label(QString(),"smartTaxShareTotal",panel); layout->addWidget(m_shareTotal);
        m_form->addRow(panel);
        connect(add,&QPushButton::clicked,this,&SmartTaxWorkspace::AddShareholder);
        connect(remove,&QPushButton::clicked,this,[this]() {
            const int row=m_shareholders->currentRow();
            if(row<0) { m_status->setText(QStringLiteral("请先点击要删除的股东行。")); return; }
            m_shareholders->removeRow(row); Invalidate();
        });
        connect(qobject_cast<QComboBox*>(m_inputs.value("targetType")),SIGNAL(currentIndexChanged(int)),this,SLOT(UpdateShareholderRoles()));
        AddShareholder(); AddShareholder(); UpdateShareholderRoles();
    }
    m_form->invalidate(); m_form->activate();
    m_inputScroll->setFixedHeight(qMin(m_form->sizeHint().height()+10,scenario.id=="company-closure"?410:2000));
    m_inputScroll->verticalScrollBar()->setValue(0);
    Invalidate();
}

void SmartTaxWorkspace::AddShareholder()
{
    if(!m_shareholders) return;
    if(m_shareholders->rowCount()>=10) { m_status->setText(QStringLiteral("原版最多支持 10 位股东。")); return; }
    const int row=m_shareholders->rowCount(); m_shareholders->insertRow(row);
    QComboBox* type=new QComboBox(m_shareholders);
    type->addItems({QStringLiteral("自然人"),QStringLiteral("有限公司"),QStringLiteral("个人独资"),QStringLiteral("合伙企业")});
    type->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon); type->setMinimumContentsLength(3); type->setMinimumWidth(0);
    type->setAccessibleName(QStringLiteral("股东身份"));
    QLineEdit* share=new QLineEdit(m_shareholders); share->setPlaceholderText(QStringLiteral("必填")); share->setMaxLength(8);
    share->setMinimumWidth(0); share->setAccessibleName(QStringLiteral("持股比例（%）"));
    QComboBox* role=new QComboBox(m_shareholders); role->addItems({QStringLiteral("LP"),QStringLiteral("GP")});
    role->setToolTip(QStringLiteral("GP：普通合伙人；LP：有限合伙人")); role->setAccessibleName(QStringLiteral("合伙人角色")); role->setMinimumWidth(0);
    m_shareholders->setCellWidget(row,0,type); m_shareholders->setCellWidget(row,1,share); m_shareholders->setCellWidget(row,2,role);
    connect(type,SIGNAL(currentIndexChanged(int)),this,SLOT(Invalidate()));
    connect(role,SIGNAL(currentIndexChanged(int)),this,SLOT(Invalidate()));
    connect(share,&QLineEdit::textChanged,this,&SmartTaxWorkspace::Invalidate);
    UpdateShareholderRoles(); Invalidate();
}

void SmartTaxWorkspace::UpdateShareholderRoles()
{
    if(!m_shareholders) return;
    const bool partnership=qobject_cast<QComboBox*>(m_inputs.value("targetType"))->currentData().toInt()==1;
    m_shareholders->setColumnHidden(2,!partnership);
}

void SmartTaxWorkspace::ChangeUnit(int index)
{
    SmartTaxRequest::Unit unit=index==0 ? SmartTaxRequest::Yuan : SmartTaxRequest::TenThousandYuan;
    if(unit==m_currentUnit) return;
    for(const SmartTaxField& f : CurrentScenario().fields) if(f.kind==SmartTaxField::Money) {
        QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value(f.id));
        if(edit->text().trimmed().isEmpty()) continue;
        bool ok=false; const double value=edit->text().trimmed().toDouble(&ok);
        const double cents=value*(m_currentUnit==SmartTaxRequest::Yuan ? 100 : 1000000);
        if(!ok || !std::isfinite(cents) || std::abs(cents-std::round(cents))>0.0001) {
            m_unit->blockSignals(true); m_unit->setCurrentIndex(int(m_currentUnit)); m_unit->blockSignals(false);
            ShowError(QStringLiteral("请先为“%1”填写精确到分的有效金额，再切换单位。").arg(f.label),f.id); return;
        }
    }
    for(const SmartTaxField& f : CurrentScenario().fields) if(f.kind==SmartTaxField::Money) {
        QLineEdit* edit=qobject_cast<QLineEdit*>(m_inputs.value(f.id));
        bool ok=false; double value=edit->text().trimmed().toDouble(&ok);
        if(ok && std::isfinite(value)) edit->setText(QString::number(value*(unit==SmartTaxRequest::Yuan ? 10000 : 0.0001),'f',unit==SmartTaxRequest::Yuan ? 2 : 6));
        QLabel* label=qobject_cast<QLabel*>(m_form->labelForField(edit));
        if(label) label->setText(f.label+(unit==SmartTaxRequest::Yuan ? QStringLiteral("（元）") : QStringLiteral("（万元）")));
    }
    m_currentUnit=unit; Invalidate();
}

void SmartTaxWorkspace::Invalidate()
{
    if(m_shareholders && m_shareTotal) {
        double total=0; bool valid=true;
        for(int i=0;i<m_shareholders->rowCount();++i) {
            bool ok=false; const double share=qobject_cast<QLineEdit*>(m_shareholders->cellWidget(i,1))->text().toDouble(&ok);
            valid=valid && ok && std::isfinite(share); if(ok && std::isfinite(share)) total+=share;
        }
        m_shareTotal->setText(valid?QStringLiteral("当前合计：%1%（须为 100%）").arg(total,0,'f',2):QStringLiteral("请填完各股东持股比例，合计须为 100%。"));
    }
    m_openReport->setEnabled(false);
    ++m_revision; m_resultHtml.clear(); m_export->setEnabled(false); m_copy->setEnabled(false);
    m_result->setHtml(QStringLiteral("<p style='color:#596572;line-height:1.7'>尚无当前参数的计算结果。<br>填写左侧参数后，点击“开始计算”。</p>"));
    m_status->setText(m_worker ? QStringLiteral("参数已更改，正在完成的旧计算将被忽略。") : QStringLiteral("参数已更新，请开始计算。"));
}

void SmartTaxWorkspace::ShowError(const QString& message, const QString& field)
{
    m_status->setText(message);
    m_result->setHtml(QStringLiteral("<p style='color:#A32920'>%1</p>").arg(message.toHtmlEscaped()));
    QWidget* input=m_inputs.value(field,0); if(input) input->setFocus();
}

void SmartTaxWorkspace::Calculate()
{
    if(m_worker) return;
    Invalidate();
    SmartTaxRequest request; request.scenarioId=CurrentScenario().id; request.unit=m_currentUnit;
    for(const SmartTaxField& f : CurrentScenario().fields) {
        QWidget* input=m_inputs.value(f.id);
        if(QComboBox* combo=qobject_cast<QComboBox*>(input)) request.values.insert(f.id,combo->currentData().toDouble());
        else {
            QLineEdit* edit=qobject_cast<QLineEdit*>(input); bool ok=false;
            const QString text=edit->text().trimmed(); const double value=text.toDouble(&ok);
            if(text.isEmpty() || !ok || !std::isfinite(value)) { ShowError(QStringLiteral("请为“%1”填写有效数字。").arg(f.label),f.id); return; }
            request.values.insert(f.id,value);
        }
    }
    if(m_shareholders) for(int i=0;i<m_shareholders->rowCount();++i) {
        SmartTaxRequest::Shareholder owner; bool ok=false;
        owner.type=qobject_cast<QComboBox*>(m_shareholders->cellWidget(i,0))->currentIndex();
        QLineEdit* share=qobject_cast<QLineEdit*>(m_shareholders->cellWidget(i,1)); owner.share=share->text().toDouble(&ok);
        if(!ok || !std::isfinite(owner.share)) { ShowError(QStringLiteral("请为第 %1 号股东填写有效持股比例。").arg(i+1)); share->setFocus(); return; }
        owner.generalPartner=request.values.value("targetType")==1 && qobject_cast<QComboBox*>(m_shareholders->cellWidget(i,2))->currentIndex()==1;
        request.shareholders<<owner;
    }
    m_runningRevision=m_revision;
    m_worker=new SmartTaxCalculationThread(request,this);
    connect(m_worker,&QThread::finished,this,&SmartTaxWorkspace::CalculationFinished);
    m_calculate->setEnabled(false); m_status->setText(QStringLiteral("正在计算…"));
    m_worker->start();
}

void SmartTaxWorkspace::CalculationFinished()
{
    SmartTaxResult result=m_worker->result;
    m_worker->deleteLater(); m_worker=0; m_calculate->setEnabled(true);
    if(m_runningRevision!=m_revision) { m_status->setText(QStringLiteral("参数已更改，请重新计算。")); return; }
    if(!result.ok) { ShowError(result.error,result.errorField); return; }
    const QString summary=RenderResult(result);
    m_resultHtml=result.reportHtml.isEmpty()?summary:result.reportHtml; m_result->setHtml(summary);
    m_openReport->setEnabled(!result.reportHtml.isEmpty());
    m_export->setEnabled(true); m_copy->setEnabled(true); m_status->setText(QStringLiteral("计算完成；更改任一参数后需重新计算。"));
}

void SmartTaxWorkspace::Reset()
{
    ChangeScenario();
    if(!m_inputs.isEmpty()) m_inputs.first()->setFocus();
}

QString SmartTaxWorkspace::RenderResult(const SmartTaxResult& result) const
{
    QString html=QStringLiteral("<!doctype html><html lang='zh-CN'><head><meta charset='utf-8'><meta name='viewport' content='width=device-width, initial-scale=1'><title>智能算税测算单</title></head><body style='font-family:Microsoft YaHei, sans-serif;color:#24313E;font-size:14px;max-width:960px;margin:0;padding:0'>");
    html+=QStringLiteral("<h2 style='font-size:21px;color:#17212B'>%1</h2><p style='color:#185FAF'>%2</p><p style='color:#596572;font-size:12px'>测算时间：%3 · 金额单位：元</p>")
        .arg(result.title.toHtmlEscaped(),result.conclusion.toHtmlEscaped(),QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    for(const SmartTaxRow& row : result.rows) if(row.id=="tax") {
        html+=QStringLiteral("<p style='color:#596572;margin-bottom:4px'>%1</p><p style='font-size:28px;font-weight:700;color:#185FAF;margin-top:0'>%2 <span style='font-size:13px'>元</span></p>")
            .arg(row.label.toHtmlEscaped(),Amount(row.value));
        break;
    }
    html+=QStringLiteral("<table width='100%' cellspacing='0' cellpadding='9' style='border-collapse:collapse'><tr bgcolor='#F3F6FA'><th align='left'>项目</th><th align='right'>金额 / 比例</th></tr>");
    for(const SmartTaxRow& row : result.rows) {
        html+=QStringLiteral("<tr><td style='border-bottom:1px solid #E2E6EB'>%1</td><td align='right' style='border-bottom:1px solid #E2E6EB;font-weight:600'>%2%3</td></tr>")
            .arg(row.label.toHtmlEscaped(),Amount(row.value),row.percent ? "%" : QString());
        if(!row.explanation.isEmpty()) html+=QStringLiteral("<tr><td colspan='2' style='font-size:12px;color:#596572'>%1</td></tr>").arg(row.explanation.toHtmlEscaped());
    }
    html+=QStringLiteral("</table>");
    for(const QString& note : result.notes) html+=QStringLiteral("<p style='color:#805500;background:#FFF8E8;padding:10px'>%1</p>").arg(note.toHtmlEscaped());
    html+=QStringLiteral("<h3>计税口径</h3><p>%1</p><h3>本次参数</h3><table width='100%' cellspacing='0' cellpadding='6'>").arg(result.basis.toHtmlEscaped());
    for(const SmartTaxField& f : CurrentScenario().fields) {
        const double value=result.inputsInYuan.value(f.id);
        QString displayed=f.kind==SmartTaxField::Choice ? f.options.value(f.optionValues.indexOf(value)) :
            (f.kind==SmartTaxField::Money ? Amount(value)+QStringLiteral(" 元") : QString::number(value));
        html+=QStringLiteral("<tr><td>%1</td><td align='right'>%2</td></tr>").arg(f.label.toHtmlEscaped(),displayed.toHtmlEscaped());
    }
    html+=QStringLiteral("</table><p style='font-size:12px;color:#596572'>智能算税 · 原版算法接入版。测算结果需结合实际业务、优惠资格及申报口径复核。</p></body></html>");
    return html;
}

QString SmartTaxWorkspace::ResultHtml() const { return m_resultHtml; }

bool SmartTaxWorkspace::SaveResult(const QString& path, QString* error) const
{
    if(m_resultHtml.isEmpty()) {
        if(error) *error=QStringLiteral("当前参数尚无有效计算结果。");
        return false;
    }
    QSaveFile file(path);
    const QByteArray bytes=m_resultHtml.toUtf8();
    if(!file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit()) {
        if(error) *error=file.errorString();
        return false;
    }
    return true;
}

void SmartTaxWorkspace::Export()
{
    if(m_resultHtml.isEmpty()) return;
    const QString html=m_resultHtml;
    const QString name=QStringLiteral("智能算税_%1_%2.html").arg(CurrentScenario().title,QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss"));
    const QString path=QFileDialog::getSaveFileName(this,QStringLiteral("保存测算单"),
        QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).filePath(name),QStringLiteral("HTML 测算单 (*.html)"));
    if(path.isEmpty()) return;
    if(m_resultHtml!=html) {
        m_status->setText(QStringLiteral("参数已更改，请重新计算后保存。")); return;
    }
    QString error;
    if(!SaveResult(path,&error)) {
        m_status->setText(QStringLiteral("测算单保存失败：")+error); return;
    }
    m_status->setText(QStringLiteral("测算单已保存：")+QDir::toNativeSeparators(path));
}

void SmartTaxWorkspace::OpenReport()
{
    if(m_resultHtml.isEmpty() || !m_openReport->isEnabled()) return;
    if(!m_previewDirectory) m_previewDirectory=new QTemporaryDir(QDir::tempPath()+"/caishui-smart-tax-XXXXXX");
    if(!m_previewDirectory->isValid()) { m_status->setText(QStringLiteral("无法创建本地预览目录，请使用保存报告。")); return; }
    const QString path=m_previewDirectory->filePath(QUuid::createUuid().toString()+".html");
    QString error;
    if(!SaveResult(path,&error)) { m_status->setText(QStringLiteral("报告预览失败：")+error); return; }
    if(!QDesktopServices::openUrl(QUrl::fromLocalFile(path))) {
        m_status->setText(QStringLiteral("无法打开默认浏览器，请保存 HTML 报告后双击查看。")); return;
    }
    m_status->setText(QStringLiteral("已在浏览器打开本次完整报告；需要留存时请保存 HTML 报告。"));
}
