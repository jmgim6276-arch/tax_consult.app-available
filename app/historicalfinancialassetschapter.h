#ifndef HISTORICALFINANCIALASSETSCHAPTER_H
#define HISTORICALFINANCIALASSETSCHAPTER_H
#include "cwtjbase.h"
#include "nativepresentationtemplate.h"
#include <QColor>

struct FinancialAssetsChartData
{
    QStringList categories;
    QVector<double> opening, closing;
    QString openingLabel, closingLabel, title;
    QColor openingColor, closingColor;
    bool dark = false;
};

class HistoricalFinancialAssetsChapter
{
public:
    // Candidate key-assets section (template pages 2..6, zero-based).
    // Data/assembly characterized; raster parity and dense layout still pending.
    // Output is published only after the whole chapter succeeds.
    static bool Build(CWBB& report, ENUM_CWTJ_HY industry, ENUM_Report_Theme theme,
                      const QStringList& palette, FinancialAssetsChartData& chart,
                      PresentationTemplatePlan& plan, QString& error);
    static bool Render(const FinancialAssetsChartData& chart, QByteArray& png, QString& error);
    static bool AppendImage(const FinancialAssetsChartData& chart, const QByteArray& png,
                            PresentationTemplatePlan& plan, QString& error);
};
#endif
