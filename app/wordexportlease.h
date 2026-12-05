#ifndef WORDEXPORTLEASE_H
#define WORDEXPORTLEASE_H

#include <QDir>
#include <QFile>
#include <QFileInfo>
#ifdef Q_OS_WIN
#include "wordexportwindowspath.h"
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

// An ordinary process-lifetime lease, independent of PIDs. Another window
// can read the ticket only after this handle is released, including on a crash.
class WordExportLease {
    Q_DISABLE_COPY(WordExportLease)
#ifdef Q_OS_WIN
    HANDLE handle = INVALID_HANDLE_VALUE;
#else
    int handle = -1;
    QByteArray filename;
#endif
public:
    WordExportLease() = default;
    ~WordExportLease() {
#ifdef Q_OS_WIN
        if (handle != INVALID_HANDLE_VALUE)
            CloseHandle(handle);
#else
        if (handle >= 0)
            ::close(handle);
#endif
    }
    bool acquire(const QString& path, bool create) {
#ifdef Q_OS_WIN
        const QString native = WordExportWindowsPath(path);
        handle = CreateFileW(reinterpret_cast<LPCWSTR>(native.utf16()),
                GENERIC_READ | GENERIC_WRITE | DELETE, 0, nullptr, create ? CREATE_NEW : OPEN_EXISTING,
                FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
        BY_HANDLE_FILE_INFORMATION info = {};
        return handle != INVALID_HANDLE_VALUE && GetFileInformationByHandle(handle, &info)
                && !(info.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY))
                && info.nNumberOfLinks == 1;
#else
        filename = QFile::encodeName(path);
        handle = ::open(filename.constData(), O_RDWR | O_NOFOLLOW | O_CLOEXEC | (create ? O_CREAT | O_EXCL : 0), 0600);
        struct stat info = {};
        return handle >= 0 && ::fstat(handle, &info) == 0 && S_ISREG(info.st_mode)
                && info.st_nlink == 1 && ::flock(handle, LOCK_EX | LOCK_NB) == 0;
#endif
    }
    bool setIdentity(const QByteArray& token) {
        if (token.isEmpty() || token.size() > 192)
            return false;
#ifdef Q_OS_WIN
        DWORD written = 0;
        return WriteFile(handle, token.constData(), DWORD(token.size()), &written, nullptr)
                && written == DWORD(token.size()) && FlushFileBuffers(handle);
#else
        return ::write(handle, token.constData(), size_t(token.size())) == token.size() && ::fsync(handle) == 0;
#endif
    }
    QByteArray identity() const {
        char bytes[193];
#ifdef Q_OS_WIN
        DWORD count = 0;
        if (!ReadFile(handle, bytes, sizeof(bytes), &count, nullptr))
            return {};
#else
        const ssize_t count = ::read(handle, bytes, sizeof(bytes));
        if (count < 0)
            return {};
#endif
        return count < 193 ? QByteArray(bytes, int(count)) : QByteArray();
    }
    void rotate() {
#ifdef Q_OS_WIN
        FILETIME now;
        GetSystemTimeAsFileTime(&now);
        SetFileTime(handle, nullptr, nullptr, &now);
#else
        ::futimens(handle, nullptr);
#endif
    }
    void retire() {
#ifdef Q_OS_WIN
        // The desktop SDK compiles with the XP header surface. Resolve the
        // Vista+ API without raising the application's process-wide import floor.
        typedef BOOL (WINAPI *SetFileInfo)(HANDLE, int, LPVOID, DWORD);
        static const auto setInfo = reinterpret_cast<SetFileInfo>(
                GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "SetFileInformationByHandle"));
        const int fileDispositionInfo = 4;
        BOOLEAN removeOnClose = TRUE;
        if (setInfo)
            setInfo(handle, fileDispositionInfo, &removeOnClose, sizeof(removeOnClose));
#else
        ::unlink(filename.constData());
#endif
    }
};
#endif
