#pragma once
#include "socialcontribution.h"
#include "contentcatalog.h"
#include <QJsonObject>
#include <QDate>
#include <QUrl>
#include <cmath>

namespace SocialPolicyProvenance {
inline bool Money(const QJsonValue& value,double maximum,double* out){
    if(!value.isDouble())return false;const double amount=value.toDouble();
    if(!std::isfinite(amount)||amount<0||amount>maximum||std::abs(amount*100-std::round(amount*100))>0.000001)return false;
    *out=amount;return true;
}
inline bool Source(const QJsonObject& source,bool* current,QString* description){
    for(const auto& key:{"title","url","authority","published_on","effective_from","scope","checked_on"})
        if(!source.value(key).isString()||source.value(key).toString().trimmed().isEmpty())return false;
    const QUrl url(source.value("url").toString());
    if(!url.isValid()||url.scheme()!="https"||url.host().isEmpty()||!url.userInfo().isEmpty())return false;
    const auto date=[&](const char* key){const QString value=source.value(key).toString();const QDate parsed=QDate::fromString(value,Qt::ISODate);return parsed.toString(Qt::ISODate)==value?parsed:QDate();};
    const QDate published=date("published_on"),start=date("effective_from"),checked=date("checked_on"),end=date("effective_to"),today=ContentCatalog::Current().selectedOn;
    if(!published.isValid()||!start.isValid()||!checked.isValid()||published>checked||checked>today||(!source.value("effective_to").toString().isEmpty()&&!end.isValid())||(end.isValid()&&end<start))return false;
    *current=start<=today&&(!end.isValid()||today<=end);
    *description=QStringLiteral("%1\n发布机关：%2；发布：%3；复核：%4\n来源：%5\n范围：%6；生效：%7 至 %8%9")
        .arg(source.value("title").toString(),source.value("authority").toString(),published.toString(Qt::ISODate),checked.toString(Qt::ISODate),url.toString(),source.value("scope").toString(),start.toString(Qt::ISODate),end.isValid()?end.toString(Qt::ISODate):QStringLiteral("未注明截止"),*current?QString():QStringLiteral("（当前不在适用期，须另行填写实际值）"));
    return true;
}
inline bool Apply(const QJsonObject& object,SocialContributionRules* rules){
    const auto components=object.value("components").toObject();if(components.size()!=16)return false;
    QStringList descriptions;
    for(int i=0;i<16;++i){
        const bool base=i<2;const int rate=(i-2)/2,side=(i-2)%2;
        const QString key=base?(i==0?"social_base":"housing_base"):SocialContribution::ItemKey(rate)+(side==0?"_employee":"_employer");
        if(!components.value(key).isObject())return false;
        const auto item=components.value(key).toObject();const QString state=item.value("state").toString();
        if(state!="pending"&&state!="verified"&&(!(!base&&state=="not_applicable")))return false;
        bool known=false;QString source;
        double low=0,high=0,percent=0;
        if(state=="pending"){
            if((base&&(!item.value("min").isNull()||!item.value("max").isNull()))||(!base&&!item.value("percent").isNull()))return false;
            source=QStringLiteral("待核验，未提供官方参考值；请按实际缴费填写。");
        }else{
            if(!Source(item.value("source").toObject(),&known,&source))return false;
            if(base){if(!Money(item.value("min"),1000000,&low)||!Money(item.value("max"),1000000,&high)||low>high)return false;}
            else if(state=="verified"){
                // Fixed additions, combined levies and other rounding modes require
                // an engine/adapter upgrade before they may be published.
                if(item.value("model").toString()!="percentage"||item.value("rounding").toString()!="half_up_cent"||!Money(item.value("percent"),100,&percent))return false;
            }else if(!item.value("percent").isNull())return false;
        }
        if(base){
            if(i==0){rules->socialReferenceKnown=known;rules->socialMin=low;rules->socialMax=high;}
            else{rules->housingReferenceKnown=known;rules->housingMin=low;rules->housingMax=high;}
        }else{
            auto& value=rules->rates[rate];
            if(side==0){value.employeeKnown=known;value.employeeApplicable=state=="verified";value.employee=percent;}
            else{value.employerKnown=known;value.employerApplicable=state=="verified";value.employer=percent;}
        }
        const QString label=base?(i==0?QStringLiteral("社保基数"):QStringLiteral("公积金基数")):SocialContribution::ItemName(rate)+(side==0?QStringLiteral("·个人"):QStringLiteral("·单位"));
        descriptions<<label+"："+source;
    }
    rules->sourceDescription=QStringLiteral("地区：%1\n适用范围：%2\n参考值，请按实际缴费情况修改；不能推定全省统一。\n\n%3\n\n各项目按所列期间使用，跨期或全年分段测算尚须另行核对。")
        .arg(rules->regionName,object.value("scope").toString(),descriptions.join("\n\n"));
    return rules->IsValid();
}
}
