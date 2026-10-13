#pragma once
#include "smarttaxengine.h"
namespace MonthlyPayrollAdapter {
SmartTaxScenario Scenario();
void Calculate(const QMap<QString,double>& values,const QList<QMap<QString,double>>& records,SmartTaxResult& result);
}
