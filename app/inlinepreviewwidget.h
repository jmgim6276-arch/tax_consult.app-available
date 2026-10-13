#ifndef INLINEPREVIEWWIDGET_H
#define INLINEPREVIEWWIDGET_H

#include <QFrame>

class QTextBrowser;
class QToolButton;
class QPropertyAnimation;

// Display-only adaptation: the exported HTML remains untouched.
class InlinePreviewWidget : public QFrame
{
    Q_OBJECT
public:
    explicit InlinePreviewWidget(QWidget* parent = 0);
    bool LoadReport(const QString& path, QString& error);
    void ClearReport();
    QString ReportPath() const { return m_path; }
    QString PreviewHtml() const { return m_html; }
    bool IsExpanded() const;
    void SetExpanded(bool expanded, bool animate = true);

signals:
    FullViewRequested();
    OpenRequested();

private:
    QWidget* m_body;
    QTextBrowser* m_browser;
    QToolButton* m_toggle;
    QPropertyAnimation* m_animation;
    QString m_path;
    QString m_html;
};

#endif
