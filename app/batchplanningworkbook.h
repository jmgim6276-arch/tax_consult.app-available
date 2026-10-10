#pragma once
#include "smarttaxengine.h"

namespace BatchPlanningWorkbook {
QByteArray Template(QString* error = nullptr);
QByteArray Result(const SmartTaxResult& result,QString* error = nullptr);
}
