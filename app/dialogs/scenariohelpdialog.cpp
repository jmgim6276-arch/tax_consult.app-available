#include "../contentcatalog.h"
#include "scenariohelpdialog.h"
#include "readingview.h"
#include <QVBoxLayout>
#include <QTextBrowser>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QRegularExpression>
#include <QTimer>
#include <QApplication>
#include <QClipboard>

namespace {
QString FieldHtml(const SmartTaxField& field,const QString& prefix)
{
    QString html="<h3><a name='"+prefix+field.id.toHtmlEscaped()+"'></a>"+field.label.toHtmlEscaped()+"</h3>";
    QString description;
    if(field.kind==SmartTaxField::Money)description=QStringLiteral("金额字段。主工作区以当前显示的元/万元为准，独立对话框固定为元；导入表金额固定为元。无金额请明确填写 0。");
    else if(field.kind==SmartTaxField::Choice)description=QStringLiteral("可选项：")+field.options.join(QStringLiteral("；"));
    else if(field.kind==SmartTaxField::Date)description=QStringLiteral("按页面日期控件选择有效日期。");
    else description=QStringLiteral("数值范围：%1 至 %2%3。").arg(field.minimum,0,'g',12).arg(field.maximum,0,'g',12).arg(field.integer?QStringLiteral("，须为整数"):QString());
    html+="<p>"+description.toHtmlEscaped()+"</p>";
    if(!field.hint.isEmpty())html+="<p>"+field.hint.toHtmlEscaped().replace('\n',"<br>")+"</p>";
    return html;
}
}
QString ScenarioHelpDialog::Html(const SmartTaxScenario& scenario)
{
    QString html=QStringLiteral("<!doctype html><html lang='zh-CN'><meta charset='utf-8'><body><h2>%1 · 操作与计税帮助</h2><h3><a name='workflow'></a>本页操作</h3><p>%2</p><p>先选择业务口径，再填写收入、成本及扣除。修改输入后需重新计算；结果失败时先核对提示字段。帮助窗口不修改输入或结果，返回后可以继续填写。已完成结果可在原页面导出。</p><h3><a name='basis'></a>计算范围与依据状态</h3><p>%3</p><p>实现/行为来源：%4</p><p>适用期间按上方场景口径核对；原源码名称不是现行法规依据。未提供生效日期的历史说明不自动认定为当前政策。参数查询中的标准另附官方来源与覆盖日期。</p><h3><a name='fields'></a>字段与金额口径</h3>")
        .arg(scenario.title.toHtmlEscaped(),scenario.description.toHtmlEscaped(),scenario.basis.toHtmlEscaped(),scenario.source.toHtmlEscaped());
    for(const auto& field:scenario.fields)html+=FieldHtml(field,"field-");
    if(!scenario.recordColumns.isEmpty()){
        html+=QStringLiteral("<h3>表格列</h3><p>按本页模板导入，金额固定为元。导入成功后逐行核对；失败不会替换当前输入。</p>");
        for(const auto& field:scenario.recordColumns)html+=FieldHtml(field,"record-");
    }
    html+=QStringLiteral("<h3><a name='original'></a>原版字段提示（历史对照）</h3><p>以下保留源码中的原文，未在本次逐条核准现行政策；可能与当前表单的必填校验或已列出的规则疑点不同。原文不能覆盖上方场景限制，也不代表缺源专题或演示已恢复。</p>");
    QFile file(ContentCatalog::Path("source-help",":/smart-tax/source-help.json"));QJsonObject tips;
    if(file.open(QIODevice::ReadOnly))tips=QJsonDocument::fromJson(file.readAll()).object();
    QString stem=QRegularExpression("(q\\w+)\\.cpp").match(scenario.source).captured(1);
    if(stem.isEmpty() && scenario.id=="labor")stem="qlwbcdlg";
    const auto paragraphs=tips[stem].toArray();
    if(paragraphs.isEmpty())html+=QStringLiteral("<p>此场景未关联到独立的原版字段提示，以上为现有场景说明；不补写成原版内容。</p>");
    else {
        html+="<p>原文来源："+stem.toHtmlEscaped()+".cpp（源码字段提示）</p>";
        for(const auto& paragraph:paragraphs)html+="<p>"+paragraph.toString().toHtmlEscaped().replace('\n',"<br>")+"</p>";
    }
    return html+"</body></html>";
}
ScenarioHelpDialog::ScenarioHelpDialog(const SmartTaxScenario& scenario,QWidget* parent):QDialog(parent)
{
    setObjectName("scenarioHelp_"+scenario.id);setWindowTitle(scenario.title+QStringLiteral(" · 帮助"));resize(900,680);
    setStyleSheet("QDialog {background:#f5f7fa;color:#24313e;} QTextBrowser {background:white;color:#24313e;}");
    auto layout=new QVBoxLayout(this);m_browser=new QTextBrowser(this);m_browser->setObjectName("scenarioHelpText");
    auto reader=new ReadingView(m_browser,this);layout->addWidget(reader,1);
    reader->AddSection(QStringLiteral("操作"),"workflow");reader->AddSection(QStringLiteral("口径"),"basis");reader->AddSection(QStringLiteral("字段"),"fields");reader->AddSection(QStringLiteral("原提示"),"original");
    reader->SetHtml(Html(scenario),scenario.id);
    auto buttons=new QDialogButtonBox(QDialogButtonBox::Close,this);layout->addWidget(buttons);
    buttons->button(QDialogButtonBox::Close)->setText(QStringLiteral("返回表单"));buttons->button(QDialogButtonBox::Close)->setAutoDefault(false);
    auto copy=buttons->addButton(QStringLiteral("复制说明全文"),QDialogButtonBox::ActionRole);copy->setObjectName("scenarioHelpCopy");copy->setAutoDefault(false);
    connect(copy,&QPushButton::clicked,this,[this](){QApplication::clipboard()->setText(m_browser->toPlainText());});
    connect(buttons,&QDialogButtonBox::rejected,this,&QDialog::hide);
}
void ScenarioHelpDialog::Open(const QString& field)
{
    show();raise();activateWindow();
    if(!field.isEmpty())QTimer::singleShot(0,this,[this,field](){m_browser->scrollToAnchor(field);});
    m_browser->setFocus();
}
