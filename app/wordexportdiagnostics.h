#ifndef WORDEXPORTDIAGNOSTICS_H
#define WORDEXPORTDIAGNOSTICS_H
#include <QDate>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QStandardPaths>
#include <QProcessEnvironment>
#ifdef Q_OS_WIN
#include "wordexportwindowspath.h"
#include <qt_windows.h>
#endif

// Enumerated fields are intentional. Never pass paths, renderer messages or report data.
namespace WordExportDiagnostics {
enum Stage { Prepare=1, Render, Package, Publish, Open };
enum Error { Ok=0, Input, Storage, Browser, Conversion, WorkerStart, WorkerExit, Timeout,
             InvalidPackage, Cancelled, Memory, OpenFailed, SharingViolation, LockViolation,
             SnapshotSchema, TextInvalid, SectionLimit, ZipCreate, XmlCreate,
             ContentInvalid, BodyLimit, BodyWrite, TableLimit, ImageInvalid, ImageLimit,
             ZipWrite, ZipLimit, ZipReopen, ZipVerify, TempCreate, TempWrite, TempRename,
             CoverTextInvalid, ContextTextInvalid, PackageSharing, PackageLock, PackageDenied, PackageDiskFull, PackagePath,
             ReceiptInvalid, TemplateMissing, Count };

// Only failures explicitly returned after both renderer markers are eligible
// for packaging recovery. Never interpret a generic process exit as a file lock.
inline bool PackageFailure(int code) { return code>=SnapshotSchema && code<=PackagePath; }
inline bool RenderFailure(int code) {
    return code==SnapshotSchema || code==SectionLimit || code==TemplateMissing
        || code==BodyLimit || code==ImageLimit || code==TableLimit;
}
inline bool CanRestage(Error code) {
    return code==PackageSharing || code==PackageLock || code==PackagePath;
}

inline QString RetryMessage() { return QStringLiteral("请重新尝试"); }
inline void WriteRecord(Stage stage, qint64 elapsed, Error code) {
    const char* stages[]={"", "prepare","render","package","publish","open"};
    const char* codes[]={"ok","input","storage","browser","conversion","worker_start","worker_exit",
                         "timeout","invalid_package","cancelled","memory","open_failed","win32_sharing_32","win32_lock_33",
        "snapshot_schema","text_invalid","section_limit","zip_create","xml_create",
        "content_invalid","body_limit","body_write","table_limit","image_invalid","image_limit",
        "zip_write","zip_limit","zip_reopen","zip_verify","temp_create","temp_write","temp_rename",
        "cover_text_invalid","context_text_invalid","package_sharing_32","package_lock_33","package_access_denied","package_disk_full","package_path",
        "receipt_invalid","template_missing"};
    static_assert(sizeof(codes)/sizeof(*codes)==Count,"Incomplete Word error map");
    if(stage<Prepare || stage>Open || code<Ok || code>=Count)return;
    QString root=QProcessEnvironment::systemEnvironment().value("LOCALAPPDATA");
    if(root.isEmpty())root=QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
    if(root.isEmpty())return;
    QDir dir(QDir(root).filePath(QStringLiteral("税参谋2.0/日志/Word导出")));
    if(!dir.mkpath("."))return;
    const QString filename=dir.filePath(QDate::currentDate().toString("yyyy-MM-dd")+".log");
    const QByteArray line=QByteArray("{\"stage\":\"")+stages[stage]+"\",\"elapsed_ms\":"
            +QByteArray::number(qMax<qint64>(0,elapsed))+",\"error_code\":\""+codes[code]+"\"}\n";
#ifdef Q_OS_WIN
    // Each business window is a different process. Let Windows place this
    // entire short record at EOF in one write, without a user-space seek.
    const QString native=WordExportWindowsPath(filename);
    HANDLE file=CreateFileW(reinterpret_cast<LPCWSTR>(native.utf16()),FILE_APPEND_DATA,
        FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE)return;
    DWORD written=0;WriteFile(file,line.constData(),DWORD(line.size()),&written,nullptr);
    CloseHandle(file);
#else
    QFile file(filename);
    if(file.open(QIODevice::WriteOnly|QIODevice::Append))file.write(line);
#endif
}
inline void Record(Stage stage,qint64 elapsed,Error code) noexcept {
    try{WriteRecord(stage,elapsed,code);}catch(...){ /* A logging failure must not close a business window. */ }
}
}
#endif
