#ifndef BRIDGEUPDATE_H
#define BRIDGEUPDATE_H
#include <QStringList>
#include <QFile>
#include <QDir>
#include <QRegularExpression>
namespace BridgeUpdate {
inline QString staged(const QString& root)
{
    QFile marker(QDir(root).filePath("state/bridge1209.ready"));
    if(!marker.open(QIODevice::ReadOnly) || marker.size()!=64)return {};
    const auto digest=QString::fromLatin1(marker.read(65));
    return QRegularExpression("^[0-9a-f]{64}$").match(digest).hasMatch()?digest:QString();
}
int run(const QStringList& args);
}
#endif
