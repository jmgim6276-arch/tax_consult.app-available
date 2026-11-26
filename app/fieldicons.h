#pragma once

#include <QIcon>
#include <QPainter>

namespace FieldIcons {
inline QIcon draw(bool edit)
{
    QPixmap pixmap(40,40);pixmap.setDevicePixelRatio(2);pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);painter.setRenderHint(QPainter::Antialiasing);
    // QPainter already applies the pixmap's device pixel ratio.
    painter.setPen(QPen(QColor(edit?"#37668F":"#1768B3"),1.5,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));
    if(edit) {
        painter.drawRoundedRect(QRectF(2.5,2.5,11,14),1.5,1.5);
        painter.drawLine(QPointF(5,6),QPointF(10,6));painter.drawLine(QPointF(5,9),QPointF(8,9));
        painter.drawLine(QPointF(10,15),QPointF(17,8));
        painter.drawLine(QPointF(11.5,16.5),QPointF(18.5,9.5));
        painter.drawLine(QPointF(10,15),QPointF(11.5,16.5));
    } else {
        painter.drawEllipse(QRectF(2.5,2.5,15,15));
        QFont font=painter.font();font.setPixelSize(13);font.setBold(true);painter.setFont(font);
        painter.drawText(QRectF(2.5,2,15,16),Qt::AlignCenter,QStringLiteral("?"));
    }
    painter.end();
    return QIcon(pixmap);
}

inline QIcon edit()
{
    static const QIcon icon=draw(true);
    return icon;
}

inline QIcon help()
{
    static const QIcon icon=draw(false);
    return icon;
}
}
