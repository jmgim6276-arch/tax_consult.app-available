#pragma once
#include "smarttaxengine.h"
namespace SmartTaxRestoration {
QList<SmartTaxScenario> Scenarios();
bool Calculate(const QString& id, const QMap<QString,double>& values, const QList<QMap<QString,double>>& records, SmartTaxResult& result, const SocialContributionRules* socialRules = nullptr, const DeductionResult* deductions = nullptr);
void AddDetails(const QString& id, const QMap<QString,double>& values, SmartTaxResult& result);
}
