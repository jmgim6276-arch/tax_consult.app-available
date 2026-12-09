#ifndef ACCOUNTPRESENTATION_H
#define ACCOUNTPRESENTATION_H
#include "externalhelpassets.h"
#include "contentcatalog.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QInputMethodEvent>
#include <QStyleOptionFrame>
#include <QTextDocument>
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
// Qt5.9 attenuates native placeholder text. Draw an opaque hint while retaining
// native editing, selection, masking, IME and accessible input controls.
class HintLineEdit : public QLineEdit {
public:
    explicit HintLineEdit(QWidget* parent) : QLineEdit(parent) {}
    void SetHint(const QString& hint) { m_hint=hint; setAccessibleDescription(hint); update(); }
protected:
    void inputMethodEvent(QInputMethodEvent* event) override {
        m_preediting=!event->preeditString().isEmpty(); QLineEdit::inputMethodEvent(event); update();
    }
    void focusOutEvent(QFocusEvent* event) override { QLineEdit::focusOutEvent(event); m_preediting=false; update(); }
    void paintEvent(QPaintEvent* event) override {
        QLineEdit::paintEvent(event);
        if (!text().isEmpty() || m_hint.isEmpty() || m_preediting || echoMode()!=QLineEdit::Normal) return;
        QStyleOptionFrame option; initStyleOption(&option);
        QRect area=style()->subElementRect(QStyle::SE_LineEditContents,&option,this).adjusted(2,0,-2,0);
        const auto margins=textMargins(); area.adjust(margins.left(),margins.top(),-margins.right(),-margins.bottom());
        QPainter painter(this); painter.setFont(font()); painter.setPen(QColor("#596572"));
        painter.drawText(area,(alignment() & Qt::AlignHorizontal_Mask)|Qt::AlignVCenter,fontMetrics().elidedText(m_hint,Qt::ElideRight,area.width()));
    }
private:
    QString m_hint;
    bool m_preediting=false;
};
class HintTextEdit : public QPlainTextEdit {
public:
    explicit HintTextEdit(QWidget* parent) : QPlainTextEdit(parent) {}
    void SetHint(const QString& hint) { m_hint=hint; setAccessibleDescription(hint); viewport()->update(); }
protected:
    void inputMethodEvent(QInputMethodEvent* event) override {
        m_preediting=!event->preeditString().isEmpty(); QPlainTextEdit::inputMethodEvent(event); viewport()->update();
    }
    void focusOutEvent(QFocusEvent* event) override { QPlainTextEdit::focusOutEvent(event); m_preediting=false; viewport()->update(); }
    void paintEvent(QPaintEvent* event) override {
        QPlainTextEdit::paintEvent(event);
        if (!toPlainText().isEmpty() || m_hint.isEmpty() || m_preediting) return;
        const qreal margin=document()->documentMargin(); QRectF area(viewport()->rect()); area.adjust(margin,margin,-margin,-margin);
        QPainter painter(viewport()); painter.setFont(font()); painter.setPen(QColor("#596572"));
        painter.drawText(area,Qt::AlignTop|Qt::AlignLeft|Qt::TextWordWrap,m_hint);
    }
private:
    QString m_hint;
    bool m_preediting=false;
};
// Original references stay private. Draw only the image region at runtime.
class Image : public QWidget {
public:
    Image(bool support, QWidget* parent) : QWidget(parent), m_support(support) {
        setObjectName(support ? "accountSupportImage" : "accountLogo");
        setAccessibleName(support ? QStringLiteral("售后联系二维码") : QStringLiteral("软件标识"));
        setFixedSize(support ? QSize(207,207) : QSize(86,80));
        Reload();
    }
    void Reload() {
        const bool support=m_support;
        m_image=QImage(); m_source=QRect();
        const QString contentKey=support?"support-qr":"support-logo";
        const bool managed=ContentCatalog::Managed(contentKey);
        if(managed) {
            const QString path=ContentCatalog::Path(contentKey);
            const QImage image=path.isEmpty() ? QImage() : QImage(path);
            if(!image.isNull()) {
                m_image=image;m_source=image.rect();
                const auto crop=ContentCatalog::Current().entries.value(contentKey).value("catalog").toObject().value("cropRect").toArray();
                if(crop.size()==4) {const QRect region(crop[0].toInt(),crop[1].toInt(),crop[2].toInt(),crop[3].toInt());if(image.rect().contains(region))m_source=region;}
            }
        }
        const QStringList roots {
            QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)+"/CaishuiAnalysis/account-images",
            QCoreApplication::applicationDirPath()+"/account-images"};
        for (const QString& root : roots) {
            if(managed)break;
            QImage image(QDir(root).filePath(support ? "support.png" : "logo.png"));
            if (!image.isNull()) { m_image=image; m_source=image.rect(); break; }
            image.load(QDir(root).filePath(support ? "reference-my.png" : "reference-login.png"));
            const QRect region = support ? QRect(663,475,207,207) : QRect(96,0,86,80);
            if (!image.isNull() && image.rect().contains(region)) { m_image=image; m_source=region; break; }
        }
        if (!support && !managed && m_image.isNull()) {
            m_image.load(ExternalHelpAssets::path(":/original-help/kxczlogin.gif"));
            m_source = m_image.rect();
        }
        update();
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
