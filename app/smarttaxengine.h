#ifndef SMARTTAXENGINE_H
#define SMARTTAXENGINE_H

#include <QList>
#include <QMap>
#include <QStringList>
#include "socialcontribution.h"
#include "deductionitems.h"

struct SmartTaxField
{
    enum Kind { Money, Number, Choice, Date };
    QString id, label, hint;
    Kind kind;
    double minimum, maximum, defaultValue;
    bool hasDefault;
    bool integer = false;
    QStringList options;
    QList<double> optionValues;
};

struct SmartTaxScenario
{
    QString id, category, title, description, basis, source;
    QList<SmartTaxField> fields;
    QList<SmartTaxField> recordColumns;
};

struct SmartTaxRequest
{
    QString scenarioId;
    // Monetary fields are in the selected unit. Rates are percentage points.
    enum Unit { Yuan, TenThousandYuan };
    Unit unit = Yuan;
    QMap<QString, double> values;
    bool hasSocialRules = false;
    bool requireSocialConfirmation = false; // Annual Qt entry points; legacy oracle callers stay available.
    SocialContributionRules socialRules;
    DeductionSnapshot deductions;
    struct Shareholder {
        int type = 0; // natural person, limited company, sole proprietorship, partnership
        double share = 0; // percentage points, exactly two decimal places
        bool generalPartner = false;
        int slotIndex = -1; // zero-based visual slot; -1 keeps legacy sequential report numbering
    };
    QList<Shareholder> shareholders;
    QList<QMap<QString,double>> records;
    QStringList recordNames;
};

struct SmartTaxRow
{
    QString id, label, explanation;
    double value;
    bool percent = false;
};

struct BatchPlanningRowResult
{
    double monthlySalary = 0;
    double annualBonus = 0;
    double tax = 0;
    double burdenPercent = 0;
    double net = 0;
};

struct SmartTaxResult
{
    bool ok = false;
    QString error, errorField, title, conclusion, basis, source;
    QStringList notes;
    QList<SmartTaxRow> rows;
    // Immutable, normalized inputs make a saved result independently reviewable.
    QMap<QString, double> inputsInYuan;
    QList<QMap<QString,double>> recordsInYuan;
    QStringList recordNames;
    QString reportHtml; // Full historical report; empty for numerical scenarios.
    QString detailHtml; // Original active calculation explanation, including all branches.
    double invoiceUpliftPercent = 0; // Same rounded rate shown by the historical calculator.
    QString contributionRegion;
    int contributionVersion = 0;
    int deductionVersion = 0;
    QList<BatchPlanningRowResult> batchRows; // Same order as immutable recordsInYuan.
    // Exact historical per-shareholder table for capital-reduction results, including totals.
    QList<QStringList> capitalReductionTable;
};

class SmartTaxEngine
{
public:
    static QList<SmartTaxScenario> Scenarios();
    static SmartTaxResult Calculate(const SmartTaxRequest& request);
    static int RecordLimit(const QString& scenarioId);
};

#endif
