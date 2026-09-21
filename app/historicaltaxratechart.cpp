#include "historicaltaxratechart.h"
#include "swtjzb.h"
#include <QImage>
#include <cmath>

namespace {
QString Percent(double value)
{
    QString text=QString::number(value,'g',15);
    if(!text.contains('.')&&!text.contains('e'))text+=QStringLiteral(".0");
    return text+QStringLiteral("%");
}
double Rounded(double value){return CWTJ_Base::GetStrDouble(value).toDouble();}
}

bool HistoricalTaxRateChart::Build(const HistoricalTaxRates& rates,ENUM_CWTJ_HY industry,ENUM_Report_Theme theme,
                                  const QStringList& colors,PresentationCartesianChart& output,QString& error)
{
    error.clear();
    if(!rates.visible){error=QStringLiteral("税负率章节没有可绘制指标");return false;}
    if(industry<ehy_KXP_LSY||industry>ehy_QT){error=QStringLiteral("税负率行业无效");return false;}
    PresentationCartesianChart chart;chart.dark=theme==etheme_ppt_dark;chart.size=QSize(1200,420);
    chart.title=QStringLiteral("财务指标对比");chart.yAxisTitle=QStringLiteral("百分比（%）");
    chart.titlePointSize=14;chart.categoryPointSize=11;chart.labelPointSize=11;chart.axisPointSize=12;
    // Original tight_layout: 15 px outer pad + 16 px title glyphs + 20 pt title pad at 100 dpi.
    chart.plotTop=15+16+20*100/72.0;
    chart.labelOffsetsData={0,0};
    QStringList palette=colors;
    if(palette.isEmpty())
    {QString a,b,c,d;CWTJ_Base::GetRandom4ColorStr(a,b,c,d,chart.dark);palette<<a<<b<<c<<d;}
    if(palette.size()!=4){error=QStringLiteral("税负率图表需要四个颜色");return false;}
    for(const QString& color:palette)if(!QColor(color).isValid()){error=QStringLiteral("税负率图表配色无效");return false;}
    SWTJ_ZB rules;double minimum=0,maximum=0,average=0;
    QVector<double> raw{rates.margin};QVector<double> reference{rules.GetMLL_HLZ(minimum,maximum,average,1,industry)};
    chart.categories<<QStringLiteral("毛利率");
    if(rates.hasVat)
    {
        raw<<rates.vat;reference<<rules.GetZZSSFL_HLZ(minimum,maximum,average,1,industry);
        chart.categories<<QStringLiteral("增值税税负率");
    }
    raw<<rates.incomeTax<<rates.expense;
    reference<<rules.GetSDSSFL_HLZ(minimum,maximum,average,1,industry)<<rules.GetFYL_HLZ(minimum,maximum,average,1,industry);
    chart.categories<<QStringLiteral("所得税税负率")<<QStringLiteral("费用率");
    PresentationChartSeries current,benchmark;
    for(int i=0;i<raw.size();++i)
    {
        if(!std::isfinite(raw[i])||!std::isfinite(raw[i]*100)||!std::isfinite(reference[i]))
        {error=QStringLiteral("税负率图表数值无效");return false;}
        current.values<<Rounded(raw[i]*100);benchmark.values<<Rounded(reference[i]);
        QColor color(palette[i]);current.colors<<color;color.setAlphaF(.4);benchmark.colors<<color;
        current.labels<<Percent(current.values.last());benchmark.labels<<QStringLiteral("平均值\n")+Percent(benchmark.values.last());
    }
    chart.series<<current<<benchmark;output=chart;return true;
}

bool HistoricalTaxRateChart::Append(const HistoricalTaxRates& rates,const QByteArray& png,
                                   PresentationTemplatePlan& plan,QString& error)
{
    error.clear();if(!rates.visible)return true;
    QImage image;if(!image.loadFromData(png,"PNG")){error=QStringLiteral("税负率图表 PNG 无效");return false;}
    PresentationTemplateImage item;item.slide=rates.hasVat?2:1;item.name=QStringLiteral("sfl.png");item.png=png;
    // Original InsertPng(80,315,409), rounded to centimetre hundredths.
    item.x=199*3600;item.y=784*3600;item.height=1018*3600;
    item.width=qRound64(double(item.height)*image.width()/image.height());plan.images.append(item);return true;
}

bool HistoricalTaxRateChart::AppendChapter(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
                                         ENUM_CWBB_QYSX enterprise,ENUM_CWBB_DQ region,ENUM_Report_Theme theme,
                                         const QStringList& palette,PresentationTemplatePlan& plan,QString& error)
{
    HistoricalTaxRates rates;PresentationTemplatePlan local;
    if(!HistoricalTaxRateChapter::BuildText(report,industry,taxpayer,enterprise,region,rates,local,error))return false;
    if(rates.visible)
    {
        PresentationCartesianChart chart;QByteArray png;
        if(!Build(rates,industry,theme,palette,chart,error)
                ||!HistoricalPresentationCharts::Render(chart,png,error)||!Append(rates,png,local,error))return false;
    }
    plan.replacements+=local.replacements;plan.deletedSlides+=local.deletedSlides;
    plan.images+=local.images;plan.continuations+=local.continuations;return true;
}
