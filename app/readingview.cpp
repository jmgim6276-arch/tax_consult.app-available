#include "readingview.h"

#include <QGridLayout>
#include <QAbstractTextDocumentLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QScrollBar>
#include <QSettings>
#include <QShortcut>
#include <QTextBlock>
#include <QTextBrowser>
#include <QTextDocument>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

namespace {
QTextCursor FindLiteral(QTextDocument* document, const QString& query, int from, bool backwards)
{
    if (!backwards) return document->find(query, from);
    // Qt 5.9.0 can miss a previous block when searching back from a block boundary.
    // Bound each local search to a valid starting character, retaining document offsets.
    QTextBlock block = document->findBlock(qMax(0, from - 1));
    while (block.isValid() && from > 0) {
        const QString text = block.text().replace(QChar::Nbsp, QLatin1Char(' '));
        const int offset = qMin(from - 1 - block.position(), text.size() - query.size());
        const int found = offset >= 0 ? text.lastIndexOf(query, offset, Qt::CaseInsensitive) : -1;
        if (found >= 0) {
            QTextCursor match(document);
            match.setPosition(block.position() + found);
            match.setPosition(block.position() + found + query.size(), QTextCursor::KeepAnchor);
            return match;
        }
        block = block.previous();
    }
    return QTextCursor();
}
}

ReadingView::ReadingView(QTextBrowser* browser, QWidget* parent)
    : QWidget(parent), m_browser(browser),
      m_zoom(qBound(80, QSettings().value("reading/zoomPercent", 100).toInt(), 200))
{
    setObjectName("readingView");
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);
    m_toolbar = new QGridLayout;
    m_toolbar->setContentsMargins(0, 0, 0, 0);
    m_toolbar->setSpacing(6);
    m_navigation = new QWidget(this);
    m_sections = new QHBoxLayout(m_navigation);
    m_sections->setContentsMargins(0, 0, 0, 0);
    m_sections->setSpacing(4);
    m_tools = new QWidget(this);
    QHBoxLayout* tools = new QHBoxLayout(m_tools);
    tools->setContentsMargins(0, 0, 0, 0);
    tools->setSpacing(4);
    m_back = Button(QStringLiteral("返回阅读位置"), "readingBack", m_tools);
    m_back->setToolTip(QStringLiteral("返回跳转前的正文位置（Alt+左箭头）"));
    m_back->setEnabled(false);
    tools->addWidget(m_back);
    connect(m_back, &QToolButton::clicked, this, &ReadingView::GoBack);
    QToolButton* find = Button(QStringLiteral("查找正文"), "readingFind", m_tools);
    find->setToolTip(QStringLiteral("查找正文（Ctrl+F）"));
    tools->addWidget(find);
    tools->addSpacing(8);
    m_smaller = Button(QStringLiteral("−"), "readingZoomOut", m_tools);
    m_smaller->setAccessibleName(QStringLiteral("缩小正文字号"));
    m_smaller->setToolTip(QStringLiteral("缩小正文字号，最低 80%"));
    m_reset = Button(QString(), "readingZoomReset", m_tools);
    m_reset->setAccessibleName(QStringLiteral("恢复默认正文字号"));
    m_reset->setToolTip(QStringLiteral("恢复默认字号（100%）"));
    m_larger = Button(QStringLiteral("＋"), "readingZoomIn", m_tools);
    m_larger->setAccessibleName(QStringLiteral("放大正文字号"));
    m_larger->setToolTip(QStringLiteral("放大正文字号，最高 200%"));
    tools->addWidget(m_smaller);
    tools->addWidget(m_reset);
    tools->addWidget(m_larger);
    m_toolbar->addWidget(m_navigation, 0, 0, Qt::AlignLeft);
    m_toolbar->setColumnStretch(0, 1);
    m_toolbar->addWidget(m_tools, 0, 1, Qt::AlignRight);
    layout->addLayout(m_toolbar);

    m_findRow = new QWidget(this);
    m_findRow->setObjectName("readingFindRow");
    QGridLayout* search = new QGridLayout(m_findRow);
    search->setContentsMargins(0, 0, 0, 0);
    search->setHorizontalSpacing(6);
    search->setVerticalSpacing(4);
    QLabel* label = new QLabel(QStringLiteral("查找"), m_findRow);
    m_query = new QLineEdit(m_findRow);
    m_query->setObjectName("readingQuery");
    m_query->setAccessibleName(QStringLiteral("查找正文中的文字或金额"));
    m_query->setToolTip(QStringLiteral("输入文字或金额；Enter 下一处，Shift+Enter 上一处"));
    m_query->setMinimumWidth(70);
    m_query->setMaxLength(256);
    m_query->installEventFilter(this);
    label->setBuddy(m_query);
    m_previous = Button(QStringLiteral("上一处"), "readingPrevious", m_findRow);
    m_next = Button(QStringLiteral("下一处"), "readingNext", m_findRow);
    QToolButton* close = Button(QStringLiteral("关闭"), "readingCloseFind", m_findRow);
    close->setToolTip(QStringLiteral("关闭查找（Esc）"));
    search->addWidget(label, 0, 0);
    search->addWidget(m_query, 0, 1);
    search->setColumnStretch(1, 1);
    search->addWidget(m_previous, 0, 2);
    search->addWidget(m_next, 0, 3);
    search->addWidget(close, 0, 4);
    m_matchStatus = new QLabel(m_findRow);
    m_matchStatus->setObjectName("readingMatchStatus");
    m_matchStatus->setTextFormat(Qt::PlainText);
    m_matchStatus->setWordWrap(true);
    search->addWidget(m_matchStatus, 1, 1, 1, 4);
    layout->addWidget(m_findRow);
    m_findRow->hide();

    m_browser->setOpenLinks(false);
    m_browser->setOpenExternalLinks(false);
    connect(m_browser, &QTextBrowser::anchorClicked, this, [this](const QUrl& url) {
        if (url.isRelative() && url.path().isEmpty() && !url.hasQuery() && !url.fragment().isEmpty()) JumpTo(url.fragment());
    });
    m_browser->setUndoRedoEnabled(false);
    m_browser->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    m_browser->setTabChangesFocus(true);
    m_browser->document()->setDefaultFont(QFont(QStringLiteral("Microsoft YaHei UI"), 12));
    m_browser->document()->setDocumentMargin(18);
    m_browser->document()->setDefaultStyleSheet(QStringLiteral(
        "body { color:#24313E; } p { margin-top:0; margin-bottom:12px; }"
        "h2 { font-size:16.5pt; font-weight:600; color:#17212B; margin-top:26px; margin-bottom:14px; }"
        "h3 { font-size:13.5pt; font-weight:600; color:#24313E; margin-top:20px; margin-bottom:10px; }"
        "ul { margin-top:0; margin-bottom:14px; } li { margin-bottom:8px; }"));
    m_browser->setMinimumHeight(160);
    m_body = new QHBoxLayout;
    m_body->setContentsMargins(0, 0, 0, 0);
    m_body->addWidget(m_browser);
    layout->addLayout(m_body, 1);
    setFocusProxy(m_browser);

    QShortcut* findShortcut = new QShortcut(QKeySequence::Find, this);
    findShortcut->setContext(Qt::WidgetWithChildrenShortcut);
    connect(findShortcut, &QShortcut::activated, this, &ReadingView::OpenFind);
    QShortcut* backShortcut = new QShortcut(QKeySequence(Qt::ALT | Qt::Key_Left), this);
    backShortcut->setContext(Qt::WidgetWithChildrenShortcut);
    connect(backShortcut, &QShortcut::activated, this, &ReadingView::GoBack);
    QShortcut* escape = new QShortcut(QKeySequence(Qt::Key_Escape), this);
    escape->setContext(Qt::WidgetWithChildrenShortcut);
    connect(escape, &QShortcut::activated, this, &ReadingView::CloseFind);
    connect(find, &QToolButton::clicked, this, &ReadingView::OpenFind);
    connect(close, &QToolButton::clicked, this, &ReadingView::CloseFind);
    connect(m_query, &QLineEdit::textChanged, this, [this]() { Find(false, true); });
    connect(m_previous, &QToolButton::clicked, this, [this]() { Find(true); });
    connect(m_next, &QToolButton::clicked, this, [this]() { Find(false); });
    connect(m_smaller, &QToolButton::clicked, this, [this]() { SetZoomPercent(m_zoom - 10); });
    connect(m_larger, &QToolButton::clicked, this, [this]() { SetZoomPercent(m_zoom + 10); });
    connect(m_reset, &QToolButton::clicked, this, [this]() { SetZoomPercent(100); });
    UpdateTools();
}

QToolButton* ReadingView::Button(const QString& text, const char* name, QWidget* parent)
{
    QToolButton* button = new QToolButton(parent);
    button->setObjectName(name);
    button->setProperty("readingControl", true);
    button->setText(text);
    button->setFocusPolicy(Qt::StrongFocus);
    button->setMinimumHeight(32);
    return button;
}

void ReadingView::AddSection(const QString& title, const QString& anchor)
{
    QToolButton* button = Button(title, "readingSection", m_navigation);
    button->setAccessibleName(QStringLiteral("跳转到%1").arg(title));
    connect(button, &QToolButton::clicked, this, [this, anchor]() { JumpTo(anchor); });
    m_sections->addWidget(button);
}

void ReadingView::SetHtml(const QString& html, const QString& identity)
{
    // A duplicate delivery or a return to the same immutable result is not a new document.
    if (!identity.isEmpty() && identity == m_identity && html == m_html) return;
    ++m_locationRevision;
    m_identity = identity;
    m_html = html;
    m_history.clear();
    m_back->setEnabled(false);
    m_match = QTextCursor();
    m_query->clear();
    m_findRow->hide();
    m_browser->setExtraSelections(QList<QTextEdit::ExtraSelection>());
    // setHtml inherits the current default font, so restore the baseline before parsing.
    m_browser->document()->setDefaultFont(QFont(QStringLiteral("Microsoft YaHei UI"), 12));
    m_browser->setHtml(html);
    RememberFormats();
    ApplyZoom();
    m_browser->moveCursor(QTextCursor::Start);
    m_browser->verticalScrollBar()->setValue(0);
    m_browser->horizontalScrollBar()->setValue(0);
    UpdateTools();
}

void ReadingView::RememberFormats()
{
    m_runs.clear();
    m_blocks.clear();
    for (QTextBlock block = m_browser->document()->begin(); block.isValid(); block = block.next()) {
        Block stored;
        stored.start = block.position();
        stored.format = block.blockFormat();
        stored.format.setLineHeight(150, QTextBlockFormat::ProportionalHeight);
        if (block == m_browser->document()->begin()) stored.format.setTopMargin(0);
        m_blocks.append(stored);
        for (QTextBlock::iterator it = block.begin(); !it.atEnd(); ++it) {
            const QTextFragment fragment = it.fragment();
            if (!fragment.isValid()) continue;
            Run run;
            run.start = fragment.position();
            run.length = fragment.length();
            run.format = fragment.charFormat();
            run.points = run.format.fontPointSize();
            if (run.points <= 0 && run.format.font().pixelSize() > 0)
                run.points = run.format.font().pixelSize() * 72.0 / 96.0;
            if (run.points <= 0) run.points = 12;
            m_runs.append(run);
        }
    }
}

void ReadingView::SetZoomPercent(int percent)
{
    percent = qBound(80, percent, 200);
    if (m_zoom == percent) return;
    m_zoom = percent;
    ApplyZoom();
    QSettings().setValue("reading/zoomPercent", m_zoom);
    UpdateTools();
}

void ReadingView::ApplyZoom()
{
    const QTextCursor top = m_browser->cursorForPosition(QPoint(4, 4));
    const int topOffset = m_browser->cursorRect(top).top();
    const qreal scale = m_zoom / 100.0;
    QTextCursor edit(m_browser->document());
    edit.beginEditBlock();
    QFont font(QStringLiteral("Microsoft YaHei UI"));
    font.setPointSizeF(12 * scale);
    m_browser->document()->setDefaultFont(font);
    for (const Run& run : m_runs) {
        edit.setPosition(run.start);
        edit.setPosition(run.start + run.length, QTextCursor::KeepAnchor);
        QTextCharFormat format = run.format;
        format.clearProperty(QTextFormat::FontPixelSize);
        format.setFontPointSize(run.points * scale);
        edit.setCharFormat(format);
    }
    for (const Block& block : m_blocks) {
        edit.setPosition(block.start);
        QTextBlockFormat format = block.format;
        format.setTopMargin(format.topMargin() * scale);
        format.setBottomMargin(format.bottomMargin() * scale);
        edit.setBlockFormat(format);
    }
    edit.endEditBlock();
    // Force rich-text tables to finish reflowing before restoring a document position.
    m_browser->document()->documentLayout()->documentSize();
    m_browser->verticalScrollBar()->setValue(m_browser->verticalScrollBar()->value()
        + m_browser->cursorRect(top).top() - topOffset);
    if (!m_match.isNull()) RevealMatch();
}

void ReadingView::RevealMatch()
{
    const auto reveal = [this]() {
        if (m_match.isNull()) return;
        m_browser->document()->documentLayout()->documentSize();
        QTextCursor start = m_match;
        start.setPosition(m_match.selectionStart());
        m_browser->verticalScrollBar()->setValue(m_browser->verticalScrollBar()->value()
            + m_browser->cursorRect(start).top() - 24);
    };
    reveal();
    // Showing the find row can resize the viewport after the current event.
    // Explicit navigation or replacing the document invalidates this queued reveal.
    const quint64 revision = ++m_locationRevision;
    QTimer::singleShot(0, this, [this, revision, reveal]() {
        if (revision == m_locationRevision) reveal();
    });
}

void ReadingView::OpenFind()
{
    m_findRow->show();
    m_query->setFocus(Qt::ShortcutFocusReason);
    m_query->selectAll();
    if (m_query->text().isEmpty()) m_matchStatus->setText(QStringLiteral("输入文字或金额，按 Enter 查找下一处"));
}

void ReadingView::CloseFind()
{
    m_findRow->hide();
    m_query->clear();
    m_browser->setFocus(Qt::ShortcutFocusReason);
}

void ReadingView::Find(bool backwards, bool restart)
{
    ++m_locationRevision;
    const QString query = m_query->text();
    m_previous->setEnabled(!query.isEmpty());
    m_next->setEnabled(!query.isEmpty());
    if (query.isEmpty()) {
        m_match = QTextCursor();
        m_browser->setExtraSelections(QList<QTextEdit::ExtraSelection>());
        m_matchStatus->setText(QStringLiteral("输入文字或金额，按 Enter 查找下一处"));
        return;
    }
    QTextCursor from(m_browser->document());
    if (!restart && !m_match.isNull()) from.setPosition(backwards ? m_match.selectionStart() : m_match.selectionEnd());
    else if (backwards) from.movePosition(QTextCursor::End);
    QTextCursor match = FindLiteral(m_browser->document(), query, from.position(), backwards);
    bool wrapped = false;
    if (match.isNull() && !restart) {
        from.movePosition(backwards ? QTextCursor::End : QTextCursor::Start);
        match = FindLiteral(m_browser->document(), query, from.position(), backwards);
        wrapped = !match.isNull();
    }
    m_match = match;
    QList<QTextEdit::ExtraSelection> highlights;
    if (!match.isNull()) {
        QTextEdit::ExtraSelection selection;
        selection.cursor = match;
        selection.format.setBackground(QColor("#FFF0B3"));
        selection.format.setForeground(QColor("#24313E"));
        highlights.append(selection);
        RevealMatch();
        m_matchStatus->setText(wrapped ? QStringLiteral("已循环到另一端的匹配项") : QStringLiteral("已找到；Enter 下一处，Shift+Enter 上一处"));
    } else {
        m_matchStatus->setText(QStringLiteral("未找到匹配内容"));
    }
    m_browser->setExtraSelections(highlights);
}

void ReadingView::JumpTo(const QString& anchor)
{
    // Move the keyboard caret to the section, without selecting text or rebuilding it.
    for (QTextBlock block = m_browser->document()->begin(); block.isValid(); block = block.next()) {
        for (QTextBlock::iterator it = block.begin(); !it.atEnd(); ++it) {
            if (it.fragment().charFormat().anchorNames().contains(anchor)) {
                ++m_locationRevision;
                const QTextCursor top=m_browser->cursorForPosition(QPoint(4,4));
                m_history.append({m_browser->textCursor(),top,m_browser->cursorRect(top).top(),m_browser->horizontalScrollBar()->value()});
                if (m_history.size()>32) m_history.removeFirst();
                m_back->setEnabled(true);
                m_browser->setFocus(Qt::ShortcutFocusReason);
                QTextCursor cursor(m_browser->document());
                cursor.setPosition(it.fragment().position());
                m_browser->setTextCursor(cursor);
                m_browser->scrollToAnchor(anchor);
                return;
            }
        }
    }
}

void ReadingView::GoBack()
{
    if (m_history.isEmpty()) return;
    ++m_locationRevision;
    const Location location=m_history.takeLast();
    m_browser->setFocus(Qt::ShortcutFocusReason);
    m_browser->setTextCursor(location.cursor);
    m_browser->verticalScrollBar()->setValue(m_browser->verticalScrollBar()->value()
        + m_browser->cursorRect(location.top).top() - location.offset);
    m_browser->horizontalScrollBar()->setValue(location.horizontal);
    m_back->setEnabled(!m_history.isEmpty());
}

bool ReadingView::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_query && event->type() == QEvent::KeyPress) {
        QKeyEvent* key = static_cast<QKeyEvent*>(event);
        if (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter) {
            Find(key->modifiers().testFlag(Qt::ShiftModifier));
            return true;
        }
    }
    return QWidget::eventFilter(watched, event);
}

void ReadingView::UpdateTools()
{
    m_reset->setText(QString::number(m_zoom) + QLatin1Char('%'));
    m_smaller->setEnabled(m_zoom > 80);
    m_larger->setEnabled(m_zoom < 200);
    m_previous->setEnabled(!m_query->text().isEmpty());
    m_next->setEnabled(!m_query->text().isEmpty());
}

void ReadingView::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    const bool compact = width() < m_navigation->sizeHint().width() + m_tools->sizeHint().width() + 24;
    if (compact != m_compact) {
        m_compact = compact;
        m_toolbar->removeWidget(m_tools);
        m_toolbar->addWidget(m_tools, compact ? 1 : 0, compact ? 0 : 1,
                            compact ? Qt::AlignLeft : Qt::AlignRight);
    }
    // The reading column stays comfortable in a wide workspace; surrounding tools keep their width.
    const int inset = qMax(0, (width() - 840) / 2);
    m_body->setContentsMargins(inset, 0, inset, 0);
}
