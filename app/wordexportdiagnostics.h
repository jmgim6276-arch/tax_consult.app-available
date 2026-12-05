#ifndef WORDEXPORTDIAGNOSTICS_H
#define WORDEXPORTDIAGNOSTICS_H
#include <QDate>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QStandardPaths>
#include <QProcessEnvironment>

// Enumerated fields are intentional. Never pass paths, renderer messages or report data.
namespace WordExportDiagnostics {
enum Stage { Prepare=1, Render, Package, Publish, Open };
enum Error { Ok=0, Input, Storage, Browser, Conversion, WorkerStart, WorkerExit, Timeout,
             InvalidPackage, Cancelled, Memory, OpenFailed };

inline QString RetryMessage() { return QStringLiteral("请重新尝试"); }
inline void WriteRecord(Stage stage, qint64 elapsed, Error code) {
    const char* stages[]={"", "prepare","render","package","publish","open"};
    const char* codes[]={"ok","input","storage","browser","conversion","worker_start","worker_exit",
                         "timeout","invalid_package","cancelled","memory","open_failed"};
    if(stage<Prepare || stage>Open || code<Ok || code>OpenFailed)return;
    QString root=QProcessEnvironment::systemEnvironment().value("LOCALAPPDATA");
    if(root.isEmpty())root=QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
    if(root.isEmpty())return;
    QDir dir(QDir(root).filePath(QStringLiteral("税参谋2.0/日志/Word导出")));
    if(!dir.mkpath("."))return;
    QFile file(dir.filePath(QDate::currentDate().toString("yyyy-MM-dd")+".log"));
    if(file.open(QIODevice::WriteOnly|QIODevice::Append)){
        const QByteArray line=QByteArray("{\"stage\":\"")+stages[stage]+"\",\"elapsed_ms\":"
                +QByteArray::number(qMax<qint64>(0,elapsed))+",\"error_code\":\""+codes[code]+"\"}\n";
        file.write(line);
    }
}
inline void Record(Stage stage,qint64 elapsed,Error code) noexcept {
    try{WriteRecord(stage,elapsed,code);}catch(...){ /* A logging failure must not close a business window. */ }
}
}
#endif
