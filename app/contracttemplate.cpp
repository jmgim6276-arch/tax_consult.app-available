#include "contracttemplate.h"
#include "contentcatalog.h"

#include <QBuffer>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QSaveFile>
#include <QSet>
#include <QXmlStreamReader>
#include <QtGui/private/qzipreader_p.h>
#include <QtGui/private/qzipwriter_p.h>

namespace {
const qint64 limit = 8 * 1024 * 1024;
const QRegularExpression token("\\$VALUE[0-9]+");
QByteArray Hash(const QByteArray& bytes) { return QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex(); }
QByteArray Read(const QString& path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly) || file.size()>limit) return {};
    return file.readAll();
}
QJsonObject Definition(const QByteArray& hash) {
    for(const auto& entry:ContentCatalog::Current().entries) {
        if(entry.value("kind").toString()=="contract" && ContentCatalog::Available(entry)
            && entry.value("sha256").toString().toLatin1()==hash) {
            auto definition=entry.value("catalog").toObject();
            if(definition.value("fields").toArray().isEmpty())return {};
            definition.insert("title",entry.value("title"));return definition;
        }
    }
    QFile file(":/contracts/templates.json");
    if (!file.open(QIODevice::ReadOnly)) return {};
    for (const auto& value:QJsonDocument::fromJson(file.readAll()).array()) {
        const auto row=value.toObject();
        if (row["sha256"].toString().toLatin1()==hash) return row;
    }
    return {};
}
bool ValidXml(const QByteArray& xml) {
    QXmlStreamReader reader(xml);
    while (!reader.atEnd()) {
        reader.readNext();
        if (reader.isDTD() || reader.isEntityReference()) return false;
    }
    return !reader.hasError();
}
QString Decode(const QString& text) {
    QXmlStreamReader reader("<r>"+text+"</r>");
    reader.readNextStartElement();
    return reader.readElementText();
}
struct TextRun { int start, length, offset; QString opening, text; };
}

bool ContractTemplate::IsSupported(const QString& path)
{
    return !Definition(Hash(Read(path))).isEmpty();
}

bool ContractTemplate::SourceCurrent() const
{
    return !m_source.isEmpty() && Hash(Read(m_source))==m_hash;
}

bool ContractTemplate::Load(const QString& path, QString& error)
{
    m_parts.clear();m_fields.clear();m_source.clear();m_title.clear();m_hash.clear();error.clear();
    const QByteArray bytes=Read(path),hash=Hash(bytes);
    const auto definition=Definition(hash);
    if (definition.isEmpty()) { error=QStringLiteral("模板缺失或版本未核对，请重新复制已支持的原版模板。");return false; }
    QBuffer buffer;buffer.setData(bytes);buffer.open(QIODevice::ReadOnly);QZipReader zip(&buffer);
    qint64 total=0;
    for (const auto& entry:zip.fileInfoList()) {
        if (entry.isDir) continue;
        if (!entry.isFile || entry.size>limit || (total+=entry.size)>limit || m_parts.contains(entry.filePath)) {
            m_parts.clear();error=QStringLiteral("模板包结构无效或超过读取范围。");return false;
        }
        m_parts[entry.filePath]=zip.fileData(entry.filePath);
        if (m_parts[entry.filePath].size()!=entry.size) { m_parts.clear();error=QStringLiteral("模板包内容损坏。");return false; }
    }
    if (zip.status()!=QZipReader::NoError || !ValidXml(m_parts.value("word/document.xml"))) {
        m_parts.clear();error=QStringLiteral("模板正文无法读取。");return false;
    }
    QMap<QString,QString> placeholders;
    for (const auto& value:definition["fields"].toArray()) {
        const auto field=value.toObject();ContractField entry;
        entry.id=field["id"].toString();entry.label=field["label"].toString();
        if (entry.id.isEmpty() || entry.label.isEmpty() || placeholders.contains(entry.id)) {
            m_parts.clear();m_fields.clear();error=QStringLiteral("模板字段配置无效。");return false;
        }
        placeholders[entry.id]=QStringLiteral("〔%1〕").arg(entry.label);m_fields<<entry;
    }
    QByteArray ignored;QStringList paragraphs;
    if (!FillXml(m_parts["word/document.xml"],placeholders,ignored,paragraphs,error)) {
        m_parts.clear();m_fields.clear();return false;
    }
    for (auto& field:m_fields) {
        const auto marker=placeholders[field.id];
        for (const auto& paragraph:paragraphs) if (paragraph.contains(marker)) {field.context=paragraph;break;}
    }
    m_source=QFileInfo(path).canonicalFilePath();m_hash=hash;m_title=definition["title"].toString();return true;
}

bool ContractTemplate::FillXml(const QByteArray& xml,const QMap<QString,QString>& values,
                             QByteArray& filled,QStringList& paragraphs,QString& error)
{
    filled.clear();paragraphs.clear();error.clear();
    if (xml.size()>limit || !ValidXml(xml)) {error=QStringLiteral("模板正文无效。");return false;}
    for (auto it=values.begin();it!=values.end();++it) {
        if (it.value().size()>2000 || it.value().contains("$VALUE") ||
            it.value().contains(QRegularExpression("[\\x00-\\x1f]"))) {
            error=QStringLiteral("填写内容过长或含不支持的控制字符。");return false;
        }
    }
    QString document=QString::fromUtf8(xml);QSet<QString> seen;
    const QRegularExpression paragraphPattern("<w:p(?:\\s[^>]*)?>.*?</w:p>",QRegularExpression::DotMatchesEverythingOption);
    const QRegularExpression runPattern("(<w:t(?:\\s[^>]*)?>)(.*?)</w:t>",QRegularExpression::DotMatchesEverythingOption);
    struct Edit { int start,length;QString text; };QList<Edit> edits;
    auto paragraphMatches=paragraphPattern.globalMatch(document);
    while (paragraphMatches.hasNext()) {
        const auto match=paragraphMatches.next();const QString original=match.captured();QString text;
        QList<TextRun> runs;auto runMatches=runPattern.globalMatch(original);
        while (runMatches.hasNext()) {
            const auto run=runMatches.next();TextRun part;
            part.start=run.capturedStart();part.length=run.capturedLength();part.offset=text.size();
            part.opening=run.captured(1);part.text=Decode(run.captured(2));text+=part.text;runs<<part;
        }
        QList<QRegularExpressionMatch> tokens;auto matches=token.globalMatch(text);
        while(matches.hasNext())tokens<<matches.next();
        for(int index=tokens.size()-1;index>=0;--index) {
            const auto item=tokens[index];const auto id=item.captured();seen.insert(id);
            if(!values.contains(id)){error=QStringLiteral("仍有未填写的模板位置，请补齐或明确留空。");return false;}
            const int start=item.capturedStart(),end=item.capturedEnd();
            for(int r=runs.size()-1;r>=0;--r) {
                auto& run=runs[r];const int from=qMax(start,run.offset),to=qMin(end,run.offset+run.text.size());
                if(from>=to)continue;
                run.text.replace(from-run.offset,to-from,from==start?values[id]:QString());
            }
        }
        QString paragraph=original,rendered;
        for(const auto& run:runs)rendered+=run.text;
        paragraphs<<rendered;
        if(tokens.isEmpty())continue;
        for(int r=runs.size()-1;r>=0;--r) {
            const auto& run=runs[r];QString opening=run.opening;
            if(!opening.contains("xml:space="))opening.insert(opening.size()-1," xml:space=\"preserve\"");
            paragraph.replace(run.start,run.length,opening+run.text.toHtmlEscaped()+"</w:t>");
        }
        edits<<Edit{match.capturedStart(),match.capturedLength(),paragraph};
    }
    if(seen.isEmpty() || seen!=QSet<QString>::fromList(values.keys())){error=QStringLiteral("模板位置与字段清单不一致，无法生成。");paragraphs.clear();return false;}
    for(int i=edits.size()-1;i>=0;--i)document.replace(edits[i].start,edits[i].length,edits[i].text);
    const auto bytes=document.toUtf8();
    if(!ValidXml(bytes)){error=QStringLiteral("填写内容无法保存为有效文档。");paragraphs.clear();return false;}
    filled=bytes;return true;
}

bool ContractTemplate::Fill(const QMap<QString,QString>& values,QByteArray& package,
                          QStringList& paragraphs,QString& error) const
{
    package.clear();paragraphs.clear();error.clear();
    if(m_source.isEmpty()){error=QStringLiteral("请先选择有效模板。");return false;}
    QByteArray xml;
    if(!FillXml(m_parts.value("word/document.xml"),values,xml,paragraphs,error))return false;
    QBuffer buffer(&package);buffer.open(QIODevice::WriteOnly);QZipWriter writer(&buffer);
    for(auto it=m_parts.begin();it!=m_parts.end();++it)writer.addFile(it.key(),it.key()=="word/document.xml"?xml:it.value());
    writer.close();
    if(writer.status()!=QZipWriter::NoError){package.clear();paragraphs.clear();error=QStringLiteral("无法生成文档工作副本。");return false;}
    return true;
}

bool ContractTemplate::Save(const QByteArray& package,const QString& destination,
                          const QString& libraryRoot,QString& error) const
{
    error.clear();const QFileInfo target(destination);
    const QString parent=target.dir().canonicalPath(),root=QFileInfo(libraryRoot).canonicalFilePath();
    if(!SourceCurrent()){error=QStringLiteral("原模板已变化，请重新打开并核对。");return false;}
    if(package.isEmpty() || parent.isEmpty() || target.suffix().compare("docx",Qt::CaseInsensitive)!=0){error=QStringLiteral("请选择可写目录中的 DOCX 文件名。");return false;}
    const auto resolved=target.exists()?target.canonicalFilePath():parent+'/'+target.fileName();
    if(resolved.compare(m_source,Qt::CaseInsensitive)==0 || (!root.isEmpty() &&
       (parent.compare(root,Qt::CaseInsensitive)==0 || parent.startsWith(root+'/',Qt::CaseInsensitive) || resolved.startsWith(root+'/',Qt::CaseInsensitive)))) {
        error=QStringLiteral("请另存到资料库以外的工作目录，不能覆盖原模板。");return false;
    }
    QSaveFile file(destination);
    if(!file.open(QIODevice::WriteOnly) || file.write(package)!=package.size() || !file.commit()) {
        error=QStringLiteral("保存失败，请检查文件是否被占用及目录权限。");return false;
    }
    return true;
}
