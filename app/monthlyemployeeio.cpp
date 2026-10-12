#include "monthlyemployeeio.h"
#include "calamineprocessworkbookreader.h"
#include <QBuffer>
#include <QFileInfo>
#include <QXmlStreamWriter>
#include <QtGui/private/qzipwriter_p.h>
#include <cmath>

namespace MonthlyEmployeeIo {
namespace {
QString Key(QString text)
{
    text.remove(' ');text.remove('\n');text.remove('\r');text.remove(QChar(0x3000));
    return text.trimmed();
}
QStringList Aliases(int column)
{
    static const QList<QStringList> aliases={
        {QStringLiteral("姓名")},
        {QStringLiteral("累计收入")},
        {QStringLiteral("累计减除费用")},
        {QStringLiteral("累计专项扣除")},
        {QStringLiteral("累计附加扣除"),QStringLiteral("累计专项附加扣除")},
        {QStringLiteral("累计已缴税额"),QStringLiteral("累计已缴税款"),QStringLiteral("累计已预扣预缴税额")},
        {QStringLiteral("发放工资")},
        {QStringLiteral("到手工资")},
        {QStringLiteral("社保"),QStringLiteral("社会保险费")},
        {QStringLiteral("公积金"),QStringLiteral("住房公积金")},
        {QStringLiteral("附加扣除"),QStringLiteral("专项附加扣除合计")},
        {QStringLiteral("本期应缴税额")}
    };
    return aliases.value(column);
}
QString Text(const FinancialWorksheet& sheet,int row,int column)
{
    if(column<0)return {};
    return sheet.cellType(row,column)==FinancialCellNumber?
        QString::number(sheet.readNumber(row,column),'g',17):sheet.readText(row,column).trimmed();
}
bool ReadAmount(const FinancialWorksheet& sheet,int row,int column,qint64& value)
{
    if(column<0)return false;
    if(sheet.cellType(row,column)==FinancialCellNumber) {
        const double number=sheet.readNumber(row,column);
        if(!std::isfinite(number) || number<0 || number>1000000000.0 ||
           std::abs(number*100-std::round(number*100))>0.0001)return false;
        value=qint64(std::llround(number*100));return true;
    }
    return MonthlyEmployeePayroll::ParseMoney(Text(sheet,row,column),value);
}
bool ParseSheet(const FinancialWorksheet& sheet,QList<MonthlyEmployeePayroll::Input>& inputs,QString& error,bool& matched)
{
    int header=-1;QList<int> columns;
    for(int row=0;row<qMin(40,sheet.lastRow());++row) {
        QList<int> found;bool complete=true;
        for(int target=0;target<12;++target) {
            int column=-1;
            for(int col=0;col<sheet.lastColumn();++col) {
                QString name=Key(sheet.readText(row,col));
                if(!Aliases(target).contains(name) && row>0 && name.isEmpty())name=Key(sheet.readText(row-1,col));
                if(Aliases(target).contains(name)) {
                    if(column>=0){error=QStringLiteral("表头重复：%1。请保留唯一列。").arg(Headers()[target]);matched=true;return false;}
                    column=col;
                }
            }
            // Wages and tax can be absent from a prior-period declaration file.
            if(column<0 && target!=6 && target!=7 && target!=11)complete=false;
            found<<column;
        }
        if(complete){header=row;columns=found;break;}
    }
    if(header<0)return false;
    matched=true;
    for(int row=0;row<=header;++row)for(int col=0;col<sheet.lastColumn();++col)
        if(sheet.readText(row,col).contains(QStringLiteral("万元"))) {
            error=QStringLiteral("本页导入金额单位为元；文件标为万元，请先换算后导入。");return false;
        }
    const QStringList unsupported={QStringLiteral("累计免税收入"),QStringLiteral("累计其他扣除"),
        QStringLiteral("累计其他依法扣除"),QStringLiteral("累计减免税额"),QStringLiteral("减免税额")};
    for(int row=header+1;row<sheet.lastRow();++row) {
        const QString name=Text(sheet,row,columns[0]);
        bool hasData=!name.isEmpty();
        for(int target=1;target<11;++target)hasData=hasData || !Text(sheet,row,columns[target]).isEmpty();
        if(!hasData)continue;
        if(name.isEmpty() || name.size()>100){error=QStringLiteral("第 %1 行姓名缺失或过长。").arg(row+1);return false;}
        for(int col=0;col<sheet.lastColumn();++col) {
            const QString label=Key(sheet.readText(header,col));
            if(!unsupported.contains(label) || Text(sheet,row,col).isEmpty())continue;
            qint64 amount=0;
            if(!ReadAmount(sheet,row,col,amount) || amount!=0){error=QStringLiteral("第 %1 行含非零或无效的“%2”；12列表不包含该扣除，请先核对口径，不能忽略后计算。").arg(row+1).arg(label);return false;}
        }
        MonthlyEmployeePayroll::Input input;input.name=name;
        qint64* fields[]={nullptr,&input.priorGross,&input.basic,&input.priorSocial,&input.priorSpecial,&input.priorPaid,
                         nullptr,nullptr,&input.social,&input.fund,&input.special};
        for(int target=1;target<11;++target)if(fields[target] && !ReadAmount(sheet,row,columns[target],*fields[target])) {
            error=QStringLiteral("第 %1 行“%2”须明确填写非负金额，最多两位小数；无金额填0。").arg(row+1).arg(Headers()[target]);return false;
        }
        const QString gross=Text(sheet,row,columns[6]),net=Text(sheet,row,columns[7]);
        if(!gross.isEmpty() && !net.isEmpty()) {
            error=QStringLiteral("第 %1 行同时填写发放工资和到手工资；请选择一个输入方向，清空另一列再导入。").arg(row+1);return false;
        }
        if(!gross.isEmpty() || !net.isEmpty()) {
            input.netToGross=gross.isEmpty();
            if(!ReadAmount(sheet,row,columns[input.netToGross?7:6],input.amount)) {
                error=QStringLiteral("第 %1 行工资金额无效。").arg(row+1);return false;
            }
        } else input.amount=-1; // Imported history awaits this period's wage input.
        if(input.basic>6000000){error=QStringLiteral("第 %1 行累计减除费用超过60000元，请核对年度。").arg(row+1);return false;}
        inputs<<input;
        if(inputs.size()>200){error=QStringLiteral("一次最多导入200位员工；原数据未改变。");return false;}
    }
    if(inputs.isEmpty()){error=QStringLiteral("表内没有员工记录；原数据未改变。");return false;}
    return true;
}
QByteArray SheetXml(const QList<MonthlyEmployeePayroll::Input>& inputs,const MonthlyEmployeePayroll::Result* result,
                    MonthlyEmployeePayroll::BasicMode mode)
{
    QByteArray bytes;QXmlStreamWriter xml(&bytes);xml.writeStartDocument();
    xml.writeStartElement("worksheet");xml.writeDefaultNamespace("http://schemas.openxmlformats.org/spreadsheetml/2006/main");
    xml.writeStartElement("sheetData");
    auto cell=[&](int row,int col,const QString& text,bool number){
        xml.writeStartElement("c");xml.writeAttribute("r",QString(QChar('A'+col))+QString::number(row));
        if(number){xml.writeAttribute("s","1");xml.writeTextElement("v",text);}
        else {xml.writeAttribute("t","inlineStr");xml.writeStartElement("is");xml.writeTextElement("t",text);xml.writeEndElement();}
        xml.writeEndElement();
    };
    xml.writeStartElement("row");xml.writeAttribute("r","1");
    cell(1,0,QStringLiteral("逐月工资测算；金额单位：元；%1；居民个人、同一单位、同一年度；非申报凭证。")
        .arg(mode==MonthlyEmployeePayroll::PriorPeriodBasic?QStringLiteral("累计为上期数据，本期减除费用增加5000元（全年最多60000元）"):
             QStringLiteral("累计减除费用填本期累计值")),false);xml.writeEndElement();
    xml.writeStartElement("row");xml.writeAttribute("r","2");
    for(int col=0;col<12;++col)cell(2,col,Headers()[col],false);xml.writeEndElement();
    for(int i=0;i<inputs.size();++i) {
        const auto& input=inputs[i];QStringList values={input.name,MonthlyEmployeePayroll::Money(input.priorGross),
            MonthlyEmployeePayroll::Money(input.basic),MonthlyEmployeePayroll::Money(input.priorSocial),
            MonthlyEmployeePayroll::Money(input.priorSpecial),MonthlyEmployeePayroll::Money(input.priorPaid),
            input.amount<0?QString():!input.netToGross?MonthlyEmployeePayroll::Money(input.amount):QString(),
            input.amount<0?QString():input.netToGross?MonthlyEmployeePayroll::Money(input.amount):QString(),
            MonthlyEmployeePayroll::Money(input.social),MonthlyEmployeePayroll::Money(input.fund),MonthlyEmployeePayroll::Money(input.special),QString()};
        if(result) {const auto& row=result->rows[i];values[6]=MonthlyEmployeePayroll::Money(row.gross);
            values[7]=MonthlyEmployeePayroll::Money(row.net);values[11]=MonthlyEmployeePayroll::Money(row.tax);}
        xml.writeStartElement("row");xml.writeAttribute("r",QString::number(i+3));
        for(int col=0;col<12;++col)if(!values[col].isEmpty())cell(i+3,col,values[col],col!=0);
        xml.writeEndElement();
    }
    xml.writeEndElement();xml.writeEndElement();xml.writeEndDocument();return bytes;
}
}
QStringList Headers()
{
    return {QStringLiteral("姓名"),QStringLiteral("累计收入"),QStringLiteral("累计减除费用"),QStringLiteral("累计专项扣除"),
        QStringLiteral("累计附加扣除"),QStringLiteral("累计已缴税额"),QStringLiteral("发放工资"),QStringLiteral("到手工资"),
        QStringLiteral("社保"),QStringLiteral("公积金"),QStringLiteral("附加扣除"),QStringLiteral("本期应缴税额")};
}
bool ReadWorkbook(const FinancialWorkbook& workbook,QList<MonthlyEmployeePayroll::Input>& inputs,QString& error)
{
    error.clear();QList<MonthlyEmployeePayroll::Input> selected;int matches=0;
    for(int index=0;index<workbook.SheetCount();++index) {
        QList<MonthlyEmployeePayroll::Input> parsed;bool matched=false;
        const bool ok=ParseSheet(*workbook.SheetAt(index),parsed,error,matched);
        if(matched && !ok)return false;
        if(ok){selected=parsed;++matches;}
    }
    if(matches!=1){error=matches>1?QStringLiteral("多个工作表均符合表头，无法唯一确定；请只保留一个待导入工作表。"):
        QStringLiteral("未找到完整表头：姓名、五项累计数据及社保、公积金、附加扣除。请使用本页12列表头，金额按元；原扣缴端列名不同需先核对。 ");return false;}
    inputs=selected;return true;
}
bool Read(const QString& path,QList<MonthlyEmployeePayroll::Input>& inputs,QString& error)
{
    if(QFileInfo(path).suffix().compare("xls",Qt::CaseInsensitive)!=0 &&
       QFileInfo(path).suffix().compare("xlsx",Qt::CaseInsensitive)!=0) {
        error=QStringLiteral("请选择 Excel .xls 或 .xlsx 文件。");return false;
    }
    FinancialWorkbook workbook;CalamineProcessWorkbookReader reader;
    return reader.Read(path,workbook,error) && ReadWorkbook(workbook,inputs,error);
}
QByteArray Workbook(const QList<MonthlyEmployeePayroll::Input>& inputs,const MonthlyEmployeePayroll::Result* result,
                    MonthlyEmployeePayroll::BasicMode mode,QString* error)
{
    if(error)error->clear();
    if(inputs.size()>200 || (result && (!result->ok || result->rows.size()!=inputs.size()))) {
        if(error)*error=QStringLiteral("当前数据没有完整有效结果，请重新测算。");return {};
    }
    const QMap<QString,QByteArray> parts={
        {"[Content_Types].xml",QByteArray("<?xml version=\"1.0\" encoding=\"UTF-8\"?><Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\"><Default Extension=\"rels\" ContentType=\"application/vnd.openxmlformats-package.relationships+xml\"/><Default Extension=\"xml\" ContentType=\"application/xml\"/><Override PartName=\"/xl/workbook.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml\"/><Override PartName=\"/xl/worksheets/sheet1.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml\"/><Override PartName=\"/xl/styles.xml\" ContentType=\"application/vnd.openxmlformats-officedocument.spreadsheetml.styles+xml\"/></Types>")},
        {"_rels/.rels",QByteArray("<?xml version=\"1.0\"?><Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\"><Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument\" Target=\"xl/workbook.xml\"/></Relationships>")},
        {"xl/workbook.xml",QByteArray("<?xml version=\"1.0\" encoding=\"UTF-8\"?><workbook xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\" xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\"><sheets><sheet name=\"")+QStringLiteral("逐月工资").toUtf8()+QByteArray("\" sheetId=\"1\" r:id=\"rId1\"/></sheets></workbook>")},
        {"xl/_rels/workbook.xml.rels",QByteArray("<?xml version=\"1.0\"?><Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\"><Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet\" Target=\"worksheets/sheet1.xml\"/><Relationship Id=\"rId2\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles\" Target=\"styles.xml\"/></Relationships>")},
        {"xl/styles.xml",QByteArray("<?xml version=\"1.0\"?><styleSheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\"><fonts count=\"1\"><font><sz val=\"11\"/><name val=\"Microsoft YaHei\"/></font></fonts><fills count=\"2\"><fill><patternFill patternType=\"none\"/></fill><fill><patternFill patternType=\"gray125\"/></fill></fills><borders count=\"1\"><border/></borders><cellStyleXfs count=\"1\"><xf/></cellStyleXfs><cellXfs count=\"2\"><xf/><xf numFmtId=\"2\" applyNumberFormat=\"1\"/></cellXfs></styleSheet>")},
        {"xl/worksheets/sheet1.xml",SheetXml(inputs,result,mode)}
    };
    QByteArray bytes;QBuffer buffer(&bytes);buffer.open(QIODevice::WriteOnly);QZipWriter zip(&buffer);
    for(auto it=parts.begin();it!=parts.end();++it)zip.addFile(it.key(),it.value());zip.close();
    if(zip.status()!=QZipWriter::NoError){if(error)*error=QStringLiteral("无法生成Excel工作簿。");return {};}
    return bytes;
}
QString Html(const MonthlyEmployeePayroll::Result& result,MonthlyEmployeePayroll::BasicMode mode)
{
    if(!result.ok)return {};
    QString html=QStringLiteral("<!doctype html><html><head><meta charset='utf-8'><title>逐月工资测算</title></head><body><h2>逐月工资测算（元）</h2><p>%1</p><table border='1'><tr>")
        .arg(mode==MonthlyEmployeePayroll::PriorPeriodBasic?QStringLiteral("上期累计；本期减除费用增加5000元，全年累计最多60000元。"):
             QStringLiteral("累计减除费用直接按本期累计填写。"));
    for(const auto& name:Headers())html+="<th>"+name+"</th>";html+="</tr>";
    for(const auto& row:result.rows) {
        const auto& input=row.input;
        html+="<tr><td>"+input.name.toHtmlEscaped()+"</td>";
        for(qint64 value:{input.priorGross,input.basic,input.priorSocial,input.priorSpecial,input.priorPaid,
                         row.gross,row.net,input.social,input.fund,input.special,row.tax})html+="<td>"+MonthlyEmployeePayroll::Money(value)+"</td>";
        html+="</tr>";
    }
    return html+QStringLiteral("</table><p>发放合计 %1；到手合计 %2；本期预扣合计 %3。</p><p>居民个人、同一单位、同一年度；累计余额为负不在本期退税。此测算单不是申报凭证。</p></body></html>")
        .arg(MonthlyEmployeePayroll::Money(result.gross),MonthlyEmployeePayroll::Money(result.net),MonthlyEmployeePayroll::Money(result.tax));
}
}
