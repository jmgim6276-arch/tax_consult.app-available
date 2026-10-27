#include "integratedwordrenderer.h"
#include "reportwordwriter.h"
#include "wordrenderjob.h"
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
#include <QXmlStreamReader>
#ifdef Q_OS_WIN
#include <windows.h>
#include <winver.h>
#endif

namespace {
QString Digest(const QByteArray& bytes){return QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex());}
}
bool IntegratedWordRenderer::Browser(QString& path,QJsonObject& identity,QString& error){
    path.clear();identity={};error.clear();
    QStringList candidates;const QString configured=QString::fromLocal8Bit(qgetenv("SYY_WORD_BROWSER_PATH"));
    if(!configured.isEmpty())candidates<<configured;
    else{
#ifdef Q_OS_WIN
        for(const QString& key:QStringList{
                "HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\msedge.exe",
                "HKEY_LOCAL_MACHINE\\Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\msedge.exe"}){
            QSettings settings(key,QSettings::NativeFormat);candidates<<settings.value(".").toString().remove('"');
        }
#endif
        for(const char* name:{"ProgramFiles(x86)","ProgramFiles","LOCALAPPDATA"}){
            const QString root=QString::fromLocal8Bit(qgetenv(name));if(!root.isEmpty())candidates<<QDir(root).filePath("Microsoft/Edge/Application/msedge.exe");
        }
    }
    for(const auto& candidate:candidates)if(QFileInfo(candidate).isFile()){path=QFileInfo(candidate).canonicalFilePath();break;}
    if(path.isEmpty()){error=QStringLiteral("Word导出需要本机Microsoft Edge，当前未找到可用组件；可以继续生成HTML报告。");return false;}
#ifdef Q_OS_WIN
    DWORD ignored=0;const DWORD size=GetFileVersionInfoSizeW(reinterpret_cast<LPCWSTR>(path.utf16()),&ignored);
    QByteArray bytes(static_cast<int>(size),0);
    if(!size||size>4*1024*1024||!GetFileVersionInfoW(reinterpret_cast<LPCWSTR>(path.utf16()),0,size,bytes.data())){error=QStringLiteral("无法核验Word渲染组件身份。");return false;}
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
bool IntegratedWordRenderer::Build(const QString& html,QByteArray& package,QString& error,const std::function<bool()>& active,QJsonObject* evidence,QJsonObject* collectedSnapshot,const QJsonArray* nativeAppendix){
    package.clear();error.clear();if(evidence)*evidence={};
    if(collectedSnapshot)*collectedSnapshot={};
    const QJsonArray sourceTables=nativeAppendix?*nativeAppendix:QJsonArray();
    if(!active||!active()){error=QStringLiteral("Word生成已取消或输入授权已失效。");return false;}
    QString browser;QJsonObject identity;if(!Browser(browser,identity,error))return false;
    QFile resource(":/report-center/word.js"),visuals(":/report-center/word-visuals.js");
    if(!resource.open(QIODevice::ReadOnly)||!visuals.open(QIODevice::ReadOnly)){error=QStringLiteral("Word内容采集组件缺失。");return false;}
    QTemporaryDir staging(QDir::tempPath()+"/caishui-word-XXXXXX");
    if(!staging.isValid()||html.isEmpty()||html.toUtf8().size()>128*1024*1024){error=QStringLiteral("无法准备Word报告内容。");return false;}
    QString document=html;
    // The only frames supported by the report format are inline chapter srcdoc.
    // CSP's file-origin 'self' is not a filesystem sandbox: reject URL frames
    // before launching the renderer rather than relying on that interpretation.
    QRegularExpression frames("<iframe\\b([^>]*)>",QRegularExpression::CaseInsensitiveOption);
    auto frameMatches=frames.globalMatch(document);
    while(frameMatches.hasNext()){
        const QString attributes=frameMatches.next().captured(1);
        QXmlStreamReader frame("<iframe "+attributes+"/>");
        if(!frame.readNextStartElement()||!frame.attributes().hasAttribute("srcdoc")||frame.attributes().hasAttribute("src")){
            error=QStringLiteral("Word输入包含外部框架资源，未启动转换。");return false;
        }
    }
    if(nativeAppendix){
        const QRegularExpression chapter("<section\\b(?=[^>]*\\bdata-report-key=['\"]appendix['\"])[^>]*>[\\s\\S]*?</section\\s*>",QRegularExpression::CaseInsensitiveOption);
        const auto match=chapter.match(document);
        if(!match.hasMatch()){error=QStringLiteral("Word附件章节缺失，未使用HTML转写替代。");return false;}
        QString wrapper=match.captured(0);
        wrapper.remove(QRegularExpression("<iframe\\b[^>]*>[\\s\\S]*?</iframe\\s*>",QRegularExpression::CaseInsensitiveOption));
        document.replace(match.capturedStart(),match.capturedLength(),wrapper);
    }
    const QString policy=QStringLiteral("<meta http-equiv=\"Content-Security-Policy\" content=\"default-src 'none'; script-src data: 'unsafe-inline' 'unsafe-eval'; style-src data: 'unsafe-inline'; img-src data:; font-src data:; frame-src 'self' data:; connect-src 'none'\">");
    if(!document.contains("<head>")||!document.contains("</body>")){error=QStringLiteral("Word输入不是有效的综合报告。");return false;}
    document.insert(document.indexOf("<head>")+6,policy);
    document.insert(document.lastIndexOf("</body>"),"<script>"+QString::fromUtf8(visuals.readAll())+"</script><script>"+QString::fromUtf8(resource.readAll())+"</script>");
    const QString source=staging.filePath("source.html");QFile file(source);
    const QByteArray sourceBytes=document.toUtf8();
    if(!file.open(QIODevice::WriteOnly)||file.write(sourceBytes)!=sourceBytes.size()){error=QStringLiteral("无法写入Word临时内容。");return false;}file.close();document.clear();
    const QString profile=staging.filePath("profile");
    QProcess process;process.setReadChannel(QProcess::StandardOutput);
    WordRenderJob job(process);if(!job.Prepare(error))return false;
    process.start(browser,{"--headless","--no-first-run","--no-default-browser-check","--disable-background-networking","--disable-component-update","--disable-sync","--metrics-recording-only",
        "--host-resolver-rules=MAP * ~NOTFOUND","--force-prefers-reduced-motion","--window-size=1280,900","--virtual-time-budget=20000","--user-data-dir="+profile,"--dump-dom",QUrl::fromLocalFile(source).toString()});
    if(!process.waitForStarted(5000)){error=QStringLiteral("无法启动Word渲染组件。");return false;}
    if(!job.AttachAndResume(error)){if(!job.Stop())staging.setAutoRemove(false);return false;}
    QElapsedTimer timer;timer.start();QByteArray output;
    while(process.state()!=QProcess::NotRunning){
        process.waitForFinished(100);output+=process.readAllStandardOutput();process.readAllStandardError();
        if(!active()||timer.elapsed()>120000||output.size()>160*1024*1024){
            if(!job.Stop())staging.setAutoRemove(false);
            error=QStringLiteral("Word渲染已取消、超时或超过支持范围。");return false;
        }
    }
    output+=process.readAllStandardOutput();
    if(!job.Stop()){staging.setAutoRemove(false);error=QStringLiteral("Word渲染任务尚未完成回收，未保存报告。");return false;}
    if(process.exitStatus()!=QProcess::NormalExit||process.exitCode()!=0||output.size()>160*1024*1024){error=QStringLiteral("Word渲染组件运行失败。");return false;}
    const QByteArray marker="<pre id=\"report-word-result\">";const int start=output.indexOf(marker),end=start<0?-1:output.indexOf("</pre>",start);
    if(start<0||end<0){error=QStringLiteral("Word渲染未返回完整内容，请检查Edge版本或稍后重试。");return false;}
    const QByteArray encoded=output.mid(start+marker.size(),end-start-marker.size());
    if(encoded.size()>128*1024*1024||!QRegularExpression("^[A-Za-z0-9+/]*={0,2}$").match(QString::fromLatin1(encoded)).hasMatch()){error=QStringLiteral("Word渲染响应无效或超限。");return false;}
    const QByteArray payload=QByteArray::fromBase64(encoded);output.clear();
    QJsonParseError jsonError;const QJsonObject response=QJsonDocument::fromJson(payload,&jsonError).object();
    if(jsonError.error!=QJsonParseError::NoError||response.value("status").toString()!="ok"){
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
    if(!ReportWordWriter::Build(snapshot,package,error))return false;
    if(!active()){package.clear();error=QStringLiteral("Word内容或授权已失效，未保存。");return false;}
    if(collectedSnapshot)*collectedSnapshot=snapshot;
    if(evidence)*evidence={{"browser",identity},{"htmlSha256",Digest(html.toUtf8())},{"snapshotSha256",Digest(QJsonDocument(snapshot).toJson(QJsonDocument::Compact))},
        {"packageSha256",Digest(package)},{"audit",snapshot.value("audit")},{"milliseconds",static_cast<double>(timer.elapsed())}};
    return true;
}
