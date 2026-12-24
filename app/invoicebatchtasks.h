#pragma once
#include "pdfhelperpaths.h"
#include "customermessage.h"
#include "workauthorization.h"
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QProcessEnvironment>
#include <QTemporaryDir>
#include <QTimer>
#include <QThread>
#include <QUuid>
#include <QDateTime>
#include <QDebug>
#include <functional>
#include <memory>
#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

class InvoiceBatchTasks : public QObject {
public:
    explicit InvoiceBatchTasks(QObject* parent) : QObject(parent) {}
    ~InvoiceBatchTasks() { Cancel(); }
    bool Busy() const { return process != nullptr; }
    void Cancel() {
        ++generation;
        if (process) { process->disconnect(this); process->kill(); process->waitForFinished(1000); process->deleteLater(); process=nullptr; }
        if(CloseJob()) Cleanup();
        else PreserveDiagnostics();
    }
    void SetRuntime(const QString& path) { runtime=path; }
    void Start(QJsonObject request, WorkAuthorization* auth, const std::function<bool()>& current,
        const std::function<void(const QJsonObject&,const QString&)>& done,
        const std::function<void(const QString&)>& failed) {
        Cancel(); const quint64 id=generation;
        if (!auth || !auth->Allows("purchase-sales-invoices") || !current()) { failed(QStringLiteral("当前账号未授权票据处理。")); return; }
        const quint64 revision=auth->Revision();
        auto valid=[this,id,auth,revision,current] { return id==generation && current() && auth->Allows("purchase-sales-invoices") && auth->Revision()==revision; };
        const QDir base(runtime.isEmpty()?QCoreApplication::applicationDirPath():runtime);
        const QString python=base.filePath("runtime/python/python.exe");
        if (!QFileInfo::exists(python)) { failed(QStringLiteral("票据运行组件缺失，请使用完整安装包。")); return; }
        const QString folder=request.value("destinationDirectory").toString();
        temp.reset(folder.isEmpty()?new QTemporaryDir:new QTemporaryDir(QDir(folder).filePath(".invoicebatch-XXXXXX")));
        if (!temp->isValid()) { temp.reset(); failed(QStringLiteral("无法创建临时目录，请选择可写文件夹。")); return; }
        for (const QString& file : {QString("invoicebatch_worker.py"),QString("invoicebatch_model.py"),QString("invoicebatch_export.py"),QString("invoicebatch_reimbursement.py"),QString("invoicebatch_images.py"),QString("invoicebatch_ofd.py")}) {
            if (!QFile::copy(":/invoicebatch/"+file,temp->filePath(file))) { Cancel(); failed(QStringLiteral("票据处理组件缺失，请重新安装税参谋。")); return; }
        }
        if (request.value("operation").toString() == "ofd" &&
                !QFile::copy(":/invoicebatch/ScmOfdBatch.class", temp->filePath("ScmOfdBatch.class"))) {
            Cancel(); failed(QStringLiteral("OFD批量组件缺失。")); return;
        }
        const QString output=temp->filePath("output");QDir().mkpath(output);
        request.insert("schemaVersion",1);request.insert("requestId",QString::number(id));request.insert("outputDirectory",output);
        const QDir helpers = PdfHelperPaths::Directory(base);
        const QString parser = helpers.filePath("pdf-parser.exe");
        request.insert("batchParser", helpers == base ? QCoreApplication::applicationFilePath() : parser);
        request.insert("parser",parser);request.insert("runtimeDirectory",base.absolutePath());
        request.insert("pdfWorker",helpers.filePath("invoice-processing-pdf-worker.exe"));
        process=new QProcess(this);auto* child=process;
        auto env=QProcessEnvironment::systemEnvironment();env.remove("PYTHONPATH");env.remove("PYTHONHOME");env.insert("PYTHONDONTWRITEBYTECODE","1");child->setProcessEnvironment(env);
        connect(child,&QProcess::started,this,[this,child,request,failed] {
#ifdef Q_OS_WIN
            job=CreateJobObjectW(nullptr,nullptr);
            JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits={};limits.BasicLimitInformation.LimitFlags=JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
            HANDLE handle=OpenProcess(PROCESS_SET_QUOTA|PROCESS_TERMINATE,FALSE,DWORD(child->processId()));
            const bool assigned=job && handle && SetInformationJobObject(job,JobObjectExtendedLimitInformation,&limits,sizeof(limits)) && AssignProcessToJobObject(job,handle);
            if(handle)CloseHandle(handle);
            if(!assigned){Cancel();failed(QStringLiteral("无法启动票据处理，请重试。若仍无法启动，请联系客服。"));return;}
#endif
            child->write(QJsonDocument(request).toJson(QJsonDocument::Compact));child->closeWriteChannel();
        });
        connect(child,&QProcess::readyReadStandardError,this,[child] { child->readAllStandardError(); });
        connect(child,&QProcess::errorOccurred,this,[this,id,failed](QProcess::ProcessError e) { if(id==generation && e==QProcess::FailedToStart){Cancel();failed(QStringLiteral("票据组件无法启动。"));} });
        connect(child,static_cast<void(QProcess::*)(int,QProcess::ExitStatus)>(&QProcess::finished),this,
            [this,child,id,request,output,folder,valid,done,failed](int code,QProcess::ExitStatus status) {
                if(id!=generation || child!=process)return;
                const QByteArray data=child->readAllStandardOutput();child->deleteLater();process=nullptr;
                if(!CloseJob()) {
                    PreserveDiagnostics();
                    failed(QStringLiteral("票据任务未能正常结束，文件未保存。请关闭税参谋后再试。"));
                    return;
                }
                const QJsonObject result=QJsonDocument::fromJson(data).object();
                QString error;
                if(!valid())error=QStringLiteral("任务或授权已变化，未发布输出。");
                else if(status!=QProcess::NormalExit || result.value("requestId").toString()!=QString::number(id))
                    error=QStringLiteral("票据处理未完成，请重新选择文件后重试。");
                else if(code || !result.value("ok").toBool())
                    error=CustomerError::Safe(result.value("error").toString(), QStringLiteral("票据处理失败，请检查文件是否完整后重试。"));
                QString opened;
                if(error.isEmpty() && request.value("operation").toString()!="recognize") {
                    for(const auto& value:request.value("inputs").toArray()) {
                        const auto input=value.toObject();QFile file(input.value("path").toString());QCryptographicHash hash(QCryptographicHash::Sha256);
                        if(!file.open(QIODevice::ReadOnly)||!hash.addData(&file)||QString::fromLatin1(hash.result().toHex())!=input.value("sha256").toString()){error=QStringLiteral("来源文件已变化，未发布输出。");break;}
                    }
                    const QJsonArray outputs=result.value("outputs").toArray();
                    if(outputs.isEmpty())error=QStringLiteral("没有生成有效输出。");
                    for(const auto& value:outputs) {
                        const QString name=value.toString();QFileInfo file(QDir(output).filePath(name));
                        if(name.isEmpty()||name.contains('/')||name.contains('\\')||name==".."||file.isSymLink()||!file.isFile()||file.size()==0){error=QStringLiteral("输出文件检查失败。");break;}
                    }
                    const QString target=QDir(folder).filePath(QStringLiteral("票据处理_%1_%2").arg(QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss")).arg(QUuid::createUuid().toString().mid(1,8)));
                    const QString entry=result.value("open").toString();
                    if(!entry.isEmpty()&&!outputs.contains(entry))error=QStringLiteral("结果查看入口无效。");
                    if(error.isEmpty() && valid() && QDir().rename(output,target))opened=entry.isEmpty()?target:QDir(target).filePath(entry);
                    else if(error.isEmpty())error=QStringLiteral("保存失败或任务已变化，未发布输出。");
                }
                Cleanup();if(error.isEmpty())done(result,opened);else failed(error);
            });
        auto* timer=new QTimer(child);timer->setInterval(100);
        connect(timer,&QTimer::timeout,this,[this,id,valid,failed] { if(id==generation && process && !valid()){Cancel();failed(QStringLiteral("任务或授权已变化，已取消处理。"));} });timer->start();
        QTimer::singleShot(300000,this,[this,id,failed]{if(id==generation && process){Cancel();failed(QStringLiteral("票据处理超时，请减少本次处理的文件数量后重试。"));}});
        child->start(python,QStringList()<<"-B"<<temp->filePath("invoicebatch_worker.py"));
    }
private:
    void PreserveDiagnostics() {
        if(temp)temp->setAutoRemove(false);
        temp.reset();
        CustomerError::Record(CustomerError::Problem::Internal);
    }
    void Cleanup() {
        if(temp && temp->isValid()) {
            // Windows can retain a short-lived file handle after the job exits.
            // Retry only this job's QTemporaryDir, never the user's destination.
            const QString path=temp->path();
            for(int attempt=0;attempt<50;++attempt) {
                if(!QFileInfo::exists(path)||QDir(path).removeRecursively()){temp->setAutoRemove(false);break;}
                QThread::msleep(20);
            }
            if(QFileInfo::exists(path)){PreserveDiagnostics();return;}
        }
        temp.reset();
    }
    bool CloseJob() {
#ifdef Q_OS_WIN
        if(job){
            TerminateJobObject(job,1);const DWORD start=GetTickCount();
            JOBOBJECT_BASIC_ACCOUNTING_INFORMATION accounting={};
            bool stopped=false;
            do {
                if(!QueryInformationJobObject(job,JobObjectBasicAccountingInformation,&accounting,sizeof(accounting),nullptr))break;
                if(!accounting.ActiveProcesses){stopped=true;break;}
                Sleep(5);
            } while(DWORD(GetTickCount()-start)<1000);
            CloseHandle(job);job=nullptr;
            return stopped;
        }
#endif
        return true;
    }
#ifdef Q_OS_WIN
    HANDLE job=nullptr;
#endif
    QString runtime;
    QProcess* process=nullptr;
    quint64 generation=0;
    std::unique_ptr<QTemporaryDir> temp;
};
