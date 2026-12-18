#if defined(_WIN32) && (!defined(_WIN32_WINNT) || _WIN32_WINNT < 0x0600)
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#include "wordpackagestaging.h"
#include "reportwordwriter.h"
#include "reportappendixlayout.h"
#include <QBuffer>
#include <QSize>
#include <QtEndian>
#include <QJsonArray>
#include <QJsonDocument>
#include <QMap>
#include <QRegularExpression>
#include <QSet>
#include "reportwordarchive.h"
#include "wordbinaryimages.h"
#include <QDir>
#include <QFileInfo>
#include <QSaveFile>
#include <QTemporaryFile>
#include <QtMath>

namespace {
namespace D=WordExportDiagnostics;
using WordPackageStaging::Scratch;
using WordPackageStaging::RetryBudget;
// The trusted renderer supplies PNGs. Validate the chunk envelope and all CRCs
// without materialising an additional width * height * 4 byte image per chart.
QSize pngSize(const QByteArray& png)
{
    if (!png.startsWith(QByteArray::fromHex("89504e470d0a1a0a")))
        return {};
    const auto* bytes = reinterpret_cast<const uchar*>(png.constData());
    QSize size;
    bool sawData = false, sawPalette = false, finishedData = false;
    int color = -1;
    for (int pos = 8; png.size() - pos >= 12;) {
        const quint32 length = qFromBigEndian<quint32>(bytes + pos);
        if (length > quint32(png.size() - pos - 12)) return {};
        const auto* type = bytes + pos + 4;
        const auto* data = type + 4;
        const auto tag = QByteArray::fromRawData(reinterpret_cast<const char*>(type), 4);
        if (crc32(0, type, length + 4) != qFromBigEndian<quint32>(data + length)) return {};
        if (pos == 8) {
            if (tag != "IHDR" || length != 13) return {};
            const quint32 width = qFromBigEndian<quint32>(data);
            const quint32 height = qFromBigEndian<quint32>(data + 4);
            if (!width || !height || quint64(width) * height > 24000000) return {};
            const int depth = data[8]; color = data[9];
            const bool sample = depth == 8 || depth == 16;
            const bool shallow = depth == 1 || depth == 2 || depth == 4;
            const bool valid = color == 0 ? (shallow || sample) : color == 3 ? (shallow || depth == 8)
                    : (color == 2 || color == 4 || color == 6) && sample;
            if (!valid || data[10] || data[11] || data[12] > 1) return {};
            size = QSize(int(width),int(height));
        } else if (tag == "PLTE") {
            if (sawPalette || sawData || color == 0 || color == 4 || !length || length > 768 || length % 3) return {};
            sawPalette = true;
        } else if (tag == "IDAT") {
            if (finishedData || (color == 3 && !sawPalette)) return {};
            sawData = sawData || length > 0;
        } else if (tag == "IEND") {
            return sawData && !length && pos + 12 == png.size() ? size : QSize();
        } else {
            if ((type[0] & 32) == 0) return {};
            if (sawData) finishedData = true;
        }
        pos += int(length) + 12;
    }
    return {};
}

bool base64Image(const QString& value)
{
    if (value.isEmpty() || value.size() > 24*1024*1024 || value.size() % 4) return false;
    int end = value.size();
    if (value[end-1] == '=') --end;
    if (value[end-1] == '=') --end;
    for (int i = 0; i < end; ++i) {
        const ushort c = value.at(i).unicode();
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
              (c >= '0' && c <= '9') || c == '+' || c == '/')) return false;
    }
    return true;
}

const QString W="http://schemas.openxmlformats.org/wordprocessingml/2006/main";
const QString R="http://schemas.openxmlformats.org/officeDocument/2006/relationships";
const int MaxCells=100000, MaxBlocks=30000, MaxImages=200;
QString X(const QString& s){return s.toHtmlEscaped();}
QString Xml(const QString& content){return "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>"+content;}
bool LegalText(const QString& s,bool displayText){
    for(int i=0;i<s.size();++i){const ushort n=s[i].unicode();
        // Vertical tab and form feed are presentation line breaks in pasted text.
        if(displayText && (n==11 || n==12))continue;
        if((n<32&&n!=9&&n!=10&&n!=13)||n==0xfffe||n==0xffff)return false;
        if(QChar::isHighSurrogate(n)){if(i+1>=s.size()||!QChar::isLowSurrogate(s[++i].unicode()))return false;}
        else if(QChar::isLowSurrogate(n))return false;
    }return true;
}
bool LegalJson(const QJsonValue& value,bool displayText=false){
    if(value.isString())return LegalText(value.toString(),displayText);
    if(value.isArray()){for(const auto& child:value.toArray())if(!LegalJson(child,displayText))return false;}
    if(value.isObject()){
        const auto object=value.toObject();
        // Only fields emitted by Run() may carry imported line separators.
        // Keep structural fields and XML attributes (including alt) strict.
        static const QSet<QString> displayFields={"text","title","company","subtitle","label","value",
                                                  "note","statusLabel","context","notice"};
        for(auto it=object.constBegin();it!=object.constEnd();++it)
            if(!LegalJson(it.value(),displayFields.contains(it.key())))return false;
    }
    return true;
}
QString Run(QString text,const QJsonObject& format={}){
    QString props;
    if(format.value("bold").toBool())props+="<w:b/>";
    if(format.value("italic").toBool())props+="<w:i/>";
    const QString color=format.value("color").toString();
    if(QRegularExpression("^[0-9a-fA-F]{6}$").match(color).hasMatch())props+="<w:color w:val=\""+color+"\"/>";
    QString out="<w:r>"+(props.isEmpty()?QString():"<w:rPr>"+props+"</w:rPr>");
    text.replace(QChar(11),'\n'); text.replace(QChar(12),'\n');
    text.replace("\r\n","\n");text.replace('\r','\n');
    const auto lines=text.split('\n');
    for(int i=0;i<lines.size();++i){if(i)out+="<w:br/>";out+="<w:t xml:space=\"preserve\">"+X(lines[i])+"</w:t>";}
    return out+"</w:r>";
}
QString Runs(const QJsonObject& block){
    QString out;
    for(const auto& value:block.value("runs").toArray()){const auto run=value.toObject();out+=Run(run.value("text").toString(),run);}
    return out.isEmpty()?Run(block.value("text").toString()):out;
}
QString P(const QString& content,const QString& style="Normal",const QString& extra={}){
    return "<w:p><w:pPr><w:pStyle w:val=\""+style+"\"/>"+extra+"</w:pPr>"+content+"</w:p>";
}
QString Rel(const QString& id,const QString& type,const QString& target){
    return "<Relationship Id=\""+id+"\" Type=\""+R+"/"+type+"\" Target=\""+X(target)+"\"/>";
}
QString Relationships(const QString& body){return Xml("<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"+body+"</Relationships>");}
QString Section(bool cover=false){
    return "<w:sectPr>"+(cover?QString():"<w:footerReference w:type=\"default\" r:id=\"rIdFooter\"/>")
        +"<w:type w:val=\"nextPage\"/><w:pgSz w:w=\"11906\" w:h=\"16838\" w:orient=\"portrait\"/><w:pgMar w:top=\"1134\" w:right=\"1134\" w:bottom=\"1134\" w:left=\"1134\" w:header=\"567\" w:footer=\"567\" w:gutter=\"0\"/>"
        +"<w:pgNumType w:fmt=\"decimal\"/>"+(cover?"<w:titlePg/>":"")+"</w:sectPr>";
}
QString Fonts(){return "<w:rFonts w:ascii=\"Microsoft YaHei\" w:hAnsi=\"Microsoft YaHei\" w:eastAsia=\"Microsoft YaHei\" w:cs=\"Microsoft YaHei\"/>";}
QString Styles(){
    QString out="<w:styles xmlns:w=\""+W+"\"><w:docDefaults><w:rPrDefault><w:rPr><w:rFonts w:ascii=\"Microsoft YaHei\" w:hAnsi=\"Microsoft YaHei\" w:eastAsia=\"Microsoft YaHei\" w:cs=\"Microsoft YaHei\"/><w:color w:val=\"17212B\"/><w:sz w:val=\"22\"/><w:lang w:val=\"en-US\" w:eastAsia=\"zh-CN\"/></w:rPr></w:rPrDefault><w:pPrDefault><w:pPr><w:spacing w:after=\"100\" w:line=\"320\" w:lineRule=\"auto\"/><w:widowControl/></w:pPr></w:pPrDefault></w:docDefaults>";
    out+="<w:style w:type=\"paragraph\" w:default=\"1\" w:styleId=\"Normal\"><w:name w:val=\"Normal\"/><w:qFormat/></w:style>";
    for(int level=1;level<=9;++level){
        const int size=level==1?36:level==2?28:level==3?24:22;
        out+="<w:style w:type=\"paragraph\" w:styleId=\"Heading"+QString::number(level)+"\"><w:name w:val=\"heading "+QString::number(level)+"\"/><w:basedOn w:val=\"Normal\"/><w:next w:val=\"Normal\"/><w:qFormat/><w:pPr><w:keepNext/><w:keepLines/><w:numPr><w:ilvl w:val=\""+QString::number(level-1)+"\"/><w:numId w:val=\"1\"/></w:numPr><w:spacing w:before=\"240\" w:after=\"120\"/><w:outlineLvl w:val=\""+QString::number(level-1)+"\"/></w:pPr><w:rPr><w:b/><w:color w:val=\"163A5F\"/><w:sz w:val=\""+QString::number(size)+"\"/></w:rPr></w:style>";
    }
    const QList<QPair<QString,int>> others{{"Title",68},{"Company",40},{"Subtitle",22},{"TOCHeading",36},{"TOC1",24},{"TOC2",21},{"TableText",19},{"Caption",20},{"Context",20}};
    for(const auto& item:others){
        out+="<w:style w:type=\"paragraph\" w:styleId=\""+item.first+"\"><w:name w:val=\""+item.first+"\"/><w:basedOn w:val=\"Normal\"/><w:pPr>";
        if(item.first=="Title"||item.first=="Company"||item.first=="TOCHeading"||item.first=="Caption")out+="<w:keepNext/>";
        if(item.first=="TOC2")out+="<w:ind w:left=\"400\"/>";
        if(item.first=="TableText")out+="<w:spacing w:after=\"40\" w:line=\"260\" w:lineRule=\"auto\"/>";
        out+="</w:pPr><w:rPr>"+(item.first=="TableText"?QString("<w:rFonts w:ascii=\"Times New Roman\" w:hAnsi=\"Times New Roman\" w:eastAsia=\"宋体\"/>"):Fonts())+"<w:sz w:val=\""+QString::number(item.second)+"\"/>";
        if(item.first=="Title"||item.first=="TOCHeading")out+="<w:b/><w:color w:val=\"163A5F\"/>";
        out+="</w:rPr></w:style>";
    }
    return Xml(out+"</w:styles>");
}
QString Numbering(){
    QString out="<w:numbering xmlns:w=\""+W+"\"><w:abstractNum w:abstractNumId=\"0\"><w:multiLevelType w:val=\"multilevel\"/>";
    for(int level=0;level<9;++level){
        QString label=level==0?"%1、":level==1?QStringLiteral("（%2）"):level==2?"%3.":QString();
        if(level>=3){QStringList numbers;for(int k=3;k<=level;++k)numbers<<"%"+QString::number(k+1);label=QStringLiteral("（")+numbers.join('.')+QStringLiteral("）");}
        out+="<w:lvl w:ilvl=\""+QString::number(level)+"\"><w:start w:val=\"1\"/><w:numFmt w:val=\""+(level<2?"chineseCounting":"decimal")+"\"/>";
        // Omission means restart after the previous level. Explicit lvlRestart
        // made Word discard intermediate level definitions; WPS tolerated it.
        out+="<w:pStyle w:val=\"Heading"+QString::number(level+1)+"\"/><w:suff w:val=\"space\"/><w:lvlText w:val=\""+label+"\"/><w:lvlJc w:val=\"left\"/><w:pPr><w:ind w:left=\"0\" w:hanging=\"0\"/></w:pPr></w:lvl>";
    }
    return Xml(out+"</w:abstractNum><w:num w:numId=\"1\"><w:abstractNumId w:val=\"0\"/></w:num></w:numbering>");
}

// Batch small XML fragments. A table, a whole document and a whole ZIP are
// never required as contiguous allocations on the production file path.
class DocumentBody {
public:
    explicit DocumentBody(QFile& file) : file(file) { buffer.reserve(65536); }
    void operator+=(const QString& fragment) {
        units += fragment.size();
        if (!ok || units > 64LL * 1024 * 1024) { ok = false; return; }
        buffer += fragment.toUtf8();
        if (buffer.size() >= 65536) flush();
    }
    bool flush() {
        if (ok) ok = file.write(buffer) == buffer.size();
        buffer.clear();
        return ok;
    }
    bool good() const { return ok; }
    D::Error failure() const { return units>64LL*1024*1024 ? D::BodyLimit : D::BodyWrite; }
private:
    QFile& file;
    QByteArray buffer;
    qint64 units = 0;
    bool ok = true;
};

class Writer {
    ReportWordArchive& archive;
    WordBinaryImages* binaryImages;
    Scratch document;
    D::Error& failure;
    RetryBudget& budget;
    D::Error archiveFailure() const { return archive.limited()?D::ZipLimit:D::ZipWrite; }
    DocumentBody body;
    QString rels;
    int bookmarks=0,images=0,cells=0,blocks=0,sectionImages=0;
    bool largePlotPaper=false,financialChapter=false,appendixChapter=false;
    QString error;
    QString Bookmark(const QString& text,const QString& anchor,int level,bool chapter=false,bool compact=false){
        const QString name=QString("report_%1").arg(++bookmarks);
        // The exported document owns its bookmark names; caller IDs are not XML.
        Q_UNUSED(anchor)
        return P("<w:bookmarkStart w:id=\""+QString::number(bookmarks)+"\" w:name=\""+name+"\"/>"+Run(text)+"<w:bookmarkEnd w:id=\""+QString::number(bookmarks)+"\"/>","Heading"+QString::number(level),
            (chapter?"<w:pageBreakBefore/>":QString())+"<w:numPr><w:ilvl w:val=\""+QString::number(level-1)+"\"/><w:numId w:val=\"1\"/></w:numPr>"
            +(compact?QString("<w:spacing w:before=\"%1\" w:after=\"80\" w:line=\"240\" w:lineRule=\"auto\"/>").arg(level==1?0:160):QString()));
    }
    bool Image(const QJsonObject& block,bool keepNext=false){
        if(++images>MaxImages){failure=D::ImageLimit;error=QStringLiteral("Word图形超过200幅，未生成不完整报告。");return false;}
        ++sectionImages;
        QByteArray png;
        if(binaryImages){
            const auto index=block.value("pngPart");
            if(block.contains("png")||!index.isDouble()||index.toDouble()!=double(images-1)){
                failure=D::ImageInvalid;error=QStringLiteral("Word图形索引无效。");return false;
            }
            png=binaryImages->png(images-1);
        }else{
            const QString encoded=block.value("png").toString();
            if(!base64Image(encoded)){failure=D::ImageInvalid;error=QStringLiteral("Word图形编码无效或超限。");return false;}
            png=QByteArray::fromBase64(encoded.toLatin1());
        }
        const QSize size=pngSize(png);
        if(!size.isValid()){failure=D::ImageInvalid;error=QStringLiteral("Word图形损坏或像素超过上限。");return false;}
        const QString path=QString("media/image%1.png").arg(images),id=QString("rIdImage%1").arg(images);if (!archive.add("word/"+path, png)) {
            failure=archiveFailure();error=QStringLiteral("Word图形写入失败或报告超限。"); return false;
        }
        rels+=Rel(id,"image",path);
        // Preserve the complete source PNG and its aspect ratio. Use the
        // portrait text width; never crop a plot to fit the new paper size.
        const double paperWidth=170.0;
        double width=qMin(paperWidth,size.width()*25.4/(largePlotPaper?216.0:300.0)),height=width*size.height()/size.width();
        const double maxHeight=215.0;if(height>maxHeight){width*=maxHeight/height;height=maxHeight;}
        const QString cx=QString::number(qRound64(width*36000)),cy=QString::number(qRound64(height*36000));
        QString draw="<w:r><w:drawing><wp:inline distT=\"0\" distB=\"0\" distL=\"0\" distR=\"0\"><wp:extent cx=\""+cx+"\" cy=\""+cy+"\"/><wp:docPr id=\""+QString::number(images)+"\" name=\"图形"+QString::number(images)+"\" descr=\""+X(block.value("alt").toString())+"\"/><wp:cNvGraphicFramePr><a:graphicFrameLocks noChangeAspect=\"1\"/></wp:cNvGraphicFramePr><a:graphic><a:graphicData uri=\"http://schemas.openxmlformats.org/drawingml/2006/picture\"><pic:pic><pic:nvPicPr><pic:cNvPr id=\"0\" name=\""+path+"\"/><pic:cNvPicPr/></pic:nvPicPr><pic:blipFill><a:blip r:embed=\""+id+"\"/><a:stretch><a:fillRect/></a:stretch></pic:blipFill><pic:spPr><a:xfrm><a:off x=\"0\" y=\"0\"/><a:ext cx=\""+cx+"\" cy=\""+cy+"\"/></a:xfrm><a:prstGeom prst=\"rect\"><a:avLst/></a:prstGeom></pic:spPr></pic:pic></a:graphicData></a:graphic></wp:inline></w:drawing></w:r>";
        if(!block.value("alt").toString().isEmpty())body+=P(Run(block.value("alt").toString()),"Caption");
        // Body line spacing must not multiply an inline picture's height.
        body+=P(draw,"Normal",(keepNext?QString("<w:keepNext/>"):QString())
            +(largePlotPaper?QString("<w:spacing w:before=\"0\" w:after=\"100\" w:line=\"240\" w:lineRule=\"auto\"/>"):QString())+"<w:jc w:val=\"center\"/>");return true;
    }
    bool Table(const QJsonObject& block,bool keepNext=false){
        const auto rows=block.value("rows").toArray();int columns=0;
        for(const auto& row:rows){if(!row.isArray()){error=QStringLiteral("Word表格结构无效。");return false;}columns=qMax(columns,row.toArray().size());}
        if(!columns)return true;
        if(columns>513||rows.size()>200000||qint64(rows.size())*columns+cells>MaxCells){failure=D::TableLimit;error=QStringLiteral("Word表格超过10万格支持范围；未截断数据，请使用HTML查看完整资料。");return false;}
        cells+=rows.size()*columns;
        // Repeated first columns are navigation aids, not additional source data.
        const bool source=appendixChapter||block.value("sourceAppendix").toBool();
        const int headerRows=block.value("writingArea").toBool()?0:source?qBound(1,block.value("repeatHeaderRows").toInt(1),qMin(13,rows.size())):1;
        const int groups=1;
        for(int group=0;group<groups;++group){
            QList<int> selected;
            for(int col=0;col<columns;++col)selected<<col;
            const int width=9638,colWidth=width/selected.size();
            QList<int> widths;if(source)widths=ReportAppendixLayout::PortraitWidths(rows,columns,width);
            else for(int col:selected){Q_UNUSED(col);widths<<colWidth;}
            int estimatedHeight=0;QList<int> rowHeights;
            for(const auto& rowValue:rows){const auto row=rowValue.toArray();int lines=1;
                for(int i=0;i<selected.size();++i){const int col=selected[i];if(col>=row.size())continue;
                    const auto text=row[col].toObject().value("text").toString();int cellLines=0;
                    for(const auto& line:text.split('\n'))cellLines+=qMax(1,(line.size()*190+qMax(1,widths[i]-100)-1)/qMax(1,widths[i]-100));
                    lines=qMax(lines,cellLines);
                }const int height=lines*240+80;estimatedHeight+=height;rowHeights<<height;
            }
            const bool keepWhole=source&&estimatedHeight<9000;
            const int leadRows=source?qMax(headerRows,ReportAppendixLayout::HeaderRows(rows)):headerRows;
            int lastContent=rows.size()-1;
            if(source)while(lastContent>=leadRows){
                bool nonempty=false;const auto values=rows[lastContent].toArray();
                for(int col=1;col<values.size();++col)nonempty=nonempty||!values[col].toObject().value("text").toString().trimmed().isEmpty();
                if(nonempty)break;--lastContent;
            }
            int tailHeight=0;for(int row=qMax(0,lastContent);row<rowHeights.size();++row)tailHeight+=rowHeights[row];
            const bool keepTail=source&&lastContent>=leadRows&&rows.size()-lastContent-1<=8&&tailHeight<=2500;
            QString table="<w:tbl><w:tblPr><w:tblW w:w=\""+QString::number(width)+"\" w:type=\"dxa\"/><w:tblBorders><w:top w:val=\"single\" w:sz=\"4\" w:color=\"C7D9EE\"/><w:left w:val=\"single\" w:sz=\"4\" w:color=\"C7D9EE\"/><w:bottom w:val=\"single\" w:sz=\"4\" w:color=\"C7D9EE\"/><w:right w:val=\"single\" w:sz=\"4\" w:color=\"C7D9EE\"/><w:insideH w:val=\"single\" w:sz=\"4\" w:color=\"C7D9EE\"/><w:insideV w:val=\"single\" w:sz=\"4\" w:color=\"C7D9EE\"/></w:tblBorders><w:tblLayout w:type=\"fixed\"/><w:tblCellMar><w:top w:w=\"70\" w:type=\"dxa\"/><w:left w:w=\"75\" w:type=\"dxa\"/><w:bottom w:w=\"70\" w:type=\"dxa\"/><w:right w:w=\"75\" w:type=\"dxa\"/></w:tblCellMar></w:tblPr><w:tblGrid>";
            if(source){table.replace("w:w=\"70\"","w:w=\"40\"");table.replace("w:w=\"75\"","w:w=\"24\"");}
            for(int cellWidth:widths)table+="<w:gridCol w:w=\""+QString::number(cellWidth)+"\"/>";table+="</w:tblGrid>";
            body += table;
            for(int row=0;row<rows.size();++row){const auto values=rows[row].toArray();body+="<w:tr><w:trPr>";
                if(block.value("writingArea").toBool())body+="<w:trHeight w:val=\"2000\" w:hRule=\"atLeast\"/>";
                // Very tall cells must be allowed to split; ordinary rows stay together.
                int maxLength=0;for(const auto& value:values)maxLength=qMax(maxLength,value.toObject().value("text").toString().size());
                if(maxLength<400&&!block.value("writingArea").toBool())body+="<w:cantSplit/>";
                if(row<headerRows)body+="<w:tblHeader/>";body+="</w:trPr>";
                const bool metadata=source&&ReportAppendixLayout::PortraitMetadataRow(rows,row,headerRows);
                for(int i=0;i<selected.size();++i){const int col=selected[i];const auto cell=col<values.size()?values[col].toObject():QJsonObject();const bool header=!block.value("writingArea").toBool()&&(row==0||cell.value("header").toBool());
                    if(metadata&&i>1)continue;
                    const int span=metadata&&i==1?columns-1:1;
                    int cellWidth=0;for(int k=i;k<i+span;++k)cellWidth+=widths[k];
                    const QString binding=(((keepWhole||(source&&row<leadRows)||(keepTail&&row>=lastContent))&&row<rows.size()-1)||(row==rows.size()-1&&keepNext))?QString("<w:keepNext/>"):QString();
                    const QString spacing=source?QString("<w:spacing w:before=\"0\" w:after=\"0\" w:line=\"240\" w:lineRule=\"auto\"/>"):QString();
                    body+="<w:tc><w:tcPr><w:tcW w:w=\""+QString::number(cellWidth)+"\" w:type=\"dxa\"/>"+(span>1?QString("<w:gridSpan w:val=\"%1\"/>").arg(span):QString())+(header?"<w:shd w:val=\"clear\" w:fill=\"EDF4FB\"/>":"")+"<w:vAlign w:val=\"top\"/></w:tcPr>"+P(Runs(cell),"TableText",binding+spacing)+"</w:tc>";
                }body+="</w:tr>";
                if(!body.good()){failure=body.failure();error=QStringLiteral("Word表格正文超过支持范围，未截断输出。");return false;}
            }body+=QStringLiteral("</w:tbl>")+P("<w:r><w:rPr><w:sz w:val=\"2\"/></w:rPr><w:t/></w:r>","Normal",(keepNext?QString("<w:keepNext/>"):QString())+"<w:spacing w:after=\"0\" w:line=\"20\" w:lineRule=\"exact\"/>");
        }return true;
    }
public:
    Writer(ReportWordArchive& archive, const QString& tempDirectory, WordBinaryImages* binary, D::Error& failure, RetryBudget& budget)
        : archive(archive), binaryImages(binary), document(QDir(tempDirectory).filePath(".word-xml-XXXXXX")), failure(failure), budget(budget), body(document) {}

    bool Build(const QJsonObject& snapshot,QString& message){
        const auto sections=snapshot.value("sections").toArray();
        if(snapshot.value("schemaVersion").toInt()!=1||sections.isEmpty()){
            failure=D::SnapshotSchema;message=QStringLiteral("Word内容快照无效。");return false;}
        if(sections.size()>9){failure=D::SectionLimit;message=QStringLiteral("Word章节数量无效。");return false;}
        if(!LegalJson(snapshot.value("cover"))){
            failure=D::CoverTextInvalid;message=QStringLiteral("Word封面含无法安全写入的字符。");return false;}
        if(!LegalJson(snapshot.value("globalContext"),true)||!LegalJson(snapshot.value("documentNotes"),true)){
            failure=D::ContextTextInvalid;message=QStringLiteral("Word说明含无法安全写入的字符。");return false;}
        if(!LegalJson(snapshot.value("sections"))){
            failure=D::TextInvalid;message=QStringLiteral("Word正文含无法安全写入的字符。");return false;}
        failure=document.create(budget,D::XmlCreate);
        if (failure!=D::Ok) { message = QStringLiteral("无法创建 Word 正文。"); return false; }
        failure=D::ContentInvalid;
        const QString root="<w:document xmlns:w=\""+W+"\" xmlns:r=\""+R+"\" xmlns:wp=\"http://schemas.openxmlformats.org/drawingml/2006/wordprocessingDrawing\" xmlns:a=\"http://schemas.openxmlformats.org/drawingml/2006/main\" xmlns:pic=\"http://schemas.openxmlformats.org/drawingml/2006/picture\"><w:body>";
        body += Xml(root);
        const auto cover=snapshot.value("cover").toObject();
        body+=P(Run(cover.value("title").toString(QStringLiteral("企业综合\n分析报告"))),"Title","<w:spacing w:before=\"1300\" w:after=\"400\"/>");
        body+=P(Run(cover.value("company").toString()),"Company","<w:spacing w:after=\"300\"/>");
        body+=P(Run(cover.value("subtitle").toString(QStringLiteral("经营分析 · 财税风险 · 科目建议 · 股权结构"))),"Subtitle");
        for(const auto& item:cover.value("fields").toArray())body+=P(Run(item.toObject().value("label").toString()+QStringLiteral("：")+item.toObject().value("value").toString()),"Normal");
        body+=P(Run(cover.value("note").toString()),"Context","<w:spacing w:before=\"1600\"/>");
        body+="<w:p><w:pPr>"+Section(true)+"</w:pPr></w:p>";
        body+=P(Run(QStringLiteral("目录")),"TOCHeading");
        body+=P(Run(QStringLiteral("目录列至二级。首次打开或修改正文后，请选择“更新整个目录”以显示当前页码。")),"Context");
        body+=P("<w:r><w:fldChar w:fldCharType=\"begin\" w:dirty=\"true\"/></w:r><w:r><w:instrText xml:space=\"preserve\"> TOC \\o \"1-2\" \\h \\z \\u </w:instrText></w:r><w:r><w:fldChar w:fldCharType=\"separate\"/></w:r>");
        for(const auto& value:sections){const auto section=value.toObject();body+=P(Run(section.value("number").toString()+section.value("title").toString()),"TOC1");
            for(const auto& item:section.value("blocks").toArray()){const auto block=item.toObject();if(block.value("kind").toString()=="heading"&&block.value("level").toInt()==2)body+=P(Run(block.value("number").toString()+block.value("text").toString()),"TOC2");}}
        body+=P("<w:r><w:fldChar w:fldCharType=\"end\"/></w:r>");
        for(int sectionIndex=0;sectionIndex<sections.size();++sectionIndex){
            const auto section=sections[sectionIndex].toObject();
            financialChapter=section.value("id").toString()=="financial";largePlotPaper=financialChapter||section.value("id").toString()=="tax";sectionImages=0;
            appendixChapter=section.value("id").toString()=="appendix";
            const bool hasGlobal=sectionIndex==0&&!snapshot.value("globalContext").toString().isEmpty();
            if(hasGlobal)body+=P(Run(snapshot.value("globalContext").toString()),"Context","<w:pageBreakBefore/><w:keepNext/>");
            body+=Bookmark(section.value("title").toString(),section.value("id").toString(),1,!hasGlobal,financialChapter);
            const QMap<QString,QString> labels{{"template",QStringLiteral("填写模板")},{"ready",QStringLiteral("已生成")},{"missing",QStringLiteral("缺少资料")},{"denied",QStringLiteral("未获授权")},{"error",QStringLiteral("生成失败")},{"partial",QStringLiteral("部分资料已展示")},{"inapplicable",QStringLiteral("不适用")}};
            const QString status=section.value("statusLabel").toString(labels.value(section.value("status").toString()));
            const QString context=section.value("context").toString();
            body+=P(Run(status+(status.isEmpty()||context.isEmpty()?QString():QStringLiteral(" ｜ "))+context),"Context",financialChapter?QString("<w:spacing w:line=\"240\" w:lineRule=\"auto\"/>"):QString());
            if(!section.value("notice").toString().isEmpty())body+=P(Run(section.value("notice").toString()),"Context");
            const auto content=section.value("blocks").toArray();
            for(int blockIndex=0;blockIndex<content.size();++blockIndex){
                if(++blocks>MaxBlocks){failure=D::BodyLimit;error=QStringLiteral("Word内容超过支持范围，未截断输出。");break;}
                const auto block=content[blockIndex].toObject();const QString kind=block.value("kind").toString();
                const bool keepNext=(appendixChapter&&kind=="paragraph"&&blockIndex+1<content.size())||(blockIndex+1<content.size()?content[blockIndex+1].toObject().value("role").toString()=="closing":sectionIndex==sections.size()-1&&!snapshot.value("documentNotes").toArray().isEmpty());
                if(kind=="heading"){
                    const int level=block.value("level").toInt();if(level<2||level>9){error=QStringLiteral("Word标题层级无效。");break;}
                    body+=Bookmark(block.value("text").toString(),block.value("anchor").toString(),level,false,financialChapter&&sectionImages==0);
                }else if(kind=="paragraph"){
                    const QString role=block.value("role").toString();
                    body+=P(Runs(block),role=="closing"||role=="report-header"?QString("Context"):QString("Normal"),
                        (keepNext||role=="report-header"||role=="lead-in"?QString("<w:keepNext/>"):QString())+(role=="lead-in"||role=="metric"||role=="list-item"?QString("<w:keepLines/>"):QString())+(role=="closing"?QString("<w:spacing w:before=\"0\" w:after=\"0\" w:line=\"240\" w:lineRule=\"exact\"/>"):role=="report-header"?QString("<w:spacing w:after=\"60\" w:line=\"240\" w:lineRule=\"auto\"/>"):(keepNext?QString("<w:spacing w:after=\"0\"/>"):QString())));
                }
                else if(kind=="image"){if(!Image(block,keepNext))break;}
                else if(kind=="table"){if(!Table(block,keepNext))break;}
                else{error=QStringLiteral("Word包含尚不支持的内容块，未保存不完整报告。");break;}
                if(!body.good()){failure=body.failure();error=QStringLiteral("Word正文超过支持范围。");break;}
            }if(!error.isEmpty())break;
        }
        if(!error.isEmpty()){message=error;return false;}
        for(const auto& note:snapshot.value("documentNotes").toArray())body+=P(Run(note.toString()),"Context","<w:spacing w:before=\"0\" w:after=\"0\"/>");
        body += Section()+"</w:body></w:document>";
        if (binaryImages&&binaryImages->count()!=images) {
            failure=D::ImageInvalid;message=QStringLiteral("Word图形数量无效。");return false;
        }
        if(!body.flush() || !document.flush()) {
            failure=body.failure();message=QStringLiteral("Word正文写入失败或报告超限。");return false;
        }
        if(!archive.add("word/document.xml", document)) {
            failure=archiveFailure();
            message = QStringLiteral("Word正文写入失败或报告超限。"); return false;
        }
        QMap<QString,QByteArray> files; // Small, fixed package metadata only.
        files["word/styles.xml"]=Styles().toUtf8();files["word/numbering.xml"]=Numbering().toUtf8();
        files["word/settings.xml"]=Xml("<w:settings xmlns:w=\""+W+"\"><w:updateFields w:val=\"true\"/><w:defaultTabStop w:val=\"420\"/><w:compat><w:compatSetting w:name=\"compatibilityMode\" w:uri=\"http://schemas.microsoft.com/office/word\" w:val=\"15\"/></w:compat></w:settings>").toUtf8();
        files["word/footer1.xml"]=Xml("<w:ftr xmlns:w=\""+W+"\">"+P("<w:fldSimple w:instr=\" PAGE \" w:dirty=\"true\">"+Run(QString())+"</w:fldSimple>","Context","<w:jc w:val=\"center\"/>")+"</w:ftr>").toUtf8();
        files["word/_rels/document.xml.rels"]=Relationships(rels+Rel("rIdStyles","styles","styles.xml")+Rel("rIdNumbering","numbering","numbering.xml")+Rel("rIdSettings","settings","settings.xml")+Rel("rIdFooter","footer","footer1.xml")).toUtf8();
        files["_rels/.rels"]=Relationships(Rel("rIdDocument","officeDocument","word/document.xml")).toUtf8();
        QString types="<Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\"><Default Extension=\"rels\" ContentType=\"application/vnd.openxmlformats-package.relationships+xml\"/><Default Extension=\"xml\" ContentType=\"application/xml\"/><Default Extension=\"png\" ContentType=\"image/png\"/>";
        const QMap<QString,QString> overrides{{"document","document.main"},{"styles","styles"},{"numbering","numbering"},{"settings","settings"},{"footer1","footer"}};
        for(auto it=overrides.begin();it!=overrides.end();++it)types+="<Override PartName=\"/word/"+it.key()+".xml\" ContentType=\"application/vnd.openxmlformats-officedocument.wordprocessingml."+it.value()+"+xml\"/>";
        files["[Content_Types].xml"]=Xml(types+"</Types>").toUtf8();
        for (auto it=files.cbegin(); it!=files.cend(); ++it) {
            if (!archive.add(it.key(), it.value())) {
                failure=archiveFailure();message=QStringLiteral("Word文件封装失败或超限。"); return false;
            }
        }
        if (!archive.finish()) { failure=archiveFailure();message=QStringLiteral("Word文件封装失败。"); return false; }
        return true;
    }
};

bool buildArchive(const QJsonObject& snapshot, Scratch& package, const QString& tempDirectory, qint64& expectedBytes, QString& error, D::Error& failure, RetryBudget& budget, QByteArray* sha256=nullptr,WordBinaryImages* images=nullptr)
{
    error.clear();
    failure=package.create(budget,D::ZipCreate);
    if (failure!=D::Ok) { error=QStringLiteral("无法创建Word输出。"); return false; }
    ReportWordArchive archive(package);
    Writer writer(archive,tempDirectory,images,failure,budget);
    if (!writer.Build(snapshot, error)) return false;
    QFile check;
    expectedBytes=package.pos(); // Archive finish left the cursor after the central directory and its end record.
    if (expectedBytes<=0 || !package.flush()) {
        failure=D::ZipWrite;error=QStringLiteral("Word文件写入失败。");return false;
    }
    failure=package.reopen(check,budget);
    if(failure!=D::Ok){error=QStringLiteral("Word文件复核读取失败。");return false;}
    failure=D::ZipVerify;
    if (check.size()!=expectedBytes
            || !archive.verify(check,sha256) || !package.seek(0)) {
        error=QStringLiteral("Word文件校验失败。"); return false;
    }
    return true;
}
}

static bool copyVerifiedPackage(QIODevice& package,qint64 bytes,const QString& path,QString& error,D::Error& code,RetryBudget& budget);

bool ReportWordWriter::WriteFile(const QJsonObject& snapshot, const QString& path, QString& error)
{
    return WriteFile(snapshot,path,error,nullptr);
}

bool ReportWordWriter::WriteFile(const QJsonObject& snapshot, const QString& path, QString& error, WordPackageProof* proof, WordBinaryImages* images, D::Error* failure)
{
    if (proof) *proof=WordPackageProof{};
    const QDir parent = QFileInfo(path).absoluteDir();
    Scratch package(parent.filePath(".word-zip-XXXXXX"));
    D::Error local=D::InvalidPackage;
    D::Error& code=failure?*failure:local;
    RetryBudget budget;
    qint64 expectedBytes=0;
    QByteArray digest;
    if (!buildArchive(snapshot,package,parent.absolutePath(),expectedBytes,error,code,budget,proof?&digest:nullptr,images)
            || !copyVerifiedPackage(package,expectedBytes,path,error,code,budget)) return false;
    code=D::Ok;
    if (proof) { proof->bytes=expectedBytes; proof->sha256=digest; }
    return true;
}

bool ReportWordWriter::SaveVerifiedPackage(QIODevice& package, qint64 expectedBytes, const QString& path, QString& error)
{
    D::Error code=D::InvalidPackage;
    RetryBudget budget;
    return copyVerifiedPackage(package,expectedBytes,path,error,code,budget);
}

static bool copyVerifiedPackage(QIODevice& package,qint64 expectedBytes,const QString& path,QString& error,D::Error& code,RetryBudget& budget)
{
    code=D::ZipVerify;
    if (expectedBytes<=0 || package.pos()!=0 || package.size()!=expectedBytes) {
        error=QStringLiteral("Word文件长度校验失败。");return false;
    }
    WordPackageStaging::Pending result(path);
    code=result.create(budget);
    if (code!=D::Ok) { error=QStringLiteral("无法保存Word文件。"); return false; }
    QByteArray buffer(65536, '\0');
    qint64 copied=0;
    while (copied<expectedBytes) {
        const qint64 n = package.read(buffer.data(), qMin<qint64>(buffer.size(),expectedBytes-copied));
        if (n <= 0 || result.write(buffer.constData(), n) != n) {
            code=D::TempWrite;error=QStringLiteral("Word文件写入失败。"); return false;
        }
        copied+=n;
    }
    code=D::ZipVerify;
    if (package.pos()!=expectedBytes || package.size()!=expectedBytes || !package.atEnd() || result.pos()!=copied) {
        error=QStringLiteral("Word文件长度校验失败。");return false;
    }
    code=result.publish(budget);
    if (code!=D::Ok) { error=QStringLiteral("Word文件保存失败。"); return false; }
    return true;
}

bool ReportWordWriter::Build(const QJsonObject& snapshot, QByteArray& bytes, QString& error)
{
    bytes.clear();
    Scratch package(QDir(QDir::tempPath()).filePath(".word-zip-XXXXXX"));
    RetryBudget budget;
    D::Error code=D::InvalidPackage;
    qint64 expectedBytes=0;
    if (!buildArchive(snapshot, package, QDir::tempPath(), expectedBytes, error,code,budget)) return false;
    bytes = package.readAll();
    if (bytes.size()!=expectedBytes || package.pos()!=expectedBytes || package.size()!=expectedBytes) {
        bytes.clear(); error=QStringLiteral("Word文件读取失败。"); return false;
    }
    return true;
}
