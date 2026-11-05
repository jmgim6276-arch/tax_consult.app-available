#include "manualupdates.h"
#include "manualupdatefetch.h"
#include <QCoreApplication>
#include <cstdio>

int main(int argc,char** argv) {
    QCoreApplication app(argc,argv);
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
    for(int i=0;i<3;++i){ManualUpdateFetch request(QUrl("https://example.invalid/releases.json"),nullptr);request.start();request.Cancel();check(request.wait(5000),"cancel update request");}
    std::printf("PASS: %d release protocol assertions\n",count);return 0;
}
