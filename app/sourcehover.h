#pragma once

#include <QHash>
#include <QObject>
#include <QPointer>
#include <QStringList>
#include <QSet>

class QWidget;

// Scope source wording and mode switches to one open business page.
class SourceHover : public QObject
{
public:
    explicit SourceHover(QWidget *page);
    void setScenario(const QString &id);
private:
    bool eventFilter(QObject *object, QEvent *event) override;
    void schedule();
    void refresh();
    void observe(QWidget *control);
    QSet<QWidget *> m_observed;
    QHash<QString,QSet<QString>> m_published;
    bool m_filterPublication = false;
    QWidget *m_page;
    QString m_scenario;
    bool m_pending = false;
    struct Binding {
        QPointer<QWidget> field, mark;
        QString previous, applied;
    };
    QHash<QWidget *, Binding> m_bindings;
};
