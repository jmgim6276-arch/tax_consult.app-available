#include "calculatordialogsession.h"
#include "calculatorcontroller.h"
#include "stepplaintext.h"
#include "taxparameterdialog.h"
#include "scenariohelpdialog.h"
#include <QToolButton>
#include "workauthorization.h"
#include <QTabWidget>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QPlainTextEdit>
#include <QTimer>
#include <QTextDocument>
#include <QTextCharFormat>
#include <QFileDialog>
#include <QSaveFile>
#include <cmath>

struct CalculatorDialogSession::Page
{
    SmartTaxScenario scenario;
    ScenarioHelpDialog* help = nullptr;
    QMap<QString,QWidget*> fields;
    CalculatorController* controller;
    QTimer* timer;
    QPushButton* calculate;
    QPushButton* save;
    QLabel* status;
    QPlainTextEdit* output;
    QString html;
    QStringList text;
    QStringList context, requestContext;
    std::function<QString()> preflight;
    int line=0,character=0;
    void ShowAll() {
        timer->stop();QTextDocument document;document.setHtml(html);
        QTextCharFormat format;format.setFont(output->font());output->setCurrentCharFormat(format);
        output->document()->setDefaultFont(output->font());output->setPlainText(document.toPlainText());
    }
};

CalculatorDialogSession::CalculatorDialogSession(QTabWidget* tabs,const QStringList& scenarios,QObject* parent):QObject(parent),m_tabs(tabs)
{
    tabs->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);
    for(const QString& id:scenarios)for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id==id) {
        auto page=new Page;page->scenario=scenario;m_pages<<page;
        auto widget=new QWidget(tabs);widget->setObjectName("calculatorPage_"+id);auto layout=new QVBoxLayout(widget);
        auto scroll=new QScrollArea(widget);scroll->setWidgetResizable(true);scroll->setFrameShape(QFrame::NoFrame);scroll->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);scroll->setMinimumHeight(100);layout->addWidget(scroll,1);
        auto formWidget=new QWidget(scroll);auto form=new QFormLayout(formWidget);scroll->setWidget(formWidget);
        auto description=new QLabel(scenario.description,formWidget);description->setWordWrap(true);form->addRow(description);
        for(const auto& field:scenario.fields) {
            QWidget* input=nullptr;
            if(field.kind==SmartTaxField::Choice){
                auto combo=new QComboBox(formWidget);
                for(int i=0;i<field.options.size();++i)combo->addItem(field.options[i],field.optionValues[i]);
                combo->setCurrentIndex(field.optionValues.indexOf(field.defaultValue));input=combo;
                connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this,page](){Invalidate(page);});
            } else {
                auto edit=new QLineEdit(formWidget);edit->setMaxLength(32);
                if(field.hasDefault)edit->setText(QString::number(field.defaultValue,'g',12));
                connect(edit,&QLineEdit::textChanged,this,[this,page](){Invalidate(page);});
                connect(edit,&QLineEdit::returnPressed,this,[this,page](){Calculate(page);});input=edit;
            }
            input->setObjectName("calculatorInput_"+id+"_"+field.id);input->setToolTip(field.hint);input->setAccessibleName(field.label);input->setMinimumHeight(28);
            page->fields[field.id]=input;
            auto row=new QWidget(formWidget);auto rowLayout=new QHBoxLayout(row);rowLayout->setContentsMargins(0,0,0,0);rowLayout->addWidget(input,1);
            auto help=new QToolButton(row);help->setText("?");help->setObjectName("calculatorFieldHelp_"+id+"_"+field.id);help->setAccessibleName(QStringLiteral("查看%1帮助").arg(field.label));help->setToolTip(help->accessibleName());rowLayout->addWidget(help);
            connect(help,&QToolButton::clicked,this,[this,page,field](){OpenHelp(page,"field-"+field.id);});
            auto label=new QLabel(field.label+(field.kind==SmartTaxField::Money?QStringLiteral("（元）"):QString()),formWidget);label->setWordWrap(true);label->setMinimumWidth(180);label->setMaximumWidth(220);label->setBuddy(input);form->addRow(label,row);
        }
        auto basis=new QLabel(QStringLiteral("计税口径：")+scenario.basis,formWidget);basis->setWordWrap(true);basis->setTextInteractionFlags(Qt::TextSelectableByMouse);form->addRow(basis);
        auto help=new QPushButton(QStringLiteral("操作与计税帮助"),formWidget);help->setObjectName("calculatorHelp_"+id);form->addRow(help);
        connect(help,&QPushButton::clicked,this,[this,page](){OpenHelp(page);});
        auto actions=new QHBoxLayout;layout->addLayout(actions);
        page->calculate=new QPushButton(QStringLiteral("测算"),widget);page->calculate->setObjectName("calculatorCalculate_"+id);actions->addWidget(page->calculate);
        page->calculate->setProperty("primary",true);
        auto clear=new QPushButton(QStringLiteral("清除结果"),widget);clear->setObjectName("calculatorClear_"+id);actions->addWidget(clear);
        auto showAll=new QPushButton(QStringLiteral("显示全部"),widget);showAll->setObjectName("calculatorShowAll_"+id);actions->addWidget(showAll);
        page->save=new QPushButton(QStringLiteral("另存结果"),widget);page->save->setEnabled(false);actions->addWidget(page->save);actions->addStretch();
        page->status=new QLabel(widget);page->status->setWordWrap(true);layout->addWidget(page->status);
        page->output=new QPlainTextEdit(widget);page->output->setObjectName("calculatorOutput_"+id);page->output->setReadOnly(true);layout->addWidget(page->output,1);
        page->output->setFont(QFont(QStringLiteral("Microsoft YaHei"),10));
        page->controller=new CalculatorController(this);page->timer=new QTimer(this);page->timer->setInterval(5);
        if(page->fields.contains("assessed") && page->fields.contains("profitRate") && page->fields.contains("costOrProfitRate")) {
            auto choice=qobject_cast<QComboBox*>(page->fields["assessed"]);
            auto update=[page,choice](){const bool assessed=choice->currentData().toDouble()==1;page->fields["profitRate"]->setEnabled(assessed);page->fields["costOrProfitRate"]->setEnabled(!assessed);};
            connect(choice,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[update](){update();});update();
        }
        connect(page->timer,&QTimer::timeout,this,[page](){if(StepShowPlainText(page->line,page->character,page->output,page->text))page->ShowAll();});
        connect(page->calculate,&QPushButton::clicked,this,[this,page](){Calculate(page);});
        connect(clear,&QPushButton::clicked,this,[this,page](){Invalidate(page);});
        connect(showAll,&QPushButton::clicked,this,[page](){page->ShowAll();});
        connect(page->controller,&CalculatorController::BusyChanged,this,[page](bool busy){page->calculate->setEnabled(!busy);});
        connect(page->controller,&CalculatorController::Completed,this,[this,page](const SmartTaxResult& result){Show(page,result);});
        connect(page->save,&QPushButton::clicked,this,[this,page,widget](){
            if(page->html.isEmpty() || (m_authorization && !m_authorization->Allows("smart-tax")))return;
            const QString path=QFileDialog::getSaveFileName(widget,QStringLiteral("另存测算结果"),page->scenario.id+".html","HTML (*.html)");if(path.isEmpty())return;
            QString error;
            if(!SaveResult(page->scenario.id,path,error))page->status->setText(QStringLiteral("保存失败：")+error);
            else page->status->setText(QStringLiteral("已保存：")+path);
        });
        tabs->addTab(widget,scenario.title);
    }
    connect(tabs,&QTabWidget::currentChanged,this,[this](){CancelPending();});
    // QLineEdit owns Return-to-calculate. A dialog auto-default Close button must not also run.
    if(auto root=qobject_cast<QWidget*>(parent))for(auto button:root->findChildren<QPushButton*>()){button->setAutoDefault(false);button->setDefault(false);}
    auto authorizationTimer=new QTimer(this);authorizationTimer->setInterval(100);
    connect(authorizationTimer,&QTimer::timeout,this,[this](){if(m_authorization && !m_authorization->Allows("smart-tax")){
      for(auto page:m_pages){
        Invalidate(page);for(auto field:page->fields)if(auto edit=qobject_cast<QLineEdit*>(field))edit->clear();
        page->status->setText(QStringLiteral("当前账号无算税权限，请重新登录。"));
      }
      emit AccessDenied();
    }});authorizationTimer->start();
}
CalculatorDialogSession::~CalculatorDialogSession(){for(auto page:m_pages){delete page->help;delete page->timer;delete page->controller;delete page;}}
void CalculatorDialogSession::OpenHelp(Page* page,const QString& anchor){
    if(m_authorization && !m_authorization->Allows("smart-tax"))return;
    if(!page->help)page->help=new ScenarioHelpDialog(page->scenario,m_tabs);
    page->help->Open(anchor);
}
void CalculatorDialogSession::SetAuthorization(WorkAuthorization* authorization){m_authorization=authorization;for(auto page:m_pages)page->controller->SetAuthorization(authorization);}
void CalculatorDialogSession::CancelPending(){for(auto page:m_pages){if(page->controller->IsBusy())Invalidate(page);page->timer->stop();}}
bool CalculatorDialogSession::Activate(const QString& scenario){for(int i=0;i<m_pages.size();++i)if(m_pages[i]->scenario.id==scenario){m_tabs->setCurrentIndex(i);return true;}return false;}
void CalculatorDialogSession::Invalidate(Page* page){page->controller->Invalidate();page->timer->stop();page->html.clear();page->text.clear();page->output->clear();page->save->setEnabled(false);page->status->clear();}
void CalculatorDialogSession::SetValues(const QString& id,const QMap<QString,double>& values){for(auto page:m_pages)if(page->scenario.id==id)for(auto it=values.begin();it!=values.end();++it){
    auto input=page->fields.value(it.key());if(auto edit=qobject_cast<QLineEdit*>(input))edit->setText(QString::number(it.value(),'g',15));else if(auto combo=qobject_cast<QComboBox*>(input))combo->setCurrentIndex(combo->findData(it.value()));
}}
QMap<QString,double> CalculatorDialogSession::Values(const QString& id) const{QMap<QString,double> values;for(auto page:m_pages)if(page->scenario.id==id)for(auto it=page->fields.begin();it!=page->fields.end();++it){
    if(auto edit=qobject_cast<QLineEdit*>(it.value())){bool ok=false;const auto value=edit->text().toDouble(&ok);if(ok && std::isfinite(value))values[it.key()]=value;}
    else if(auto combo=qobject_cast<QComboBox*>(it.value()))if(combo->currentIndex()>=0)values[it.key()]=combo->currentData().toDouble();
}return values;}
QString CalculatorDialogSession::ResultHtml(const QString& id) const{for(auto page:m_pages)if(page->scenario.id==id)return page->html;return QString();}
bool CalculatorDialogSession::SaveResult(const QString& id,const QString& path,QString& error) const {
    error.clear();const auto html=ResultHtml(id);
    if(html.isEmpty() || (m_authorization && !m_authorization->Allows("smart-tax"))){error=QStringLiteral("结果已失效或当前账号无权限。");return false;}
    QSaveFile file(path);const auto bytes=html.toUtf8();
    if(!file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit()){error=file.errorString();return false;}return true;
}
void CalculatorDialogSession::Calculate(Page* page){
    if(page->controller->IsBusy())return;
    Invalidate(page);SmartTaxRequest request;request.scenarioId=page->scenario.id;request.values=Values(request.scenarioId);
    if(page->preflight){const QString error=page->preflight();if(!error.isEmpty()){page->status->setText(error);return;}}
    // Unlike legacy implicit zero conversion, every visible numeric field must be explicit.
    if(request.values.size()!=page->scenario.fields.size()){page->status->setText(QStringLiteral("请完整填写数值；没有金额请明确填 0。"));return;}
    const auto primary=page->scenario.fields.first();
    if((primary.id=="gross" || primary.id=="net") && request.values[primary.id]<=0){page->status->setText(QStringLiteral("请填写大于 0 的收入或到手金额。"));return;}
    page->requestContext=page->context;
    if(page->controller->Start(request))page->status->setText(QStringLiteral("正在测算…"));
    else page->status->setText(QStringLiteral("当前账号无算税权限。"));
}
void CalculatorDialogSession::Show(Page* page,const SmartTaxResult& result){
    if(!result.ok){page->status->setText(result.error);return;}
    QString body="<h1>"+result.title.toHtmlEscaped()+"</h1><p>"+result.basis.toHtmlEscaped()+"</p>";
    for(const QString& line:page->requestContext)body+="<p>"+line.toHtmlEscaped()+"</p>";
    for(const auto& row:result.rows)body+="<p>"+row.label.toHtmlEscaped()+"："+QString::number(row.value,'f',2)+(row.percent?"%":QStringLiteral(" 元"))+"</p>";
    body+=result.detailHtml;
    for(const auto& note:result.notes)body+="<p>"+note.toHtmlEscaped()+"</p>";
    body+=QStringLiteral("<h3>本次参数（金额：元）</h3>");
    for(const auto& field:page->scenario.fields){const double value=result.inputsInYuan.value(field.id);
        body+="<p>"+field.label.toHtmlEscaped()+"："+(field.kind==SmartTaxField::Choice?field.options.value(field.optionValues.indexOf(value)).toHtmlEscaped():QString::number(value,'g',15))+"</p>";}
    page->html=QStringLiteral("<!doctype html><html lang='zh-CN'><meta charset='utf-8'><body style='max-width:1000px;margin:30px auto;font:16px/1.7 Microsoft YaHei,sans-serif;color:#24313e;background:white'>")+body+"</body></html>";
    QTextDocument plain;plain.setHtml(body);page->text.clear();
    for(const auto& line:plain.toPlainText().split('\n'))page->text<<("<p>"+line.toHtmlEscaped()+"</p>");
    page->line=page->character=0;page->timer->start();page->save->setEnabled(true);page->status->setText(QStringLiteral("计算完成；可显示全文或另存结果。"));emit CalculationShown(page->scenario.id);
}

void CalculatorDialogSession::SetPreflight(const QString& id, const std::function<QString()>& check)
{
    for(auto page:m_pages)if(page->scenario.id==id)page->preflight=check;
}

void CalculatorDialogSession::SetContext(const QString& id, const QStringList& context)
{
    for(auto page:m_pages)if(page->scenario.id==id && page->context!=context){
        Invalidate(page);page->context=context;page->requestContext.clear();
    }
}
