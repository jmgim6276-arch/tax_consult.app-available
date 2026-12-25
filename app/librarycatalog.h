#ifndef LIBRARYCATALOG_H
#define LIBRARYCATALOG_H

#include <QJsonObject>
#include <QList>
#include <QSet>
#include <QString>
#include <QStringList>

struct LibraryEntry
{
    QString id, title, collection, group, category, path, preview, format, status, note;
    QStringList scenarios;
    bool replacesInternalTemplate = false; // Visibility in contract downloads only.
};

// The catalog contains document metadata only. It never reads the legacy account database.
class LibraryCatalog
{
public:
    explicit LibraryCatalog(const QString& directory = QString());
    bool Load(QString* error = 0);
    const QList<LibraryEntry>& Entries() const { return m_entries; }
    const LibraryEntry* Find(const QString& id) const;
    QList<LibraryEntry> Related(const QString& scenario) const;
    QStringList RelatedCategories(const QString& scenario) const;
    QString FilePath(const QString& relative) const;
    bool IsAvailable(const LibraryEntry& entry) const;
    QSet<QString> AvailableIds(const QList<LibraryEntry>& entries) const;
    QString Directory() const { return m_directory; }
    static QString DefaultDirectory();
    static bool SaveCopy(const QString& source, const QString& destination, QString* error);

private:
    QString FilePath(const QString& relative, const QString& canonicalRoot) const;
    bool IsAvailable(const LibraryEntry& entry, const QString& canonicalRoot) const;
    QString m_directory;
    QList<LibraryEntry> m_entries;
    QJsonObject m_relations;
};
#endif
