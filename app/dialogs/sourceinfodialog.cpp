#include "externalhelpassets.h"
#include "../contentcatalog.h"
#include "sourceinfodialog.h"
#include "../sourcehovertext.h"

#include <QDialogButtonBox>
#include <QFile>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QMovie>
#include <QResizeEvent>
#include <QPushButton>
#include <QShortcut>
#include <QTextBrowser>
#include <QTextCursor>
#include <QVBoxLayout>

namespace {
QString Title(const QString& id)
{
    if (id == "qgthcbdlg") return QStringLiteral("个体户成本包含哪些？");
    if (id == "qgzvslwbcdlg") return QStringLiteral("工资与劳务报酬的差异");
    if (id == "qgzzcdlg") return QStringLiteral("工资收入组成");
    if (id == "djzlcdlg") return QStringLiteral("减资流程");
    if (id == "qgqfhzrjsdlg") return QStringLiteral("混合持股分红汇总");
    return QString();
}
QString AnimationName(const QString& id)
{
    if (id == "qgthcbdlg") return "gthcb";
    if (id == "qgqfhzrjsdlg") return "gqfhjs";
    if (id == "qgzvslwbcdlg") return "gzvslwbc";
    if (id == "qgzzcdlg") return "gzzc";
    if (id == "djzlcdlg") return "jzlc";
    return QString();
}

class AnimationView : public QLabel
{
public:
    explicit AnimationView(QWidget* parent) : QLabel(parent) {
        setAlignment(Qt::AlignCenter);
        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    }
    QSize originalSize;
protected:
    void resizeEvent(QResizeEvent* event) override {
        QLabel::resizeEvent(event);
        if (movie() && originalSize.isValid())
            movie()->setScaledSize(originalSize.scaled(contentsRect().size(), Qt::KeepAspectRatio));
    }
};

QJsonObject Source(const QString& id)
{
    QFile file(ContentCatalog::Path("source-info",ExternalHelpAssets::path(":/smart-tax/source-info.json")));
    if (!file.open(QIODevice::ReadOnly)) return {};
    return QJsonDocument::fromJson(file.readAll()).object().value(id).toObject();
}
}

QString SourceInfoDialog::Html(const QString& sourceId)
{
    const QJsonObject source = Source(sourceId);
    if (source.isEmpty() || Title(sourceId).isEmpty()) return QStringLiteral("<p>未找到可核验的原始说明。</p>");
    QString html = QStringLiteral("<h2>%1</h2><p>来源：原版 %2。</p>"
        "<p>以下为原版历史说明，尚未逐条核对现行政策；不参与本页计算。</p>")
        .arg(Title(sourceId).toHtmlEscaped(), source.value("source").toString().toHtmlEscaped());
    QFile labelsFile(ExternalHelpAssets::path(":/smart-tax/source-hover.json"));
    QHash<QString,QString> labels;
    if (labelsFile.open(QIODevice::ReadOnly)) {
        const auto items=QJsonDocument::fromJson(labelsFile.readAll()).object()[sourceId].toObject().value("bindings").toArray();
        for (const auto &item:items) {
            const auto row=item.toObject();
            labels.insert(row["field"].toString(),row["label"].toString());
        }
    }
    const QJsonArray entries = source.value("entries").toArray();
    for (int i = 0; i < entries.size(); ++i) {
        const QJsonValue value = entries.at(i);
        const QJsonObject entry = value.toObject();
        const QString original=entry.value("text").toString();
        const QString title=labels.value(entry["field"].toString(),QStringLiteral("原版提示 %1").arg(i+1));
        html += QStringLiteral("<h3>%1</h3><p>%2</p>")
            .arg(SourceHoverText::definition(title,original), original.toHtmlEscaped().replace('\n', "<br>"));
    }
    return html;
}

SourceInfoDialog::SourceInfoDialog(const QString& sourceId, QWidget* parent) : QDialog(parent)
{
    setObjectName("sourceInfo_" + sourceId);
    setWindowTitle(Title(sourceId));
    resize(760, 600);
    setStyleSheet(QStringLiteral("QDialog {background:#EDF4FB;color:#163A5F;} QTextBrowser,QLineEdit {background:#FFFFFF;color:#163A5F;border:1px solid #C7D9EE;} QPushButton {background:#1768B3;color:#FFFFFF;border:1px solid #1768B3;padding:7px 16px;}"));
    auto layout = new QVBoxLayout(this);
    const auto source = Source(sourceId);
    const bool hasText = !source.value("entries").toArray().isEmpty();
    const QString name = AnimationName(sourceId);
    if (!source.isEmpty() && !name.isEmpty()) {
        auto view = new AnimationView(this);
        view->setObjectName("sourceInfoAnimation");
        view->setAccessibleName(windowTitle());
        const QString path = ContentCatalog::Path("animation-source-" + name, ExternalHelpAssets::path(":/smart-tax/info/" + name + ".gif"));
        auto movie = new QMovie(path, "gif", view);
        if (!path.isEmpty() && movie->isValid() && movie->jumpToFrame(0)) {
            view->originalSize = movie->currentPixmap().size();
            view->setMovie(movie);
            layout->addWidget(view, hasText ? 2 : 4);
            const int lastFrame = movie->frameCount()-1;
            if (sourceId != "djzlcdlg") {
                auto replay=new QPushButton(this);
                replay->setIcon(QIcon(ExternalHelpAssets::path(":/original-help/replay.png")));
                replay->setIconSize(QSize(24,24));
                replay->setFixedSize(30,30);
                replay->setStyleSheet("QPushButton{background:transparent;border:0;padding:0;}");
                replay->setAccessibleName(QStringLiteral("重新播放"));
                replay->setObjectName("sourceInfoReplay");
                replay->setToolTip(QStringLiteral("点击刷新以下示意动画"));
                replay->hide();
                layout->addWidget(replay,0,Qt::AlignHCenter);
                connect(movie,&QMovie::frameChanged,replay,[movie,replay,lastFrame](int frame) {
                    if (frame == lastFrame) {
                        movie->setPaused(true);
                        replay->show();
                    }
                });
                connect(replay,&QPushButton::clicked,movie,[movie,replay] {
                    movie->stop();
                    replay->hide();
                    movie->start();
                });
            }
            if (sourceId == "djzlcdlg") {
                connect(movie,&QMovie::frameChanged,movie,[movie,lastFrame](int frame) {
                    if (frame==lastFrame) movie->setPaused(true);
                });
            }
            movie->start();
        } else {
            view->setText(QStringLiteral("此说明的动画暂不可用。"));
            layout->addWidget(view, hasText ? 2 : 4);
        }
    }
    auto searchRow = new QHBoxLayout;
    auto label = new QLabel(QStringLiteral("查找说明"), this);
    m_search = new QLineEdit(this); m_search->setObjectName("sourceInfoSearch");
    m_search->setAccessibleName(QStringLiteral("在原版说明中查找文字"));
    auto next = new QPushButton(QStringLiteral("下一个"), this);
    searchRow->addWidget(label); searchRow->addWidget(m_search, 1); searchRow->addWidget(next);
    label->setVisible(hasText); m_search->setVisible(hasText); next->setVisible(hasText);
    layout->addLayout(searchRow);
    m_text = new QTextBrowser(this); m_text->setObjectName("sourceInfoText");
    m_text->setOpenExternalLinks(false); m_text->setHtml(Html(sourceId));
    m_text->setAccessibleName(QStringLiteral("原版历史说明正文"));
    layout->addWidget(m_text, 1);
    auto buttons = new QDialogButtonBox(QDialogButtonBox::Close, this);
    buttons->button(QDialogButtonBox::Close)->setText(QStringLiteral("关闭"));
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    auto findNext = [this]() {
        if (m_search->text().isEmpty()) return;
        if (!m_text->find(m_search->text())) {
            QTextCursor cursor = m_text->textCursor(); cursor.movePosition(QTextCursor::Start);
            m_text->setTextCursor(cursor); m_text->find(m_search->text());
        }
        m_text->setFocus();
    };
    connect(next, &QPushButton::clicked, this, findNext);
    connect(m_search, &QLineEdit::returnPressed, this, findNext);
    auto shortcut = new QShortcut(QKeySequence::Find, this);
    connect(shortcut, &QShortcut::activated, this, [this] { m_search->setFocus(); });
}
