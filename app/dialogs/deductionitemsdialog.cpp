#include "../footerreading.h"
#include "deductionitemsdialog.h"
#include <QCheckBox>
#include <QComboBox>
#include <QDoubleValidator>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QSpinBox>

namespace {
QString Money(double value) {return QString::number(value,'f',value==int(value)?0:2);}
const char* ids[]={"baby","child","housing_loan","housing_rent","elderly","education","medical","supplements"};
const int heights[]={67,67,65,117,66,85,82,64};
const char* titles[]={"婴幼儿照护","子女教育","住房贷款","住房租金","赡养老人","继续教育","大病医疗","补充年金保险"};
const char* descriptions[]={
    "3岁以下婴幼儿照护\n每个婴幼儿每月扣除2000元\n可夫妻某一方100%扣除，或各扣除50%",
    "子女接受全日制教育，最高到博士后，海外留学也可以\n每个子女每月扣除2000元\n可夫妻某一方100%扣除，或各扣除50%",
    "本人或配偶购买的境内住房，并且是属于首套住房贷款\n扣除标准1000元/月，最长扣除20年\n可夫妻某一方100%扣除，或各扣除50%",
    "省会城市直辖市，每月扣除1500元\n市辖区户籍人口>100万，每月扣除1100元\n市辖区户籍人口≤100万，每月扣除800元\n1）本人及配偶在主要工作城市无自有住房\n2）本人及配偶扣除年度内未使用住房贷款扣除项\n3）本人及配偶工作城市相同的，配偶未使用过住房租金扣除",
    "被赡养人包括：1）父母；2）子女均已去世的祖父母或外祖父母\n被赡养人有一位满60岁\n独生子女每月扣除3000元，非独生子女每人每月扣除不超过1500元",
    "1）学历学位教育，例如“专升本”、在职研究生等，每月扣除400元\n注意学历学位教育不允许同时扣除多个，最长扣除4年\n2）职业资格教育，例如取得“注会”、“税务师”证书等\n在取得证书的当年，扣除3600元，一个年度内最多扣除3600元",
    "扣除医保和商业保险后，个人负担减15000元后，在80000元内扣除\n注意在汇算清缴时填写，平时月度不参与扣除\n子女大病医疗并且子女未参加工作的，父母可以扣除\n只能夫妻一方扣除，如果夫妻两人同时都有大病医疗，才允许双方扣",
    "补充年金不超过工资4%的部分允许扣除\n税收递延年金不超过工资6%的部分允许扣除，每月不超过1000元\n商业健康险按每月200元扣除"
};
QString Description(int index,const DeductionRules& rules)
{
    QString value=QString::fromUtf8(descriptions[index]);
    const QJsonObject& parameters=rules.parameters;
    const auto number=[&parameters](const char* key){return QString::number(parameters.value(QLatin1String(key)).toDouble(),'g',12);};
    if(index==0)value.replace(QStringLiteral("2000元"),number("baby_monthly")+QStringLiteral("元"));
    if(index==1)value.replace(QStringLiteral("2000元"),number("child_monthly")+QStringLiteral("元"));
    if(index==2)value.replace(QStringLiteral("1000元/月"),number("loan_monthly")+QStringLiteral("元/月"));
    if(index==3 && rules.rentTiers.size()>=3) {
        value.replace(QStringLiteral("1500元"),QString::number(rules.rentTiers[0])+QStringLiteral("元"));
        value.replace(QStringLiteral("1100元"),QString::number(rules.rentTiers[1])+QStringLiteral("元"));
        value.replace(QStringLiteral("800元"),QString::number(rules.rentTiers[2])+QStringLiteral("元"));
    }
    if(index==4) {
        value.replace(QStringLiteral("3000元"),number("elderly_only_monthly")+QStringLiteral("元"));
        value.replace(QStringLiteral("1500元"),number("elderly_other_max_monthly")+QStringLiteral("元"));
    }
    if(index==5) {
        value.replace(QStringLiteral("400元"),number("education_monthly")+QStringLiteral("元"));
        value.replace(QStringLiteral("3600元"),number("certificate_annual")+QStringLiteral("元"));
    }
    if(index==6) {
        value.replace(QStringLiteral("15000元"),number("medical_self_pay_threshold")+QStringLiteral("元"));
        value.replace(QStringLiteral("80000元"),number("medical_annual_max")+QStringLiteral("元"));
    }
    if(index==7) {
        value.replace(QStringLiteral("4%"),number("annuity_wage_percent")+QStringLiteral("%"));
        value.replace(QStringLiteral("6%"),number("deferred_wage_percent")+QStringLiteral("%"));
        value.replace(QStringLiteral("1000元"),number("deferred_monthly_max")+QStringLiteral("元"));
        value.replace(QStringLiteral("200元"),number("health_monthly_max")+QStringLiteral("元"));
    }
    return value;
}
}

DeductionItemsDialog::DeductionItemsDialog(const DeductionSnapshot& initial,QWidget* parent)
    :QDialog(parent)
{
    setObjectName("deductionItemsDialog");
    setWindowTitle(QStringLiteral("扣除项"));
    setWindowFlags(Qt::Dialog|Qt::WindowTitleHint|Qt::WindowCloseButtonHint);
    setMinimumSize(838,724);resize(838,724);
    setStyleSheet(QStringLiteral("QDialog#deductionItemsDialog{background:#ffffff;color:#13284d;font-family:'Microsoft YaHei UI';font-size:12px;}"
        "QDialog#deductionItemsDialog QLineEdit,QDialog#deductionItemsDialog QSpinBox,QDialog#deductionItemsDialog QComboBox{min-height:0px;padding:0 3px;border:1px solid #c2c2c2;background:white;color:#24313e;}"
        "QDialog#deductionItemsDialog QCheckBox{spacing:3px;}"
        "QDialog#deductionItemsDialog QCheckBox::indicator{width:16px;height:16px;}"
        "QDialog#deductionItemsDialog QCheckBox::indicator:checked{image:url(:/deduction/check-on.svg);}"
        "QDialog#deductionItemsDialog QCheckBox::indicator:unchecked{image:url(:/deduction/check-off.svg);}"));
    QString error;m_rules=DeductionItems::Load(&error);
    m_state=initial.confirmed?initial.state:DeductionItems::DefaultState();
    Build();
    if(!m_rules.IsValid())m_status->setText(error);
    else if(initial.confirmed && !DeductionItems::IsCurrent(initial))
        m_status->setText(QStringLiteral("规则版本已变化，请复核后重新确认。"));
    Refresh();
}

QLabel* DeductionItemsDialog::Text(const QString& title,QWidget* row,int x,int y,int width,int height,const QString& color)
{
    QLabel* label=new QLabel(title,row);label->setGeometry(x,y,width,height);
    label->setAlignment(Qt::AlignLeft|Qt::AlignVCenter);
    label->setStyleSheet(QStringLiteral("color:%1;background:transparent;font-size:12px;").arg(color));
    return label;
}
QCheckBox* DeductionItemsDialog::Check(const QString& name,const QString& title,QWidget* row,int x,int y,int width)
{
    auto check=new QCheckBox(title,row);check->setObjectName("deduction_"+name);check->setGeometry(x,y,width,23);
    m_checks.insert(name,check);
    connect(check,&QCheckBox::toggled,this,[this,name](bool checked){
        if(m_building)return;
        if(name=="housing_loan.selected" && checked)m_checks["housing_rent.selected"]->setChecked(false);
        if(name=="housing_rent.selected" && checked)m_checks["housing_loan.selected"]->setChecked(false);
        if(name=="elderly.only_child" && !checked)
            m_amounts["elderly.amount"]->setText(Money(m_state.value("elderly").toObject().value("amount").toDouble()));
        ReadState();Refresh();
    });
    return check;
}
QCheckBox* DeductionItemsDialog::Group(const QString& id,const QString& title,QWidget* row)
{
    auto check=Check(id+".selected",title,row,17,(row->height()-24)/2,124);
    check->setStyleSheet(QStringLiteral("QCheckBox{color:#ef4100;font-size:15px;font-weight:bold;background:transparent;}"));
    return check;
}
QLineEdit* DeductionItemsDialog::Amount(const QString& name,QWidget* row,int x,int y,int width,bool fixed)
{
    auto edit=new QLineEdit(row);edit->setObjectName("deduction_"+name);edit->setGeometry(x,y,width,23);
    edit->setReadOnly(fixed);edit->setAlignment(Qt::AlignLeft|Qt::AlignVCenter);
    edit->setStyleSheet(fixed?QStringLiteral("QLineEdit{background:#fffde0;border:1px solid #c9c9ba;color:#24313e;}"):
        QStringLiteral("QLineEdit{background:white;border:1px solid #bcbcbc;color:#24313e;}"));
    if(!fixed) {
        edit->setValidator(new QDoubleValidator(0,1000000,2,edit));
        connect(edit,&QLineEdit::textChanged,this,[this](){if(!m_building){ReadState();Refresh();}});
    }
    m_amounts.insert(name,edit);return edit;
}

void DeductionItemsDialog::Build()
{
    auto header=new QFrame(this);header->setGeometry(0,0,838,30);
    header->setStyleSheet(QStringLiteral("background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #2037aa,stop:0.7 #6722c4,stop:1 #d408c7);"));
    for(const auto& item:QList<QPair<QString,int>>{{QStringLiteral("扣除项"),18},{QStringLiteral("说明"),145},{QStringLiteral("计算"),557}}) {
        auto label=Text(item.first,header,item.second,0,100,30,QStringLiteral("white"));
        label->setStyleSheet(QStringLiteral("color:white;font-size:15px;font-weight:bold;background:transparent;"));
    }
    auto scroll=new QScrollArea(this);scroll->setObjectName("deductionRowsScroll");scroll->setGeometry(0,30,838,613);
    scroll->setWidgetResizable(false);scroll->setFrameShape(QFrame::NoFrame);scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto canvas=new QWidget;canvas->setObjectName("deductionRows");canvas->setFixedSize(836,613);scroll->setWidget(canvas);
    int y=0;
    for(int i=0;i<8;++i) {
        auto row=new QWidget(canvas);row->setObjectName(QStringLiteral("deductionRow_%1").arg(QLatin1String(ids[i])));
        row->setGeometry(0,y,836,heights[i]);row->setStyleSheet(i%2==0?QStringLiteral("background:#fff0f0;"):
            QStringLiteral("background:#ffffff;"));m_rows.insert(QLatin1String(ids[i]),row);
        Group(QLatin1String(ids[i]),QString::fromUtf8(titles[i]),row);
        auto description=Text(Description(i,m_rules),row,145,2,407,heights[i]-4,
            i%2==0?QStringLiteral("#2545e7"):QStringLiteral("#169b8a"));
        if (QLatin1String(ids[i]) == "medical") description->setStyleSheet(FooterReading::secondaryCss());
        description->setWordWrap(true);description->setAlignment(Qt::AlignLeft|Qt::AlignVCenter);
        y+=heights[i];
    }
    QWidget* baby=m_rows["baby"];
    Text(QStringLiteral("婴幼儿数量"),baby,560,4,78,24,"#2545e7");
    m_babyCount=new QSpinBox(baby);m_babyCount->setObjectName("deduction_baby_count");
    m_babyCount->setGeometry(634,8,49,23);m_babyCount->setRange(1,1000000);
    Check("baby.shared",QStringLiteral("夫妻共同扣除"),baby,560,35,117);
    Amount("baby_display",baby,681,36,89,true);Text(QStringLiteral("元/月"),baby,775,36,55,23,"#2545e7");
    QWidget* child=m_rows["child"];
    Text(QStringLiteral("子女数量"),child,560,4,78,24,"#169b8a");
    m_childCount=new QSpinBox(child);m_childCount->setObjectName("deduction_child_count");
    m_childCount->setGeometry(634,8,49,23);m_childCount->setRange(1,1000000);
    Check("child.shared",QStringLiteral("夫妻共同扣除"),child,560,35,117);
    Amount("child_display",child,681,36,89,true);Text(QStringLiteral("元/月"),child,775,36,55,23,"#169b8a");
    QWidget* loan=m_rows["housing_loan"];
    Check("housing_loan.shared",QStringLiteral("夫妻共同扣除"),loan,560,22,117);
    Amount("loan_display",loan,681,22,89,true);Text(QStringLiteral("元/月"),loan,775,22,55,23,"#2545e7");
    QWidget* rent=m_rows["housing_rent"];
    Text(QStringLiteral("请根据描述选择:"),rent,560,44,120,23,"#169b8a");
    m_rentTier=new QComboBox(rent);m_rentTier->setObjectName("deduction_housing_rent_tier");
    m_rentTier->setGeometry(681,44,89,23);
    for(int tier:m_rules.rentTiers)m_rentTier->addItem(QString::number(tier),tier);
    Text(QStringLiteral("元/月"),rent,775,44,55,23,"#169b8a");
    QWidget* elderly=m_rows["elderly"];
    Check("elderly.only_child",QStringLiteral("独生子女"),elderly,560,22,117);
    Amount("elderly.amount",elderly,681,22,89,false);Text(QStringLiteral("元/月"),elderly,775,22,55,23,"#2545e7");
    QWidget* education=m_rows["education"];
    Check("education.degree",QStringLiteral("学历学位教育"),education,560,15,117);
    Amount("degree_display",education,681,15,89,true);Text(QStringLiteral("元/月"),education,775,15,55,23,"#169b8a");
    Check("education.certificate",QStringLiteral("职业资格教育"),education,560,46,117);
    Amount("certificate_display",education,681,46,89,true);Text(QStringLiteral("元/年"),education,775,46,55,23,"#e50018");
    QWidget* medical=m_rows["medical"];
    Text(QStringLiteral("请根据左侧描述填写全年扣除金额"),medical,560,8,264,25,"#596572")->setStyleSheet(FooterReading::secondaryCss());
    Amount("medical.annual_amount",medical,681,36,89,false);
    Text(QStringLiteral("元/年"),medical,775,36,55,23,"#e50018");
    QWidget* supplements=m_rows["supplements"];
    const QStringList keys={"supplements.annuity","supplements.deferred_annuity","supplements.health_insurance"};
    const QStringList names={QStringLiteral("补充年金"),QStringLiteral("税收递延年金"),QStringLiteral("商业健康险")};
    const QStringList fields={"supplements.annuity_amount","supplements.deferred_annuity_amount","supplements.health_insurance_amount"};
    for(int i=0;i<3;++i) {
        Check(keys[i],names[i],supplements,560,i*20,120);
        Amount(fields[i],supplements,681,i*20,89,false);
        Text(QStringLiteral("元/月"),supplements,775,i*20,55,23,"#169b8a");
    }
    connect(m_babyCount,QOverload<int>::of(&QSpinBox::valueChanged),this,[this](){if(!m_building){ReadState();Refresh();}});
    connect(m_childCount,QOverload<int>::of(&QSpinBox::valueChanged),this,[this](){if(!m_building){ReadState();Refresh();}});
    connect(m_rentTier,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){if(!m_building){ReadState();Refresh();}});
    auto footer=new QFrame(this);footer->setGeometry(0,643,838,81);footer->setStyleSheet(QStringLiteral("background:#ffffff;border-top:1px solid #eb2d4b;"));
    auto summary=Text(QStringLiteral("最终结果(按年扣除的会平均到月份中)"),footer,405,2,280,26,"#08146f");
    summary->setStyleSheet(QStringLiteral("color:#08146f;font-size:14px;font-weight:bold;background:transparent;"));
    m_total=Text(QString(),footer,681,3,89,23,"#133560");m_total->setObjectName("deductionMonthlyTotal");
    m_total->setStyleSheet(QStringLiteral("background:#e0ffff;border:1px solid #b5c9c9;color:#133560;font-size:14px;font-weight:bold;padding-left:5px;"));
    Text(QStringLiteral("元/月"),footer,781,2,54,24,"#08146f");
    auto confirm=new QPushButton(QStringLiteral("确定"),footer);confirm->setObjectName("deductionConfirm");
    confirm->setGeometry(239,38,141,33);confirm->setStyleSheet(QStringLiteral("background:#1c9af0;color:white;border:0;border-radius:4px;font-size:14px;"));
    auto cancel=new QPushButton(QStringLiteral("取消"),footer);cancel->setObjectName("deductionCancel");
    cancel->setGeometry(448,38,141,33);cancel->setStyleSheet(QStringLiteral("background:#e7001a;color:white;border:0;border-radius:4px;font-size:14px;"));
    m_status=Text(QString(),footer,9,0,389,32,"#c03227");m_status->setObjectName("deductionStatus");m_status->setWordWrap(true);
    connect(cancel,&QPushButton::clicked,this,&QDialog::reject);
    connect(confirm,&QPushButton::clicked,this,[this](){
        ReadState();const DeductionResult result=DeductionItems::Calculate(m_rules,m_state);
        if(!result.ok){m_status->setText(result.error);return;}
        const DeductionRules current=DeductionItems::Load();
        if(!current.IsValid() || current.sourceFingerprint!=m_rules.sourceFingerprint) {
            m_status->setText(QStringLiteral("扣除项规则已变化，请关闭窗口后重新打开复核。"));return;
        }
        if(QMessageBox::question(this,QStringLiteral("扣除资格复核"),
            QStringLiteral("请核对家庭与住房条件、医疗票据，以及年金和商业保险的产品资格、适用地区和工资比例。当前面板只有金额，无法自动判断这些条件。确认已核对并用于本次年度测算？"),
            QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;
        m_selection.confirmed=true;m_selection.rules=m_rules;
        m_selection.eligibilityReviewed=true;
        m_selection.state=m_state;m_selection.result=result;accept();
    });
    for(const char* id:ids) {
        const QJsonObject group=m_state.value(QLatin1String(id)).toObject();
        const QString prefix=QLatin1String(id)+".";
        for(auto it=group.begin();it!=group.end();++it)
            if(m_checks.contains(prefix+it.key()))m_checks[prefix+it.key()]->setChecked(it.value().toBool());
    }
    m_babyCount->setValue(m_state.value("baby").toObject().value("count").toInt(1));
    m_childCount->setValue(m_state.value("child").toObject().value("count").toInt(1));
    m_rentTier->setCurrentIndex(m_rentTier->findData(m_state.value("housing_rent").toObject().value("tier").toInt(1500)));
    for(const QString& name:{QStringLiteral("elderly.amount"),QStringLiteral("medical.annual_amount"),
            QStringLiteral("supplements.annuity_amount"),QStringLiteral("supplements.deferred_annuity_amount"),
            QStringLiteral("supplements.health_insurance_amount")}) {
        const QStringList parts=name.split('.');const QJsonValue value=m_state.value(parts[0]).toObject().value(parts[1]);
        m_amounts[name]->setText(value.isNull()?QString():value.isString()?value.toString():Money(value.toDouble()));
    }
    m_building=false;
    ReadState();
}

void DeductionItemsDialog::ReadState()
{
    for(const char* id:ids) {
        const QString prefix=QLatin1String(id)+".";
        QJsonObject group=m_state.value(QLatin1String(id)).toObject();
        for(auto it=group.begin();it!=group.end();++it)
            if(m_checks.contains(prefix+it.key()))group[it.key()]=m_checks[prefix+it.key()]->isChecked();
        m_state[QLatin1String(id)]=group;
    }
    QJsonObject baby=m_state.value("baby").toObject();baby["count"]=m_babyCount->value();m_state["baby"]=baby;
    QJsonObject child=m_state.value("child").toObject();child["count"]=m_childCount->value();m_state["child"]=child;
    QJsonObject rent=m_state.value("housing_rent").toObject();rent["tier"]=m_rentTier->currentData().toInt();m_state["housing_rent"]=rent;
    for(const QString& name:{QStringLiteral("elderly.amount"),QStringLiteral("medical.annual_amount"),
            QStringLiteral("supplements.annuity_amount"),QStringLiteral("supplements.deferred_annuity_amount"),
            QStringLiteral("supplements.health_insurance_amount")}) {
        const QStringList parts=name.split('.');QJsonObject group=m_state.value(parts[0]).toObject();
        if(name=="elderly.amount" && m_checks["elderly.only_child"]->isChecked())continue;
        const QString value=m_amounts[name]->text().trimmed();
        if(name=="medical.annual_amount" && value.isEmpty())group[parts[1]]=QJsonValue::Null;
        else group[parts[1]]=value;
        m_state[parts[0]]=group;
    }
}

void DeductionItemsDialog::SetGroupEnabled(const QString& id,bool enabled)
{
    QWidget* row=m_rows.value(id);
    if(!row)return;
    for(QWidget* widget:row->findChildren<QWidget*>(QString(),Qt::FindDirectChildrenOnly))
        if(widget!=m_checks.value(id+".selected") && qobject_cast<QLabel*>(widget)==nullptr)widget->setEnabled(enabled);
}
void DeductionItemsDialog::Refresh()
{
    if(!m_rules.IsValid())return;
    const DeductionResult result=DeductionItems::Calculate(m_rules,m_state);
    if(result.ok) {
        m_total->setText(QString::number(result.previewMonthlyCents/100.0,'f',2));
        for(const auto& pair:QList<QPair<QString,QString>>{{"baby_display","baby"},{"child_display","child"},
                {"loan_display","loan"},{"degree_display","degree"},{"certificate_display","certificate"}})
            m_amounts[pair.first]->setText(Money(result.display.value(pair.second).toDouble()));
        if(m_checks["elderly.only_child"]->isChecked())m_amounts["elderly.amount"]->setText(Money(result.display.value("elderly").toDouble()));
        if(m_status->text()==result.error)m_status->clear();
    } else {m_total->setText(QStringLiteral("—"));m_status->setText(result.error);}
    for(const char* id:ids)SetGroupEnabled(QLatin1String(id),m_checks[QLatin1String(id)+".selected"]->isChecked());
    const bool elderEditable=m_checks["elderly.selected"]->isChecked() && !m_checks["elderly.only_child"]->isChecked();
    m_amounts["elderly.amount"]->setReadOnly(!elderEditable);
    m_amounts["elderly.amount"]->setStyleSheet(elderEditable?
        QStringLiteral("QLineEdit{background:white;border:1px solid #bcbcbc;color:#24313e;}"):
        QStringLiteral("QLineEdit{background:#fffde0;border:1px solid #c9c9ba;color:#24313e;}"));
    m_amounts["degree_display"]->setEnabled(m_checks["education.selected"]->isChecked() && m_checks["education.degree"]->isChecked());
    m_amounts["certificate_display"]->setEnabled(m_checks["education.selected"]->isChecked() && m_checks["education.certificate"]->isChecked());
    for(const auto& pair:QList<QPair<QString,QString>>{{"supplements.annuity_amount","supplements.annuity"},
            {"supplements.deferred_annuity_amount","supplements.deferred_annuity"},
            {"supplements.health_insurance_amount","supplements.health_insurance"}})
        m_amounts[pair.first]->setEnabled(m_checks["supplements.selected"]->isChecked() && m_checks[pair.second]->isChecked());
}
