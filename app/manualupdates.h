#ifndef MANUALUPDATES_H
#define MANUALUPDATES_H
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QStringList>
#include <QUrl>
#include <cmath>

namespace ManualUpdates {
struct Release {
    QString version, notes, sha256, source;
    QUrl download;
    qint64 bytes=0;
};
inline bool Version(const QString& text, QList<int>* parts=nullptr) {
    if (!QRegularExpression("^(0|[1-9][0-9]*)\\.(0|[1-9][0-9]*)\\.(0|[1-9][0-9]*)\\.(0|[1-9][0-9]*)$").match(text).hasMatch()) return false;
    QList<int> result;
    for (const auto& part:text.split('.')) { bool ok=false; const int value=part.toInt(&ok); if(!ok || value>65535) return false; result<<value; }
    if(parts)*parts=result;return true;
}
inline int Compare(const QString& left,const QString& right) {
    QList<int> a,b;if(!Version(left,&a)||!Version(right,&b))return 0;
    for(int i=0;i<4;++i)if(a[i]!=b[i])return a[i]>b[i]?1:-1;return 0;
}
inline bool Https(const QUrl& url) {
    return url.isValid() && url.scheme()=="https" && !url.host().isEmpty() && url.userInfo().isEmpty() &&
        !url.hasFragment() && !url.hasQuery() && url.port(443)==443;
}
inline bool Parse(const QByteArray& bytes,const QUrl& feed,const QString& channel,Release* result) {
    if(bytes.size()>131072 || !Https(feed))return false;
    const auto doc=QJsonDocument::fromJson(bytes);if(!doc.isObject())return false;
    const auto data=doc.object();Release release;
    if(data.value("schemaVersion").toInt()!=1 || data.value("product").toString()!="caishui-expert" ||
       data.value("channel").toString()!=channel)return false;
    release.version=data.value("version").toString();release.notes=data.value("notes").toString();
    release.sha256=data.value("sha256").toString();release.source=data.value("sourceCommit").toString();
    release.download=QUrl(data.value("downloadUrl").toString());
    const double size=data.value("bytes").toDouble(-1);
    if(!Version(release.version)||release.notes.size()>4000||!Https(release.download)||release.download.host()!=feed.host()||
       !QRegularExpression("^[0-9a-f]{64}$").match(release.sha256).hasMatch()||
       !QRegularExpression("^[0-9a-f]{40}$").match(release.source).hasMatch()||
       !std::isfinite(size)||size<=0||size>8.0*1024*1024*1024||std::floor(size)!=size)return false;
    release.bytes=qint64(size);*result=release;return true;
}
enum class CheckResult { Unavailable, NoRelease, Current, Available };
inline CheckResult Evaluate(bool succeeded,int status,const QByteArray& bytes,const QUrl& feed,
                            const QString& channel,const QString& current,Release* result) {
    // Every check replaces the previous offer, including withdrawal and errors.
    *result=Release();
    if(!succeeded || !Https(feed) || !Version(current))return CheckResult::Unavailable;
    if(status==204 && bytes.isEmpty())return CheckResult::NoRelease;
    Release candidate;
    if(status!=200 || !Parse(bytes,feed,channel,&candidate))return CheckResult::Unavailable;
    if(Compare(candidate.version,current)<=0)return CheckResult::Current;
    *result=candidate;return CheckResult::Available;
}
}
#endif
