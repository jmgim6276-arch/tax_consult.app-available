#include "closurebalanceimport.h"
#include <QRegularExpression>
#include <QStringList>
#include <cmath>
namespace {
QString Key(QString text){return text.remove(QRegularExpression(QStringLiteral("[\\s：:（）()]")));}
}
QMap<QString,QPoint> ClosureBalanceImport::Suggest(const FinancialWorksheet& sheet)
{
    const QMap<QString,QStringList> labels={
        {"cash",{QStringLiteral("货币资金")}},{"receivables",{QStringLiteral("应收账款")}},{"inventory",{QStringLiteral("存货")}},
        {"fixedAssets",{QStringLiteral("固定资产净值"),QStringLiteral("固定资产净额"),QStringLiteral("固定资产账面价值"),QStringLiteral("固定资产")}},
        {"intangibles",{QStringLiteral("无形资产")}},{"otherReceivables",{QStringLiteral("其他应收款")}},{"shortLoans",{QStringLiteral("短期借款")}},{"longLoans",{QStringLiteral("长期借款")}},
        {"payables",{QStringLiteral("应付账款")}},{"payroll",{QStringLiteral("应付职工薪酬")}},{"taxPayable",{QStringLiteral("应交税费"),QStringLiteral("应交税金")}},
        {"otherPayables",{QStringLiteral("其他应付款")}},{"capital",{QStringLiteral("实收资本"),QStringLiteral("实收资本或股本"),QStringLiteral("股本")}},
        {"capitalReserve",{QStringLiteral("资本公积")}},{"surplusReserve",{QStringLiteral("盈余公积")}},{"retainedProfit",{QStringLiteral("未分配利润")}},
        {"totalAssets",{QStringLiteral("资产总计"),QStringLiteral("资产合计")}},{"totalLiabilities",{QStringLiteral("负债合计")}}};
    QMap<QString,QList<QPoint>> matches;
    for(int row=0;row<sheet.lastRow();++row)for(int col=0;col<sheet.lastColumn();++col){
        const QString label=Key(sheet.readText(row,col));if(label.isEmpty())continue;
        QString id;for(auto it=labels.begin();it!=labels.end();++it)if(it.value().contains(label)){id=it.key();break;}
        if(id.isEmpty())continue;
        // Only an explicit closing-balance header can suggest a source. Never guess from numeric order.
        for(int valueCol=col+1;valueCol<qMin(col+5,sheet.lastColumn());++valueCol){
            const QString intervening=Key(sheet.readText(row,valueCol));
            bool nextLabel=false;for(auto it=labels.begin();it!=labels.end();++it)if(it.value().contains(intervening)){nextLabel=true;break;}
            if(nextLabel)break;
            bool closing=false;
            for(int header=qMax(0,row-25);header<row;++header){
                const QString text=Key(sheet.readText(header,valueCol));
                if(QStringList{QStringLiteral("期末余额"),QStringLiteral("期末数"),QStringLiteral("年末余额"),QStringLiteral("年末数")}.contains(text)){closing=true;break;}
            }
            if(closing)matches[id]<<QPoint(valueCol,row);
        }
    }
    QMap<QString,QPoint> result;
    for(auto it=matches.begin();it!=matches.end();++it)if(it.value().size()==1)result[it.key()]=it.value().first();
    return result;
}
bool ClosureBalanceImport::Amount(const FinancialWorksheet& sheet,const QPoint& cell,double unit,double& yuan,QString& error)
{
    error.clear();
    if(unit!=1 && unit!=10000){error=QStringLiteral("请明确选择原表金额单位。");return false;}
    const int row=cell.y(),col=cell.x();
    if(row<0 || col<0 || row>=sheet.lastRow() || col>=sheet.lastColumn()){error=QStringLiteral("单元格不存在。");return false;}
    double value=0;
    if(sheet.cellType(row,col)==FinancialCellNumber)value=sheet.readNumber(row,col);
    else if(sheet.cellType(row,col)==FinancialCellText){
        QString text=sheet.readText(row,col).trimmed();
        // PDF workers expose text. Empty, dash, malformed grouping and errors must not become zero.
        if(!QRegularExpression("^[+-]?(?:[0-9]+|[0-9]{1,3}(?:,[0-9]{3})+)(?:\\.[0-9]+)?$").match(text).hasMatch()){error=QStringLiteral("不是明确的数值；空白或横杠不能当作 0。");return false;}
        bool ok=false;value=text.remove(',').toDouble(&ok);if(!ok){error=QStringLiteral("金额格式无效。");return false;}
    }else{error=QStringLiteral("缺少数值或单元格有错误；请核对原表。");return false;}
    const double amount=value*unit;
    if(!std::isfinite(amount) || std::abs(amount)>10000000){error=QStringLiteral("金额超出本场景单科目 1,000 万元范围。");return false;}
    if(std::abs(amount*100-std::round(amount*100))>0.0001){error=QStringLiteral("换算后的金额需精确到分。");return false;}
    yuan=std::round(amount*100)/100;return true;
}
