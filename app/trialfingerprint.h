#ifndef TRIALFINGERPRINT_H
#define TRIALFINGERPRINT_H

#include <algorithm>
#include <QByteArray>
#include <QCryptographicHash>
#include <QUuid>
#include <QtEndian>
#ifdef Q_OS_WIN
#include <qt_windows.h>
#endif

namespace TrialFingerprint {
// RawSMBIOSData starts with four version bytes and a little-endian table length.
inline QByteArray fromTable(const QByteArray& buffer)
{
    if (buffer.size() < 8)
        return {};
    const auto* bytes = reinterpret_cast<const uchar*>(buffer.constData());
    const quint32 length = qFromLittleEndian<quint32>(bytes + 4);
    if (length > static_cast<quint32>(buffer.size() - 8))
        return {};
    const int end = 8 + static_cast<int>(length);
    for (int pos = 8; end - pos >= 4; ) {
        const int type = bytes[pos];
        const int header = bytes[pos + 1];
        if (header < 4 || header > end - pos || type == 127)
            return {};
        if (type == 1 && header >= 24) {
            QByteArray uuid = buffer.mid(pos + 8, 16);
            // SMBIOS 2.6 and later use little endian for the first three fields.
            if (bytes[1] > 2 || (bytes[1] == 2 && bytes[2] >= 6)) {
                std::reverse(uuid.begin(), uuid.begin() + 4);
                std::reverse(uuid.begin() + 4, uuid.begin() + 6);
                std::reverse(uuid.begin() + 6, uuid.begin() + 8);
            }
            const QByteArray id = QUuid::fromRfc4122(uuid).toString().mid(1, 36).toLatin1();
            if (uuid == QByteArray(16, 0) || uuid == QByteArray(16, char(0xff))
                    || id == "03000200-0400-0500-0006-000700080009")
                return {};
            return QCryptographicHash::hash("scm-trial-fp-v1|" + id, QCryptographicHash::Sha256).toHex();
        }
        pos += header;
        while (end - pos >= 2 && (bytes[pos] != 0 || bytes[pos + 1] != 0))
            ++pos;
        if (end - pos < 2)
            return {};
        pos += 2;
    }
    return {};
}

inline QByteArray read()
{
#ifdef Q_OS_WIN
    using ReadFirmwareTable = UINT (WINAPI*)(DWORD, DWORD, PVOID, DWORD);
    const auto readTable = reinterpret_cast<ReadFirmwareTable>(
        GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetSystemFirmwareTable"));
    const DWORD rawSmbios = 0x52534d42; // 'RSMB'
    const UINT size = readTable ? readTable(rawSmbios, 0, nullptr, 0) : 0;
    if (size < 8 || size > 16U * 1024 * 1024)
        return {};
    QByteArray buffer(int(size), 0);
    if (readTable(rawSmbios, 0, buffer.data(), size) == size)
        return fromTable(buffer);
#endif
    return {};
}
}
#endif
