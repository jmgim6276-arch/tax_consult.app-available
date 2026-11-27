#pragma once
#include <QCoreApplication>
#include <QDir>

// Paths correspond to the aliases in originalhelp.qrc and sourceinfo.qrc.
namespace ExternalHelpAssets {
inline QString path(const QString& alias)
{
    if (!alias.startsWith(":/") || alias.contains("..") || alias.contains('\\'))
        return {};
    return QDir(QCoreApplication::applicationDirPath()).filePath("assets/" + alias.mid(2));
}
}
