#ifndef MODULECATALOG_H
#define MODULECATALOG_H

#include "moduledefinition.h"

class ModuleCatalog
{
public:
    static QList<AnalysisModuleDefinition> DefaultModules();
    // Tools remain inside Smart Tax; do not add a sixth top-level module.
    static QList<QPair<QString, QString>> CalculatorDialogs();
};

#endif // MODULECATALOG_H
