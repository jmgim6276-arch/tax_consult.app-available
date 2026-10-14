#pragma once

#include "smarttaxengine.h"
#include "loaninterestanimation.h"
#include "dialogs/calculatorcontroller.h"
#include "dialogs/scenariohelpdialog.h"
#include <QApplication>
#include <QButtonGroup>
#include <QClipboard>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QSaveFile>
#include <QScrollBar>
#include <QStyle>
#include <QTextBlock>
#include <QTextBrowser>
#include <QTextCursor>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>
#include <functional>
#include <cmath>

// Issue80: the two loan scenarios share inputs, never results or worker revisions.
// Numerical decisions and historical wording remain owned by SmartTaxEngine.
class LoanInterestPanel : public QWidget
{
public:
    std::function<WorkAuthorization*()> authorization;
    std::function<void()> resultChanged;
    std::function<void()> openContract;

    explicit LoanInterestPanel(QWidget* parent=nullptr):QWidget(parent)
    {
        setObjectName("loanInterestPanel");
        setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);
        setStyleSheet(QStringLiteral(
            "QWidget#loanInterestPanel{background:#FFFFFF;color:#164B82;font-family:'Microsoft YaHei';font-size:14px;}"
            "QLabel,QRadioButton{color:#164B82;background:transparent;font-size:14px;}"
            "QLineEdit,QComboBox{background:#FFFFFF;color:#164B82;border:1px solid #BBCDE1;border-radius:3px;padding:3px 6px;min-height:22px;font-size:14px;}"
            "QLineEdit:focus,QComboBox:focus{border:1px solid #1F6FEB;}"
            "QPushButton{background:#FFFFFF;color:#1768B3;border:1px solid #8CB8ED;border-radius:4px;padding:4px 14px;font-size:14px;}"
            "QPushButton:disabled{color:#7B8590;border-color:#D6DCE3;}"
            "QPushButton[loanPrimary=\"true\"]{background:#1F6FEB;color:#FFFFFF;border-color:#1F6FEB;}"
            "QPushButton[loanLink=\"true\"]{background:transparent;border:0;text-decoration:underline;padding:0;font-size:13px;}"
            "QTextBrowser{background:#F7FBFF;color:#164B82;border:1px solid #B8D3F2;padding:0;font-size:14px;}"
            "QToolButton{border:0;background:transparent;color:#1768B3;}"));
        m_root=new QVBoxLayout(this);m_root->setContentsMargins(0,0,0,0);m_root->setSpacing(5);
        auto title=new QHBoxLayout;
        auto heading=new QLabel(QStringLiteral("个人或者公司，借款给企业使用，利息缴税与企业税前扣除"),this);
        heading->setStyleSheet("font-size:16px;font-weight:600;color:#164B82;");
        title->addWidget(heading,1);title->addWidget(Info("loanOverviewHelp",0));
        auto lpr=new QPushButton(QStringLiteral("同期 LPR"),this);lpr->setObjectName("loanLprSettings");
        lpr->setToolTip(QStringLiteral("沿用本次借款适用时点的手工 LPR 参数；0 表示未知。"));
        connect(lpr,&QPushButton::clicked,this,[this](){EditLpr();});title->addWidget(lpr);
        m_root->addLayout(title);

        auto common=new QGridLayout;common->setContentsMargins(0,0,0,0);common->setHorizontalSpacing(12);common->setVerticalSpacing(4);
        auto paid=Options("capitalPaid",QStringLiteral("需要借款的企业注册资金情况"),
            {QStringLiteral("已全部实缴"),QStringLiteral("未全部实缴")},{1,0},1);
        m_unpaid=Field("unpaidCapital",QStringLiteral("未实缴部分的金额"),QStringLiteral("元"),QStringLiteral("0"));
        common->addWidget(paid,0,0);common->addWidget(m_unpaid,0,1);
        common->addWidget(Field("principal",QStringLiteral("借款总金额"),QStringLiteral("元")),1,0);
        auto regionHost=new QWidget(this);auto regionRow=new QHBoxLayout(regionHost);regionRow->setContentsMargins(0,0,0,0);
        regionRow->addWidget(new QLabel(QStringLiteral("所在地区"),regionHost));
        m_region=new QComboBox(regionHost);m_region->setObjectName("loanInput_region");m_region->setAccessibleName(QStringLiteral("所在地区"));
        m_region->addItems({QStringLiteral("市区"),QStringLiteral("县城、镇"),QStringLiteral("其他地区")});regionRow->addWidget(m_region,1);
        connect(m_region,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](int){InvalidateBoth();});
        common->addWidget(regionHost,1,1);
        common->addWidget(Options("chargeInterest",QStringLiteral("是否收取利息"),
            {QStringLiteral("收取利息"),QStringLiteral("不收取利息")},{1,0},1),2,0);
        m_period=Field("months",QStringLiteral("利息支付周期"),QStringLiteral("月"),QStringLiteral("12"));common->addWidget(m_period,2,1);
        common->setColumnStretch(0,1);common->setColumnStretch(1,1);m_root->addLayout(common);
        for(int i=0;i<2;++i)BuildSection(i);
        auto links=new QHBoxLayout;links->setContentsMargins(0,2,0,0);
        const QStringList titles={QStringLiteral("签订借款合同"),QStringLiteral("企业未实缴对利息支出税前扣除的影响"),
            QStringLiteral("老板从公司借款出来的风险"),QStringLiteral("老板借钱给公司的风险")};
        for(int i=0;i<titles.size();++i) {
            auto link=new QPushButton(titles[i],this);link->setObjectName("loanFooter_"+QString::number(i));link->setProperty("loanLink",true);
            links->addWidget(link);if(i<titles.size()-1)links->addStretch();
            connect(link,&QPushButton::clicked,this,[this,i](){
                if(i==0) {if(openContract)openContract();}
                else ShowAnimation(i+1);
            });
        }
        m_root->addLayout(links);UpdateConditions();
    }

    QSize sizeHint() const override { return QSize(940,690); }
    QSize minimumSizeHint() const override { return QSize(0,0); }
    void SetActive(bool active)
    {
        m_active=active;
        if(!active) {
            for(int i=0;i<2;++i)m_controller[i]->Invalidate();
            if(auto dialog=findChild<QDialog*>("loanAnimationDialog"))dialog->reject();
        }
        else ScheduleFit();
    }
    bool IsActive() const { return m_active; }
    SmartTaxRequest Request(int side,bool* valid=nullptr,QString* error=nullptr) const
    {
        SmartTaxRequest r;r.scenarioId=side==0?"loan-personal":"loan-corporate";r.unit=SmartTaxRequest::Yuan;
        r.values["capitalPaid"]=m_choices.value("capitalPaid")->checkedId();
        r.values["chargeInterest"]=m_choices.value("chargeInterest")->checkedId();
        r.values["region"]=m_region->currentIndex();r.values["vatRate"]=m_choices.value("vatRate")->checkedId();r.values["lpr"]=m_lpr;
        bool allValid=true;
        const auto read=[&](const QString& key,const QString& inputKey,bool required,double inactive) {
            bool ok=false;double value=m_edits.value(inputKey)->text().trimmed().toDouble(&ok);
            if(!required)value=inactive;
            else if(!ok || !std::isfinite(value)) {
                allValid=false;if(error && error->isEmpty())*error=QStringLiteral("请填写有效的")+m_edits.value(inputKey)->accessibleName();
            }
            r.values[key]=value;
        };
        read("principal","principal",true,0);
        read("unpaidCapital","unpaidCapital",r.values["capitalPaid"]==0,0);
        read("months","months",r.values["chargeInterest"]==1,12);
        read("annualRate",side==0?"personalRate":"corporateRate",r.values["chargeInterest"]==1,0);
        if(valid)*valid=allValid;return r;
    }
    QString ResultHtml(int side) const { return m_html[side]; }
    QString ResultHtml() const { return m_html[m_selected]; }
    const SmartTaxResult& Result(int side) const { return m_results[side]; }
    bool SaveResult(const QString& path,QString* error=nullptr) const
    {
        if(ResultHtml().isEmpty()) {if(error)*error=QStringLiteral("当前参数尚无有效计算结果。");return false;}
        QSaveFile file(path);const auto bytes=ResultHtml().toUtf8();
        if(!file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit()) {
            if(error)*error=file.errorString();return false;
        }
        return true;
    }
    void SelectSide(int side) { m_selected=side; }
    void Calculate(int side)
    {
        if(!m_active || m_controller[side]->IsBusy())return;
        Clear(side);m_selected=side;
        bool ok=false;QString error;const auto request=Request(side,&ok,&error);
        if(!ok) {Notice(side,error);return;}
        m_controller[side]->SetAuthorization(authorization?authorization():nullptr);
        if(!m_controller[side]->Start(request))Notice(side,QStringLiteral("智能算税权限未开通或已失效。"));
    }
    void Clear(int side)
    {
        m_controller[side]->Invalidate();m_results[side]=SmartTaxResult();m_html[side].clear();
        m_browser[side]->clear();m_copy[side]->setEnabled(false);m_save[side]->setEnabled(false);
        if(resultChanged)resultChanged();ScheduleFit();
    }
    bool ContentFits(int side) const
    {
        return m_browser[side]->document()->size().height()<=m_browser[side]->viewport()->height() &&
            m_browser[side]->document()->idealWidth()<=m_browser[side]->viewport()->width();
    }

protected:
    void resizeEvent(QResizeEvent* event) override {QWidget::resizeEvent(event);ScheduleFit();}
    void hideEvent(QHideEvent* event) override {SetActive(false);QWidget::hideEvent(event);}

private:
    QVBoxLayout* m_root=nullptr;
    QMap<QString,QLineEdit*> m_edits;
    QMap<QString,QButtonGroup*> m_choices;
    QComboBox* m_region=nullptr;
    QWidget *m_unpaid=nullptr,*m_period=nullptr,*m_rateRows[2]={nullptr,nullptr};
    QWidget* m_sections[2]={nullptr,nullptr};
    QTextBrowser* m_browser[2]={nullptr,nullptr};
    QPushButton *m_calculate[2]={nullptr,nullptr},*m_copy[2]={nullptr,nullptr},*m_save[2]={nullptr,nullptr};
    CalculatorController* m_controller[2]={nullptr,nullptr};
    SmartTaxResult m_results[2];QString m_html[2];double m_lpr=0;
    int m_selected=0;bool m_active=false,m_fitQueued=false;

    QWidget* Field(const QString& key,const QString& title,const QString& unit,const QString& initial=QString())
    {
        auto host=new QWidget(this);auto row=new QHBoxLayout(host);row->setContentsMargins(0,0,0,0);row->setSpacing(6);
        auto label=new QLabel(title,host);row->addWidget(label);
        auto edit=new QLineEdit(initial,host);edit->setObjectName("loanInput_"+key);edit->setAccessibleName(title);edit->setMinimumWidth(0);
        label->setBuddy(edit);row->addWidget(edit,1);row->addWidget(new QLabel(unit,host));m_edits.insert(key,edit);
        connect(edit,&QLineEdit::textChanged,this,[this,key](){
            if(!m_controller[0])return;
            if(key=="personalRate")Clear(0);else if(key=="corporateRate")Clear(1);else InvalidateBoth();
        });return host;
    }
    QWidget* Options(const QString& key,const QString& title,const QStringList& names,const QList<int>& values,int initial)
    {
        auto host=new QWidget(this);auto row=new QHBoxLayout(host);row->setContentsMargins(0,0,0,0);row->setSpacing(10);
        row->addWidget(new QLabel(title,host));auto group=new QButtonGroup(host);m_choices.insert(key,group);
        for(int i=0;i<names.size();++i) {
            auto radio=new QRadioButton(names[i],host);radio->setObjectName("loanChoice_"+key+"_"+QString::number(values[i]));
            group->addButton(radio,values[i]);row->addWidget(radio);radio->setChecked(values[i]==initial);
            connect(radio,&QRadioButton::toggled,this,[this,key](bool checked){
                if(!checked || !m_controller[1])return;
                if(key=="vatRate")Clear(1);else {UpdateConditions();InvalidateBoth();}
            });
        }
        row->addStretch();return host;
    }
    QToolButton* Info(const QString& name,int side)
    {
        auto button=new QToolButton(this);button->setObjectName(name);button->setIcon(style()->standardIcon(QStyle::SP_MessageBoxInformation));
        button->setAccessibleName(QStringLiteral("借款利息原版说明"));button->setToolTip(button->accessibleName());
        connect(button,&QToolButton::clicked,this,[this,side](){
            for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id==(side==0?"loan-personal":"loan-corporate")) {
                ScenarioHelpDialog dialog(scenario,this);dialog.exec();break;
            }
        });return button;
    }
    void BuildSection(int side)
    {
        auto section=new QWidget(this);m_sections[side]=section;auto layout=new QVBoxLayout(section);
        layout->setContentsMargins(0,0,0,0);layout->setSpacing(4);
        auto rule=new QFrame(section);rule->setFrameShape(QFrame::HLine);rule->setStyleSheet("color:#C7D9EE;");layout->addWidget(rule);
        auto title=new QHBoxLayout;title->addStretch();auto label=new QLabel(side==0?QStringLiteral("场景一：个人借款给企业"):QStringLiteral("场景二：企业借款给企业"),section);
        label->setStyleSheet("font-size:15px;font-weight:600;color:#164B82;");title->addWidget(label);title->addWidget(Info("loanSectionHelp_"+QString::number(side),side));title->addStretch();layout->addLayout(title);
        auto rateHost=new QWidget(section);m_rateRows[side]=rateHost;auto rate=new QHBoxLayout(rateHost);rate->setContentsMargins(0,0,0,0);rate->setSpacing(12);
        rate->addWidget(Field(side==0?"personalRate":"corporateRate",QStringLiteral("借款利息约定的年利率"),"%","4"),1);
        if(side==1)rate->addWidget(Options("vatRate",QStringLiteral("出借方企业类型"),{QStringLiteral("一般纳税人"),QStringLiteral("小规模纳税人")},{6,1},6));
        auto advice=new QPushButton(QStringLiteral("年利率定多少合适？"),section);advice->setObjectName("loanRateHelp_"+QString::number(side));
        connect(advice,&QPushButton::clicked,this,[this,side](){ShowAnimation(side);});rate->addWidget(advice);layout->addWidget(rateHost);
        auto actions=new QHBoxLayout;actions->addStretch(2);
        m_calculate[side]=new QPushButton(QStringLiteral("计算"),section);m_calculate[side]->setObjectName("loanCalculate_"+QString::number(side));m_calculate[side]->setProperty("loanPrimary",true);m_calculate[side]->setFixedWidth(120);
        actions->addWidget(m_calculate[side]);actions->addStretch(2);
        auto clear=new QPushButton(QStringLiteral("清空结果"),section);clear->setObjectName("loanClear_"+QString::number(side));clear->setFixedWidth(120);actions->addWidget(clear);actions->addStretch(1);
        m_copy[side]=new QPushButton(QStringLiteral("复制"),section);m_copy[side]->setObjectName("loanCopy_"+QString::number(side));m_copy[side]->setProperty("loanLink",true);m_copy[side]->setEnabled(false);actions->addWidget(m_copy[side]);
        m_save[side]=new QPushButton(QStringLiteral("保存"),section);m_save[side]->setObjectName("loanSave_"+QString::number(side));m_save[side]->setProperty("loanLink",true);m_save[side]->setEnabled(false);actions->addWidget(m_save[side]);layout->addLayout(actions);
        m_browser[side]=new QTextBrowser(section);m_browser[side]->setObjectName("loanResult_"+QString::number(side));m_browser[side]->setAccessibleName(label->text()+QStringLiteral("完整结果"));
        m_browser[side]->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);m_browser[side]->setMinimumHeight(0);
        m_browser[side]->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);m_browser[side]->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_browser[side]->document()->setDocumentMargin(6);layout->addWidget(m_browser[side],1);
        m_root->addWidget(section,1);
        m_controller[side]=new CalculatorController(this);
        connect(m_controller[side],&CalculatorController::BusyChanged,this,[this,side](bool busy){m_calculate[side]->setEnabled(!busy);m_calculate[side]->setText(busy?QStringLiteral("计算中…"):QStringLiteral("计算"));});
        connect(m_controller[side],&CalculatorController::Completed,this,[this,side](const SmartTaxResult& result){
            if(!m_active)return;
            if(!result.ok){Notice(side,result.error);return;}
            m_selected=side;m_results[side]=result;
            m_html[side]=QStringLiteral("<!DOCTYPE html><html><head><meta charset='utf-8'></head><body>")+result.detailHtml+QStringLiteral("</body></html>");
            Display(side,result.detailHtml);m_copy[side]->setEnabled(true);m_save[side]->setEnabled(true);
            if(resultChanged)resultChanged();
        });
        connect(m_calculate[side],&QPushButton::clicked,this,[this,side](){Calculate(side);});
        connect(clear,&QPushButton::clicked,this,[this,side](){Clear(side);});
        connect(m_copy[side],&QPushButton::clicked,this,[this,side](){QTextDocument doc;doc.setHtml(m_html[side]);QApplication::clipboard()->setText(doc.toPlainText());});
        connect(m_save[side],&QPushButton::clicked,this,[this,side](){
            m_selected=side;const auto path=QFileDialog::getSaveFileName(this,QStringLiteral("保存借款利息测算单"),side==0?QStringLiteral("个人借款利息.html"):QStringLiteral("企业借款利息.html"),"HTML (*.html)");
            if(path.isEmpty())return;QString error;if(!SaveResult(path,&error))QMessageBox::warning(this,QStringLiteral("保存失败"),error);
        });
    }
    void UpdateConditions()
    {
        m_unpaid->setVisible(m_choices.value("capitalPaid")->checkedId()==0);
        const bool charged=m_choices.value("chargeInterest")->checkedId()==1;m_period->setVisible(charged);
        for(auto row:m_rateRows)if(row)row->setVisible(charged);ScheduleFit();
    }
    void InvalidateBoth() {if(m_controller[0] && m_controller[1]){Clear(0);Clear(1);}}
    void Notice(int side,const QString& text) {Display(side,"<p>"+text.toHtmlEscaped()+"</p>");}
    void Display(int side,QString html)
    {
        // Only display styles change. m_html keeps the complete original output.
        html.replace(QRegularExpression("background-color\\s*:[^;'\"]+"),"background-color:#F7FBFF");
        html.replace(QRegularExpression("(?<!-)color\\s*:[^;'\"]+"),"color:#164B82");
        m_browser[side]->document()->setDefaultStyleSheet("p{margin:0;}h3{font-size:14px;margin:0;}");
        auto font=m_browser[side]->font();font.setPixelSize(14);m_browser[side]->document()->setDefaultFont(font);m_browser[side]->setHtml(html);
        auto doc=m_browser[side]->document();
        for(auto block=doc->begin();block.isValid();block=block.next()) {
            QTextCursor cursor(block);auto format=block.blockFormat();format.setTopMargin(0);format.setBottomMargin(3);format.setLineHeight(105,QTextBlockFormat::ProportionalHeight);cursor.setBlockFormat(format);
        }
        ScheduleFit();
    }
    void ScheduleFit()
    {
        if(m_fitQueued)return;m_fitQueued=true;
        QTimer::singleShot(0,this,[this](){m_fitQueued=false;
            if(!m_sections[0] || !m_sections[1])return;
            for(int i=0;i<2;++i) {
                const int needed=qMax(100,int(std::ceil(m_browser[i]->document()->size().height())));
                const int controls=m_sections[i]->height()-m_browser[i]->height();
                m_root->setStretch(m_root->indexOf(m_sections[i]),needed+qMax(0,controls));
                m_browser[i]->setProperty("loanContentFits",ContentFits(i));
            }
        });
    }
    void ShowAnimation(int topic)
    {
        LoanInterestAnimation::Dialog dialog(topic,this);dialog.exec();
    }
    void EditLpr()
    {
        QDialog dialog(this);dialog.setObjectName("loanLprDialog");dialog.setWindowTitle(QStringLiteral("本次借款的同期 LPR"));auto layout=new QVBoxLayout(&dialog);
        auto note=new QLabel(QStringLiteral("按本次借款适用时点填写同期 LPR（%）。\n0 表示尚未提供；保留原有“暂无法计算扣除额度”的说明。"),&dialog);layout->addWidget(note);
        auto edit=new QLineEdit(QString::number(m_lpr),&dialog);edit->setObjectName("loanLprValue");edit->setAccessibleName(QStringLiteral("同期 LPR（%）"));layout->addWidget(edit);
        auto error=new QLabel(&dialog);error->setStyleSheet("color:#B42318;");layout->addWidget(error);
        auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dialog);buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("确定"));buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));layout->addWidget(buttons);
        connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
        connect(buttons,&QDialogButtonBox::accepted,&dialog,[&](){bool ok=false;const double value=edit->text().toDouble(&ok);if(!ok || !std::isfinite(value) || value<0 || value>100){error->setText(QStringLiteral("请填写 0 至 100 的有效百分数。"));return;}dialog.accept();});
        if(dialog.exec()==QDialog::Accepted){const double value=edit->text().toDouble();if(m_lpr!=value){m_lpr=value;InvalidateBoth();}}
    }
};
