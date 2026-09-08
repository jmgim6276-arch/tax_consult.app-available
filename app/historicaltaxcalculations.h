#ifndef HISTORICALTAXCALCULATIONS_H
#define HISTORICALTAXCALCULATIONS_H

// Internal compatibility functions. Public callers use SmartTaxEngine.
namespace HistoricalTaxCalculations {
double GetGZGS(double taxable);
double GetNZJGS(double bonus);
double GetCZGTH_GS(double taxable);
int GetLWBC_yjse(double gross, int region, double& taxable, double& expense,
                 double& vat, double& surcharge, double& tax, double surchargeFactor = 0.5);
bool GetGZOptgs(double salaryTaxable, double bonus, double& salaryTax,
               double& bonusTax, double& mergedTax, double& minimumTax, bool onlySeparate = false);
bool GetMingsGZNZJ(double gross, double deductions, int months, double& salary,
                  double& bonus, double& minimumTax, double& salaryTax);
void GetGZSL_KCS(double taxable, int& rate, int& deduction);
void GetNZJSL_KCS(double bonus, int& rate, int& deduction);
void GetLWBCSL_KCS(double taxable, int& rate, int& deduction);
void GetGTHSL_KCS(double taxable, int& rate, int& deduction);
}
#endif
