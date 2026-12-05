#ifndef WORDPUBLISHRECOVERY_H
#define WORDPUBLISHRECOVERY_H

#include <QDir>
#include <QFile>
#ifdef Q_OS_WIN
#include "wordexportwindowspath.h"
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
    FileHandle(const QString& path, DWORD access, DWORD flags)
    {
        const QString native=WordExportWindowsPath(path);
        value=CreateFileW(reinterpret_cast<LPCWSTR>(native.utf16()),access,FILE_SHARE_READ|FILE_SHARE_WRITE,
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

// FileDispositionInfo deletes the verified object on handle close. It cannot
// delete a nonempty directory or follow an unexpected replacement.
inline bool Retire(HANDLE handle) {
    typedef BOOL (WINAPI *SetInfo)(HANDLE,int,LPVOID,DWORD);
    static const auto set=reinterpret_cast<SetInfo>(
                GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"SetFileInformationByHandle"));
    BOOLEAN remove=TRUE;
    return set && set(handle,4,&remove,sizeof(remove));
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
            if (!Retire(part.value)) return false;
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
