#include "originalreportbutton.h"
#include "analysisresultwidget.h"
#include "readingview.h"

#include <QComboBox>
#include <QFrame>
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
#include <QButtonGroup>
#include <QCheckBox>
#include <QGroupBox>
#include <QRadioButton>
#include <QSignalBlocker>
#include <QToolButton>
#include <QPainter>
#include <QStyleOptionButton>

namespace
{
class ReportThemeTile : public QToolButton
{
public:
    explicit ReportThemeTile(QWidget* parent) : QToolButton(parent) {}
protected:
    void paintEvent(QPaintEvent* event) override
    {
        QToolButton::paintEvent(event);
        QPainter painter(this);
        QStyleOptionButton marker;
        marker.initFrom(this);
        marker.rect = QRect(7, height() - 25, 15, 15);
        marker.state &= ~(QStyle::State_On | QStyle::State_Off | QStyle::State_HasFocus);
        marker.state |= isChecked() ? QStyle::State_On : QStyle::State_Off;
        style()->drawPrimitive(QStyle::PE_IndicatorRadioButton, &marker, &painter, this);
    }
};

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

QString Findings(const QString& title, const QStringList& names, const QStringList& descriptions)
{
    if (names.isEmpty()) return QString();
    QString html = QStringLiteral("<h3>%1</h3>").arg(title.toHtmlEscaped());
    for (int index = 0; index < names.size(); ++index)
        html += QStringLiteral("<h4>%1）%2</h4>%3").arg(index + 1)
            .arg(names.at(index).toHtmlEscaped(), Paragraph(descriptions.value(index)));
    return html;
}
}

AnalysisResultWidget::AnalysisResultWidget(QWidget* appearancePanel, QWidget* parent)
    : QWidget(parent), m_appearancePanel(appearancePanel)
{
    setObjectName("analysisResultPage");
    if (appearancePanel && qobject_cast<QGridLayout*>(appearancePanel->layout())
            && appearancePanel->findChild<QComboBox*>("financialHtmlThemeCombo"))
    {
        BuildFinancialPage();
        return;
    }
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
    m_reportType->addItem(QStringLiteral("财务状况分析报告"), QStringLiteral("financial"));
    m_reportType->addItem(QStringLiteral("税务风险评估报告"), QStringLiteral("tax"));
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
    if (m_hideCompany)
    {
        m_financialSummary = summary;
        m_readingPosition = 0;
        m_restoreReadingPosition = false;
        RenderFinancialSummary();
        SetBusy(false);
        SetExportStatus(QStringLiteral("选择风格及模式，再生成财务或税务报告。"), false);
        return;
    }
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
    m_generate->setText(m_appearancePanel ? QStringLiteral("生成财务状况分析报告")
        : (busy ? QStringLiteral("正在生成…") : QStringLiteral("生成并打开")));
    if (m_taxGenerate) m_taxGenerate->setText(busy && ReportType() == QStringLiteral("tax")
        ? QStringLiteral("正在生成…") : QStringLiteral("生成税务风险评估报告"));
    if (m_appearancePanel && busy && ReportType() == QStringLiteral("financial"))
        m_generate->setText(QStringLiteral("正在生成…"));
    m_reportType->setEnabled(!busy);
    m_format->setEnabled(!busy);
    if (m_appearancePanel) m_appearancePanel->setEnabled(!busy);
    m_back->setEnabled(!busy);
    m_open->setEnabled(!busy);
    if (m_taxGenerate) m_taxGenerate->setEnabled(!busy);
    if (m_hideCompany) m_hideCompany->setEnabled(!busy);
    if (m_htmlMode) m_htmlMode->setEnabled(!busy);
    if (m_pptMode) m_pptMode->setEnabled(!busy);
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

void AnalysisResultWidget::BuildFinancialPage()
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 10, 10, 8);
    layout->setSpacing(6);
    QHBoxLayout* header = new QHBoxLayout;
    m_back = new OriginalReportButton(QStringLiteral("返回"), "return", this);
    m_back->setObjectName("financialReportBack");
    m_back->setMinimumSize(124, 30);
    m_company = new QLabel(this);
    m_company->setObjectName("summaryCompany");
    m_company->setTextFormat(Qt::PlainText);
    m_period = new QLabel(this);
    m_period->setObjectName("summaryPeriod");
    m_period->setTextFormat(Qt::PlainText);
    m_hideCompany = new QCheckBox(QStringLiteral("报告中隐藏公司名称中间的字号"), this);
    m_hideCompany->setObjectName("resultHideCompany");
    m_hideCompany->setChecked(true);
    header->addWidget(m_back);
    header->addSpacing(15);
    header->addWidget(m_company, 1);
    header->addWidget(m_period);
    header->addSpacing(15);
    header->addWidget(m_hideCompany);
    layout->addLayout(header);
    m_context = new QLabel(this);
    m_context->hide();
    m_dashboard = new QFrame(this);
    m_dashboard->hide();
    m_summary = new QTextBrowser(this);
    m_summary->setObjectName("analysisSummaryBrowser");
    m_summary->setAccessibleName(QStringLiteral("完整财务分析与税务分析"));
    m_reading = new ReadingView(m_summary, this);
    m_reading->setProperty("fullWidth", true);
    m_reading->AddSection(QStringLiteral("财务分析"), QStringLiteral("financial"));
    m_reading->AddSection(QStringLiteral("税务分析"), QStringLiteral("tax"));
    m_summary->document()->setDocumentMargin(9);
    m_summary->document()->setDefaultStyleSheet(QStringLiteral(
        "body{color:#202020;}h2{font-size:13pt;margin:6px 0;}h3{font-size:13pt;margin:12px 0 4px;}"
        "h4{font-size:12pt;margin:10px 0 4px;}p{margin:4px 0 10px 26px;line-height:145%;}"));
    layout->addWidget(m_reading, 1);
    QHBoxLayout* modeRow = new QHBoxLayout;
    m_reportType = new QComboBox(this);
    m_reportType->setObjectName("reportTypeSelect");
    m_reportType->addItem(QStringLiteral("财务状况分析报告"), QStringLiteral("financial"));
    m_reportType->addItem(QStringLiteral("税务风险评估报告"), QStringLiteral("tax"));
    m_reportType->hide();
    m_format = new QComboBox(this);
    m_format->setObjectName("reportFormatSelect");
    m_format->addItem(QStringLiteral("图文模式"), QStringLiteral("html"));
    m_format->addItem(QStringLiteral("PPT 模式"), QStringLiteral("pptx"));
    m_format->hide();
    modeRow->addStretch();
    QButtonGroup* modes = new QButtonGroup(this);
    m_htmlMode = new QRadioButton(QStringLiteral("图文模式"), this);
    m_htmlMode->setObjectName("reportHtmlMode");
    m_pptMode = new QRadioButton(QStringLiteral("PPT 模式"), this);
    m_pptMode->setObjectName("reportPptMode");
    modes->addButton(m_htmlMode, 0);
    modes->addButton(m_pptMode, 1);
    m_htmlMode->setChecked(true);
    modeRow->addWidget(m_htmlMode);
    modeRow->addSpacing(16);
    modeRow->addWidget(m_pptMode);
    modeRow->addStretch();
    layout->addLayout(modeRow);
    QGroupBox* themes = new QGroupBox(QStringLiteral("主题风格选择"), this);
    themes->setObjectName("reportThemeChoices");
    QVBoxLayout* themeLayout = new QVBoxLayout(themes);
    themeLayout->setContentsMargins(7, 15, 7, 4);
    QGridLayout* tiles = qobject_cast<QGridLayout*>(m_appearancePanel->layout());
    for (QLabel* label : m_appearancePanel->findChildren<QLabel*>()) label->hide();
    for (QComboBox* combo : m_appearancePanel->findChildren<QComboBox*>()) combo->hide();
    QButtonGroup* choices = new QButtonGroup(this);
    for (int index = 0; index < 6; ++index)
    {
        QToolButton* button = new ReportThemeTile(m_appearancePanel);
        button->setObjectName("reportThemeTile");
        button->setCheckable(true);
        button->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        button->setIconSize(QSize(128, 140));
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        button->setMinimumWidth(0);
        button->setMinimumHeight(168);
        choices->addButton(button, index);
        tiles->addWidget(button, 2, index);
        tiles->setColumnStretch(index, 1);
        m_themeButtons.append(button);
        connect(button, &QToolButton::clicked, this, [this, index] {
            const QList<AnalysisParameterOption> options = Format() == QStringLiteral("html")
                ? FinancialHtmlThemeOptions() : PresentationThemeOptions();
            if (index >= options.size()) return;
            const QString value = options.at(index).value;
            const QStringList names = Format() == QStringLiteral("html")
                ? QStringList({QStringLiteral("financialHtmlThemeCombo"), QStringLiteral("taxHtmlThemeCombo")})
                : QStringList({QStringLiteral("pptThemeCombo")});
            for (const QString& name : names)
                if (QComboBox* combo = m_appearancePanel->findChild<QComboBox*>(name))
                    combo->setCurrentIndex(combo->findData(value));
            RefreshThemes();
        });
    }
    themeLayout->addWidget(m_appearancePanel);
    layout->addWidget(themes);
    QHBoxLayout* actions = new QHBoxLayout;
    actions->addStretch();
    m_generate = new OriginalReportButton(QStringLiteral("生成财务状况分析报告"), "dccwtj", this);
    m_generate->setObjectName("exportReportButton");
    m_generate->setMinimumSize(220, 32);
    m_taxGenerate = new OriginalReportButton(QStringLiteral("生成税务风险评估报告"), "dcswtj", this);
    m_taxGenerate->setObjectName("exportTaxReportButton");
    m_taxGenerate->setMinimumSize(220, 32);
    actions->addWidget(m_generate);
    actions->addSpacing(48);
    actions->addWidget(m_taxGenerate);
    actions->addStretch();
    layout->addLayout(actions);
    m_open = new QPushButton(QStringLiteral("再次打开报告"), this);
    m_open->setObjectName("openGeneratedReportButton");
    m_open->hide();
    m_exportStatus = new QLabel(this);
    m_exportStatus->setObjectName("financialExportStatus");
    m_exportStatus->setWordWrap(true);
    m_exportStatus->setTextFormat(Qt::PlainText);
    QHBoxLayout* statusRow = new QHBoxLayout;
    statusRow->addWidget(m_exportStatus, 1);
    statusRow->addWidget(m_open);
    layout->addLayout(statusRow);
    QPushButton* share = new QPushButton(QStringLiteral("分享该报告（尚未接入）"), this);
    share->setObjectName("shareFinancialReport");
    share->setToolTip(QStringLiteral("尚未接入报告分享服务；不会上传企业资料。"));
    share->setEnabled(false);
    layout->addWidget(share, 0, Qt::AlignCenter);
    connect(m_generate, &QPushButton::clicked, this, [this] {
        m_reportType->setCurrentIndex(0);
        emit ExportClicked();
    });
    connect(m_taxGenerate, &QPushButton::clicked, this, [this] {
        m_reportType->setCurrentIndex(1);
        emit ExportClicked();
    });
    connect(m_back, &QPushButton::clicked, this, [this] {
        m_readingPosition = m_summary->verticalScrollBar()->value();
        m_restoreReadingPosition = true;
        emit BackClicked();
    });
    connect(m_open, &QPushButton::clicked, this, &AnalysisResultWidget::OpenClicked);
    connect(m_htmlMode, &QRadioButton::clicked, this, [this] { m_format->setCurrentIndex(0); });
    connect(m_pptMode, &QRadioButton::clicked, this, [this] { m_format->setCurrentIndex(1); });
    connect(m_format, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, [this](int index) {
        m_htmlMode->setChecked(index == 0);
        m_pptMode->setChecked(index == 1);
        RefreshThemes();
        emit SelectionChanged();
    });
    connect(m_reportType, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, &AnalysisResultWidget::SelectionChanged);
    connect(m_hideCompany, &QCheckBox::toggled, this, [this](bool hidden) {
        const int position = m_summary->verticalScrollBar()->value();
        RenderFinancialSummary();
        m_summary->verticalScrollBar()->setValue(position);
        emit CompanyHiddenChanged(hidden);
    });
    RefreshThemes();
}

void AnalysisResultWidget::RefreshThemes()
{
    if (!m_appearancePanel || m_themeButtons.isEmpty()) return;
    const bool html = Format() == QStringLiteral("html");
    const QString name = html ? (ReportType() == QStringLiteral("financial")
        ? QStringLiteral("financialHtmlThemeCombo") : QStringLiteral("taxHtmlThemeCombo")) : QStringLiteral("pptThemeCombo");
    QComboBox* combo = m_appearancePanel->findChild<QComboBox*>(name);
    if (!combo) return;
    const QList<AnalysisParameterOption> options = html ? FinancialHtmlThemeOptions() : PresentationThemeOptions();
    const QStringList labels = html ? QStringList({QStringLiteral("活泼风格"), QStringLiteral("暗黑科技风格"),
        QStringLiteral("正式汇报风格"), QStringLiteral("复古风格"), QStringLiteral("简约风格"), QStringLiteral("随机风格")})
        : QStringList({QStringLiteral("蓝色商务风格"), QStringLiteral("暗黑科技风格"), QStringLiteral("红色热烈风格"),
            QStringLiteral("清凉薄爽风格"), QStringLiteral("纯白简约风格"), QStringLiteral("多彩绚丽风格")});
    for (QLabel* label : m_appearancePanel->findChildren<QLabel*>()) label->hide();
    for (int index = 0; index < m_themeButtons.size(); ++index)
    {
        QToolButton* button = m_themeButtons.at(index);
        button->setText(labels.at(index));
        button->setAccessibleName(labels.at(index));
        button->setToolTip(index == 5 ? (html ? QStringLiteral("随机选择现有图文主题；缩略图为其中一种示例。")
            : QStringLiteral("按页面循环混用前五套模板，保留各页原有样式。")) : labels.at(index));
        button->setChecked(options.at(index).value == combo->currentData().toString());
        button->setIcon(QIcon(QStringLiteral(":/report-previews/%1-%2.png")
            .arg(html ? QStringLiteral("html") : QStringLiteral("ppt"), options.at(index).value)));
    }
}

void AnalysisResultWidget::SetCompanyHidden(bool hidden)
{
    if (!m_hideCompany || m_hideCompany->isChecked() == hidden) return;
    m_hideCompany->setChecked(hidden);
}

void AnalysisResultWidget::RenderFinancialSummary()
{
    if (!m_hideCompany) return;
    const AnalysisSummary& summary = m_financialSummary;
    const QString company = AnalysisDisplayCompany(summary.company, m_hideCompany->isChecked());
    m_company->setText(QStringLiteral("企业名称：%1").arg(company));
    m_period->setText(QStringLiteral("报表所属期：%1").arg(summary.period));
    QString html = QStringLiteral("<h2><a name=\"financial\"></a>财务状况分析结论如下：</h2>")
        + Findings(QStringLiteral("经营优势"), summary.financialAdvantages, summary.financialAdvantageDetails)
        + Findings(QStringLiteral("风险与挑战"), summary.financialRisks, summary.financialRiskDetails)
        + Findings(QStringLiteral("建议方向"), summary.financialActions, summary.financialActionDetails)
        + QStringLiteral("<h3>财务状况综合分析</h3>") + Paragraph(summary.financialConclusion)
        + QStringLiteral("<h2><a name=\"tax\"></a>接下来分析税务风险状态：</h2>")
        + Paragraph(QStringLiteral("税务风险总体得分：%1 分（满分100分）").arg(summary.taxScore))
        + Paragraph(summary.taxTitle) + Paragraph(summary.taxConclusion)
        + Findings(QStringLiteral("需要关注的维度"), summary.taxRisks, summary.taxRiskDetails)
        + Findings(QStringLiteral("表现优秀的维度"), summary.taxAdvantages, summary.taxAdvantageDetails)
        + Paragraph(QStringLiteral("本分析属于核验提示，不构成违法、补税或处罚结论。"));
    if (m_hideCompany->isChecked() && !summary.company.isEmpty())
        html.replace(summary.company.toHtmlEscaped(), company.toHtmlEscaped());
    m_reading->SetHtml(html, summary.analysisId);
}
