#ifndef WORDEXPORTOPENPATH_H
#define WORDEXPORTOPENPATH_H
#include <QString>
#ifdef Q_OS_WIN
#include "wordexportwindowspath.h"
#include <qt_windows.h>
#endif

// Some desktop readers accept only traditional Win32 document paths. Use an existing
// short alias only when both names resolve to the same file. Never create a document copy.
inline QString WordExportOpenPath(const QString& original, bool& offerShorterLocation) {
    offerShorterLocation=false;
#ifdef Q_OS_WIN
    if (original.size()<MAX_PATH) return original;
    offerShorterLocation=true;
    const QString native=WordExportWindowsPath(original);
    const auto name=reinterpret_cast<LPCWSTR>(native.utf16());
    const DWORD length=GetShortPathNameW(name,nullptr,0);
    if (!length || length>32768) return original;
    QString alias(int(length),QLatin1Char(' '));
    const DWORD used=GetShortPathNameW(name,reinterpret_cast<LPWSTR>(alias.data()),length);
    if (!used || used>=length) return original;
    alias.resize(int(used));
    if (alias.startsWith("\\\\?\\UNC\\",Qt::CaseInsensitive)) alias="\\\\"+alias.mid(8);
    else if (alias.startsWith("\\\\?\\")) alias.remove(0,4);
    if (alias.size()>=MAX_PATH || alias.size()>=original.size()) return original;
    struct Reader {
        HANDLE file;
        explicit Reader(const QString& name){
            const QString path=WordExportWindowsPath(name);
            file=CreateFileW(reinterpret_cast<LPCWSTR>(path.utf16()),FILE_READ_ATTRIBUTES,
                    FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
        }
        ~Reader(){if(file!=INVALID_HANDLE_VALUE)CloseHandle(file);}
        bool identify(BY_HANDLE_FILE_INFORMATION& info) const {
            return file!=INVALID_HANDLE_VALUE && GetFileInformationByHandle(file,&info) && !(info.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY);
        }
    };
    const Reader first(original), second(alias);
    BY_HANDLE_FILE_INFORMATION a={}, b={};
    if (first.identify(a) && second.identify(b) && a.dwVolumeSerialNumber==b.dwVolumeSerialNumber &&
            (a.nFileIndexHigh||a.nFileIndexLow) && a.nFileIndexHigh==b.nFileIndexHigh && a.nFileIndexLow==b.nFileIndexLow) {
        offerShorterLocation=false;
        return QDir::fromNativeSeparators(alias);
    }
#endif
    return original;
}
#endif
