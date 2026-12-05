#ifndef WORDPACKAGEPUBLISH_H
#define WORDPACKAGEPUBLISH_H

#include "reportwordwriter.h"
#include "wordexportdiagnostics.h"
#include <QCryptographicHash>
#include <QFile>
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

// Re-read the staged bytes on the destination volume. On Windows, reserve
// this exact file against other writers and renames through the final move.
inline Error Commit(const QString& staged, const QString& destination, const WordPackageProof& proof,
                    const std::function<bool()>& active, const std::function<bool()>& mayCommit) {
    QFile check(staged);
#ifdef Q_OS_WIN
    const QString path = WordExportWindowsPath(staged);
    HANDLE file = CreateFileW(reinterpret_cast<LPCWSTR>(path.utf16()), GENERIC_READ | DELETE,
                              FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                              FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (file == INVALID_HANDLE_VALUE) return Storage;
    BY_HANDLE_FILE_INFORMATION info = {};
    if (!GetFileInformationByHandle(file, &info) ||
        (info.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY))) {
        CloseHandle(file);
        return Storage;
    }
    const int descriptor = _open_osfhandle(reinterpret_cast<intptr_t>(file), _O_RDONLY | _O_BINARY);
    if (descriptor < 0) { CloseHandle(file); return Storage; }
    if (!check.open(descriptor, QIODevice::ReadOnly, QFileDevice::AutoCloseHandle)) {
        _close(descriptor);
        return Storage;
    }
#else
    if (!check.open(QIODevice::ReadOnly)) return Storage;
#endif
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
    if (!mayCommit() || !active()) return Cancelled;
#ifdef Q_OS_WIN
    const QString target = WordExportWindowsPath(destination);
    const DWORD nameBytes = DWORD(target.size()) * sizeof(wchar_t);
    const DWORD recordBytes = DWORD(offsetof(FILE_RENAME_INFO, FileName)) + nameBytes;
    QByteArray record(recordBytes + sizeof(wchar_t), 0);
    auto* rename = reinterpret_cast<FILE_RENAME_INFO*>(record.data());
    rename->FileNameLength = nameBytes;
    std::memcpy(rename->FileName, target.utf16(), nameBytes);
    // ReplaceIfExists is false. The verified handle is the object being renamed.
    return SetFileInformationByHandle(file, FileRenameInfo, rename, recordBytes) ? Ok : Storage;
#else
    check.close();
    return check.rename(destination) ? Ok : Storage;
#endif
}
}
#endif
