#include "legacyfinancialanalysisengine.h"

#include "cwtjzb.h"

#include <vector>

namespace
{
QString NormalizeLegacyUnit(const QString& unit)
{
    if (unit.contains(QStringLiteral("万")))
        return QStringLiteral("万元");
    if (unit.isEmpty() || unit.contains(QStringLiteral("元")))
        return QStringLiteral("元");
    return unit;
}
}

bool LegacyFinancialAnalysisEngine::Analyze(const CWBB& report,
                                            ENUM_CWTJ_HY industry,
                                            CWZT_RESULT& result,
                                            QString& errorMessage)
{
    result = CWZT_RESULT();

    // The Calamine reader preserves labels such as “单位：元至角分”. The old
    // financial rules use an exact “元” comparison to decide whether narrative
    // amounts must be converted to 万元, so adapt only that legacy boundary.
    CWBB normalizedReport = report;
    normalizedReport.zcfzb.strDW = NormalizeLegacyUnit(report.zcfzb.strDW);
    normalizedReport.lrb.strDW = NormalizeLegacyUnit(report.lrb.strDW);

    CWTJ_ZB engine;
    std::vector<ENUM_CWBB_TD> advantages;
    std::vector<ENUM_CWBB_TD> weaknesses;

    if (normalizedReport.lrb.djlr_bq > 0.0)
        engine.GetAdvantage(normalizedReport, advantages, industry);
    engine.GetWeakness(normalizedReport, weaknesses, industry);

    for (const ENUM_CWBB_TD item : advantages)
    {
        result.advantageRuleIds.push_back(item);
        result.strListAdv.append(engine.GetAdvJJMS(normalizedReport, item, industry));
        result.strListAdvMS.append(engine.GetAdvMS(normalizedReport, item, industry));
    }
    for (const ENUM_CWBB_TD item : weaknesses)
    {
        result.weaknessRuleIds.push_back(item);
        result.strListWeak.append(engine.GetWeakJJMS(normalizedReport, item, industry));
        result.strListWeakMS.append(engine.GetWeakMS(normalizedReport, item, industry));
        result.strListYD.append(engine.GetWeakYDJJMS(normalizedReport, item, industry));
        result.strListYDMS.append(engine.GetWeakYDMS(normalizedReport, item, industry));
    }
    result.strEnding = engine.GetEnding(normalizedReport, industry);

    if (result.strListAdv.count() != result.strListAdvMS.count()
            || result.strListWeak.count() != result.strListWeakMS.count()
            || result.strListYD.count() != result.strListYDMS.count())
    {
        errorMessage = QStringLiteral("历史财务规则返回了不完整的标题与说明");
        result = CWZT_RESULT();
        return false;
    }
    return true;
}
