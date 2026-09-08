#ifndef SMARTTAXREPORTS_H
#define SMARTTAXREPORTS_H
#include "smarttaxengine.h"

// Receives validated monetary fields in yuan; validates the ownership matrix.
// Returns a self-contained, offline HTML report without writing customer files.
class SmartTaxReports {
public:
    static SmartTaxResult Generate(const SmartTaxRequest& request, SmartTaxResult result);
};
#endif
