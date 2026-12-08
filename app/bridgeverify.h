#ifndef BRIDGEVERIFY_H
#define BRIDGEVERIFY_H
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QJsonObject>
#include <QJsonDocument>
#include "manualupdates.h"
#ifdef Q_OS_WIN
#include <qt_windows.h>
#endif

namespace BridgeVerify {
inline QByteArray digest(const QByteArray& data)
{
    return QCryptographicHash::hash(data, QCryptographicHash::Sha256).toHex();
}

inline QByteArray read(const QString& path, int maximum)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly) || file.size() <= 0 || file.size() > maximum)
        return {};
    const auto data = file.read(maximum + 1);
    return data.size() == file.size() ? data : QByteArray();
}

#ifdef Q_OS_WIN
// The signed 1201–1208 program tree already ships this 32-bit OpenSSL build.
// Hold a non-write-sharing file handle across the hash and load, and limit the
// dependency search to System32. The private VC runtime is pinned independently.
class Library {
public:
    Library(const QString& path, const char* expected) {
        const QString native = QDir::toNativeSeparators(path);
        handle = CreateFileW(reinterpret_cast<LPCWSTR>(native.utf16()), GENERIC_READ, FILE_SHARE_READ,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (handle == INVALID_HANDLE_VALUE || digest(read(path, 20*1024*1024)) != expected) return;
        module = LoadLibraryExW(reinterpret_cast<LPCWSTR>(native.utf16()), nullptr, 0x800);
    }
    ~Library() {
        if (module) FreeLibrary(module);
        if (handle != INVALID_HANDLE_VALUE) CloseHandle(handle);
    }
    template <class T> T function(const char* name) const {
        return module ? reinterpret_cast<T>(GetProcAddress(module, name)) : nullptr;
    }
    HMODULE module = nullptr;
private:
    Q_DISABLE_COPY(Library)
    HANDLE handle = INVALID_HANDLE_VALUE;
};
#endif

inline bool authenticate(const QString& program, const QByteArray& key, const QByteArray& payload,
                         const QByteArray& signature)
{
#ifdef Q_OS_WIN
    const QDir lib(QDir(program).filePath("runtime/python"));
    Library runtime(lib.filePath("vcruntime140.dll"),
                    "a9d7732a3c3de09f0601a7fa2555093dcb49f08e2fc62a86091461f0f38393ed");
    if (!runtime.module || key.size() != 32 || signature.size() != 64) return false;
    Library crypto(lib.filePath("libcrypto-1_1.dll"),
                   "1e95a63b165672accde92a9c9f8b9052c8f6357344f1376af9f916aeeb306da3");
    const auto initLib = crypto.function<int (*)(quint64, const void*)>("OPENSSL_init_crypto");
    const auto make = crypto.function<void* (*)(int, void*, const void*, size_t)>("EVP_PKEY_new_raw_public_key");
    const auto ctxNew = crypto.function<void* (*)()>("EVP_MD_CTX_new");
    const auto init = crypto.function<int (*)(void*, void**, void*, void*, void*)>("EVP_DigestVerifyInit");
    const auto verify = crypto.function<int (*)(void*, const void*, size_t, const void*, size_t)>("EVP_DigestVerify");
    const auto freeKey = crypto.function<void (*)(void*)>("EVP_PKEY_free");
    const auto freeCtx = crypto.function<void (*)(void*)>("EVP_MD_CTX_free");
    if (!initLib || !make || !ctxNew || !init || !verify || !freeKey || !freeCtx
            || initLib(0x80, nullptr) != 1) return false; // OPENSSL_INIT_NO_LOAD_CONFIG
    void* pub = make(1087, nullptr, key.constData(), size_t(key.size())); // NID_ED25519 in pinned DLL
    void* ctx = ctxNew();
    const bool good = ctx && pub && init(ctx, nullptr, nullptr, nullptr, pub) == 1
            && verify(ctx, signature.constData(), size_t(signature.size()),
                      payload.constData(), size_t(payload.size())) == 1;
    freeCtx(ctx);
    freeKey(pub);
    return good;
#else
    Q_UNUSED(program) Q_UNUSED(key) Q_UNUSED(payload) Q_UNUSED(signature)
    return false;
#endif
}

inline QJsonObject envelope(const QString& program, const QJsonObject& keys, const QByteArray& raw)
{
    const QJsonObject wrapper = QJsonDocument::fromJson(raw).object();
    const auto key = QByteArray::fromBase64(keys.value(wrapper.value("key_id").toString()).toString().toLatin1());
    const auto encoded = wrapper.value("payload").toString().toLatin1();
    const auto encodedSignature = wrapper.value("signature").toString().toLatin1();
    const auto payload = QByteArray::fromBase64(encoded);
    const auto signature = QByteArray::fromBase64(encodedSignature);
    if (wrapper.size() != 3 || payload.toBase64() != encoded || signature.toBase64() != encodedSignature
            || !authenticate(program, key, payload, signature)) return {};
    return QJsonDocument::fromJson(payload).object();
}

inline QJsonObject config(const QString& root)
{
    const auto bytes = read(QDir(root).filePath("update-config.json"), 65536);
    if (digest(bytes) != "0914a52a7c7a22aa85b15141a9bc87c71fc56f01af0bc6325ff7da59f22345b1") return {};
    return QJsonDocument::fromJson(bytes).object();
}

inline bool trusted(const QUrl& feed, const QUrl& link)
{
    return link.isValid() && link.scheme() == "https" && link.host() == feed.host()
        && link.port(443) == 443 && link.userInfo().isEmpty() && !link.hasFragment()
        && link.path().startsWith('/');
}
}
#endif
