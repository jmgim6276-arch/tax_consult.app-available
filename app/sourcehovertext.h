#pragma once
#include <QString>

namespace SourceHoverText {
// A title on the icon is understood by both QTextBrowser and HTML reports.
inline QString icon(const QString &text)
{
    return QStringLiteral(" <span title=\"%1\" style=\"color:#276386\">ⓘ</span>").arg(text.toHtmlEscaped());
}
inline QString financialMetricIcon(const QString &label)
{
    if (label==QStringLiteral("流动比率")) return icon(QStringLiteral("流动比率：流动资产÷流动负债"));
    if (label==QStringLiteral("资产负债率")) return icon(QStringLiteral("资产负债率：总负债÷总资产×100%"));
    return {};
}
inline QString definition(const QString &label,const QString &original)
{
    return label.toHtmlEscaped()+icon(original);
}
}
