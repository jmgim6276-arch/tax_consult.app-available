#include "nativepresentationwriter.h"

#include <QDataStream>
#include <QFileInfo>
#include <QFont>
#include <QLocale>
#include <QRegularExpression>
#include <QSaveFile>
#include <QTextDocument>
#include <QTextLayout>
#include <QtMath>

namespace
{
const QString nsA = QStringLiteral("http://schemas.openxmlformats.org/drawingml/2006/main");
const QString nsP = QStringLiteral("http://schemas.openxmlformats.org/presentationml/2006/main");
const QString nsR = QStringLiteral("http://schemas.openxmlformats.org/officeDocument/2006/relationships");
const QString relHeader = QStringLiteral("<?xml version=\"1.0\" encoding=\"UTF-8\"?><Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">");
const QString color = QStringLiteral("1A73E8");
const QString font = QStringLiteral("Microsoft YaHei");
QString X(const QString& value) { return value.toHtmlEscaped(); }
QString Plain(const QString& value) { QTextDocument d; d.setHtml(value); return d.toPlainText().trimmed(); }
QString Relationship(const QString& id, const QString& type, const QString& target)
{
    return QStringLiteral("<Relationship Id=\"%1\" Type=\"%2/%3\" Target=\"%4\"/>").arg(id, nsR, type, X(target));
}
QString Rel(const QString& xml) { return relHeader + xml + QStringLiteral("</Relationships>"); }

quint32 Crc32(const QByteArray& data)
{
    quint32 crc = 0xffffffffU;
    for (unsigned char c : data)
    {
        crc ^= c;
        for (int bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
    return ~crc;
}

// Small, uncompressed ZIP packages need no runtime, Office installation or shell.
QByteArray Zip(const QMap<QString, QByteArray>& files)
{
    QByteArray out, central;
    QDataStream body(&out, QIODevice::WriteOnly), index(&central, QIODevice::WriteOnly);
    body.setByteOrder(QDataStream::LittleEndian);
    index.setByteOrder(QDataStream::LittleEndian);
    for (auto it = files.constBegin(); it != files.constEnd(); ++it)
    {
        const QByteArray name = it.key().toUtf8();
        const QByteArray data = it.value();
        const quint32 offset = out.size(), crc = Crc32(data), size = data.size();
        body << quint32(0x04034b50) << quint16(20) << quint16(0x800) << quint16(0)
             << quint16(0) << quint16(33) << crc << size << size << quint16(name.size()) << quint16(0);
        body.writeRawData(name.constData(), name.size());
        body.writeRawData(data.constData(), data.size());
        index << quint32(0x02014b50) << quint16(20) << quint16(20) << quint16(0x800) << quint16(0)
              << quint16(0) << quint16(33) << crc << size << size << quint16(name.size())
              << quint16(0) << quint16(0) << quint16(0) << quint16(0) << quint32(0) << offset;
        index.writeRawData(name.constData(), name.size());
    }
    const quint32 centralOffset = out.size();
    body.writeRawData(central.constData(), central.size());
    body << quint32(0x06054b50) << quint16(0) << quint16(0) << quint16(files.size())
         << quint16(files.size()) << quint32(central.size()) << centralOffset << quint16(0);
    return out;
}

QString Types(const QString& extra)
{
    return QStringLiteral("<?xml version=\"1.0\" encoding=\"UTF-8\"?><Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\">"
        "<Default Extension=\"rels\" ContentType=\"application/vnd.openxmlformats-package.relationships+xml\"/>"
        "<Default Extension=\"xml\" ContentType=\"application/xml\"/>"
        "<Default Extension=\"xlsx\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet\"/>") + extra + QStringLiteral("</Types>");
}
QString Override(const QString& path, const QString& type)
{
    return QStringLiteral("<Override PartName=\"/%1\" ContentType=\"application/vnd.openxmlformats-officedocument.%2\"/>").arg(path, type);
}
QString Group()
{
    return QStringLiteral("<p:nvGrpSpPr><p:cNvPr id=\"1\" name=\"\"/><p:cNvGrpSpPr/><p:nvPr/></p:nvGrpSpPr>"
        "<p:grpSpPr><a:xfrm><a:off x=\"0\" y=\"0\"/><a:ext cx=\"0\" cy=\"0\"/>"
        "<a:chOff x=\"0\" y=\"0\"/><a:chExt cx=\"0\" cy=\"0\"/></a:xfrm></p:grpSpPr>");
}
QString Position(int x, int y, int w, int h, bool graphic = false)
{
    return QStringLiteral("<%1:xfrm><a:off x=\"%2\" y=\"%3\"/><a:ext cx=\"%4\" cy=\"%5\"/></%1:xfrm>")
        .arg(graphic ? QStringLiteral("p") : QStringLiteral("a")).arg(x * 9525).arg(y * 9525).arg(w * 9525).arg(h * 9525);
}
QString Paragraph(const QString& text, int size = 1900, const QString& ink = QStringLiteral("333333"), bool bold = false)
{
    QString result;
    for (const QString& line : text.split(QLatin1Char('\n')))
        result += QStringLiteral("<a:p><a:pPr/><a:r><a:rPr lang=\"zh-CN\" sz=\"%1\" b=\"%2\">"
        "<a:solidFill><a:srgbClr val=\"%3\"/></a:solidFill><a:latin typeface=\"%4\"/><a:ea typeface=\"%4\"/>"
        "</a:rPr><a:t xml:space=\"preserve\">%5</a:t></a:r><a:endParaRPr lang=\"zh-CN\" sz=\"%1\"/></a:p>")
        .arg(size).arg(bold ? 1 : 0).arg(ink, font, X(line));
    return result;
}
QString Text(int id, const QString& text, int x, int y, int w, int h, int size = 1900,
             const QString& ink = QStringLiteral("333333"), bool bold = false, const QString& fill = QString())
{
    const QString background = fill.isEmpty() ? QStringLiteral("<a:noFill/>")
        : QStringLiteral("<a:solidFill><a:srgbClr val=\"%1\"/></a:solidFill>").arg(fill);
    return QStringLiteral("<p:sp><p:nvSpPr><p:cNvPr id=\"%1\" name=\"Text %1\"/><p:cNvSpPr txBox=\"1\"/><p:nvPr/></p:nvSpPr>"
        "<p:spPr>%2<a:prstGeom prst=\"rect\"><a:avLst/></a:prstGeom>%3<a:ln><a:noFill/></a:ln></p:spPr>"
        "<p:txBody><a:bodyPr wrap=\"square\" lIns=\"152400\" rIns=\"152400\" tIns=\"76200\" bIns=\"76200\"><a:noAutofit/></a:bodyPr>"
        "<a:lstStyle/>%4</p:txBody></p:sp>").arg(id).arg(Position(x, y, w, h), background, Paragraph(text, size, ink, bold));
}

QString Table(const QVector<QStringList>& rows)
{
    if (rows.isEmpty()) return QString();
    const int columns = rows.front().size(), width = 1152, height = 440;
    QString grid, body;
    for (int c = 0; c < columns; ++c)
        grid += QStringLiteral("<a:gridCol w=\"%1\"/>").arg(width * 9525 / columns);
    for (int r = 0; r < rows.size(); ++r)
    {
        body += QStringLiteral("<a:tr h=\"%1\">").arg(height * 9525 / rows.size());
        for (int c = 0; c < columns; ++c)
        {
            const QString background = r == 0 ? QStringLiteral("F8F9FA") : QStringLiteral("FFFFFF");
            body += QStringLiteral("<a:tc><a:txBody><a:bodyPr/><a:lstStyle/>%1</a:txBody>"
                "<a:tcPr marL=\"91440\" marR=\"91440\" marT=\"91440\" marB=\"91440\">"
                "<a:lnL w=\"6350\"><a:solidFill><a:srgbClr val=\"DCE4ED\"/></a:solidFill><a:prstDash val=\"solid\"/></a:lnL>"
                "<a:lnR w=\"6350\"><a:solidFill><a:srgbClr val=\"DCE4ED\"/></a:solidFill><a:prstDash val=\"solid\"/></a:lnR>"
                "<a:lnT w=\"6350\"><a:solidFill><a:srgbClr val=\"DCE4ED\"/></a:solidFill><a:prstDash val=\"solid\"/></a:lnT>"
                "<a:lnB w=\"6350\"><a:solidFill><a:srgbClr val=\"DCE4ED\"/></a:solidFill><a:prstDash val=\"solid\"/></a:lnB>"
                "<a:solidFill><a:srgbClr val=\"%2\"/></a:solidFill></a:tcPr></a:tc>")
                .arg(Paragraph(rows[r].value(c), 1350, r == 0 ? color : QStringLiteral("333333"), r == 0), background);
        }
        body += QStringLiteral("</a:tr>");
    }
    return QStringLiteral("<p:graphicFrame><p:nvGraphicFramePr><p:cNvPr id=\"4\" name=\"Editable table\"/>"
        "<p:cNvGraphicFramePr/><p:nvPr/></p:nvGraphicFramePr>%1<a:graphic><a:graphicData uri=\"%2/table\">"
        "<a:tbl><a:tblPr firstRow=\"1\"/><a:tblGrid>%3</a:tblGrid>%4</a:tbl>"
        "</a:graphicData></a:graphic></p:graphicFrame>").arg(Position(64, 174, width, height, true), QStringLiteral("http://schemas.openxmlformats.org/drawingml/2006"), grid, body);
}

QByteArray Workbook(const PresentationChart& chart)
{
    QMap<QString, QByteArray> files;
    files[QStringLiteral("[Content_Types].xml")] = Types(
        Override(QStringLiteral("xl/workbook.xml"), QStringLiteral("spreadsheetml.sheet.main+xml")) +
        Override(QStringLiteral("xl/worksheets/sheet1.xml"), QStringLiteral("spreadsheetml.worksheet+xml"))).toUtf8();
    files[QStringLiteral("_rels/.rels")] = Rel(Relationship(QStringLiteral("rId1"), QStringLiteral("officeDocument"), QStringLiteral("xl/workbook.xml"))).toUtf8();
    files[QStringLiteral("xl/workbook.xml")] = QStringLiteral("<workbook xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\" xmlns:r=\"%1\">"
        "<sheets><sheet name=\"Data\" sheetId=\"1\" r:id=\"rId1\"/></sheets></workbook>").arg(nsR).toUtf8();
    files[QStringLiteral("xl/_rels/workbook.xml.rels")] = Rel(Relationship(QStringLiteral("rId1"), QStringLiteral("worksheet"), QStringLiteral("worksheets/sheet1.xml"))).toUtf8();
    QString data;
    for (int r = 0; r <= chart.rows.size(); ++r)
    {
        data += QStringLiteral("<row r=\"%1\">").arg(r + 1);
        const QString name = r == 0 ? QStringLiteral("项目") : chart.rows[r - 1].label;
        data += QStringLiteral("<c r=\"A%1\" t=\"inlineStr\"><is><t>%2</t></is></c>").arg(r + 1).arg(X(name));
        for (int c = 0; c < 2; ++c)
        {
            const QString reference = QString(QChar('B' + c)) + QString::number(r + 1);
            if (r == 0)
                data += QStringLiteral("<c r=\"%1\" t=\"inlineStr\"><is><t>%2</t></is></c>")
                    .arg(reference, X(c == 0 ? chart.previousLabel : chart.currentLabel));
            else
                data += QStringLiteral("<c r=\"%1\"><v>%2</v></c>").arg(reference,
                    QString::number(c == 0 ? chart.rows[r - 1].previousValue : chart.rows[r - 1].currentValue, 'g', 15));
        }
        data += QStringLiteral("</row>");
    }
    files[QStringLiteral("xl/worksheets/sheet1.xml")] = QStringLiteral("<worksheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\"><sheetData>%1</sheetData></worksheet>").arg(data).toUtf8();
    return Zip(files);
}

QString ChartXml(const PresentationChart& chart)
{
    QString series;
    for (int s = 0; s < 2; ++s)
    {
        QString categories, values;
        for (int r = 0; r < chart.rows.size(); ++r)
        {
            categories += QStringLiteral("<c:pt idx=\"%1\"><c:v>%2</c:v></c:pt>").arg(r).arg(X(chart.rows[r].label));
            values += QStringLiteral("<c:pt idx=\"%1\"><c:v>%2</c:v></c:pt>").arg(r)
                .arg(QString::number(s == 0 ? chart.rows[r].previousValue : chart.rows[r].currentValue, 'g', 15));
        }
        const QString column = s == 0 ? QStringLiteral("B") : QStringLiteral("C");
        const QString label = s == 0 ? chart.previousLabel : chart.currentLabel;
        series += QStringLiteral("<c:ser><c:idx val=\"%1\"/><c:order val=\"%1\"/>"
            "<c:tx><c:strRef><c:f>Data!$%2$1</c:f><c:strCache><c:ptCount val=\"1\"/><c:pt idx=\"0\"><c:v>%3</c:v></c:pt></c:strCache></c:strRef></c:tx>"
            "<c:spPr><a:solidFill><a:srgbClr val=\"%4\"/></a:solidFill><a:ln><a:noFill/></a:ln></c:spPr>"
            "<c:cat><c:strRef><c:f>Data!$A$2:$A$%5</c:f><c:strCache><c:ptCount val=\"%6\"/>%7</c:strCache></c:strRef></c:cat>"
            "<c:val><c:numRef><c:f>Data!$%2$2:$%2$%5</c:f><c:numCache><c:formatCode>0.00</c:formatCode><c:ptCount val=\"%6\"/>%8</c:numCache></c:numRef></c:val></c:ser>")
            .arg(s).arg(column, X(label), s == 0 ? QStringLiteral("9BBBD4") : QStringLiteral("2674BD")).arg(chart.rows.size() + 1).arg(chart.rows.size()).arg(categories, values);
    }
    return QStringLiteral("<c:chartSpace xmlns:c=\"http://schemas.openxmlformats.org/drawingml/2006/chart\" xmlns:a=\"%1\" xmlns:r=\"%2\">"
        "<c:lang val=\"zh-CN\"/><c:chart><c:autoTitleDeleted val=\"1\"/><c:plotArea><c:layout/>"
        "<c:barChart><c:barDir val=\"bar\"/><c:grouping val=\"clustered\"/><c:varyColors val=\"0\"/>%3"
        "<c:gapWidth val=\"60\"/><c:overlap val=\"0\"/><c:axId val=\"1\"/><c:axId val=\"2\"/></c:barChart>"
        "<c:catAx><c:axId val=\"1\"/><c:scaling><c:orientation val=\"maxMin\"/></c:scaling><c:delete val=\"0\"/><c:axPos val=\"l\"/>"
        "<c:majorTickMark val=\"none\"/><c:minorTickMark val=\"none\"/><c:tickLblPos val=\"nextTo\"/><c:crossAx val=\"2\"/><c:crosses val=\"autoZero\"/><c:auto val=\"1\"/><c:lblAlgn val=\"ctr\"/><c:lblOffset val=\"100\"/></c:catAx>"
        "<c:valAx><c:axId val=\"2\"/><c:scaling><c:orientation val=\"minMax\"/></c:scaling><c:delete val=\"0\"/><c:axPos val=\"b\"/>"
        "<c:majorGridlines/><c:numFmt formatCode=\"#,##0.00\" sourceLinked=\"0\"/><c:majorTickMark val=\"none\"/><c:minorTickMark val=\"none\"/>"
        "<c:tickLblPos val=\"nextTo\"/><c:crossAx val=\"1\"/><c:crosses val=\"autoZero\"/><c:crossBetween val=\"between\"/></c:valAx>"
        "</c:plotArea><c:legend><c:legendPos val=\"b\"/><c:layout/><c:overlay val=\"0\"/></c:legend><c:plotVisOnly val=\"1\"/><c:dispBlanksAs val=\"gap\"/></c:chart>"
        "<c:txPr><a:bodyPr/><a:lstStyle/><a:p><a:pPr><a:defRPr sz=\"1200\"><a:latin typeface=\"%4\"/><a:ea typeface=\"%4\"/></a:defRPr></a:pPr><a:endParaRPr lang=\"zh-CN\"/></a:p></c:txPr>"
        "<c:externalData r:id=\"rId1\"><c:autoUpdate val=\"0\"/></c:externalData></c:chartSpace>").arg(nsA, nsR, series, font);
}

struct Slide { QString title; QString body; QString chart; };
QVector<QString> SplitText(const QString& text)
{
    QFont f(font); f.setPixelSize(26);
    QTextLayout layout(text, f);
    QTextOption options; options.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere); layout.setTextOption(options);
    layout.beginLayout();
    QVector<QString> pages;
    int start = 0, lines = 0;
    while (true)
    {
        QTextLine line = layout.createLine();
        if (!line.isValid()) break;
        line.setLineWidth(1090);
        if (++lines == 10)
        {
            const int end = line.textStart() + line.textLength();
            pages.append(text.mid(start, end - start)); start = end; lines = 0;
        }
    }
    layout.endLayout();
    if (start < text.size()) pages.append(text.mid(start));
    return pages;
}

bool SlidesFromHtml(const QString& html, const QMap<QString, PresentationChart>& charts, QVector<Slide>& slides, QString& error)
{
    const auto bodyTag = QRegularExpression(QStringLiteral("<body\\b[^>]*>")).match(html);
    if (!bodyTag.hasMatch()) { error = QStringLiteral("报告正文缺失，无法生成 PPTX"); return false; }
    QString body = html.mid(bodyTag.capturedEnd());
    QRegularExpression tokens(QStringLiteral("<table\\b[\\s\\S]*?</table>|<img\\b[^>]*>|<h([1-4])\\b[^>]*>([\\s\\S]*?)</h[1-4]>|<p\\b[^>]*>([\\s\\S]*?)</p>|<div(?: class=\"(?:score|period|panel)\")?>([^<]*(?:<strong>[\\s\\S]*?</strong>[^<]*)?)</div>"));
    auto it = tokens.globalMatch(body);
    QString title = Plain(QRegularExpression(QStringLiteral("<title>(.*?)</title>")).match(html).captured(1));
    QString pending;
    auto flush = [&]() {
        if (pending.isEmpty()) return;
        for (const QString& part : SplitText(pending)) slides.append(Slide{title, Text(4, part, 64, 168, 1152, 445), QString()});
        pending.clear();
    };
    while (it.hasNext())
    {
        auto match = it.next(); const QString token = match.captured(0);
        if (token.startsWith(QStringLiteral("<h")))
        {
            const int level = match.captured(1).toInt();
            const QString heading = Plain(match.captured(2));
            if (heading.startsWith(QStringLiteral("税务风险等级：")))
            {
                pending += (pending.isEmpty() ? QString() : QStringLiteral("\n\n")) + heading;
                continue;
            }
            if (level <= 2)
            {
                flush(); title = heading;
                if (level == 1 && !slides.isEmpty())
                    slides.append(Slide{title, QString(), QString()});
            }
            else
                pending += (pending.isEmpty() ? QString() : QStringLiteral("\n\n")) + heading + QStringLiteral("\n");
        }
        else if (token.startsWith(QStringLiteral("<table")))
        {
            flush(); QVector<QStringList> rows;
            auto rowIt = QRegularExpression(QStringLiteral("<tr\\b[^>]*>([\\s\\S]*?)</tr>")).globalMatch(token);
            while (rowIt.hasNext())
            {
                QStringList row; auto cells = QRegularExpression(QStringLiteral("<t[hd]\\b[^>]*>([\\s\\S]*?)</t[hd]>")).globalMatch(rowIt.next().captured(1));
                while (cells.hasNext()) row.append(Plain(cells.next().captured(1)));
                if (!row.isEmpty()) rows.append(row);
            }
            const QString caption = Plain(QRegularExpression(QStringLiteral("<caption>([\\s\\S]*?)</caption>")).match(token).captured(1));
            for (int start = 1; start < rows.size(); start += 7)
            {
                QVector<QStringList> chunk; chunk.append(rows.front());
                for (int r = start; r < qMin(start + 7, rows.size()); ++r) chunk.append(rows[r]);
                slides.append(Slide{caption.isEmpty() ? title : title + QStringLiteral("\n") + caption, Table(chunk), QString()});
            }
        }
        else if (token.startsWith(QStringLiteral("<img")))
        {
            flush(); const QString key = QRegularExpression(QStringLiteral("src=\"([^\"]+)\"")).match(token).captured(1);
            if (!charts.contains(key)) { error = QStringLiteral("PPTX 图表缺少数据：%1").arg(key); return false; }
            slides.append(Slide{charts[key].title, QString(), key});
        }
        else
        {
            const QString text = Plain(token); if (!text.isEmpty()) pending += (pending.isEmpty() ? QString() : QStringLiteral("\n\n")) + text;
        }
    }
    flush();
    return !slides.isEmpty();
}

QString Theme()
{
    QString colors = QStringLiteral("<a:dk1><a:srgbClr val=\"333333\"/></a:dk1><a:lt1><a:srgbClr val=\"FFFFFF\"/></a:lt1><a:dk2><a:srgbClr val=\"2C3E50\"/></a:dk2><a:lt2><a:srgbClr val=\"F8F9FA\"/></a:lt2>");
    const QStringList accents{color, QStringLiteral("9BBBD4"), QStringLiteral("28A745"), QStringLiteral("DC3545"), QStringLiteral("E1951C"), QStringLiteral("6A5ACD")};
    for (int i = 0; i < accents.size(); ++i) colors += QStringLiteral("<a:accent%1><a:srgbClr val=\"%2\"/></a:accent%1>").arg(i + 1).arg(accents[i]);
    colors += QStringLiteral("<a:hlink><a:srgbClr val=\"1A73E8\"/></a:hlink><a:folHlink><a:srgbClr val=\"6A5ACD\"/></a:folHlink>");
    const QString fonts = QStringLiteral("<a:latin typeface=\"%1\"/><a:ea typeface=\"%1\"/><a:cs typeface=\"%1\"/>").arg(font);
    const QString fill = QStringLiteral("<a:solidFill><a:schemeClr val=\"phClr\"/></a:solidFill>");
    const QString line = QStringLiteral("<a:ln w=\"9525\">%1<a:prstDash val=\"solid\"/></a:ln>").arg(fill);
    return QStringLiteral("<a:theme xmlns:a=\"%1\" name=\"Financial reports\"><a:themeElements><a:clrScheme name=\"Report\">%2</a:clrScheme>"
        "<a:fontScheme name=\"Report\"><a:majorFont>%3</a:majorFont><a:minorFont>%3</a:minorFont></a:fontScheme>"
        "<a:fmtScheme name=\"Report\"><a:fillStyleLst>%4%4%4</a:fillStyleLst><a:lnStyleLst>%5%5%5</a:lnStyleLst>"
        "<a:effectStyleLst><a:effectStyle><a:effectLst/></a:effectStyle><a:effectStyle><a:effectLst/></a:effectStyle><a:effectStyle><a:effectLst/></a:effectStyle></a:effectStyleLst>"
        "<a:bgFillStyleLst>%4%4%4</a:bgFillStyleLst></a:fmtScheme></a:themeElements></a:theme>").arg(nsA, colors, fonts, fill, line);
}
}

bool NativePresentationWriter::Write(const QString& path, const QString& html,
                                    const QMap<QString, PresentationChart>& charts, QString& error)
{
    QVector<Slide> slides;
    if (!SlidesFromHtml(html, charts, slides, error)) return false;
    QMap<QString, QByteArray> files;
    QString types = Override(QStringLiteral("ppt/presentation.xml"), QStringLiteral("presentationml.presentation.main+xml"))
        + Override(QStringLiteral("ppt/slideMasters/slideMaster1.xml"), QStringLiteral("presentationml.slideMaster+xml"))
        + Override(QStringLiteral("ppt/slideLayouts/slideLayout1.xml"), QStringLiteral("presentationml.slideLayout+xml"))
        + Override(QStringLiteral("ppt/theme/theme1.xml"), QStringLiteral("theme+xml"));
    files[QStringLiteral("_rels/.rels")] = Rel(Relationship(QStringLiteral("rId1"), QStringLiteral("officeDocument"), QStringLiteral("ppt/presentation.xml"))).toUtf8();
    const QString namespaces = QStringLiteral("xmlns:p=\"%1\" xmlns:a=\"%2\" xmlns:r=\"%3\"").arg(nsP, nsA, nsR);
    const QString mapping = QStringLiteral("<p:clrMap bg1=\"lt1\" tx1=\"dk1\" bg2=\"lt2\" tx2=\"dk2\" accent1=\"accent1\" accent2=\"accent2\" accent3=\"accent3\" accent4=\"accent4\" accent5=\"accent5\" accent6=\"accent6\" hlink=\"hlink\" folHlink=\"folHlink\"/>");
    files[QStringLiteral("ppt/slideMasters/slideMaster1.xml")] = QStringLiteral("<p:sldMaster %1><p:cSld><p:spTree>%2</p:spTree></p:cSld>%3<p:sldLayoutIdLst><p:sldLayoutId id=\"2147483649\" r:id=\"rId1\"/></p:sldLayoutIdLst><p:txStyles><p:titleStyle/><p:bodyStyle/><p:otherStyle/></p:txStyles></p:sldMaster>").arg(namespaces, Group(), mapping).toUtf8();
    files[QStringLiteral("ppt/slideMasters/_rels/slideMaster1.xml.rels")] = Rel(Relationship(QStringLiteral("rId1"), QStringLiteral("slideLayout"), QStringLiteral("../slideLayouts/slideLayout1.xml")) + Relationship(QStringLiteral("rId2"), QStringLiteral("theme"), QStringLiteral("../theme/theme1.xml"))).toUtf8();
    files[QStringLiteral("ppt/slideLayouts/slideLayout1.xml")] = QStringLiteral("<p:sldLayout %1 type=\"blank\" preserve=\"1\"><p:cSld name=\"Report\"><p:spTree>%2</p:spTree></p:cSld><p:clrMapOvr><a:masterClrMapping/></p:clrMapOvr></p:sldLayout>").arg(namespaces, Group()).toUtf8();
    files[QStringLiteral("ppt/slideLayouts/_rels/slideLayout1.xml.rels")] = Rel(Relationship(QStringLiteral("rId1"), QStringLiteral("slideMaster"), QStringLiteral("../slideMasters/slideMaster1.xml"))).toUtf8();
    files[QStringLiteral("ppt/theme/theme1.xml")] = Theme().toUtf8();
    QString ids, relationships = Relationship(QStringLiteral("rId1"), QStringLiteral("slideMaster"), QStringLiteral("slideMasters/slideMaster1.xml"));
    const bool tax = html.contains(QStringLiteral("<title>税务风险评估报告</title>"));
    for (int i = 0; i < slides.size(); ++i)
    {
        const QString name = QStringLiteral("slide%1.xml").arg(i + 1);
        QString slideRels = Relationship(QStringLiteral("rId1"), QStringLiteral("slideLayout"), QStringLiteral("../slideLayouts/slideLayout1.xml"));
        QString body = slides[i].body;
        if (!slides[i].chart.isEmpty())
        {
            const PresentationChart& chart = charts[slides[i].chart];
            const QString chartFile = QStringLiteral("chart%1.xml").arg(i + 1), workbook = QStringLiteral("data%1.xlsx").arg(i + 1);
            files[QStringLiteral("ppt/charts/") + chartFile] = ChartXml(chart).toUtf8();
            files[QStringLiteral("ppt/charts/_rels/") + chartFile + QStringLiteral(".rels")] = Rel(Relationship(QStringLiteral("rId1"), QStringLiteral("package"), QStringLiteral("../embeddings/") + workbook)).toUtf8();
            files[QStringLiteral("ppt/embeddings/") + workbook] = Workbook(chart);
            types += Override(QStringLiteral("ppt/charts/") + chartFile, QStringLiteral("drawingml.chart+xml"));
            slideRels += Relationship(QStringLiteral("rId2"), QStringLiteral("chart"), QStringLiteral("../charts/") + chartFile);
            body = QStringLiteral("<p:graphicFrame><p:nvGraphicFramePr><p:cNvPr id=\"4\" name=\"Editable chart\"/><p:cNvGraphicFramePr/><p:nvPr/></p:nvGraphicFramePr>%1<a:graphic><a:graphicData uri=\"http://schemas.openxmlformats.org/drawingml/2006/chart\"><c:chart xmlns:c=\"http://schemas.openxmlformats.org/drawingml/2006/chart\" r:id=\"rId2\"/></a:graphicData></a:graphic></p:graphicFrame>").arg(Position(64, 150, 1152, 478, true));
        }
        const QString titleInk = tax ? QStringLiteral("FFFFFF") : color;
        const QString titleFill = tax ? QStringLiteral("007BFF") : QStringLiteral("FFFFFF");
        const QString slideXml = QStringLiteral("<p:sld %1><p:cSld><p:bg><p:bgPr><a:solidFill><a:srgbClr val=\"FFFFFF\"/></a:solidFill><a:effectLst/></p:bgPr></p:bg><p:spTree>%2%3%4%5</p:spTree></p:cSld><p:clrMapOvr><a:masterClrMapping/></p:clrMapOvr></p:sld>")
            .arg(namespaces, Group(), Text(2, slides[i].title, 48, 36, 1184, 100, 2700, titleInk, true, titleFill), body,
                Text(3, QStringLiteral("%1 / %2").arg(i + 1).arg(slides.size()), 1120, 655, 110, 30, 1100, QStringLiteral("666666")));
        files[QStringLiteral("ppt/slides/") + name] = slideXml.toUtf8();
        files[QStringLiteral("ppt/slides/_rels/") + name + QStringLiteral(".rels")] = Rel(slideRels).toUtf8();
        types += Override(QStringLiteral("ppt/slides/") + name, QStringLiteral("presentationml.slide+xml"));
        const QString id = QStringLiteral("rId%1").arg(i + 2);
        ids += QStringLiteral("<p:sldId id=\"%1\" r:id=\"%2\"/>").arg(256 + i).arg(id);
        relationships += Relationship(id, QStringLiteral("slide"), QStringLiteral("slides/") + name);
    }
    files[QStringLiteral("ppt/presentation.xml")] = QStringLiteral("<p:presentation %1><p:sldMasterIdLst><p:sldMasterId id=\"2147483648\" r:id=\"rId1\"/></p:sldMasterIdLst><p:sldIdLst>%2</p:sldIdLst><p:sldSz cx=\"12192000\" cy=\"6858000\" type=\"screen16x9\"/><p:notesSz cx=\"6858000\" cy=\"9144000\"/></p:presentation>").arg(namespaces, ids).toUtf8();
    files[QStringLiteral("ppt/_rels/presentation.xml.rels")] = Rel(relationships).toUtf8();
    files[QStringLiteral("[Content_Types].xml")] = Types(types).toUtf8();
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) { error = QStringLiteral("无法写入 PPTX：%1").arg(file.errorString()); return false; }
    const QByteArray data = Zip(files);
    if (file.write(data) != data.size() || !file.commit()) { error = QStringLiteral("无法保存 PPTX：%1").arg(file.errorString()); return false; }
    return true;
}
