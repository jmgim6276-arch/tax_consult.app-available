#ifndef AUTOMATICUPDATE_H
#define AUTOMATICUPDATE_H
#include "manualupdates.h"
#include <QCryptographicHash>
#include <QFile>
#include <QDir>
#include <QStandardPaths>
#ifdef Q_OS_WIN
#include <windows.h>
#endif
namespace AutomaticUpdate {
inline QString Cache() {
#ifdef CAISHUI_AUTOMATIC_UPDATE_TEST
    const QString test=QString::fromLocal8Bit(qgetenv("CAISHUI_AUTOMATIC_TEST_CACHE"));
    if(!test.isEmpty()&&QDir::isAbsolutePath(test))return QDir().mkpath(test)?QDir::fromNativeSeparators(test):QString();
#endif
    const QString p=QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)+"/CaishuiAnalysis/AutomaticUpdates";
    return QDir().mkpath(p)?p:QString();
}
inline QString Registration() {
#ifdef CAISHUI_AUTOMATIC_UPDATE_TEST
    return "HKEY_CURRENT_USER\\Software\\CaishuiAnalysis\\Desktop\\CaishuiAutomaticUpdateTest";
#else
    return "HKEY_CURRENT_USER\\Software\\CaishuiAnalysis\\Desktop\\Shuicanmou2Acceptance";
#endif
}
inline bool Verify(const QString& file,const ManualUpdates::Release& release) {
    QFile input(file);if(!input.open(QIODevice::ReadOnly)||input.size()!=release.bytes)return false;
    QCryptographicHash hash(QCryptographicHash::Sha256);
    if(!hash.addData(&input)||QString::fromLatin1(hash.result().toHex())!=release.sha256)return false;
#ifdef Q_OS_WIN
    DWORD unused=0;const DWORD size=GetFileVersionInfoSizeW(reinterpret_cast<LPCWSTR>(file.utf16()),&unused);
    if(!size || size>1024*1024)return false;
    QByteArray buffer(int(size),0);VS_FIXEDFILEINFO* info=nullptr;UINT length=0;
    if(!GetFileVersionInfoW(reinterpret_cast<LPCWSTR>(file.utf16()),0,size,buffer.data()) ||
       !VerQueryValueW(buffer.data(),L"\\",reinterpret_cast<void**>(&info),&length) || length<sizeof(VS_FIXEDFILEINFO))return false;
    const QString version=QString("%1.%2.%3.%4").arg(HIWORD(info->dwFileVersionMS)).arg(LOWORD(info->dwFileVersionMS))
        .arg(HIWORD(info->dwFileVersionLS)).arg(LOWORD(info->dwFileVersionLS));
    return version==release.version;
#else
    return false;
#endif
}
inline bool Same(const ManualUpdates::Release& a,const ManualUpdates::Release& b) {
    return a.version==b.version&&a.sha256==b.sha256&&a.bytes==b.bytes&&a.source==b.source&&a.download==b.download;
}
}
#endif
