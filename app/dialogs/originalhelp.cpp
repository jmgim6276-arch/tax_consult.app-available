#include "../footerreading.h"
#include "../remarkicon.h"
#include "../oncegifmovie.h"
#include "externalhelpassets.h"
#include "originalhelp.h"
#include "../contentcatalog.h"
#include <QSet>
#include <QApplication>
#include <QDesktopWidget>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QTextDocument>
#include <QAbstractTextDocumentLayout>
#include <QtMath>
#include <QSlider>
#include <QScrollArea>
#include <QPainter>
#include <QPushButton>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

namespace {
const QMap<QString, QJsonObject>& Catalog()
{
    static const QMap<QString, QJsonObject> catalog = [] {
        QMap<QString, QJsonObject> rows;
        QFile file(ExternalHelpAssets::path(":/original-help/catalog.json"));
        if (file.open(QIODevice::ReadOnly)) {
            for (const auto value : QJsonDocument::fromJson(file.readAll()).array()) {
                const auto row = value.toObject();
                const auto id = row.value("id").toString();
                // The historical catalog also listed nine animated dashboard/button decorations.
                static const QSet<QString> nativeControls = {"cwtj","lrje","bfbgreen","bfbyellow",
                    "bfbblue","report","dccwtj","dcswtj","return"};
                if (!nativeControls.contains(id))
                    rows.insert(id, row);
            }
        }
        return rows;
    }();
    return catalog;
}

class Context : public QObject
{
public:
    Context(QWidget* scope, OriginalHelp::Permission allowed, OriginalHelp::Document save)
        : QObject(scope), permission(allowed), document(save) { setObjectName("originalHelpContext"); }
    OriginalHelp::Permission permission;
    OriginalHelp::Document document;
};

Context* ContextFor(QWidget* widget)
{
    for (; widget; widget=widget->parentWidget()) {
        auto item=widget->findChild<QObject*>("originalHelpContext",Qt::FindDirectChildrenOnly);
        if (auto context=dynamic_cast<Context*>(item)) return context;
    }
    return nullptr;
}

QString Resource(const QJsonObject& row)
{
    const QString id = row.value("id").toString();
    if (id.isEmpty() || row.value("omitted").toBool()) return {};
    const QString fallback = row.value("resource").toString(":/original-help/" + id + ".gif");
    QString key = "animation-source-" + id;
    key.replace('_', '-');
    return ContentCatalog::Path(key, ExternalHelpAssets::path(fallback));
}

// Keep the native tooltip and the full hover rectangle, without a press animation.
class HoverNote final : public QPushButton
{
public:
    explicit HoverNote(QWidget* parent) : QPushButton(parent) {}
protected:
    bool hitButton(const QPoint&) const override { return false; }
};

// Positions are fractions of the original image, including its whitespace.
class Canvas : public QWidget
{
public:
    Canvas(const QJsonObject& row, const QString& path, const OriginalHelp::Document& openDocument,
           QWidget* parent) : QWidget(parent)
    {
        setObjectName("originalHelpCanvas");
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        if (row.value("resource").toString().endsWith(".png")) {
            still.load(path);
        } else {
            movie = new OnceGifMovie(path, this);
            movie->setObjectName("originalHelpMovie");
            frames = movie->frames();
            connect(movie, &QMovie::frameChanged, this, [this](int) { update(); });
        }
        for (const auto value : row.value("spots").toArray()) {
            const auto spot = value.toObject();
            const auto rect = spot.value("rect").toArray();
            if (rect.size() != 4) continue;
            const QString doc = spot.value("document").toString();
            const QString label = spot.value("label").toString();
            // Both ! and triangle markers refer to the same note artwork in the catalog.
            const bool note = doc.isEmpty() && label != "?";
            auto button = note ? new HoverNote(this) : new QPushButton(label, this);
            button->setAutoDefault(false);
            button->setObjectName("originalSpot_" + QString::number(spots.size()));
            button->setToolTip(Qt::convertFromPlainText(spot.value("tip").toString()));
            button->setAccessibleName(spot.value("tip").toString());
            if (!doc.isEmpty()) {
                button->setProperty("documentId",doc);
                button->setAccessibleName(spot.value("label").toString());
                button->setCursor(Qt::PointingHandCursor);
                FooterReading::styleLink(button, FooterReading::Alignment::Diagram);
                connect(button, &QPushButton::clicked, this, [openDocument,doc,button] { if (openDocument) openDocument(doc,button->window()); });
            } else {
                if (note) {
                    button->setIcon(RemarkStyle::icon());
                    button->setProperty("remarkIcon",true);
                    button->setFocusPolicy(Qt::NoFocus);
                    button->setAttribute(Qt::WA_NoMousePropagation);
                } else button->setIcon(QIcon(ExternalHelpAssets::path(":/original-help/question.png")));
                button->setText(QString());
                button->setStyleSheet("QPushButton{padding:0;border:0;background:transparent;} QPushButton:focus{border:1px solid #2a5cb5;}");
            }
            if (movie) {
                button->hide();
                connect(movie,&QMovie::frameChanged,button,[button,this](int frame) {
                    button->setVisible(frame+1 == frames);
                });
            }
            spots.append({button, QRectF(rect[0].toDouble(),rect[1].toDouble(),rect[2].toDouble(),rect[3].toDouble())});
        }
        if (movie && row.contains("replay")) {
            cornerReplay = new QPushButton(this);
            cornerReplay->setObjectName("originalHelpReplay");
            cornerReplay->setAutoDefault(false);
            cornerReplay->setIcon(QIcon(ExternalHelpAssets::path(":/original-help/replay.png")));
            cornerReplay->setCursor(Qt::PointingHandCursor);
            cornerReplay->setAccessibleName(QStringLiteral("重新播放"));
            cornerReplay->setToolTip(QStringLiteral("点击刷新以下示意动画"));
            cornerReplay->setStyleSheet("QPushButton{border:0;background:transparent;padding:0;} QPushButton:focus{border:1px solid #2a5cb5;}");
            cornerReplay->hide();
            connect(movie,&QMovie::frameChanged,cornerReplay,[this](int frame) {
                cornerReplay->setVisible(frame+1 == frames);
            });
            connect(cornerReplay,&QPushButton::clicked,movie,&OnceGifMovie::replay);
        }
        marks = row.value("marks").toArray();
        if (!marks.isEmpty()) {
            auto steps = new QTimer(this);
            connect(steps, &QTimer::timeout, this, [this,steps] {
                if (++visibleMarks >= marks.size()) steps->stop();
                update();
            });
            steps->start(500);
        }
    }
    QSize imageSize() const { return movie ? movie->imageSize() : still.size(); }
    QSize minimumDocumentCanvas() const {
        const QSize original=imageSize();
        if (original.isEmpty()) return {};
        qreal scale=0;
        for (const auto& spot : spots) {
            auto* button=spot.first;
            if (button->property("documentId").toString().isEmpty()) continue;
            const auto& box=spot.second;
            if (box.width()<=0 || box.height()<=0) continue;
            const QFontMetrics metrics(FooterReading::font(FooterReading::factor(button)),button);
            const qreal width=(metrics.width(button->text())+6)/(box.width()*original.width());
            const qreal height=(metrics.height()+4)/(box.height()*original.height());
            scale=qMax(scale,qMax(width,height));
        }
        return scale>0 ? QSize(qCeil(original.width()*scale),qCeil(original.height()*scale)) : QSize();
    }
    int frames = 0;
    OnceGifMovie* movie = nullptr;
    void seekTo(int frame) {
        if (!movie || frame<0 || frame>=frames) return;
        if (frame < movie->currentFrameNumber()) {
            movie->replay();
        }
        movie->setPaused(true);
        while (movie->currentFrameNumber()<frame && movie->jumpToNextFrame()) {}
    }
protected:
    QRect picture() const {
        const QSize size = imageSize().scaled(contentsRect().size(), Qt::KeepAspectRatio);
        return QRect(QPoint((width()-size.width())/2,(height()-size.height())/2),size);
    }
    QRectF OnPicture(const QRectF& fraction) const {
        const QRect img = picture();
        return QRectF(img.x()+fraction.x()*img.width(), img.y()+fraction.y()*img.height(),
                      fraction.width()*img.width(), fraction.height()*img.height());
    }
    void resizeEvent(QResizeEvent*) override {
        if (cornerReplay && imageSize().width() > 0) {
            const int side = qBound(18,qRound(24.0*picture().width()/imageSize().width()),30);
            cornerReplay->setGeometry(picture().right()-side-2,picture().top()+2,side,side);
            cornerReplay->setIconSize(QSize(side,side));
        }
        for (const auto& spot : spots) {
            const QRect area = OnPicture(spot.second).toAlignedRect();
            spot.first->setGeometry(area);
            if(spot.first->property("remarkIcon").toBool()) {
                const int side=qMin(16,qMin(area.width(),area.height()));
                spot.first->setIconSize(QSize(side,side));
            } else if (!spot.first->icon().isNull()) spot.first->setIconSize(area.size());

        }
    }
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.fillRect(rect(), Qt::white);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        p.drawPixmap(picture(), movie ? movie->currentPixmap() : still);
        p.setPen(QPen(QColor("#e83a34"), 2));
        p.setRenderHint(QPainter::Antialiasing);
        for (int i=0; i<visibleMarks && i<marks.size(); ++i) {
            const auto r = marks.at(i).toArray();
            p.drawRoundedRect(OnPicture(QRectF(r[0].toDouble(),r[1].toDouble(),r[2].toDouble(),r[3].toDouble())),3,3);
        }
    }
private:
    QPushButton* cornerReplay = nullptr;
    QPixmap still;
    QList<QPair<QPushButton*, QRectF>> spots;
    QJsonArray marks;
    int visibleMarks = 0;
};
}

void OriginalHelp::Install(QWidget* scope, const Permission& allowed, const Document& document)
{
    new Context(scope,allowed,document);
}

bool OriginalHelp::Available(const QString& id)
{
    const QString path = Resource(Catalog().value(id));
    return !path.isEmpty() && QFile::exists(path);
}

void OriginalHelp::BindIcon(QAbstractButton* button, const QString& id)
{
    button->setProperty("originalHelpId", id);
    button->setEnabled(Available(id));
    QObject::connect(button, &QAbstractButton::clicked, button, [button,id] { Open(id,button); });
}

void OriginalHelp::StyleLink(QPushButton* button)
{
    FooterReading::styleLink(button);
}

void OriginalHelp::Bind(QPushButton* button, const QString& id)
{
    BindIcon(button,id);
    button->setToolTip(Catalog().value(id).value("title").toString());
    button->setAccessibleDescription(button->toolTip());
    StyleLink(button);
}

OriginalHelp::Footer::Footer(QWidget* parent) : QTextBrowser(parent)
{
    setObjectName("originalHelpFooter");
    setAccessibleName(QStringLiteral("教学动图"));
    setStyleSheet("QTextBrowser#originalHelpFooter{background:transparent;border:0;padding:0;}");
    setFrameShape(QFrame::NoFrame);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setOpenLinks(false);
    setFocusPolicy(Qt::StrongFocus);
    setTextInteractionFlags(Qt::LinksAccessibleByMouse | Qt::LinksAccessibleByKeyboard);
    document()->setDocumentMargin(5);
    connect(document()->documentLayout(), &QAbstractTextDocumentLayout::documentSizeChanged,
            this, [this](const QSizeF& size) { setFixedHeight(qCeil(size.height())); });
    connect(this, &QTextBrowser::anchorClicked, this, [this](const QUrl& url) { Open(url.toString(), this); });
    hide();
}

void OriginalHelp::Footer::SetScenario(const QString& scenario)
{
    const QString page = scenario == "dividend" ? QStringLiteral("equity-income") : scenario;
    m_topics.clear();
    for (const auto& row : Catalog()) {
        if (!row.value("footerLink").toBool() || !row.value("pages").toArray().contains(page)) continue;
        const QString id = row.value("id").toString();
        if (Available(id)) m_topics.append(qMakePair(id, row.value("title").toString()));
    }
    m_contentWidth = -1;
    ArrangeTitles();
    setVisible(!m_topics.isEmpty());
}

void OriginalHelp::Footer::ArrangeTitles()
{
    const int width = qMax(1, viewport()->width() - qCeil(2 * document()->documentMargin()));
    const QFont measured = FooterReading::font(FooterReading::factor(this));
    if (width == m_contentWidth && document()->defaultFont() == measured) return;
    document()->setDefaultFont(measured);
    m_contentWidth = width;
    clear();
    QTextCursor cursor(document());
    QTextCharFormat link;
    link.setFont(measured);
    link.setAnchor(true);
    link.setFontUnderline(true);
    link.setFontWeight(QFont::DemiBold);
    link.setForeground(QColor(FooterReading::color()));
    const QFontMetricsF metrics(measured);
    const QString space(2, QChar(0x3000));
    const qreal gap = metrics.width(space);
    qreal used = 0;
    for (const auto& topic : m_topics) {
        const qreal titleWidth = metrics.width(topic.second);
        if (used > 0) {
            if (used + gap + titleWidth > width) {
                cursor.insertBlock();
                used = 0;
            } else {
                cursor.insertText(space, QTextCharFormat());
                used += gap;
            }
        }
        link.setAnchorHref(topic.first);
        cursor.insertText(topic.second, link);
        used += titleWidth;
    }
}

void OriginalHelp::Footer::resizeEvent(QResizeEvent* event)
{
    QTextBrowser::resizeEvent(event);
    ArrangeTitles();
}

void OriginalHelp::Footer::showEvent(QShowEvent* event)
{
    QTextBrowser::showEvent(event);
    for (auto ancestor = parentWidget(); ancestor; ancestor = ancestor->parentWidget())
        if (auto scroll = qobject_cast<QScrollArea*>(ancestor)) scroll->viewport()->installEventFilter(this);
    FitViewport();
}

bool OriginalHelp::Footer::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() == QEvent::Resize && watched != viewport()) FitViewport();
    return QTextBrowser::eventFilter(watched, event);
}

void OriginalHelp::Footer::FitViewport()
{
    // The recording-based form may span multiple horizontal scroll areas.
    int available = QWIDGETSIZE_MAX;
    for (auto ancestor = parentWidget(); ancestor; ancestor = ancestor->parentWidget())
        if (auto scroll = qobject_cast<QScrollArea*>(ancestor))
            available = qMin(available, scroll->viewport()->width());
    if (available == QWIDGETSIZE_MAX || !parentWidget()->layout()) return;
    const auto margins = parentWidget()->layout()->contentsMargins();
    setMaximumWidth(qMax(1, available - margins.left() - margins.right()));
}

void OriginalHelp::Open(const QString& id, QWidget* parent)
{
    auto context=ContextFor(parent);
    if (!context || !context->permission || !context->permission()) return;
    const Document document=context->document;
    const auto row = Catalog().value(id);
    if (row.isEmpty() || row.value("omitted").toBool()) return;
    auto dialog = new QDialog(parent);
    dialog->setObjectName("originalHelp_" + id);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setWindowTitle(row.value("title").toString());
    auto layout = new QVBoxLayout(dialog);
    auto canvas = new Canvas(row, Resource(row), document, dialog);
    QSize size = canvas->imageSize();
    if (size.isEmpty()) {
        layout->addWidget(new QLabel(QStringLiteral("教学动图暂不可用。"), dialog));
        canvas->hide();
    } else {
        const QSize minimum = canvas->minimumDocumentCanvas();
        if (minimum.isValid()) {
            // The registered rectangles follow the diagram at every size. Keep the
            // labels legible and scroll the image when the available window is smaller.
            canvas->setMinimumSize(minimum);
            size = size.expandedTo(minimum);
            auto* scroll = new QScrollArea(dialog);
            scroll->setObjectName("originalHelpDocumentViewport");
            scroll->setFrameShape(QFrame::NoFrame);
            scroll->setWidgetResizable(true);
            scroll->setWidget(canvas);
            layout->addWidget(scroll,1);
        } else {
            layout->addWidget(canvas,1);
        }
        const auto screen = QApplication::desktop()->availableGeometry(parent);
        size.scale(size.boundedTo(screen.size()-QSize(80,120)),Qt::KeepAspectRatio);
        dialog->resize(size + QSize(28,65));
    }
    auto actions = new QDialogButtonBox(QDialogButtonBox::Close,dialog);
    actions->button(QDialogButtonBox::Close)->setText(QStringLiteral("关闭"));
    if (canvas->movie && canvas->movie->isValid()) {
        auto movie = canvas->movie;
        if (id == "lwbckp" || id == "xzbb") {
            auto seek = new QSlider(Qt::Horizontal,dialog);
            seek->setObjectName("originalHelpSeek");
            seek->setAccessibleName(QStringLiteral("播放进度"));
            seek->setRange(0,canvas->frames-1);
            layout->addWidget(seek);
            auto pause = actions->addButton(QStringLiteral("暂停"),QDialogButtonBox::ActionRole);
            pause->setObjectName("originalHelpPause");
            QObject::connect(movie,&QMovie::frameChanged,seek,[seek](int frame) {
                if (!seek->isSliderDown()) seek->setValue(frame);
            });
            QObject::connect(seek,&QSlider::sliderPressed,movie,[movie] { movie->setPaused(true); });
            QObject::connect(seek,&QSlider::actionTriggered,canvas,[canvas,seek](int) {
                if (!seek->isSliderDown()) canvas->seekTo(seek->sliderPosition());
            });
            QObject::connect(seek,&QSlider::sliderReleased,canvas,[canvas,seek] {
                canvas->seekTo(seek->sliderPosition());
            });
            QObject::connect(pause,&QPushButton::clicked,movie,[movie] {
                if (movie->state() == QMovie::Running) movie->setPaused(true);
                else movie->playOrResume();
            });
            QObject::connect(movie,&QMovie::stateChanged,pause,[pause](QMovie::MovieState state) {
                pause->setText(state == QMovie::Running ? QStringLiteral("暂停") : QStringLiteral("继续"));
            });
            QObject::connect(movie,&QMovie::frameChanged,pause,[movie,pause](int) {
                pause->setEnabled(!movie->atEnd());
            });
        }
        movie->playOrResume();
    }
    layout->addWidget(actions);
    QObject::connect(actions,&QDialogButtonBox::rejected,dialog,&QDialog::reject);
    dialog->open();
}
