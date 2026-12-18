#ifndef WORDPACKAGESTAGING_H
#define WORDPACKAGESTAGING_H

#include "wordpackagepublish.h"
#include <QTemporaryFile>
#include <QSaveFile>
#include <QUuid>
#include <QThread>

// All operations are inside this worker's leased private job. Only open and
// non-replacing rename can be replayed. Never continue from a partial write.
namespace WordPackageStaging {
using namespace WordExportDiagnostics;

class RetryBudget {
#ifdef Q_OS_WIN
    int remaining = 3000;
public:
    template<typename Operation>
    Error run(Error operationFailure, Operation operation) {
        int delay=50;
        for (;;) {
            if (operation()) return Ok;
            const DWORD cause=GetLastError();
            if (cause==ERROR_ACCESS_DENIED) return PackageDenied;
            if (cause==ERROR_DISK_FULL || cause==ERROR_HANDLE_DISK_FULL) return PackageDiskFull;
            if (cause==ERROR_PATH_NOT_FOUND || cause==ERROR_FILENAME_EXCED_RANGE) return PackagePath;
            if (cause!=ERROR_SHARING_VIOLATION && cause!=ERROR_LOCK_VIOLATION) return operationFailure;
            if (remaining<=0) return cause==ERROR_SHARING_VIOLATION?PackageSharing:PackageLock;
            const int wait=qMin(delay,remaining);
            // The parent monitors cancellation and the overall timeout while
            // the child waits. One sleep budget covers every stage of this job.
            QThread::msleep(wait);
            remaining-=wait;
            delay=qMin(500,delay*2);
        }
    }
#endif
};

#ifdef Q_OS_WIN
class Scratch : public QFile {
    QString path;
public:
    explicit Scratch(const QString& pattern) : path(pattern.left(pattern.size()-6)+QUuid::createUuid().toString().mid(1,36)) {}
    Error create(RetryBudget& budget,Error failure) {
        HANDLE h=INVALID_HANDLE_VALUE;
        const auto name=WordExportWindowsPath(path);
        const auto opened=budget.run(failure,[&]{
            h=CreateFileW(reinterpret_cast<LPCWSTR>(name.utf16()),GENERIC_READ|GENERIC_WRITE|DELETE,
                FILE_SHARE_READ|FILE_SHARE_DELETE,nullptr,CREATE_NEW,
                FILE_ATTRIBUTE_TEMPORARY|FILE_FLAG_DELETE_ON_CLOSE,nullptr);
            return h!=INVALID_HANDLE_VALUE;
        });
        if(opened!=Ok)return opened;
        return WordPackagePublish::AdoptHandle(*this,h,_O_RDWR,QIODevice::ReadWrite)==Ok?Ok:failure;
    }
    Error reopen(QFile& second,RetryBudget& budget) const {
        HANDLE h=INVALID_HANDLE_VALUE;
        const auto name=WordExportWindowsPath(path);
        const auto opened=budget.run(ZipReopen,[&]{
            h=CreateFileW(reinterpret_cast<LPCWSTR>(name.utf16()),GENERIC_READ,
                FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,
                FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
            return h!=INVALID_HANDLE_VALUE;
        });
        if(opened!=Ok)return opened;
        BY_HANDLE_FILE_INFORMATION first={},current={};
        const auto fd=handle();
        if(fd<0 || !GetFileInformationByHandle(reinterpret_cast<HANDLE>(_get_osfhandle(fd)),&first)
                || !GetFileInformationByHandle(h,&current)
                || (current.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
                || current.dwVolumeSerialNumber!=first.dwVolumeSerialNumber
                || current.nFileIndexHigh!=first.nFileIndexHigh || current.nFileIndexLow!=first.nFileIndexLow) {
            CloseHandle(h);return ZipVerify;
        }
        return WordPackagePublish::AdoptHandle(second,h,_O_RDONLY,QIODevice::ReadOnly)==Ok?Ok:ZipReopen;
    }
};
// A single exclusive handle spans the copy and the non-overwriting rename.
// Mark just this handle's uncommitted object for deletion on failure.
class Pending : public QFile {
    bool created=false,committed=false;
    const QString destination;
public:
    explicit Pending(const QString& path) : destination(path) {}
    Error create(RetryBudget& budget) {
        const QString name=WordExportWindowsPath(destination+"."+QUuid::createUuid().toString().mid(1,36));
        HANDLE h=INVALID_HANDLE_VALUE;
        const auto opened=budget.run(TempCreate,[&] {
            h=CreateFileW(reinterpret_cast<LPCWSTR>(name.utf16()),GENERIC_WRITE|DELETE,
                    0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
            return h!=INVALID_HANDLE_VALUE;
        });
        if(opened!=Ok)return opened;
        created=WordPackagePublish::AdoptHandle(*this,h,_O_WRONLY,QIODevice::WriteOnly)==Ok;
        return created?Ok:TempCreate;
    }
    Error publish(RetryBudget& budget) {
        if(!flush())return TempWrite;
        const auto h=reinterpret_cast<HANDLE>(_get_osfhandle(handle()));
        if(!FlushFileBuffers(h))return TempWrite;
        const QString name=WordExportWindowsPath(destination);
        const DWORD bytes=DWORD(name.size())*sizeof(wchar_t);
        const DWORD count=DWORD(offsetof(FILE_RENAME_INFO,FileName))+bytes;
        QByteArray info(count+sizeof(wchar_t),0);
        auto* rename=reinterpret_cast<FILE_RENAME_INFO*>(info.data());
        rename->FileNameLength=bytes;
        std::memcpy(rename->FileName,name.utf16(),bytes);
        const auto status=budget.run(TempRename,[&]{
            return SetFileInformationByHandle(h,FileRenameInfo,rename,count);
        });
        committed=status==Ok;
        return status;
    }
    ~Pending() override {
        if(created&&!committed&&isOpen()){
            FILE_DISPOSITION_INFO info={TRUE};
            SetFileInformationByHandle(reinterpret_cast<HANDLE>(_get_osfhandle(handle())),
                                       FileDispositionInfo,&info,sizeof(info));
        }
    }
};
#else
class Pending : public QSaveFile {
public:
    explicit Pending(const QString& path):QSaveFile(path){}
    Error create(RetryBudget&){return open(QIODevice::WriteOnly)?Ok:TempCreate;}
    Error publish(RetryBudget&){return commit()?Ok:TempRename;}
};
class Scratch : public QTemporaryFile {
public:
    explicit Scratch(const QString& pattern) : QTemporaryFile(pattern) {}
    Error create(RetryBudget&,Error failure) { return open()?Ok:failure; }
    Error reopen(QFile& second,RetryBudget&) const {
        second.setFileName(fileName());
        return second.open(QIODevice::ReadOnly)?Ok:ZipReopen;
    }
};
#endif
}
#endif
