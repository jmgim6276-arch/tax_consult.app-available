#ifndef CONTENTCATALOG_H
#define CONTENTCATALOG_H
#include <QCryptographicHash>
#include <QDate>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMap>
#include <QRegularExpression>
#include <QSaveFile>

// One immutable selection per workspace. Background publication cannot change
// parameters halfway through a calculation or between calculation and export.
namespace ContentCatalog {
struct Snapshot {
    QString directory;
    QMap<QString,QJsonObject> entries;
};
inline Snapshot& Current() { static Snapshot snapshot; return snapshot; }
inline void Reset() { Current()=Snapshot(); }
inline bool ValidKey(const QString& key) {
    return QRegularExpression(QStringLiteral("^[a-z][a-z0-9-]{0,99}$")).match(key).hasMatch();
}
inline bool Available(const QJsonObject& item) {
    if (item.value("state").toString()!="published") return false;
    const QDate today=QDate::currentDate();
    const QString from=item.value("effectiveFrom").toString(),to=item.value("effectiveTo").toString();
    return (from.isEmpty() || (QDate::fromString(from,Qt::ISODate).isValid() && QDate::fromString(from,Qt::ISODate)<=today))
        && (to.isEmpty() || (QDate::fromString(to,Qt::ISODate).isValid() && today<=QDate::fromString(to,Qt::ISODate)));
}
inline QString Path(const QString& key,const QString& fallback=QString()) {
    const auto& state=Current();
    if (!state.entries.contains(key)) return fallback;
    const auto item=state.entries.value(key);
    // A withdrawal or expired publication must not resurrect an older shipped file.
    if (!Available(item)) return QString();
    const QString name=state.directory+"/"+item.value("sha256").toString();
    QFile file(name);
    if (!file.open(QIODevice::ReadOnly) || file.size()!=item.value("bytes").toInt()) return QString();
    const QByteArray bytes=file.readAll();
    if (QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex())!=item.value("sha256").toString()) return QString();
    if(item.value("kind").toString()=="contract") {
        const QString documentName=name+".docx";
        QFile document(documentName);
        if(document.open(QIODevice::ReadOnly) && document.size()==bytes.size()
            && QCryptographicHash::hash(document.readAll(),QCryptographicHash::Sha256)==QCryptographicHash::hash(bytes,QCryptographicHash::Sha256))return documentName;
        document.close();QSaveFile output(documentName);
        if(!output.open(QIODevice::WriteOnly) || output.write(bytes)!=bytes.size() || !output.commit())return QString();
        return documentName;
    }
    return name;
}
inline QJsonObject Document(const QString& key) {
    QFile file(Path(key));
    return file.open(QIODevice::ReadOnly)?QJsonDocument::fromJson(file.readAll()).object():QJsonObject();
}
inline QString Provenance() {
    QStringList list;
    for (auto it=Current().entries.constBegin();it!=Current().entries.constEnd();++it)
        list<<it.key()+":"+QString::number(it.value().value("version").toInt())+":"+it.value().value("sha256").toString();
    return list.join("\n");
}
inline QString VersionId() {
    return Current().entries.isEmpty()?QString():QString::fromLatin1(QCryptographicHash::hash(Provenance().toUtf8(),QCryptographicHash::Sha256).toHex());
}
inline bool ParseManifest(const QByteArray& bytes,Snapshot* output) {
    if(bytes.size()>4*1024*1024) return false;
    QJsonParseError error;
    const auto doc=QJsonDocument::fromJson(bytes,&error);
    const auto root=doc.object();
    if(error.error!=QJsonParseError::NoError || root.value("schemaVersion").toInt()!=1 || !root.value("entries").isArray())return false;
    const auto entries=root.value("entries").toArray();
    if(entries.size()>1000)return false;
    Snapshot result;
    for(const auto value:entries) {
        const auto item=value.toObject();const QString key=item.value("key").toString(),sha=item.value("sha256").toString();
        const int version=item.value("version").toInt(),size=item.value("bytes").toInt(-1);
        if(!ValidKey(key) || result.entries.contains(key) || version<1 || size<0 || size>16*1024*1024
            || !QRegularExpression("^[0-9a-f]{64}$").match(sha).hasMatch()
            || item.value("url").toString()!=QString("/api/v2/content/versions/%1").arg(version)
            || (item.value("state").toString()!="published" && item.value("state").toString()!="unavailable"))return false;
        result.entries.insert(key,item);
    }
    *output=result;return true;
}
inline bool SavePayload(const QString& directory,const QJsonObject& entry,const QByteArray& bytes) {
    if(!QRegularExpression("^[0-9a-f]{64}$").match(entry.value("sha256").toString()).hasMatch()
        || bytes.size()!=entry.value("bytes").toInt() || bytes.size()>16*1024*1024
        || QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex())!=entry.value("sha256").toString())return false;
    if(!QDir().mkpath(directory))return false;
    QSaveFile file(directory+"/"+entry.value("sha256").toString());
    return file.open(QIODevice::WriteOnly) && file.write(bytes)==bytes.size() && file.commit();
}
}
#endif
