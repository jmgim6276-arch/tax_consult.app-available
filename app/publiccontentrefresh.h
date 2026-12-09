#pragma once
#include "accounttransport.h"
#include "contentcatalog.h"
#include <QImageReader>
#include <QLockFile>

// This worker owns only public material. No access token, client or workspace object crosses threads.
class PublicContentRefresh final : public QThread {
public:
    PublicContentRefresh(const QUrl& origin, const QString& directory, const QString& legacyDirectory = {})
        : m_origin(origin), m_directory(directory), m_legacyDirectory(legacyDirectory) {}
    ~PublicContentRefresh() override { requestInterruption(); wait(); }
    ContentCatalog::Snapshot result;

protected:
    void run() override {
        result = ContentCatalog::Snapshot();
        result.allowBundledFallback = false;
        if (!QDir().mkpath(m_directory)) return;
        QLockFile lock(m_directory + "/refresh.lock");
        if (!lock.tryLock(0)) {
            if (lock.error()!=QLockFile::LockFailedError) return;
            for (int i=0; i<150 && !isInterruptionRequested(); ++i) {
                if (lock.tryLock(0)) { readCache(); return; }
                msleep(100);
            }
            return;
        }
        const auto manifest = fetch("/api/v2/content/public");
        if (isInterruptionRequested()) return;
        if (!manifest.error.isEmpty() || manifest.status!=200) {
            if (manifest.status!=401 && manifest.status!=403) readCache();
            else invalidateCache();
            return;
        }
        ContentCatalog::Snapshot next;
        // Once a replacement/withdrawal is observed, an older publication cannot be used as fallback.
        if (!ContentCatalog::ParseManifest(manifest.body,&next) || !publicKeys(next)) {
            invalidateCache();
            return;
        }
        if (!ContentCatalog::SaveManifest(m_directory,"public",manifest.body)) return;
        next.directory = m_directory;
        for (const auto& entry: next.entries) {
            if (isInterruptionRequested()) return;
            if (!ContentCatalog::Available(entry,next.selectedOn)) continue;
            QFile f(m_directory + "/" + entry["sha256"].toString());
            if (f.open(QIODevice::ReadOnly) && f.size()==entry["bytes"].toInt()) {
                QCryptographicHash hash(QCryptographicHash::Sha256);
                if (hash.addData(&f) && hash.result().toHex()==entry["sha256"].toString().toLatin1()) continue;
            }
            f.close();
            const auto blob = fetch(entry["url"].toString());
            if (!blob.error.isEmpty() || blob.status!=200 || !ContentCatalog::SavePayload(m_directory,entry,blob.body)) return;
        }
        if (validFiles(next)) result = next;
    }
private:
    const QUrl m_origin;
    const QString m_directory;
    const QString m_legacyDirectory;
    void invalidateCache() {
        // Leave a durable denial, so an older per-window cache cannot be selected offline.
        QSaveFile pointer(ContentCatalog::CachePointer(m_directory,"public"));
        if (pointer.open(QIODevice::WriteOnly) && pointer.write("{}")==2) pointer.commit();
    }
    AccountReply fetch(const QString& path) {
        AccountTransport request(m_origin,path,{}, {},true,nullptr,16*1024*1024);
        request.start();
        while (!request.wait(75)) {
            if (isInterruptionRequested()) request.requestInterruption();
        }
        return request.reply;
    }
    static bool publicKeys(const ContentCatalog::Snapshot& data) {
        for (const auto& key: data.entries.keys())
            if (key!="support-config" && key!="support-qr" && key!="support-logo") return false;
        return true;
    }
    static bool validFiles(const ContentCatalog::Snapshot& data) {
        for(auto i=data.entries.constBegin(); i!=data.entries.constEnd(); ++i) {
            if (!ContentCatalog::Available(i.value(),data.selectedOn)) continue;
            const QString path=data.directory+"/"+i.value()["sha256"].toString();
            if (i.key()=="support-config") {
                QFile f(path);
                if (!f.open(QIODevice::ReadOnly) || !QJsonDocument::fromJson(f.readAll()).isObject()) return false;
            } else {
                QImageReader image(path);
                const QSize size=image.size();
                if (size.isEmpty() || size.width()>8192 || size.height()>8192 ||
                    qint64(size.width())*size.height()>24000000 || image.read().isNull()) return false;
            }
        }
        return true;
    }
    void readCache() {
        ContentCatalog::Snapshot existing;
        const bool useLegacy=!m_legacyDirectory.isEmpty() && !QFile::exists(ContentCatalog::CachePointer(m_directory,"public"));
        const QString directory=useLegacy ? m_legacyDirectory : m_directory;
        if (ContentCatalog::LoadVerifiedCache(directory,"public",&existing) && publicKeys(existing) && validFiles(existing))
            result=existing;
    }
};
