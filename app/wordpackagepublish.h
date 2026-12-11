#ifndef WORDPACKAGEPUBLISH_H
#define WORDPACKAGEPUBLISH_H

#include "reportwordwriter.h"
#include "wordexportdiagnostics.h"
#include <QCryptographicHash>
#include <QElapsedTimer>
#include <QFile>
#include <QThread>
#include <functional>
#include <cstddef>
#include <cstring>
#ifdef Q_OS_WIN
#include "wordexportwindowspath.h"
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#endif

namespace WordPackagePublish {
using namespace WordExportDiagnostics;

#ifdef Q_OS_WIN
template<class Operation>
inline Error RetrySharing(const std::function<bool()>& active, const Operation& operation, int timeoutMs=1200) {
    QElapsedTimer elapsed;
    elapsed.start();
    bool logged=false;
    for (;;) {
        if (!active()) return Cancelled;
        if (operation()) return Ok;
        const auto error=GetLastError();
        if (error!=ERROR_SHARING_VIOLATION && error!=ERROR_LOCK_VIOLATION) return Storage;
        const Error conflict=error==ERROR_SHARING_VIOLATION ? SharingViolation : LockViolation;
        if (elapsed.elapsed()>=timeoutMs) return conflict;
        if (!logged) {
            Record(Publish,elapsed.elapsed(),conflict);
            logged=true;
        }
        QThread::msleep(40);
    }
}

inline Error AdoptHandle(QFile& file, HANDLE handle, int access, QIODevice::OpenMode mode) {
    const int fd = _open_osfhandle(reinterpret_cast<intptr_t>(handle), access | _O_BINARY);
    if (fd < 0) { CloseHandle(handle); return Storage; }
    if (!file.open(fd, mode, QFileDevice::AutoCloseHandle)) {
        _close(fd);
        return Storage;
    }
    return Ok;
}
#endif

// A scanner may briefly hold the finished package after the worker exits.
// Hold the same read handle while the receipt-bound bytes are copied.
inline Error OpenCompleted(QFile& file, const std::function<bool()>& active) {
#ifdef Q_OS_WIN
    const QString path=WordExportWindowsPath(file.fileName());
    HANDLE handle=INVALID_HANDLE_VALUE;
    const auto result=RetrySharing(active,[&]{
        handle=CreateFileW(reinterpret_cast<LPCWSTR>(path.utf16()),GENERIC_READ,FILE_SHARE_READ,
                           nullptr,OPEN_EXISTING,FILE_FLAG_SEQUENTIAL_SCAN,nullptr);
        return handle!=INVALID_HANDLE_VALUE;
    },8000);
    if (result!=Ok) return result;
    return AdoptHandle(file,handle,_O_RDONLY,QIODevice::ReadOnly);
#else
    if (!active()) return Cancelled;
    return file.open(QIODevice::ReadOnly) ? Ok : Storage;
#endif
}

// Keep delete access from CREATE_NEW until the checked file has its final
// name. A scanner that denies delete sharing cannot slip in between stages.
inline Error Open(QFile& staged, const std::function<bool()>& active) {
#ifdef Q_OS_WIN
    const QString path=WordExportWindowsPath(staged.fileName());
    HANDLE file=INVALID_HANDLE_VALUE;
    const auto opened=RetrySharing(active,[&]{
        file=CreateFileW(reinterpret_cast<LPCWSTR>(path.utf16()),GENERIC_READ|GENERIC_WRITE|DELETE,
                         0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_SEQUENTIAL_SCAN,nullptr);
        return file!=INVALID_HANDLE_VALUE;
    });
    if (opened!=Ok) return opened;
    return AdoptHandle(staged,file,_O_RDWR,QIODevice::ReadWrite);
#else
    if (!active()) return Cancelled;
    return staged.open(QIODevice::ReadWrite|QIODevice::Truncate) ? Ok : Storage;
#endif
}

inline Error Commit(QFile& check, const QString& destination, const WordPackageProof& proof,
                    const std::function<bool()>& active, const std::function<bool()>& mayCommit) {
    if (!check.flush()) return Storage;
#ifdef Q_OS_WIN
    const int fd=check.handle();
    if (fd<0) return Storage;
    const intptr_t native=_get_osfhandle(fd);
    if (native==-1 || native==-2) return Storage;
    const HANDLE file=reinterpret_cast<HANDLE>(native);
    if (!FlushFileBuffers(file)) return Storage;
#endif
    if (!check.seek(0)) return Storage;
    if (proof.bytes <= 0 || proof.sha256.size() != 32 || check.size() != proof.bytes) return InvalidPackage;
    QCryptographicHash digest(QCryptographicHash::Sha256);
    QByteArray buffer(256 * 1024, 0);
    qint64 read = 0;
    while (read < proof.bytes) {
        if (!active()) return Cancelled;
        const auto count = check.read(buffer.data(), qMin<qint64>(buffer.size(), proof.bytes - read));
        if (count <= 0) return Storage;
        digest.addData(buffer.constData(), static_cast<int>(count));
        read += count;
    }
    if (check.pos() != proof.bytes || check.size() != proof.bytes || digest.result() != proof.sha256)
        return InvalidPackage;
#ifdef Q_OS_WIN
    const QString target = WordExportWindowsPath(destination);
    const DWORD nameBytes = DWORD(target.size()) * sizeof(wchar_t);
    const DWORD recordBytes = DWORD(offsetof(FILE_RENAME_INFO, FileName)) + nameBytes;
    QByteArray record(recordBytes + sizeof(wchar_t), 0);
    auto* rename = reinterpret_cast<FILE_RENAME_INFO*>(record.data());
    rename->FileNameLength = nameBytes;
    std::memcpy(rename->FileName, target.utf16(), nameBytes);
    // ReplaceIfExists is false. The verified handle is the object being renamed.
    return RetrySharing([&]{return active() && mayCommit();},[&]{
        return SetFileInformationByHandle(file, FileRenameInfo, rename, recordBytes);
    });
#else
    if (!mayCommit() || !active()) return Cancelled;
    check.close();
    return check.rename(destination) ? Ok : Storage;
#endif
}
}
#endif
