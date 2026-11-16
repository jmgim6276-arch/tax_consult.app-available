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
    QDate selectedOn = QDate::currentDate();
    bool allowBundledFallback = true;
    QString notice;
    QMap<QString,QJsonObject> entries;
};
inline Snapshot& Current() { static Snapshot snapshot; return snapshot; }
inline void Reset() { Current()=Snapshot(); }
inline bool Managed(const QString& key) { return !Current().allowBundledFallback || Current().entries.contains(key); }
inline bool ValidKey(const QString& key) {
    return QRegularExpression(QStringLiteral("^[a-z][a-z0-9-]{0,99}$")).match(key).hasMatch();
}
inline bool Available(const QJsonObject& item,const QDate& today=Current().selectedOn) {
    if (item.value("state").toString()!="published") return false;
    const QString from=item.value("effectiveFrom").toString(),to=item.value("effectiveTo").toString();
    return (from.isEmpty() || (QDate::fromString(from,Qt::ISODate).isValid() && QDate::fromString(from,Qt::ISODate)<=today))
        && (to.isEmpty() || (QDate::fromString(to,Qt::ISODate).isValid() && today<=QDate::fromString(to,Qt::ISODate)));
}
inline QString Path(const QString& key,const QString& fallback=QString()) {
    const auto& state=Current();
    if (!state.entries.contains(key)) return state.allowBundledFallback ? fallback : QString();
    const auto item=state.entries.value(key);
    // A withdrawal or expired publication must not resurrect an older shipped file.
    if (!Available(item,state.selectedOn)) return QString();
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
    const QString path=Path(key);if(path.isEmpty())return {};
    QFile file(path);
    return file.open(QIODevice::ReadOnly)?QJsonDocument::fromJson(file.readAll()).object():QJsonObject();
}
inline QString Provenance() {
    QStringList list{Current().selectedOn.toString(Qt::ISODate)};
    for (auto it=Current().entries.constBegin();it!=Current().entries.constEnd();++it)
        list<<it.key()+":"+QString::fromUtf8(QJsonDocument(it.value()).toJson(QJsonDocument::Compact));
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
// The pointer is account/module scoped; payload files are content addressed.
inline QString CachePointer(const QString& directory,const QString& scope) {
    return directory+"/selected-"+QString::fromLatin1(QCryptographicHash::hash(scope.toUtf8(),QCryptographicHash::Sha256).toHex())+".json";
}
inline bool SaveManifest(const QString& directory,const QString& scope,const QByteArray& bytes,const QString& permissions=QString()) {
    Snapshot parsed;
    if(scope.isEmpty() || !ParseManifest(bytes,&parsed) || !QDir().mkpath(directory))return false;
    const QString hash=QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex());
    QSaveFile manifest(directory+"/manifest-"+hash+".json");
    if(!manifest.open(QIODevice::WriteOnly) || manifest.write(bytes)!=bytes.size() || !manifest.commit())return false;
    const QByteArray pointer=QJsonDocument(QJsonObject{{"manifest",hash},{"scope",scope},{"permissions",permissions}}).toJson(QJsonDocument::Compact);
    QSaveFile selected(CachePointer(directory,scope));
    return selected.open(QIODevice::WriteOnly) && selected.write(pointer)==pointer.size() && selected.commit();
}
inline bool LoadVerifiedCache(const QString& directory,const QString& scope,Snapshot* output,const QString& permissions=QString()) {
    if(scope.isEmpty())return false;
    QFile pointer(CachePointer(directory,scope));
    if(!pointer.open(QIODevice::ReadOnly) || pointer.size()>16384)return false;
    QJsonParseError error;const auto selected=QJsonDocument::fromJson(pointer.readAll(),&error).object();
    const QString hash=selected.value("manifest").toString();
    if(error.error!=QJsonParseError::NoError || selected.value("scope").toString()!=scope || selected.value("permissions").toString()!=permissions
        || !QRegularExpression("^[0-9a-f]{64}$").match(hash).hasMatch())return false;
    QFile manifest(directory+"/manifest-"+hash+".json");
    if(!manifest.open(QIODevice::ReadOnly) || manifest.size()>4*1024*1024)return false;
    const QByteArray bytes=manifest.readAll();Snapshot candidate;
    if(QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex())!=hash || !ParseManifest(bytes,&candidate))return false;
    candidate.directory=directory;qint64 total=0;
    for(const auto& item:candidate.entries) {
        if(!Available(item,candidate.selectedOn))continue;
        total+=item.value("bytes").toInt();if(total>128*1024*1024)return false;
        QFile payload(directory+"/"+item.value("sha256").toString());
        if(!payload.open(QIODevice::ReadOnly) || payload.size()!=item.value("bytes").toInt()
            || QString::fromLatin1(QCryptographicHash::hash(payload.readAll(),QCryptographicHash::Sha256).toHex())!=item.value("sha256").toString())return false;
    }
    *output=candidate;return true;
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
