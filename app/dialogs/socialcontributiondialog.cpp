#include "socialcontributiondialog.h"
#include <QApplication>
#include <QDoubleSpinBox>
#include <QEvent>
#include <QFrame>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QMouseEvent>
#include <QPushButton>
#include <QSettings>
#include <QSignalBlocker>
#include <QTimer>

namespace {
QLabel* Label(const QString& text, QWidget* parent, int x, int y, int width, int height)
{
    auto label=new QLabel(text,parent);label->setGeometry(x,y,width,height);return label;
}
QLineEdit* Readonly(QWidget* parent,int x,int y,int width,int height,const QString& name)
{
    auto edit=new QLineEdit(parent);edit->setObjectName(name);edit->setReadOnly(true);
    edit->setGeometry(x,y,width,height);
    edit->setStyleSheet(QStringLiteral("QLineEdit{background:#fffde2;border:1px solid #c7c7bd;border-radius:2px;color:#534f37;padding:0 5px;min-height:0px;}"));
    return edit;
}
QString Money(qint64 cents)
{
    return QString::number(cents/100.0,'f',2);
}
}

SocialContributionDialog::SocialContributionDialog(const SocialContributionRules& initial,QWidget* parent)
    : QDialog(parent),m_initial(initial)
{
    setObjectName("socialContributionDialog");
    setWindowFlags(Qt::Dialog|Qt::FramelessWindowHint);
    setFixedSize(831,719);
    setStyleSheet(QStringLiteral("QDialog#socialContributionDialog{background:#f8f8f8;color:#13284d;font-family:'Microsoft YaHei UI';font-size:13px;}"
        "QDialog#socialContributionDialog QPushButton{min-height:0px;padding:0px;}"
        "QDialog#socialContributionDialog QLineEdit{min-height:0px;}"));
    m_header=new QFrame(this);m_header->setObjectName("socialHeader");m_header->setGeometry(0,0,831,27);
    m_header->setStyleSheet(QStringLiteral("background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #0755c3,stop:0.7 #6c18ba,stop:1 #df0eae);"));
    m_header->installEventFilter(this);
    auto title=Label(QStringLiteral("选择地区、设置比例，最后点【确定】进行确认"),m_header,8,0,760,27);
    title->setStyleSheet(QStringLiteral("color:white;font-size:16px;font-weight:bold;"));
    title->setAttribute(Qt::WA_TransparentForMouseEvents);
    auto close=new QPushButton(QStringLiteral("×"),m_header);close->setObjectName("socialClose");close->setGeometry(803,0,28,27);
    close->setStyleSheet(QStringLiteral("QPushButton{color:white;background:transparent;border:0;font-size:24px;}QPushButton:hover{background:#ffffff33;}"));
    connect(close,&QPushButton::clicked,this,&QDialog::reject);

    auto regionFrame=new QFrame(this);regionFrame->setGeometry(18,32,799,110);
    regionFrame->setStyleSheet(QStringLiteral("QFrame{background:white;border:0;border-radius:11px;}"));
    for(int i=0;i<38;++i) {
        auto button=new QPushButton(regionFrame);
        button->setObjectName("socialRegion_"+QString::number(i));
        if(i==37)button->setGeometry(715,79,70,23);
        else button->setGeometry(14+(i%13)*60,9+(i/13)*35,52,23);
        button->setStyleSheet(QStringLiteral("QPushButton{background:white;color:#13284d;border:1px solid #bcbcbc;border-radius:4px;font-size:12px;padding:0;}QPushButton:checked{background:#d9619e;color:white;border-color:#d65b9c;}"));
        button->setCheckable(true);
        m_regionButtons<<button;
        connect(button,&QPushButton::clicked,this,[this,i](){if(i<m_regions.size())SelectRegion(m_regions[i].regionId);});
    }
    auto lookup=new QPushButton(QStringLiteral("⌕ 查社保基数"),this);lookup->setObjectName("socialLookup");lookup->setGeometry(5,156,95,21);
    lookup->setStyleSheet(QStringLiteral("QPushButton{color:#0961d8;border:0;background:transparent;text-align:left;padding:0;}"));
    connect(lookup,&QPushButton::clicked,this,[this](){
        Status(QStringLiteral("参数来源：录屏转录；适用期%1。")
            .arg(m_draft.effectiveFrom.isEmpty()?QStringLiteral("待核实"):m_draft.effectiveFrom+QStringLiteral(" 至 ")+m_draft.effectiveTo));
    });
    const QStringList baseLabels={QStringLiteral("当地最低社保基数:"),QStringLiteral("当地最低公积金基数:"),
        QStringLiteral("当地最高社保基数:"),QStringLiteral("当地最高公积金基数:")};
    for(int i=0;i<4;++i) {
        const int column=i%2,row=i/2,x=105+column*276,y=156+row*28;
        Label(baseLabels[i],this,x,y,130,22);
        m_bases[i]=Readonly(this,x+130,y,100,22,"socialBase_"+QString::number(i));
        Label(QStringLiteral("元"),this,x+235,y,24,22);
    }
    const QStringList notes={QStringLiteral("注意：1）月工资<最低基数，缴费基数将以最低基数为准"),
        QStringLiteral("        2）最低基数<月工资<最高基数，缴费基数将以月工资为准"),
        QStringLiteral("        3）月工资>最高基数，缴费基数将以最高基数为准"),
        QStringLiteral("        下方的测算是以最低基数为参考，各项比例是各地的标准值，可手动调整修改")};
    for(int i=0;i<4;++i) {
        auto note=Label(notes[i],this,106,210+i*16,660,16);
        note->setStyleSheet(QStringLiteral("color:#ff6800;font-size:12px;"));
    }
    auto card=new QFrame(this);card->setGeometry(106,281,618,366);
    card->setStyleSheet(QStringLiteral("QFrame{background:white;border:0;border-radius:10px;}"));
    auto tableHeader=new QFrame(card);tableHeader->setGeometry(0,0,618,41);
    tableHeader->setStyleSheet(QStringLiteral("background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #4f80fc,stop:1 #75cce1);border:0;"));
    for(const auto& heading:QList<QPair<QString,int>>{{QStringLiteral("项目"),30},
            {QStringLiteral("个人缴纳(金额:比例)"),183},{QStringLiteral("单位缴纳(金额:比例)"),414}}) {
        auto label=Label(heading.first,tableHeader,heading.second,0,215,41);
        label->setStyleSheet(QStringLiteral("color:white;font-weight:bold;font-size:16px;background:transparent;"));
    }
    for(int i=0;i<7;++i) {
        auto stripe=new QFrame(card);stripe->setGeometry(0,41+i*40,618,40);
        stripe->setStyleSheet(i%2==0?QStringLiteral("background:#e8f5ff;border:0;"):QStringLiteral("background:white;border:0;"));
        auto name=Label(SocialContribution::ItemName(i),stripe,30,0,150,40);
        name->setStyleSheet(QStringLiteral("font-weight:bold;background:transparent;"));
        for(int side=0;side<2;++side) {
            const int x=side==0?171:401;
            m_amounts[i][side]=Readonly(stripe,x,8,100,23,
                QStringLiteral("socialAmount_%1_%2").arg(i).arg(side));
            auto rate=new QDoubleSpinBox(stripe);rate->setObjectName(QStringLiteral("socialRate_%1_%2").arg(i).arg(side));
            rate->setGeometry(x+103,8,67,23);rate->setRange(0,100);rate->setDecimals(2);rate->setSingleStep(0.01);
            rate->setButtonSymbols(QAbstractSpinBox::UpDownArrows);
            rate->setStyleSheet(QStringLiteral("QDoubleSpinBox{background:white;color:#13284d;border:1px solid #c0c0c0;border-radius:2px;padding:0 1px;}"));
            m_rates[i][side]=rate;
            m_percents[i][side]=Label(QStringLiteral("%"),stripe,x+174,8,20,23);
            m_percents[i][side]->setStyleSheet(QStringLiteral("color:#0b4a9e;background:transparent;"));
            connect(rate,QOverload<double>::of(&QDoubleSpinBox::valueChanged),this,[this,i,side](double value){
                if(side==0)m_draft.rates[i].employee=value;else m_draft.rates[i].employer=value;
                Refresh();
            });
        }
    }
    const QStringList totals={QStringLiteral("个人社保合计"),QStringLiteral("个人公积金合计"),QStringLiteral("单位合计")};
    const int totalX[]={11,221,443};
    for(int i=0;i<3;++i) {
        Label(totals[i],card,totalX[i],325,i==2?56:90,30)->setStyleSheet(QStringLiteral("font-weight:bold;"));
        m_totals[i]=Readonly(card,totalX[i]+(i==2?56:90),330,80,23,"socialTotal_"+QString::number(i));
        Label(QStringLiteral("元"),card,totalX[i]+(i==2?139:173),330,20,23);
    }
    auto save=new QPushButton(QStringLiteral("▣ 存为默认配置"),this);save->setObjectName("socialSaveDefault");save->setGeometry(5,658,135,22);
    auto load=new QPushButton(QStringLiteral("☑ 导入默认配置"),this);load->setObjectName("socialLoadDefault");load->setGeometry(5,684,135,22);
    for(QPushButton* button:{save,load})button->setStyleSheet(QStringLiteral("QPushButton{color:#0d61d5;border:0;background:transparent;text-align:left;padding:0;}"));
    connect(save,&QPushButton::clicked,this,&SocialContributionDialog::SaveDefault);
    connect(load,&QPushButton::clicked,this,&SocialContributionDialog::LoadDefault);
    m_confirm=new QPushButton(QStringLiteral("确定"),this);m_confirm->setObjectName("socialConfirm");m_confirm->setGeometry(243,668,141,31);
    m_confirm->setStyleSheet(QStringLiteral("QPushButton{color:white;background:#1297ef;border:0;border-radius:4px;}"));
    auto cancel=new QPushButton(QStringLiteral("取消"),this);cancel->setObjectName("socialCancel");cancel->setGeometry(447,668,141,31);
    cancel->setStyleSheet(QStringLiteral("QPushButton{color:white;background:#df0000;border:0;border-radius:4px;}"));
    connect(m_confirm,&QPushButton::clicked,this,&SocialContributionDialog::Confirm);
    connect(cancel,&QPushButton::clicked,this,&QDialog::reject);
    m_status=Label(QString(),this,140,699,680,18);m_status->setObjectName("socialStatus");
    m_status->setStyleSheet(QStringLiteral("color:#904b00;font-size:11px;"));
    QString error;
    if(!SocialContribution::Load(&m_regions,&error)) {Status(error);m_confirm->setEnabled(false);return;}
    for(int i=0;i<m_regionButtons.size();++i) {
        m_regionButtons[i]->setVisible(i<m_regions.size());
        if(i<m_regions.size())m_regionButtons[i]->setText(m_regions[i].regionName);
    }
    SelectRegion(initial.regionId.isEmpty()?m_regions.first().regionId:initial.regionId,&initial);
}

void SocialContributionDialog::SelectRegion(QString id,const SocialContributionRules* saved)
{
    QString error;
    if(!SocialContribution::Load(&m_regions,&error)) {Status(error);m_confirm->setEnabled(false);return;}
    for(int i=0;i<m_regionButtons.size();++i) {
        m_regionButtons[i]->setVisible(i<m_regions.size());
        if(i<m_regions.size())m_regionButtons[i]->setText(m_regions[i].regionName);
    }
    int index=-1;
    for(int i=0;i<m_regions.size();++i)if(m_regions[i].regionId==id){index=i;break;}
    if(index<0) {Status(QStringLiteral("地区已停用或移除，请重新选择。"));m_confirm->setEnabled(false);return;}
    m_draft=m_regions[index];
    const bool current=saved && saved->regionId==id && saved->version==m_draft.version &&
        saved->sourceFingerprint==m_draft.sourceFingerprint;
    if(current)for(int i=0;i<7;++i) {
        if(m_draft.rates[i].employeeApplicable)m_draft.rates[i].employee=saved->rates[i].employee;
        if(m_draft.rates[i].employerApplicable)m_draft.rates[i].employer=saved->rates[i].employer;
    }
    for(int i=0;i<m_regionButtons.size();++i)m_regionButtons[i]->setChecked(i==index);
    const double bases[]={m_draft.socialMin,m_draft.housingMin,m_draft.socialMax,m_draft.housingMax};
    for(int i=0;i<4;++i)m_bases[i]->setText(QString::number(bases[i],'f',bases[i]==int(bases[i])?0:2));
    for(int i=0;i<7;++i)for(int side=0;side<2;++side) {
        QDoubleSpinBox* spin=m_rates[i][side];const QSignalBlocker blocker(spin);
        const bool active=side==0?m_draft.rates[i].employeeApplicable:m_draft.rates[i].employerApplicable;
        spin->setVisible(active);m_amounts[i][side]->setVisible(active);
        m_percents[i][side]->setVisible(active);
        spin->setValue(side==0?m_draft.rates[i].employee:m_draft.rates[i].employer);
    }
    m_confirm->setEnabled(true);Refresh();
    Status(saved && !saved->regionId.isEmpty() && !current?
        QStringLiteral("地区参数已更新，旧比例未导入，请重新核对后确认。"):QString());
}

void SocialContributionDialog::Refresh()
{
    if(m_draft.regionId.isEmpty())return;
    const SocialContributionResult result=SocialContribution::Calculate(m_draft,0);
    for(int i=0;i<7;++i)for(int side=0;side<2;++side)if(!m_amounts[i][side]->isHidden())
        m_amounts[i][side]->setText(Money(side==0?result.employee[i]:result.employer[i]));
    m_totals[0]->setText(Money(result.employeeSocial));
    m_totals[1]->setText(Money(result.employeeHousing));
    m_totals[2]->setText(Money(result.employerTotal));
}

void SocialContributionDialog::Status(const QString& message) {m_status->setText(message);}

void SocialContributionDialog::SaveDefault()
{
    if(m_draft.regionId.isEmpty())return;
    QJsonObject json{{"region_id",m_draft.regionId},{"version",m_draft.version},{"fingerprint",m_draft.sourceFingerprint}};
    QJsonArray rates;
    for(const SocialContributionRate& rate:m_draft.rates)
        rates.append(QJsonObject{{"employee",rate.employee},{"employer",rate.employer}});
    json.insert("rates",rates);
    QSettings settings(QStringLiteral("财税岁月"),QStringLiteral("财税分析工具"));
    settings.setValue(QStringLiteral("annual/social-default-v1"),QJsonDocument(json).toJson(QJsonDocument::Compact));
    settings.sync();
    Status(settings.status()==QSettings::NoError?QStringLiteral("已存为本机默认配置。"):
        QStringLiteral("本机无法保存默认配置。"));
}

void SocialContributionDialog::LoadDefault()
{
    QSettings settings(QStringLiteral("财税岁月"),QStringLiteral("财税分析工具"));
    const QJsonObject saved=QJsonDocument::fromJson(settings.value(QStringLiteral("annual/social-default-v1")).toByteArray()).object();
    const QString id=saved.value("region_id").toString();
    if(id.isEmpty()) {Status(QStringLiteral("本机没有可导入的默认配置。"));return;}
    SelectRegion(id);
    if(m_draft.regionId!=id)return;
    if(saved.value("version").toInt()!=m_draft.version || saved.value("fingerprint").toString()!=m_draft.sourceFingerprint) {
        Status(QStringLiteral("后台地区参数已更新，旧默认比例未导入；请重新核对后确认。"));return;
    }
    const QJsonArray rates=saved.value("rates").toArray();
    if(rates.size()!=7) {Status(QStringLiteral("默认比例格式无效，请重新保存。"));return;}
    for(int i=0;i<7;++i)for(int side=0;side<2;++side) {
        const QJsonValue value=rates[i].toObject().value(side==0?"employee":"employer");
        const bool active=side==0?m_draft.rates[i].employeeApplicable:m_draft.rates[i].employerApplicable;
        if(active && (!value.isDouble() || value.toDouble()<0 || value.toDouble()>100)) {
            Status(QStringLiteral("默认比例格式无效，请重新保存。"));return;
        }
    }
    for(int i=0;i<7;++i)for(int side=0;side<2;++side) {
        const bool active=side==0?m_draft.rates[i].employeeApplicable:m_draft.rates[i].employerApplicable;
        if(active)m_rates[i][side]->setValue(rates[i].toObject().value(side==0?"employee":"employer").toDouble());
    }
    Refresh();Status(QStringLiteral("已导入本机默认配置。"));
}

void SocialContributionDialog::Confirm()
{
    QString error;
    if(!SocialContribution::IsCurrent(m_draft,&error)) {Status(error);m_confirm->setEnabled(false);return;}
    accept();
}

void SocialContributionDialog::changeEvent(QEvent* event)
{
    QDialog::changeEvent(event);
    if (event->type()==QEvent::EnabledChange && !isEnabled()) {
        // Parent authorization can change while exec() is running. Disabled
        // buttons cannot cancel the modal; unwind without submitting the draft.
        QTimer::singleShot(0,this,&QDialog::reject);
    }
}

bool SocialContributionDialog::eventFilter(QObject* watched,QEvent* event)
{
    if(watched==m_header) {
        if(event->type()==QEvent::MouseButtonPress) {
            auto mouse=static_cast<QMouseEvent*>(event);
            if(mouse->button()==Qt::LeftButton) {
                m_dragging=true;
                m_dragOffset=mouse->globalPos()-frameGeometry().topLeft();
                return true;
            }
        } else if(event->type()==QEvent::MouseMove && m_dragging) {
            auto mouse=static_cast<QMouseEvent*>(event);
            move(mouse->globalPos()-m_dragOffset);
            return true;
        } else if(event->type()==QEvent::MouseButtonRelease && m_dragging) {
            m_dragging=false;
            return true;
        }
    }
    return QDialog::eventFilter(watched,event);
}
