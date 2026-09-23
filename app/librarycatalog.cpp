#include "librarycatalog.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSaveFile>
#include <QSet>

QString LibraryCatalog::DefaultDirectory()
{
    const QString configured = QString::fromLocal8Bit(qgetenv("SYY_LIBRARY_PATH"));
    return configured.isEmpty() ? QDir(QCoreApplication::applicationDirPath()).filePath("library") : configured;
}

LibraryCatalog::LibraryCatalog(const QString& directory)
    : m_directory(QDir(directory.isEmpty() ? DefaultDirectory() : directory).absolutePath())
{
}

bool LibraryCatalog::Load(QString* error)
{
    m_entries.clear(); m_relations = QJsonObject();
    QFile file(QDir(m_directory).filePath("index.json"));
    if (!file.open(QIODevice::ReadOnly)) {
        if (error) *error = QStringLiteral("未找到资料库。请将交付包的 library 文件夹与程序放在同一目录。");
        return false;
    }
    QJsonParseError parse;
    const QJsonObject root = QJsonDocument::fromJson(file.readAll(), &parse).object();
    const QJsonArray entries = root.value("entries").toArray();
    if (parse.error != QJsonParseError::NoError || root.value("schemaVersion").toInt() != 1 || entries.isEmpty()) {
        if (error) *error = QStringLiteral("资料目录无法读取，请重新复制完整的资料包。");
        return false;
    }
    QSet<QString> ids;
    for (const QJsonValue& value : entries) {
        const QJsonObject row = value.toObject();
        LibraryEntry entry;
        entry.id = row.value("id").toString(); entry.title = row.value("title").toString();
        entry.collection = row.value("collection").toString(); entry.group = row.value("group").toString();
        entry.category = row.value("category").toString(); entry.path = row.value("path").toString();
        entry.preview = row.value("preview").toString(); entry.format = row.value("format").toString();
        entry.status = row.value("status").toString("ready"); entry.note = row.value("note").toString();
        for (const QJsonValue& scenario : row.value("scenarios").toArray()) entry.scenarios << scenario.toString();
        if (entry.id.isEmpty() || entry.title.isEmpty() || ids.contains(entry.id) ||
            (entry.collection != "articles" && entry.collection != "contracts")) {
            m_entries.clear();
            if (error) *error = QStringLiteral("资料目录存在重复或无效条目，请重新复制完整的资料包。");
            return false;
        }
        ids.insert(entry.id); m_entries.append(entry);
    }
    m_relations = root.value("relatedCategories").toObject();
    return true;
}

const LibraryEntry* LibraryCatalog::Find(const QString& id) const
{
    for (const LibraryEntry& entry : m_entries) if (entry.id == id) return &entry;
    return 0;
}

QList<LibraryEntry> LibraryCatalog::Related(const QString& scenario) const
{
    QList<LibraryEntry> result;
    for (const LibraryEntry& entry : m_entries)
        if (entry.scenarios.contains(scenario)) result.append(entry);
    return result;
}

QStringList LibraryCatalog::RelatedCategories(const QString& scenario) const
{
    QStringList result;
    for (const QJsonValue& value : m_relations.value(scenario).toArray()) result << value.toString();
    return result;
}

QString LibraryCatalog::FilePath(const QString& relative) const
{
    return FilePath(relative, QFileInfo(m_directory).canonicalFilePath());
}

QString LibraryCatalog::FilePath(const QString& relative, const QString& root) const
{
    if (relative.isEmpty() || QDir::isAbsolutePath(relative) || relative.contains(':') ||
        relative.contains('\\') || relative.split('/').contains("..")) return QString();
    const QFileInfo file(QDir(m_directory).filePath(relative));
    const QString canonical = file.canonicalFilePath();
    if (root.isEmpty() || !file.isFile() || !canonical.startsWith(root + '/', Qt::CaseInsensitive)) return QString();
    return canonical;
}

bool LibraryCatalog::IsAvailable(const LibraryEntry& entry) const
{
    return IsAvailable(entry, QFileInfo(m_directory).canonicalFilePath());
}

bool LibraryCatalog::IsAvailable(const LibraryEntry& entry, const QString& root) const
{
    static const QSet<QString> extensions = {"docx", "doc", "xlsx", "xls", "pptx", "ppt", "wps", "pdf", "zip", "html"};
    return entry.status == "ready" && extensions.contains(QFileInfo(entry.path).suffix().toLower()) && !FilePath(entry.path, root).isEmpty();
}

QSet<QString> LibraryCatalog::AvailableIds(const QList<LibraryEntry>& entries) const
{
    QSet<QString> result;
    if (entries.isEmpty()) return result;
    // Resolve the same directory once per list refresh, never cache file availability.
    const QString root = QFileInfo(m_directory).canonicalFilePath();
    for (const LibraryEntry& entry : entries)
        if (IsAvailable(entry, root)) result.insert(entry.id);
    return result;
}

bool LibraryCatalog::SaveCopy(const QString& source, const QString& destination, QString* error)
{
    if (QFileInfo(source).absoluteFilePath().compare(QFileInfo(destination).absoluteFilePath(), Qt::CaseInsensitive) == 0) {
        if (error) *error = QStringLiteral("请为副本选择另一个位置。");
        return false;
    }
    QFile input(source); QSaveFile output(destination);
    if (!input.open(QIODevice::ReadOnly) || !output.open(QIODevice::WriteOnly)) {
        if (error) *error = QStringLiteral("无法保存副本，请检查目标文件夹是否可写。");
        return false;
    }
    while (!input.atEnd()) {
        const QByteArray block = input.read(65536);
        if (input.error() != QFile::NoError || output.write(block) != block.size()) {
            if (error) *error = QStringLiteral("文件复制未完成，请重试。");
            return false;
        }
    }
    if (!output.commit()) {
        if (error) *error = output.errorString();
        return false;
    }
    return true;
}
