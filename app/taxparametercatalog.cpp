#include "taxparametercatalog.h"
#include "contentcatalog.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QUrl>
#include <cmath>

bool TaxParameterCatalog::Load(const QString& path)
{
    m_versions.clear();m_error.clear();
    auto fail=[&]() { m_versions.clear();m_error=QStringLiteral("参数目录无效，不能提供查询值；请核查官方文件并手工填写。");return false; };
    QFile file(path==":/smart-tax/parameters.json"?ContentCatalog::Path("tax-parameters",path):path);if(!file.open(QIODevice::ReadOnly))return fail();
    QJsonParseError error;const auto document=QJsonDocument::fromJson(file.readAll(),&error);
    const auto root=document.object();
    if(error.error!=QJsonParseError::NoError || root["schemaVersion"].toInt()!=1)return fail();
    const auto sources=root["sources"].toObject();
    for(const auto& item:root["versions"].toArray()) {
        const auto object=item.toObject();const auto source=sources[object["source"].toString()].toObject();
        TaxParameterVersion version;version.id=object["id"].toString();version.label=object["label"].toString();
        version.region=object["region"].toString();version.unit=object["unit"].toString();version.conditions=object["conditions"].toString();
        version.sourceTitle=source["title"].toString();version.sourceUrl=source["url"].toString();
        version.effectiveFrom=QDate::fromString(object["effectiveFrom"].toString(),Qt::ISODate);
        version.effectiveTo=QDate::fromString(object["effectiveTo"].toString(),Qt::ISODate);
        version.coveredThrough=QDate::fromString(object["coveredThrough"].toString(),Qt::ISODate);
        version.checkedOn=QDate::fromString(object["checkedOn"].toString(),Qt::ISODate);
        version.value=object["value"].toDouble();const QUrl url(version.sourceUrl);
        if(version.id.isEmpty() || version.label.isEmpty() || version.region.isEmpty() || version.unit.isEmpty()
            || version.conditions.isEmpty() || version.sourceTitle.isEmpty() || !url.isValid() || url.scheme()!="https"
            || !url.host().endsWith(".gov.cn") || !object["value"].isDouble() || !std::isfinite(version.value) || version.value<0
            || !version.effectiveFrom.isValid() || !version.coveredThrough.isValid() || !version.checkedOn.isValid()
            || version.coveredThrough<version.effectiveFrom || version.coveredThrough>version.checkedOn
            || (!object["effectiveTo"].toString().isEmpty() && !version.effectiveTo.isValid())
            || (version.effectiveTo.isValid() && (version.effectiveTo<version.effectiveFrom || version.coveredThrough>version.effectiveTo)))return fail();
        for(const auto& previous:m_versions)if(previous.id==version.id && previous.region==version.region
            && previous.effectiveFrom<=version.coveredThrough && version.effectiveFrom<=previous.coveredThrough)return fail();
        m_versions<<version;
    }
    return !m_versions.isEmpty() || fail();
}

bool TaxParameterCatalog::Find(const QString& id,const QString& region,const QDate& date,TaxParameterVersion& output) const
{
    output=TaxParameterVersion();if(!date.isValid())return false;
    for(const auto& version:m_versions)if(version.id==id && version.region==region && date>=version.effectiveFrom && date<=version.coveredThrough) {
        output=version;return true;
    }
    return false;
}
