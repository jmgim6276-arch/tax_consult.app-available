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
             InvalidPackage, Cancelled, Memory, OpenFailed, SharingViolation, LockViolation };

inline QString RetryMessage() { return QStringLiteral("请重新尝试"); }
inline void WriteRecord(Stage stage, qint64 elapsed, Error code) {
    const char* stages[]={"", "prepare","render","package","publish","open"};
    const char* codes[]={"ok","input","storage","browser","conversion","worker_start","worker_exit",
                         "timeout","invalid_package","cancelled","memory","open_failed","win32_sharing_32","win32_lock_33"};
    if(stage<Prepare || stage>Open || code<Ok || code>LockViolation)return;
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
