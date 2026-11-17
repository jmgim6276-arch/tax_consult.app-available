#pragma once

#include <QFontDatabase>
#include <QIcon>
#include <QPainter>
#include <QPixmap>

namespace StartupAppearance {

inline QIcon WindowIcon()
{
    static const QIcon icon = [] {
        const int fontId = QFontDatabase::addApplicationFont(
            ":/historical/fontawesome4/fonts/fontawesome-webfont.ttf");
        const QStringList families = QFontDatabase::applicationFontFamilies(fontId);
        QIcon result;
        for (int size : {32, 64}) {
            QPixmap pixmap(size, size);
            pixmap.fill(Qt::transparent);
            QPainter painter(&pixmap);
            painter.setRenderHint(QPainter::Antialiasing);
            painter.setRenderHint(QPainter::TextAntialiasing);
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor("#1F6FEB"));
            const qreal margin = size / 32.0;
            painter.drawEllipse(QRectF(margin, margin, size - 2 * margin, size - 2 * margin));
            QFont font(families.isEmpty() ? QStringLiteral("Microsoft YaHei UI") : families.first());
            font.setPixelSize(qRound(size * (families.isEmpty() ? 0.34 : 0.60)));
            painter.setFont(font);
            painter.setPen(Qt::white);
            painter.drawText(pixmap.rect(), Qt::AlignCenter,
                families.isEmpty() ? QStringLiteral("财税") : QString(QChar(0xf080)));
            painter.end();
            result.addPixmap(pixmap);
        }
        return result;
    }();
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
