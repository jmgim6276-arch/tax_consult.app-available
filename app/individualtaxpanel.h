#pragma once

#include "smarttaxengine.h"
#include "dialogs/calculatorcontroller.h"
#include "dialogs/socialcontributiondialog.h"
#include "dialogs/deductionitemsdialog.h"
#include "dialogs/scenariohelpdialog.h"
#include <QCheckBox>
#include <QComboBox>
#include <QFileDialog>
#include <QFrame>
#include <QHideEvent>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QSaveFile>
#include <QScrollBar>
#include <QSignalBlocker>
#include <QTextBrowser>
#include <QTextDocument>
#include <QTimer>
#include <QVBoxLayout>
#include <cmath>
#include <functional>

// Four independent requests share only the common inputs on this page. No
// calculation is duplicated here; the existing engine owns every monetary row.
class IndividualTaxPanel : public QWidget
{
public:
    explicit IndividualTaxPanel(QWidget* parent=nullptr):QWidget(parent)
    {
        setObjectName("individualTaxPanel");
        setStyleSheet(QStringLiteral(
            "QWidget#individualTaxPanel{background:white;color:#163A5F;}"
            "QLabel,QCheckBox,QRadioButton{color:#163A5F;font-size:14px;}"
            "QLineEdit,QComboBox{background:white;color:#163A5F;border:1px solid #C7D9EE;"
            "border-radius:3px;min-height:25px;padding:0 4px;font-size:14px;}"
            "QLineEdit:focus,QComboBox:focus{border:2px solid #1768B3;padding:0 3px;}"
            "QPushButton{background:#1768B3;color:white;border:1px solid #1768B3;"
            "border-radius:3px;padding:3px 7px;font-size:14px;}"
            "QPushButton:hover{background:#125DA6;}QPushButton:focus{border:2px solid #4C8DD9;}"
            "QPushButton[article=\"true\"]{background:transparent;color:#1768B3;border:0;"
            "text-decoration:underline;padding:0;font-size:12px;}"
            "QPushButton:disabled{background:#EAF0F6;color:#596572;border-color:#D3DDE7;}"
            "QPushButton[article=\"true\"]:disabled{background:transparent;color:#596572;}"
            "QPushButton[help=\"true\"]{background:white;color:#1768B3;padding:0;border:0;}"
            "QTextBrowser{background:#103D6B;color:#F7FBFF;border:1px solid #C7D9EE;padding:3px;}"));
        auto root=new QVBoxLayout(this);root->setContentsMargins(10,4,10,4);root->setSpacing(5);
        auto heading=new QHBoxLayout;heading->setSpacing(8);
        auto title=new QLabel(QStringLiteral("不同类型个体户缴税测算"),this);
        title->setStyleSheet("font-size:18px;font-weight:700;color:#164B82;");heading->addWidget(title);
        auto subtitle=new QLabel(QStringLiteral("主要税种：增值税＋经营所得个税"),this);
        subtitle->setStyleSheet("font-size:13px;");heading->addWidget(subtitle);heading->addStretch();
        heading->addWidget(new QLabel(QStringLiteral("所在地区"),this));
        m_region=Choice("region",{{QStringLiteral("市区"),0},{QStringLiteral("县城、镇"),1},{QStringLiteral("其他地区"),2}},1);
        m_region->setFixedWidth(110);heading->addWidget(m_region);root->addLayout(heading);

        auto common=new QHBoxLayout;common->setSpacing(7);
        common->addWidget(new QLabel(QStringLiteral("个体户总收入"),this));
        m_gross=Edit("gross",QString(),true,-1);m_gross->setMinimumWidth(110);common->addWidget(m_gross,2);
        common->addWidget(UnitLabel(false));common->addWidget(new QLabel(QStringLiteral("收入取得方式"),this));
        m_timing=Choice("timing",{{QStringLiteral("同一季度集中取得"),0},{QStringLiteral("年度内按季分批取得"),1}},1);
        common->addWidget(m_timing,2);common->addWidget(new QLabel(QStringLiteral("计算方式"),this));
        m_quarters=Choice("quarters",{{QStringLiteral("按第一季度计算"),1},{QStringLiteral("按前两季度计算"),2},
            {QStringLiteral("按前三季度计算"),3},{QStringLiteral("按整个年度计算"),4}},4);
        common->addWidget(m_quarters,2);root->addLayout(common);

        const QStringList titles={QStringLiteral("1）定期定额"),QStringLiteral("2）核定利润率（也叫核定所得率）"),
            QStringLiteral("3）核定附征率"),QStringLiteral("查账征收")};
        const QStringList articles={"article-2-12","article-2-13","article-2-14","article-2-9"};
        for(int i=0;i<4;++i) {
            auto block=new QWidget(this);block->setObjectName("individualBlock_"+QString::number(i));
            auto column=new QVBoxLayout(block);column->setContentsMargins(0,3,0,0);column->setSpacing(3);
            auto line=new QFrame(block);line->setFrameShape(QFrame::HLine);line->setStyleSheet("color:#C7D9EE;");column->addWidget(line);
            auto top=new QHBoxLayout;top->setSpacing(6);
            auto label=new QLabel(titles[i],block);label->setStyleSheet("font-weight:700;color:#164B82;");top->addWidget(label);
            if(i==1) {top->addSpacing(8);top->addWidget(new QLabel(QStringLiteral("利润率"),block));
                top->addWidget(Edit("profitRate","10",false,i));top->addWidget(new QLabel("%",block));}
            if(i==2) {top->addSpacing(8);top->addWidget(new QLabel(QStringLiteral("附征率"),block));
                top->addWidget(Edit("levyRate","1",false,i));top->addWidget(new QLabel("%",block));}
            if(i==3) {
                m_individual=new QRadioButton(QStringLiteral("查账征收个体户"),block);
                m_ordinary=new QRadioButton(QStringLiteral("个人独资企业/合伙企业"),block);
                m_individual->setObjectName("individualBooksIndividual");m_ordinary->setObjectName("individualBooksOrdinary");
                m_individual->setChecked(true);top->addWidget(m_individual);top->addWidget(m_ordinary);
                connect(m_individual,&QRadioButton::toggled,this,[this](){Invalidate(3);});
            }
            top->addStretch();top->addWidget(Article(i==3?QStringLiteral("查账征收个税计算方式说明"):
                i==0?QStringLiteral("定期定额个税计算方式说明"):i==1?QStringLiteral("核定利润率个税计算方式说明"):
                QStringLiteral("核定附征率个税计算方式说明"),articles[i]));
            if(i==0)top->addWidget(Article(QStringLiteral("以下额度和税率在哪里查？"),"article-2-11"));
            column->addLayout(top);
            if(i==0) {
                auto fields=new QHBoxLayout;fields->setSpacing(6);
                fields->addWidget(new QLabel(QStringLiteral("个税核定额度"),block));fields->addWidget(Edit("assessedMonthly","0",true,0),1);fields->addWidget(UnitLabel(true));
                fields->addWidget(new QLabel(QStringLiteral("个税免征额度"),block));fields->addWidget(Edit("exemptMonthly","0",true,0),1);fields->addWidget(UnitLabel(true));
                fields->addWidget(new QLabel(QStringLiteral("个税税率"),block));fields->addWidget(Edit("levyRate","1",false,0),1);fields->addWidget(new QLabel("%",block));
                column->addLayout(fields);
            }
            if(i==3) {
                auto fields=new QHBoxLayout;fields->setSpacing(4);
                fields->addWidget(new QLabel(QStringLiteral("总成本费用"),block));fields->addWidget(Edit("cost","0",true,3),2);fields->addWidget(UnitLabel(false));
                m_deduct=new QCheckBox(QStringLiteral("计入扣除项"),block);m_deduct->setObjectName("individualDeduct");fields->addWidget(m_deduct);
                const QStringList keys={"social","fund","special"};
                const QStringList labels={QStringLiteral("月社保"),QStringLiteral("月公积金"),QStringLiteral("月专项附加扣除")};
                for(int k=0;k<3;++k) {
                    fields->addWidget(new QLabel(labels[k],block));auto edit=Edit(keys[k],"0",true,3);fields->addWidget(edit,1);fields->addWidget(UnitLabel(false));
                    if(k!=1){auto button=new QPushButton(QStringLiteral("编辑"),block);button->setProperty("help",true);
                        button->setObjectName(k==0?"individualSocialEdit":"individualDeductionEdit");fields->addWidget(button);m_deductionButtons<<button;
                        connect(button,&QPushButton::clicked,this,[this,k](){if(k==0)ConfigureSocial();else ConfigureDeductions();});}
                }
                column->addLayout(fields);
                connect(m_deduct,&QCheckBox::toggled,this,[this](bool enabled){
                    for(const QString& key:QStringList{"social","fund","special"})m_fields[3][key]->setEnabled(enabled);
                    for(auto button:m_deductionButtons)button->setEnabled(enabled);Invalidate(3);
                });
                for(const QString& key:keys)m_fields[3][key]->setEnabled(false);
                for(auto button:m_deductionButtons)button->setEnabled(false);
            }
            auto row=new QHBoxLayout;row->setSpacing(7);
            auto actions=new QVBoxLayout;actions->setSpacing(4);actions->addStretch();
            auto calc=new QPushButton(QStringLiteral("计 算"),block);calc->setFixedWidth(80);calc->setObjectName("individualCalculate_"+Id(i));
            m_calculate[i]=calc;actions->addWidget(calc);
            auto save=new QPushButton(QStringLiteral("保存结果"),block);save->setProperty("article",true);save->setObjectName("individualSave_"+Id(i));save->setEnabled(false);
            m_save[i]=save;actions->addWidget(save);actions->addStretch();row->addLayout(actions);
            auto output=new QTextBrowser(block);output->setObjectName("individualResult_"+Id(i));output->setOpenLinks(false);
            output->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);output->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            output->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);output->setMinimumHeight(i==3?102:76);
            output->document()->setDocumentMargin(2);m_output[i]=output;row->addWidget(output,1);column->addLayout(row,1);root->addWidget(block,i==3?4:3);
            auto controller=new CalculatorController(this);m_controller[i]=controller;
            connect(calc,&QPushButton::clicked,this,[this,i](){Calculate(i);});
            connect(controller,&CalculatorController::BusyChanged,this,[this,i](bool busy){m_calculate[i]->setEnabled(!busy);});
            connect(controller,&CalculatorController::Completed,this,[this,i](const SmartTaxResult& result){
                QString error;if(!m_active || !Allowed() || !ConfigurationCurrent(i,&error)){Invalidate(i);if(!error.isEmpty())Fail(error);return;}
                if(!result.ok){Fail(result.error);return;}
                m_results[i]=result;m_html[i]=Render(result);m_output[i]->setHtml(m_html[i]);m_save[i]->setEnabled(true);m_status->clear();FitResults();Changed();
            });
            connect(save,&QPushButton::clicked,this,[this,i](){
                const QString path=QFileDialog::getSaveFileName(this,QStringLiteral("保存个体户测算结果"),QStringLiteral("个体户测算.html"),"HTML (*.html)");
                if(path.isEmpty())return;QString error;if(!SaveResult(path,&error,i))Fail(error);
            });
        }
        auto footer=new QHBoxLayout;footer->setSpacing(9);
        const QList<QPair<QString,QString>> links={
            {QStringLiteral("个体户类型哪里查"),"article-2-3"},{QStringLiteral("哪些行业不能注册个体户"),"article-2-16"},
            {QStringLiteral("哪些人不能注册个体户"),"article-2-17"},{QStringLiteral("个体户的优势"),"article-2-7"},
            {QStringLiteral("个体户经营风险"),"article-2-31"},{QStringLiteral("核定与查账差异"),"article-2-4"},
            {QStringLiteral("核定转查账"),"article-2-6"}};
        for(const auto& link:links)footer->addWidget(Article(link.first,link.second));footer->addStretch();root->addLayout(footer);
        auto bottom=new QHBoxLayout;bottom->setSpacing(8);
        auto help=new QPushButton(QStringLiteral("计税口径与帮助"),this);help->setProperty("article",true);help->setObjectName("individualHelp");bottom->addWidget(help);
        connect(help,&QPushButton::clicked,this,[this](){if(!Allowed())return;ScenarioHelpDialog dialog(Scenario(0),this);dialog.exec();});
        auto business=new QPushButton(QStringLiteral("经营所得单项测算"),this);business->setProperty("article",true);business->setObjectName("individualBusinessIncome");bottom->addWidget(business);
        connect(business,&QPushButton::clicked,this,[this](){if(Allowed() && openBusinessIncome)openBusinessIncome();});
        m_status=new QLabel(this);m_status->setObjectName("individualStatus");m_status->setWordWrap(true);m_status->setStyleSheet("font-size:12px;color:#A32920;");bottom->addWidget(m_status,1);
        auto clear=new QPushButton(QStringLiteral("清空结果"),this);clear->setObjectName("individualClearResults");bottom->addWidget(clear);
        connect(clear,&QPushButton::clicked,this,[this](){ClearResults();});root->addLayout(bottom);
        for(QComboBox* combo:{m_region,m_timing,m_quarters})connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){ClearResults();});
        auto guard=new QTimer(this);guard->setInterval(150);connect(guard,&QTimer::timeout,this,[this](){
            if(m_active && !Allowed())ClearResults();
        });guard->start();
    }

    static bool Handles(const QString& id){return id=="individual-fixed" || id=="individual-profit" || id=="individual-levy" || id=="individual-books";}
    static QString Id(int i){return QStringList{"individual-fixed","individual-profit","individual-levy","individual-books"}.value(i);}
    static SmartTaxScenario Scenario(int i){for(const auto& s:SmartTaxEngine::Scenarios())if(s.id==Id(i))return s;return {};}
    std::function<bool()> authorized;
    std::function<bool(const QString&)> hasArticle;
    std::function<void(const QString&)> openArticle;
    std::function<void()> openBusinessIncome;
    std::function<void()> resultChanged;
    std::function<QString(const SmartTaxResult&,const SmartTaxScenario&)> renderReport;

    void SetActive(bool active){m_active=active;if(!active)ClearResults();RefreshArticles();}
    bool UsesWan() const{return m_wan;}
    QMap<QString,QWidget*> Inputs(int i) const {
        QMap<QString,QWidget*> out;out["gross"]=m_gross;out["region"]=m_region;out["timing"]=m_timing;out["quarters"]=m_quarters;
        for(auto it=m_fields[i].begin();it!=m_fields[i].end();++it)out[it.key()]=it.value();return out;
    }
    void RefreshArticles(){for(auto button:m_articles){const QString id=button->property("articleId").toString();const bool available=hasArticle && hasArticle(id);
        button->setEnabled(available);button->setToolTip(available?button->text():QStringLiteral("当前资料包缺少对应原文"));}}
    bool ChangeUnit(bool wan,QString* error=nullptr){
        if(wan==m_wan)return true;
        for(auto edit:m_money){if(edit->text().trimmed().isEmpty())continue;bool ok=false;const double v=edit->text().toDouble(&ok);
            if(!ok || !std::isfinite(v)){if(error)*error=QStringLiteral("请先修正金额，再切换单位。");return false;}}
        for(auto edit:m_money){if(edit->text().trimmed().isEmpty())continue;const QSignalBlocker blocker(edit);
            edit->setText(QString::number(edit->text().toDouble()*(wan?0.0001:10000.0),'g',15));}
        m_wan=wan;for(auto label:m_units)label->setText((wan?QStringLiteral("万元"):QStringLiteral("元"))+(label->property("monthly").toBool()?QStringLiteral("/月"):QString()));
        ClearResults();return true;
    }
    void ClearResults(){for(int i=0;i<4;++i)Invalidate(i);}
    QString ResultHtml() const{
        if(!Allowed())return {};QString body;for(int i=0;i<4;++i){QString error;if(!m_html[i].isEmpty() && ConfigurationCurrent(i,&error))
            body+=SavedSection(i);}
        return body.isEmpty()?QString():QStringLiteral("<!doctype html><html lang='zh-CN'><meta charset='utf-8'><body style='background:white;color:#24313E;font-family:Microsoft YaHei UI'>")+body+"</body></html>";
    }
    bool SaveResult(const QString& path,QString* error,int index=-1) const{
        QString html=ResultHtml();if(index>=0){QString reason;if(!Allowed() || !ConfigurationCurrent(index,&reason) || m_html[index].isEmpty())html.clear();else html=SavedSection(index);}
        if(html.isEmpty()){if(error)*error=QStringLiteral("结果已失效或当前账号无权限。");return false;}
        if(index>=0)html=QStringLiteral("<!doctype html><html lang='zh-CN'><meta charset='utf-8'><body style='background:white;color:#24313E'>")+html+"</body></html>";
        QSaveFile file(path);const QByteArray bytes=html.toUtf8();if(!file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit()){
            if(error)*error=file.errorString();return false;}return true;
    }
    void Calculate(int i){
        if(!m_active || m_controller[i]->IsBusy())return;Invalidate(i);if(!Allowed()){Fail(QStringLiteral("当前账号无算税权限。"));return;}
        QString error;if(!ConfigurationCurrent(i,&error)){Fail(error);return;}
        SmartTaxRequest request;request.scenarioId=Id(i);request.unit=m_wan?SmartTaxRequest::TenThousandYuan:SmartTaxRequest::Yuan;
        const auto inputs=Inputs(i);
        for(const auto& field:Scenario(i).fields){double value=0;
            if(field.id=="individual")value=m_individual->isChecked()?1:0;
            else if(field.id=="deduct")value=m_deduct->isChecked()?1:0;
            else if(auto combo=qobject_cast<QComboBox*>(inputs.value(field.id)))value=combo->currentData().toDouble();
            else if(auto edit=qobject_cast<QLineEdit*>(inputs.value(field.id))){bool ok=false;value=edit->text().toDouble(&ok);
                if(!ok || !std::isfinite(value)){Fail(QStringLiteral("请完整填写有效数值；没有金额请明确填0。"));edit->setFocus();return;}}
            else {Fail(QStringLiteral("缺少测算参数。"));return;}request.values[field.id]=value;
        }
        if(request.values["gross"]<=0){Fail(QStringLiteral("请填写大于0的个体户总收入。"));m_gross->setFocus();return;}
        if(m_controller[i]->Start(request))m_status->setText(QStringLiteral("正在测算…"));
    }

protected:
    void resizeEvent(QResizeEvent* event) override{QWidget::resizeEvent(event);QTimer::singleShot(0,this,[this](){FitResults();});}
    void hideEvent(QHideEvent* event) override{ClearResults();QWidget::hideEvent(event);}

private:
    QString SavedSection(int index) const {
        const auto scenario=Scenario(index);const auto& result=m_results[index];
        if(renderReport){QString report=renderReport(result,scenario);const int begin=report.indexOf('>',report.indexOf("<body"))+1;
            const int end=report.lastIndexOf("</body>");return begin>0 && end>=begin?report.mid(begin,end-begin):report;}
        QString html="<h2>"+scenario.title.toHtmlEscaped()+"</h2>"+m_html[index];
        for(const auto& row:result.rows)html+="<p>"+row.label.toHtmlEscaped()+": "+Money(row.value)+(row.percent?"%":QStringLiteral(" 元"))+" "+row.explanation.toHtmlEscaped()+"</p>";
        html+=result.detailHtml+QStringLiteral("<h3>计税口径</h3><p>")+result.basis.toHtmlEscaped()+QStringLiteral("</p><h3>本次参数（金额：元）</h3>");
        for(const auto& field:scenario.fields){const double value=result.inputsInYuan.value(field.id);
            const QString displayed=field.kind==SmartTaxField::Choice?field.options.value(field.optionValues.indexOf(value)):QString::number(value,'g',15);
            html+="<p>"+field.label.toHtmlEscaped()+": "+displayed.toHtmlEscaped()+"</p>";}
        return html;
    }
    bool Allowed() const{return !authorized || authorized();}
    void Changed(){if(resultChanged)resultChanged();}
    void Fail(const QString& message){m_status->setText(message);}
    void Invalidate(int i){if(m_controller[i])m_controller[i]->Invalidate();m_html[i].clear();m_results[i]=SmartTaxResult();
        if(m_output[i])m_output[i]->clear();if(m_save[i])m_save[i]->setEnabled(false);if(m_status)m_status->clear();Changed();}
    QLineEdit* Edit(const QString& key,const QString& value,bool money,int section){
        auto edit=new QLineEdit(value,this);edit->setObjectName("individualInput_"+(section<0?QStringLiteral("common"):Id(section))+"_"+key);
        edit->setMinimumWidth(48);edit->setMaximumWidth(section==1 || section==2?155:QWIDGETSIZE_MAX);edit->setMaxLength(32);edit->setAccessibleName(key);
        if(section>=0)m_fields[section][key]=edit;if(money)m_money<<edit;
        connect(edit,&QLineEdit::textChanged,this,[this,section,key](){
            if(section<0)ClearResults();else {if(section==3 && (key=="social" || key=="fund"))m_social=SocialContributionRules();
                if(section==3 && key=="special")m_deductions=DeductionSnapshot();Invalidate(section);}
        });return edit;
    }
    QComboBox* Choice(const QString& key,const QList<QPair<QString,int>>& options,int selected){
        auto combo=new QComboBox(this);combo->setObjectName("individualInput_common_"+key);
        for(const auto& item:options)combo->addItem(item.first,item.second);combo->setCurrentIndex(combo->findData(selected));return combo;
    }
    QLabel* UnitLabel(bool monthly){auto label=new QLabel(QStringLiteral("元")+(monthly?QStringLiteral("/月"):QString()),this);label->setProperty("monthly",monthly);m_units<<label;return label;}
    QPushButton* Article(const QString& title,const QString& id){auto button=new QPushButton(title,this);button->setProperty("article",true);button->setProperty("articleId",id);
        button->setObjectName("individualArticle");m_articles<<button;connect(button,&QPushButton::clicked,this,[this,id](){if(Allowed() && openArticle)openArticle(id);});return button;}
    bool ConfigurationCurrent(int i,QString* error) const{
        if(i!=3 || !m_deduct->isChecked())return true;
        if(m_social.IsValid() && !SocialContribution::IsCurrent(m_social,error))return false;
        if(m_deductions.confirmed && !DeductionItems::IsCurrent(m_deductions,error))return false;return true;
    }
    void SetMoney(const QString& key,qint64 cents){const QSignalBlocker blocker(m_fields[3][key]);m_fields[3][key]->setText(QString::number(double(cents)/(m_wan?1000000.0:100.0),'g',15));}
    void ConfigureSocial(){if(!Allowed())return;SocialContributionDialog dialog(m_social,this);
        if(dialog.exec()!=QDialog::Accepted || !Allowed())return;m_social=dialog.Selection();const auto amounts=SocialContribution::Calculate(m_social,0);
        SetMoney("social",amounts.employeeSocial);SetMoney("fund",amounts.employeeHousing);Invalidate(3);}
    void ConfigureDeductions(){if(!Allowed())return;DeductionItemsDialog dialog(m_deductions,this);
        if(dialog.exec()!=QDialog::Accepted || !Allowed())return;m_deductions=dialog.Selection();SetMoney("special",m_deductions.result.monthlySpecialCents);Invalidate(3);}
    static double Value(const SmartTaxResult& result,const QString& key){for(const auto& row:result.rows)if(row.id==key)return row.value;return 0;}
    static QString Money(double value){return QString::number(value,'f',2);}
    static QString Render(const SmartTaxResult& r){
        // Formula wording is deliberately not replaced until Issue65 Q1 is resolved.
        QString html=QStringLiteral("<p style='margin:0'>缴增值税：<b>%1</b> 元，缴附加税：<b>%2</b> 元，缴个税：<b>%3</b> 元</p>")
            .arg(Money(Value(r,"vat")),Money(Value(r,"surcharge")),Money(Value(r,"incomeTax")));
        html+=QStringLiteral("<p style='margin:0'>整体缴税：<b>%1</b> 元，综合税负：<b>%2%</b>，税后到手：<b>%3</b> 元</p>")
            .arg(Money(Value(r,"tax")),Money(Value(r,"tax")/r.inputsInYuan["gross"]*100),Money(Value(r,"balance")));
        for(const auto& note:r.notes)html+="<p style='margin:0;color:#A8D7FF'>"+note.toHtmlEscaped()+"</p>";
        return html;
    }
    void FitResults(){for(int i=0;i<4;++i){auto browser=m_output[i];if(!browser || m_html[i].isEmpty())continue;
        for(int size=14;size>=12;--size){QFont font=browser->font();font.setPixelSize(size);browser->setFont(font);browser->document()->setDefaultFont(font);
            browser->document()->setTextWidth(browser->viewport()->width());if(browser->document()->size().height()<=browser->viewport()->height())break;}
        browser->setProperty("individualTextFits",browser->document()->size().height()<=browser->viewport()->height());}}

    bool m_active=false,m_wan=false;
    QLineEdit* m_gross=nullptr;
    QComboBox *m_region=nullptr,*m_timing=nullptr,*m_quarters=nullptr;
    QRadioButton *m_individual=nullptr,*m_ordinary=nullptr;
    QCheckBox* m_deduct=nullptr;
    QLabel* m_status=nullptr;
    QMap<QString,QLineEdit*> m_fields[4];
    QList<QLineEdit*> m_money;
    QList<QLabel*> m_units;
    QList<QPushButton*> m_articles,m_deductionButtons;
    CalculatorController* m_controller[4]={};
    QTextBrowser* m_output[4]={};
    QPushButton* m_calculate[4]={};
    QPushButton* m_save[4]={};
    SmartTaxResult m_results[4];
    QString m_html[4];
    SocialContributionRules m_social;
    DeductionSnapshot m_deductions;
};
