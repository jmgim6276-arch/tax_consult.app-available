#include "closurebalanceimport.h"
#include <QRegularExpression>
#include <QSet>
#include <QStringList>
#include <cmath>
#include <limits>

namespace {
QString Key(QString text)
{
    text=text.normalized(QString::NormalizationForm_KC);
    text.remove(QRegularExpression(QStringLiteral("[\\s：:（）()]")));
    // PDF text can attach a neighbouring row number to an account label.
    text.remove(QRegularExpression(QStringLiteral("^[0-9]+[.、]?")));
    return text;
}
const QMap<QString,QStringList>& Labels()
{
    static const QMap<QString,QStringList> labels={
        {"cash",{QStringLiteral("货币资金")}},{"receivables",{QStringLiteral("应收账款"),QStringLiteral("应收账款净额")}},{"inventory",{QStringLiteral("存货")}},
        {"fixedAssets",{QStringLiteral("固定资产净值"),QStringLiteral("固定资产净额"),QStringLiteral("固定资产账面价值"),QStringLiteral("固定资产")}},
        {"intangibles",{QStringLiteral("无形资产净值"),QStringLiteral("无形资产净额"),QStringLiteral("无形资产")}},
        {"otherReceivables",{QStringLiteral("其他应收款")}},{"shortLoans",{QStringLiteral("短期借款")}},{"longLoans",{QStringLiteral("长期借款")}},
        {"payables",{QStringLiteral("应付账款")}},{"payroll",{QStringLiteral("应付职工薪酬"),QStringLiteral("应付工资")}},
        {"taxPayable",{QStringLiteral("应交税费"),QStringLiteral("应交税金")}},{"otherPayables",{QStringLiteral("其他应付款")}},
        {"capital",{QStringLiteral("实收资本"),QStringLiteral("实收资本或股本"),QStringLiteral("股本")}},
        {"capitalReserve",{QStringLiteral("资本公积")}},{"surplusReserve",{QStringLiteral("盈余公积")}},{"retainedProfit",{QStringLiteral("未分配利润")}},
        {"totalAssets",{QStringLiteral("资产总计"),QStringLiteral("资产合计")}},{"totalLiabilities",{QStringLiteral("负债合计"),QStringLiteral("负债总计")}}};
    return labels;
}
QString FieldId(const QString& text)
{
    for(auto it=Labels().cbegin();it!=Labels().cend();++it)if(it.value().contains(text))return it.key();
    return QString();
}
int HeaderRole(QString text)
{
    text.remove(QRegularExpression(QStringLiteral("(?:人民币)?(?:万元|元)$")));
    static const QStringList closing={QStringLiteral("期末余额"),QStringLiteral("期末数"),QStringLiteral("期末金额"),
        QStringLiteral("年末余额"),QStringLiteral("年末数"),QStringLiteral("年末金额"),QStringLiteral("本期期末余额"),
        QStringLiteral("本年期末余额"),QStringLiteral("本年末余额"),QStringLiteral("本月末余额"),QStringLiteral("期末"),QStringLiteral("年末")};
    static const QStringList opening={QStringLiteral("期初余额"),QStringLiteral("期初数"),QStringLiteral("期初金额"),
        QStringLiteral("年初余额"),QStringLiteral("年初数"),QStringLiteral("年初金额"),QStringLiteral("期初"),QStringLiteral("年初")};
    return closing.contains(text)?1:opening.contains(text)?-1:0;
}
struct Candidate {QPoint cell;int priority;};
struct SheetMapping {
    QMap<QString,QPoint> cells;
    QSet<QString> ambiguous,unresolved;
    bool balance=false,otherStatement=false;
};
SheetMapping MapSheet(const FinancialWorksheet& sheet)
{
    SheetMapping result;
    result.balance=Key(sheet.Name()).contains(QStringLiteral("资产负债"));
    result.otherStatement=Key(sheet.Name()).contains(QStringLiteral("利润表")) || Key(sheet.Name()).contains(QStringLiteral("现金流量"));
    QMap<QString,QList<Candidate>> candidates;
    QMap<int,int> headers;
    QSet<int> sectionColumns,rowNumberColumns;
    const bool pdf=sheet.Name().contains(QStringLiteral("-PDF-"));
    const QRegularExpression chinese(QStringLiteral("[\\x{4e00}-\\x{9fff}]"));
    for(int row=0;row<sheet.lastRow();++row) {
        for(int col=0;col<sheet.lastColumn();++col) {
            const QString text=Key(sheet.readText(row,col));
            if(row<15 && text.contains(QStringLiteral("资产负债表")))result.balance=true;
            const int role=HeaderRole(text);if(role)headers[col]=role;
            if(QStringList{QStringLiteral("资产"),QStringLiteral("负债与权益"),QStringLiteral("负债和所有者权益"),QStringLiteral("项目")}.contains(text))sectionColumns.insert(col);
            if(QStringList{QStringLiteral("行次"),QStringLiteral("行号"),QStringLiteral("序号"),QStringLiteral("附注")}.contains(text))rowNumberColumns.insert(col);
            // A narrow PDF column can print 行 and 次 on separate lines with
            // the period header between them. Its numeric row codes must never
            // supply a missing amount via the adjacent-column compensation.
            if(pdf && text==QStringLiteral("行"))
                for(int next=row+1;next<=qMin(row+2,sheet.lastRow()-1);++next)
                    if(Key(sheet.readText(next,col))==QStringLiteral("次"))rowNumberColumns.insert(col);
        }
        for(int col=0;col<sheet.lastColumn();++col) {
            const QString label=Key(sheet.readText(row,col)),id=FieldId(label);
            if(id.isEmpty())continue;
            bool found=false;
            // Explicit period headers work across indentation, row-number columns
            // and the bottom of long balance sheets; never infer from number order.
            for(int valueCol=col+1;valueCol<sheet.lastColumn();++valueCol) {
                if(found && (headers.value(valueCol)==-1 || sectionColumns.contains(valueCol)))break;
                if(headers.value(valueCol)==1) {
                    const int priority=(label.contains(QStringLiteral("净")) || label.contains(QStringLiteral("账面价值")))?1:0;
                    int sourceCol=valueCol;
                    // PDF text headers use a right edge while numeric cells use
                    // a centre. The same visual column can split into neighbours.
                    if(pdf && sheet.cellType(row,valueCol)==FinancialCellEmpty && valueCol-1>col &&
                        !headers.contains(valueCol-1) && !rowNumberColumns.contains(valueCol-1)) {
                        const int neighbour=valueCol-1;
                        const auto type=sheet.cellType(row,neighbour);
                        const bool hasAmount=type==FinancialCellNumber || type==FinancialCellError ||
                            (type==FinancialCellText && !sheet.readText(row,neighbour).trimmed().isEmpty() && !chinese.match(sheet.readText(row,neighbour)).hasMatch());
                        bool otherPeriod=false;
                        for(auto header=headers.cbegin();header!=headers.cend();++header)
                            if(header.key()!=valueCol && qAbs(header.key()-neighbour)<=1)otherPeriod=true;
                        if(hasAmount && !otherPeriod)sourceCol=neighbour;
                    }
                    candidates[id].append({QPoint(sourceCol,row),priority});found=true;
                } else if(headers.value(valueCol)==0 && chinese.match(sheet.readText(row,valueCol)).hasMatch()) {
                    break; // The other half of a double-sided balance sheet.
                }
            }
            if(!found)result.unresolved.insert(id);
        }
    }
    for(auto it=candidates.cbegin();it!=candidates.cend();++it) {
        int priority=0;for(const auto& candidate:it.value())priority=qMax(priority,candidate.priority);
        QList<QPoint> best;for(const auto& candidate:it.value())if(candidate.priority==priority)best.append(candidate.cell);
        if(best.size()==1)result.cells[it.key()]=best.first();else result.ambiguous.insert(it.key());
    }
    return result;
}
bool SourceUnit(const FinancialWorksheet& sheet,double& unit,QString& error)
{
    unit=1;QSet<QString> declared;
    const QRegularExpression pattern(QStringLiteral("(?:金额)?单位(?:人民币)?(万元|千元|百元|亿元|元)"));
    const QRegularExpression headerUnit(QStringLiteral("(?:人民币)?(万元|千元|百元|亿元|元)$"));
    // Use the same period-header vocabulary as MapSheet, including short
    // headers such as 期末(万元), and inspect all of the bounded worksheet.
    for(int row=0;row<sheet.lastRow();++row)for(int col=0;col<sheet.lastColumn();++col) {
        const QString text=Key(sheet.readText(row,col));
        const auto declaration=pattern.match(text);
        if(declaration.hasMatch())declared.insert(declaration.captured(1));
        const auto suffix=headerUnit.match(text);
        if(suffix.hasMatch() && HeaderRole(text.left(suffix.capturedStart()))!=0)
            declared.insert(suffix.captured(1));
    }
    if(declared.size()>1){error=QStringLiteral("原表包含不同金额单位，无法自动回填，请使用单位一致的资产负债表。");return false;}
    if(declared.contains(QStringLiteral("万元")))unit=10000;
    else if(!declared.isEmpty() && !declared.contains(QStringLiteral("元"))){error=QStringLiteral("原表金额单位不是元或万元，请使用明确单位的资产负债表。");return false;}
    return true;
}
}
QMap<QString,QPoint> ClosureBalanceImport::Suggest(const FinancialWorksheet& sheet)
{
    return MapSheet(sheet).cells;
}
bool ClosureBalanceImport::Amount(const FinancialWorksheet& sheet,const QPoint& cell,double unit,double& yuan,QString& error)
{
    error.clear();
    if(unit!=1 && unit!=10000){error=QStringLiteral("原表金额单位无效。");return false;}
    const int row=cell.y(),col=cell.x();
    if(row<0 || col<0 || row>=sheet.lastRow() || col>=sheet.lastColumn()){error=QStringLiteral("单元格不存在。");return false;}
    double value=0;
    if(sheet.cellType(row,col)==FinancialCellNumber)value=sheet.readNumber(row,col);
    else if(sheet.cellType(row,col)==FinancialCellText) {
        QString text=sheet.readText(row,col).normalized(QString::NormalizationForm_KC).trimmed();
        text.replace(QChar(0x2212),QLatin1Char('-'));
        if(!text.isEmpty() && !QRegularExpression(QStringLiteral("^[-—–]+$")).match(text).hasMatch()) {
            const bool negative=text.startsWith('(') && text.endsWith(')');
            if(negative)text=text.mid(1,text.size()-2).trimmed();
            text.remove(QRegularExpression(QStringLiteral("^[¥￥]\\s*")));
            if((negative && (text.startsWith('-') || text.startsWith('+'))) ||
                !QRegularExpression(QStringLiteral("^[+-]?(?:[0-9]+|[0-9]{1,3}(?:,[0-9]{3})+)(?:\\.[0-9]+)?$")).match(text).hasMatch()) {
                error=QStringLiteral("金额不是有效数字，请检查原表中的错误值或文字。");return false;
            }
            bool ok=false;value=text.remove(',').toDouble(&ok);if(!ok){error=QStringLiteral("金额格式无效。");return false;}
            if(negative)value=-value;
        }
    } else if(sheet.cellType(row,col)!=FinancialCellEmpty) {
        error=QStringLiteral("金额单元格有错误，无法自动回填。");return false;
    }
    const double amount=value*unit;
    // Check the original amount before rounding so an excessive source cannot
    // round back into range. Match the closure scene's existing Money ceiling.
    if(!std::isfinite(amount) || std::abs(amount)>1000000000){error=QStringLiteral("金额超出本场景单科目 10 亿元范围。");return false;}
    // The input form and historical report use yuan to cents. One ULP toward
    // the sign corrects binary half-cent representation (e.g. +/-1.005).
    const double cents=amount*100;
    yuan=std::round(std::nextafter(cents,std::copysign(std::numeric_limits<double>::infinity(),cents)))/100;
    if(yuan==0)yuan=0; // Do not display negative zero for a tiny credit balance.
    return true;
}
bool ClosureBalanceImport::Extract(const FinancialWorkbook& workbook,QMap<QString,double>& values,QString& error)
{
    values.clear();error.clear();QList<SheetMapping> sheets;bool hasNamedBalance=false;
    for(int i=0;i<workbook.SheetCount();++i) {
        const auto& sheet=*workbook.SheetAt(i);
        if(sheet.lastRow()>2000 || sheet.lastColumn()>100 || qint64(sheet.lastRow())*sheet.lastColumn()>50000) {
            error=QStringLiteral("报表超过自动识别范围，请使用独立资产负债表（2,000行、100列、50,000格以内）。");return false;
        }
        const auto mapping=MapSheet(sheet);sheets.append(mapping);
        if(mapping.balance && !mapping.otherStatement)hasNamedBalance=true;
    }
    QMap<QString,double> result;
    for(int i=0;i<sheets.size();++i) {
        const auto& mapping=sheets.at(i);
        if(mapping.otherStatement || (hasNamedBalance?!mapping.balance:mapping.cells.size()<2))continue;
        if(!mapping.ambiguous.isEmpty()){error=QStringLiteral("同一科目对应多个期末余额，无法自动确定，请使用单一期间的资产负债表。");return false;}
        for(const auto& id:mapping.unresolved)if(!mapping.cells.contains(id)) {
            error=QStringLiteral("部分科目未找到明确的期末金额列，请检查资产负债表的期末表头。");return false;
        }
        double unit=1;if(!SourceUnit(*workbook.SheetAt(i),unit,error))return false;
        for(auto it=mapping.cells.cbegin();it!=mapping.cells.cend();++it) {
            double amount=0;
            if(!Amount(*workbook.SheetAt(i),it.value(),unit,amount,error)) {
                error=Labels().value(it.key()).first()+QStringLiteral("：")+error;return false;
            }
            if(result.contains(it.key()) && result.value(it.key())!=amount) {
                error=QStringLiteral("多个资产负债表的期末余额不一致，请使用单一期间的资产负债表。");return false;
            }
            result[it.key()]=amount;
        }
    }
    if(result.isEmpty()){error=QStringLiteral("未识别到资产负债表的期末余额，请导入包含科目和期末表头的Excel或文本PDF。");return false;}
    for(auto it=Labels().cbegin();it!=Labels().cend();++it)if(!result.contains(it.key()))result[it.key()]=0;
    values=result;return true;
}
