#include "deductionitems.h"
#include "contentcatalog.h"
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDate>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <cmath>

namespace {
qint64 Money(const QJsonValue& value, qint64 maximumCents, bool blank, bool* ok)
{
    if(blank && value.isNull())return 0;
    bool numberOk=false;
    const double amount=value.isString()?value.toString().toDouble(&numberOk):value.toDouble();
    if(!value.isString())numberOk=value.isDouble();
    const double cents=amount*100;
    if(!numberOk || !std::isfinite(amount) || cents<0 || cents>maximumCents ||
       std::abs(cents-std::round(cents))>0.000001) { *ok=false; return 0; }
    return qRound64(cents);
}
bool Flag(const QJsonObject& object,const char* name,bool* ok)
{
    const QJsonValue value=object.value(QLatin1String(name));
    if(!value.isBool())*ok=false;
    return value.toBool();
}
bool Keys(const QJsonObject& object,const QStringList& names)
{
    if(object.size()!=names.size())return false;
    for(const QString& name:names)if(!object.contains(name))return false;
    return true;
}
qint64 Param(const QJsonObject& parameters,const char* key)
{
    return qRound64(parameters.value(QLatin1String(key)).toDouble()*100);
}
}

bool DeductionRules::IsValid() const
{
    if(year!=ContentCatalog::Current().selectedOn.year() || version<1 || sourceFingerprint.isEmpty())return false;
    const char* keys[]={"baby_monthly","child_monthly","loan_monthly","elderly_only_monthly","elderly_other_max_monthly",
        "education_monthly","certificate_annual","medical_annual_max","medical_self_pay_threshold",
        "annuity_wage_percent","deferred_wage_percent","deferred_monthly_max","health_monthly_max"};
    for(const char* key:keys)if(!parameters.value(QLatin1String(key)).isDouble() ||
        !std::isfinite(parameters.value(QLatin1String(key)).toDouble()) ||
        parameters.value(QLatin1String(key)).toDouble()<=0 ||
        parameters.value(QLatin1String(key)).toDouble()>1000000)return false;
    if(rentTiers.size()!=3 || rentTiers[0]<=rentTiers[1] || rentTiers[1]<=rentTiers[2])return false;
    for(int tier:rentTiers)if(tier<=0 || tier>1000000)return false;
    const char* items[]={"baby","child","housing_loan","housing_rent","elderly","education","medical","supplements"};
    for(const char* item:items) {
        const QJsonObject source=sourceByItem.value(QLatin1String(item)).toObject();
        if(source.value("url").toString().isEmpty() || source.value("effective_from").toString().isEmpty())return false;
    }
    return true;
}

qint64 DeductionResult::AnnualCents(int months) const
{
    return (monthlySpecialCents+monthlyOtherCents)*months+annualCertificateCents+annualMedicalCents;
}
qint64 DeductionResult::WithholdingCents(int months) const
{
    return (monthlySpecialCents+monthlyOtherCents)*months+annualCertificateCents;
}

QString DeductionItems::DataPath()
{
    const QByteArray override=qgetenv("SYY_DEDUCTION_RULES_DATA");
    return ContentCatalog::Path("deduction-items",override.isEmpty()?QCoreApplication::applicationDirPath()+QStringLiteral("/deduction-items/rules.json"):QString::fromLocal8Bit(override));
}

DeductionRules DeductionItems::Load(QString* error)
{
    QFile file(DataPath());DeductionRules rules;
    if(!file.open(QIODevice::ReadOnly)) {if(error)*error=QStringLiteral("无法读取扣除项规则：")+file.fileName();return rules;}
    QJsonParseError parse;
    const QJsonDocument document=QJsonDocument::fromJson(file.readAll(),&parse);
    if(parse.error!=QJsonParseError::NoError || !document.isObject()) {
        if(error)*error=QStringLiteral("扣除项规则文件格式无效。");return rules;
    }
    const QJsonObject object=document.object();
    rules.year=object.value("year").toInt();rules.version=object.value("version").toInt();
    rules.parameters=object.value("parameters").toObject();
    rules.sourceByItem=object.value("source_by_item").toObject();
    const QJsonArray tiers=object.value("rent_tiers").toArray();
    for(const QJsonValue& tier:tiers) {
        if(!tier.isDouble() || tier.toDouble()!=tier.toInt()) {if(error)*error=QStringLiteral("住房租金档位无效。");return DeductionRules();}
        rules.rentTiers<<tier.toInt();
    }
    rules.sourceFingerprint=QString::fromLatin1(QCryptographicHash::hash(
        QJsonDocument(object).toJson(QJsonDocument::Compact),QCryptographicHash::Sha256).toHex());
    if(!rules.IsValid()) {if(error)*error=QStringLiteral("扣除项规则缺少版本或参数。");return DeductionRules();}
    return rules;
}

QJsonObject DeductionItems::DefaultState()
{
    const DeductionRules rules=Load();
    const int rent=rules.rentTiers.isEmpty()?1500:rules.rentTiers.first();
    return QJsonObject{
        {"baby",QJsonObject{{"selected",true},{"count",1},{"shared",false}}},
        {"child",QJsonObject{{"selected",true},{"count",1},{"shared",false}}},
        {"housing_loan",QJsonObject{{"selected",false},{"shared",false}}},
        {"housing_rent",QJsonObject{{"selected",true},{"tier",rent}}},
        {"elderly",QJsonObject{{"selected",true},{"only_child",true},{"amount",0}}},
        {"education",QJsonObject{{"selected",true},{"degree",true},{"certificate",true}}},
        {"medical",QJsonObject{{"selected",true},{"annual_amount",QJsonValue::Null}}},
        {"supplements",QJsonObject{{"selected",true},{"annuity",true},{"annuity_amount",500},
            {"deferred_annuity",true},{"deferred_annuity_amount",600},
            {"health_insurance",true},{"health_insurance_amount",200}}}
    };
}

DeductionResult DeductionItems::Calculate(const DeductionRules& rules,const QJsonObject& state)
{
    DeductionResult r;
    if(!rules.IsValid() || !Keys(state,{"baby","child","housing_loan","housing_rent","elderly","education","medical","supplements"})) {
        r.error=QStringLiteral("扣除项规则或项目不完整。");return r;
    }
    const QJsonObject baby=state.value("baby").toObject(),child=state.value("child").toObject(),
        loan=state.value("housing_loan").toObject(),rent=state.value("housing_rent").toObject(),
        elderly=state.value("elderly").toObject(),education=state.value("education").toObject(),
        medical=state.value("medical").toObject(),supplements=state.value("supplements").toObject();
    if(!Keys(baby,{"selected","count","shared"}) || !Keys(child,{"selected","count","shared"}) ||
       !Keys(loan,{"selected","shared"}) || !Keys(rent,{"selected","tier"}) ||
       !Keys(elderly,{"selected","only_child","amount"}) ||
       !Keys(education,{"selected","degree","certificate"}) ||
       !Keys(medical,{"selected","annual_amount"}) ||
       !Keys(supplements,{"selected","annuity","annuity_amount","deferred_annuity",
           "deferred_annuity_amount","health_insurance","health_insurance_amount"})) {
        r.error=QStringLiteral("扣除项字段不完整。");return r;
    }
    bool ok=true;
    const bool babyOn=Flag(baby,"selected",&ok),childOn=Flag(child,"selected",&ok),
        loanOn=Flag(loan,"selected",&ok),rentOn=Flag(rent,"selected",&ok),
        elderOn=Flag(elderly,"selected",&ok),educationOn=Flag(education,"selected",&ok),
        medicalOn=Flag(medical,"selected",&ok),otherOn=Flag(supplements,"selected",&ok);
    const bool babyShared=Flag(baby,"shared",&ok),childShared=Flag(child,"shared",&ok),
        loanShared=Flag(loan,"shared",&ok),onlyChild=Flag(elderly,"only_child",&ok),
        degree=Flag(education,"degree",&ok),certificate=Flag(education,"certificate",&ok),
        annuityOn=Flag(supplements,"annuity",&ok),deferredOn=Flag(supplements,"deferred_annuity",&ok),
        healthOn=Flag(supplements,"health_insurance",&ok);
    const int babyCount=baby.value("count").toInt(-1),childCount=child.value("count").toInt(-1);
    if(!baby.value("count").isDouble() || !child.value("count").isDouble() ||
       babyCount<1 || babyCount>1000000 || childCount<1 || childCount>1000000 ||
       baby.value("count").toDouble()!=babyCount || child.value("count").toDouble()!=childCount)ok=false;
    const int tier=rent.value("tier").toInt(-1);
    if(!rent.value("tier").isDouble() || !rules.rentTiers.contains(tier) || loanOn && rentOn)ok=false;
    const qint64 elderMoney=Money(elderly.value("amount"),Param(rules.parameters,"elderly_other_max_monthly"),false,&ok);
    const qint64 medicalMoney=Money(medical.value("annual_amount"),Param(rules.parameters,"medical_annual_max"),true,&ok);
    const qint64 annuityMoney=Money(supplements.value("annuity_amount"),100000000,false,&ok);
    const qint64 deferredMoney=Money(supplements.value("deferred_annuity_amount"),Param(rules.parameters,"deferred_monthly_max"),false,&ok);
    const qint64 healthMoney=Money(supplements.value("health_insurance_amount"),Param(rules.parameters,"health_monthly_max"),false,&ok);
    if(!ok) {r.error=QStringLiteral("扣除项金额、数量或住房选项无效；请检查白色输入框及互斥选项。");return r;}
    const qint64 babyMoney=Param(rules.parameters,"baby_monthly")*babyCount/(babyShared?2:1);
    const qint64 childMoney=Param(rules.parameters,"child_monthly")*childCount/(childShared?2:1);
    const qint64 loanMoney=Param(rules.parameters,"loan_monthly")/(loanShared?2:1);
    const qint64 elderAmount=onlyChild?Param(rules.parameters,"elderly_only_monthly"):elderMoney;
    r.monthlySpecialCents=(babyOn?babyMoney:0)+(childOn?childMoney:0)+(loanOn?loanMoney:0)+
        (rentOn?tier*100:0)+(elderOn?elderAmount:0)+(educationOn && degree?Param(rules.parameters,"education_monthly"):0);
    r.monthlyOtherCents=otherOn?(annuityOn?annuityMoney:0)+(deferredOn?deferredMoney:0)+(healthOn?healthMoney:0):0;
    r.annualCertificateCents=educationOn && certificate?Param(rules.parameters,"certificate_annual"):0;
    r.annualMedicalCents=medicalOn?medicalMoney:0;
    r.previewMonthlyCents=qRound64(double(r.monthlySpecialCents+r.monthlyOtherCents)+
        double(r.annualCertificateCents+r.annualMedicalCents)/12.0);
    r.display={{"baby",double(babyMoney)/100},{"child",double(childMoney)/100},
        {"loan",double(loanMoney)/100},{"elderly",double(elderAmount)/100},
        {"degree",double(Param(rules.parameters,"education_monthly"))/100},
        {"certificate",double(Param(rules.parameters,"certificate_annual"))/100}};
    r.ok=true;return r;
}

bool DeductionItems::IsCurrent(const DeductionSnapshot& snapshot,QString* error)
{
    QString loadError;const DeductionRules current=Load(&loadError);
    const bool valid=snapshot.confirmed && current.IsValid() &&
        snapshot.rules.year==current.year && snapshot.rules.version==current.version &&
        snapshot.rules.sourceFingerprint==current.sourceFingerprint;
    if(!valid && error)*error=loadError.isEmpty()?QStringLiteral("扣除项规则已变化，请重新打开配置窗并确认。") : loadError;
    return valid;
}
