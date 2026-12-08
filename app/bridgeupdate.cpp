#if defined(_WIN32) && (!defined(_WIN32_WINNT) || _WIN32_WINNT < 0x0600)
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#include "bridgeupdate.h"
#include "bridgeverify.h"
#include "caishui-version.h"
#include "desktopdeltaui.h"
#include "manualupdatefetch.h"
#include <QDateTime>
#include <QLockFile>
#include <QProcess>
#include <QSettings>
#include <cstdio>
#include <QSaveFile>
#include <QRegularExpression>

namespace {
enum Result { Ready, Current, Busy, Unavailable, Invalid };
struct Offer {
    ManualUpdates::Release installer;
    QString bootstrap;
};

bool complete(ManualUpdateFetch& download)
{
    download.start();
    download.wait();
    return download.succeeded;
}

bool json(const QUrl& url, QByteArray& result, int max = 131072)
{
    ManualUpdateFetch fetch(url,nullptr);
    fetch.SetBridge(max);
    if (!complete(fetch) || fetch.statusCode != 200) return false;
    result = fetch.bytes;
    return true;
}

Result discover(const QString& root, Offer& offer)
{
    const auto cfg = BridgeVerify::config(root);
    if (cfg.isEmpty()) return Invalid;
    const auto feed = QUrl(cfg.value("feed").toString());
    ManualUpdateFetch discovery(feed,nullptr);
    discovery.SetBridge();
    if (!complete(discovery)) return Unavailable;
    if (discovery.statusCode == 204) return Current;
    const auto latest = QJsonDocument::fromJson(discovery.bytes).object();
    const QString version = latest.value("version").toString();
    if (discovery.statusCode != 200 || latest.value("schemaVersion").toInt() != 3
            || latest.value("product") != cfg.value("product") || latest.value("channel") != cfg.value("channel")
            || !ManualUpdates::Version(version)) return Invalid;
    if (ManualUpdates::Compare(version, QString::fromLatin1(CAISHUI_VERSION)) <= 0) return Current;

    const auto manifestUrl = QUrl(latest.value("manifestUrl").toString());
    const auto receiptUrl = QUrl(latest.value("receiptUrl").toString());
    const auto installUrl = QUrl(latest.value("fullInstallerUrl").toString());
    for (const auto& link : {manifestUrl, receiptUrl, installUrl})
        if (!BridgeVerify::trusted(feed,link)) return Invalid;
    QByteArray manifestBytes, receiptBytes;
    if (!json(receiptUrl,receiptBytes) || !json(manifestUrl,manifestBytes,8*1024*1024)) return Unavailable;
    const auto program = QCoreApplication::applicationDirPath();
    const auto keys = cfg.value("public_keys").toObject();
    const auto receipt = BridgeVerify::envelope(program, keys, receiptBytes);
    const auto manifest = BridgeVerify::envelope(program, keys, manifestBytes);
    if (receipt.value("schema").toInt() != 1 || receipt.value("type").toString() != "release-receipt"
            || manifest.value("schema").toInt() != 2 || manifest.value("expires_at").toDouble() <= QDateTime::currentSecsSinceEpoch()
            || receipt.value("manifest_sha256").toString().toLatin1() != BridgeVerify::digest(manifestBytes)) return Invalid;
    for (const auto& field : {"product","channel","version","release_id","platform","sequence","source_commit"})
        if (receipt.value(field) != manifest.value(field)) return Invalid;
    if (receipt.value("version").toString() != version || receipt.value("product") != cfg.value("product")
            || receipt.value("channel") != cfg.value("channel") || receipt.value("platform").toString() != "windows-x64"
            || receipt.value("release_id") != latest.value("releaseId") || receipt.value("sequence").toInt() <= 1209) return Invalid;
    offer.installer.version = version;
    offer.installer.download = installUrl;
    offer.installer.source = receipt.value("source_commit").toString();
    offer.installer.sha256 = receipt.value("installer_sha256").toString();
    const double bytes = receipt.value("installer_bytes").toDouble();
    if (bytes <= 0 || bytes > 512.0*1024*1024 || std::floor(bytes) != bytes || !DesktopDelta::ValidDigest(offer.installer.sha256))
        return Invalid;
    offer.installer.bytes = qint64(bytes);
    offer.bootstrap = receipt.value("bootstrap_sha256").toString();
    if (!DesktopDelta::ValidDigest(offer.bootstrap)) return Invalid;
    // A normal newer business release with the retained bootstrap still belongs to the legacy delta updater.
    return offer.bootstrap == "ec881d158034d5d20b59aee6af10334d8fae9d7407bd2512685bebe05037ec76" ? Current : Ready;
}

#ifdef Q_OS_WIN
struct Handle {
    explicit Handle(HANDLE h) : value(h) {}
    ~Handle() { if (value && value != INVALID_HANDLE_VALUE) CloseHandle(value); }
    HANDLE value;
};

void retireCompletedLegacyInstallers(const QString& cachePath)
{
    QLockFile transaction(QDir(cachePath).filePath("apply.lock"));
    transaction.setStaleLockTime(0);
    if(!transaction.tryLock())return;
    const QDir cache(cachePath);
    if(cache.canonicalPath()!=cache.absolutePath())return;
    const QString installed=QSettings(cache.filePath("status.ini"),QSettings::IniFormat).value("installedVersion").toString();
    if(!ManualUpdates::Version(installed) || ManualUpdates::Compare(installed,QString::fromLatin1(CAISHUI_VERSION))>0)return;
    // The legacy helper's successful handoff is the authority for cleanup.
    const QRegularExpression requestName("^[0-9a-f]{8}(-[0-9a-f]{4}){3}-[0-9a-f]{12}\\.json$");
    for(const auto& name:cache.entryList({"*.json"},QDir::Files|QDir::NoSymLinks)){
        if(!requestName.match(name).hasMatch())continue;
        const auto request=cache.filePath(name);
        if(BridgeVerify::read(request+".exit",11)!="normal-exit" || BridgeVerify::read(request+".ready",5)!="ready")continue;
        const auto doc=QJsonDocument::fromJson(BridgeVerify::read(request,131072)).object();
        const auto release=doc.value("release").toObject();
        const QString version=release.value("version").toString(), digest=release.value("sha256").toString();
        if(release.value("product").toString()!="caishui-expert" || release.value("channel").toString()!="stable"
                || !ManualUpdates::Version(version) || ManualUpdates::Compare(version,installed)>0
                || !DesktopDelta::ValidDigest(digest))continue;
        const auto path=QDir::toNativeSeparators(cache.filePath(digest+".exe"));
        Handle file(CreateFileW(reinterpret_cast<LPCWSTR>(path.utf16()),GENERIC_READ|DELETE,FILE_SHARE_READ,nullptr,
                      OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT|FILE_FLAG_SEQUENTIAL_SCAN,nullptr));
        if(file.value==INVALID_HANDLE_VALUE)continue;
        BY_HANDLE_FILE_INFORMATION info={};
        if(!GetFileInformationByHandle(file.value,&info) || info.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY)
               || info.nFileSizeHigh || info.nFileSizeLow!=release.value("bytes").toDouble() || info.nFileSizeLow>512*1024*1024u)continue;
        QCryptographicHash actual(QCryptographicHash::Sha256);
        QByteArray chunk(64*1024,0);
        DWORD got=0;
        bool success=false;
        while(ReadFile(file.value,chunk.data(),chunk.size(),&got,nullptr)){
            if(!got){success=true;break;}
            actual.addData(chunk.constData(),int(got));
        }
        if(success && actual.result().toHex()==digest.toLatin1()){
            FILE_DISPOSITION_INFO remove={TRUE};
            SetFileInformationByHandle(file.value,FileDispositionInfo,&remove,sizeof(remove));
        }
    }
}

using LatestOffer = Result (*)(const QString&,Offer&);
Result install(const QString& root, const QString& setup, const Offer& offer, DWORD parent,
               LatestOffer discoverLatest,QSettings& registration)
{
    Handle parentProcess(OpenProcess(SYNCHRONIZE,FALSE,parent));
    if (parentProcess.value && WaitForSingleObject(parentProcess.value,120000) != WAIT_OBJECT_0) return Busy;
    // A withdrawal or replacement after staging invalidates this installation.
    Offer latest;
    if (discoverLatest(root, latest) != Ready || latest.installer.sha256 != offer.installer.sha256
            || latest.bootstrap != offer.bootstrap) return Unavailable;
    const auto lockName = QDir::toNativeSeparators(QDir(root).filePath("state/running.lock"));
    Handle run(CreateFileW(reinterpret_cast<LPCWSTR>(lockName.utf16()),GENERIC_READ|GENERIC_WRITE,
        FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr));
    OVERLAPPED position = {};
    if(run.value==INVALID_HANDLE_VALUE)return Busy;
    QElapsedTimer giveClosingWindowsTime;giveClosingWindowsTime.start();
    while(!LockFileEx(run.value,LOCKFILE_EXCLUSIVE_LOCK|LOCKFILE_FAIL_IMMEDIATELY,0,MAXDWORD,MAXDWORD,&position)){
        if(GetLastError()!=ERROR_LOCK_VIOLATION || giveClosingWindowsTime.elapsed()>=2000)return Busy;
        Sleep(100);
    }
    const auto native = QDir::toNativeSeparators(setup);
    Handle pinned(CreateFileW(reinterpret_cast<LPCWSTR>(native.utf16()),GENERIC_READ,
        FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr));
    if (pinned.value == INVALID_HANDLE_VALUE || !AutomaticUpdate::Verify(setup, latest.installer)) return Invalid;
    const QString oldVersion = registration.value("DisplayVersion").toString();
    if (ManualUpdates::Compare(oldVersion,latest.installer.version) >= 0) return Current;
    QProcess installer;
    installer.setProgram(setup);
    installer.setArguments({"/S","/AUTOUPDATE"});
    installer.start();
    if (!installer.waitForStarted(15000) || !installer.waitForFinished(-1)
            || installer.exitStatus() != QProcess::NormalExit || installer.exitCode() != 0) return Unavailable;
    registration.sync();
    const QString installed = registration.value("InstallLocation").toString();
    if (!QDir::isAbsolutePath(installed) || registration.value("DisplayVersion").toString() != latest.installer.version)
        return Invalid;
    const auto launcher = DesktopDelta::Launcher(installed);
    if (BridgeVerify::digest(BridgeVerify::read(launcher,32*1024*1024)) != latest.bootstrap.toLatin1()) return Invalid;
    // A replacement installed to this same root must be able to acquire its normal running lock.
    UnlockFileEx(run.value,0,MAXDWORD,MAXDWORD,&position);
    return QProcess::startDetached(launcher,{},installed) ? Ready : Unavailable;
}
#endif
}

int BridgeUpdate::run(const QStringList& args)
{
    const bool apply = args.size() == 4 && args[1] == "--bridge-apply";
    if (!apply && (args.size() != 2 || args[1] != "--bridge-check")) return Invalid;
    const QString root = DesktopDelta::VersionedRoot(QCoreApplication::applicationDirPath());
    if(root.isEmpty() || BridgeVerify::config(root).isEmpty())return Invalid;
    const QString cacheRoot=AutomaticUpdate::Cache();
    if(cacheRoot.isEmpty())return Unavailable;
#ifdef Q_OS_WIN
    if(!apply)retireCompletedLegacyInstallers(cacheRoot);
#endif
    const QString marker=QDir(root).filePath("state/bridge1209.ready");
    Offer offer;
    const auto status = discover(root,offer);
    if(status==Current)QFile::remove(marker);
    if(status!=Ready)return status;
    const QDir cache(QDir(cacheRoot).filePath("bridge1209"));
    if (!cache.mkpath(".")) return Unavailable;
    QLockFile lock(cache.filePath("transaction.lock"));
    if (!lock.tryLock()) return Busy;
    const auto setup = cache.filePath(offer.installer.sha256 + ".exe");
    if (apply) {
#ifdef Q_OS_WIN
        bool ok=false;
        const DWORD parent=args[3].toULong(&ok);
        if (!ok || !parent || args[2] != offer.installer.sha256) return Invalid;
        QSettings registration(AutomaticUpdate::Registration(),QSettings::NativeFormat);
        const auto result=install(root,setup,offer,parent,discover,registration);
        if(result==Ready || result==Current)QFile::remove(marker);
        return result;
#else
        return Invalid;
#endif
    }
    if (!AutomaticUpdate::Verify(setup,offer.installer)) {
        ManualUpdateFetch download(offer.installer.download,nullptr);
        download.SetBridge();
        download.SetDownload(setup, offer.installer.bytes, offer.installer.sha256, offer.installer.version);
        if (!complete(download)) return Unavailable;
    }
    QSaveFile ready(marker);
    const auto digest=offer.installer.sha256.toLatin1();
    if(!ready.open(QIODevice::WriteOnly) || ready.write(digest)!=digest.size() || !ready.commit())return Unavailable;
    std::puts(qPrintable(offer.installer.sha256));
    return Ready;
}
