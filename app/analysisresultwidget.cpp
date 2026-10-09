#include "analysisresultwidget.h"
#include "readingview.h"

#include <QComboBox>
#include <QFrame>
#include <QGridLayout>
#include <QFileInfo>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollBar>
#include <QTimer>
#include <QTextBrowser>
#include <QUrl>
#include <QVBoxLayout>

namespace
{
QString Paragraph(const QString& text)
{
    return QStringLiteral("<p>%1</p>").arg(text.toHtmlEscaped().replace(QLatin1Char('\n'), QStringLiteral("<br>")));
}

QString List(const QString& title, const QStringList& items)
{
    QString html = QStringLiteral("<h3>%1</h3>").arg(title.toHtmlEscaped());
    if (items.isEmpty()) return html + Paragraph(QStringLiteral("本次分析未列出该类事项"));
    html += QStringLiteral("<ul>");
    for (const QString& item : items) html += QStringLiteral("<li>%1</li>").arg(item.toHtmlEscaped());
    return html + QStringLiteral("</ul>");
}
}

AnalysisResultWidget::AnalysisResultWidget(QWidget* appearancePanel, QWidget* parent)
    : QWidget(parent), m_appearancePanel(appearancePanel)
{
    setObjectName("analysisResultPage");
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 24, 32, 24);
    layout->setSpacing(12);
    QHBoxLayout* heading = new QHBoxLayout;
    QLabel* title = new QLabel(appearancePanel ? QStringLiteral("分析简报") : QStringLiteral("票据分析报告"), this);
    title->setObjectName("pageTitle");
    m_back = new QPushButton(QStringLiteral("返回文件"), this);
    m_back->setObjectName("secondaryButton");
    heading->addWidget(title);
    heading->addStretch();
    if (!appearancePanel)
    {
        QPushButton* open = new QPushButton(QStringLiteral("在浏览器中打开"), this);
        open->setObjectName("openInvoiceReportButton");
        heading->addWidget(open);
        connect(open, &QPushButton::clicked, this, &AnalysisResultWidget::OpenClicked);
    }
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

    m_dashboard = new QFrame(this);
    m_dashboard->setObjectName("analysisDashboard");
    QGridLayout* dashboardLayout = new QGridLayout(m_dashboard);
    dashboardLayout->setContentsMargins(0, 0, 0, 0);
    dashboardLayout->setSpacing(8);
    layout->addWidget(m_dashboard);
    m_dashboard->hide();

    m_summary = new QTextBrowser(this);
    m_summary->setObjectName("analysisSummaryBrowser");
    m_summary->setAccessibleName(appearancePanel ? QStringLiteral("财务与税务分析简报") : QStringLiteral("票据分析报告"));
    m_reading = new ReadingView(m_summary, this);
    if (!appearancePanel)
        m_summary->document()->setDefaultStyleSheet(m_summary->document()->defaultStyleSheet()
            + QStringLiteral("td, th { padding: 5px; } th { background-color: #F3F5F7; }"));
    if (appearancePanel)
    {
        m_reading->AddSection(QStringLiteral("财务分析"), QStringLiteral("financial"));
        m_reading->AddSection(QStringLiteral("税务分析"), QStringLiteral("tax"));
    }
    layout->addWidget(m_reading, 1);

    QFrame* exportPanel = new QFrame(this);
    exportPanel->setObjectName("reportExportPanel");
    QVBoxLayout* exportLayout = new QVBoxLayout(exportPanel);
    exportLayout->setContentsMargins(18, 16, 18, 16);
    exportLayout->setSpacing(10);
    QLabel* exportTitle = new QLabel(QStringLiteral("生成详细报告"), exportPanel);
    exportTitle->setObjectName("statusTitle");
    exportLayout->addWidget(exportTitle);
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
    QHBoxLayout* actions = new QHBoxLayout;
    if (appearancePanel) actions->addWidget(appearancePanel);
    actions->addStretch();
    m_open = new QPushButton(QStringLiteral("再次打开报告"), exportPanel);
    m_open->setObjectName("openGeneratedReportButton");
    m_open->setVisible(false);
    actions->addWidget(m_open);
    m_generate = new QPushButton(QStringLiteral("生成并打开"), exportPanel);
    m_generate->setObjectName("exportReportButton");
    m_generate->setMinimumSize(156, 42);
    actions->addWidget(m_generate);
    exportLayout->addLayout(actions);
    m_exportStatus = new QLabel(QStringLiteral("HTML 将用默认浏览器打开，PPTX 将用默认演示文稿程序打开。"), exportPanel);
    m_exportStatus->setObjectName("statusDetail");
    m_exportStatus->setTextFormat(Qt::PlainText);
    m_exportStatus->setWordWrap(true);
    exportLayout->addWidget(m_exportStatus);
    layout->addWidget(exportPanel);
    exportPanel->setVisible(appearancePanel != 0);
    connect(m_generate, &QPushButton::clicked, this, &AnalysisResultWidget::ExportClicked);
    connect(m_back, &QPushButton::clicked, this, [this] {
        m_readingPosition = m_summary->verticalScrollBar()->value();
        m_restoreReadingPosition = true;
        emit BackClicked();
    });
    connect(m_open, &QPushButton::clicked, this, &AnalysisResultWidget::OpenClicked);
    connect(m_reportType, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, &AnalysisResultWidget::SelectionChanged);
    connect(m_format, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, &AnalysisResultWidget::SelectionChanged);
}

void AnalysisResultWidget::SetSummary(const AnalysisSummary& summary)
{
    m_readingPosition = 0;
    m_restoreReadingPosition = false;
    m_company->setText(summary.company + QStringLiteral("  ·  ") + summary.period);
    m_context->setText(summary.context);
    const QList<QFrame*> oldCards = m_dashboard->findChildren<QFrame*>("analysisDashboardCard", Qt::FindDirectChildrenOnly);
    for (QFrame* card : oldCards) delete card;
    QGridLayout* dashboardLayout = qobject_cast<QGridLayout*>(m_dashboard->layout());
    for (int index = 0; index < summary.dashboardValues.size(); ++index)
    {
        const AnalysisDashboardValue& item = summary.dashboardValues.at(index);
        QFrame* card = new QFrame(m_dashboard);
        card->setObjectName("analysisDashboardCard");
        QVBoxLayout* cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(12, 7, 12, 7);
        cardLayout->setSpacing(3);
        QLabel* label = new QLabel(item.label, card);
        label->setObjectName("analysisDashboardLabel");
        label->setTextFormat(Qt::PlainText);
        QLabel* value = new QLabel(QString::number(item.percentage ? item.value * 100.0 : item.value, 'f', 2)
                                   + (item.percentage ? QStringLiteral("%") : summary.dashboardAmountUnit), card);
        value->setObjectName("analysisDashboardValue");
        value->setTextFormat(Qt::PlainText);
        cardLayout->addWidget(label);
        cardLayout->addWidget(value);
        dashboardLayout->addWidget(card, index / 4, index % 4);
    }
    m_dashboard->setVisible(!summary.dashboardValues.isEmpty());
    QString html = QStringLiteral("<h2><a name=\"financial\"></a>财务分析</h2>")
            + List(QStringLiteral("经营优势"), summary.financialAdvantages)
            + List(QStringLiteral("需关注的问题"), summary.financialRisks)
            + List(QStringLiteral("应对建议"), summary.financialActions)
            + Paragraph(summary.financialConclusion)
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
    if (m_appearancePanel) m_appearancePanel->setEnabled(!busy);
    m_back->setEnabled(!busy);
    m_open->setEnabled(!busy);
}

void AnalysisResultWidget::SetExportStatus(const QString& message, bool canOpen)
{
    m_exportStatus->setText(message);
    if (!m_appearancePanel) m_context->setText(message);
    m_open->setVisible(canOpen);
}

void AnalysisResultWidget::SetDocument(const QString& html, const QString& path)
{
    m_readingPosition = 0;
    m_restoreReadingPosition = false;
    m_company->setText(QFileInfo(path).fileName());
    m_context->setText(QStringLiteral("文字和表格视图；完整图表请在浏览器中查看。HTML 和 PPTX 已保存在同一报告目录。"));
    m_dashboard->hide();
    m_summary->document()->setBaseUrl(QUrl::fromLocalFile(path));
    m_reading->SetHtml(html, path);
}

void AnalysisResultWidget::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    if (!m_restoreReadingPosition) return;
    m_restoreReadingPosition = false;
    // Switching the stack can temporarily resize the reader to the upload
    // page's height. Restore only after the visible page has been laid out.
    QTimer::singleShot(0, this, [this] {
        m_summary->verticalScrollBar()->setValue(m_readingPosition);
    });
}
