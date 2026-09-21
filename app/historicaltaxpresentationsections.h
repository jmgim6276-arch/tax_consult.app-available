#ifndef HISTORICALTAXPRESENTATIONSECTIONS_H
#define HISTORICALTAXPRESENTATIONSECTIONS_H
#include "cwtjbase.h"
#include "nativepresentationtemplate.h"

class HistoricalTaxPresentationSections
{
public:
    // Text, score bars and six/seven-component page selection. Score/gauge
    // values come from the existing immutable result, never recomputed here.
    static bool Summary(const SWFX_RESULT& result, PresentationTemplatePlan& plan, QString& error);
};
#endif
