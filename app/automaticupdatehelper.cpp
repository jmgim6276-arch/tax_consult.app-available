#include "automaticupdate.h"
#include "manualupdatefetch.h"
#include <QCoreApplication>
#include <QProcess>
#include <QSettings>
#include <QLockFile>
#include <QDateTime>
#include <QFileInfo>

// An independent process survives normal application exit. No financial data,
// recursive deletion, force-termination of the application, or browser actions.
int main(int argc,char** argv) {
    QCoreApplication app(argc,argv);const auto args=app.arguments();
    if(args.size()!=5 || args[1]!="--apply")return 2;
    bool pidOk=false;const DWORD pid=args[2].toUInt(&pidOk);
    if(!pidOk||!pid)return 2;
    const QString cache=AutomaticUpdate::Cache();if(cache.isEmpty())return 3;
    QLockFile lock(cache+"/apply.lock");lock.setStaleLockTime(0);if(!lock.tryLock())return 4;
    const QString requestPath=args[3];
    if(QFileInfo(requestPath).absolutePath()!=cache)return 5;
    QFile request(requestPath);if(!request.open(QIODevice::ReadOnly)||request.size()>131072)return 5;
    const auto data=QJsonDocument::fromJson(request.readAll()).object();
    const QUrl feed(data.value("feed").toString());const QString channel=data.value("channel").toString();
    ManualUpdates::Release expected;
    if(!ManualUpdates::Parse(QJsonDocument(data.value("release").toObject()).toJson(),feed,channel,&expected))return 5;
    const QString setup=cache+"/"+expected.sha256+".exe";
    const QString oldLauncher=QDir(args[4]).absoluteFilePath(QString::fromUtf8("税参谋2.0.exe"));
    // Hold an actual process handle so a reused PID cannot become the wait target.
    HANDLE parent=OpenProcess(SYNCHRONIZE|PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);
    if(!parent)return 6;
    if(QFileInfo::exists(requestPath+".cancel")){CloseHandle(parent);return 6;}
    QSaveFile ready(requestPath+".ready");
    if(!ready.open(QIODevice::WriteOnly)||ready.write("ready")!=5||!ready.commit()){CloseHandle(parent);return 6;}
    DWORD parentResult=WAIT_TIMEOUT;
    while((parentResult=WaitForSingleObject(parent,250))==WAIT_TIMEOUT) {
        if(QFileInfo::exists(requestPath+".cancel")){CloseHandle(parent);return 6;}
    }
    DWORD exitCode=1;const bool normal=GetExitCodeProcess(parent,&exitCode)&&exitCode==0;
    CloseHandle(parent);if(parentResult!=WAIT_OBJECT_0||!normal||QFileInfo::exists(requestPath+".cancel"))return 6;
    QFile consent(requestPath+".exit");
    if(!consent.open(QIODevice::ReadOnly)||consent.readAll()!="normal-exit")return 6;
    QSettings state(cache+"/status.ini",QSettings::IniFormat);
    bool installationAttempted=false;
    auto failure=[&](int code) {
        state.setValue("failedHash",expected.sha256);state.setValue("failedAt",QDateTime::currentSecsSinceEpoch());
        state.setValue("error",code);state.sync();
        // Installation is side-by-side; the original launcher remains usable.
        if(installationAttempted&&QFileInfo::exists(oldLauncher))QProcess::startDetached(oldLauncher,{},args[4]);
        return code;
    };
    QByteArray latest;
#ifdef CAISHUI_AUTOMATIC_UPDATE_TEST
    QFile fixture(cache+"/latest.json");if(!fixture.open(QIODevice::ReadOnly))return failure(7);latest=fixture.readAll();
#else
    ManualUpdateFetch fetch(feed,nullptr);fetch.start();if(!fetch.wait(90000)){fetch.Cancel();fetch.wait();return failure(7);}
    if(!fetch.succeeded||fetch.statusCode!=200)return failure(8);latest=fetch.bytes;
#endif
    ManualUpdates::Release current;
    if(!ManualUpdates::Parse(latest,feed,channel,&current)||
       !AutomaticUpdate::Same(expected,current))return failure(8);
    // Keep the verified bytes locked against replacement until the installer exits.
    HANDLE pinned=CreateFileW(reinterpret_cast<LPCWSTR>(setup.utf16()),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);
    if(pinned==INVALID_HANDLE_VALUE)return failure(10);
    if(!AutomaticUpdate::Verify(setup,expected)){CloseHandle(pinned);return failure(9);}
    QSettings before(AutomaticUpdate::Registration(),QSettings::NativeFormat);
    const QString already=before.value("DisplayVersion").toString();
    if(ManualUpdates::Version(already)&&ManualUpdates::Compare(already,expected.version)>=0){CloseHandle(pinned);return 0;}
    installationAttempted=true;
    QProcess install;install.setProgram(setup);install.setArguments({"/S","/AUTOUPDATE"});install.start();
    if(!install.waitForStarted(10000)){CloseHandle(pinned);return failure(11);}
    // Never kill an installer mid-transaction. A bounded wait reports pending;
    // the installer's own pre-registration health gate retains the old version.
    install.waitForFinished(-1);CloseHandle(pinned);
    if(install.exitStatus()!=QProcess::NormalExit||install.exitCode()!=0)return failure(12);
    QSettings registration(AutomaticUpdate::Registration(),QSettings::NativeFormat);
    const QString location=registration.value("InstallLocation").toString();
    if(registration.value("DisplayVersion").toString()!=expected.version||location.isEmpty())return failure(13);
    const QString launcher=QDir(location).absoluteFilePath(QString::fromUtf8("税参谋2.0.exe"));
    if(!QFileInfo::exists(launcher)||!QProcess::startDetached(launcher,{},location))return failure(14);
    state.remove("failedHash");state.remove("failedAt");state.setValue("installedVersion",expected.version);state.sync();
    return 0;
}
