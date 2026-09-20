#ifndef FINANCIALVALUES_H
#define FINANCIALVALUES_H

#include <QString>
#include <QStringList>
#include <QVector>

// Evidence travels with the parsed statement. Legacy numeric fields remain
// unchanged; absent source data must never be inferred from their default zero.
enum class FinancialValueState { Present, MissingRow, Blank, Invalid, Untracked };
enum class FinancialUnitState { Known, Missing, Unknown, Conflicting };

struct FinancialAmountSource
{
    FinancialValueState state = FinancialValueState::Untracked;
    double value = 0.0;
    QString rawText;
    QString location;
};

struct FinancialValueRow
{
    QString key;
    QString label;
    QString originalItem;
    QString itemLocation;
    QString group;
    FinancialAmountSource current;
    FinancialAmountSource comparison;
};

struct FinancialStatementValues
{
    QString statement;
    QString fileName;
    QString sheetName;
    QString period;
    QString currentColumn;
    QString comparisonColumn;
    QString unit;
    QString rawUnit;
    QString unitLocation;
    FinancialUnitState unitState = FinancialUnitState::Missing;
    QVector<FinancialValueRow> rows;

    FinancialValueRow Row(const QString& key) const
    {
        for (const auto& row : rows) if (row.key == key) return row;
        FinancialValueRow missing;
        missing.key = key;
        return missing; // Untracked is distinct from a proven missing row.
    }

    QString Reason(const FinancialAmountSource& amount) const
    {
        QStringList reasons;
        if (amount.state == FinancialValueState::MissingRow) reasons << QStringLiteral("源表未识别到该项目行");
        if (amount.state == FinancialValueState::Blank) reasons << QStringLiteral("源金额单元格为空白");
        if (amount.state == FinancialValueState::Invalid) reasons << QStringLiteral("源数据不是有效金额");
        if (amount.state == FinancialValueState::Untracked) reasons << QStringLiteral("缺少金额来源记录");
        if (unitState == FinancialUnitState::Missing) reasons << QStringLiteral("源表未声明金额单位");
        if (unitState == FinancialUnitState::Unknown) reasons << QStringLiteral("源表金额单位未识别：%1").arg(rawUnit);
        if (unitState == FinancialUnitState::Conflicting) reasons << QStringLiteral("源表金额单位声明冲突：%1").arg(rawUnit);
        return reasons.join(QStringLiteral("；"));
    }

    QString SourceText(const FinancialValueRow& row, bool current = true) const
    {
        const auto& amount = current ? row.current : row.comparison;
        QStringList parts;
        parts << statement << period << (current ? currentColumn : comparisonColumn)
              << (row.originalItem.isEmpty() ? row.label : row.originalItem)
              << (unitState == FinancialUnitState::Known ? unit : rawUnit);
        if (!fileName.isEmpty()) parts << fileName;
        if (!sheetName.isEmpty()) parts << sheetName;
        if (!amount.location.isEmpty()) parts << amount.location;
        else if (!row.itemLocation.isEmpty()) parts << QStringLiteral("项目位置：%1").arg(row.itemLocation);
        parts.removeAll(QString());
        return parts.join(QStringLiteral(" / "));
    }
};

#endif
