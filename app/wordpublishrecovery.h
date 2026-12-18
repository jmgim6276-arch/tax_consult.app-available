#ifndef WORDPUBLISHRECOVERY_H
#define WORDPUBLISHRECOVERY_H

#include <QDir>
#include <QFile>
#ifdef Q_OS_WIN
#include "wordexportwindowspath.h"
#include <QCryptographicHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QSaveFile>
#include <windows.h>
#include <io.h>

// This record stays in the leased private job. Never enumerate a user's output
// directory or remove an entry identified only by its name.
namespace WordPublishRecovery {
inline QString RecordName() { return QStringLiteral(".publish-recovery"); }
inline QString Prefix(const QDir& job) { return QStringLiteral(".word-publish-") + job.dirName().mid(15,32) + "-"; }

class FileHandle {
    Q_DISABLE_COPY(FileHandle)
public:
    HANDLE value=INVALID_HANDLE_VALUE;
    DWORD error=ERROR_SUCCESS;
    FileHandle(const QString& path, DWORD access, DWORD flags, DWORD sharing=FILE_SHARE_READ|FILE_SHARE_WRITE)
    {
        const QString native=WordExportWindowsPath(path);
        value=CreateFileW(reinterpret_cast<LPCWSTR>(native.utf16()),access,sharing,
                          nullptr,OPEN_EXISTING,flags|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
        if(value==INVALID_HANDLE_VALUE) error=GetLastError();
    }
    ~FileHandle() { if (value!=INVALID_HANDLE_VALUE) CloseHandle(value); }
};

enum class Registration { Recorded, AnonymousVolume, Failed };
inline bool UnavailableIndex(const BY_HANDLE_FILE_INFORMATION& data) {
    return !data.nFileIndexLow && !data.nFileIndexHigh;
}
inline QString Identity(HANDLE handle, bool directory, bool* unsupported=nullptr) {
    BY_HANDLE_FILE_INFORMATION data={};
    if (handle==INVALID_HANDLE_VALUE) return {};
    if (!GetFileInformationByHandle(handle,&data)) {
        const auto error=GetLastError();
        if(unsupported) *unsupported=error==ERROR_NOT_SUPPORTED || error==ERROR_INVALID_FUNCTION;
        return {};
    }
    if ((data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
            || bool(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)!=directory
            || (!directory && data.nNumberOfLinks!=1))
        return {};
    if(UnavailableIndex(data)) {
        if(unsupported) *unsupported=true;
        return {};
    }
    return QStringLiteral("%1/%2/%3/%4/%5").arg(data.dwVolumeSerialNumber,0,16)
            .arg(data.nFileIndexHigh,0,16).arg(data.nFileIndexLow,0,16)
            .arg(data.ftCreationTime.dwHighDateTime,0,16).arg(data.ftCreationTime.dwLowDateTime,0,16);
}
inline Registration Remember(const QDir& job,const QDir& stage,const QFile& part) {

    FileHandle directory(stage.absolutePath(),FILE_READ_ATTRIBUTES,FILE_FLAG_BACKUP_SEMANTICS);
    const int fd=part.handle();
    if (fd<0) return Registration::Failed;
    const auto native=_get_osfhandle(fd);
    if (native==-1 || native==-2) return Registration::Failed;
    bool unknownDir=false,unknownFile=false;
    const QString directoryId=Identity(directory.value,true,&unknownDir);
    const QString partId=Identity(reinterpret_cast<HANDLE>(native),false,&unknownFile);
    if ((directoryId.isEmpty()&&!unknownDir)||(partId.isEmpty()&&!unknownFile)) return Registration::Failed;
    if (unknownDir||unknownFile) return Registration::AnonymousVolume;
    const QJsonObject record{{"directory",stage.absolutePath()},{"directory_id",directoryId},{"part_id",partId}};
    const auto data=QJsonDocument(record).toJson(QJsonDocument::Compact);
    QSaveFile output(job.filePath(RecordName()));
    return output.open(QIODevice::WriteOnly) && output.write(data)==data.size() && output.commit()
            ? Registration::Recorded : Registration::Failed;
}

// Atomically extend the existing private receipt *before* exposing any Excel
// file. Its parent must be the exact directory above this job's staging folder.
inline bool RememberDetails(const QDir& job,const QDir& parent,const QJsonArray& details){
    QFile receipt(job.filePath(RecordName()));
    if(!receipt.open(QIODevice::ReadOnly)||receipt.size()>256*1024)return false;
    auto record=QJsonDocument::fromJson(receipt.readAll()).object();
    receipt.close();
    if(QFileInfo(record.value("directory").toString()).absolutePath()!=parent.absolutePath()
            || record.contains("details"))return false;
    FileHandle folder(parent.absolutePath(),FILE_READ_ATTRIBUTES,FILE_FLAG_BACKUP_SEMANTICS);
    const auto id=Identity(folder.value,true);
    // A redirected or anonymous parent cannot be targeted by startup cleanup.
    // In-process cleanup still uses the exclusive handles.
    if(id.isEmpty())return true;
    record.insert("parent_id",id);
    record.insert("details",details);
    const auto data=QJsonDocument(record).toJson(QJsonDocument::Compact);
    QSaveFile output(receipt.fileName());
    return data.size()<=256*1024 && output.open(QIODevice::WriteOnly)
        && output.write(data)==data.size() && output.commit();
}

// FileDispositionInfo deletes the verified object on handle close. It cannot
// delete a nonempty directory or follow an unexpected replacement.
inline bool Retire(HANDLE handle) {
    typedef BOOL (WINAPI *SetInfo)(HANDLE,int,LPVOID,DWORD);
    static const auto set=reinterpret_cast<SetInfo>(
                GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"SetFileInformationByHandle"));
    BOOLEAN remove=TRUE;
    return set && set(handle,4,&remove,sizeof(remove));
}
// Reached only while the original, unpublished report.part is still held.
// Do not enumerate the destination, follow links or delete a path on faith.
inline bool RecoverDetails(const QDir& stage,const QJsonObject& record){
    const auto details=record.value("details").toArray();
    const QString parentId=record.value("parent_id").toString();
    if(details.isEmpty()||parentId.isEmpty())return true;
    const auto parent=QFileInfo(stage.absolutePath()).absoluteDir();
    FileHandle directory(parent.absolutePath(),FILE_READ_ATTRIBUTES,FILE_FLAG_BACKUP_SEMANTICS);
    if(directory.value==INVALID_HANDLE_VALUE)return false;
    if(Identity(directory.value,true)!=parentId)return true;
    const QRegularExpression tempPattern("\\A\\.invoice-[0-9a-f]{8}(?:-[0-9a-f]{4}){3}-[0-9a-f]{12}\\z");
    const QRegularExpression finalPattern(QStringLiteral("\\A发票明细_[0-9a-f]{16}_[1-9][0-9]*\\.xlsx\\z"));
    const QRegularExpression hashPattern("\\A[0-9a-f]{64}\\z");
    for(const auto& value:details){
        const auto entry=value.toObject();
        const auto tmp=entry.value("temp").toString(),name=entry.value("dest").toString();
        const auto id=entry.value("file_id").toString(),sha=entry.value("sha").toString();
        const auto expected=entry.value("bytes").toString().toLongLong();
        if(id.isEmpty()||expected<=0||!hashPattern.match(sha).hasMatch()
                ||!tempPattern.match(tmp).hasMatch()||!finalPattern.match(name).hasMatch())continue;
        for(const auto& leaf:{tmp,name}){
            FileHandle detail(parent.filePath(leaf),GENERIC_READ|DELETE,FILE_FLAG_SEQUENTIAL_SCAN,0);
            if(detail.value==INVALID_HANDLE_VALUE){
                if(detail.error==ERROR_FILE_NOT_FOUND)continue;
                return false;
            }
            if(Identity(detail.value,false)!=id)continue;
            LARGE_INTEGER size{};
            if(!GetFileSizeEx(detail.value,&size))return false;
            if(size.QuadPart!=expected)continue;
            QCryptographicHash digest(QCryptographicHash::Sha256);
            QByteArray chunk(128*1024,0);
            for(qint64 left=expected;left>0;){
                DWORD count=0;
                if(!ReadFile(detail.value,chunk.data(),DWORD(qMin<qint64>(left,chunk.size())),&count,nullptr)||!count)return false;
                digest.addData(chunk.constData(),int(count));left-=count;
            }
            if(digest.result().toHex()!=sha.toLatin1())continue;
            if(!Retire(detail.value))return false;
            break;
        }
    }
    return true;
}
inline bool Recover(const QDir& job) {
    QFile receipt(job.filePath(RecordName()));
    const auto native=WordExportWindowsPath(receipt.fileName());
    const DWORD flags=GetFileAttributesW(reinterpret_cast<LPCWSTR>(native.utf16()));
    if (flags==INVALID_FILE_ATTRIBUTES) return GetLastError()==ERROR_FILE_NOT_FOUND;
    if (flags & (FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT)) return true;
    if (!receipt.open(QIODevice::ReadOnly)) return false;
    if (receipt.size()>256*1024) return true;
    const auto data=QJsonDocument::fromJson(receipt.readAll()).object();
    const QString path=data.value("directory").toString();
    const QString directoryId=data.value("directory_id").toString(),partId=data.value("part_id").toString();
    const QDir stage(path);
    const auto reference=QRegularExpression("^"+QRegularExpression::escape(Prefix(job))+"[A-Za-z0-9]{6}$");
    if (path.isEmpty()||!QDir::isAbsolutePath(path)||QDir::cleanPath(path)!=path
            || !reference.match(stage.dirName()).hasMatch() || directoryId.isEmpty() || partId.isEmpty())
        return true;
    FileHandle directory(path,FILE_READ_ATTRIBUTES|DELETE,FILE_FLAG_BACKUP_SEMANTICS);
    if (directory.value==INVALID_HANDLE_VALUE) {
        // A missing drive or disconnected share can come back. Keep its small
        // receipt unless we can verify the original volume is mounted here.
        if (directory.error!=ERROR_FILE_NOT_FOUND) return false;
        FileHandle parent(QFileInfo(path).absolutePath(),FILE_READ_ATTRIBUTES,FILE_FLAG_BACKUP_SEMANTICS);
        const auto parentId=Identity(parent.value,true);
        return !parentId.isEmpty() && parentId.section('/',0,0)==directoryId.section('/',0,0);
    }
    const auto current=Identity(directory.value,true);
    if (current.isEmpty() || current!=directoryId) return true;
    const QString partPath=stage.filePath("report.part");
    bool retiredPart=false;
    {
        FileHandle part(partPath,FILE_READ_ATTRIBUTES|DELETE,FILE_ATTRIBUTE_NORMAL);
        if (part.value==INVALID_HANDLE_VALUE) {
            if (part.error!=ERROR_FILE_NOT_FOUND) return false;
        } else {
            if (Identity(part.value,false)!=partId) return true;
            if (!RecoverDetails(stage,data) || !Retire(part.value)) return false;
            retiredPart=true;
        }
    }
    // Unknown sibling files are never removed, even in an owned directory.
    if (Retire(directory.value)) return true;
    if (GetLastError()!=ERROR_DIR_NOT_EMPTY) return false;
    if (!retiredPart) return true;
    // A scanner can share DELETE while still holding the part open. Its
    // pending name keeps the directory nonempty until the scanner closes.
    const auto nativePart=WordExportWindowsPath(partPath);
    return GetFileAttributesW(reinterpret_cast<LPCWSTR>(nativePart.utf16()))==INVALID_FILE_ATTRIBUTES
            && GetLastError()==ERROR_FILE_NOT_FOUND;
}
}
#endif
#endif
