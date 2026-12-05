#ifndef WORDEXPORTWINDOWSPATH_H
#define WORDEXPORTWINDOWSPATH_H
#include <QDir>
#include <QFileInfo>

// Pass absolute paths in the Windows extended namespace. Qt supports long
// paths itself, but its Qt 5.9 applications need this for direct Win32 calls.
inline QString WordExportWindowsPath(const QString& path) {
    const QString native = QDir::toNativeSeparators(QFileInfo(path).absoluteFilePath());
    if (native.startsWith("\\\\?\\"))
        return native;
    if (native.startsWith("\\\\"))
        return QStringLiteral("\\\\?\\UNC\\") + native.mid(2);
    return QStringLiteral("\\\\?\\") + native;
}
#endif
