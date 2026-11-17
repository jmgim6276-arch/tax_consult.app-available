#pragma once

#include <QList>
#include <QString>

struct SocialContributionRate
{
    bool employeeKnown = true;
    bool employerKnown = true;
    bool employeeApplicable = false;
    bool employerApplicable = false;
    double employee = 0;
    double employer = 0;
};

struct SocialContributionRules
{
    QString regionId;
    QString regionName;
    QString sourceFingerprint;
    QString effectiveFrom;
    QString effectiveTo;
    QString reviewStatus;
    int version = 0;
    double socialMin = 0, socialMax = 0, housingMin = 0, housingMax = 0;
    bool socialReferenceKnown = true;
    bool housingReferenceKnown = true;
    QString sourceDescription;
    bool ReadyToCalculate() const;
    // Reference limits remain separate from the values confirmed by the customer.
    bool useActualBases = false;
    bool hasPlanningDefaults = false;
    double actualSocialBase = 0, actualHousingBase = 0;
    SocialContributionRate rates[7];
    bool IsValid() const;
};

struct SocialContributionResult
{
    bool valid = false;
    qint64 socialBaseCents = 0, housingBaseCents = 0;
    qint64 employee[7] = {}, employer[7] = {};
    qint64 employeeSocial = 0, employeeHousing = 0, employerTotal = 0;
};

class SocialContribution
{
public:
    static QString DataPath();
    static bool Load(QList<SocialContributionRules>* regions, QString* error);
    static bool IsCurrent(const SocialContributionRules& selected, QString* error);
    static SocialContributionResult Calculate(const SocialContributionRules& rules, double monthlySalaryYuan);
    static QString ItemKey(int index);
    static QString ItemName(int index);
};
