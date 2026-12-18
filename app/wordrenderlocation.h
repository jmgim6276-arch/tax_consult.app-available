#ifndef WORDRENDERLOCATION_H
#define WORDRENDERLOCATION_H

#include <QDir>
#include <QFileInfo>
#include <QProcessEnvironment>
#include <QStringList>
#include <QTemporaryDir>
#include <QTemporaryFile>
#ifdef Q_OS_WIN
#include "wordexportwindowspath.h"
#include <windows.h>
#include <aclapi.h>
#include <sddl.h>
#endif

class WordRenderLocation {
    Q_DISABLE_COPY(WordRenderLocation)
    QString selected;
    QStringList otherRoots;
    bool redirected = false;
#ifdef Q_OS_WIN
    class Handle {
        Q_DISABLE_COPY(Handle)
    public:
        HANDLE value = INVALID_HANDLE_VALUE;
        Handle() = default;
        ~Handle() { if (value != INVALID_HANDLE_VALUE && value) CloseHandle(value); }
    } localRoot, profileRoot;
    struct SecurityMemory {
        PSECURITY_DESCRIPTOR value = nullptr;
        ~SecurityMemory() { if (value) LocalFree(value); }
    };
    // The job, renderer and private Chromium cache append further path components.
    // Edge's file URLs/profile bypass Qt long-path support. Matched Windows probes
    // accept a 152-character root; 165--236 may fail even when all Qt I/O succeeds.
    static bool fitsBrowser(const QString& path) { return path.size() <= 152; }
    static bool canStage(const QString& path) {
        QTemporaryDir directory(QDir(path).filePath("caishui-probe-XXXXXX"));
        if (!directory.isValid()) return false;
        QTemporaryFile probe(directory.filePath("write-XXXXXX"));
        if (!probe.open() || probe.write("xy",2)!=2 || !probe.seek(0)
                || probe.write("z",1)!=1 || !probe.flush()) return false;
        QFile verification(probe.fileName());
        if (!verification.open(QIODevice::ReadOnly) || verification.read(3)!="zy") return false;
        verification.close();
        probe.close();
        return probe.rename(directory.filePath("verified.tmp"));
    }
    static bool localDrive(const QString& path) {
        if (path.size() < 3 || !path.at(0).isLetter() || path.at(1) != ':' || path.at(2) != '/')
            return false;
        const QString root = QDir::toNativeSeparators(path.left(3));
        return GetDriveTypeW(reinterpret_cast<LPCWSTR>(root.utf16())) == DRIVE_FIXED;
    }
    static bool ordinaryAncestors(QString path) {
        for (;;) {
            const auto native = WordExportWindowsPath(path);
            DWORD flags = GetFileAttributesW(reinterpret_cast<LPCWSTR>(native.utf16()));
            if (flags == INVALID_FILE_ATTRIBUTES || !(flags & FILE_ATTRIBUTE_DIRECTORY) ||
                    (flags & FILE_ATTRIBUTE_REPARSE_POINT)) return false;
            const QString parent = QFileInfo(path).absolutePath();
            if (parent == path) return true;
            path = parent;
        }
    }
    static QByteArray currentUser() {
        Handle token;
        if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token.value)) return {};
        DWORD size = 0;
        GetTokenInformation(token.value, TokenUser, nullptr, 0, &size);
        if (!size || size > 65536) return {};
        QByteArray data(int(size), 0);
        if (!GetTokenInformation(token.value, TokenUser, data.data(), size, &size)) return {};
        PSID user = reinterpret_cast<TOKEN_USER*>(data.data())->User.Sid;
        if (!IsValidSid(user)) return {};
        return QByteArray(reinterpret_cast<const char*>(user), int(GetLengthSid(user)));
    }
    static bool owned(HANDLE handle, PSID user, bool privateAcl) {
        PSID owner = nullptr;
        PACL acl = nullptr;
        SecurityMemory security;
        if (GetSecurityInfo(handle, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION,
                &owner, nullptr, &acl, nullptr, &security.value) != ERROR_SUCCESS ||
                !owner || !EqualSid(owner, user)) return false;
        if (!privateAcl) return true;
        SECURITY_DESCRIPTOR_CONTROL control = 0;
        DWORD revision = 0;
        if (!acl || !GetSecurityDescriptorControl(security.value, &control, &revision) ||
                !(control & SE_DACL_PROTECTED)) return false;
        bool userFull = false;
        for (DWORD i = 0; i < acl->AceCount; ++i) {
            void* raw = nullptr;
            if (!GetAce(acl, i, &raw)) return false;
            auto* ace = static_cast<ACCESS_ALLOWED_ACE*>(raw);
            if (ace->Header.AceType != ACCESS_ALLOWED_ACE_TYPE ||
                    (ace->Header.AceFlags & (OBJECT_INHERIT_ACE | CONTAINER_INHERIT_ACE | INHERIT_ONLY_ACE))
                    != (OBJECT_INHERIT_ACE | CONTAINER_INHERIT_ACE)) return false;
            PSID sid = &ace->SidStart;
            if (EqualSid(sid, user)) userFull |= (ace->Mask & FILE_ALL_ACCESS) == FILE_ALL_ACCESS;
            else if (!IsWellKnownSid(sid, WinLocalSystemSid)) return false;
        }
        return userFull;
    }
    static HANDLE openDirectory(const QString& path) {
        const auto native = WordExportWindowsPath(path);
        const HANDLE handle = CreateFileW(reinterpret_cast<LPCWSTR>(native.utf16()), READ_CONTROL | FILE_READ_ATTRIBUTES,
                FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
                FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
        BY_HANDLE_FILE_INFORMATION info = {};
        if (handle == INVALID_HANDLE_VALUE) return handle;
        if (GetFileInformationByHandle(handle, &info) && (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                !(info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) return handle;
        CloseHandle(handle);
        return INVALID_HANDLE_VALUE;
    }
    static bool createPrivateRoot(const QString& path, PSID user) {
        LPWSTR sid = nullptr;
        if (!ConvertSidToStringSidW(user, &sid)) return false;
        const QString id = QString::fromWCharArray(sid);
        LocalFree(sid);
        const QString rules = "O:" + id + "D:P(A;OICI;FA;;;" + id + ")(A;OICI;FA;;;SY)";
        SecurityMemory security;
        if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(reinterpret_cast<LPCWSTR>(rules.utf16()),
                SDDL_REVISION_1, &security.value, nullptr)) return false;
        SECURITY_ATTRIBUTES attributes = {sizeof(SECURITY_ATTRIBUTES), security.value, FALSE};
        const QString native = WordExportWindowsPath(path);
        const auto name = reinterpret_cast<LPCWSTR>(native.utf16());
        if (!CreateDirectoryW(name, &attributes)) return GetLastError() == ERROR_ALREADY_EXISTS;
        if (QFileInfo(path).fileName().startsWith('.')) {
            const DWORD flags = GetFileAttributesW(name);
            if (flags != INVALID_FILE_ATTRIBUTES) SetFileAttributesW(name, flags | FILE_ATTRIBUTE_HIDDEN);
        }
        return true;
    }
    static QString openPrivate(const QString& parent, bool create, PSID user, const QString& leaf, Handle& held) {
        if (parent.size() <= 3 || !localDrive(parent) || !ordinaryAncestors(parent)) return {};
        const QString path = QDir(parent).filePath(leaf);
        if (!fitsBrowser(path) || (!create && !QFileInfo(path).isDir())) return {};
        Handle base;
        base.value = openDirectory(parent);
        if (base.value == INVALID_HANDLE_VALUE || !owned(base.value, user, false)) return {};
        if (create && !createPrivateRoot(path, user)) return {};
        HANDLE handle = openDirectory(path);
        if (handle == INVALID_HANDLE_VALUE) return {};
        if (!owned(handle, user, true)) { CloseHandle(handle); return {}; }
        held.value = handle;
        return path;
    }
#endif
public:
    explicit WordRenderLocation(const QString& temp = QDir::tempPath(),bool create = true, const QString& failedRoot = {}) {
#ifdef Q_OS_WIN
        const auto env = QProcessEnvironment::systemEnvironment();
        const QString preferred = QDir::cleanPath(QDir::fromNativeSeparators(temp));
        if (failedRoot.isEmpty() && localDrive(preferred) && fitsBrowser(preferred) && (!create || canStage(preferred))) selected = preferred;
        QByteArray sid = currentUser();
        if (sid.isEmpty()) return;
        const bool needsFallback = selected.isEmpty();
        const QString local = QDir::fromNativeSeparators(env.value("LOCALAPPDATA"));
        const QString profile = QDir::fromNativeSeparators(env.value("USERPROFILE"));
        const auto first = openPrivate(local, create && needsFallback, sid.data(), QStringLiteral("税参谋2.0-WordTemp"), localRoot);
        const auto available=[&](const QString& candidate){
            return !candidate.isEmpty() && candidate.compare(failedRoot,Qt::CaseInsensitive)!=0
                && (!create || canStage(candidate));
        };
        const bool useFirst = needsFallback && available(first);
        const auto second = openPrivate(profile, create && needsFallback && !useFirst, sid.data(), QStringLiteral(".税参谋2.0-WordTemp"), profileRoot);
        if (needsFallback) {
            if (useFirst) selected=first;
            else if (available(second)) selected=second;
            redirected = !selected.isEmpty();
            if (redirected && localDrive(preferred) && ordinaryAncestors(preferred)) otherRoots << preferred;
        }
        for (const QString& path : {first, second}) {
            if (!path.isEmpty() && path != selected) otherRoots << path;
        }
#else
        Q_UNUSED(create);
        if(failedRoot.isEmpty())selected=temp;
#endif
    }
    QString path() const { return selected; }
    QStringList alternateCleanupRoots() const { return otherRoots; }
    bool usesPrivateFallback() const { return redirected; }
};
#endif
