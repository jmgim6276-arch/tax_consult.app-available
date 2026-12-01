#pragma once
#include <QTextBrowser>
#include <functional>
class QPushButton;
class QAbstractButton;
class QWidget;

namespace OriginalHelp {
using Permission = std::function<bool()>;
using Document = std::function<void(const QString&, QWidget*)>;
void Install(QWidget* scope, const Permission& allowed, const Document& document = {});
bool Available(const QString& id);
void Bind(QPushButton* button, const QString& id);
// Attach an existing field icon without changing its label, colour or tooltip.
void BindIcon(QAbstractButton* button, const QString& id);
void StyleLink(QPushButton* button);
class Footer : public QTextBrowser
{
public:
    explicit Footer(QWidget* parent);
    void RefreshReadingSize() { m_contentWidth = -1; ArrangeTitles(); }
    void SetScenario(const QString& scenario);
protected:
    void showEvent(QShowEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;
private:
    void FitViewport();
    void ArrangeTitles();
    QList<QPair<QString,QString>> m_topics;
    int m_contentWidth = -1;
};
void Open(const QString& id, QWidget* parent);
}
