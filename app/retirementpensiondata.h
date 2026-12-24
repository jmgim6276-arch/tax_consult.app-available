#pragma once

#include "retirementregions.h"
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <cmath>

namespace RetirementUi {
struct BaseEntry {
    QString regionId,regionName,source,sourceUrl,sourceSha256,coverage;
    bool confirmCoverage=true;
    int year=0;qint64 cents=0;
};
struct BaseSnapshot {
    int version=-1;QString publishedAt,sha256;QMap<QString,BaseEntry> entries;QByteArray envelope;
};
inline QString BaseKey(const QString& name,int year) {return name+"/"+QString::number(year);}

class BaseCatalog {
public:
    static const int MaximumBytes=8*1024*1024;
    static QString InitialPath()
    {
        const auto override=qgetenv("SYY_PENSION_INITIAL_DATA");
        return override.isEmpty()?QCoreApplication::applicationDirPath()+"/pension-data/initial.json":QFile::decodeName(override);
    }
    static QString CachePath()
    {
        const auto override=qgetenv("SYY_PENSION_CACHE_FILE");if(!override.isEmpty())return QFile::decodeName(override);
        return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation)+"/retirement-pension/published.json";
    }
    static bool Parse(const QByteArray& bytes,BaseSnapshot* snapshot,QString* error)
    {
        const auto fail=[error](const QString& message){if(error)*error=message;return false;};
        if(bytes.isEmpty() || bytes.size()>MaximumBytes)return fail(QStringLiteral("地区数据文件大小无效。"));
        QJsonParseError parseError;const auto envelope=QJsonDocument::fromJson(bytes,&parseError);
        if(parseError.error!=QJsonParseError::NoError || !envelope.isObject())return fail(QStringLiteral("地区数据无法读取，请重新获取或联系客服。"));
        const auto object=envelope.object();const auto payload=object.value("payload").toString().toUtf8();const QString sha=object.value("sha256").toString();
        if(sha.size()!=64 || QString::fromLatin1(QCryptographicHash::hash(payload,QCryptographicHash::Sha256).toHex())!=sha)
            return fail(QStringLiteral("地区数据校验失败，请重新获取或联系客服。"));
        const auto document=QJsonDocument::fromJson(payload,&parseError);
        if(parseError.error!=QJsonParseError::NoError || !document.isObject())return fail(QStringLiteral("地区数据格式有误，请重新获取或联系客服。"));
        const auto data=document.object();const double version=data.value("version").toDouble(-1);
        if(data.value("schemaVersion")!=QJsonValue(1) || data.value("dataset").toString()!="pension-calculation-base" || data.value("unit").toString()!="CNY/month" ||
            !std::isfinite(version) || version<0 || version>2147483647 || version!=std::floor(version))return fail(QStringLiteral("地区数据版本或金额单位不支持。"));
        BaseSnapshot parsed;parsed.version=int(version);parsed.publishedAt=data.value("publishedAt").toString();parsed.sha256=sha;parsed.envelope=bytes;
        if(!QDateTime::fromString(parsed.publishedAt,Qt::ISODate).isValid())return fail(QStringLiteral("地区数据发布时间无效。"));
        const auto entries=data.value("entries").toArray();if(entries.isEmpty() || entries.size()>10000)return fail(QStringLiteral("地区数据条数无效。"));
        QStringList known;for(const auto& row:RegionRows())known.append(row.regions);const QStringList ids=RegionIds();
        QMap<QString,QString> namesById,idsByName;
        for(const auto& item:entries) {
            if(!item.isObject())return fail(QStringLiteral("地区数据记录格式无效。"));
            const auto value=item.toObject();BaseEntry entry;entry.regionId=value.value("regionId").toString();entry.regionName=value.value("regionName").toString();
            const double year=value.value("baseYear").toDouble(-1);const QString amount=value.value("amount").toString();
            entry.source=value.value("source").toString();entry.sourceUrl=value.value("sourceUrl").toString();entry.sourceSha256=value.value("sourceSha256").toString();
            // Existing published datasets predate the optional coverage fields.
            // In that case keep their amount available for explicit confirmation.
            if(value.contains("coverage") || value.contains("confirmCoverage")) {
                entry.coverage=value.value("coverage").toString().trimmed();
                if(entry.coverage.isEmpty() || entry.coverage.size()>240 || !value.value("confirmCoverage").isBool())
                    return fail(QStringLiteral("养老金参保范围数据无效。"));
                entry.confirmCoverage=value.value("confirmCoverage").toBool();
            }
            if(!QRegularExpression("^[a-z][a-z0-9-]{0,47}$").match(entry.regionId).hasMatch() || !known.contains(entry.regionName) ||
                ids.value(known.indexOf(entry.regionName))!=entry.regionId ||
                !std::isfinite(year) || year<1900 || year>2200 || year!=std::floor(year) ||
                !QRegularExpression("^(0|[1-9][0-9]{0,9})\\.[0-9]{2}$").match(amount).hasMatch() || entry.source.trimmed().isEmpty() || entry.source.size()>240 ||
                (!entry.sourceSha256.isEmpty() && !QRegularExpression("^[0-9a-f]{64}$").match(entry.sourceSha256).hasMatch()))
                return fail(QStringLiteral("地区、年度、金额或来源字段无效。"));
            entry.year=int(year);const QStringList parts=amount.split('.');entry.cents=parts[0].toLongLong()*100+parts[1].toLongLong();
            if(entry.cents<=0)return fail(QStringLiteral("养老金计发基数必须大于零。"));
            const QString key=BaseKey(entry.regionName,entry.year);
            if(parsed.entries.contains(key) || (namesById.contains(entry.regionId) && namesById.value(entry.regionId)!=entry.regionName) ||
                (idsByName.contains(entry.regionName) && idsByName.value(entry.regionName)!=entry.regionId))return fail(QStringLiteral("地区年度重复或地区标识不一致。"));
            namesById.insert(entry.regionId,entry.regionName);idsByName.insert(entry.regionName,entry.regionId);parsed.entries.insert(key,entry);
        }
        *snapshot=parsed;return true;
    }
    bool Load(const QString& initial,const QString& cache,QString* error)
    {
        BaseSnapshot seed,cached;QString seedError,cacheError;
        const bool initialOk=Read(initial,&seed,&seedError);
        const bool cacheExists=QFileInfo::exists(cache),cacheOk=cacheExists && Read(cache,&cached,&cacheError) && cached.version>0;
        if(cacheOk && (!initialOk || cached.version>=seed.version)){m_snapshot=cached;return true;}
        if(initialOk){m_snapshot=seed;if(cacheExists && error)*error=QStringLiteral("缓存未通过校验，已使用内置数据。");return true;}
        if(error)*error=cacheExists?cacheError:seedError;return false;
    }
    bool Apply(const QByteArray& bytes,const QString& cache,QString* error)
    {
        BaseSnapshot candidate;if(!Parse(bytes,&candidate,error))return false;
        if(candidate.version<=0 || candidate.version<m_snapshot.version ||
            (candidate.version==m_snapshot.version && candidate.sha256!=m_snapshot.sha256)) {
            if(error)*error=QStringLiteral("更新版本低于当前版本，或相同版本内容不一致；已保留原数据。");return false;
        }
        if(!QDir().mkpath(QFileInfo(cache).absolutePath())){if(error)*error=QStringLiteral("无法创建地区数据缓存目录。");return false;}
        QSaveFile file(cache);
        if(!file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit()) {
            if(error)*error=QStringLiteral("地区数据保存失败，仍使用当前数据。");return false;
        }
        m_snapshot=candidate;return true;
    }
    const BaseEntry* Find(const QString& name,int year) const
    {
        const auto entry=m_snapshot.entries.constFind(BaseKey(name,year));return entry==m_snapshot.entries.constEnd()?nullptr:&entry.value();
    }
    int Version() const {return m_snapshot.version;}
    QString Digest() const {return m_snapshot.sha256;}
private:
    static bool Read(const QString& path,BaseSnapshot* snapshot,QString* error)
    {
        QFile file(path);if(!file.open(QIODevice::ReadOnly)){if(error)*error=QStringLiteral("尚无可用地区数据，请填写已核实的对应年度基数。");return false;}
        return Parse(file.read(MaximumBytes+1),snapshot,error);
    }
    BaseSnapshot m_snapshot;
};
}
