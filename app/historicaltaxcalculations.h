#ifndef HISTORICALTAXCALCULATIONS_H
#define HISTORICALTAXCALCULATIONS_H
#include "taxcalculators.h"

// Source compatibility for existing application callers. One implementation only.
namespace HistoricalTaxCalculations {
using ::GetGZGS;
using ::GetNZJGS;
using ::GetCZGTH_GS;
using ::GetLWBC_yjse;
using ::GetGZOptgs;
using ::GetMingsGZNZJ;
using ::GetGZSL_KCS;
using ::GetNZJSL_KCS;
using ::GetLWBCSL_KCS;
using ::GetGTHSL_KCS;
}
#endif