#if defined(_WIN32) && (!defined(_WIN32_WINNT) || _WIN32_WINNT < 0x0600)
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0600  // SetFileInformationByHandle
#endif
#include "integratedwordrenderer.h"
#include "reportwordwriter.h"
#include "wordpackagepublish.h"
#include "reportinvoicedetails.h"
#include <QUuid>
#include "wordrenderjob.h"
#include "wordedgeenvironment.h"
#include "wordexporthandoff.h"
#include "wordexportworkspace.h"
#include "wordrenderlocation.h"
#include "wordrendersource.h"
#include "wordbinaryimages.h"
#ifdef SYY_WORD_X64
#include "wordcdpsession.h"
#endif
#include <QTemporaryFile>
#include <QThreadPool>
#include <QRunnable>
#include <cstdio>
#include <new>
#include <cstring>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QProcess>
#include <QRegularExpression>
#include <QSettings>
#include <QTemporaryDir>
#include <QUrl>
#ifdef Q_OS_WIN
#include <windows.h>
#include <winver.h>
#endif

#ifdef Q_OS_WIN
bool ReportInvoiceOutput::remember(const QDir& job,const QDir& parent,
                                   const QList<ReportInvoiceFile>& details) const {
    QJsonArray entries;
    for(int i=0;i<details.size();++i){
        const auto& file=*files[i];
        if(file.handle()<0||file.tempName.isEmpty())return false;
        const auto& id=file.identity;
        if(id.isEmpty())return false;
        entries.append(QJsonObject{{"temp",file.tempName},
            {"dest",details.at(i).name},{"file_id",id},{"bytes",QString::number(file.size())},
            {"sha",QString::fromLatin1(details.at(i).sha)}});
    }
    return WordPublishRecovery::RememberDetails(job,parent,entries);
}
ReportInvoiceOutput::Detail::Detail(const QDir& root)
    : QFile(root.filePath(".invoice-"+QUuid::createUuid().toString().mid(1,36))) {}
bool ReportInvoiceOutput::Detail::start(const std::function<bool()>& active) {
    tempName=QFileInfo(fileName()).fileName();
    if(WordPackagePublish::Open(*this,active)!=WordExportDiagnostics::Ok)return false;
    // While copying there is no completed digest to put in the journal. An
    // unexpected process exit should release even an incomplete scratch file.
    const auto h=reinterpret_cast<HANDLE>(_get_osfhandle(handle()));
    // Windows may report zero hard links once a handle is delete-pending.
    identity=WordPublishRecovery::Identity(h,false);
    deletePending=WordPublishRecovery::Retire(h);
    return true;
}
bool ReportInvoiceOutput::Detail::publish(const QString& destination,const QByteArray& sha,
                                           const std::function<bool()>& active) {
    // Verify the complete, flushed file against the signed-off draft and rename
    // its exclusive handle without replacement. A second process cannot swap
    // a different file in between this operation and retain()/rollback.
    if(deletePending){
        FILE_DISPOSITION_INFO info={FALSE};
        const auto h=reinterpret_cast<HANDLE>(_get_osfhandle(handle()));
        if(!SetFileInformationByHandle(h,FileDispositionInfo,&info,sizeof(info)))return false;
        deletePending=false;
    }
    WordPackageProof proof;proof.bytes=size();proof.sha256=QByteArray::fromHex(sha);
    return WordPackagePublish::Commit(*this,destination,proof,active,[]{return true;})==WordExportDiagnostics::Ok;
}
ReportInvoiceOutput::Detail::~Detail() {
    if(!keep&&isOpen()&&handle()>=0){
        const auto h=reinterpret_cast<HANDLE>(_get_osfhandle(handle()));
        // Never fall back to deleting a filename if safe cleanup fails.
        WordPublishRecovery::Retire(h);
    }
}
#endif

namespace {
QString Digest(const QByteArray& bytes){return QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex());}
}
bool IntegratedWordRenderer::Browser(QString& path,QJsonObject& identity,QString& error){
    const auto env=QProcessEnvironment::systemEnvironment();
    QStringList candidates;const QString configured=env.value("SYY_WORD_BROWSER_PATH");
    if(!configured.isEmpty())candidates<<configured;
    else{
#ifdef Q_OS_WIN
        for(const QString& key:QStringList{
                "HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\msedge.exe",
                "HKEY_LOCAL_MACHINE\\Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\msedge.exe"}){
            QSettings settings(key,QSettings::NativeFormat);candidates<<settings.value(".").toString().remove('"');
        }
#endif
        for(const char* name:{"ProgramFiles(x86)","ProgramFiles","ProgramW6432","LOCALAPPDATA"}){
            const QString root=env.value(name);if(!root.isEmpty())candidates<<QDir(root).filePath("Microsoft/Edge/Application/msedge.exe");
        }
    }
    return FindBrowser(candidates,path,identity,error);
}
namespace {
bool supportedEdge(const QString& path,QJsonObject& identity,QString& error) {
#ifdef Q_OS_WIN
    DWORD ignored=0;const DWORD size=GetFileVersionInfoSizeW(reinterpret_cast<LPCWSTR>(path.utf16()),&ignored);
    if(!size||size>4*1024*1024){error=QStringLiteral("无法核验Word渲染组件身份。");return false;}
    QByteArray bytes(static_cast<int>(size),0);
    if(!GetFileVersionInfoW(reinterpret_cast<LPCWSTR>(path.utf16()),0,size,bytes.data())){error=QStringLiteral("无法核验Word渲染组件身份。");return false;}
    VS_FIXEDFILEINFO* fixed=nullptr;UINT length=0;
    if(!VerQueryValueW(bytes.data(),L"\\",reinterpret_cast<void**>(&fixed),&length)||!fixed){error=QStringLiteral("Word渲染组件版本不可识别。");return false;}
    const int major=HIWORD(fixed->dwFileVersionMS);
    struct Translation { WORD language,codepage; };Translation* languages=nullptr;UINT count=0;
    QString company,product;
    if(VerQueryValueW(bytes.data(),L"\\VarFileInfo\\Translation",reinterpret_cast<void**>(&languages),&count)&&count>=sizeof(Translation)){
        const QString prefix=QString("\\StringFileInfo\\%1%2\\").arg(languages[0].language,4,16,QLatin1Char('0')).arg(languages[0].codepage,4,16,QLatin1Char('0'));
        for(const QString& name:{QString("CompanyName"),QString("ProductName")}){
            const QString query=prefix+name;LPWSTR value=nullptr;UINT chars=0;
            if(VerQueryValueW(bytes.data(),reinterpret_cast<LPCWSTR>(query.utf16()),reinterpret_cast<void**>(&value),&chars)&&value){
                if(name=="CompanyName")company=QString::fromWCharArray(value);else product=QString::fromWCharArray(value);
            }
        }
    }
    if(company!="Microsoft Corporation"||!product.contains("Microsoft Edge")||major<120){error=QStringLiteral("Word渲染组件不是受支持的Microsoft Edge版本；可以生成HTML报告。");return false;}
    const QString version=QString("%1.%2.%3.%4").arg(major).arg(LOWORD(fixed->dwFileVersionMS)).arg(HIWORD(fixed->dwFileVersionLS)).arg(LOWORD(fixed->dwFileVersionLS));
    QFile executable(path);QCryptographicHash digest(QCryptographicHash::Sha256);
    if(!executable.open(QIODevice::ReadOnly)||!digest.addData(&executable)){error=QStringLiteral("无法读取Word渲染组件身份。");return false;}
    identity={{"provider",company},{"product",product},{"version",version},{"sha256",QString::fromLatin1(digest.result().toHex())},{"path",path},{"mode","installed-edge"}};
    return true;
#else
    error=QStringLiteral("本Word渲染组件仅支持Windows。");return false;
#endif
}
}
bool IntegratedWordRenderer::FindBrowser(const QStringList& candidates,QString& path,QJsonObject& identity,QString& error) {
    path.clear();identity={};
    error=QStringLiteral("Word导出需要本机Microsoft Edge，当前未找到可用组件；可以继续生成HTML报告。");
    QStringList tried;
    for(const auto& candidate:candidates){
        const QFileInfo file(candidate);
        if(candidate.isEmpty() || !file.isFile())continue;
        const QString name=file.canonicalFilePath();
        if(name.isEmpty() || tried.contains(name,Qt::CaseInsensitive))continue;
        tried.append(name);
        if(supportedEdge(name,identity,error)){path=name;error.clear();return true;}
    }
    return false;
}
namespace {
using namespace WordExportDiagnostics;
#ifdef SYY_WORD_X64
WordCdpSession& browserSession(){static WordCdpSession session;return session;}
#endif
bool Convert(const QString& html,QByteArray* package,const QString& target,QString& error,
             const std::function<bool()>& active,QJsonObject* evidence,QJsonObject* collectedSnapshot,
             const QJsonArray* nativeAppendix,const std::function<void(Stage)>& stage,Error& failure,const QString& temporaryRoot,
             WordPackageProof* proof=nullptr){
    if(package)package->clear();
    error.clear();if(evidence)*evidence={};
    if(collectedSnapshot)*collectedSnapshot={};
    const QJsonArray sourceTables=nativeAppendix?*nativeAppendix:QJsonArray();
    if(!active||!active()){error=QStringLiteral("Word生成已取消或输入授权已失效。");return false;}
    QString browser;QJsonObject identity;if(!IntegratedWordRenderer::Browser(browser,identity,error)){failure=Browser;return false;}
    QFile resource(":/report-center/word.js"),visuals(":/report-center/word-visuals.js");
    if(!resource.open(QIODevice::ReadOnly)||!visuals.open(QIODevice::ReadOnly)){error=QStringLiteral("Word内容采集组件缺失。");return false;}
    QTemporaryDir staging(QDir(temporaryRoot).filePath("caishui-word-XXXXXX"));
    // The isolated parent cleans the full job after both its worker and Edge are gone.
    if(!target.isEmpty()&&WordExportWorkspace::IsManaged(QDir(temporaryRoot)))staging.setAutoRemove(false);
    if(!staging.isValid()||html.isEmpty()||!WordExportHandoff::HtmlFits(html)){error=QStringLiteral("无法准备Word报告内容。");return false;}
    const QString source=staging.filePath("source.html");
    auto script=resource.readAll();
#ifdef SYY_WORD_X64
    if(!target.isEmpty())script.prepend("window.scmWordBinary=true;\n");
#endif
    if(!PrepareSource(source,html,nativeAppendix!=nullptr,script,visuals.readAll(),error))return false;
    if(stage)stage(Render);
    failure=Conversion;
    QElapsedTimer timer;timer.start();QJsonObject response;
    WordBinaryImages images;WordBinaryImages* imageSource=nullptr;
#ifdef SYY_WORD_X64
    if(!target.isEmpty()){
        bool handshakeTimeout=false;
        if(!browserSession().render(browser,source,QDir(staging.path()),active,handshakeTimeout)){
            if(handshakeTimeout)failure=Timeout;
            return false;
        }
        if(!images.open(staging.filePath("word-parts.dat"),response))return false;
        imageSource=&images;
    }else
#endif
    {
    const QString profile=staging.filePath("profile");
    QProcess process;process.setReadChannel(QProcess::StandardOutput);
    WordRenderJob job(process);if(!job.Prepare(error))return false;
    process.setProcessEnvironment(WordEdgeEnvironment());
    process.start(browser,{"--headless","--no-first-run","--no-default-browser-check","--disable-background-networking","--disable-component-update","--disable-sync","--metrics-recording-only",
        "--host-resolver-rules=MAP * ~NOTFOUND","--force-prefers-reduced-motion","--window-size=1280,900","--virtual-time-budget=20000","--user-data-dir="+profile,"--dump-dom",QUrl::fromLocalFile(source).toString()});
    if(!process.waitForStarted(5000)){error=QStringLiteral("无法启动Word渲染组件。");return false;}
    if(!job.AttachAndResume(error)){if(!job.Stop())staging.setAutoRemove(false);return false;}
    RenderOutput output;
    while(process.state()!=QProcess::NotRunning){
        process.waitForFinished(100);const bool bounded=output.Feed(process.readAllStandardOutput());process.readAllStandardError();
        if(!active()||timer.elapsed()>120000||!bounded){
            if(!job.Stop())staging.setAutoRemove(false);
            if(timer.elapsed()>120000)failure=Timeout;
            error=QStringLiteral("Word渲染已取消、超时或超过支持范围。");return false;
        }
    }
    const bool bounded=output.Feed(process.readAllStandardOutput());
    if(!job.Stop()){staging.setAutoRemove(false);error=QStringLiteral("Word渲染任务尚未完成回收，未保存报告。");return false;}
    if(process.exitStatus()!=QProcess::NormalExit||process.exitCode()!=0||!bounded){error=QStringLiteral("Word渲染组件运行失败。");return false;}
    QByteArray payload;
    if(!output.Decode(payload)){error=QStringLiteral("Word渲染未返回完整内容或响应无效。");return false;}
    QJsonParseError jsonError;response=QJsonDocument::fromJson(payload,&jsonError).object();
    if(jsonError.error!=QJsonParseError::NoError)return false;
    }
    if(response.value("status").toString()!="ok"){
        const auto reason=response.value("reason").toString();
        if(reason=="snapshot_schema")failure=SnapshotSchema;
        else if(reason=="section_limit")failure=SectionLimit;
        else if(reason=="template_missing")failure=TemplateMissing;
        else if(reason=="table_limit")failure=TableLimit;
        else if(reason=="image_limit")failure=ImageLimit;
        else if(reason=="body_limit")failure=BodyLimit;
        error=response.value("message").toString(QStringLiteral("Word内容采集失败。"));return false;
    }
    if(!active()){error=QStringLiteral("Word内容或授权已失效。");return false;}
    auto snapshot=response.value("snapshot").toObject();
    if(nativeAppendix){
        auto sections=snapshot.value("sections").toArray();bool replaced=false;
        for(int i=0;i<sections.size();++i){auto section=sections[i].toObject();if(section.value("id").toString()=="appendix"){
            if(replaced){error=QStringLiteral("Word附件章节重复，未保存。");return false;}
            section["blocks"]=sourceTables;section["nativeSource"]=true;sections[i]=section;replaced=true;
        }}
        if(!replaced){error=QStringLiteral("Word附件章节未能接收原表，未保存。");return false;}
        int tables=0,cells=0;for(const auto& value:sourceTables){const auto block=value.toObject();if(block.value("kind").toString()=="table"){
            const auto rows=block.value("rows").toArray();int columns=0;for(const auto& row:rows)columns=qMax(columns,row.toArray().size());++tables;cells+=rows.size()*columns;
        }}
        snapshot["sections"]=sections;auto audit=snapshot.value("audit").toObject();audit["nativeAppendixDirect"]=true;
        audit["nativeAppendixTables"]=tables;audit["nativeAppendixCells"]=cells;
        audit["tables"]=audit.value("tables").toInt()+tables;audit["cells"]=audit.value("cells").toInt()+cells;snapshot["audit"]=audit;
    }
    if(stage)stage(Package);
    failure=InvalidPackage;
    const bool written=package ? ReportWordWriter::Build(snapshot,*package,error)
                               : ReportWordWriter::WriteFile(snapshot,target,error,proof,imageSource,&failure);
    if(!written)return false;
    if(!active()){failure=Cancelled;if(package)package->clear();error=QStringLiteral("Word内容或授权已失效，未保存。");return false;}
    if(collectedSnapshot)*collectedSnapshot=snapshot;
    if(evidence&&package)*evidence={{"browser",identity},{"htmlSha256",Digest(html.toUtf8())},{"snapshotSha256",Digest(QJsonDocument(snapshot).toJson(QJsonDocument::Compact))},
        {"packageSha256",Digest(*package)},{"audit",snapshot.value("audit")},{"milliseconds",static_cast<double>(timer.elapsed())}};
    return true;
}
}
bool IntegratedWordRenderer::Build(const QString& html,QByteArray& package,QString& error,const std::function<bool()>& active,QJsonObject* evidence,QJsonObject* collectedSnapshot,const QJsonArray* nativeAppendix) {
    WordExportDiagnostics::Error code=WordExportDiagnostics::Conversion;
    return Convert(html,&package,QString(),error,active,evidence,collectedSnapshot,nativeAppendix,{},code,QDir::tempPath());
}

bool IntegratedWordRenderer::IsWorker(int argc,char** argv) {
    return argc==2 && std::strcmp(argv[1],"--word-export-worker")==0;
}
static int RunExportWorker(const QByteArray& received) {
    namespace D=WordExportDiagnostics;
#ifdef Q_OS_WIN
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX|SEM_NOOPENFILEERRORBOX);
#endif
    try{
        // No argument or environment switch can point the worker at original customer files.
        const auto token=QString::fromLatin1(received.trimmed());
        if(!QRegularExpression("^caishui-export-(?:[0-9a-f]{32}-)?[A-Za-z0-9]{6}$").match(token).hasMatch())return D::Input;
        const QDir temp(QFileInfo(QDir::tempPath()).canonicalFilePath());
        const QFileInfo jobDirectory(temp.filePath(token));
        if(jobDirectory.canonicalFilePath()!=jobDirectory.absoluteFilePath()||!jobDirectory.isDir())return D::Input;
        const QDir job(jobDirectory.absoluteFilePath());
        QString html,error;QJsonArray appendix;bool hasAppendix=false;
        if(!WordExportHandoff::Load(job,html,appendix,hasAppendix))return D::Input;
        QFile::remove(job.filePath("input.u16"));
        if(hasAppendix)QFile::remove(job.filePath("appendix.dat"));
        auto progress=[](D::Stage stage){
            std::fputc(stage==D::Package?'P':'R',stdout);std::fflush(stdout);
        };
        D::Error code=D::Input;
        WordPackageProof proof;
        const bool ok=Convert(html,nullptr,job.filePath("ready.docx"),error,[]{return true;},nullptr,nullptr,
                              hasAppendix?&appendix:nullptr,progress,code,job.absolutePath(),&proof);
        if (!ok) return code==D::Ok ? D::InvalidPackage : code;
        const QByteArray receipt='!'+QByteArray::number(proof.bytes)+':'+proof.sha256.toHex()+'\n';
        return std::fwrite(receipt.constData(),1,receipt.size(),stdout)==size_t(receipt.size()) && !std::fflush(stdout)
               ? D::Ok : D::WorkerExit;
    }catch(const std::bad_alloc&){return D::Memory;}
    catch(...){return D::Conversion;}
}
int IntegratedWordRenderer::RunWorker() {
    QFile input;if(!input.open(stdin,QIODevice::ReadOnly))return WordExportDiagnostics::Input;
    return ReplyWorker(input.readLine(128));
}
#ifdef SYY_WORD_X64
void IntegratedWordRenderer::CloseSession(){browserSession().close();}
#endif
int IntegratedWordRenderer::ReplyWorker(const QByteArray& request) {
    const int code=RunExportWorker(request);
    // A CRT abort can exit with 3, the same number as our browser error.
    // Only intentional returns send an explicit error on the private pipe.
    if(code!=WordExportDiagnostics::Ok){
        std::fprintf(stdout,"E%d\n",code);
        std::fflush(stdout);
    }
    return code;
}
void IntegratedWordRenderer::QueueRecovery() {
#ifdef Q_OS_WIN
    class RecoverExports final : public QRunnable {
        void run() override {
            try {
                WordRenderLocation location(QDir::tempPath(),false);
                auto roots=location.alternateCleanupRoots();
                if(!location.path().isEmpty()) roots.prepend(location.path());
                for(const QString& path:roots) WordExportWorkspace::Reap(QDir(path));
            } catch(...) { /* A later launch or export can retry the owned tickets. */ }
        }
    };
    QThreadPool::globalInstance()->start(new RecoverExports);
#endif
}
// One retry budget shared by a failed private workspace and the handoff.
// Only the parent chooses trusted roots. No stage can provide an arbitrary path.
struct WordRetry {
    bool retry=false;
    QString failedRoot;
};
static bool PublishOnce(const QString& html,const QJsonArray* appendix,const QString& destination,
                        const std::function<bool()>& active,const std::function<bool()>& mayCommit,
                        const IntegratedWordRenderer::PrepareDetails& prepareDetails,
                        const QString& failedRoot,WordRetry* retry) {
    namespace D=WordExportDiagnostics;
    QElapsedTimer elapsed;elapsed.start();D::Stage stage=D::Prepare;
    auto fail=[&](D::Error code){D::Record(stage,elapsed.elapsed(),code);return false;};
    auto advance=[&](D::Stage next){if(next>stage){D::Record(stage,elapsed.restart(),D::Ok);stage=next;}};
    try{
        WordRenderLocation location(QDir::tempPath(),true,failedRoot);
        if (location.path().isEmpty()) return fail(D::Storage);
        for (const auto& previous : location.alternateCleanupRoots())
            WordExportWorkspace::Reap(QDir(previous));
        WordExportWorkspace workspace(location.path());
        if(!workspace.isValid())return fail(D::Storage);
        QDir job(workspace.path());
        if(!WordExportHandoff::Save(job,html,appendix,active))return fail(active()?D::Storage:D::Cancelled);
        QProcess worker;worker.setWorkingDirectory(QCoreApplication::applicationDirPath());
        if (location.usesPrivateFallback()) {
            auto environment = QProcessEnvironment::systemEnvironment();
            environment.insert("TEMP", location.path());
            environment.insert("TMP", location.path());
            worker.setProcessEnvironment(environment);
        }
        worker.setStandardErrorFile(QProcess::nullDevice());
        WordRenderJob tree(worker);QString ignored;
        if(!tree.Prepare(ignored))return fail(D::WorkerStart);
        worker.start(QCoreApplication::applicationFilePath(),{"--word-export-worker"});
        if(!worker.waitForStarted(5000)||!tree.AttachAndResume(ignored))return fail(D::WorkerStart);
        QByteArray message=job.dirName().toLatin1()+'\n';
        if(worker.write(message)!=message.size())return fail(D::WorkerStart);
        worker.closeWriteChannel();
        QElapsedTimer total;total.start();
        QByteArray control;
        auto collect=[&]{
            if(worker.bytesAvailable()>100-control.size())return false;
            const QByteArray latest=worker.read(101-control.size());
            control+=latest;
            if(control.size()>100)return false;
            for(char value:latest){
                if(value=='R')advance(D::Render);
                if(value=='P')advance(D::Package);
            }
            return true;
        };
        do{
            worker.waitForFinished(100);
            if(!collect())return fail(D::ReceiptInvalid);
            if(!active())return fail(D::Cancelled);
            if(total.elapsed()>300000)return fail(D::Timeout);
        }while(worker.state()!=QProcess::NotRunning);
        if(!collect())return fail(D::ReceiptInvalid);
        if(!tree.Stop()||worker.exitStatus()!=QProcess::NormalExit)return fail(D::WorkerExit);
        if(worker.exitCode()!=D::Ok){
            const int code=worker.exitCode();
            const auto reported=QRegularExpression(QStringLiteral("\\A(?:RP|R)?E([1-9][0-9]?)\\r?\\n\\z"))
                                .match(QString::fromLatin1(control));
            if(!reported.hasMatch() || reported.captured(1).toInt()!=code || code<=D::Ok
                    || (code>D::OpenFailed && !(D::PackageFailure(code) && stage==D::Package)
                                           && !(D::RenderFailure(code) && stage==D::Render))
                    || (code==D::Browser && stage!=D::Prepare))return fail(D::WorkerExit);
            const auto reason=static_cast<D::Error>(code);
            if(retry && D::CanRestage(reason)){
                retry->retry=true;
                retry->failedRoot=location.path();
            }
            return fail(reason);
        }
        advance(D::Publish);
        // Stage bytes are followed by one size and SHA-256 from the child.
        const auto match=QRegularExpression(QStringLiteral("\\ARP!([1-9][0-9]{0,18}):([0-9a-f]{64})\\r?\\n\\z"))
                        .match(QString::fromLatin1(control));
        if(!match.hasMatch())return fail(D::ReceiptInvalid);
        WordPackageProof proof;
        proof.bytes=match.captured(1).toLongLong();
        proof.sha256=QByteArray::fromHex(match.captured(2).toLatin1());
        QFile verified(job.filePath("ready.docx"));
#ifdef Q_OS_WIN
        const QString prefix=WordPublishRecovery::Prefix(job);
#else
        const QString prefix=QStringLiteral(".word-publish-");
#endif
        QTemporaryDir pending(QFileInfo(destination).absoluteDir().filePath(prefix+"XXXXXX"));
        if(!pending.isValid())return fail(D::Storage);
        QFile output(pending.filePath("report.part"));
        const auto reading=WordPackagePublish::OpenCompleted(verified,active);
        if(reading!=D::Ok){
            if(retry && (reading==D::SharingViolation || reading==D::LockViolation))retry->retry=true;
            return fail(reading);
        }
        if(proof.bytes<=0||verified.size()!=proof.bytes)return fail(D::InvalidPackage);
        const auto opened=WordPackagePublish::Open(output,active);
        if(opened!=D::Ok)return fail(opened);
#ifdef Q_OS_WIN
        // The private job lease now owns cleanup on both volumes, even if
        // the main process dies before its destructors run.
        const auto registered=WordPublishRecovery::Remember(job,QDir(pending.path()),output);
        if(registered==WordPublishRecovery::Registration::Failed)return fail(D::Storage);
        // Volumes without a stable file ID retain normal scoped cleanup; no
        // subsequent process may delete a same-named file without identity.
        if(registered==WordPublishRecovery::Registration::Recorded) pending.setAutoRemove(false);
#endif
        QByteArray buffer(256*1024,0);
        qint64 copied=0;
        while(copied<proof.bytes){
            if(!active())return fail(D::Cancelled);
            const qint64 n=verified.read(buffer.data(),qMin<qint64>(buffer.size(),proof.bytes-copied));
            if(n<=0||output.write(buffer.constData(),n)!=n)return fail(D::Storage);
            copied+=n;
        }
        if(verified.size()!=proof.bytes||verified.pos()!=proof.bytes||output.pos()!=proof.bytes)return fail(D::InvalidPackage);
        ReportInvoiceOutput outputDetails;
        const QDir* journal=nullptr;
#ifdef Q_OS_WIN
        if(registered==WordPublishRecovery::Registration::Recorded)journal=&job;
#endif
        bool detailsReady=false,detailsFailed=false;
        const auto finalize=[&]{
            if(!mayCommit())return false;
            if(!prepareDetails || detailsReady)return true;
            detailsReady=prepareDetails(outputDetails,journal);
            detailsFailed=!detailsReady;
            return detailsReady && mayCommit();
        };
        const D::Error committed=WordPackagePublish::Commit(output,destination,proof,active,finalize);
        if(committed!=D::Ok)return fail(detailsFailed&&active()?D::Storage:committed);
        outputDetails.retain();
        D::Record(stage,elapsed.elapsed(),D::Ok);
        return true;
    }catch(const std::bad_alloc&){return fail(D::Memory);}
    catch(...){return fail(D::Conversion);}
}

bool IntegratedWordRenderer::Publish(const QString& html,const QJsonArray* appendix,const QString& destination,
                                     const std::function<bool()>& active,const std::function<bool()>& mayCommit,
                                     const IntegratedWordRenderer::PrepareDetails& prepareDetails) {
    WordRetry retry;
    if(PublishOnce(html,appendix,destination,active,mayCommit,prepareDetails,{},&retry))return true;
    if(!retry.retry)return false;
    if(!active() || !mayCommit()){
        WordExportDiagnostics::Record(WordExportDiagnostics::Publish,0,WordExportDiagnostics::Cancelled);
        return false;
    }
    return PublishOnce(html,appendix,destination,active,mayCommit,prepareDetails,retry.failedRoot,nullptr);
}
