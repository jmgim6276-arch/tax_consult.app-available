#ifndef ANALYSISDETAILHTML_H
#define ANALYSISDETAILHTML_H

#include "analysisreview.h"

namespace AnalysisDetailHtml
{
inline QString Sections(const QVector<AnalysisDetailSection>& sections, bool showTitles = true)
{
    QString html;
    for (const auto& section : sections) {
        if (showTitles)
            html+=QStringLiteral("<h3><a name=\"%1\"></a>%2</h3>")
                .arg(section.id.toHtmlEscaped(),section.title.toHtmlEscaped());
        html+=QStringLiteral("<p>%1%2 · 单位：%3</p><p>%4</p>")
            .arg(showTitles ? QString() : QStringLiteral("<a name=\"%1\"></a>").arg(section.id.toHtmlEscaped()),section.period.toHtmlEscaped(),
                section.unit.isEmpty() ? QStringLiteral("待核对") : section.unit.toHtmlEscaped(),section.comparisonBasis.toHtmlEscaped());
        html+=QStringLiteral("<table width=\"100%\" cellspacing=\"0\" cellpadding=\"5\"><tr><th align=\"left\">项目</th><th align=\"left\">%1</th><th align=\"left\">%2</th></tr>")
            .arg(section.previousColumn.toHtmlEscaped(),section.currentColumn.toHtmlEscaped());
        QString previousGroup;
        for (const auto& row : section.rows) {
            if (!row.group.isEmpty() && row.group!=previousGroup) {
                html+=QStringLiteral("<tr><td colspan=\"3\"><b>%1</b></td></tr>").arg(row.group.toHtmlEscaped());
                previousGroup=row.group;
            }
            html+=QStringLiteral("<tr><td><a name=\"%1\"></a><b>%2</b></td><td>%3</td><td>%4</td></tr>")
                .arg(row.id.toHtmlEscaped(),row.label.toHtmlEscaped(),row.previousValue.toHtmlEscaped(),row.currentValue.toHtmlEscaped());
            if (!row.originalItem.isEmpty() && row.originalItem!=row.label)
                html+=QStringLiteral("<tr><td colspan=\"3\">原项目：%1</td></tr>").arg(row.originalItem.toHtmlEscaped());
            const QString change=row.changeRate.isEmpty() ? row.changeReason : row.changeRate;
            html+=QStringLiteral("<tr><td colspan=\"3\">差额：%1；变动率：%2<br>%3来源：%4<br>%5来源：%6</td></tr>")
                .arg(row.difference.isEmpty() ? QStringLiteral("不可计算") : row.difference.toHtmlEscaped(),change.toHtmlEscaped(),
                     section.previousColumn.toHtmlEscaped(),row.previousSource.toHtmlEscaped(),
                     section.currentColumn.toHtmlEscaped(),row.currentSource.toHtmlEscaped());
        }
        html+=QStringLiteral("</table>");
    }
    return html;
}
}

#endif
