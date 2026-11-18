#include "manualupdatefetch.h"
#include <QCoreApplication>
#include <QFile>
#include <cstdio>
int main(int argc,char**argv){
 QCoreApplication app(argc,argv);const auto args=app.arguments();if(args.size()!=4)return 2;
 const QUrl feed(args[1]);ManualUpdateFetch check(feed,nullptr);check.start();
 if(!check.wait(90000)){check.Cancel();check.wait();return 3;}
 ManualUpdates::Release release;
 if(!check.succeeded||check.statusCode!=200||!ManualUpdates::Parse(check.bytes,feed,args[2],&release))return 4;
 ManualUpdateFetch fetch(release.download,nullptr);fetch.SetDownload(args[3],release.bytes,release.sha256,release.version);fetch.start();
 if(!fetch.wait(31*60*1000)){fetch.Cancel();fetch.wait();return 5;}
 std::printf("download status=%d verified=%d bytes=%lld\n",fetch.statusCode,fetch.succeeded?1:0,release.bytes);
 return fetch.succeeded?0:6;
}
