#ifndef ACCOUNTPRESENTATION_H
#define ACCOUNTPRESENTATION_H
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QLabel>
#include <QPainter>
#include <QStandardPaths>
#include <QWidget>
#include "startupappearance.h"
namespace AccountPresentation {
inline QLabel* Text(const QString& text, const char* name, QWidget* parent) {
    auto* label = new QLabel(text, parent);
    label->setObjectName(name); label->setTextFormat(Qt::PlainText); label->setWordWrap(true); return label;
}
inline void Style(QWidget* widget) {
    QFile file(":/account/account.qss");
    if (file.open(QIODevice::ReadOnly)) widget->setStyleSheet(QString::fromUtf8(file.readAll()));
}
// Original references stay private. Draw only the image region at runtime.
class Image : public QWidget {
public:
    Image(bool support, QWidget* parent) : QWidget(parent), m_support(support) {
        setObjectName(support ? "accountSupportImage" : "accountLogo");
        setAccessibleName(support ? QStringLiteral("售后联系二维码") : QStringLiteral("软件标识"));
        const QStringList roots {
            QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)+"/CaishuiAnalysis/account-images",
            QCoreApplication::applicationDirPath()+"/account-images"};
        for (const QString& root : roots) {
            QImage image(QDir(root).filePath(support ? "support.png" : "logo.png"));
            if (!image.isNull()) { m_image=image; m_source=image.rect(); break; }
            image.load(QDir(root).filePath(support ? "reference-my.png" : "reference-login.png"));
            const QRect region = support ? QRect(663,475,207,207) : QRect(96,0,86,80);
            if (!image.isNull() && image.rect().contains(region)) { m_image=image; m_source=region; break; }
        }
        setFixedSize(support ? QSize(207,207) : QSize(86,80));
    }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this); painter.fillRect(rect(),Qt::white);
        if (!m_image.isNull()) {
            QSizeF size(m_source.size()); size.scale(QSizeF(this->size()),Qt::KeepAspectRatio);
            const QRectF target(QPointF((width()-size.width())/2,(height()-size.height())/2),size);
            painter.setRenderHint(QPainter::SmoothPixmapTransform,!m_support); painter.drawImage(target,m_image,m_source);
        } else if (m_support) {
            painter.setPen(QColor("#475569")); painter.drawText(rect().adjusted(12,12,-12,-12),Qt::AlignCenter|Qt::TextWordWrap,QStringLiteral("客服图片待配置\n请联系软件提供方"));
        } else StartupAppearance::WindowIcon().paint(&painter,rect());
    }
private:
    const bool m_support; QImage m_image; QRect m_source;
};
}
#endif
