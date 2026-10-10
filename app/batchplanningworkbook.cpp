#include "batchplanningworkbook.h"
#include <QBuffer>
#include <QXmlStreamWriter>
#include <QVariant>
#include <QtGui/private/qzipwriter_p.h>
#include <cmath>

namespace {
const QString ns=QStringLiteral("http://schemas.openxmlformats.org/spreadsheetml/2006/main");
void Attribute(QXmlStreamWriter& xml,const char* key,int value){xml.writeAttribute(key,QString::number(value));}
void Cell(QXmlStreamWriter& xml,int row,int column,int style,const QVariant& value = QVariant())
{
    xml.writeStartElement("c");xml.writeAttribute("r",QString(QChar('A'+column))+QString::number(row));
    Attribute(xml,"s",style);
    if(value.isValid()) {
        if(value.type()==QVariant::String) {
            xml.writeAttribute("t","inlineStr");xml.writeStartElement("is");
            QString text=value.toString();
            for(int i=text.size()-1;i>=0;--i)if(text[i].unicode()<32 && text[i]!='\t' && text[i]!='\n' && text[i]!='\r')text.remove(i,1);
            xml.writeTextElement("t",text);xml.writeEndElement();
        } else xml.writeTextElement("v",QString::number(value.toDouble(),'g',17));
    }
    xml.writeEndElement();
}
QByteArray Package(const SmartTaxResult* result,QString* error)
{
    if(error)error->clear();
    const int count=result?result->batchRows.size():SmartTaxEngine::RecordLimit("batch-planning");
    if(result && (!result->ok || count<1 || count>200 || count!=result->recordsInYuan.size() ||
        (!result->recordNames.isEmpty() && result->recordNames.size()!=count))) {
        if(error)*error=QStringLiteral("当前批量结果不完整，请重新测算后导出。");return {};
    }
    QByteArray sheet;QXmlStreamWriter xml(&sheet);xml.writeStartDocument();
    xml.writeStartElement("worksheet");xml.writeDefaultNamespace(ns);
    xml.writeEmptyElement("dimension");xml.writeAttribute("ref",QString("A1:J%1").arg(count+3));
    xml.writeStartElement("sheetViews");xml.writeStartElement("sheetView");xml.writeAttribute("workbookViewId","0");
    xml.writeEmptyElement("pane");xml.writeAttribute("ySplit","3");xml.writeAttribute("topLeftCell","A4");
    xml.writeAttribute("activePane","bottomLeft");xml.writeAttribute("state","frozen");
    xml.writeEmptyElement("selection");xml.writeAttribute("pane","bottomLeft");xml.writeAttribute("activeCell","A4");xml.writeAttribute("sqref","A4");
    xml.writeEndElement();xml.writeEndElement();
    xml.writeEmptyElement("sheetFormatPr");xml.writeAttribute("defaultRowHeight","22");
    xml.writeStartElement("cols");
    const int widths[]={16,21,22,23,27,21,21,21,17,23};
    for(int c=0;c<10;++c){xml.writeEmptyElement("col");Attribute(xml,"min",c+1);Attribute(xml,"max",c+1);Attribute(xml,"width",widths[c]);xml.writeAttribute("customWidth","1");}
    xml.writeEndElement();xml.writeStartElement("sheetData");
    xml.writeStartElement("row");Attribute(xml,"r",1);Cell(xml,1,0,5,QStringLiteral("金额单位：元；全年固定 12 个月；社保、公积金按固定月个人缴纳金额测算。"));xml.writeEndElement();
    xml.writeStartElement("row");Attribute(xml,"r",2);
    Cell(xml,2,0,6,QStringLiteral("输入部分（姓名选填、年收入必填、月扣除空值按 0）"));
    Cell(xml,2,5,6,QStringLiteral("输出部分（无需填写，由程序测算）"));xml.writeEndElement();
    const QStringList headers={QStringLiteral("姓名(选填)"),QStringLiteral("税前年总收入(必填)"),
        QStringLiteral("每月社保个人承担金额(选填)"),QStringLiteral("每月公积金个人承担金额(选填)"),
        QStringLiteral("每月专项附加扣除总额(选填)"),QStringLiteral("最优月工资"),QStringLiteral("最优年终奖"),
        QStringLiteral("最低个税"),QStringLiteral("综合税率"),QStringLiteral("税后到手收入")};
    xml.writeStartElement("row");Attribute(xml,"r",3);xml.writeAttribute("ht","42");xml.writeAttribute("customHeight","1");
    for(int c=0;c<10;++c)Cell(xml,3,c,1,headers[c]);xml.writeEndElement();
    for(int i=0;i<count;++i) {
        const int row=i+4;xml.writeStartElement("row");Attribute(xml,"r",row);
        if(!result) {for(int c=0;c<10;++c)Cell(xml,row,c,c==0?2:c==8?4:3);}
        else {
            const auto& input=result->recordsInYuan[i];const auto& output=result->batchRows[i];
            const double values[]={0,input.value("gross"),input.value("social"),input.value("fund"),input.value("special"),
                output.monthlySalary,output.annualBonus,output.tax,output.burdenPercent/100.0,output.net};
            Cell(xml,row,0,2,result->recordNames.value(i));
            for(int c=1;c<10;++c) {
                if(!std::isfinite(values[c])){if(error)*error=QStringLiteral("批量结果包含无效金额，请重新测算。");return {};}
                Cell(xml,row,c,c==8?4:3,values[c]);
            }
        }
        xml.writeEndElement();
    }
    xml.writeEndElement();xml.writeEmptyElement("autoFilter");xml.writeAttribute("ref",QString("A3:J%1").arg(count+3));
    xml.writeStartElement("mergeCells");xml.writeAttribute("count","3");
    for(const char* ref:{"A1:J1","A2:E2","F2:J2"}){xml.writeEmptyElement("mergeCell");xml.writeAttribute("ref",ref);}
    xml.writeEndElement();xml.writeEndElement();xml.writeEndDocument();

    const QByteArray styles=R"(<?xml version="1.0" encoding="UTF-8"?>
<styleSheet xmlns="http://schemas.openxmlformats.org/spreadsheetml/2006/main">
<numFmts count="2"><numFmt numFmtId="164" formatCode="0.00"/><numFmt numFmtId="165" formatCode="0.00%"/></numFmts>
<fonts count="3"><font><sz val="11"/><color rgb="FF164B82"/><name val="Microsoft YaHei"/></font><font><b/><sz val="11"/><color rgb="FFFFFFFF"/><name val="Microsoft YaHei"/></font><font><b/><sz val="11"/><color rgb="FF164B82"/><name val="Microsoft YaHei"/></font></fonts>
<fills count="4"><fill><patternFill patternType="none"/></fill><fill><patternFill patternType="gray125"/></fill><fill><patternFill patternType="solid"><fgColor rgb="FF1768B3"/><bgColor indexed="64"/></patternFill></fill><fill><patternFill patternType="solid"><fgColor rgb="FFEDF5FE"/><bgColor indexed="64"/></patternFill></fill></fills>
<borders count="2"><border><left/><right/><top/><bottom/><diagonal/></border><border><left style="thin"><color rgb="FFC7D9EE"/></left><right style="thin"><color rgb="FFC7D9EE"/></right><top style="thin"><color rgb="FFC7D9EE"/></top><bottom style="thin"><color rgb="FFC7D9EE"/></bottom><diagonal/></border></borders>
<cellStyleXfs count="1"><xf numFmtId="0" fontId="0" fillId="0" borderId="0"/></cellStyleXfs>
<cellXfs count="7"><xf numFmtId="0" fontId="0" fillId="0" borderId="0" xfId="0"/><xf numFmtId="0" fontId="1" fillId="2" borderId="1" xfId="0" applyAlignment="1"><alignment horizontal="center" vertical="center" wrapText="1"/></xf><xf numFmtId="0" fontId="0" fillId="3" borderId="1" xfId="0" applyAlignment="1"><alignment horizontal="left" vertical="center"/></xf><xf numFmtId="164" fontId="0" fillId="3" borderId="1" xfId="0" applyNumberFormat="1" applyAlignment="1"><alignment horizontal="right" vertical="center"/></xf><xf numFmtId="165" fontId="0" fillId="3" borderId="1" xfId="0" applyNumberFormat="1" applyAlignment="1"><alignment horizontal="right" vertical="center"/></xf><xf numFmtId="0" fontId="2" fillId="0" borderId="0" xfId="0"/><xf numFmtId="0" fontId="2" fillId="3" borderId="1" xfId="0" applyAlignment="1"><alignment horizontal="center" vertical="center"/></xf></cellXfs>
<cellStyles count="1"><cellStyle name="Normal" xfId="0" builtinId="0"/></cellStyles></styleSheet>)";
    const QMap<QString,QByteArray> parts={
        {"[Content_Types].xml",R"(<?xml version="1.0" encoding="UTF-8"?><Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types"><Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/><Default Extension="xml" ContentType="application/xml"/><Override PartName="/xl/workbook.xml" ContentType="application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml"/><Override PartName="/xl/styles.xml" ContentType="application/vnd.openxmlformats-officedocument.spreadsheetml.styles+xml"/><Override PartName="/xl/worksheets/sheet1.xml" ContentType="application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml"/></Types>)"},
        {"_rels/.rels",R"(<?xml version="1.0" encoding="UTF-8"?><Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships"><Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument" Target="xl/workbook.xml"/></Relationships>)"},
        {"xl/workbook.xml",QStringLiteral("<?xml version=\"1.0\" encoding=\"UTF-8\"?><workbook xmlns=\"%1\" xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\"><bookViews><workbookView/></bookViews><sheets><sheet name=\"批量工资个税规划\" sheetId=\"1\" r:id=\"rId1\"/></sheets></workbook>").arg(ns).toUtf8()},
        {"xl/_rels/workbook.xml.rels",R"(<?xml version="1.0" encoding="UTF-8"?><Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships"><Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet" Target="worksheets/sheet1.xml"/><Relationship Id="rId2" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles" Target="styles.xml"/></Relationships>)"},
        {"xl/styles.xml",styles},{"xl/worksheets/sheet1.xml",sheet}};
    QByteArray bytes;QBuffer buffer(&bytes);buffer.open(QIODevice::WriteOnly);QZipWriter zip(&buffer);
    for(auto it=parts.constBegin();it!=parts.constEnd();++it)zip.addFile(it.key(),it.value());zip.close();
    if(zip.status()!=QZipWriter::NoError){if(error)*error=QStringLiteral("无法生成 Excel 工作簿。");return {};}
    return bytes;
}
}
QByteArray BatchPlanningWorkbook::Template(QString* error){return Package(nullptr,error);}
QByteArray BatchPlanningWorkbook::Result(const SmartTaxResult& result,QString* error){return Package(&result,error);}
