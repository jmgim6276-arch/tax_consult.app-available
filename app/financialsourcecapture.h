#ifndef FINANCIALSOURCECAPTURE_H
#define FINANCIALSOURCECAPTURE_H

#include "financialworkbook.h"
#include "financialvalues.h"
#include <QRegExp>
#include <QtGlobal>

namespace FinancialSourceCapture
{
inline FinancialStatementValues Statement(const FinancialWorksheet* sheet,
    const QString& statement, const QString& period, int titleRow,
    const QString& currentColumn, const QString& comparisonColumn)
{
    FinancialStatementValues result;
    result.statement=statement; result.period=period;
    result.fileName=sheet->SourceFileName(); result.sheetName=sheet->Name();
    result.currentColumn=currentColumn; result.comparisonColumn=comparisonColumn;
    QString seenUnit;
    for (int row=0; row<titleRow; ++row) for (int col=0; col<sheet->lastColumn(); ++col) {
        const QString raw=sheet->readText(row,col);
        QString value=raw;
        value.remove(QRegExp(QStringLiteral("\\s")));
        if (value.contains(QStringLiteral("编制单位"))) continue;
        if (value.startsWith(QStringLiteral("金额单位"))) value.remove(0,2);
        if (value.startsWith(QStringLiteral("单位"))) {
            value.remove(0,2);
            if (value.startsWith(':') || value.startsWith(QStringLiteral("："))) value.remove(0,1);
        } else if (value!=QStringLiteral("元") && value!=QStringLiteral("万元")
                   && !value.startsWith(QStringLiteral("人民币"))) continue;
        value.remove(QStringLiteral("人民币"));
        if (value==QStringLiteral("元至角分")) value=QStringLiteral("元");
        const bool known=value==QStringLiteral("元") || value==QStringLiteral("万元");
        const FinancialUnitState state=known ? FinancialUnitState::Known : FinancialUnitState::Unknown;
        if (result.unitState==FinancialUnitState::Missing) {
            seenUnit=value;
            result.unit=known ? value : QString(); result.unitState=state;
            result.rawUnit=raw; result.unitLocation=sheet->Location(row,col);
        } else if (seenUnit!=value) {
            result.unitState=FinancialUnitState::Conflicting;
            result.unit.clear(); result.rawUnit+=QStringLiteral("；")+raw;
            result.unitLocation+=QStringLiteral("；")+sheet->Location(row,col);
        }
    }
    return result;
}

inline FinancialAmountSource Amount(const FinancialWorksheet* sheet, int row, int column)
{
    FinancialAmountSource result;
    if (row<0) { result.state=FinancialValueState::MissingRow; return result; }
    if (column<0) return result;
    result.location=sheet->Location(row,column);
    result.rawText=sheet->readText(row,column);
    if (result.rawText.trimmed().isEmpty()) {
        result.state=FinancialValueState::Blank; return result;
    }
    const auto type=sheet->cellType(row,column);
    bool ok=false;
    QString normalized=result.rawText;
    normalized.remove(QRegExp(QStringLiteral("\\s"))).remove(',');
    if (type==FinancialCellNumber) {
        // Match the existing parser's numeric-cell precision, without changing it.
        result.value=QString::number(sheet->readNumber(row,column),'f',2).toDouble(&ok);
    } else if (type==FinancialCellText) result.value=normalized.toDouble(&ok);
    result.state=ok && qIsFinite(result.value) ? FinancialValueState::Present : FinancialValueState::Invalid;
    return result;
}

inline FinancialValueRow Row(const FinancialWorksheet* sheet, const QString& key,
    const QString& label, int row, int labelColumn, int currentColumn, int comparisonColumn)
{
    FinancialValueRow result;
    result.key=key; result.label=label;
    if (row>=0 && labelColumn>=0) {
        result.originalItem=sheet->readText(row,labelColumn);
        result.itemLocation=sheet->Location(row,labelColumn);
    }
    result.current=Amount(sheet,row,currentColumn);
    result.comparison=Amount(sheet,row,comparisonColumn);
    return result;
}
}

#endif
