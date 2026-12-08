#include "bridgeverify.h"
#include <QCoreApplication>
#include <cstdio>

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    if (argc != 4) return 1;
    const auto args = app.arguments();
    const auto keys = BridgeVerify::config(args[1]).value("public_keys").toObject();
    if (keys.isEmpty()) return 2;
    const auto raw = BridgeVerify::read(args[3], 32768);
    const auto valid = BridgeVerify::envelope(args[2], keys, raw);
    if (valid.value("type").toString() != "release-receipt") return 3;
    auto bad = QJsonDocument::fromJson(raw).object();
    auto decoded = QByteArray::fromBase64(bad.value("payload").toString().toLatin1());
    decoded.append(' ');
    bad.insert("payload", QString::fromLatin1(decoded.toBase64()));
    if (!BridgeVerify::envelope(args[2], keys, QJsonDocument(bad).toJson()).isEmpty()) return 4;
    if (!BridgeVerify::envelope(args[2], {}, raw).isEmpty()) return 5;
    std::puts("passed archived production receipt, tampered payload, untrusted key");
}
