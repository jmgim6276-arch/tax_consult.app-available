#include "accountstore.h"
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QSaveFile>
#ifdef Q_OS_WIN
#include <windows.h>
#include <wincrypt.h>
#include <bcrypt.h>
#endif

QString AccountStore::RandomSecret()
{
#ifdef Q_OS_WIN
    QByteArray bytes(32, '\0');
    if (BCryptGenRandom(nullptr, reinterpret_cast<PUCHAR>(bytes.data()), ULONG(bytes.size()), 2) == 0)
        return QString::fromLatin1(bytes.toBase64(QByteArray::Base64UrlEncoding | QByteArray::OmitTrailingEquals));
#endif
    return QString();
}

bool AccountStore::Read(QJsonObject* value) const
{
    QFile file(QDir(m_directory).filePath("session.dpapi"));
    if (!file.exists()) { *value = QJsonObject(); return true; }
    if (!file.open(QIODevice::ReadOnly) || file.size() > 32768) return false;
#ifdef Q_OS_WIN
    QByteArray bytes = file.readAll();
    DATA_BLOB in = { DWORD(bytes.size()), reinterpret_cast<BYTE*>(bytes.data()) }, out = {};
    if (!CryptUnprotectData(&in, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out)) return false;
    QByteArray plain(reinterpret_cast<char*>(out.pbData), int(out.cbData));
    SecureZeroMemory(out.pbData, out.cbData); LocalFree(out.pbData);
    const QJsonDocument document = QJsonDocument::fromJson(plain); plain.fill('\0');
    if (!document.isObject()) return false;
    *value = document.object(); return true;
#else
    return false;
#endif
}

bool AccountStore::Write(const QJsonObject& value) const
{
#ifdef Q_OS_WIN
    QByteArray plain = QJsonDocument(value).toJson(QJsonDocument::Compact);
    DATA_BLOB in = { DWORD(plain.size()), reinterpret_cast<BYTE*>(plain.data()) }, out = {};
    const bool protectedOk = CryptProtectData(&in, L"Caishui account", nullptr, nullptr, nullptr,
                                             CRYPTPROTECT_UI_FORBIDDEN, &out);
    plain.fill('\0');
    if (!protectedOk) return false;
    const QByteArray bytes(reinterpret_cast<char*>(out.pbData), int(out.cbData));
    LocalFree(out.pbData);
    QSaveFile file(QDir(m_directory).filePath("session.dpapi"));
    file.setDirectWriteFallback(false);
    return file.open(QIODevice::WriteOnly) && file.write(bytes) == bytes.size() && file.commit();
#else
    Q_UNUSED(value); return false;
#endif
}
