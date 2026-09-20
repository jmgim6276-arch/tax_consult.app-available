#ifndef READINGVIEW_H
#define READINGVIEW_H

#include <QTextCursor>
#include <QTextFormat>
#include <QVector>
#include <QWidget>

class QLabel;
class QLineEdit;
class QToolButton;
class QTextBrowser;
class QGridLayout;
class QHBoxLayout;

// A display-only document. Callers retain ownership of business/export content.
class ReadingView : public QWidget
{
    Q_OBJECT
public:
    explicit ReadingView(QTextBrowser* browser, QWidget* parent = 0);
    void AddSection(const QString& title, const QString& anchor);
    void SetHtml(const QString& html, const QString& identity);
    void SetZoomPercent(int percent);
    int ZoomPercent() const { return m_zoom; }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    struct Run { int start; int length; QTextCharFormat format; qreal points; };
    struct Block { int start; QTextBlockFormat format; };
    struct Location { QTextCursor cursor; QTextCursor top; int offset; int horizontal; };
    void OpenFind();
    void CloseFind();
    void Find(bool backwards, bool restart = false);
    void RememberFormats();
    void ApplyZoom();
    void RevealMatch();
    void UpdateTools();
    void JumpTo(const QString& anchor);
    void GoBack();
    QToolButton* Button(const QString& text, const char* name, QWidget* parent);

    QTextBrowser* m_browser;
    QWidget* m_navigation;
    QWidget* m_tools;
    QWidget* m_findRow;
    QGridLayout* m_toolbar;
    QHBoxLayout* m_sections;
    QHBoxLayout* m_body;
    QLineEdit* m_query;
    QLabel* m_matchStatus;
    QToolButton* m_smaller;
    QToolButton* m_larger;
    QToolButton* m_reset;
    QToolButton* m_previous;
    QToolButton* m_next;
    QToolButton* m_back;
    QVector<Location> m_history;
    QTextCursor m_match;
    QVector<Run> m_runs;
    QVector<Block> m_blocks;
    QString m_identity;
    QString m_html;
    int m_zoom;
    quint64 m_locationRevision = 0;
    bool m_compact = false;
};
#endif
