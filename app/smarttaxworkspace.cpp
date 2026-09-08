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
    : QWidget(parent), m_worker(0), m_revision(0), m_runningRevision(0), m_currentUnit(SmartTaxRequest::Yuan)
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
    m_form=new QFormLayout; m_form->setVerticalSpacing(12); m_form->setHorizontalSpacing(12);
    m_form->setRowWrapPolicy(QFormLayout::WrapAllRows); m_form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    inputLayout->addLayout(m_form);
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
    resultHeader->addWidget(Label(QStringLiteral("结果统一为元"),"smartTaxMuted",resultPanel));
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
    root->addLayout(body);
    m_basis=Label(QString(),"smartTaxBasis",this); root->addWidget(m_basis); root->addStretch();

    connect(m_scenario, SIGNAL(currentIndexChanged(int)), this, SLOT(ChangeScenario()));
    connect(m_unit, SIGNAL(currentIndexChanged(int)), this, SLOT(ChangeUnit(int)));
    connect(m_calculate,&QPushButton::clicked,this,&SmartTaxWorkspace::Calculate);
    connect(reset,&QPushButton::clicked,this,&SmartTaxWorkspace::Reset);
    connect(m_export,&QPushButton::clicked,this,&SmartTaxWorkspace::Export);
    connect(m_copy,&QPushButton::clicked,this,[this]() {
        if(!m_resultHtml.isEmpty()) { QApplication::clipboard()->setText(m_result->toPlainText()); m_status->setText(QStringLiteral("已复制当前测算结果。")); }
    });
    ChangeScenario();
}

SmartTaxWorkspace::~SmartTaxWorkspace()
{
    // Work is bounded (allocation budget <= 10 million); the worker never touches widgets.
    if(m_worker) { disconnect(m_worker,0,this,0); m_worker->wait(); delete m_worker; }
}

SmartTaxScenario SmartTaxWorkspace::CurrentScenario() const
{
    for(const SmartTaxScenario& scenario : m_scenarios)
        if(scenario.id==m_scenario->currentData().toString()) return scenario;
    return SmartTaxScenario();
}

void SmartTaxWorkspace::ChangeScenario()
{
    m_inputs.clear();
    while(m_form->count()) {
        QLayoutItem* item=m_form->takeAt(0);
        if(item->widget()) delete item->widget();
        delete item;
    }
    const SmartTaxScenario scenario=CurrentScenario();
    m_description->setText(scenario.description);
    m_basis->setText(QStringLiteral("计税口径\n")+scenario.basis);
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
    Invalidate();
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
    m_resultHtml=RenderResult(result); m_result->setHtml(m_resultHtml);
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
