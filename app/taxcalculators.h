#ifndef TAXCALCULATORS_H
#define TAXCALCULATORS_H

class QString;

// Compatibility functions, not input validators. Amounts are in yuan.
// GetGZGS accepts annual taxable income AFTER deductions, not gross monthly salary.
// GetMingsGZNZJ requires months > 0 and bounded finite inputs (validated by SmartTaxEngine).
// Original return values, reference outputs and default arguments are retained.
double GetGZGS(double taxable);
double GetNZJGS(double bonus);
bool GetGZOptgs(double salaryTaxable, double bonus, double& salaryTax,
               double& bonusTax, double& mergedTax, double& minimumTax, bool onlySeparate = false);
bool GetMingsGZNZJ(double gross, double deductions, int months, double& salary,
                  double& bonus, double& minimumTax, double& salaryTax);
int GetLWBC_yjse(double gross, int region, double& taxable, double& expense,
                 double& vat, double& surcharge, double& tax);
// Existing application's explicit concession-factor interface, retained as an overload.
int GetLWBC_yjse(double gross, int region, double& taxable, double& expense,
                 double& vat, double& surcharge, double& tax, double surchargeFactor);
// Historical application convention: fixed 50% individual-business concession.
double GetCZGTH_GS(double taxable);
void GetGZSL_KCS(double taxable, int& rate, int& deduction);
void GetNZJSL_KCS(double bonus, int& rate, int& deduction);
void GetLWBCSL_KCS(double taxable, int& rate, int& deduction);
void GetGTHSL_KCS(double taxable, int& rate, int& deduction);
// QString is required by this original signature. Unknown industries return zero
// and leave description unchanged, exactly as in the original function.
int GetYBNSR_ZZSSL(QString industry, QString& description);

#endif