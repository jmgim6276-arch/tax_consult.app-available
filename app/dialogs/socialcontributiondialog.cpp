#include "socialcontributiondialog.h"
#include "../adaptivewindow.h"
#include "../footerreading.h"
#include <QApplication>
#include <QDoubleSpinBox>
#include <QDoubleValidator>
#include <QMessageBox>
#include <QLocale>
#include <cmath>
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
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDialogButtonBox>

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
    setProperty("adaptiveDialog", true);
    resize(831,719);
    auto root = new QVBoxLayout(this);
    root->setContentsMargins(0,0,0,0);
    root->setSpacing(0);
    setStyleSheet(QStringLiteral("QDialog#socialContributionDialog{background:#f8f8f8;color:#13284d;font-family:'Microsoft YaHei UI';font-size:13px;}"
        "QDialog#socialContributionDialog QPushButton{min-height:0px;padding:0px;}"
        "QDialog#socialContributionDialog QLineEdit{min-height:0px;}"));
    m_header=new QFrame(this);m_header->setObjectName("socialHeader");m_header->setFixedHeight(27);
    auto headerRow = new QHBoxLayout(m_header);
    headerRow->setContentsMargins(8,0,0,0);
    root->addWidget(m_header);
    m_header->setStyleSheet(QStringLiteral("background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #0755c3,stop:0.7 #6c18ba,stop:1 #df0eae);"));
    m_header->installEventFilter(this);
    auto title=Label(QStringLiteral("填写实际缴费基数、设置比例，最后点【确定】确认"),m_header,8,0,760,27);
    title->setStyleSheet(QStringLiteral("color:white;font-size:16px;font-weight:bold;"));
    title->setAttribute(Qt::WA_TransparentForMouseEvents);
    title->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Preferred);
    headerRow->addWidget(title,1);
    auto close=new QPushButton(QStringLiteral("×"),m_header);close->setObjectName("socialClose");close->setFixedSize(28,27);headerRow->addWidget(close);
    close->setStyleSheet(QStringLiteral("QPushButton{color:white;background:transparent;border:0;font-size:24px;}QPushButton:hover{background:#ffffff33;}"));
    connect(close,&QPushButton::clicked,this,&QDialog::reject);

    auto body = new QWidget;
    body->setFixedSize(831,628);
    auto scroll = AdaptiveWindow::Viewport(body,this,"socialTableViewport");
    root->addWidget(scroll,1);
    auto regionFrame=new QFrame(body);regionFrame->setGeometry(18,32,799,110);
    regionFrame->setStyleSheet(QStringLiteral("QFrame{background:white;border:0;border-radius:11px;}"));
    for(int i=0;i<38;++i) {
        auto button=new QPushButton(regionFrame);
        button->setObjectName("socialRegion_"+QString::number(i));
        if(i==37)button->setGeometry(715,79,70,23);
        else button->setGeometry(14+(i%13)*60,9+(i/13)*35,52,23);
        button->setStyleSheet(QStringLiteral("QPushButton{background:white;color:#13284d;border:1px solid #bcbcbc;border-radius:4px;font-size:12px;padding:0;}QPushButton:checked{background:#d9619e;color:white;border-color:#d65b9c;}"));
        button->setCheckable(true);
        m_regionButtons<<button;
        connect(button,&QPushButton::clicked,this,[this,i](){if(i<m_regions.size() && AllowReplace())SelectRegion(m_regions[i].regionId);else for(int j=0;j<m_regionButtons.size();++j)m_regionButtons[j]->setChecked(j<m_regions.size() && m_regions[j].regionId==m_draft.regionId);});
    }
    auto lookup=new QPushButton(QStringLiteral("⌕ 查社保基数"),body);lookup->setObjectName("socialLookup");lookup->setGeometry(5,156,95,21);
    lookup->setStyleSheet(QStringLiteral("QPushButton{color:#0961d8;border:0;background:transparent;text-align:left;padding:0;}"));
    connect(lookup,&QPushButton::clicked,this,[this](){
        auto* details=new QDialog(this);details->setObjectName("socialPolicySources");
        details->setAttribute(Qt::WA_DeleteOnClose);details->setWindowTitle(QStringLiteral("参考来源与适用范围"));
        auto* layout=new QVBoxLayout(details);auto* text=new QPlainTextEdit(details);text->setReadOnly(true);text->setPlainText(m_draft.sourceDescription);layout->addWidget(text);
        auto* close=new QDialogButtonBox(QDialogButtonBox::Close,details);layout->addWidget(close);connect(close,&QDialogButtonBox::rejected,details,&QDialog::reject);
        details->resize(760,540);details->open();
    });
    const QStringList baseLabels={QStringLiteral("社保缴费基数:"),QStringLiteral("公积金缴费基数:")};
    for(int i=0;i<2;++i) {
        const int x=105+i*330;
        Label(baseLabels[i],body,x,156,115,25);
        auto* edit=new QLineEdit(body);m_bases[i]=edit;
        edit->setObjectName("socialActualBase_"+QString::number(i));
        edit->setAccessibleName(baseLabels[i]+QStringLiteral("元/月"));
        edit->setGeometry(x+115,156,120,25);
        auto* validator=new QDoubleValidator(0,1000000,2,edit);
        validator->setNotation(QDoubleValidator::StandardNotation);
        validator->setLocale(QLocale::c());edit->setValidator(validator);
        edit->setPlaceholderText(QStringLiteral("请填写实际值"));
        Label(QStringLiteral("元/月"),body,x+240,156,55,25);
        connect(edit,&QLineEdit::textChanged,this,[this]{if(!m_loading)m_dirty=true;Refresh();});
    }
    m_reference=Label(QString(),body,106,188,690,45);
    m_reference->setWordWrap(true);m_reference->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_reference->setStyleSheet(QStringLiteral("color:#534f37;font-size:12px;"));
    auto* note=Label(QStringLiteral("上方基数可按实际修改；下方沿用原比例，可手动调整。"),body,106,238,690,22);
    note->setStyleSheet(QStringLiteral("color:#904b00;font-size:12px;"));
    auto card=new QFrame(body);card->setGeometry(106,281,618,366);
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
            const auto update=[this,i,side,rate]{
                if(m_loading)return;
                const double value=rate->value();
                auto& r=m_draft.rates[i];
                if(value<0 || rate->findChild<QLineEdit*>()->text().trimmed().isEmpty()) {
                    if(side==0)r.employeeKnown=false;else r.employerKnown=false;
                    m_dirty=true;Refresh();return;
                }
                if(side==0){r.employee=value;r.employeeKnown=true;r.employeeApplicable=true;}
                else {r.employer=value;r.employerKnown=true;r.employerApplicable=true;}
                m_dirty=true;Refresh();
            };
            connect(rate,QOverload<double>::of(&QDoubleSpinBox::valueChanged),this,[update](double){update();});
            connect(rate,&QDoubleSpinBox::editingFinished,this,update);
        }
    }
    const QStringList totals={QStringLiteral("个人社保合计"),QStringLiteral("个人公积金合计"),QStringLiteral("单位合计")};
    auto* totalsRow=new QWidget(card);totalsRow->setGeometry(11,325,596,30);
    auto* totalsLayout=new QHBoxLayout(totalsRow);totalsLayout->setContentsMargins(0,0,0,0);totalsLayout->setSpacing(3);
    for(int i=0;i<3;++i) {
        auto* label=new QLabel(totals[i],totalsRow);
        label->setStyleSheet(QStringLiteral("font-weight:bold;"));
        label->ensurePolished();
        label->setMinimumWidth(label->fontMetrics().boundingRect(totals[i]).width()+2);
        label->setSizePolicy(QSizePolicy::Minimum,QSizePolicy::Preferred);
        totalsLayout->addWidget(label);
        m_totals[i]=Readonly(totalsRow,0,0,80,23,"socialTotal_"+QString::number(i));
        m_totals[i]->setFixedSize(80,23);totalsLayout->addWidget(m_totals[i]);
        auto* unit=new QLabel(QStringLiteral("元"),totalsRow);
        unit->setSizePolicy(QSizePolicy::Minimum,QSizePolicy::Preferred);totalsLayout->addWidget(unit);
        if(i<2)totalsLayout->addStretch();
    }
    const int totalsWidth = qMax(totalsRow->width(),totalsLayout->minimumSize().width());
    if (totalsWidth > totalsRow->width()) {
        totalsRow->resize(totalsWidth,totalsRow->height());
        card->resize(totalsWidth+22,card->height());
        body->setFixedWidth(qMax(body->width(),card->geometry().right()+1));
    }
    // The fixed source table uses original dialog coordinates beneath its 27px title.
    for (auto* child : body->findChildren<QWidget*>(QString(), Qt::FindDirectChildrenOnly))
        child->move(child->x(), child->y()-27);
    auto actions = new QWidget(this);
    auto actionRows = new QGridLayout(actions);
    actionRows->setContentsMargins(8,3,8,3);
    actionRows->setHorizontalSpacing(8);
    actionRows->setVerticalSpacing(2);
    root->addWidget(actions);
    auto save=new QPushButton(QStringLiteral("▣ 存为默认配置"),actions);save->setObjectName("socialSaveDefault");
    auto load=new QPushButton(QStringLiteral("☑ 导入默认配置"),actions);load->setObjectName("socialLoadDefault");
    for (auto* link : {save,load}) FooterReading::styleLink(link, FooterReading::Alignment::Left);
    connect(save,&QPushButton::clicked,this,&SocialContributionDialog::SaveDefault);
    connect(load,&QPushButton::clicked,this,&SocialContributionDialog::LoadDefault);
    m_confirm=new QPushButton(QStringLiteral("确定"),actions);m_confirm->setObjectName("socialConfirm");
    m_confirm->setStyleSheet(QStringLiteral("QPushButton{color:white;background:#1297ef;border:0;border-radius:4px;}"));
    auto cancel=new QPushButton(QStringLiteral("取消"),actions);cancel->setObjectName("socialCancel");
    cancel->setStyleSheet(QStringLiteral("QPushButton{color:white;background:#df0000;border:0;border-radius:4px;}"));
    connect(m_confirm,&QPushButton::clicked,this,&SocialContributionDialog::Confirm);
    connect(cancel,&QPushButton::clicked,this,&QDialog::reject);
    actionRows->addWidget(save,0,0);
    actionRows->addWidget(load,1,0);
    actionRows->setColumnStretch(1,1);
    for (auto* button : {m_confirm,cancel}) {
        button->setMinimumSize(66,31);
        button->setMaximumWidth(141);
        button->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
    }
    actionRows->addWidget(m_confirm,0,2,2,1);
    actionRows->addWidget(cancel,0,3,2,1);
    setTabOrder(m_bases[0],m_bases[1]);
    setTabOrder(m_bases[1],save);
    setTabOrder(save,load);
    setTabOrder(load,m_confirm);
    setTabOrder(m_confirm,cancel);
    m_bases[0]->setFocus(Qt::OtherFocusReason);
    m_status=new QLabel(actions);
    m_status->setWordWrap(true);
    actionRows->addWidget(m_status,2,0,1,4);
    m_status->setObjectName("socialStatus");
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
    m_loading=true;
    m_draft=m_regions[index];
    if(!m_draft.useActualBases) {
        m_draft.actualSocialBase=m_draft.socialMin;
        m_draft.actualHousingBase=m_draft.housingMin;
    }
    m_draft.useActualBases=true;
    const bool current=saved && saved->regionId==id && saved->version==m_draft.version &&
        saved->sourceFingerprint==m_draft.sourceFingerprint;
    if(current && saved->IsValid() && saved->useActualBases) {
        m_draft.actualSocialBase=saved->actualSocialBase;
        m_draft.actualHousingBase=saved->actualHousingBase;
    }
    if(current && saved->ReadyToCalculate())for(int i=0;i<7;++i)m_draft.rates[i]=saved->rates[i];
    for(int i=0;i<m_regionButtons.size();++i)m_regionButtons[i]->setChecked(i==index);
    const double bases[]={m_draft.actualSocialBase,m_draft.actualHousingBase};
    for(int i=0;i<2;++i)m_bases[i]->setText(m_draft.hasPlanningDefaults || (current && saved->useActualBases) || (i==0?m_draft.socialReferenceKnown:m_draft.housingReferenceKnown)?QString::number(bases[i],'f',2):QString());
    const auto reference=[](bool known,double low,double high){return known?QStringLiteral("%1–%2 元/月").arg(low).arg(high):QStringLiteral("待核实，请按实际缴费填写");};
    m_reference->setText(QStringLiteral("参考范围：社保 %1；公积金 %2。\n%3；历史或跨适用期测算须另行核对，详情见查社保基数。")
        .arg(reference(m_draft.socialReferenceKnown,m_draft.socialMin,m_draft.socialMax))
        .arg(reference(m_draft.housingReferenceKnown,m_draft.housingMin,m_draft.housingMax)).arg(m_draft.reviewStatus));
    if(m_draft.hasPlanningDefaults)m_reference->setText(QStringLiteral("默认值仅供测算参考，请按实际缴费修改。比例沿用原版。\n地区适用范围和来源见“查社保基数”。"));
    for(int i=0;i<7;++i)for(int side=0;side<2;++side) {
        QDoubleSpinBox* spin=m_rates[i][side];const QSignalBlocker blocker(spin);
        const auto& r=m_draft.rates[i];
        const bool known=side==0?r.employeeKnown:r.employerKnown;
        const bool active=side==0?r.employeeApplicable:r.employerApplicable;
        spin->setVisible(active || !known);m_amounts[i][side]->setVisible(active || !known);m_percents[i][side]->setVisible(active || !known);
        spin->setMinimum(known?0:-0.01);
        spin->setSpecialValueText(known?QString():QStringLiteral(" "));
        spin->setValue(known?(side==0?r.employee:r.employer):-0.01);
    }
    m_loading=false;m_dirty=false;Refresh();
    Status(saved && !saved->regionId.isEmpty() && !current?
        QStringLiteral("地区参数已更新，旧比例未导入，请重新核对后确认。"):QString());
}

void SocialContributionDialog::Refresh()
{
    if(m_loading || m_draft.regionId.isEmpty())return;
    const bool valid=ReadBases();m_confirm->setEnabled(valid);
    if(!valid) {
        for(auto& row:m_amounts)for(auto* amount:row)amount->clear();
        for(auto* total:m_totals)total->clear();
        Status(QStringLiteral("请填写实际基数（最多两位小数）及有效比例。"));return;
    }
    if(m_dirty)Status(QStringLiteral("自定义：将按本窗口确认的基数和比例计算。"));
    const SocialContributionResult result=SocialContribution::Calculate(m_draft,0);
    for(int i=0;i<7;++i)for(int side=0;side<2;++side)if(!m_amounts[i][side]->isHidden())
        m_amounts[i][side]->setText(Money(side==0?result.employee[i]:result.employer[i]));
    m_totals[0]->setText(Money(result.employeeSocial));
    m_totals[1]->setText(Money(result.employeeHousing));
    m_totals[2]->setText(Money(result.employerTotal));
}

bool SocialContributionDialog::ReadBases()
{
    for(auto& row:m_rates)for(auto* rate:row)
        if(!rate->isHidden() && !rate->hasAcceptableInput())return false;
    double values[2];
    for(int i=0;i<2;++i) {
        QString text=m_bases[i]->text().trimmed();int position=0;bool ok=false;
        if(m_bases[i]->validator()->validate(text,position)!=QValidator::Acceptable)return false;
        values[i]=QLocale::c().toDouble(text,&ok);
        if(!ok || !std::isfinite(values[i]) || values[i]<0 || values[i]>1000000)return false;
    }
    m_draft.useActualBases=true;m_draft.actualSocialBase=values[0];m_draft.actualHousingBase=values[1];
    return m_draft.ReadyToCalculate();
}

bool SocialContributionDialog::AllowReplace()
{
    return !m_dirty || QMessageBox::question(this,QStringLiteral("替换当前配置"),
        QStringLiteral("当前有自定义修改。继续将载入另一份配置，是否替换？"),
        QMessageBox::Yes|QMessageBox::No,QMessageBox::No)==QMessageBox::Yes;
}

void SocialContributionDialog::Status(const QString& message) {m_status->setText(message);}

void SocialContributionDialog::SaveDefault()
{
    if(!ReadBases()) {Status(QStringLiteral("请先填写有效的实际基数和比例。"));return;}
    QJsonObject json{{"region_id",m_draft.regionId},{"version",m_draft.version},{"fingerprint",m_draft.sourceFingerprint}};
    QJsonArray rates;
    for(const SocialContributionRate& rate:m_draft.rates)
        rates.append(QJsonObject{{"employee",rate.employee},{"employer",rate.employer},{"employee_applicable",rate.employeeApplicable},{"employer_applicable",rate.employerApplicable}});
    json.insert("rates",rates);
    json.insert("schema_version",3);
    json.insert("actual_social_base",m_draft.actualSocialBase);
    json.insert("actual_housing_base",m_draft.actualHousingBase);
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
    SocialContributionRules candidate;
    for(const auto& region:m_regions)if(region.regionId==id)candidate=region;
    if(candidate.regionId.isEmpty() || saved.value("version").toInt()!=candidate.version ||
        saved.value("fingerprint").toString()!=candidate.sourceFingerprint) {
        Status(QStringLiteral("地区参数已更新或停用，未替换当前配置；请重新核对后保存。"));return;
    }
    if(saved.value("schema_version").toInt()!=3) {
        Status(QStringLiteral("旧默认配置未记录各项适用状态，未自动导入；请重新核对并保存。"));return;
    }
    const QJsonArray rates=saved.value("rates").toArray();
    if(rates.size()!=7) {Status(QStringLiteral("默认配置格式无效，当前修改已保留。"));return;}
    for(int i=0;i<7;++i)for(int side=0;side<2;++side) {
        const QJsonValue value=rates[i].toObject().value(side==0?"employee":"employer");
        if(!value.isDouble()) {Status(QStringLiteral("默认比例格式无效，当前修改已保留。"));return;}
        const auto applicability=rates[i].toObject().value(side==0?"employee_applicable":"employer_applicable");
        if(!applicability.isBool()) {Status(QStringLiteral("默认配置缺少适用状态，当前修改已保留。"));return;}
        auto& r=candidate.rates[i];
        if(side==0) {r.employee=value.toDouble();r.employeeApplicable=applicability.toBool();r.employeeKnown=true;}
        else {r.employer=value.toDouble();r.employerApplicable=applicability.toBool();r.employerKnown=true;}
    }
    if(!saved.value("actual_social_base").isDouble() || !saved.value("actual_housing_base").isDouble()) {
        Status(QStringLiteral("默认配置缺少实际缴费基数，当前修改已保留。"));return;
    }
    candidate.useActualBases=true;
    candidate.actualSocialBase=saved.value("actual_social_base").toDouble();
    candidate.actualHousingBase=saved.value("actual_housing_base").toDouble();
    if(!candidate.ReadyToCalculate()) {Status(QStringLiteral("默认基数或比例无效，当前修改已保留。"));return;}
    if(!AllowReplace())return;
    SelectRegion(id,&candidate);m_dirty=true;
    Status(QStringLiteral("已导入本机自定义配置，请核对实际缴费基数和比例。"));
}

void SocialContributionDialog::Confirm()
{
    if(!ReadBases()) {Status(QStringLiteral("请先填写有效的实际缴费基数。"));return;}
    QString error;
    if(!SocialContribution::IsCurrent(m_draft,&error)) {Status(error);m_confirm->setEnabled(false);return;}
    if(((m_draft.socialReferenceKnown && (m_draft.actualSocialBase<m_draft.socialMin || m_draft.actualSocialBase>m_draft.socialMax)) ||
        (m_draft.housingReferenceKnown && (m_draft.actualHousingBase<m_draft.housingMin || m_draft.actualHousingBase>m_draft.housingMax))) &&
        QMessageBox::question(this,QStringLiteral("确认实际缴费基数"),
            QStringLiteral("填写值超出当前参考范围。确认这是实际缴费基数并继续计算吗？"),
            QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;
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
