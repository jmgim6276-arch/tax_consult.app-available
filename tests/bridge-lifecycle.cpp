// Test exercise for the Windows bridge worker using a versioned installer fixture and D-local registration.
#include "../app/bridgeupdate.cpp"
#include <QTemporaryDir>
#include <QThread>
#include <QCoreApplication>

namespace {
Offer publication;
Result newRelease(const QString&,Offer& out) {out=publication;return Ready;}
Result withdrawn(const QString&,Offer&) {return Current;}
bool write(const QString& path,const QByteArray& data) {
    QFile f(path);return f.open(QIODevice::WriteOnly) && f.write(data)==data.size();
}
int worker(const QStringList& args,const QDir& root) {
    if(!QFileInfo(root.filePath("test-fixture")).isFile())return 1;
    if(args.contains("/AUTOUPDATE")) {
        QSettings registration(root.filePath("registration.ini"),QSettings::IniFormat);
        registration.setValue("DisplayVersion","2.0.0.1210");
        registration.setValue("InstallLocation",root.filePath("next"));
        registration.sync();
        return registration.status()!=QSettings::NoError;
    }
    if(args.contains("--lease")) {
        const auto path=QDir::toNativeSeparators(root.filePath("old/state/running.lock"));
        Handle lock(CreateFileW(reinterpret_cast<LPCWSTR>(path.utf16()),GENERIC_READ|GENERIC_WRITE,
            FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_ALWAYS,0,nullptr));
        OVERLAPPED pos={};
        if(lock.value==INVALID_HANDLE_VALUE || !LockFileEx(lock.value,LOCKFILE_FAIL_IMMEDIATELY,0,MAXDWORD,MAXDWORD,&pos))return 2;
        if(!write(root.filePath(args.last()),"locked"))return 3;
        char input;std::fread(&input,1,1,stdin);
        return 0;
    }
    return write(root.filePath("reopened"),"new")?0:4;
}
bool waitFile(const QString& path) {
    for(int i=0;i<50;++i){if(QFileInfo(path).isFile())return true;QThread::msleep(50);}
    return false;
}
}
int main(int argc,char** argv) {
    QCoreApplication app(argc,argv);
    const auto args=app.arguments();
    const QString child=QString::fromLocal8Bit(qgetenv("SCM_TEST_BRIDGE_TMP"));
    if(!child.isEmpty())return worker(args,QDir(child));
    QTemporaryDir box;
    if(!box.isValid())return 10;
    QDir base(box.path());base.mkpath("old/state");base.mkpath("next");base.mkpath("cache");
    if(!write(base.filePath("test-fixture"),"controlled"))return 11;
    qputenv("SCM_TEST_BRIDGE_TMP",box.path().toLocal8Bit());
    const auto setup=base.filePath("fixture-worker.exe");
    const auto candidate=base.filePath("next/Launcher.exe");
    if(!QFile::copy(app.applicationFilePath(),setup)||!QFile::copy(setup,candidate))return 12;
    publication.installer.version="2.0.0.1210";
    publication.installer.bytes=QFileInfo(setup).size();
    publication.installer.sha256=QString::fromLatin1(BridgeVerify::digest(BridgeVerify::read(setup,20*1024*1024)));
    publication.bootstrap=publication.installer.sha256;
    QSettings registration(base.filePath("registration.ini"),QSettings::IniFormat);
    registration.setValue("DisplayVersion","2.0.0.1209");
    registration.sync();
    QProcess first, second;
    const auto exe=app.applicationFilePath(), old=base.filePath("old");
    first.start(exe,{"--lease","owner1"});second.start(exe,{"--lease","owner2"});
    if(!waitFile(base.filePath("owner1"))||!waitFile(base.filePath("owner2")))return 13;
    if(install(old,setup,publication,0,newRelease,registration)!=Busy)return 14;
    first.closeWriteChannel();if(!first.waitForFinished(5000))return 15;
    if(install(old,setup,publication,0,newRelease,registration)!=Busy)return 16;
    second.closeWriteChannel();if(!second.waitForFinished(5000))return 17;
    if(install(old,setup,publication,0,withdrawn,registration)!=Unavailable)return 18;
    if(!write(base.filePath("tampered.exe"),"incorrect")||
        install(old,base.filePath("tampered.exe"),publication,0,newRelease,registration)!=Invalid)return 19;
    const auto ran=install(old,setup,publication,0,newRelease,registration);
    if(ran!=Ready||!waitFile(base.filePath("reopened"))){
        std::fprintf(stderr,"fixture install result=%d registration=%s setupVerified=%d\n",int(ran),
                     qPrintable(registration.value("DisplayVersion").toString()),AutomaticUpdate::Verify(setup,publication.installer));
        return 20;
    }
    if(install(old,setup,publication,0,newRelease,registration)!=Current)return 21;
    const QString id="00000000-0000-4000-8888-000000000001.json";
    const auto cache=base.filePath("cache");
    QDir cds(cache);
    const auto bytes=BridgeVerify::read(setup,20*1024*1024);
    const auto digest=publication.installer.sha256;
    const auto stale=cds.filePath(digest+".exe");
    if(!write(stale,bytes)||!write(cds.filePath(id),QJsonDocument(QJsonObject{
        {"release",QJsonObject{{"product","caishui-expert"},{"channel","stable"},{"version","2.0.0.1208"},
        {"sha256",digest},{"bytes",bytes.size()}}}}).toJson()))return 22;
    if(!write(cds.filePath(id+".ready"),"ready")||!write(cds.filePath(id+".exit"),"normal-exit")||
            !write(cds.filePath("unrelated.exe"),"protected"))return 23;
    QSettings status(cds.filePath("status.ini"),QSettings::IniFormat);
    status.setValue("installedVersion","2.0.0.1208");status.sync();
    QLockFile hold(cds.filePath("apply.lock"));if(!hold.tryLock())return 24;
    retireCompletedLegacyInstallers(cache);if(!QFileInfo::exists(stale))return 25;
    hold.unlock();
    retireCompletedLegacyInstallers(cache);if(QFileInfo::exists(stale)||!QFileInfo::exists(cds.filePath("unrelated.exe")))return 26;
    std::puts("PASS: two real Windows peer leases; one peer still running; no peers; withdrawn offer; changed bytes; versioned setup exits; verified launcher reopens; replay ignored; active cache lock and unrelated file preserved");
}
