#ifndef REPORTBATCHIMPORT_H
#define REPORTBATCHIMPORT_H

#include "wordrenderjob.h"
#include "customermessage.h"
#include "invoiceheaderpolicy.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QTemporaryDir>
#include <QUuid>
#include <functional>
#include <memory>

// Report-center-only boundary. Invoke on a worker thread. The caller retains
// storage until both import and every report using its snapshots have finished.
class ReportBatchImport {
public:
    static bool Run(QJsonObject request, const QString& runtime,
                    const std::shared_ptr<QTemporaryDir>& storage,
                    const std::function<bool()>& active,
                    QJsonObject& result, QString& error,
                    const std::function<void(const QJsonObject&)>& progress = {}) {
        result=QJsonObject();error.clear();
        if(!storage||!storage->isValid()||!active()){
            error=QStringLiteral("资料导入已取消或临时目录不可用。");return false;
        }
        const QString python=QDir(runtime).filePath("runtime/python/python.exe");
        QFile source(":/report-center/batch.py");
        const QString id=QUuid::createUuid().toString().mid(1,36);
        QFile script(storage->filePath("batch-"+id+".py"));
        if(!QFileInfo::exists(python)||!source.open(QIODevice::ReadOnly)||!script.open(QIODevice::WriteOnly)){
            CustomerError::Record(CustomerError::Problem::MissingComponent);
            error=CustomerError::Repair();return false;
        }
        const QByteArray code=source.readAll();
        if(script.write(code)!=code.size()){
            error=QStringLiteral("无法准备资料导入组件。");return false;
        }
        script.close();
        request["invoicePolicy"]=InvoiceHeaderPolicy::ToJson();
        request["requestId"]=id;request["stagingParent"]=storage->path();request["runtimeRoot"]=runtime;
        const QString progressPath=storage->filePath("progress-"+id+".json");request["progressPath"]=progressPath;
        const QByteArray input=QJsonDocument(request).toJson(QJsonDocument::Compact)+'\n';
        if(input.size()>1024*1024){error=QStringLiteral("资料选择超过支持范围。");return false;}
        QProcess process;WordRenderJob job(process);
        if(!active()){error=QStringLiteral("资料导入授权已失效，未启动读取。");return false;}
        if(!job.Prepare(error)){error.replace(QStringLiteral("Word渲染"),QStringLiteral("资料导入"));return false;}
        process.start(python,{"-I","-B","-S",script.fileName()});
        if(!process.waitForStarted(5000)){error=QStringLiteral("无法启动资料导入组件。");return false;}
        if(!active()||!job.AttachAndResume(error)){
            if(error.isEmpty())error=QStringLiteral("资料导入授权已失效，未读取资料。");
            error.replace(QStringLiteral("Word渲染"),QStringLiteral("资料导入"));
            if(!job.Stop())storage->setAutoRemove(false);return false;
        }
        process.write(input);process.closeWriteChannel();
        QElapsedTimer elapsed;elapsed.start();QByteArray bytes;
        while(process.state()!=QProcess::NotRunning){
            process.waitForFinished(80);bytes+=process.readAllStandardOutput();process.readAllStandardError();
            if(progress){QFile update(progressPath);if(update.open(QIODevice::ReadOnly)&&update.size()<8192){const auto state=QJsonDocument::fromJson(update.readAll()).object();if(state.value("requestId").toString()==id)progress(state);}}
            if(!active()||elapsed.elapsed()>180000||bytes.size()>4*1024*1024){
                if(!job.Stop())storage->setAutoRemove(false);
                error=QStringLiteral("资料导入已取消、超时或超过容量，请缩小导入范围。");return false;
            }
        }
        bytes+=process.readAllStandardOutput();
        const bool exited=process.exitStatus()==QProcess::NormalExit;
        const int codeValue=process.exitCode();
        if(!job.Stop()){storage->setAutoRemove(false);error=QStringLiteral("资料导入任务尚未退出，未采用本次结果。");return false;}
        if(!active()){error=QStringLiteral("资料或授权已改变，请重新导入。");return false;}
        QJsonParseError parseError;const auto document=QJsonDocument::fromJson(bytes,&parseError);
        if(bytes.size()>4*1024*1024||parseError.error!=QJsonParseError::NoError||!document.isObject()
                ||document.object().value("requestId").toString()!=id){
            error=QStringLiteral("资料导入未返回完整结果。");return false;
        }
        const auto response=document.object();
        if(!exited||codeValue!=0||response.value("status").toString()!="ok"){
            error=CustomerError::Safe(response.value("message").toString(),QStringLiteral("资料导入失败，请重新选择。"));return false;
        }
        if(request.value("action").toString()!="select"){
            const QString parent=QFileInfo(storage->path()).canonicalFilePath()+"/";
            const QString directory=QFileInfo(response.value("directory").toString()).canonicalFilePath();
            if(directory.isEmpty()||!directory.startsWith(parent,Qt::CaseInsensitive)){
                error=QStringLiteral("资料快照位置无效。");return false;
            }
            const auto files=response.value("files").toArray();
            if(files.isEmpty()||files.size()>200){error=QStringLiteral("资料清单无效。");return false;}
            for(const auto& value:files){
                const auto entry=value.toObject();const QFileInfo file(entry.value("path").toString());
                if(!file.isFile()||!file.canonicalFilePath().startsWith(directory+"/",Qt::CaseInsensitive)
                        ||!QRegularExpression("^[a-f0-9]{64}$").match(entry.value("sha256").toString()).hasMatch()){
                    error=QStringLiteral("资料快照清单不完整。");return false;
                }
            }
        }
        result=response;return true;
    }
};
#endif
