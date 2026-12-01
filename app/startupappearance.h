#pragma once

#include <QIcon>
#include <QPainter>
#include <QPixmap>

namespace StartupAppearance {

inline QIcon WindowIcon()
{
    static const QIcon icon(QStringLiteral(":/branding/caishui.ico"));
    return icon;
}

inline QPixmap SplashPixmap(qreal devicePixelRatio)
{
    const qreal scale = qMax(qreal(1), devicePixelRatio);
    QPixmap pixmap(qRound(480 * scale), qRound(300 * scale));
    pixmap.setDevicePixelRatio(scale);
    pixmap.fill(QColor("#1F6FEB"));
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::TextAntialiasing);
    painter.setPen(Qt::white);
    painter.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 28, QFont::Bold));
    painter.drawText(QRect(24, 76, 432, 64), Qt::AlignCenter, QStringLiteral("税参谋2.0"));
    painter.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 13));
    painter.drawText(QRect(24, 154, 432, 32), Qt::AlignCenter, QStringLiteral("风险分析与智能算税"));
    return pixmap;
}

} // namespace StartupAppearance
