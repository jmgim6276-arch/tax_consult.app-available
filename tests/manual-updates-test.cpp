#include "manualupdates.h"
#include "manualupdatefetch.h"
#include <QCoreApplication>
#include <QFile>
#include <QTemporaryDir>
#include <cstdio>

int main(int argc,char** argv) {
    QCoreApplication app(argc,argv);
    if(argc==4) {
        QFile fixture(QString::fromLocal8Bit(argv[1]));
        if(!fixture.open(QIODevice::ReadOnly))return 2;
        ManualUpdates::Release result;
        const bool ok=ManualUpdates::Parse(fixture.readAll(),QUrl(QString::fromLocal8Bit(argv[2])),
                                          QString::fromLocal8Bit(argv[3]),&result);
        std::printf("backend fixture: %s\n",ok?"PASS":"FAIL");return ok?0:3;
    }
    QJsonObject good{{"schemaVersion",1},{"product","caishui-expert"},{"channel","test"},
        {"version","0.4.10.1105"},{"notes","Release notes"},{"downloadUrl","https://updates.example.test/Setup.exe"},
        {"bytes",320000000},{"sha256",QString(64,'a')},{"sourceCommit",QString(40,'b')}};
    const QUrl feed("https://updates.example.test/test/latest.json");ManualUpdates::Release parsed;
    int count=0;
    auto check=[&](bool value,const char* name){++count;if(!value){std::fprintf(stderr,"FAIL: %s\n",name);std::exit(1);}};
    check(ManualUpdates::Parse(QJsonDocument(good).toJson(),feed,"test",&parsed),"valid release");
    check(parsed.bytes==320000000,"exact file size");
    check(ManualUpdates::Compare(parsed.version,"0.4.9.9999")==1,"numeric version order");
    check(ManualUpdates::Compare(parsed.version,parsed.version)==0,"same version");
    check(ManualUpdates::Compare("0.4.2.1104",parsed.version)==-1,"older version");
    for(const auto& value:QStringList{"1.2.3","01.2.3.4","1.2.-1.4","1.2.3.65536","1.2.3.4x","999999999999.2.3.4"})
        check(!ManualUpdates::Version(value),"invalid version");
    auto reject=[&](const char* key,QJsonValue value){auto bad=good;bad[key]=value;check(!ManualUpdates::Parse(QJsonDocument(bad).toJson(),feed,"test",&parsed),key);};
    reject("schemaVersion",2);reject("product","other");reject("channel","stable");reject("version","1.2.3");
    reject("downloadUrl","http://updates.example.test/Setup.exe");reject("downloadUrl","https://other.example.test/Setup.exe");
    reject("downloadUrl","https://user:password@updates.example.test/Setup.exe");reject("downloadUrl","file:///C:/setup.exe");
    reject("sha256",QString(63,'a'));reject("sourceCommit",QString(40,'z'));reject("bytes",0);reject("bytes",1.5);
    reject("bytes",-2);reject("bytes",9.0*1024*1024*1024);reject("notes",QString(4001,'x'));
    check(!ManualUpdates::Parse("not JSON",feed,"test",&parsed),"invalid JSON");
    check(!ManualUpdates::Parse(QByteArray(131073,' '),feed,"test",&parsed),"size limit");
    check(!ManualUpdates::Parse(QJsonDocument(good).toJson(),QUrl("http://updates.example.test/latest.json"),"test",&parsed),"plain HTTP feed");
    using Result=ManualUpdates::CheckResult;
    const auto payload=QJsonDocument(good).toJson();
    check(ManualUpdates::Evaluate(true,200,payload,feed,"test","0.4.7.1111",&parsed)==Result::Available,"new publication");
    check(!parsed.version.isEmpty(),"new offer retained");
    check(ManualUpdates::Evaluate(true,204,{},feed,"test","0.4.7.1111",&parsed)==Result::NoRelease && parsed.version.isEmpty(),"withdraw clears old offer");
    check(ManualUpdates::Evaluate(true,204,payload,feed,"test","0.4.7.1111",&parsed)==Result::Unavailable,"204 cannot contain offer");
    for(int status:{302,403,404,500}) {
        parsed.version="0.4.10.1105";
        check(ManualUpdates::Evaluate(true,status,payload,feed,"test","0.4.7.1111",&parsed)==Result::Unavailable && parsed.version.isEmpty(),"error clears cached offer");
    }
    check(ManualUpdates::Evaluate(false,200,payload,feed,"test","0.4.7.1111",&parsed)==Result::Unavailable,"transport failure");
    check(ManualUpdates::Evaluate(true,200,payload,feed,"test","0.4.10.1105",&parsed)==Result::Current && parsed.version.isEmpty(),"same version no offer");
    check(ManualUpdates::Evaluate(true,200,payload,feed,"test","0.5.0.0",&parsed)==Result::Current && parsed.version.isEmpty(),"no downgrade");
    check(ManualUpdates::Evaluate(true,200,payload,feed,"stable","0.4.7.1111",&parsed)==Result::Unavailable,"channels isolated");
    for(int i=0;i<3;++i){ManualUpdateFetch request(QUrl("https://example.invalid/releases.json"),nullptr);request.start();request.Cancel();check(request.wait(5000),"cancel update request");}
    QTemporaryDir temporary;check(temporary.isValid(),"download test directory");
    const QString target=temporary.path()+"/setup.exe";{QFile f(target);check(f.open(QIODevice::WriteOnly)&&f.write("retained")==8,"existing cache fixture");}
    ManualUpdateFetch download(QUrl("https://example.invalid/setup.exe"),nullptr);
    download.SetDownload(target,128,QString(64,'a'),"2.0.0.1121");download.start();download.Cancel();
    check(download.wait(5000)&&!download.succeeded,"cancel streamed installer download");
    {QFile f(target);check(f.open(QIODevice::ReadOnly)&&f.readAll()=="retained","cancel does not replace existing cache");}
    std::printf("PASS: %d release protocol assertions\n",count);return 0;
}
