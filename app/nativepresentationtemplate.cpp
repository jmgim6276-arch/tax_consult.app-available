#include "nativepresentationtemplate.h"

#include <QBuffer>
#include <QDir>
#include <QDomDocument>
#include <QFileInfo>
#include <QImage>
#include <QSaveFile>
#include <QSet>
#include <QRegularExpression>
#include <QXmlInputSource>
#include <QXmlSimpleReader>
#include <QtGui/private/qzipreader_p.h>
#include <QtGui/private/qzipwriter_p.h>
#include <algorithm>

namespace
{
const QString nsA = QStringLiteral("http://schemas.openxmlformats.org/drawingml/2006/main");
const QString nsP = QStringLiteral("http://schemas.openxmlformats.org/presentationml/2006/main");
const QString nsR = QStringLiteral("http://schemas.openxmlformats.org/officeDocument/2006/relationships");
const QString nsRel = QStringLiteral("http://schemas.openxmlformats.org/package/2006/relationships");
const QString presentationName = QStringLiteral("ppt/presentation.xml");

quint32 Crc32(const QByteArray& data)
{
    quint32 crc = 0xffffffffU;
    for (unsigned char byte : data)
    {
        crc ^= byte;
        for (int bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
    return ~crc;
}

bool Fail(QString& error, const QString& detail)
{
    error = QStringLiteral("PPT 模板编辑失败：") + detail;
    return false;
}

QString LocalName(const QDomNode& node) { return node.nodeName().section(':', -1); }

QVector<QDomElement> Children(const QDomNode& node, const QString& local)
{
    QVector<QDomElement> result;
    for (QDomNode child = node.firstChild(); !child.isNull(); child = child.nextSibling())
        if (child.isElement() && LocalName(child) == local) result.append(child.toElement());
    return result;
}

QDomElement Child(const QDomNode& node, const QString& local)
{
    const QVector<QDomElement> nodes = Children(node, local);
    return nodes.isEmpty() ? QDomElement() : nodes.first();
}

void Descendants(const QDomNode& node, const QString& local, QVector<QDomElement>& result)
{
    for (QDomNode child = node.firstChild(); !child.isNull(); child = child.nextSibling())
    {
        if (child.isElement() && LocalName(child) == local) result.append(child.toElement());
        Descendants(child, local, result);
    }
}

QDomElement Add(QDomDocument& doc, QDomNode parent, const QString& name)
{
    QDomElement result = doc.createElement(name);
    parent.appendChild(result);
    return result;
}

void Text(QDomDocument& doc, QDomElement node, const QString& value)
{
    while (!node.firstChild().isNull()) node.removeChild(node.firstChild());
    node.appendChild(doc.createTextNode(value));
}

QString Relationships(const QString& part)
{
    const int slash = part.lastIndexOf('/');
    return part.left(slash + 1) + QStringLiteral("_rels/") + part.mid(slash + 1) + QStringLiteral(".rels");
}

QString Target(const QString& part, const QString& target)
{
    return QDir::cleanPath(target.startsWith('/') ? target.mid(1)
            : part.left(part.lastIndexOf('/') + 1) + target);
}

class Package
{
public:
    QMap<QString, QByteArray> files;
    QMap<QString, QByteArray> originals;
    QMap<QString, QDomDocument> documents;
    QVector<QString> slides;

    bool ReadXml(const QString& name, QDomDocument& doc, QString& error) const
    {
        const QByteArray bytes = files.value(name);
        QXmlInputSource source;source.setData(bytes);
        QXmlSimpleReader reader;
        reader.setFeature(QStringLiteral("http://xml.org/sax/features/namespaces"),false);
        reader.setFeature(QStringLiteral("http://xml.org/sax/features/namespace-prefixes"),true);
        // QDomDocument's byte-array overload discards whitespace-only a:t runs.
        // These spaces are report text, not insignificant XML indentation.
        reader.setFeature(QStringLiteral("http://qt-project.org/xml/features/report-whitespace-only-CharData"),true);
        if (bytes.isEmpty() || bytes.contains("<!DOCTYPE") || bytes.contains("<!ENTITY")
                || !doc.setContent(&source,&reader))
            return Fail(error, QStringLiteral("无效 XML 部件：%1").arg(name));
        return true;
    }

    bool Load(const QString& path, QString& error)
    {
        if (!QFileInfo(path).isFile() || QFileInfo(path).size() > 64 * 1024 * 1024)
            return Fail(error, QStringLiteral("模板不存在或超过大小限制"));
        QZipReader zip(path);
        const auto entries = zip.fileInfoList();
        if (zip.status() != QZipReader::NoError || entries.isEmpty() || entries.size() > 8192)
            return Fail(error, QStringLiteral("无法读取模板 ZIP"));
        qint64 total = 0;
        for (const auto& entry : entries)
        {
            if (entry.isDir) continue;
            const QString name = entry.filePath;
            if (!entry.isFile || entry.isSymLink || name.isEmpty() || name.startsWith('/')
                    || name.contains('\\') || name.contains(':') || QDir::cleanPath(name) != name
                    || name.startsWith("../") || files.contains(name) || entry.size < 0
                    || entry.size > 32 * 1024 * 1024 || (total += entry.size) > 256 * 1024 * 1024)
                return Fail(error, QStringLiteral("无效或过大的模板部件"));
            const QByteArray bytes = zip.fileData(name);
            if (zip.status() != QZipReader::NoError || bytes.size() != entry.size || Crc32(bytes) != entry.crc)
                return Fail(error, QStringLiteral("模板部件校验失败：%1").arg(name));
            files.insert(name, bytes);
        }
        for (auto file = files.constBegin(); file != files.constEnd(); ++file)
        {
            if (!file.key().endsWith(".rels")) continue;
            QDomDocument rels;
            if (!ReadXml(file.key(), rels, error)) return false;
            QString part = file.key() == "_rels/.rels" ? QString()
                    : QString(file.key()).replace("/_rels/", "/");
            if (!part.isEmpty()) part.chop(5);
            for (const auto& rel : Children(rels.documentElement(), "Relationship"))
                if (rel.attribute("TargetMode") != "External"
                        && !files.contains(Target(part, rel.attribute("Target"))))
                    return Fail(error, QStringLiteral("模板包含缺失的内部关系目标"));
        }
        QDomDocument presentation, rels;
        if (!ReadXml(presentationName, presentation, error)
                || !ReadXml(Relationships(presentationName), rels, error)) return false;
        if (LocalName(presentation.documentElement()) != "presentation")
            return Fail(error, QStringLiteral("不是受支持的 PPTX 模板"));
        QMap<QString, QString> targets;
        for (const auto& rel : Children(rels.documentElement(), "Relationship"))
            if (rel.attribute("Type") == nsR + "/slide" && rel.attribute("TargetMode") != "External")
                targets.insert(rel.attribute("Id"), Target(presentationName, rel.attribute("Target")));
        QSet<QString> used;
        for (const auto& slide : Children(Child(presentation.documentElement(), "sldIdLst"), "sldId"))
        {
            const QString name = targets.value(slide.attribute("r:id"));
            if (name.isEmpty() || !files.contains(name) || used.contains(name))
                return Fail(error, QStringLiteral("模板幻灯片关系无效"));
            slides.append(name);
            used.insert(name);
        }
        if (slides.isEmpty()) return Fail(error, QStringLiteral("模板没有幻灯片"));
        originals=files;
        return true;
    }

    bool Slide(int index, QDomDocument*& doc, QString& error)
    {
        if (index < 0 || index >= slides.size()) return Fail(error, QStringLiteral("原模板页码越界"));
        const QString name = slides[index];
        if (!documents.contains(name))
        {
            QDomDocument value;
            if (!ReadXml(name, value, error)) return false;
            if (Child(Child(value.documentElement(), "cSld"), "spTree").isNull())
                return Fail(error, QStringLiteral("幻灯片缺少形状树"));
            value.documentElement().setAttribute("xmlns:a", nsA);
            value.documentElement().setAttribute("xmlns:p", nsP);
            value.documentElement().setAttribute("xmlns:r", nsR);
            documents.insert(name, value);
        }
        doc = &documents[name];
        return true;
    }

    bool Replace(const PresentationTemplateReplacement& operation, QString& error)
    {
        QDomDocument* doc;
        if (!Slide(operation.slide, doc, error)) return false;
        QSet<QString> found;
        for (const auto& shape : Children(Child(Child(doc->documentElement(), "cSld"), "spTree"), "sp"))
        {
            // Original ReplaceText only sees text frames on top-level shapes.
            // python-pptx materializes this empty body when text_frame is read
            // from an auto-shape that has no text body in the source template.
            QDomElement body = Child(shape, "txBody");
            if (body.isNull())
            {
                body = doc->createElement("p:txBody");
                QDomElement editableShape = shape;
                const QDomElement extensions = Child(shape, "extLst");
                if (extensions.isNull()) editableShape.appendChild(body);
                else editableShape.insertBefore(body, extensions);
                Add(*doc, body, "a:bodyPr");
                Add(*doc, body, "a:p");
            }
            for (const auto& paragraph : Children(body, "p"))
                for (const auto& run : Children(paragraph, "r"))
                {
                    QDomElement text = Child(run, "t");
                    const QString key = text.text().trimmed();
                    if (!operation.values.contains(key)) continue;
                    const auto& value = operation.values[key];
                    if (value.fontSize < 0 || value.fontSize > 400000)
                        return Fail(error, QStringLiteral("无效文字字号"));
                    Text(*doc, text, value.text);
                    if (value.fontSize)
                    {
                        QDomElement properties = Child(run, "rPr");
                        if (properties.isNull())
                        {
                            properties = doc->createElement("a:rPr");
                            QDomElement editableRun = run;
                            editableRun.insertBefore(properties, editableRun.firstChild());
                        }
                        properties.setAttribute("sz", value.fontSize);
                    }
                    found.insert(key);
                }
        }
        if (operation.required && found.size() != operation.values.size())
            return Fail(error, QStringLiteral("第 %1 页缺少文字替换目标").arg(operation.slide + 1));
        return true;
    }

    bool SetShapeWidth(const PresentationTemplateShapeWidth& operation, QString& error)
    {
        if(operation.shapeId==0 || operation.width<0 || operation.width>100000000)
            return Fail(error,QStringLiteral("无效形状宽度或编号"));
        QDomDocument* doc;
        if(!Slide(operation.slide,doc,error)) return false;
        QDomElement target;
        for(const auto& shape:Children(Child(Child(doc->documentElement(),"cSld"),"spTree"),"sp"))
        {
            const auto identity=Child(Child(shape,"nvSpPr"),"cNvPr");
            if(identity.attribute("id").toUInt()!=operation.shapeId) continue;
            if(!target.isNull()) return Fail(error,QStringLiteral("目标形状编号重复"));
            target=shape;
        }
        if(target.isNull()) return Fail(error,QStringLiteral("找不到指定形状"));
        const auto properties=Child(target,"spPr");
        if(!operation.expectedPreset.isEmpty() && Child(properties,"prstGeom").attribute("prst")!=operation.expectedPreset)
            return Fail(error,QStringLiteral("目标形状类型与原模板不符"));
        auto extent=Child(Child(properties,"xfrm"),"ext");
        if(extent.isNull()) return Fail(error,QStringLiteral("目标形状没有尺寸"));
        extent.setAttribute("cx",QString::number(operation.width));
        return true;
    }

    bool SetRowHeight(const PresentationTemplateRowHeight& operation, QString& error)
    {
        if (operation.height <= 0 || operation.height > 100000000)
            return Fail(error, QStringLiteral("无效表格行高"));
        QDomDocument* doc;
        if (!Slide(operation.slide, doc, error)) return false;
        int index = 0;
        for (const auto& frame : Children(Child(Child(doc->documentElement(), "cSld"), "spTree"), "graphicFrame"))
        {
            auto table = Child(Child(Child(frame, "graphic"), "graphicData"), "tbl");
            if (table.isNull()) continue;
            if (index++ != operation.table) continue;
            const auto rows = Children(table, "tr");
            const qint64 total = rows.size() * operation.height;
            auto extent = Child(Child(frame, "xfrm"), "ext");
            if (rows.isEmpty() || extent.isNull() || total > 100000000)
                return Fail(error, QStringLiteral("表格尺寸无效或过大"));
            for (auto row : rows) row.setAttribute("h", QString::number(operation.height));
            // python-pptx row.height also notifies its graphic frame of the sum.
            extent.setAttribute("cy", QString::number(total));
            return true;
        }
        return Fail(error, QStringLiteral("找不到指定表格"));
    }

    bool ReplaceCell(const PresentationTemplateCell& operation, QString& error)
    {
        QDomDocument* doc;
        if (!Slide(operation.slide, doc, error)) return false;
        QVector<QDomElement> tables;
        for (const auto& frame : Children(Child(Child(doc->documentElement(), "cSld"), "spTree"), "graphicFrame"))
        {
            const auto table = Child(Child(Child(frame, "graphic"), "graphicData"), "tbl");
            if (!table.isNull()) tables.append(table);
        }
        if (operation.table < 0 || operation.table >= tables.size())
            return Fail(error, QStringLiteral("找不到指定表格"));
        const auto rows = Children(tables[operation.table], "tr");
        if (operation.row < 0 || operation.row >= rows.size())
            return Fail(error, QStringLiteral("表格单元格行号越界"));
        const auto cells = Children(rows[operation.row], "tc");
        if (operation.column < 0 || operation.column >= cells.size())
            return Fail(error, QStringLiteral("表格单元格列号越界"));
        if (!QRegularExpression("^[0-9A-Fa-f]{6}$").match(operation.fallbackColor).hasMatch())
            return Fail(error, QStringLiteral("无效单元格备用颜色"));
        auto body = Child(cells[operation.column], "txBody");
        if (body.isNull()) return Fail(error, QStringLiteral("表格缺少文字框"));
        auto paragraph = Child(body, "p");
        if (paragraph.isNull()) paragraph = Add(*doc, body, "a:p");
        auto run = Child(paragraph, "r");
        const bool existed = !run.isNull();
        if (run.isNull()) run = Add(*doc, paragraph, "a:r");
        auto text = Child(run, "t");
        if (text.isNull()) text = Add(*doc, run, "a:t");
        Text(*doc, text, operation.text);
        // Match original replace_table_cell_text: only the first run changes.
        // An explicit RGB survives; inherited/theme color becomes the supplied
        // fallback, while a newly added run retains the cell's inherited style.
        if (existed)
        {
            auto properties = Child(run, "rPr");
            if (properties.isNull())
            {
                properties = doc->createElement("a:rPr");
                run.insertBefore(properties, run.firstChild());
            }
            auto fill = Child(properties, "solidFill");
            if (Child(fill, "srgbClr").isNull())
            {
                for (const QString& type : {QString("solidFill"), QString("noFill"), QString("gradFill"), QString("pattFill"), QString("blipFill"), QString("grpFill")})
                    for (auto node : Children(properties, type)) properties.removeChild(node);
                fill = doc->createElement("a:solidFill");
                properties.insertBefore(fill, properties.firstChild());
                Add(*doc, fill, "a:srgbClr").setAttribute("val", operation.fallbackColor.toUpper());
            }
        }
        return true;
    }

    bool EditShape(const PresentationTemplateShapeEdit& operation,QString& error)
    {
        if(!operation.shapeId || operation.x < -1 || operation.x>100000000 || operation.width < -1 || operation.width==0 || operation.width>100000000)
            return Fail(error,QStringLiteral("无效形状编辑参数"));
        QDomDocument* doc;if(!Slide(operation.slide,doc,error))return false;
        auto tree=Child(Child(doc->documentElement(),"cSld"),"spTree");
        for(auto node=tree.firstChild();!node.isNull();node=node.nextSibling())
        {
            auto shape=node.toElement();QVector<QDomElement> ids;Descendants(shape,"cNvPr",ids);
            if(ids.size()!=1 || ids[0].attribute("id").toUInt()!=operation.shapeId)continue;
            if(operation.remove){tree.removeChild(node);return true;}
            auto transform=Child(shape,"xfrm");if(transform.isNull())transform=Child(Child(shape,"spPr"),"xfrm");
            auto offset=Child(transform,"off"),extent=Child(transform,"ext");
            if(offset.isNull()||extent.isNull())return Fail(error,QStringLiteral("形状缺少位置或尺寸"));
            if(operation.x>=0)offset.setAttribute("x",QString::number(operation.x));
            if(operation.width>=0)extent.setAttribute("cx",QString::number(operation.width));
            return true;
        }
        return !operation.required || Fail(error,QStringLiteral("找不到指定形状"));
    }

    bool FillTable(const PresentationTemplateTable& operation, QString& error)
    {
        QDomDocument* doc;
        if (!Slide(operation.slide, doc, error)) return false;
        QVector<QDomElement> tables;
        for (const auto& frame : Children(Child(Child(doc->documentElement(), "cSld"), "spTree"), "graphicFrame"))
        {
            const auto table = Child(Child(Child(frame, "graphic"), "graphicData"), "tbl");
            if (!table.isNull()) tables.append(table);
        }
        if (operation.table < 0 || operation.table >= tables.size())
            return Fail(error, QStringLiteral("找不到指定表格"));
        QDomElement table = tables[operation.table];
        auto rows = Children(table, "tr");
        const int columns = Children(Child(table, "tblGrid"), "gridCol").size();
        if (operation.firstRow < 0 || operation.firstRow >= rows.size() || operation.rows.size() > 10000)
            return Fail(error, QStringLiteral("表格模板行无效"));
        if(!operation.columnWidths.isEmpty())
        {
            if(operation.columnWidths.size()!=columns)return Fail(error,QStringLiteral("表格列宽数量不符"));
            qint64 total=0;for(qint64 width:operation.columnWidths){if(width<=0||width>100000000)return Fail(error,QStringLiteral("无效表格列宽"));total+=width;}
            const auto frame=table.parentNode().parentNode().parentNode().toElement();auto extent=Child(Child(frame,"xfrm"),"ext");
            if(total>100000000||extent.isNull())return Fail(error,QStringLiteral("表格宽度无效"));
            auto grid=Children(Child(table,"tblGrid"),"gridCol");for(int i=0;i<columns;++i)grid[i].setAttribute("w",QString::number(operation.columnWidths[i]));
            extent.setAttribute("cx",QString::number(total));
        }
        for (const auto& row : operation.rows)
            if (row.size() != columns) return Fail(error, QStringLiteral("表格数据列数与模板不符"));
        // Clone the original style row before changing any of its values.
        const QDomNode prototype = rows[operation.firstRow].cloneNode(true);
        for (int r = 0; r < operation.rows.size(); ++r)
        {
            const int index = operation.firstRow + r;
            if (index >= rows.size()) rows.append(table.appendChild(prototype.cloneNode(true)).toElement());
            auto cells = Children(rows[index], "tc");
            if (cells.size() != columns) return Fail(error, QStringLiteral("模板表格单元格结构异常"));
            for (int c = 0; c < columns; ++c)
            {
                QDomElement body = Child(cells[c], "txBody");
                QDomElement paragraph = Child(body, "p");
                if (body.isNull() || paragraph.isNull()) return Fail(error, QStringLiteral("表格缺少文字框"));
                QDomElement run = Child(paragraph, "r");
                if (run.isNull()) run = Add(*doc, paragraph, "a:r");
                QDomElement first = Child(run, "t");
                if (first.isNull()) first = Add(*doc, run, "a:t");
                QVector<QDomElement> textNodes;
                Descendants(body, "t", textNodes);
                for (auto text : textNodes)
                    if (text != first) text.parentNode().removeChild(text);
                Text(*doc, first, operation.rows[r][c]);
                if(operation.containPunctuation)
                    for(auto paragraph:Children(body,"p"))
                    {
                        auto properties=Child(paragraph,"pPr");
                        if(properties.isNull())
                        {properties=doc->createElement("a:pPr");paragraph.insertBefore(properties,paragraph.firstChild());}
                        properties.setAttribute("hangingPunct","0");
                    }
            }
        }
        if(operation.replaceRows)
        {
            while(rows.size()>operation.firstRow+operation.rows.size())table.removeChild(rows.takeLast());
            qint64 total=0;for(const auto& row:rows)total+=row.attribute("h").toLongLong();
            const auto frame=table.parentNode().parentNode().parentNode().toElement();
            auto extent=Child(Child(frame,"xfrm"),"ext");
            if(extent.isNull() || total<=0 || total>100000000)return Fail(error,QStringLiteral("表格尺寸无效或过大"));
            extent.setAttribute("cy",QString::number(total));
        }
        return true;
    }

    bool InsertImage(const PresentationTemplateImage& operation, QString& error)
    {
        if (operation.width <= 0 || operation.height <= 0 || operation.width > 100000000
                || operation.height > 100000000 || operation.x < -100000000 || operation.x > 100000000
                || operation.y < -100000000 || operation.y > 100000000 || operation.png.size() > 32 * 1024 * 1024
                || !operation.png.startsWith(QByteArray::fromHex("89504e470d0a1a0a"))
                || QImage::fromData(operation.png, "PNG").isNull())
            return Fail(error, QStringLiteral("无效 PNG 图像或位置"));
        QDomDocument* doc;
        if (!Slide(operation.slide, doc, error)) return false;
        QDomElement tree = Child(Child(doc->documentElement(), "cSld"), "spTree");
        QVector<QDomElement> identities;
        Descendants(tree, "cNvPr", identities);
        uint shapeId = 1;
        for (const auto& id : identities) shapeId = qMax(shapeId, id.attribute("id").toUInt());
        if (shapeId == 0xffffffffU) return Fail(error, QStringLiteral("形状编号耗尽"));
        ++shapeId;
        const QString relName = Relationships(slides[operation.slide]);
        QDomDocument rels;
        if (files.contains(relName)) { if (!ReadXml(relName, rels, error)) return false; }
        else rels.setContent(QStringLiteral("<Relationships xmlns=\"%1\"/>").arg(nsRel));
        QSet<QString> ids;
        for (const auto& rel : Children(rels.documentElement(), "Relationship")) ids.insert(rel.attribute("Id"));
        int index = 1;
        while (ids.contains(QStringLiteral("rId%1").arg(index))) ++index;
        const QString relationId = QStringLiteral("rId%1").arg(index);
        index = 1;
        QString imageName;
        do { imageName = QStringLiteral("ppt/media/native-report-%1.png").arg(index++); } while (files.contains(imageName));
        QDomElement rel = Add(rels, rels.documentElement(), "Relationship");
        rel.setAttribute("Id", relationId);
        rel.setAttribute("Type", nsR + "/image");
        rel.setAttribute("Target", "../media/" + imageName.section('/', -1));
        files[relName] = rels.toByteArray(-1);
        files[imageName] = operation.png;
        QDomDocument types;
        if (!ReadXml("[Content_Types].xml", types, error)) return false;
        bool havePng = false;
        for (const auto& item : Children(types.documentElement(), "Default"))
            if (item.attribute("Extension").toLower() == "png")
            {
                if (item.attribute("ContentType") != "image/png") return Fail(error, QStringLiteral("PNG 内容类型冲突"));
                havePng = true;
            }
        if (!havePng)
        {
            auto item = Add(types, types.documentElement(), "Default");
            item.setAttribute("Extension", "png"); item.setAttribute("ContentType", "image/png");
            files["[Content_Types].xml"] = types.toByteArray(-1);
        }
        // Prefix declarations are explicit on the edited slide, regardless of
        // which namespaces its original author placed on individual shapes.
        doc->documentElement().setAttribute("xmlns:a", nsA);
        doc->documentElement().setAttribute("xmlns:p", nsP);
        doc->documentElement().setAttribute("xmlns:r", nsR);
        auto picture = Add(*doc, tree, "p:pic");
        auto nv = Add(*doc, picture, "p:nvPicPr");
        auto identity = Add(*doc, nv, "p:cNvPr");
        identity.setAttribute("id", shapeId); identity.setAttribute("name", operation.name);
        auto properties = Add(*doc, nv, "p:cNvPicPr");
        Add(*doc, properties, "a:picLocks").setAttribute("noChangeAspect", "1");
        Add(*doc, nv, "p:nvPr");
        auto fill = Add(*doc, picture, "p:blipFill");
        Add(*doc, fill, "a:blip").setAttribute("r:embed", relationId);
        Add(*doc, Add(*doc, fill, "a:stretch"), "a:fillRect");
        auto shape = Add(*doc, picture, "p:spPr");
        auto transform = Add(*doc, shape, "a:xfrm");
        auto offset = Add(*doc, transform, "a:off");
        offset.setAttribute("x", QString::number(operation.x)); offset.setAttribute("y", QString::number(operation.y));
        auto extent = Add(*doc, transform, "a:ext");
        extent.setAttribute("cx", QString::number(operation.width)); extent.setAttribute("cy", QString::number(operation.height));
        auto geometry = Add(*doc, shape, "a:prstGeom"); geometry.setAttribute("prst", "rect"); Add(*doc, geometry, "a:avLst");
        return true;
    }

    bool Delete(const QVector<int>& indices, QString& error)
    {
        if (indices.isEmpty()) return true;
        QSet<int> unique;
        for (int index : indices)
        {
            if (index < 0 || index >= slides.size()) return Fail(error, QStringLiteral("删除页码越界"));
            unique.insert(index);
        }
        if (unique.size() == slides.size()) return Fail(error, QStringLiteral("不能删除全部幻灯片"));
        QDomDocument presentation;
        if (!ReadXml(presentationName, presentation, error)) return false;
        auto list = Child(presentation.documentElement(), "sldIdLst");
        auto entries = Children(list, "sldId");
        for (int index : unique) list.removeChild(entries[index]);
        files[presentationName] = presentation.toByteArray(-1);
        return true;
    }

    bool Continue(const QVector<PresentationTemplatePlan::Continuation>& operations,QString& error)
    {
        if(operations.isEmpty())return true;
        if(operations.size()>1000)return Fail(error,QStringLiteral("续页数量超过限制"));
        const int originalCount=slides.size();
        QVector<PresentationTemplateImage> images;
        QDomDocument presentation,rels,types;
        if(!ReadXml(presentationName,presentation,error) || !ReadXml(Relationships(presentationName),rels,error)
                || !ReadXml("[Content_Types].xml",types,error))return false;
        auto list=Child(presentation.documentElement(),"sldIdLst");
        QMap<QString,QString> targets;QSet<QString> ids;quint32 slideId=255;
        for(const auto& rel:Children(rels.documentElement(),"Relationship"))
        {ids.insert(rel.attribute("Id"));targets.insert(rel.attribute("Id"),Target(presentationName,rel.attribute("Target")));}
        QMap<QString,QDomElement> anchors;
        for(const auto& entry:Children(list,"sldId"))
        {anchors.insert(targets.value(entry.attribute("r:id")),entry);slideId=qMax(slideId,entry.attribute("id").toUInt());}
        for(const auto& operation:operations)
        {
            if(operation.sourceSlide<0 || operation.sourceSlide>=originalCount || operation.afterSlide<0 || operation.afterSlide>=originalCount)
                return Fail(error,QStringLiteral("续页原模板页码越界"));
            const QString source=slides[operation.sourceSlide],anchor=slides[operation.afterSlide];
            if(QFileInfo(source).path()!=QStringLiteral("ppt/slides"))return Fail(error,QStringLiteral("续页仅支持标准幻灯片部件目录"));
            if(!anchors.contains(anchor))return Fail(error,QStringLiteral("续页锚点已删除"));
            const QByteArray sourceRels=operation.copyEditedSource?files.value(Relationships(source)):originals.value(Relationships(source));
            if(!sourceRels.isEmpty())
            {
                QDomDocument relationships;if(!relationships.setContent(sourceRels,false))return Fail(error,QStringLiteral("续页关系无效"));
                for(const auto& rel:Children(relationships.documentElement(),"Relationship"))
                {
                    const QString type=rel.attribute("Type");
                    if(type!=nsR+"/slideLayout" && type!=nsR+"/image" && type!=nsR+"/tags" && type!=nsR+"/hyperlink")
                        return Fail(error,QStringLiteral("续页含尚不支持复制的关系：%1").arg(type));
                }
            }
            int number=1;QString name;
            do{name=QStringLiteral("ppt/slides/native-continuation-%1.xml").arg(number++);}while(files.contains(name));
            files[name]=operation.copyEditedSource?(documents.contains(source)?documents.value(source).toByteArray(-1):files.value(source)):originals.value(source);
            if(!sourceRels.isEmpty())files[Relationships(name)]=sourceRels;
            slides.append(name);
            PresentationTemplateReplacement replacement;replacement.slide=slides.size()-1;replacement.values=operation.values;
            if(!replacement.values.isEmpty() && !Replace(replacement,error))return false;
            for(auto table:operation.tables)
            {
                table.slide=slides.size()-1;
                if(!FillTable(table,error))return false;
            }
            for(auto cell:operation.cells){cell.slide=slides.size()-1;if(!ReplaceCell(cell,error))return false;}
            for(auto edit:operation.shapeEdits){edit.slide=slides.size()-1;if(!EditShape(edit,error))return false;}
            if(operation.replaceImages)
            {
                QDomDocument* doc;if(!Slide(slides.size()-1,doc,error))return false;
                auto tree=Child(Child(doc->documentElement(),"cSld"),"spTree");
                for(auto picture:Children(tree,"pic"))tree.removeChild(picture);
            }
            for(auto image:operation.images){image.slide=slides.size()-1;images.append(image);}
            number=1;QString id;
            do{id=QStringLiteral("rId%1").arg(number++);}while(ids.contains(id));ids.insert(id);
            auto rel=Add(rels,rels.documentElement(),"Relationship");
            rel.setAttribute("Id",id);rel.setAttribute("Type",nsR+"/slide");rel.setAttribute("Target",name.mid(4));
            if(slideId>=0x7fffffffU)return Fail(error,QStringLiteral("续页编号耗尽"));
            auto entry=presentation.createElement("p:sldId");entry.setAttribute("id",++slideId);entry.setAttribute("r:id",id);
            list.insertAfter(entry,anchors.value(anchor));anchors[anchor]=entry;
            auto content=Add(types,types.documentElement(),"Override");content.setAttribute("PartName","/"+name);
            content.setAttribute("ContentType","application/vnd.openxmlformats-officedocument.presentationml.slide+xml");
        }
        presentation.documentElement().setAttribute("xmlns:p",nsP);presentation.documentElement().setAttribute("xmlns:r",nsR);
        files[presentationName]=presentation.toByteArray(-1);
        files[Relationships(presentationName)]=rels.toByteArray(-1);files["[Content_Types].xml"]=types.toByteArray(-1);
        // Register image content types after saving the new slide overrides.
        // Otherwise this local types document would overwrite the PNG default.
        for(const auto& image:images)if(!InsertImage(image,error))return false;
        return true;
    }

    bool Save(const QString& path, QString& error)
    {
        for (auto it = documents.constBegin(); it != documents.constEnd(); ++it) files[it.key()] = it.value().toByteArray(-1);
        QByteArray bytes;
        QBuffer buffer(&bytes);
        if (!buffer.open(QIODevice::WriteOnly)) return Fail(error, QStringLiteral("无法创建输出缓冲区"));
        {
            QZipWriter zip(&buffer);
            for (auto it = files.constBegin(); it != files.constEnd(); ++it) zip.addFile(it.key(), it.value());
            zip.close();
            if (zip.status() != QZipWriter::NoError) return Fail(error, QStringLiteral("无法写入 PPTX 包"));
        }
        QSaveFile output(path);
        if (!output.open(QIODevice::WriteOnly) || output.write(bytes) != bytes.size() || !output.commit())
            return Fail(error, QStringLiteral("无法保存 PPTX 文件"));
        return true;
    }
};
}

bool NativePresentationTemplate::Write(const QString& templatePath, const QString& outputPath,
                                       const PresentationTemplatePlan& plan, QString& error)
{
    error.clear();
    const QFileInfo source(templatePath), output(outputPath);
    if (source.absoluteFilePath() == output.absoluteFilePath()
            || (!source.canonicalFilePath().isEmpty() && source.canonicalFilePath() == output.canonicalFilePath()))
        return Fail(error, QStringLiteral("输出不能覆盖原模板"));
    Package package;
    if (!package.Load(templatePath, error)) return false;
    for (const auto& operation : plan.replacements) if (!package.Replace(operation, error)) return false;
    for (const auto& operation : plan.tables) if (!package.FillTable(operation, error)) return false;
    for (const auto& operation : plan.cells) if (!package.ReplaceCell(operation, error)) return false;
    for (const auto& operation : plan.rowHeights) if (!package.SetRowHeight(operation, error)) return false;
    for (const auto& operation : plan.shapeWidths) if (!package.SetShapeWidth(operation, error)) return false;
    for (const auto& operation : plan.shapeEdits) if (!package.EditShape(operation, error)) return false;
    for (const auto& operation : plan.images) if (!package.InsertImage(operation, error)) return false;
    return package.Delete(plan.deletedSlides, error) && package.Continue(plan.continuations,error) && package.Save(outputPath, error);
}
