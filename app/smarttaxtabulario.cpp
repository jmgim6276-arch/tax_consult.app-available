#include "customermessage.h"
#include "smarttaxtabulario.h"
#include "calamineprocessworkbookreader.h"
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QTextDocument>
#include <QTextTable>
#include <QTextFrame>
#include <cmath>
namespace {
QString Escape(QString text)
{
    // Spreadsheet applications must display source explanations as text.
    if(!text.isEmpty() && QString("=+@-").contains(text[0]) && !QRegularExpression("^-?[0-9]+(?:\\.[0-9]+)?%?$").match(text).hasMatch())text.prepend('\'');
    return '"'+text.replace("\"","\"\"")+'"';
}
QString Key(QString s){return s.remove(QRegularExpression(QStringLiteral("[\\s（）()]|必填|选填|元")));}
QStringList Aliases(const SmartTaxField& f)
{
    QStringList names={f.id,f.label};
    const QMap<QString,QString> aliases={{"gross",QStringLiteral("税前年总收入|年收入|全年税前总收入")},{"social",QStringLiteral("每月社保个人承担金额")},{"fund",QStringLiteral("每月公积金个人承担金额")},{"special",QStringLiteral("每月专项附加扣除总额")},{"ownerType",QStringLiteral("身份")},{"investment",QStringLiteral("投资金额")},{"paid",QStringLiteral("实缴金额")},{"reduction",QStringLiteral("减资金额")},{"received",QStringLiteral("到手金额")}};
    names.append(aliases.value(f.id).split('|'));for(QString& name:names)name=Key(name);names.removeAll(QString());return names;
}
bool Csv(const QByteArray& bytes,QList<QStringList>& rows,QString& error)
{
    QString text=QString::fromUtf8(bytes);if(text.startsWith(QChar(0xFEFF)))text.remove(0,1);
    if(text.contains(QChar::ReplacementCharacter)){error=QStringLiteral("CSV 请保存为 UTF-8 编码。");return false;}
    QString cell;QStringList row;bool quoted=false,closed=false;
    for(int i=0;i<text.size();++i){const QChar ch=text[i];
        if(quoted){if(ch=='"'){if(i+1<text.size() && text[i+1]=='"'){cell+='"';++i;}else{quoted=false;closed=true;}}else cell+=ch;continue;}
        if(ch==',' || ch=='\n' || ch=='\r'){row<<cell;cell.clear();closed=false;if(ch!=','){rows<<row;row.clear();if(ch=='\r' && i+1<text.size() && text[i+1]=='\n')++i;}continue;}
        if(ch=='"' && cell.isEmpty() && !closed){quoted=true;continue;}
        if(closed || ch=='"'){error=QStringLiteral("CSV 引号或分隔格式无效。");return false;}cell+=ch;
    }
    if(quoted){error=QStringLiteral("CSV 引号未闭合。");return false;}
    if(!cell.isEmpty() || !row.isEmpty()){row<<cell;rows<<row;}return true;
}
bool Convert(const QList<QStringList>& rows,const SmartTaxScenario& scenario,QList<QMap<QString,double>>& records,QStringList& names,QString& error,bool* matchedHeader=nullptr)
{
    if(matchedHeader)*matchedHeader=false;
    int header=-1;QList<int> columns;
    for(int r=0;r<qMin(20,rows.size());++r){QList<int> found;bool complete=true;for(const auto& f:scenario.recordColumns){const auto aliases=Aliases(f);int index=-1;for(int c=0;c<rows[r].size();++c)if(aliases.contains(Key(rows[r][c]))){if(index>=0){complete=false;break;}index=c;}if(index<0)complete=false;found<<index;}if(complete){header=r;columns=found;break;}}
    if(header<0){error=QStringLiteral("未找到完整且无重复的输入表头。请使用本页模板或批量工资／减资模板；导入金额单位固定为元。");return false;}
    if(matchedHeader)*matchedHeader=true;
    for(int row=0;row<=header;++row)for(const QString& cell:rows[row])if(cell.contains(QStringLiteral("万元"))){error=QStringLiteral("输入表标注为万元；请先换算为元后导入。");return false;}
    QList<QMap<QString,double>> parsed;QStringList parsedNames;int nameColumn=-1;for(int c=0;c<rows[header].size();++c)if(QStringList{QStringLiteral("name"),QStringLiteral("\u59d3\u540d"),QStringLiteral("\u540d\u79f0")}.contains(Key(rows[header][c])))nameColumn=c;
    for(int row=header+1;row<rows.size();++row){bool any=false;for(int column:columns)any=any || !rows[row].value(column).trimmed().isEmpty();
        if(scenario.id=="batch-planning")any=any || !rows[row].value(nameColumn).trimmed().isEmpty();
        if(!any)continue;
        QMap<QString,double> record;
        for(int c=0;c<columns.size();++c){const auto& f=scenario.recordColumns[c];QString text=rows[row].value(columns[c]).trimmed();double value=0;bool valid=true;
            if(scenario.id=="monthly-payroll" && text.isEmpty()){error=QStringLiteral("第 %1 行“%2”缺项；无金额请明确填 0。").arg(row+1).arg(f.label);return false;}
            if(f.kind==SmartTaxField::Choice){int option=f.options.indexOf(text);if(option>=0)value=f.optionValues[option];else value=text.toDouble(&valid);valid=valid && f.optionValues.contains(value);}
            else if(!text.isEmpty())value=text.toDouble(&valid);
            if(scenario.id=="batch-planning" && f.id=="gross")valid=valid && !text.isEmpty() && value>0 && value<=f.maximum;
            valid=valid && std::isfinite(value) && value>=f.minimum && value<=f.maximum;
            if(f.integer)valid=valid && value==std::floor(value);
            if(f.kind==SmartTaxField::Money)valid=valid && std::abs(value*100-std::round(value*100))<0.0001;
            if(!valid){error=QStringLiteral("第 %1 行“%2”无效，请检查数值、选项及金额小数位。").arg(row+1).arg(f.label);return false;}record[f.id]=value;
        }
        const QString name=rows[row].value(nameColumn);if(name.size()>100){error=QStringLiteral("第 %1 行名称超过 100 个字符。").arg(row+1);return false;}
        parsed<<record;parsedNames<<name;if(parsed.size()>SmartTaxEngine::RecordLimit(scenario.id)){error=QStringLiteral("导入行数超过当前场景限制（最多 %1 行）。").arg(SmartTaxEngine::RecordLimit(scenario.id));return false;}
    }
    if(parsed.isEmpty()){error=QStringLiteral("表格没有可导入的输入行。");return false;}records=parsed;names=parsedNames;return true;
}
void WriteTables(QTextFrame* frame,QString& csv)
{
    for(QTextFrame* child:frame->childFrames()){
        if(QTextTable* table=qobject_cast<QTextTable*>(child)){for(int r=0;r<table->rows();++r){QStringList cells;for(int c=0;c<table->columns();++c){const auto cell=table->cellAt(r,c);if(cell.row()!=r || cell.column()!=c){cells<<Escape(QString());continue;}QTextCursor cursor=cell.firstCursorPosition();cursor.setPosition(cell.lastCursorPosition().position(),QTextCursor::KeepAnchor);QString text=cursor.selectedText();text.replace(QChar(0x2029),'\n');cells<<Escape(text);}csv+=cells.join(',')+"\r\n";}csv+="\r\n";}
        else WriteTables(child,csv);
    }
}
}
bool SmartTaxTabularIo::Read(const QString& path,const SmartTaxScenario& scenario,QList<QMap<QString,double>>& records,QStringList& names,QString& error)
{
    if(scenario.recordColumns.isEmpty()){error=QStringLiteral("此场景没有可导入的人员或股东表。");return false;}
    if(QFileInfo(path).suffix().compare("csv",Qt::CaseInsensitive)==0){QFile file(path);if(!file.open(QIODevice::ReadOnly)){error=CustomerError::Read();return false;}if(file.size()>5*1024*1024){error=QStringLiteral("CSV 文件超过 5 MB。");return false;}QList<QStringList> rows;if(!Csv(file.readAll(),rows,error))return false;return Convert(rows,scenario,records,names,error);}
    FinancialWorkbook book;CalamineProcessWorkbookReader reader;if(!reader.Read(path,book,error))return false;
    QList<QMap<QString,double>> selected;QStringList selectedNames;int matched=0;
    for(int s=0;s<book.SheetCount();++s){const auto sheet=book.SheetAt(s);
        if(sheet->lastRow()>5000 || sheet->lastColumn()>64){error=QStringLiteral("输入表范围过大，请另存本次人员或股东数据后导入（最多 5,000 行、64 列）。");return false;}
        QList<QStringList> rows;for(int r=0;r<sheet->lastRow();++r){QStringList cells;for(int c=0;c<sheet->lastColumn();++c)cells<<sheet->readText(r,c);rows<<cells;}
        QList<QMap<QString,double>> candidate;QString message;QStringList candidateNames;bool matchedHeader=false;
        if(Convert(rows,scenario,candidate,candidateNames,message,&matchedHeader)){selected=candidate;selectedNames=candidateNames;++matched;}
        else if(scenario.id=="batch-planning" && matchedHeader){error=QStringLiteral("工作表“%1”：%2").arg(sheet->Name(),message);return false;}
        else if(matched==0)error=message;}
    if(matched>1){error=QStringLiteral("多个工作表都包含可导入数据，请仅保留本次要导入的一张表。");return false;}if(matched==0)return false;records=selected;names=selectedNames;error.clear();return true;
}
QByteArray SmartTaxTabularIo::Template(const SmartTaxScenario& scenario)
{
    QStringList headers={Escape(QStringLiteral("\u59d3\u540d"))},values={Escape(QString())};for(const auto& f:scenario.recordColumns){headers<<Escape(f.label);values<<Escape(f.kind==SmartTaxField::Choice?f.options.value(f.optionValues.indexOf(f.defaultValue)):QString::number(f.defaultValue,'f',2));}
    return QByteArray::fromHex("efbbbf")+(headers.join(',')+"\r\n"+values.join(',')+"\r\n").toUtf8();
}
QByteArray SmartTaxTabularIo::ResultCsv(const QString& html)
{
    QTextDocument document;document.setHtml(html);QString csv;WriteTables(document.rootFrame(),csv);return QByteArray::fromHex("efbbbf")+csv.toUtf8();
}
