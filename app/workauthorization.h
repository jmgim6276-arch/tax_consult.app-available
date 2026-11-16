#ifndef WORKAUTHORIZATION_H
#define WORKAUTHORIZATION_H

// Issue #10: shared by UI and queued work; no financial data crosses this seam.
#include <QElapsedTimer>
#include <QReadWriteLock>
#include <QSet>
#include <QString>

class WorkAuthorization
{
public:
    explicit WorkAuthorization(bool required = true) : m_required(required) { m_clock.start(); }
    quint64 Revision() const { QReadLocker guard(&m_lock); return m_revision; }
    bool Allows(const QString& module) const {
        QReadLocker guard(&m_lock);
        return !m_required || ((m_session || m_clock.elapsed() < m_deadline) && m_modules.contains(module));
    }
    void Grant(const QSet<QString>& modules, qint64 milliseconds) {
        QWriteLocker guard(&m_lock);
        ++m_revision;
        m_session = false;
        m_modules = modules;
        m_deadline = m_clock.elapsed() + qMax<qint64>(0, milliseconds);
    }
    void Deny() { Grant(QSet<QString>(), 0); }
    // Freeze only a verified, still-valid login grant for this process session.
    bool BeginSession() {
        QWriteLocker guard(&m_lock);
        if (m_modules.isEmpty() || m_clock.elapsed() >= m_deadline) return false;
        m_session = true;
        return true;
    }
private:
    const bool m_required;
    mutable QReadWriteLock m_lock;
    QElapsedTimer m_clock;
    qint64 m_deadline = 0;
    bool m_session = false;
    quint64 m_revision = 0;
    QSet<QString> m_modules;
};
#endif
