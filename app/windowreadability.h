#pragma once
#include <QApplication>
#include <QEvent>
#include <QMainWindow>
#include <QPointer>
#include <QRegularExpression>
#include <QTimer>
#include <QtMath>
#include <functional>

namespace WindowReadability {
// Budget the complete logical client: 190px navigation + 40px page margins
// + 1018px content, and 828px including header/status. Never infer from inches,
// physical DPI or a monitor-resolution threshold. S is already applied by Qt.
inline qreal Factor(const QSize& client,bool maximized)
{
    if(!maximized)return 1;
    const qreal contentWidth=client.width()-190-40;
    const qreal contentHeight=client.height()-40-32;
    // First subtract navigation/margins/header/status from the current client.
    // The second fit guard also reserves their own enlargement at candidate R.
    const qreal contentBudget=qMin(contentWidth/1018.0,contentHeight/756.0);
    const qreal fullShellBudget=qMin(client.width()/1248.0,client.height()/828.0);
    const qreal budget=qMin(contentBudget,fullShellBudget);
    return qBound(qreal(1),qFloor(budget*20+0.00001)/20.0,qreal(1.5));
}
// Only a Qt widget stylesheet is accepted here. Never process document HTML,
// report CSS, exported files or the existing document reader's own zoom.
inline QString ScaleStyleSheet(const QString& baseline,qreal factor)
{
    if(qFuzzyCompare(factor,qreal(1)))return baseline;
    static const QRegularExpression property(QStringLiteral("^(font|font-size|width|height|min-width|min-height|max-width|max-height|spacing|padding(?:-(?:left|right|top|bottom))?|margin(?:-(?:left|right|top|bottom))?|border(?:-(?:left|right|top|bottom))?(?:-width|-radius)?|border-(?:top-left|top-right|bottom-left|bottom-right)-radius)$"));
    static const QRegularExpression length(QStringLiteral("^-?\\d+(?:\\.\\d+)?\\s*(px|pt)\\b"));
    QString result;int token=0,parens=0;QChar quote;bool comment=false,dimension=false;
    for(int i=0;i<baseline.size();++i) {
        const QChar c=baseline[i],next=i+1<baseline.size()?baseline[i+1]:QChar();
        if(comment){result+=c;if(c=='*' && next=='/'){result+=next;++i;comment=false;}continue;}
        if(!quote.isNull()){result+=c;if(c=='\\' && i+1<baseline.size())result+=baseline[++i];else if(c==quote)quote=QChar();continue;}
        if(c=='/' && next=='*'){result+=c;result+=next;++i;comment=true;continue;}
        if(c=='\'' || c=='"'){quote=c;result+=c;continue;}
        if(c=='('){++parens;result+=c;continue;}if(c==')'){parens=qMax(0,parens-1);result+=c;continue;}
        if(!parens && (c=='{' || c=='}' || c==';')){dimension=false;token=i+1;result+=c;continue;}
        if(!parens && c==':'){dimension=property.match(baseline.mid(token,i-token).trimmed()).hasMatch();result+=c;continue;}
        if(dimension && !parens && (c.isDigit() || c=='-') && (i==0 || !baseline[i-1].isLetterOrNumber())) {
            const auto match=length.match(baseline.mid(i));
            if(match.hasMatch()) {
                QString number=match.captured();number.chop(match.captured(1).size());
                result+=QString::number(qRound(number.trimmed().toDouble()*factor))+match.captured(1);i+=match.capturedLength()-1;continue;
            }
        }
        result+=c;
    }
    return result;
}
class Policy : public QObject {
    struct FontBaseline { QPointer<QWidget> widget;QFont font;bool explicitFont; };
public:
    Policy(QMainWindow* window,std::function<void(qreal)> apply)
        : QObject(window),m_window(window),m_apply(apply),m_font(QApplication::font()),
          m_applicationStyle(qApp->styleSheet()),m_windowStyle(window->styleSheet()) {
        m_lastStyle=m_windowStyle;window->setProperty("windowReadabilityFactor",1.0);qApp->installEventFilter(this);Schedule();
    }
protected:
    bool eventFilter(QObject* object,QEvent* event) override {
        if(m_fontsCaptured && !m_applying && event->type()==QEvent::Polish) {
            auto* widget=qobject_cast<QWidget*>(object);
            if(widget && widget!=m_window && widget->window()==m_window)ObserveLateFont(widget);
        }
        if(object==m_window) {
            if(!m_applying && event->type()==QEvent::StyleChange) {
                if(m_window->styleSheet()!=m_lastStyle)m_windowStyle=m_window->styleSheet();
                m_applicationStyle=qApp->styleSheet();m_refresh=true;Schedule();
            }
            if(!m_applying && event->type()==QEvent::FontChange){m_font=m_window->font();m_refresh=true;Schedule();}
            if(event->type()==QEvent::Resize || event->type()==QEvent::WindowStateChange || event->type()==QEvent::Show)Schedule();
        }
        return false;
    }
private:
    void ObserveLateFont(QWidget* widget) {
        const QPointer<QWidget> guarded(widget);
        QTimer::singleShot(0,this,[this,guarded] {
            if(!guarded || guarded->window()!=m_window)return;
            for(const auto& existing:m_fonts)if(existing.widget==guarded)return;
            // At R>1 an inherited font may already be enlarged. Use the
            // unchanged QApplication class default, never that enlarged value.
            // Late explicit/custom fonts remain their owner's responsibility.
            const bool explicitFont=guarded->testAttribute(Qt::WA_SetFont);
            if(m_factor>1 && explicitFont)return;
            const FontBaseline baseline{guarded,m_factor==1?guarded->font():QApplication::font(guarded),explicitFont};
            m_fonts.append(baseline);
            if(m_factor>1){m_applying=true;ApplyFont(baseline,m_factor);m_applying=false;}
        });
    }
    static void ApplyFont(const FontBaseline& baseline,qreal factor) {
        if(!baseline.widget)return;
        if(factor==1) {
            baseline.widget->setFont(baseline.explicitFont?baseline.font:QFont());return;
        }
        QFont font=baseline.font;
        if(font.pixelSize()>0)font.setPixelSize(qRound(baseline.font.pixelSize()*factor));
        else font.setPointSizeF(baseline.font.pointSizeF()*factor);
        baseline.widget->setFont(font);
    }
    void Schedule() {
        if(m_pending)return;m_pending=true;
        QTimer::singleShot(0,this,[this] {
            m_pending=false;if(m_window->isMinimized())return;
            if(!m_fontsCaptured) {
                // Existing business controls have independent default fonts
                // under Qt QSS. Capture them once in the unscaled layout.
                for(auto* widget:m_window->findChildren<QWidget*>())if(widget->window()==m_window) {
                    widget->ensurePolished();m_fonts.append(FontBaseline{widget,widget->font(),widget->testAttribute(Qt::WA_SetFont)});
                }
                m_fontsCaptured=true;
            }
            const qreal factor=Factor(m_window->contentsRect().size(),m_window->isMaximized());
            if(qFuzzyCompare(factor,m_factor) && !m_refresh)return;
            m_factor=factor;m_refresh=false;m_applying=true;
            // Always derive from immutable originals; repeated max/restore
            // cannot multiply already-scaled sizes or stylesheet numbers.
            QFont font=m_font;
            if(font.pixelSize()>0)font.setPixelSize(qRound(m_font.pixelSize()*factor));
            else font.setPointSizeF(m_font.pointSizeF()*factor);
            m_window->setFont(font);
            // Release inherited overrides before QSS restores its own fonts.
            // Clearing them afterwards can overwrite a stylesheet's px font
            // with the application's point font on a different logical DPI.
            if(factor==1)for(const auto& baseline:m_fonts)ApplyFont(baseline,factor);
            m_lastStyle=factor==1?m_windowStyle:ScaleStyleSheet(m_applicationStyle+'\n'+m_windowStyle,factor);
            m_window->setStyleSheet(m_lastStyle);
            if(factor!=1)for(const auto& baseline:m_fonts)ApplyFont(baseline,factor);
            m_window->setProperty("windowReadabilityFactor",factor);m_apply(factor);
            m_applying=false;
        });
    }
    QMainWindow* m_window;
    std::function<void(qreal)> m_apply;
    QFont m_font;
    QString m_applicationStyle,m_windowStyle,m_lastStyle;
    qreal m_factor=1;
    bool m_pending=false;
    bool m_applying=false,m_refresh=false;
    QList<FontBaseline> m_fonts;
    bool m_fontsCaptured=false;
};
}
