#include "analysisparameters.h"

#include <QStringList>

namespace
{
QString FindLabel(const QList<AnalysisParameterOption>& options, const QString& value)
{
    for (const AnalysisParameterOption& option : options)
    {
        if (option.value == value)
            return option.label;
    }
    return QString();
}

bool ContainsValue(const QList<AnalysisParameterOption>& options, const QString& value)
{
    return !value.isEmpty() && !FindLabel(options, value).isEmpty();
}
}

QList<AnalysisParameterOption> AnalysisIndustryOptions()
{
    return QList<AnalysisParameterOption>()
        << AnalysisParameterOption(QStringLiteral("consumer-retail"), QStringLiteral("消费品及零售"))
        << AnalysisParameterOption(QStringLiteral("manufacturing"), QStringLiteral("制造业"))
        << AnalysisParameterOption(QStringLiteral("real-estate"), QStringLiteral("房地产"))
        << AnalysisParameterOption(QStringLiteral("construction"), QStringLiteral("建筑工程"))
        << AnalysisParameterOption(QStringLiteral("software-internet"), QStringLiteral("软件与互联网"))
        << AnalysisParameterOption(QStringLiteral("life-services"), QStringLiteral("生活服务"))
        << AnalysisParameterOption(QStringLiteral("modern-services"), QStringLiteral("现代服务"))
        << AnalysisParameterOption(QStringLiteral("medical"), QStringLiteral("医疗"))
        << AnalysisParameterOption(QStringLiteral("finance"), QStringLiteral("金融"))
        << AnalysisParameterOption(QStringLiteral("other"), QStringLiteral("其他行业"));
}

QList<AnalysisParameterOption> AnalysisTaxpayerTypeOptions()
{
    return QList<AnalysisParameterOption>()
        << AnalysisParameterOption(QStringLiteral("small-scale"), QStringLiteral("小规模纳税人"))
        << AnalysisParameterOption(QStringLiteral("general"), QStringLiteral("一般纳税人"));
}

QList<AnalysisParameterOption> AnalysisEnterpriseSizeOptions()
{
    return QList<AnalysisParameterOption>()
        << AnalysisParameterOption(QStringLiteral("small-micro"), QStringLiteral("小微企业"))
        << AnalysisParameterOption(QStringLiteral("high-tech"), QStringLiteral("高新技术企业"))
        << AnalysisParameterOption(QStringLiteral("general"), QStringLiteral("一般企业"));
}

QList<AnalysisParameterOption> AnalysisRegionOptions()
{
    return QList<AnalysisParameterOption>()
        << AnalysisParameterOption(QStringLiteral("urban"), QStringLiteral("城区"))
        << AnalysisParameterOption(QStringLiteral("town"), QStringLiteral("乡镇"))
        << AnalysisParameterOption(QStringLiteral("other"), QStringLiteral("其他地区"));
}

bool AnalysisParameters::IsComplete() const
{
    return ContainsValue(AnalysisIndustryOptions(), industry)
        && ContainsValue(AnalysisTaxpayerTypeOptions(), taxpayerType)
        && ContainsValue(AnalysisEnterpriseSizeOptions(), enterpriseSize)
        && ContainsValue(AnalysisRegionOptions(), region);
}

QList<AnalysisParameterOption> FinancialHtmlThemeOptions()
{
    return QList<AnalysisParameterOption>()
        << AnalysisParameterOption(QStringLiteral("lively"), QStringLiteral("活泼"))
        << AnalysisParameterOption(QStringLiteral("dark"), QStringLiteral("暗黑"))
        << AnalysisParameterOption(QStringLiteral("official"), QStringLiteral("正式"))
        << AnalysisParameterOption(QStringLiteral("retro"), QStringLiteral("复古"))
        << AnalysisParameterOption(QStringLiteral("simple"), QStringLiteral("简洁"))
        << AnalysisParameterOption(QStringLiteral("random"), QStringLiteral("随机"));
}

QString AnalysisParameters::Summary(const QString& separator) const
{
    if (!IsComplete())
        return QString();

    QStringList labels;
    labels
        << FindLabel(AnalysisIndustryOptions(), industry)
        << FindLabel(AnalysisTaxpayerTypeOptions(), taxpayerType)
        << FindLabel(AnalysisEnterpriseSizeOptions(), enterpriseSize)
        << FindLabel(AnalysisRegionOptions(), region);
    return labels.join(separator);
}

bool AnalysisParameters::operator==(const AnalysisParameters& other) const
{
    return industry == other.industry
        && taxpayerType == other.taxpayerType
        && enterpriseSize == other.enterpriseSize
        && region == other.region
        && reportAppearance.financialHtmlTheme == other.reportAppearance.financialHtmlTheme
        && reportAppearance.taxHtmlTheme == other.reportAppearance.taxHtmlTheme
        && reportAppearance.pptTheme == other.reportAppearance.pptTheme
        && reportAppearance.financialPptTheme == other.reportAppearance.financialPptTheme
        && reportAppearance.taxPptTheme == other.reportAppearance.taxPptTheme;
}

bool AnalysisParameters::operator!=(const AnalysisParameters& other) const
{
    return !(*this == other);
}

QList<AnalysisParameterOption> PresentationThemeOptions()
{
    return QList<AnalysisParameterOption>()
        << AnalysisParameterOption(QStringLiteral("commercial"), QStringLiteral("商业"))
        << AnalysisParameterOption(QStringLiteral("dark"), QStringLiteral("暗黑"))
        << AnalysisParameterOption(QStringLiteral("red"), QStringLiteral("红色"))
        << AnalysisParameterOption(QStringLiteral("green"), QStringLiteral("绿色"))
        << AnalysisParameterOption(QStringLiteral("white"), QStringLiteral("白色"))
        << AnalysisParameterOption(QStringLiteral("color"), QStringLiteral("多彩绚丽（五套混排）"));
}
