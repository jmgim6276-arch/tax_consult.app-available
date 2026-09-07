#ifndef MODULECATALOG_H
#define MODULECATALOG_H

#include "moduledefinition.h"

class ModuleCatalog
{
public:
    static QList<AnalysisModuleDefinition> DefaultModules();
};

#endif // MODULECATALOG_H
