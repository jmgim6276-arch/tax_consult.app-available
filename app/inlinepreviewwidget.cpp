#include "inlinepreviewwidget.h"

#include <QEasingCurve>
#include <QFile>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QRegularExpression>
#include <QSignalBlocker>
#include <QTextBrowser>
#include <QToolButton>
#include <QUrl>
#include <QVBoxLayout>

namespace {
QString TextPreview(QString html)
{
    const auto flags = QRegularExpression::CaseInsensitiveOption
            | QRegularExpression::DotMatchesEverythingOption;
    // QTextBrowser cannot execute scripts or reproduce browser styles. Strip
    // presentation CSS so dark report themes remain readable in the light pane.
    html.remove(QRegularExpression(QStringLiteral("<(script|style)\\b[^>]*>.*?</\\1\\s*>"), flags));
    html.remove(QRegularExpression(QStringLiteral("<(link|meta)\\b[^>]*>"), flags));
    html.remove(QRegularExpression(QStringLiteral("\\sstyle\\s*=\\s*(\"[^\"]*\"|'[^']*')"), flags));
    const QString placeholder = QStringLiteral("<p><i>［图表：请在浏览器中查看］</i></p>");
    html.replace(QRegularExpression(QStringLiteral("<canvas\\b[^>]*>.*?</canvas\\s*>"), flags), placeholder);
    html.replace(QRegularExpression(QStringLiteral("<div\\b[^>]*class\\s*=\\s*[\"'][^\"']*\\bchart-container\\b[^\"']*[\"'][^>]*>\\s*</div\\s*>"), flags), placeholder);
    return html;
}
}

InlinePreviewWidget::InlinePreviewWidget(QWidget* parent)
    : QFrame(parent)
{
    setObjectName("inlinePreview");
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(1, 1, 1, 1);
    layout->setSpacing(0);
    QFrame* header = new QFrame(this);
    header->setObjectName("inlinePreviewHeader");
    QHBoxLayout* heading = new QHBoxLayout(header);
    heading->setContentsMargins(14, 10, 14, 10);
    heading->setSpacing(12);
    QLabel* title = new QLabel(QStringLiteral("报告预览"), header);
    title->setObjectName("inlinePreviewTitle");
    heading->addWidget(title);
    heading->addStretch();
    QPushButton* full = new QPushButton(QStringLiteral("全屏查看"), header);
    full->setObjectName("inlinePreviewFullView");
    heading->addWidget(full);
    m_toggle = new QToolButton(header);
    m_toggle->setObjectName("inlinePreviewToggle");
    m_toggle->setCheckable(true);
    m_toggle->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    heading->addWidget(m_toggle);
    layout->addWidget(header);

    m_body = new QWidget(this);
    m_body->setObjectName("inlinePreviewBody");
    QVBoxLayout* body = new QVBoxLayout(m_body);
    // Allow maximumHeight to clip the body during the 200ms transition.
    body->setSizeConstraint(QLayout::SetNoConstraint);
    body->setContentsMargins(14, 10, 14, 14);
    body->setSpacing(8);
    QHBoxLayout* notice = new QHBoxLayout;
    QLabel* hint = new QLabel(QStringLiteral("文字和表格预览；完整图表请在浏览器中查看。"), m_body);
    hint->setObjectName("inlinePreviewHint");
    hint->setWordWrap(true);
    notice->addWidget(hint, 1);
    QPushButton* open = new QPushButton(QStringLiteral("在浏览器中打开"), m_body);
    open->setObjectName("inlinePreviewOpen");
    notice->addWidget(open);
    body->addLayout(notice);
    m_browser = new QTextBrowser(m_body);
    m_browser->setObjectName("inlinePreviewBrowser");
    m_browser->setAccessibleName(QStringLiteral("报告文字和表格预览"));
    m_browser->setOpenLinks(false);
    m_browser->setOpenExternalLinks(false);
    m_browser->setMinimumHeight(300);
    m_browser->setMaximumHeight(500);
    m_browser->document()->setDefaultStyleSheet(QStringLiteral(
        "body { color: #24313E; } p { margin: 8px 0; }"
        "td, th { padding: 5px; } th { background-color: #F3F5F7; }"));
    body->addWidget(m_browser);
    layout->addWidget(m_body);
    m_animation = new QPropertyAnimation(m_body, "maximumHeight", this);
    m_animation->setDuration(200);
    m_animation->setEasingCurve(QEasingCurve::InOutCubic);
    connect(m_animation, &QPropertyAnimation::finished, this, [this] {
        m_body->setVisible(IsExpanded());
        updateGeometry();
    });
    connect(m_toggle, &QToolButton::toggled, this, [this](bool expanded) { SetExpanded(expanded); });
    connect(full, &QPushButton::clicked, this, &InlinePreviewWidget::FullViewRequested);
    connect(open, &QPushButton::clicked, this, &InlinePreviewWidget::OpenRequested);
    SetExpanded(false, false);
    hide();
}

bool InlinePreviewWidget::LoadReport(const QString& path, QString& error)
{
    ClearReport();
    QFile file(path);
    const QFileInfo info(file);
    if (!info.isFile() || (info.suffix().compare("html", Qt::CaseInsensitive)
            && info.suffix().compare("htm", Qt::CaseInsensitive))
            || !file.open(QIODevice::ReadOnly))
    {
        error = QStringLiteral("无法读取 HTML 报告，请重新生成。");
        return false;
    }
    const QByteArray data = file.readAll();
    if (file.error() != QFile::NoError || data.trimmed().isEmpty())
    {
        error = QStringLiteral("HTML 报告为空或读取失败，请重新生成。");
        return false;
    }
    error.clear();
    m_path = info.absoluteFilePath();
    m_html = TextPreview(QString::fromUtf8(data));
    m_browser->document()->setBaseUrl(QUrl::fromLocalFile(m_path));
    m_browser->setHtml(m_html);
    show();
    SetExpanded(true);
    return true;
}

void InlinePreviewWidget::ClearReport()
{
    SetExpanded(false, false);
    m_path.clear();
    m_html.clear();
    m_browser->clear();
    hide();
}

bool InlinePreviewWidget::IsExpanded() const { return m_toggle->isChecked(); }

void InlinePreviewWidget::SetExpanded(bool expanded, bool animate)
{
    m_animation->stop();
    const QSignalBlocker blocker(m_toggle);
    m_toggle->setChecked(expanded);
    m_toggle->setText(expanded ? QStringLiteral("收起") : QStringLiteral("展开"));
    m_toggle->setAccessibleName(expanded ? QStringLiteral("收起报告预览") : QStringLiteral("展开报告预览"));
    m_toggle->setArrowType(expanded ? Qt::UpArrow : Qt::DownArrow);
    const int target = expanded ? 440 : 0;
    if (animate && isVisible())
    {
        m_body->show();
        m_animation->setStartValue(m_body->maximumHeight());
        m_animation->setEndValue(target);
        m_animation->start();
    }
    else
    {
        m_body->setMaximumHeight(target);
        m_body->setVisible(expanded);
    }
    updateGeometry();
}
