#pragma once
#include "contentcatalog.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDate>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSet>
#include <cmath>

struct MinimumWageRegion
{
    QString id, name;
    QList<double> tiers;
    double FirstTier() const { return tiers.value(0); }
};

struct MinimumWageSelection
{
    QString regionId, regionName, fingerprint, recordedOn;
    int version = 0;
    double yuan = 0;
};

// Reference parameters live beside the program, like the social configuration.
// Screenshot provenance is retained separately from a policy effective date.
class MinimumWageCatalog
{
public:
    QList<MinimumWageRegion> regions;
    QString recordedOn, sourceTitle, fingerprint;
    int version = 0;

    static QString DataPath()
    {
        const QByteArray path=qgetenv("SYY_MINIMUM_WAGE_DATA");
        return ContentCatalog::Path("minimum-wage",path.isEmpty()?QCoreApplication::applicationDirPath()+QStringLiteral("/minimum-wage/regions.json"):
            QFile::decodeName(path));
    }

    bool Load(QString* error=nullptr)
    {
        regions.clear();version=0;recordedOn.clear();fingerprint.clear();sourceTitle.clear();
        QFile file(DataPath());
        if(!file.open(QIODevice::ReadOnly))return Fail(error,QStringLiteral("最低工资资料无法读取，请检查参数文件。"));
        const QByteArray bytes=file.readAll();
        QJsonParseError parse;
        const auto document=QJsonDocument::fromJson(bytes,&parse);
        const auto root=document.object();
        const auto source=root.value("source").toObject();
        const QString date=source.value("recorded_on").toString();
        if(parse.error!=QJsonParseError::NoError || root.value("schema_version").toInt()!=1 ||
           root.value("version").toInt()<1 || !QDate::fromString(date,Qt::ISODate).isValid() ||
           source.value("title").toString().isEmpty() || !root.value("regions").isArray())
            return Fail(error,QStringLiteral("最低工资资料格式、版本或日期无效。"));
        QList<MinimumWageRegion> parsed;
        QSet<QString> ids;
        for(const auto value:root.value("regions").toArray()) {
            const auto row=value.toObject();MinimumWageRegion region;
            region.id=row.value("id").toString();region.name=row.value("name").toString();
            const auto tiers=row.value("tiers").toArray();
            if(region.id.isEmpty() || region.name.isEmpty() || ids.contains(region.id) || tiers.size()!=4)
                return Fail(error,QStringLiteral("最低工资地区或档次无效。"));
            bool ended=false;
            for(int i=0;i<4;++i) {
                const auto tier=tiers.at(i);
                if(tier.isNull() && i>0) {region.tiers<<0;ended=true;continue;}
                const double amount=tier.toDouble(-1);
                if(ended || !tier.isDouble() || !std::isfinite(amount) || amount<=0 || amount>1000000 ||
                   std::abs(amount*100-std::round(amount*100))>0.000001)
                    return Fail(error,QStringLiteral("最低工资金额无效。"));
                region.tiers<<amount;
            }
            ids.insert(region.id);parsed<<region;
        }
        if(parsed.isEmpty())return Fail(error,QStringLiteral("没有可选择的最低工资地区。"));
        regions=parsed;version=root.value("version").toInt();recordedOn=date;
        sourceTitle=source.value("title").toString();
        fingerprint=QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex());
        return true;
    }

    MinimumWageSelection Select(int row) const
    {
        MinimumWageSelection result;
        if(row<0 || row>=regions.size())return result;
        const auto& region=regions.at(row);
        result.regionId=region.id;result.regionName=region.name;result.yuan=region.FirstTier();
        result.version=version;result.recordedOn=recordedOn;result.fingerprint=fingerprint;
        return result;
    }

    static bool IsCurrent(const MinimumWageSelection& selected,QString* error=nullptr)
    {
        MinimumWageCatalog current;
        if(!current.Load(error))return false;
        for(const auto& region:current.regions)if(region.id==selected.regionId) {
            if(selected.version==current.version && selected.fingerprint==current.fingerprint &&
               selected.yuan==region.FirstTier())return true;
            return Fail(error,QStringLiteral("最低工资资料已更新，请重新选择地区并确认。"));
        }
        return Fail(error,QStringLiteral("请选择最低工资地区，并在弹窗中确认。"));
    }
private:
    static bool Fail(QString* error,const QString& message) {if(error)*error=message;return false;}
};
