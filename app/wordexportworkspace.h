#ifndef WORDEXPORTWORKSPACE_H
#define WORDEXPORTWORKSPACE_H
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include "wordexportlease.h"
#include <QRegularExpression>
#include <QSaveFile>
#include <QTemporaryDir>
#include <QTemporaryFile>
#include <QThread>
#include <QUuid>
#ifdef Q_OS_WIN
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

// The owner outlives the worker, its Windows job and its open file handles.
// Each job holds a kernel lease throughout its lifetime. The ticket and the
// marker identify the original directory if cleanup must continue after a crash.
class WordExportWorkspace {
    friend class WordExportWorkerTest;
    QDir root;
    QTemporaryDir temporary;
    bool owned=false;
    WordExportLease lease;
    QByteArray identity;
    static QString markerName(){return QStringLiteral(".scm-word-owner");}
    static QString ledgerName(){return QStringLiteral(".scm-word-finished-v1");}
    static QString prefix(){return QStringLiteral("caishui-export-");}
#ifdef Q_OS_WIN
    static QString nativePath(const QString& path){
        const QString native=QDir::toNativeSeparators(QFileInfo(path).absoluteFilePath());
        if(native.startsWith("\\\\?\\"))return native;
        if(native.startsWith("\\\\"))return QStringLiteral("\\\\?\\UNC\\")+native.mid(2);
        return QStringLiteral("\\\\?\\")+native;
    }
#endif
    // Holding the original directory open prevents its file ID from being recycled.
    // During restoration a second handle also blocks renames on Windows.
    class DirectoryIdentity {
        Q_DISABLE_COPY(DirectoryIdentity)
#ifdef Q_OS_WIN
        HANDLE handle = INVALID_HANDLE_VALUE;
        BY_HANDLE_FILE_INFORMATION identity = {};
#else
        int handle = -1;
        struct stat identity = {};
#endif
    public:
        bool valid = false;
        DirectoryIdentity(const QString& path, bool allowRename) {
#ifdef Q_OS_WIN
            const QString native = nativePath(path);
            const DWORD sharing = FILE_SHARE_READ | FILE_SHARE_WRITE | (allowRename ? FILE_SHARE_DELETE : 0);
            handle = CreateFileW(reinterpret_cast<LPCWSTR>(native.utf16()), FILE_READ_ATTRIBUTES,
                    sharing, nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
            if (handle == INVALID_HANDLE_VALUE || !GetFileInformationByHandle(handle, &identity))
                return;
            valid = (identity.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                    && !(identity.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
                    && (identity.nFileIndexHigh || identity.nFileIndexLow);
#else
            Q_UNUSED(allowRename);
            handle = ::open(QFile::encodeName(path).constData(), O_RDONLY | O_NOFOLLOW | O_DIRECTORY);
            valid = handle >= 0 && ::fstat(handle, &identity) == 0 && S_ISDIR(identity.st_mode);
#endif
        }
        ~DirectoryIdentity() {
#ifdef Q_OS_WIN
            if (handle != INVALID_HANDLE_VALUE)
                CloseHandle(handle);
#else
            if (handle >= 0)
                ::close(handle);
#endif
        }
        bool matches(const DirectoryIdentity& other) const {
            if (!valid || !other.valid)
                return false;
#ifdef Q_OS_WIN
            return identity.dwVolumeSerialNumber == other.identity.dwVolumeSerialNumber
                    && identity.nFileIndexHigh == other.identity.nFileIndexHigh
                    && identity.nFileIndexLow == other.identity.nFileIndexLow;
#else
            return identity.st_dev == other.identity.st_dev && identity.st_ino == other.identity.st_ino;
#endif
        }
        QByteArray key(const QString& name) const {
            if (!valid)
                return {};
            const QByteArray prefix = "word-job-v1/" + name.toLatin1() + "/";
#ifdef Q_OS_WIN
            return prefix + QByteArray::number(quint32(identity.dwVolumeSerialNumber), 16) + "-"
                    + QByteArray::number(quint32(identity.nFileIndexHigh), 16) + "-"
                    + QByteArray::number(quint32(identity.nFileIndexLow), 16);
#else
            return prefix + QByteArray::number(qulonglong(identity.st_dev), 16) + "-"
                    + QByteArray::number(qulonglong(identity.st_ino), 16);
#endif
        }
    };
    static bool restoreOwner(const QDir& dir, const QString& name, const DirectoryIdentity& original) {
        DirectoryIdentity current(dir.absolutePath(), false);
        if (!original.matches(current))
            return false;
        const QString marker = dir.filePath(markerName());
        if (proof(marker, name))
            return true;
        QTemporaryFile replacement(dir.filePath(".scm-owner-XXXXXX"));
        const QByteArray token = name.toLatin1();
        if (!replacement.open() || replacement.write(token) != token.size() || !replacement.flush())
            return false;
        replacement.close();
        // QFile::rename refuses to replace a marker that appeared in the meantime.
        if (!replacement.rename(marker))
            return false;
        replacement.setAutoRemove(false);
        return true;
    }
    static bool validName(const QString& name){
        static const QRegularExpression names("^caishui-export-[0-9a-f]{32}-[A-Za-z0-9]{6}$");
        return names.match(name).hasMatch();
    }
    static bool link(const QString& path){
#ifdef Q_OS_WIN
        const DWORD attrs=GetFileAttributesW(reinterpret_cast<LPCWSTR>(nativePath(path).utf16()));
        if(attrs!=INVALID_FILE_ATTRIBUTES)return attrs&FILE_ATTRIBUTE_REPARSE_POINT;
        const DWORD error=GetLastError();
        return error!=ERROR_FILE_NOT_FOUND && error!=ERROR_PATH_NOT_FOUND;
#else
        return QFileInfo(path).isSymLink();
#endif
    }
    static bool proof(const QString& path,const QString& name){
        if(link(path))return false;
        QFile f(path);
        return f.open(QIODevice::ReadOnly)&&f.size()==name.size()&&f.read(100)==name.toLatin1();
    }
    static bool writeProof(const QString& path,const QString& name){
        if(link(path))return false;
        QSaveFile f(path);const QByteArray token=name.toLatin1();
        return f.open(QIODevice::WriteOnly)&&f.write(token)==token.size()&&f.commit();
    }
    static QString safeLedger(const QDir& root,bool create){
        const QString path=root.filePath(ledgerName());
        if(link(path))return {};
        if(create&&!root.exists(ledgerName())&&!root.mkdir(ledgerName())&&!root.exists(ledgerName()))return {};
        return QFileInfo(path).isDir()&&!link(path)?path:QString();
    }
    static bool removeEntry(const QFileInfo& info,int depth){
        const QString path=info.absoluteFilePath();
        if(depth>128)return false;
        if(link(path)){
#ifdef Q_OS_WIN
            // Remove a junction/symlink itself. Never enumerate its destination.
            const QString native=nativePath(path);
            const auto p=reinterpret_cast<LPCWSTR>(native.utf16());
            const DWORD attributes=GetFileAttributesW(p);
            return attributes!=INVALID_FILE_ATTRIBUTES && ((attributes&FILE_ATTRIBUTE_DIRECTORY)?RemoveDirectoryW(p):DeleteFileW(p));
#else
            return QFile::remove(path);
#endif
        }
        if(info.isDir()){
            const QDir dir(path);
            bool all=true;
            for(const auto& child:dir.entryInfoList(QDir::AllEntries|QDir::Hidden|QDir::System|QDir::NoDotAndDotDot))
                if(!removeEntry(child,depth+1))all=false;
            return all&&QDir().rmdir(path);
        }
#ifdef Q_OS_WIN
        const QString native=nativePath(path);
        const auto p=reinterpret_cast<LPCWSTR>(native.utf16());
        if (DeleteFileW(p))
            return true;
        // The read-only flag belongs to the file, including its other hard links.
        // Hold the file against rename/replacement while inspecting and changing it.
        const HANDLE handle = CreateFileW(p, FILE_READ_ATTRIBUTES | FILE_WRITE_ATTRIBUTES,
                FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
        if (handle != INVALID_HANDLE_VALUE) {
            BY_HANDLE_FILE_INFORMATION info = {};
            bool changed = false;
            if (GetFileInformationByHandle(handle, &info) && info.nNumberOfLinks == 1
                    && !(info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
                    && (info.dwFileAttributes & FILE_ATTRIBUTE_READONLY)) {
                changed = SetFileAttributesW(p, info.dwFileAttributes & ~FILE_ATTRIBUTE_READONLY);
            }
            CloseHandle(handle);
            if (changed && DeleteFileW(p))
                return true;
        }
#else
        if (QFile::remove(path))
            return true;
#endif
        return !QFileInfo::exists(path);
    }
    static bool removeOwned(const QDir& root,const QString& name,const QByteArray& expected){
        if(!validName(name)||!expected.startsWith("word-job-v1/"+name.toLatin1()+"/"))return false;
        const QString path=root.filePath(name);
        if(link(path))return false;
        if(!QFileInfo::exists(path))return true;
        const QDir dir(path);const QString marker=dir.filePath(markerName());
        DirectoryIdentity original(path, true);
        if(original.key(name)!=expected)return false;
        {
            DirectoryIdentity stable(path, false);
            if(!original.matches(stable)||!proof(marker,name))return false;
            bool all=true;
            for(const auto& entry:dir.entryInfoList(QDir::AllEntries|QDir::Hidden|QDir::System|QDir::NoDotAndDotDot)){
                if(entry.fileName()!=markerName()&&!removeEntry(entry,0))all=false;
            }
            if(!all||!QFile::remove(marker))return false;
        }
        if(root.rmdir(name))return true;
        restoreOwner(dir,name,original);
        return false;
    }
public:
    explicit WordExportWorkspace(const QString& tempRoot=QDir::tempPath())
        :root(tempRoot),temporary(root.filePath(prefix()+QUuid::createUuid().toString().mid(1,36).remove('-')+"-XXXXXX")){
        if(!temporary.isValid())return;
        const QDir dir(temporary.path());
        const QString ledger = safeLedger(root, true);
        if(ledger.isEmpty())return;
        const QString name = dir.dirName();
        DirectoryIdentity original(dir.absolutePath(), false);
        identity = original.key(name);
        if(identity.isEmpty()||!lease.acquire(QDir(ledger).filePath(name+".job"), true))return;
        owned=lease.setIdentity(identity)&&writeProof(dir.filePath(markerName()),name);
        if(!owned){lease.retire();return;}
        if(owned)temporary.setAutoRemove(false);
        Reap(root);
    }
    bool isValid()const{return owned;}
    QString path()const{return temporary.path();}
    static bool IsManaged(const QDir& dir){
        return validName(dir.dirName())&&!link(dir.absolutePath())&&proof(dir.filePath(markerName()),dir.dirName());
    }
    static void Reap(const QDir& root){
        const QString ledger=safeLedger(root,false);
        if(ledger.isEmpty())return;
        const QDir tickets(ledger);
        // Rotate temporarily locked tickets to the end to keep later exports moving.
        const auto files=tickets.entryInfoList({"*.job"},QDir::Files|QDir::NoSymLinks,QDir::Time|QDir::Reversed);
        int attempted=0;
        for(const auto& file:files){
            if(attempted==8)break;
            const QString name=file.completeBaseName();
            if(!validName(name))continue;
            WordExportLease finished;
            if(!finished.acquire(file.absoluteFilePath(),false))continue;
            ++attempted;
            if(removeOwned(root,name,finished.identity()))finished.retire();
            else finished.rotate();
        }
        // Keep the empty ledger: another constructor may already hold its path.
    }
    ~WordExportWorkspace(){
        if(!owned)return;
        try{
            const QString name=QDir(temporary.path()).dirName();
            if(removeOwned(root,name,identity)){lease.retire();return;}
            for(unsigned long delay:{40UL,120UL,300UL,700UL,1200UL}){
                QThread::msleep(delay);
                if(removeOwned(root,name,identity)){lease.retire();return;}
            }
            // Closing the lease leaves the ticket available to a future export.
        }catch(...){ /* Cleanup errors never interrupt the customer's next action. */ }
    }
};
#endif
