#ifndef ANALYSISBASISHTML_H
#define ANALYSISBASISHTML_H

#include "analysisreview.h"

namespace AnalysisBasisHtml
{
inline QString Paragraph(const QString& text)
{
    return QStringLiteral("<p>%1</p>").arg(text.toHtmlEscaped().replace('\n',"<br>"));
}

inline QString Sections(const QVector<AnalysisFinding>& findings)
{
    QString html;
    for (const auto& finding : findings) {
        html+=QStringLiteral("<h3><a name=\"%1\"></a>%2</h3>").arg(finding.id.toHtmlEscaped(),finding.title.toHtmlEscaped());
        html+=Paragraph(finding.explanation)+Paragraph(finding.period+QStringLiteral(" · ")+finding.context);
        html+=Paragraph(QStringLiteral("取数与计算口径：")+finding.calculation);
        html+=QStringLiteral("<ul>");
        for (const auto& link : finding.evidence)
            html+=QStringLiteral("<li><a href=\"#%1\">%2</a>：%3</li>").arg(link.targetId.toHtmlEscaped(),link.label.toHtmlEscaped(),link.values.toHtmlEscaped());
        html+=QStringLiteral("</ul>");
        if (finding.evidence.isEmpty()) html+=Paragraph(QStringLiteral("尚无已确认的金额来源关联，待核准。"));
        html+=Paragraph(QStringLiteral("现有行为依据：")+finding.behaviorSource);
        html+=Paragraph(QStringLiteral("核准状态：")+finding.approvalStatus)+Paragraph(finding.approvalGap);
    }
    return html;
}
}

#endif
