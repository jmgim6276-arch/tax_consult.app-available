#include "socialcontribution.h"
#include "socialpolicyprovenance.h"
#include "contentcatalog.h"
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDate>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSet>
#include <QtGlobal>
#include <cmath>

namespace {
const char* keys[] = {"pension", "medical", "unemployment", "injury", "maternity", "housing", "supplementary_housing"};
const char* names[] = {"养老保险", "医疗保险", "失业保险", "工伤保险", "生育保险", "基本住房公积金", "补充住房公积金"};

bool Number(const QJsonValue& value, double maximum, double* output)
{
    if(!value.isDouble() || !std::isfinite(value.toDouble()) || value.toDouble()<0 || value.toDouble()>maximum)return false;
    *output=value.toDouble();return true;
}

bool ParseRegion(const QJsonObject& object, SocialContributionRules* region, int schema)
{
    region->regionId=object.value("id").toString();
    region->regionName=object.value("name").toString();
    region->reviewStatus=object.value("review_status").toString();
    region->effectiveFrom=object.value("effective_from").toString();
    region->effectiveTo=object.value("effective_to").toString();
    if((!region->effectiveFrom.isEmpty() && !QDate::fromString(region->effectiveFrom,Qt::ISODate).isValid()) ||
       (!region->effectiveTo.isEmpty() && !QDate::fromString(region->effectiveTo,Qt::ISODate).isValid()) ||
       (!region->effectiveFrom.isEmpty() && !region->effectiveTo.isEmpty() && region->effectiveFrom>region->effectiveTo))return false;
    region->version=object.value("version").toInt(1);
    if(schema==2 && (!object.value("version").isDouble() || object.value("version").toDouble()!=region->version))return false;
    if(schema==2){
        if(object.value("scope").toString().trimmed().isEmpty()||!SocialPolicyProvenance::Apply(object,region))return false;
        region->sourceFingerprint=QString::fromLatin1(QCryptographicHash::hash(QJsonDocument(object).toJson(QJsonDocument::Compact),QCryptographicHash::Sha256).toHex());
        return true;
    }
    const QJsonObject bases=object.value("bases").toObject();
    const QJsonObject social=bases.value("social").toObject();
    const QJsonObject housing=bases.value("housing").toObject();
    if(!Number(social.value("min"),1000000,&region->socialMin) ||
       !Number(social.value("max"),1000000,&region->socialMax) ||
       !Number(housing.value("min"),1000000,&region->housingMin) ||
       !Number(housing.value("max"),1000000,&region->housingMax))return false;
    for(double amount:{region->socialMin,region->socialMax,region->housingMin,region->housingMax})
        if(std::abs(amount*100-std::round(amount*100))>0.000001)return false;
    const QJsonObject rates=object.value("rates_percent").toObject();
    for(int i=0;i<7;++i) {
        const QJsonObject sides=rates.value(keys[i]).toObject();
        if(!sides.contains("employee") || !sides.contains("employer"))return false;
        region->rates[i].employeeApplicable=!sides.value("employee").isNull();
        region->rates[i].employerApplicable=!sides.value("employer").isNull();
        if((region->rates[i].employeeApplicable && !Number(sides.value("employee"),100,&region->rates[i].employee)) ||
           (region->rates[i].employerApplicable && !Number(sides.value("employer"),100,&region->rates[i].employer)))return false;
    }
    // Historical recordings remain evidence, never current policy defaults.
    if(region->reviewStatus!=QStringLiteral("已复核")) {
        region->socialReferenceKnown=false;region->housingReferenceKnown=false;
        for(auto& rate:region->rates)rate.employeeKnown=rate.employerKnown=false;
    }
    region->sourceDescription=QStringLiteral("地区：%1\n复核状态：%2\n适用范围：%3\n来源：%4\n生效：%5 至 %6\n历史或跨适用期测算须另行核对；未提供全年分段计算。")
        .arg(region->regionName).arg(region->reviewStatus)
        .arg(object.value("scope").toString(QStringLiteral("待核实，不能推定全省统一")))
        .arg(object.value("source_title").toString(QStringLiteral("录屏转录，非已核验官方政策")))
        .arg(region->effectiveFrom.isEmpty()?QStringLiteral("待核实"):region->effectiveFrom)
        .arg(region->effectiveTo.isEmpty()?QStringLiteral("待核实"):region->effectiveTo);
    const auto reviewedBases=object.value("policy_reference").toObject();
    for(const auto& name:{"social","housing"}) {
        if(!reviewedBases.contains(name))continue;
        const auto reference=reviewedBases.value(name).toObject();
        const auto url=QUrl(reference.value("url").toString());
        const auto checked=QDate::fromString(reference.value("checkedOn").toString(),Qt::ISODate);
        const int year=reference.value("baseYear").toInt();
        const auto scope=reference.value("scope").toString();
        if(!checked.isValid() || checked.year()!=year || scope.isEmpty() || url.scheme()!="https" ||
                !url.host().endsWith(".gov.cn") || !url.userInfo().isEmpty())return false;
        const auto date=ContentCatalog::Current().selectedOn;
        const bool current=date>=checked && date.year()==year;
        const bool isSocial=QLatin1String(name)==QLatin1String("social");
        if(isSocial)region->socialReferenceKnown=current;
        else region->housingReferenceKnown=current;
        region->sourceDescription+=QStringLiteral("\n%1 · %2年 · %3\n%4")
            .arg(isSocial?QStringLiteral("社保参考上下限"):QStringLiteral("公积金参考上下限"))
            .arg(year).arg(scope,url.toString());
    }
    region->sourceFingerprint=QString::fromLatin1(QCryptographicHash::hash(
        QJsonDocument(object).toJson(QJsonDocument::Compact),QCryptographicHash::Sha256).toHex());
    return region->IsValid();
}

bool MoneyValue(double value)
{
    return std::isfinite(value) && value>=0 && value<=1000000 &&
        std::abs(value*100-std::round(value*100))<=0.000001;
}

bool ApplyPlanningDefaults(const QJsonObject& object, SocialContributionRules* region)
{
    if(!object.contains("planning_defaults"))return true;
    const auto defaults=object.value("planning_defaults").toObject();
    double social=0,housing=0;
    if(defaults.value("kind").toString()!="user_confirmed_reference_20261117" ||
       defaults.value("rates_basis").toString()!="restore_0.4.8.1112" ||
       !Number(defaults.value("social_base"),1000000,&social) || !MoneyValue(social) ||
       !Number(defaults.value("housing_base"),1000000,&housing) || !MoneyValue(housing))return false;
    region->useActualBases=true;region->hasPlanningDefaults=true;
    region->actualSocialBase=social;region->actualHousingBase=housing;
    for(auto& rate:region->rates)rate.employeeKnown=rate.employerKnown=true;
    region->sourceDescription+=QStringLiteral("\n\n测算默认值（用户确认，非全险种法定标准）：社保 %1、公积金 %2 元/月。\n比例按原版保留，可手动调整。\n%3\n%4")
        .arg(social).arg(housing).arg(defaults.value("origin").toString()).arg(defaults.value("details").toString());
    region->sourceFingerprint=QString::fromLatin1(QCryptographicHash::hash(
        (region->sourceFingerprint+QString::fromUtf8(QJsonDocument(defaults).toJson(QJsonDocument::Compact))).toUtf8(),QCryptographicHash::Sha256).toHex());
    return region->IsValid();
}

qint64 Cents(double yuan) { return qRound64(yuan*100); }
qint64 Amount(qint64 baseCents, double percent)
{
    const qint64 basisPoints=qRound64(percent*100);
    return (baseCents*basisPoints+5000)/10000;
}
}

bool SocialContributionRules::IsValid() const
{
    if(regionId.isEmpty() || regionName.isEmpty() || version<1 ||
       socialMin<0 || housingMin<0 || socialMin>socialMax || housingMin>housingMax ||
       (reviewStatus!=QStringLiteral("待核实适用期") && reviewStatus!=QStringLiteral("已复核") && reviewStatus!=QStringLiteral("已停用")))return false;
    for(double value:{socialMin,socialMax,housingMin,housingMax})
        if(!MoneyValue(value))return false;
    if(useActualBases && (!MoneyValue(actualSocialBase) || !MoneyValue(actualHousingBase)))return false;
    for(const SocialContributionRate& rate:rates) {
        if((rate.employeeApplicable && (!std::isfinite(rate.employee) || rate.employee<0 || rate.employee>100 ||
            std::abs(rate.employee*100-std::round(rate.employee*100))>0.000001)) ||
           (rate.employerApplicable && (!std::isfinite(rate.employer) || rate.employer<0 || rate.employer>100 ||
            std::abs(rate.employer*100-std::round(rate.employer*100))>0.000001)))return false;
    }
    return true;
}

bool SocialContributionRules::ReadyToCalculate() const
{
    if(!IsValid() || (!useActualBases && (!socialReferenceKnown || !housingReferenceKnown)))return false;
    for(const auto& rate:rates)if(!rate.employeeKnown || !rate.employerKnown)return false;
    return true;
}

QString SocialContribution::DataPath()
{
    const QByteArray override=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
    return ContentCatalog::Path("social-contribution",override.isEmpty()?QCoreApplication::applicationDirPath()+QStringLiteral("/social-contribution/regions.json"):QFile::decodeName(override));
}

bool SocialContribution::Load(QList<SocialContributionRules>* regions, QString* error)
{
    regions->clear();
    QFile file(DataPath());
    if(!file.open(QIODevice::ReadOnly)) {
        if(error)*error=QStringLiteral("地区参数文件无法读取：%1").arg(file.fileName());
        return false;
    }
    QJsonParseError parse;
    const QJsonDocument document=QJsonDocument::fromJson(file.readAll(),&parse);
    const QJsonObject root=document.object();
    if(parse.error!=QJsonParseError::NoError || root.value("schema_version").toDouble()!=root.value("schema_version").toInt() || (root.value("schema_version").toInt()!=1 && root.value("schema_version").toInt()!=2) || !root.value("regions").isArray()) {
        if(error)*error=QStringLiteral("地区参数文件格式或版本无效。");return false;
    }
    QSet<QString> ids,names;
    // Keep the user's shipped planning defaults when an older policy payload
    // is selected. The catalog still decides availability/withdrawal first.
    QMap<QString,QJsonObject> planning;
    const QString bundled=QCoreApplication::applicationDirPath()+QStringLiteral("/social-contribution/regions.json");
    if(qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA").isEmpty() && file.fileName()!=bundled) {
        QFile defaultsFile(bundled);
        if(defaultsFile.open(QIODevice::ReadOnly)) {
            const auto defaultsRoot=QJsonDocument::fromJson(defaultsFile.readAll()).object();
            for(const auto& item:defaultsRoot.value("regions").toArray()) {
                const auto object=item.toObject();
                if(object.contains("planning_defaults"))planning.insert(object.value("id").toString(),object);
            }
        }
    }
    for(const QJsonValue& value:root.value("regions").toArray()) {
        SocialContributionRules region;
        if(!value.isObject() || !ParseRegion(value.toObject(),&region,root.value("schema_version").toInt()) ||
           !ApplyPlanningDefaults(value.toObject(),&region)) {
            if(error)*error=QStringLiteral("地区参数包含无效基数、比例、来源或版本；固定附加、合并征收及非分位四舍五入模型须先升级引擎。");return false;
        }
        if(ids.contains(region.regionId)||names.contains(region.regionName)){if(error)*error=QStringLiteral("地区标识或名称重复。");return false;}
        if(planning.contains(region.regionId) && region.reviewStatus!=QStringLiteral("已停用")) {
            const auto object=planning.value(region.regionId);SocialContributionRules defaults;
            if(!ParseRegion(object,&defaults,1) || !ApplyPlanningDefaults(object,&defaults)) {
                if(error)*error=QStringLiteral("本地测算默认值无效。");return false;
            }
            for(int i=0;i<7;++i)region.rates[i]=defaults.rates[i];
            region.sourceFingerprint+=defaults.sourceFingerprint;
            if(!ApplyPlanningDefaults(object,&region))return false;
        }
        ids.insert(region.regionId);names.insert(region.regionName);
        if(region.reviewStatus!=QStringLiteral("已停用"))regions->append(region);
    }
    if(regions->isEmpty()) {if(error)*error=QStringLiteral("没有可用的地区参数。");return false;}
    return true;
}

bool SocialContribution::IsCurrent(const SocialContributionRules& selected, QString* error)
{
    QList<SocialContributionRules> regions;
    if(!Load(&regions,error))return false;
    for(const SocialContributionRules& current:regions)if(current.regionId==selected.regionId) {
        if(current.version!=selected.version || current.sourceFingerprint!=selected.sourceFingerprint) {
            if(error)*error=QStringLiteral("地区参数已更新，请重新打开社保配置窗口并确认。");
            return false;
        }
        const QDate today=ContentCatalog::Current().selectedOn;
        if((!current.effectiveFrom.isEmpty() && QDate::fromString(current.effectiveFrom,Qt::ISODate)>today) ||
           (!current.effectiveTo.isEmpty() && QDate::fromString(current.effectiveTo,Qt::ISODate)<today)) {
            if(error)*error=QStringLiteral("当前地区参数不在适用期内。");return false;
        }
        if(!selected.ReadyToCalculate()) {if(error)*error=QStringLiteral("请补齐实际基数及每项缴纳比例，或明确选择不适用。");return false;}
        return true;
    }
    if(error)*error=QStringLiteral("所选地区已停用或移除，请重新选择。");
    return false;
}

SocialContributionResult SocialContribution::Calculate(const SocialContributionRules& rules, double monthlySalaryYuan)
{
    SocialContributionResult result;
    if(!rules.ReadyToCalculate())return result;
    if(rules.useActualBases) {
        result.socialBaseCents=Cents(rules.actualSocialBase);
        result.housingBaseCents=Cents(rules.actualHousingBase);
    } else {
        if(!std::isfinite(monthlySalaryYuan))return result;
        // Clamp in yuan before integer conversion: salaries may exceed the reference limits.
        result.socialBaseCents=Cents(qBound(rules.socialMin,monthlySalaryYuan,rules.socialMax));
        result.housingBaseCents=Cents(qBound(rules.housingMin,monthlySalaryYuan,rules.housingMax));
    }
    result.valid=true;
    for(int i=0;i<7;++i) {
        const qint64 base=i<5?result.socialBaseCents:result.housingBaseCents;
        if(rules.rates[i].employeeApplicable) {
            result.employee[i]=Amount(base,rules.rates[i].employee);
            if(i<5)result.employeeSocial+=result.employee[i];
            else result.employeeHousing+=result.employee[i];
        }
        if(rules.rates[i].employerApplicable) {
            result.employer[i]=Amount(base,rules.rates[i].employer);
            result.employerTotal+=result.employer[i];
        }
    }
    return result;
}

QString SocialContribution::ItemKey(int index) {return QString::fromLatin1(keys[index]);}
QString SocialContribution::ItemName(int index) {return QString::fromUtf8(names[index]);}
