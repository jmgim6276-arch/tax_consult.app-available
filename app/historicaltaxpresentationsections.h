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
    // Existing risk level/paragraphs are inputs; this selects original layouts,
    // it does not classify risk. firstSlide identifies one of seven tax blocks.
    static bool RiskConclusion(const QString& paragraphs,ENUM_SW_FXDJ level,int firstSlide,
                               PresentationTemplatePlan& plan,QString& error);
};
#endif
