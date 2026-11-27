#ifndef DESKTOPDELTAUI_H
#define DESKTOPDELTAUI_H
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QSaveFile>
#include <QTimer>
#ifdef Q_OS_WIN
#include <windows.h>
#endif

namespace DesktopDelta {
inline QString Launcher(const QString& root) {
    const QDir dir(root);
    const QString managed=dir.filePath(QStringLiteral("税参谋2.0.exe"));
    return QFileInfo(managed).isFile()?managed:dir.filePath("Launcher.exe");
}
inline QString VersionedRoot(QString programDir) {
    QDir dir(programDir);
    if(dir.dirName().compare("program",Qt::CaseInsensitive)==0 && !dir.cdUp())return {};
    if(!dir.cdUp() || dir.dirName().compare("versions",Qt::CaseInsensitive)!=0 || !dir.cdUp())return {};
    return dir.canonicalPath();
}
inline QString ManagedRoot(const QString& programDir) {
    const QString versioned=VersionedRoot(programDir);
    const QDir dir(versioned.isEmpty()?programDir:versioned);
    if(!QFileInfo(dir.filePath("update-config.json")).isFile() || !QFileInfo(Launcher(dir.absolutePath())).isFile())return {};
    return dir.canonicalPath();
}
inline bool ValidDigest(const QString& sha) {
    static const QRegularExpression digest(QStringLiteral("^[0-9a-f]{64}$"));
    return digest.match(sha).hasMatch();
}
inline QString Progress(const QJsonObject& message) {
    const qint64 done=qint64(message.value("doneBytes").toDouble());
    const qint64 total=qint64(message.value("totalBytes").toDouble());
    const qint64 speed=qint64(message.value("bytesPerSecond").toDouble());
    const auto rate=speed>=1024*1024?QStringLiteral("%1 MiB/s").arg(speed/1048576.0,0,'f',1)
        :QStringLiteral("%1 KiB/s").arg(speed/1024.0,0,'f',1);
    return QStringLiteral("正在下载更新 %1%（%2 / %3 MiB，%4）")
        .arg(total>0?qBound<qint64>(0,done*100/total,100):100)
        .arg(done/1048576.0,0,'f',2).arg(total/1048576.0,0,'f',2).arg(rate);
}
inline QString Failure(const QString& kind) {
    if(kind=="network")return QStringLiteral("网络中断，下载进度已保留。请联网后点击“检查更新”继续。");
    if(kind=="busy")return QStringLiteral("更新服务器繁忙，请稍后重试。");
    if(kind=="disk")return QStringLiteral("磁盘空间不足。请释放空间后重试。");
    if(kind=="locked")return QStringLiteral("另一个窗口正在处理更新，请稍后重试。");
    if(kind=="withdrawn")return QStringLiteral("该版本已撤回或更换，请重新检查更新。");
    return QStringLiteral("未能验证更新，可继续使用当前版本。请稍后重试。");
}
enum class Change { Written, Changed, Busy, Failed };
#ifdef Q_OS_WIN
inline bool PlainPath(QString path) {
    for(;;) {
        const DWORD a=GetFileAttributesW(reinterpret_cast<LPCWSTR>(QDir::toNativeSeparators(path).utf16()));
        if(a!=INVALID_FILE_ATTRIBUTES && (a&FILE_ATTRIBUTE_REPARSE_POINT))return false;
        const QString parent=QFileInfo(path).dir().absolutePath();
        if(parent==path)return true;
        path=parent;
    }
}
#endif
class FileLease {
    Q_DISABLE_COPY(FileLease)
public:
    FileLease() = default;
    ~FileLease() {
#ifdef Q_OS_WIN
        if(handle!=INVALID_HANDLE_VALUE)CloseHandle(handle);
#endif
    }
    Change Acquire(const QString& path) {
#ifdef Q_OS_WIN
        if(!PlainPath(path))return Change::Failed;
        handle=CreateFileW(reinterpret_cast<LPCWSTR>(QDir::toNativeSeparators(path).utf16()),GENERIC_READ|GENERIC_WRITE,
            FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(handle==INVALID_HANDLE_VALUE)return Change::Failed;
        OVERLAPPED overlapped={};
        if(!LockFileEx(handle,LOCKFILE_EXCLUSIVE_LOCK|LOCKFILE_FAIL_IMMEDIATELY,0,MAXDWORD,MAXDWORD,&overlapped))
            return GetLastError()==ERROR_LOCK_VIOLATION?Change::Busy:Change::Failed;
#else
        Q_UNUSED(path);
#endif
        return Change::Written;
    }
private:
#ifdef Q_OS_WIN
    HANDLE handle=INVALID_HANDLE_VALUE;
#endif
};
inline Change ChangeIntent(const QString& root,const QString& digest,const QString& expected,const QString& next) {
    if(!ValidDigest(digest) || !((expected=="deferred" && next=="restart-now") || (expected=="restart-now" && next=="deferred")))return Change::Failed;
    const QString state=QDir(root).filePath("state/staged-ready.json");
#ifdef Q_OS_WIN
    if(!PlainPath(state))return Change::Failed;
#endif
    FileLease operation;
    const Change locked=operation.Acquire(QDir(root).filePath("state/operation.lock"));
    if(locked!=Change::Written)return locked;
    QFile input(state);
    if(!input.open(QIODevice::ReadOnly) || input.size()>4096)return Change::Failed;
    const QByteArray raw=input.readAll();input.close();
    const auto json=QJsonDocument::fromJson(raw).object();
    if(json.value("schemaVersion").toInt()!=1 || json.value("product").toString()!="caishui-expert"
        || json.value("manifestSha256").toString()!=digest || json.value("intent").toString()!=expected)return Change::Changed;
    // Replace only the enum token; Qt 5 JSON numbers cannot round-trip every u64 sequence.
    const QString text=QString::fromUtf8(raw);
    const QRegularExpression pattern(QStringLiteral("(\"intent\"\\s*:\\s*\")(%1)(\")").arg(expected));
    auto match=pattern.match(text);
    if(!match.hasMatch() || pattern.match(text,match.capturedEnd()).hasMatch())return Change::Failed;
    QString updated=text;updated.replace(match.capturedStart(2),match.capturedLength(2),next);
    QSaveFile output(state);const QByteArray bytes=updated.toUtf8();
    if(!output.open(QIODevice::WriteOnly) || output.write(bytes)!=bytes.size() || !output.commit())return Change::Failed;
    return Change::Written;
}
inline void RestoreDeferred(const QString& root,const QString& digest) {
    if(ChangeIntent(root,digest,"restart-now","deferred")==Change::Busy)
        QTimer::singleShot(200,QCoreApplication::instance(),[root,digest]{RestoreDeferred(root,digest);});
}
}
#endif
