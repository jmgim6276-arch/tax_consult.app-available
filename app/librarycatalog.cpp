#include "customermessage.h"
#include "librarycatalog.h"
#include "contentcatalog.h"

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
        if (error) *error = QStringLiteral("未找到资料库，请重新安装税参谋或联系客服。");
        return false;
    }
    QJsonParseError parse;
    const QJsonObject root = QJsonDocument::fromJson(file.readAll(), &parse).object();
    const QJsonArray entries = root.value("entries").toArray();
    if (parse.error != QJsonParseError::NoError || root.value("schemaVersion").toInt() != 1 || entries.isEmpty()) {
        if (error) *error = QStringLiteral("资料目录无法读取，请重新复制完整的资料包。");
        return false;
    }
    QSet<QString> ids, internalTemplateIds;
    for (const QJsonValue& value : entries) {
        const QJsonObject row = value.toObject();
        LibraryEntry entry;
        entry.id = row.value("id").toString(); entry.title = row.value("title").toString();
        entry.collection = row.value("collection").toString(); entry.group = row.value("group").toString();
        entry.category = row.value("category").toString(); entry.path = row.value("path").toString();
        entry.preview = row.value("preview").toString(); entry.format = row.value("format").toString();
        entry.status = row.value("status").toString("ready"); entry.note = row.value("note").toString();
        // The internal template folder in older catalogues has historical
        // category labels. Keep file paths and document identity unchanged.
        if (entry.collection == "contracts" && entry.path.startsWith("templates/")) {
            internalTemplateIds.insert(entry.id);
            entry.group = QStringLiteral("内置模板");
            entry.category = QStringLiteral("合同与报表模板");
            entry.note.clear();
            if (entry.format.compare("pdf", Qt::CaseInsensitive) == 0 && entry.title.startsWith(QStringLiteral("邮件设置"))) entry.title = QStringLiteral("邮件设置说明");
        }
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
    for(auto it=ContentCatalog::Current().entries.constBegin();it!=ContentCatalog::Current().entries.constEnd();++it) {
        const auto metadata=it.value();
        if(metadata.value("kind").toString()!="contract")continue;
        const auto catalog=metadata.value("catalog").toObject();
        const QString id=catalog.value("replacesId").toString();
        if(!id.isEmpty())for(int i=m_entries.size()-1;i>=0;--i)if(m_entries.at(i).id==id)m_entries.removeAt(i);
        LibraryEntry entry;entry.id="published-"+it.key();entry.title=metadata.value("title").toString();
        entry.collection="contracts";entry.group=catalog.value("group").toString(QStringLiteral("后台发布模板"));
        entry.category=catalog.value("category").toString(QStringLiteral("合同与收据"));
        // Sync changes both the path and category. Preserve the bundled download boundary
        // without removing the document from lookup, scenario bindings or form generation.
        entry.replacesInternalTemplate = internalTemplateIds.contains(id);
        entry.path="@content/"+it.key()+".docx";entry.format="docx";
        entry.status=ContentCatalog::Available(metadata)?"ready":"withdrawn";
        entry.note=metadata.value("source").toString();
        for(const auto value:catalog.value("scenarios").toArray())entry.scenarios<<value.toString();
        m_entries.append(entry);
    }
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
    if(relative.startsWith("@content/") && relative.endsWith(".docx")) {
        const QString key=relative.mid(9,relative.size()-14);
        const auto entry=ContentCatalog::Current().entries.value(key);
        return entry.value("kind").toString()=="contract"?ContentCatalog::Path(key):QString();
    }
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
        if (error) *error = CustomerError::Save();
        return false;
    }
    return true;
}
