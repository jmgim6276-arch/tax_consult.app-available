#include "analysisresultwidget.h"
#include "readingview.h"
#include "analysisdetailhtml.h"
#include "analysisbasishtml.h"

#include <QComboBox>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTextBrowser>
#include <QVBoxLayout>

namespace
{
QString Paragraph(const QString& text)
{
    return QStringLiteral("<p>%1</p>").arg(text.toHtmlEscaped().replace(QLatin1Char('\n'), QStringLiteral("<br>")));
}

QString List(const QString& title, const QStringList& items,
             const QVector<AnalysisFinding>& findings = {}, const QString& kind = QString())
{
    QString html = QStringLiteral("<h3>%1</h3>").arg(title.toHtmlEscaped());
    if (items.isEmpty()) return html + Paragraph(QStringLiteral("本次分析未列出该类事项"));
    html += QStringLiteral("<ul>");
    QStringList anchors;
    for (const auto& finding : findings) if (finding.kind==kind) anchors.append(finding.id);
    for (int i=0;i<items.size();++i) {
        const QString text=items[i].toHtmlEscaped();
        html += QStringLiteral("<li>%1</li>").arg(i<anchors.size()
            ? QStringLiteral("<a href=\"#%1\">%2</a>").arg(anchors[i].toHtmlEscaped(),text) : text);
    }
    return html + QStringLiteral("</ul>");
}
}

AnalysisResultWidget::AnalysisResultWidget(QWidget* appearancePanel, QWidget* parent)
    : QWidget(parent), m_appearancePanel(appearancePanel)
{
    setObjectName("analysisResultPage");
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 18, 32, 18);
    layout->setSpacing(12);
    QHBoxLayout* heading = new QHBoxLayout;
    QLabel* title = new QLabel(QStringLiteral("分析简报"), this);
    title->setObjectName("pageTitle");
    m_back = new QPushButton(QStringLiteral("返回首页 / 新分析"), this);
    m_back->setObjectName("secondaryButton");
    heading->addWidget(title);
    heading->addStretch();
    heading->addWidget(m_back);
    layout->addLayout(heading);
    m_company = new QLabel(this);
    m_company->setObjectName("summaryCompany");
    m_company->setTextFormat(Qt::PlainText);
    m_company->setWordWrap(true);
    m_context = new QLabel(this);
    m_context->setObjectName("pageDescription");
    m_context->setTextFormat(Qt::PlainText);
    m_context->setWordWrap(true);
    layout->addWidget(m_company);
    layout->addWidget(m_context);

    m_summary = new QTextBrowser(this);
    m_summary->setObjectName("analysisSummaryBrowser");
    m_summary->setAccessibleName(QStringLiteral("财务与税务分析简报"));
    m_reading = new ReadingView(m_summary, this);
    m_reading->AddSection(QStringLiteral("关键指标"), QStringLiteral("metrics"));
    m_reading->AddSection(QStringLiteral("财务分析"), QStringLiteral("financial"));
    m_reading->AddSection(QStringLiteral("资产负债明细"), QStringLiteral("balance"));
    m_reading->AddSection(QStringLiteral("收入利润明细"), QStringLiteral("income"));
    m_reading->AddSection(QStringLiteral("依据"), QStringLiteral("basis"));
    m_reading->AddSection(QStringLiteral("税务分析"), QStringLiteral("tax"));
    layout->addWidget(m_reading, 1);

    QFrame* exportPanel = new QFrame(this);
    exportPanel->setObjectName("reportExportPanel");
    QVBoxLayout* exportLayout = new QVBoxLayout(exportPanel);
    exportLayout->setContentsMargins(18, 12, 18, 12);
    exportLayout->setSpacing(8);
    QLabel* exportTitle = new QLabel(QStringLiteral("生成详细报告"), exportPanel);
    exportTitle->setObjectName("statusTitle");
    QHBoxLayout* actions = new QHBoxLayout;
    actions->addWidget(exportTitle);
    actions->addStretch();
    exportLayout->addLayout(actions);
    QHBoxLayout* choices = new QHBoxLayout;
    const auto addChoice = [&](const QString& label, const char* name) {
        QLabel* fieldLabel = new QLabel(label, exportPanel);
        QComboBox* combo = new QComboBox(exportPanel);
        combo->setObjectName(name);
        combo->setAccessibleName(label);
        combo->setMinimumWidth(150);
        fieldLabel->setBuddy(combo);
        choices->addWidget(fieldLabel);
        choices->addWidget(combo);
        return combo;
    };
    m_reportType = addChoice(QStringLiteral("报告类型"), "reportTypeSelect");
    m_reportType->addItem(QStringLiteral("财务分析报告"), QStringLiteral("financial"));
    m_reportType->addItem(QStringLiteral("税务风险分析报告"), QStringLiteral("tax"));
    m_format = addChoice(QStringLiteral("文件格式"), "reportFormatSelect");
    m_format->addItem(QStringLiteral("HTML 网页"), QStringLiteral("html"));
    m_format->addItem(QStringLiteral("PPTX 演示文稿"), QStringLiteral("pptx"));
    choices->addStretch();
    exportLayout->addLayout(choices);
    exportLayout->addWidget(appearancePanel);
    m_open = new QPushButton(QStringLiteral("再次打开报告"), exportPanel);
    m_open->setObjectName("openGeneratedReportButton");
    m_open->setVisible(false);
    actions->addWidget(m_open);
    m_folder = new QPushButton(QStringLiteral("打开所在文件夹"), exportPanel);
    m_folder->setObjectName("openReportFolderButton");
    m_folder->setProperty("secondaryAction", true);
    m_folder->setVisible(false);
    actions->addWidget(m_folder);
    m_cancel = new QPushButton(QStringLiteral("取消本次导出"), exportPanel);
    m_cancel->setObjectName("cancelReportExportButton");
    m_cancel->setProperty("secondaryAction", true);
    m_cancel->hide();
    actions->addWidget(m_cancel);
    m_generate = new QPushButton(QStringLiteral("生成并打开"), exportPanel);
    m_generate->setObjectName("exportReportButton");
    m_generate->setMinimumSize(156, 42);
    choices->addWidget(m_generate);
    m_exportStatus = new QLabel(QStringLiteral("HTML 将用默认浏览器打开，PPTX 将用默认演示文稿程序打开。"), exportPanel);
    m_exportStatus->setObjectName("statusDetail");
    m_exportStatus->setTextFormat(Qt::PlainText);
    m_exportStatus->setWordWrap(true);
    exportLayout->addWidget(m_exportStatus);
    layout->addWidget(exportPanel);
    connect(m_generate, &QPushButton::clicked, this, &AnalysisResultWidget::ExportClicked);
    connect(m_back, &QPushButton::clicked, this, &AnalysisResultWidget::BackClicked);
    connect(m_open, &QPushButton::clicked, this, &AnalysisResultWidget::OpenClicked);
    connect(m_folder, &QPushButton::clicked, this, &AnalysisResultWidget::OpenFolderClicked);
    connect(m_cancel, &QPushButton::clicked, this, &AnalysisResultWidget::CancelClicked);
    connect(m_reportType, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, &AnalysisResultWidget::SelectionChanged);
    connect(m_format, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, &AnalysisResultWidget::SelectionChanged);
}

void AnalysisResultWidget::SetSummary(const AnalysisSummary& summary)
{
    m_company->setText(summary.company + QStringLiteral("  ·  ") + summary.period);
    m_context->setText(summary.context);
    QString html = QStringLiteral("<h2><a name=\"metrics\"></a>关键指标</h2>")
        + (summary.metrics.isEmpty() ? Paragraph(QStringLiteral("本次结果未提供可核准指标。"))
                                     : MetricsHtml(summary.metrics, true));
    for (const auto& finding : summary.financialFindings) if (finding.kind=="metric")
        html+=QStringLiteral("<p><a href=\"#%1\">%2</a></p>").arg(finding.id.toHtmlEscaped(),finding.title.toHtmlEscaped());
    html += QStringLiteral("<h2><a name=\"financial\"></a>财务分析</h2>")
            + List(QStringLiteral("经营优势"), summary.financialAdvantages, summary.financialFindings, "advantage")
            + List(QStringLiteral("需关注的问题"), summary.financialRisks, summary.financialFindings, "risk")
            + List(QStringLiteral("应对建议"), summary.financialActions, summary.financialFindings, "action")
            + Paragraph(summary.financialConclusion)
            + (summary.financialFindings.isEmpty() ? QString() : QStringLiteral("<p><a href=\"#basis\">查看结论、建议与指标依据</a></p>"))
            + QStringLiteral("<h2><a name=\"balance\"></a>资产、负债与所有者权益明细</h2>")
            + (summary.balanceDetails.isEmpty() ? Paragraph(QStringLiteral("本次结果未提供明细来源记录"))
                                                : AnalysisDetailHtml::Sections(summary.balanceDetails))
            + QStringLiteral("<h2><a name=\"income\"></a>收入、成本、费用与利润明细</h2>")
            + (summary.incomeDetails.isEmpty() ? Paragraph(QStringLiteral("本次结果未提供利润表明细来源记录"))
                                               : AnalysisDetailHtml::Sections(summary.incomeDetails, summary.incomeDetails.size() > 1))
            + QStringLiteral("<h2><a name=\"basis\"></a>明细与依据</h2>")
            + (summary.financialFindings.isEmpty() ? Paragraph(QStringLiteral("本次结果未记录依据关联，待核准。"))
                                                   : AnalysisBasisHtml::Sections(summary.financialFindings))
            + QStringLiteral("<h2><a name=\"tax\"></a>税务分析 · %1 分</h2>").arg(summary.taxScore)
            + QStringLiteral("<h3>%1</h3>").arg(summary.taxTitle.toHtmlEscaped())
            + Paragraph(summary.taxConclusion)
            + List(QStringLiteral("表现较好的方面"), summary.taxAdvantages)
            + List(QStringLiteral("需关注的方面"), summary.taxRisks);
    m_reading->SetHtml(html, summary.analysisId);
    SetBusy(false);
    SetExportStatus(QStringLiteral("选择需要的报告与格式，生成完成后自动打开。"), false);
}

QString AnalysisResultWidget::ReportType() const { return m_reportType->currentData().toString(); }
QString AnalysisResultWidget::Format() const { return m_format->currentData().toString(); }

void AnalysisResultWidget::SetBusy(bool busy)
{
    m_generate->setEnabled(!busy);
    m_generate->setText(busy ? QStringLiteral("正在生成…") : QStringLiteral("生成并打开"));
    m_reportType->setEnabled(!busy);
    m_format->setEnabled(!busy);
    m_appearancePanel->setEnabled(!busy);
    m_back->setEnabled(!busy);
    m_open->setEnabled(!busy);
    m_folder->setEnabled(!busy);
    m_cancel->setVisible(busy);
}

void AnalysisResultWidget::SetExportStatus(const QString& message, bool canOpen)
{
    m_exportStatus->setText(message);
    m_open->setVisible(canOpen);
    m_folder->setVisible(canOpen);
}

QString AnalysisResultWidget::MetricsHtml(const QVector<AnalysisDisplayMetric>& metrics, bool details)
{
    QString html = QStringLiteral("<table width=\"100%\" cellspacing=\"0\" cellpadding=\"5\"><tr><th align=\"left\">指标</th><th align=\"left\">本次结果</th>");
    if (details) html += QStringLiteral("<th align=\"left\">口径与来源</th>");
    html += QStringLiteral("</tr>");
    for (const AnalysisDisplayMetric& metric : metrics) {
        const QString value = metric.unavailableReason.isEmpty() && !metric.value.isEmpty()
                ? metric.value + QStringLiteral(" ") + metric.unit
                : (metric.unavailableReason.isEmpty() ? QStringLiteral("未提供可核准值") : metric.unavailableReason);
        html += QStringLiteral("<tr><td>%1</td><td>%2</td>").arg(metric.label.toHtmlEscaped(), value.toHtmlEscaped());
        if (details) html += QStringLiteral("<td>%1<br>%2</td>").arg(metric.basis.toHtmlEscaped(), metric.source.toHtmlEscaped());
        html += QStringLiteral("</tr>");
    }
    return html + QStringLiteral("</table>");
}
