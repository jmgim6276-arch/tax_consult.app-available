#pragma once
#include <QApplication>
#include <QDesktopWidget>
#include <QHelpEvent>
#include <QIcon>
#include <QPainter>
#include <QPlainTextEdit>
#include <QPointer>
#include <QTimer>
#include <QToolTip>

// All sizes are logical (Qt applies display scaling once).
namespace RemarkStyle {
inline QFont font() {
    QFont f(QStringLiteral("Microsoft YaHei UI"));
    f.setPixelSize(13);
    f.setWeight(QFont::Normal);
    return f;
}
inline QString fontRule() {
    return QStringLiteral("font-family:'Microsoft YaHei UI';font-size:13px;font-weight:400;font-style:normal;");
}
inline void paint(QPainter &p) {
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(QColor("#276386"), 1.2));
    p.drawEllipse(QRectF(1.7,1.7,12.6,12.6));
    p.drawLine(QPointF(8,7),QPointF(8,11.4));
    p.setBrush(QColor("#276386")); p.setPen(Qt::NoPen);
    p.drawEllipse(QPointF(8,5),0.86,0.86);
}
inline QIcon icon() {
    QPixmap px(64,64);
    px.fill(Qt::transparent);
    QPainter p(&px);
    p.scale(4,4);
    paint(p);
    p.end();
    return QIcon(px);
}
}

// Pure annotation. No activation, dialog or keyboard focus.
class RemarkIcon : public QWidget
{
public:
    explicit RemarkIcon(QWidget *parent):QWidget(parent) {
        setFixedSize(16,16);
        setFocusPolicy(Qt::NoFocus);
        setAttribute(Qt::WA_NoMousePropagation);
        setProperty("remarkIcon",true);
        setToolTipDuration(30000);
    }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        RemarkStyle::paint(p);
    }
    bool event(QEvent *e) override {
        if (e->type()==QEvent::ToolTip && !property("fullRemarkText").toString().isEmpty()) {
            showFullRemark();
            return true;
        }
        if ((e->type()==QEvent::Hide || e->type()==QEvent::WindowDeactivate) && m_note)
            m_note->close();
        return QWidget::event(e);
    }
private:
    // A multi-section explanation can be taller than the work area. A native
    // tooltip would be clipped and cannot be scrolled on a small display.
    void showFullRemark() {
        if (m_note && m_note->isVisible()) return;
        QToolTip::hideText();
        auto *note=new QPlainTextEdit(this);
        m_note=note;
        note->setWindowFlags(Qt::ToolTip | Qt::FramelessWindowHint | Qt::WindowDoesNotAcceptFocus);
        note->setObjectName("fullHoverRemark");
        note->setAttribute(Qt::WA_ShowWithoutActivating);
        note->setAttribute(Qt::WA_DeleteOnClose);
        note->setReadOnly(true);
        note->setFocusPolicy(Qt::NoFocus);
        note->setWindowOpacity(230./255);
        note->setStyleSheet("QPlainTextEdit#fullHoverRemark{color:#fff;background:#26313C;border:0;padding:5px 7px;"
                            +RemarkStyle::fontRule()+"}");
        note->setFont(RemarkStyle::font());
        note->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        note->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        note->setPlainText(property("fullRemarkText").toString());
        note->moveCursor(QTextCursor::Start);
        const QRect origin(mapToGlobal(QPoint()),size());
        const QRect screen=QApplication::desktop()->availableGeometry(origin.center()).adjusted(4,4,-4,-4);
        const int width=qMin(590,screen.width());
        note->ensurePolished();
        const int needed=note->fontMetrics().boundingRect(0,0,qMax(1,width-54),100000,
            Qt::TextWordWrap|Qt::TextWrapAnywhere,note->toPlainText()).height()+32;
        const int right=screen.right()-origin.right(),left=origin.left()-screen.left();
        int x=origin.left(), y=origin.bottom()+1, h=qMin(needed,screen.height()*2/3);
        if (qMax(left,right)>=width) {
            x=right>=width ? origin.right()+1 : origin.left()-width;
            y=origin.top();
        } else {
            const int below=screen.bottom()-origin.bottom(),above=origin.top()-screen.top();
            h=qMin(h,qMax(below,above));
            if(above>below)y=origin.top()-h;
        }
        note->setGeometry(qBound(screen.left(),x,screen.right()-width+1),
                          qBound(screen.top(),y,screen.bottom()-h+1),width,h);
        note->show();
        auto *track=new QTimer(note);
        connect(track,&QTimer::timeout,note,[this,note] {
            const auto pos=QCursor::pos();
            if(!isVisible() || (!rect().contains(mapFromGlobal(pos)) &&
                    !note->frameGeometry().adjusted(-2,-2,2,2).contains(pos)))note->close();
        });
        track->start(220);
    }
    QPointer<QPlainTextEdit> m_note;
};
