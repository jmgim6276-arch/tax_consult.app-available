#include "footerreading.h"
#include <QPushButton>
#include "analysisworkspace.h"
#include "customererror.h"
#include "invoiceprocessingpanel.h"
#include "invoiceprocessingpdfpanel.h"
#include "invoiceturnoverpanel.h"
#include "payslippanel.h"

#include "analysisparameterswidget.h"
#include "fileslotwidget.h"
#include "inputfeedback.h"
#include "invoicenotice.h"
#include "stepindicator.h"
#include "analysisresultwidget.h"
#include "inlinepreviewwidget.h"
#include "financialmetriccard.h"
#include "financialmetriclayout.h"

#include <QEasingCurve>
#include <QFrame>
#include <QGraphicsOpacityEffect>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPen>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QSignalBlocker>
#include <QStyle>
#include <QVBoxLayout>
#include <QComboBox>
#include <QSettings>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QStackedWidget>
#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QScrollArea>
#include <QScrollBar>
#include <QTimer>
#include <QDesktopServices>
#include <QUrl>
#include <QCheckBox>
#include <QFileDialog>
#include <QFontMetrics>
#include <QDialog>
#include <QDialogButtonBox>

namespace {
QScrollArea* WorkspaceScrollArea(QWidget* workspace)
{
    for (QWidget* parent = workspace->parentWidget(); parent; parent = parent->parentWidget())
        if (QScrollArea* area = qobject_cast<QScrollArea*>(parent)) return area;
    return 0;
}
// QScrollArea queries the outer layout's height-for-width. Only the visible
// page may contribute; QStackedLayout also measures hidden upload controls.
class AnalysisPageLayout : public QVBoxLayout
{
public:
    explicit AnalysisPageLayout(QWidget* parent) : QVBoxLayout(parent) {}
    QStackedWidget* pages = 0;
    int heightForWidth(int width) const override
    {
        if (!pages || !pages->currentWidget()) return QVBoxLayout::heightForWidth(width);
        QWidget* page = pages->currentWidget();
        return page->hasHeightForWidth() ? page->heightForWidth(width) : page->minimumSizeHint().height();
    }
    int minimumHeightForWidth(int width) const override { return heightForWidth(width); }
};
}

AnalysisWorkspace::AnalysisWorkspace(const AnalysisModuleDefinition& definition, QWidget* parent)
    : QWidget(parent),
      m_definition(definition),
      m_parametersWidget(0),
      m_stepIndicator(0),
      m_statusBanner(0),
      m_statusIcon(0),
      m_statusTitle(0),
      m_statusDetail(0),
      m_generateButton(0),
      m_htmlThemeCombo(0),
      m_taxHtmlThemeCombo(0),
      m_pptThemeCombo(0),
      m_statusAnimation(0),
      m_generateAnimation(0),
      m_validationPassed(false),
      m_generating(false),
      m_reportReady(false),
      m_freshParametersRequired(false),
      m_validationSequence(0),
      m_activeValidationRequest(0),
      m_generationSequence(0),
      m_activeGenerationRequest(0),
      m_pages(0), m_uploadPage(0), m_themesPanel(0), m_resultPage(0), m_inlinePreview(0),
      m_exporting(false), m_inlineExport(false)
{
    setObjectName("analysisWorkspace");

    AnalysisPageLayout* outerLayout = new AnalysisPageLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    m_pages = new QStackedWidget(this);
    outerLayout->pages = m_pages;
    m_pages->setObjectName("analysisPages");
    // Hidden upload controls must not impose their minimum height on the reader.
    connect(m_pages, &QStackedWidget::currentChanged, this, [this](int current) {
        for (int i = 0; i < m_pages->count(); ++i) {
            const QSizePolicy::Policy policy = i == current ? QSizePolicy::Preferred : QSizePolicy::Ignored;
            m_pages->widget(i)->setSizePolicy(policy, policy);
        }
        m_pages->updateGeometry();
    });
    outerLayout->addWidget(m_pages);
    m_uploadPage = new QWidget(m_pages);
    m_pages->addWidget(m_uploadPage);
    QVBoxLayout* rootLayout = new QVBoxLayout(m_uploadPage);
    const bool invoiceWorkflow = m_definition.id == QStringLiteral("purchase-sales-invoices");
    const bool financialWorkflow = m_definition.id == QStringLiteral("financial-statements");
    rootLayout->setContentsMargins(invoiceWorkflow ? 16 : financialWorkflow ? 16 : 24,
                                   invoiceWorkflow ? 8 : financialWorkflow ? 10 : 18,
                                   invoiceWorkflow ? 16 : financialWorkflow ? 16 : 24,
                                   invoiceWorkflow ? 8 : financialWorkflow ? 10 : 18);
    rootLayout->setSpacing(0);

    QLabel* titleLabel = new QLabel(m_definition.title, this);
    titleLabel->setObjectName("pageTitle");

    QLabel* descriptionLabel = new QLabel(m_definition.description, this);
    descriptionLabel->setObjectName("pageDescription");
    descriptionLabel->setWordWrap(true);

    m_stepIndicator = new StepIndicator(this);
    if (m_definition.id == QStringLiteral("financial-statements"))
        m_stepIndicator->SetLabels(QStringList() << QStringLiteral("导入") << QStringLiteral("核对")
                                              << QStringLiteral("分析") << QStringLiteral("报告"));

    m_parametersWidget = new AnalysisParametersWidget(this);
    if (financialWorkflow) m_parametersWidget->UseFinancialOverviewLayout();
    if (financialWorkflow)
    {
        AnalysisParameters defaults;
        defaults.industry = QStringLiteral("software-internet");
        defaults.taxpayerType = QStringLiteral("small-scale");
        defaults.enterpriseSize = QStringLiteral("small-micro");
        defaults.region = QStringLiteral("town");
        m_parametersWidget->SetParameters(defaults);
    }
    connect(m_parametersWidget, &AnalysisParametersWidget::ParametersChanged,
            this, &AnalysisWorkspace::HandleParametersChanged);

    QGridLayout* filesLayout = new QGridLayout();
    filesLayout->setSpacing(10);
    for (int index=0; index<m_definition.files.count(); ++index)
    {
        const FileRequirement& requirement = m_definition.files.at(index);
        FileSlotWidget* fileSlot = new FileSlotWidget(requirement, this, true);
        m_fileSlots.append(fileSlot);
        if (financialWorkflow) fileSlot->hide();
        else if (invoiceWorkflow) { /* Added beside the matching real-record table below. */ }
        else if (m_definition.files.count() == 1)
            filesLayout->addWidget(fileSlot, 0, 0, 1, 2);
        else
            filesLayout->addWidget(fileSlot, index / 2, index % 2);
        connect(fileSlot, &FileSlotWidget::FileChanged,
                this, &AnalysisWorkspace::HandleFileChanged);
    }
    filesLayout->setColumnStretch(0, 1);
    filesLayout->setColumnStretch(1, 1);
    if (financialWorkflow) delete filesLayout;

    if (financialWorkflow)
    {
        m_financialDashboard = new QFrame(m_uploadPage);
        m_financialDashboard->setObjectName("financialOverview");
        QVBoxLayout* overviewLayout = new QVBoxLayout(m_financialDashboard);
        overviewLayout->setContentsMargins(0, 0, 0, 0);
        overviewLayout->setSpacing(7);
        QHBoxLayout* identity = new QHBoxLayout;
        m_financialCompany = new QLabel(m_financialDashboard);
        m_financialCompany->setObjectName("financialOverviewCompany");
        m_financialCompany->setTextFormat(Qt::PlainText);
        m_financialPeriod = new QLabel(m_financialDashboard);
        m_financialPeriod->setObjectName("financialOverviewPeriod");
        m_financialPeriod->setTextFormat(Qt::PlainText);
        identity->addWidget(m_financialCompany, 1);
        identity->addWidget(m_financialPeriod, 0, Qt::AlignRight);
        m_hideCompany = new QCheckBox(QStringLiteral("报告中隐藏公司名称中间的字号"), m_financialDashboard);
        m_hideCompany->setObjectName("financialHideCompany");
        m_hideCompany->setChecked(true);
        identity->addWidget(m_hideCompany);
        overviewLayout->addLayout(identity);
        m_financialDashboard->setMinimumHeight(368);
        auto* cardGrid = new FinancialMetricLayout;
        const QStringList labels = QStringList()
            << QStringLiteral("收入金额") << QStringLiteral("成本金额")
            << QStringLiteral("税金金额") << QStringLiteral("费用金额（期间费用）")
            << QStringLiteral("利润金额（利润总额）") << QStringLiteral("营业利润率")
            << QStringLiteral("毛利率") << QStringLiteral("净利率");
        for (int index = 0; index < labels.size(); ++index)
        {
            FinancialMetricCard* card = new FinancialMetricCard(index, labels.at(index), m_financialDashboard);
            m_metricCards.append(card);
            cardGrid->addWidget(card);
        }
        overviewLayout->addLayout(cardGrid, 1);
        UpdateFinancialDashboard(nullptr);
    }

    m_statusBanner = new QFrame(this);
    m_statusBanner->setObjectName("statusBanner");
    m_statusBanner->setProperty("state", "info");
    m_statusBanner->setMinimumHeight(financialWorkflow ? 42 : 62);

    QHBoxLayout* statusLayout = new QHBoxLayout(m_statusBanner);
    statusLayout->setContentsMargins(18, financialWorkflow ? 6 : 14,
                                    18, financialWorkflow ? 6 : 14);
    statusLayout->setSpacing(14);

    m_statusIcon = new QLabel(m_statusBanner);
    m_statusIcon->setObjectName("statusIcon");
    m_statusIcon->setFixedSize(28, 28);
    m_statusIcon->setAlignment(Qt::AlignCenter);

    QVBoxLayout* statusCopyLayout = new QVBoxLayout();
    statusCopyLayout->setContentsMargins(0, 0, 0, 0);
    statusCopyLayout->setSpacing(3);
    m_statusTitle = new QLabel(m_statusBanner);
    m_statusTitle->setObjectName("statusTitle");
    m_statusDetail = new QLabel(m_statusBanner);
    m_statusDetail->setObjectName("statusDetail");
    m_statusDetail->setWordWrap(true);
    statusCopyLayout->addWidget(m_statusTitle);
    statusCopyLayout->addWidget(m_statusDetail);

    statusLayout->addWidget(m_statusIcon);
    statusLayout->addLayout(statusCopyLayout, 1);

    QGraphicsOpacityEffect* opacityEffect = new QGraphicsOpacityEffect(m_statusBanner);
    opacityEffect->setOpacity(1.0);
    m_statusBanner->setGraphicsEffect(opacityEffect);
    m_statusAnimation = new QPropertyAnimation(opacityEffect, "opacity", this);
    m_statusAnimation->setDuration(180);
    m_statusAnimation->setEasingCurve(QEasingCurve::OutCubic);

    if (financialWorkflow)
        m_generateButton = new ReportMotion::Button(QStringLiteral("出具财税分析报告"), ReportMotion::Review, this);
    else {
        m_generateButton = new QPushButton(QStringLiteral("生成报告"), this);
        m_generateButton->setIcon(style()->standardIcon(QStyle::SP_DialogSaveButton));
    }
    m_generateButton->setObjectName("primaryButton");
    m_generateButton->setMinimumSize(168, 46);
    m_generateButton->setEnabled(false);
    m_generateButton->setAccessibleDescription(QStringLiteral("文件校验通过后可用"));

    QGraphicsOpacityEffect* generateOpacity = new QGraphicsOpacityEffect(m_generateButton);
    generateOpacity->setOpacity(1.0);
    m_generateButton->setGraphicsEffect(generateOpacity);
    m_generateAnimation = new QPropertyAnimation(generateOpacity, "opacity", this);
    m_generateAnimation->setDuration(180);
    m_generateAnimation->setEasingCurve(QEasingCurve::OutCubic);

    connect(m_generateButton, &QPushButton::clicked,
            this, &AnalysisWorkspace::HandleGenerateClicked);

    QGridLayout* actionLayout = new QGridLayout();
    actionLayout->setContentsMargins(0, 0, 0, 0);
    actionLayout->setSpacing(10);
    for (int column = 0; column < 3; ++column) actionLayout->setColumnStretch(column, 1);
    if (m_definition.id == QStringLiteral("financial-statements"))
    {
        m_themesPanel = new QWidget(this);
        QGridLayout* themesLayout = new QGridLayout(m_themesPanel);
        themesLayout->setContentsMargins(0, 0, 0, 0);
        themesLayout->setHorizontalSpacing(10);
        themesLayout->setVerticalSpacing(8);
        QLabel* themeLabel = new QLabel(QStringLiteral("财务 HTML 主题"), this);
        m_htmlThemeCombo = new QComboBox(this);
        m_htmlThemeCombo->setObjectName("financialHtmlThemeCombo");
        m_htmlThemeCombo->setAccessibleName(themeLabel->text());
        themeLabel->setBuddy(m_htmlThemeCombo);
        for (const AnalysisParameterOption& option : FinancialHtmlThemeOptions())
            m_htmlThemeCombo->addItem(option.label, option.value);
        QSettings settings;
        const QString saved = settings.value(QStringLiteral("reports/financialHtmlTheme"), QStringLiteral("random")).toString();
        const int selected = m_htmlThemeCombo->findData(saved);
        m_htmlThemeCombo->setCurrentIndex(selected >= 0 ? selected : m_htmlThemeCombo->findData(QStringLiteral("random")));
        m_htmlThemeCombo->setMinimumWidth(120);
        themesLayout->addWidget(themeLabel, 0, 0);
        themesLayout->addWidget(m_htmlThemeCombo, 0, 1);
        connect(m_htmlThemeCombo, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
                this, &AnalysisWorkspace::HandleReportThemeChanged);
        QLabel* taxThemeLabel = new QLabel(QStringLiteral("税务 HTML 主题"), this);
        m_taxHtmlThemeCombo = new QComboBox(this);
        m_taxHtmlThemeCombo->setObjectName("taxHtmlThemeCombo");
        m_taxHtmlThemeCombo->setAccessibleName(taxThemeLabel->text());
        taxThemeLabel->setBuddy(m_taxHtmlThemeCombo);
        for (const AnalysisParameterOption& option : FinancialHtmlThemeOptions())
            m_taxHtmlThemeCombo->addItem(option.label, option.value);
        const QString taxSaved = settings.value(QStringLiteral("reports/taxHtmlTheme"), QStringLiteral("random")).toString();
        const int taxSelected = m_taxHtmlThemeCombo->findData(taxSaved);
        m_taxHtmlThemeCombo->setCurrentIndex(taxSelected >= 0 ? taxSelected : m_taxHtmlThemeCombo->findData(QStringLiteral("random")));
        m_taxHtmlThemeCombo->setMinimumWidth(120);
        themesLayout->addWidget(taxThemeLabel, 0, 2);
        themesLayout->addWidget(m_taxHtmlThemeCombo, 0, 3);
        connect(m_taxHtmlThemeCombo, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
                this, &AnalysisWorkspace::HandleReportThemeChanged);
        QLabel* pptLabel = new QLabel(QStringLiteral("PPTX 模板"), this);
        m_pptThemeCombo = new QComboBox(this);
        m_pptThemeCombo->setObjectName("pptThemeCombo");
        m_pptThemeCombo->setAccessibleName(pptLabel->text());
        pptLabel->setBuddy(m_pptThemeCombo);
        for (const AnalysisParameterOption& option : PresentationThemeOptions())
            m_pptThemeCombo->addItem(option.label, option.value);
        const QString savedPpt = settings.value(QStringLiteral("reports/pptTheme"), QStringLiteral("commercial")).toString();
        const int pptIndex = m_pptThemeCombo->findData(savedPpt);
        m_pptThemeCombo->setCurrentIndex(pptIndex >= 0 ? pptIndex : 0);
        themesLayout->addWidget(pptLabel, 1, 0);
        themesLayout->addWidget(m_pptThemeCombo, 1, 1);
        connect(m_pptThemeCombo, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
                this, &AnalysisWorkspace::HandleReportThemeChanged);
    }
    m_resultPage = new AnalysisResultWidget(m_themesPanel, m_pages);
    m_pages->addWidget(m_resultPage);
    connect(m_resultPage, &AnalysisResultWidget::ExportClicked, this, &AnalysisWorkspace::HandleExportClicked);
    connect(m_resultPage, &AnalysisResultWidget::SelectionChanged, this, &AnalysisWorkspace::UpdateExportAppearance);
    connect(m_resultPage, &AnalysisResultWidget::OpenClicked, this, &AnalysisWorkspace::OpenGeneratedReport);
    if (m_hideCompany)
    {
        connect(m_hideCompany, &QCheckBox::toggled, this, [this](bool hidden) {
            UpdateFinancialIdentity();
            m_resultPage->SetCompanyHidden(hidden);
            m_generatedFile.clear();
            m_resultPage->SetExportStatus(QString());
        });
        connect(m_resultPage, &AnalysisResultWidget::CompanyHiddenChanged, m_hideCompany, &QCheckBox::setChecked);
    }
    connect(m_resultPage, &AnalysisResultWidget::BackClicked, this, [this] {
        m_pages->setCurrentWidget(m_uploadPage);
        if (QScrollArea* area = WorkspaceScrollArea(this))
        {
            const int position = m_uploadScrollPosition;
            QTimer::singleShot(0, this, [this, area, position] {
                if (m_pages->currentWidget() == m_uploadPage) area->verticalScrollBar()->setValue(position);
            });
        }
    });
    UpdateExportAppearance();
    m_inlinePreview = new InlinePreviewWidget(m_uploadPage);
    if (financialWorkflow) m_inlinePreview->hide();
    connect(m_inlinePreview, &InlinePreviewWidget::FullViewRequested, this, [this] {
        if (QScrollArea* area = WorkspaceScrollArea(this)) m_uploadScrollPosition = area->verticalScrollBar()->value();
        m_pages->setCurrentWidget(m_resultPage);
    });
    connect(m_inlinePreview, &InlinePreviewWidget::OpenRequested, this, [this] {
        const QString path = m_inlinePreview->ReportPath();
        if (!QFileInfo(path).isFile())
            SetStatus("warning", QStringLiteral("报告文件不可用"), QStringLiteral("文件已移动或删除，请重新生成报告。"));
        else if (!QDesktopServices::openUrl(QUrl::fromLocalFile(path)))
            SetStatus("warning", QStringLiteral("未能打开浏览器"), QStringLiteral("报告已保存，请检查默认浏览器后重试。"));
    });
    if (financialWorkflow)
    {
        actionLayout->addWidget(m_generateButton, 0, 1, Qt::AlignCenter);
        m_generateButton->setMinimumSize(220, 34);
    }
    else actionLayout->addWidget(m_generateButton, 0, 2, Qt::AlignRight);

    if (financialWorkflow)
    {
        titleLabel->hide();
        descriptionLabel->hide();
        m_stepIndicator->hide();
    }
    else if (!invoiceWorkflow)
    {
        titleLabel->setFixedHeight(42);
        descriptionLabel->setFixedHeight(24);
        rootLayout->addWidget(titleLabel);
        rootLayout->addSpacing(4);
        rootLayout->addWidget(descriptionLabel);
        rootLayout->addSpacing(10);
    }
    else
    {
        titleLabel->hide();
        descriptionLabel->hide();
    }

    QVBoxLayout* workflowLayout = rootLayout;
    if (invoiceWorkflow)
    {
        m_invoiceTabs = new QTabWidget(m_uploadPage);
        m_invoiceTabs->setObjectName("invoiceWorkflowTabs");
        m_invoicePdfPanel = new InvoiceProcessingPdfPanel(m_invoiceTabs);
        m_invoiceTabs->addTab(m_invoicePdfPanel, QStringLiteral("票据批量处理"));
        QWidget* analysisTab = new QWidget(m_invoiceTabs);
        workflowLayout = new QVBoxLayout(analysisTab);
        workflowLayout->setContentsMargins(12, 12, 12, 12);
        workflowLayout->setSpacing(0);
        m_invoiceTabs->addTab(analysisTab, QStringLiteral("进销项分析"));
        m_payslipPanel = new PayslipPanel(m_invoiceTabs);
        m_invoiceTabs->addTab(m_payslipPanel, QStringLiteral("发放工资条"));
        m_invoiceTabs->setCurrentWidget(analysisTab);
        rootLayout->addWidget(m_invoiceTabs);

        m_invoiceFileTable = new QTableWidget(m_definition.files.count(), 4, analysisTab);
        m_invoiceFileTable->setObjectName("invoiceSelectedFilesTable");
        m_invoiceFileTable->setHorizontalHeaderLabels(QStringList()
            << QStringLiteral("类别") << QStringLiteral("文件名")
            << QStringLiteral("格式") << QStringLiteral("状态"));
        m_invoiceFileTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
        m_invoiceFileTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
        m_invoiceFileTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
        m_invoiceFileTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
        m_invoiceFileTable->verticalHeader()->hide();
        m_invoiceFileTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        m_invoiceFileTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        m_invoiceFileTable->hide(); // Retained for state/compatibility; visible area follows the original two-table layout.
    }

    if (invoiceWorkflow)
    {
        delete filesLayout;
        m_invoicePanel = new InvoiceProcessingAnalysisPanel(m_invoiceTabs->widget(1));
        m_invoicePanel->selectFile = [this](int direction, const QString& path) {
            if (path.isEmpty()) return;
            if (!m_definition.files.at(direction).extensions.contains(QFileInfo(path).suffix(), Qt::CaseInsensitive)) {
                InputFeedback::Show(m_invoicePanel, QStringLiteral("请导入电子税务局导出的进项或销项 Excel 文件（XLS、XLSX）。"));
                return;
            }
            m_fileSlots.at(direction)->SetFilePath(path);
        };
        m_invoicePanel->clearFile = [this](int direction) {
            m_fileSlots.at(direction)->ClearFile();
        };
        for (int direction = 0; direction < 2; ++direction)
        {
            m_fileSlots.at(direction)->hide();
            m_invoiceDetailTables[direction] = m_invoicePanel->tables[direction];
            m_invoiceCounts[direction] = m_invoicePanel->counts[direction];
            connect(m_fileSlots.at(direction), &FileSlotWidget::FileChanged, this,
                    [this, direction](const QString&, const QString& path) {
                m_invoicePanel->SetFile(direction, path);
            });
        }
        workflowLayout->addWidget(m_invoicePanel, 1);
        m_parametersWidget->hide();
        QHBoxLayout* parameterRow = new QHBoxLayout;
        parameterRow->addWidget(new QLabel(QStringLiteral("行业设置"), this));
        QComboBox* sourceIndustry = m_parametersWidget->findChild<QComboBox*>("analysisIndustrySelect");
        QComboBox* industry = new QComboBox(this);
        industry->setObjectName("invoiceIndustrySelect");
        industry->setModel(sourceIndustry->model()); industry->setCurrentIndex(sourceIndustry->currentIndex());
        industry->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        industry->setMinimumContentsLength(12);
        connect(industry, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), sourceIndustry, &QComboBox::setCurrentIndex);
        connect(sourceIndustry, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), industry, &QComboBox::setCurrentIndex);
        parameterRow->addWidget(industry);
        parameterRow->addStretch();
        workflowLayout->addLayout(parameterRow);
        m_invoiceImportStatus = new QLabel(QStringLiteral("选择进项或销项 Excel 并选择行业后，即可生成报告。"), this);
        m_invoiceImportStatus->setObjectName("invoiceImportStatus");
        m_invoiceImportStatus->setTextFormat(Qt::PlainText); m_invoiceImportStatus->setWordWrap(true);
        m_invoiceImportStatus->setMaximumHeight(42);
        workflowLayout->addWidget(m_invoiceImportStatus);
        m_generateButton->setMinimumHeight(34);
        actionLayout->removeWidget(m_generateButton);
        actionLayout->addWidget(m_generateButton, 0, 0, Qt::AlignCenter);
        m_invoiceTurnoverPanel = new InvoiceTurnoverPanel(this);
        m_invoiceTurnoverPanel->SetAuthorization(m_invoiceAuthorization);
        actionLayout->addWidget(m_invoiceTurnoverPanel, 0, 1, Qt::AlignCenter);
        m_inlinePreview->hide();
        m_statusBanner->setMinimumHeight(36);
        m_stepIndicator->hide();
    }
    else if (financialWorkflow)
    {
        QHBoxLayout* importRow = new QHBoxLayout;
        importRow->setSpacing(8);
        QPushButton* importButton = new QPushButton(QStringLiteral("导入财务报表（Excel或PDF格式）"), m_uploadPage);
        importButton->setObjectName("financialImportButton");
        importButton->setMinimumHeight(32);
        connect(importButton, &QPushButton::clicked, this, &AnalysisWorkspace::ImportFinancialFiles);
        QLabel* instructions = new QLabel(QStringLiteral("同一企业、同一期间的两张表可合在一份文件中，也可同时选择两份或分次补充。"), m_uploadPage);
        instructions->setObjectName("financialImportInstructions");
        instructions->setWordWrap(true);
        importRow->addWidget(importButton);
        m_supplement = new QPushButton(m_uploadPage);
        m_supplement->setObjectName("financialSupplementButton");
        m_supplement->setMinimumHeight(32);
        m_supplement->hide();
        importRow->addWidget(m_supplement);
        connect(m_supplement, &QPushButton::clicked, this, [this] {
            const auto revision = m_validationSequence;
            const auto path = QFileDialog::getOpenFileName(this, m_supplement->text(),
                QString(), QStringLiteral("财务报表 (*.xls *.xlsx *.pdf)"));
            if (!path.isEmpty() && revision == m_validationSequence)
                ApplyFinancialSelection({path}, true);
        });
        importRow->addWidget(instructions, 1);
        workflowLayout->addLayout(importRow);
        m_importedFiles = new QLabel(QStringLiteral("尚未导入财务报表"), m_uploadPage);
        m_importedFiles->setObjectName("financialImportedFiles");
        m_importedFiles->setTextFormat(Qt::PlainText);
        m_importedFiles->setFixedHeight(22);
        workflowLayout->addWidget(m_importedFiles);
        workflowLayout->addSpacing(6);
        workflowLayout->addWidget(m_financialDashboard, 1);
        QLabel* parameterNotice = new QLabel(
            QStringLiteral("以下为预设分析参数，请核对；调整参数不改变上方财务指标"), m_uploadPage);
        parameterNotice->setObjectName("financialParameterNotice");
        parameterNotice->setStyleSheet(FooterReading::secondaryCss());
        parameterNotice->setFixedHeight(24);
        parameterNotice->setAlignment(Qt::AlignCenter);
        workflowLayout->addWidget(parameterNotice);
        workflowLayout->addSpacing(4);
        m_parametersWidget->setFixedHeight(194);
        workflowLayout->addWidget(m_parametersWidget);
    }
    else
    {
        workflowLayout->addWidget(m_parametersWidget);
        workflowLayout->addSpacing(10);
        workflowLayout->addWidget(m_stepIndicator);
        workflowLayout->addSpacing(10);
        workflowLayout->addLayout(filesLayout);
    }
    workflowLayout->addSpacing(financialWorkflow || invoiceWorkflow ? 2 : 10);
    workflowLayout->addWidget(m_statusBanner);
    workflowLayout->addSpacing(financialWorkflow || invoiceWorkflow ? 2 : 10);
    workflowLayout->addLayout(actionLayout);
    if (!financialWorkflow && !invoiceWorkflow)
    {
        workflowLayout->addSpacing(8);
        workflowLayout->addWidget(m_inlinePreview);
    }

    UpdateWorkflowState();
}

void AnalysisWorkspace::SetAuthorization(WorkAuthorization* authorization)
{
    WorkAuthorization* resolved = InvoicePdfAuthorization(authorization);
    if (m_invoiceAuthorization != resolved) {
        m_activeInvoiceImportRequest = 0; ++m_invoiceImportSequence;
        m_invoiceImportedPreview = InvoicePreviewData();
        if (m_invoicePanel) { InvalidateAnalysisState(); RefreshGenerateButton(); }
    }
    m_invoiceAuthorization = resolved;
    if (m_invoicePdfPanel) m_invoicePdfPanel->SetAuthorization(resolved);
    if (m_payslipPanel) m_payslipPanel->SetAuthorization(resolved);
    if (m_invoiceTurnoverPanel) m_invoiceTurnoverPanel->SetAuthorization(resolved);
}

void AnalysisWorkspace::SetPayslipService(PayslipService* service)
{
    if (m_payslipPanel) m_payslipPanel->SetService(service);
}

void AnalysisWorkspace::RequestInvoiceImport()
{
    if (!m_invoicePanel) return;
    QStringList files;
    for (FileSlotWidget* slot : m_fileSlots) files.append(slot->FilePath());
    m_invoiceImportFiles = files;
    m_activeInvoiceImportRequest = ++m_invoiceImportSequence;
    if (files.value(0).isEmpty() && files.value(1).isEmpty()) {
        m_activeInvoiceImportRequest = 0;
        m_invoiceImportedPreview = InvoicePreviewData(); m_invoicePreview = m_invoiceImportedPreview;
        m_invoicePanel->SetPreview(m_invoicePreview);
        m_invoiceImportStatus->clear();
        m_invoiceImportStatus->setToolTip(QString());
        return;
    }
    m_invoiceImportRevision = m_invoiceAuthorization ? m_invoiceAuthorization->Revision() : 0;
    if (!m_invoiceAuthorization || !m_invoiceAuthorization->Allows(QStringLiteral("purchase-sales-invoices"))) {
        m_activeInvoiceImportRequest = 0;
        m_invoiceImportStatus->setText(QStringLiteral("当前账号无票据处理权限，请重新登录。"));
        CustomerError::Show(m_invoicePanel, m_invoiceImportStatus->text());
        return;
    }
    m_invoiceImportStatus->setText(QStringLiteral("正在读取发票 Excel…"));
    emit InvoiceImportRequested(m_activeInvoiceImportRequest, m_invoiceImportRevision, files);
}

void AnalysisWorkspace::SetInvoiceImportResult(quint64 requestId, quint64 revision, bool passed,
                                              const QString& message, const InvoicePreviewData& preview)
{
    if (!m_invoicePanel || requestId == 0 || requestId != m_activeInvoiceImportRequest) return;
    QStringList files; for (FileSlotWidget* slot : m_fileSlots) files.append(slot->FilePath());
    if (files != m_invoiceImportFiles) return;
    m_activeInvoiceImportRequest = 0;
    if (!m_invoiceAuthorization || revision != m_invoiceImportRevision
            || m_invoiceAuthorization->Revision() != revision
            || !m_invoiceAuthorization->Allows(QStringLiteral("purchase-sales-invoices"))) {
        m_invoiceImportedPreview = InvoicePreviewData(); m_invoicePreview = m_invoiceImportedPreview;
        m_invoicePanel->SetPreview(m_invoicePreview);
        m_invoiceImportStatus->setText(QStringLiteral("读取期间授权已变化，请重新导入。"));
        if (!m_invoiceImportStatus->property("errorPrompted").toBool())
            CustomerError::Show(m_invoicePanel, m_invoiceImportStatus->text());
        return;
    }
    m_invoiceImportedPreview = preview; m_invoicePreview = preview;
    m_invoicePanel->SetPreview(preview);
    const auto hint = passed ? QString() : CustomerError::Safe(message, InputFeedback::Guidance(message,
        QStringLiteral("请确认上传的是进项或销项 Excel 明细表，包含发票号码、开票日期和金额。")));
    m_invoiceImportStatus->setText(hint);
    m_invoiceImportStatus->setToolTip(hint);
    m_invoiceImportStatus->setProperty("state", passed ? "success" : "error");
    if (!passed && !m_invoiceImportStatus->property("errorPrompted").toBool()) {
        m_invoiceImportStatus->setProperty("errorPrompted", true);
        CustomerError::Show(m_invoicePanel, hint);
    }
    // A preview never grants report validation or touches its cached context.
}

QString AnalysisWorkspace::ModuleId() const
{
    return m_definition.id;
}

QStringList AnalysisWorkspace::SelectedFiles() const
{
    QStringList filePaths;
    for (FileSlotWidget* fileSlot : m_fileSlots)
    {
        if (m_invoicePanel || fileSlot->HasFile())
            filePaths.append(fileSlot->FilePath());
    }
    return filePaths;
}

AnalysisParameters AnalysisWorkspace::SelectedParameters() const
{
    AnalysisParameters parameters = m_parametersWidget->Parameters();
    if (m_htmlThemeCombo)
        parameters.reportAppearance.financialHtmlTheme = m_htmlThemeCombo->currentData().toString();
    if (m_taxHtmlThemeCombo)
        parameters.reportAppearance.taxHtmlTheme = m_taxHtmlThemeCombo->currentData().toString();
    if (m_pptThemeCombo)
        parameters.reportAppearance.pptTheme = m_pptThemeCombo->currentData().toString();
    return parameters;
}

void AnalysisWorkspace::HandleReportThemeChanged()
{
    if (!m_htmlThemeCombo || m_generating) return;
    QSettings settings;
    settings.setValue(QStringLiteral("reports/financialHtmlTheme"), m_htmlThemeCombo->currentData());
    if (m_taxHtmlThemeCombo)
        settings.setValue(QStringLiteral("reports/taxHtmlTheme"), m_taxHtmlThemeCombo->currentData());
    if (m_pptThemeCombo)
        settings.setValue(QStringLiteral("reports/pptTheme"), m_pptThemeCombo->currentData());
    if (m_financialDashboard) return;
    if (!m_analysisId.isEmpty()) return;
    // A presentation preference does not start a new company's analysis or
    // clear its four business parameters. The request snapshot still changes.
    InvalidateAnalysisState();
    UpdateWorkflowState();
}

void AnalysisWorkspace::SetPreviewReadyState(const QStringList& fileNames)
{
    AnalysisParameters previewParameters;
    previewParameters.industry = QStringLiteral("manufacturing");
    previewParameters.taxpayerType = QStringLiteral("general");
    previewParameters.enterpriseSize = QStringLiteral("small-micro");
    previewParameters.region = QStringLiteral("urban");
    m_parametersWidget->SetParameters(previewParameters);

    const int count = qMin(fileNames.count(), m_fileSlots.count());
    for (int index=0; index<count; ++index)
        m_fileSlots.at(index)->SetFilePath(fileNames.at(index));

    if (AllFilesSelected())
        SetValidationResult(m_activeValidationRequest,
                            true,
                            QStringLiteral("期间一致 · 校验通过（演示数据）"));
}

void AnalysisWorkspace::SetValidationResult(quint64 requestId,
                                            bool passed,
                                            const QString& message)
{
    if (requestId == 0 || requestId != m_activeValidationRequest)
        return;

    m_activeValidationRequest = 0;
    m_generating = false;
    m_reportReady = false;
    m_validationPassed = passed && AllFilesSelected();
    if (m_supplement) {
        if (m_validationPassed) m_missingStatement.clear();
        else if (SelectedFiles().size() == 1 && m_fileSlots.size() == 2)
            m_missingStatement = FinancialImportFeedback::MissingStatement(message);
        m_supplement->setVisible(!m_missingStatement.isEmpty());
        m_supplement->setText(QStringLiteral("补充") + m_missingStatement);
    }

    if (m_validationPassed)
    {
        m_stepIndicator->SetStage(2);
        SetStatus("success",
                  QStringLiteral("文件校验通过"),
                  message.isEmpty() ? QStringLiteral("所需文件已齐全，可以生成报告") : message);
    }
    else
    {
        m_stepIndicator->SetStage(AllFilesSelected() ? 1 : 0);
        if (m_financialDashboard)
        {
            // A single file can hold both statements. Only the parser knows what is missing.
            SetStatus("info", QString(), QString());
            if (AllFilesSelected())
                InputFeedback::Show(m_financialDashboard, InputFeedback::Guidance(message,
                    QStringLiteral("未能读取报表。请检查文件是否能打开，并选择同一企业、同一期间的资产负债表和利润表。")));
        }
        else if (m_invoicePanel) {
            // The same upload can complete both validation and preview in either order.
            SetStatus("info", QString(), QString());
            if (!m_invoiceImportStatus->property("errorPrompted").toBool()) {
                m_invoiceImportStatus->setProperty("errorPrompted", true);
                CustomerError::Show(m_invoicePanel, CustomerError::Safe(message,
                    QStringLiteral("请核对进销项发票文件，确认表头和明细完整后重新导入。")));
            }
        }
        else
            SetStatus("error", QStringLiteral("文件校验未通过"),
                      message.isEmpty() ? QStringLiteral("请检查文件内容后重新选择") : message);
    }

    RefreshGenerateButton();
}

void AnalysisWorkspace::SetGenerating(quint64 requestId, bool generating)
{
    if (requestId == 0 || requestId != m_activeGenerationRequest)
        return;

    m_generating = generating;
    m_reportReady = false;
    if (m_generating)
    {
        m_stepIndicator->SetStage(2);
        SetStatus("info",
                  m_themesPanel ? QStringLiteral("正在分析报表") : QStringLiteral("正在生成报告"),
                  m_themesPanel ? QStringLiteral("完成后进入完整分析与报告选择页面")
                               : QStringLiteral("请保持软件运行，完成后会在此处提示"));
    }
    else if (m_validationPassed)
    {
        m_activeGenerationRequest = 0;
        SetStatus("success",
                  QStringLiteral("文件校验通过"),
                  QStringLiteral("所需文件已齐全，可以生成报告"));
    }
    RefreshGenerateButton();
}

void AnalysisWorkspace::SetReportReady(quint64 requestId, const QString& reportPath)
{
    if (requestId == 0 || requestId != m_activeGenerationRequest)
        return;

    if (m_invoicePanel && m_invoiceAuthorization
            && !m_invoiceAuthorization->Allows(QStringLiteral("purchase-sales-invoices")))
    {
        SetModuleError(requestId, QStringLiteral("此模块当前无有效权限，请重新连接账号服务。"));
        return;
    }

    m_activeGenerationRequest = 0;
    m_generating = false;
    m_reportReady = false;
    const QString htmlPath = QFileInfo(reportPath).isDir()
            ? QDir(reportPath).filePath(QStringLiteral("发票分析报告.html")) : reportPath;
    QString error;
    if (m_inlinePreview->LoadReport(htmlPath, error))
    {
        m_reportReady = true;
        m_freshParametersRequired = true;
        m_stepIndicator->SetStage(3);
        m_generatedFile = m_inlinePreview->ReportPath();
        m_resultPage->SetDocument(m_inlinePreview->PreviewHtml(), m_generatedFile);
        SetStatus("success", QStringLiteral("报告已生成"), QStringLiteral("保存位置：%1").arg(reportPath));
        if (m_invoicePanel)
        {
            m_inlinePreview->hide();
            if (!QDesktopServices::openUrl(QUrl::fromLocalFile(m_generatedFile)))
                CustomerError::Show(m_invoicePanel, QStringLiteral("报告已生成，但未能自动打开。请检查默认浏览器，或到报告保存位置手动打开。"));
        }
    }
    else
    {
        m_stepIndicator->SetStage(m_validationPassed ? 2 : 1);
        if (m_invoicePanel) {
            SetStatus("info", QString(), QString());
            CustomerError::Show(m_invoicePanel, QStringLiteral("无法读取进销项报告，请重新生成。若仍无法打开，请联系客服。"));
        } else SetStatus("error", QStringLiteral("报告文件不可用"), error);
    }
    RefreshGenerateButton();
}

void AnalysisWorkspace::SetModuleError(quint64 requestId, const QString& message)
{
    if (requestId == 0 || requestId != m_activeGenerationRequest)
        return;

    m_activeGenerationRequest = 0;
    m_generating = false;
    if (m_financialDashboard)
    {
        const bool exporting = m_exporting;
        const bool preview = m_inlineExport;
        m_exporting = m_inlineExport = false;
        if (exporting) {
            m_resultPage->SetBusy(false);
            m_resultPage->SetExportStatus(QString());
        }
        if (!exporting || preview) {
            m_reportReady = false;
            m_stepIndicator->SetStage(m_validationPassed ? 2 : 1);
        }
        SetStatus("info", QString(), QString());
        RefreshGenerateButton();
        const auto hint = FinancialImportFeedback::ReportFailure(message,
            exporting && m_pendingFormat == QStringLiteral("pptx"));
        InputFeedback::Show(exporting && !preview ? static_cast<QWidget*>(m_resultPage) : m_uploadPage, hint);
        return;
    }
    m_reportReady = false;
    m_stepIndicator->SetStage(m_validationPassed ? 2 : 1);
    if (m_invoicePanel) {
        SetStatus("info", QString(), QString());
        CustomerError::Show(m_invoicePanel, CustomerError::Safe(message,
            QStringLiteral("进销项报告未能生成，请重试。若仍无法生成，请联系客服。")));
    } else SetStatus("error",
              QStringLiteral("报告生成失败"),
              message.isEmpty() ? QStringLiteral("请检查文件后重试") : message);
    RefreshGenerateButton();
}

void AnalysisWorkspace::HandleFileChanged()
{
    if (m_invoiceTurnoverPanel) m_invoiceTurnoverPanel->SetFiles(SelectedFiles());
    if (m_financialDashboard)
    {
        m_missingStatement.clear();
        m_supplement->hide();
        InvalidateAnalysisState();
        m_freshParametersRequired = false;
        AnalysisParameters defaults;
        defaults.industry = QStringLiteral("software-internet");
        defaults.taxpayerType = QStringLiteral("small-scale");
        defaults.enterpriseSize = QStringLiteral("small-micro");
        defaults.region = QStringLiteral("town");
        QSignalBlocker blocker(m_parametersWidget);
        m_parametersWidget->SetParameters(defaults);
        UpdateImportedFiles();
        UpdateWorkflowState();
        return;
    }
    const bool startsNewAnalysis = m_freshParametersRequired;
    if (m_invoicePanel) {
        m_activeInvoiceImportRequest = 0;
        m_invoiceImportStatus->setProperty("errorPrompted", false);
        m_invoiceImportStatus->setToolTip(QString());
        if (m_fileSlots.at(0)->FilePath() != m_invoiceImportFiles.value(0)) {
            m_invoiceImportedPreview.purchaseCount = 0; m_invoiceImportedPreview.purchaseRows.clear();
        }
        if (m_fileSlots.at(1)->FilePath() != m_invoiceImportFiles.value(1)) {
            m_invoiceImportedPreview.salesCount = 0; m_invoiceImportedPreview.salesRows.clear();
        }
    }
    InvalidateAnalysisState();
    if (m_invoicePanel) { m_invoicePreview = m_invoiceImportedPreview; m_invoicePanel->SetPreview(m_invoicePreview); }
    if (startsNewAnalysis)
    {
        m_freshParametersRequired = false;
        QSignalBlocker blocker(m_parametersWidget);
        if (!m_invoicePanel) m_parametersWidget->Clear();
    }
    UpdateWorkflowState();
    if (m_invoicePanel) RequestInvoiceImport();
}

void AnalysisWorkspace::HandleParametersChanged()
{
    if (m_financialDashboard)
    {
        m_analysisId.clear();
        m_generatedFile.clear();
        m_activeGenerationRequest = 0;
        m_generating = false;
        m_exporting = false;
        m_reportReady = false;
        m_resultPage->SetBusy(false);
        RefreshGenerateButton();
        return;
    }
    // Preserve other choices while adjusting the same input. File replacement
    // still clears company parameters, even if a parameter was edited first.
    const InvoicePreviewData imported = m_invoiceImportedPreview;
    InvalidateAnalysisState();
    if (m_invoicePanel) { m_invoicePreview = imported; m_invoicePanel->SetPreview(imported); }
    UpdateWorkflowState();
}

void AnalysisWorkspace::HandleGenerateClicked()
{
    if (!m_validationPassed || !ReportParametersReady() || m_generating)
        return;

    if (m_invoicePanel && !m_invoiceWarning.isEmpty()) {
        const auto revision = m_validationSequence;
        const auto auth = m_invoiceAuthorization;
        const auto authRevision = auth ? auth->Revision() : 0;
        if (!InvoiceNotice::Confirm(this, m_invoiceWarning) || revision != m_validationSequence
                || !m_validationPassed || m_generating || auth != m_invoiceAuthorization
                || (auth && authRevision != auth->Revision())) return;
    }
    if (m_themesPanel && !m_analysisId.isEmpty())
    {
        m_pages->setCurrentWidget(m_resultPage);
        return;
    }

    m_activeGenerationRequest = ++m_generationSequence;
    m_inlinePreview->ClearReport();
    m_generatedFile.clear();
    SetGenerating(m_activeGenerationRequest, true);
    if (m_themesPanel)
    {
        emit ReviewRequested(m_definition.id, m_activeGenerationRequest, SelectedFiles(), SelectedParameters());
        return;
    }
    emit GenerationRequested(m_definition.id,
                             m_activeGenerationRequest,
                             SelectedFiles(),
                             SelectedParameters());
}

bool AnalysisWorkspace::ReportParametersReady() const
{
    return m_invoicePanel ? !m_parametersWidget->Parameters().industry.isEmpty() : m_parametersWidget->IsComplete();
}

bool AnalysisWorkspace::AllFilesSelected() const
{
    if (m_invoicePanel) {
        for (FileSlotWidget* slot : m_fileSlots) if (slot->HasFile()) return true;
        return false;
    }

    if (m_fileSlots.isEmpty())
        return false;

    bool anySelected = false;
    for (int index=0; index<m_fileSlots.count(); ++index)
    {
        const FileSlotWidget* fileSlot = m_fileSlots.at(index);
        if (fileSlot->HasFile())
            anySelected = true;
        else if (m_definition.files.at(index).required)
            return false;
    }
    return anySelected;
}

void AnalysisWorkspace::InvalidateAnalysisState()
{
    m_financialPreview = FinancialPreviewData();
    UpdateFinancialDashboard(nullptr);
    m_invoicePreview = InvoicePreviewData();
    m_invoiceWarning.clear();
    for (int direction = 0; direction < 2; ++direction)
    {
        m_invoicePages[direction] = 0;
        UpdateInvoicePreviewPage(direction);
    }
    m_analysisId.clear();
    m_generatedFile.clear();
    m_pendingFormat.clear();
    m_exporting = false;
    m_inlineExport = false;
    if (m_inlinePreview) m_inlinePreview->ClearReport();
    if (m_resultPage) m_resultPage->SetBusy(false);
    if (m_pages) m_pages->setCurrentWidget(m_uploadPage);
    m_validationPassed = false;
    m_generating = false;
    m_reportReady = false;
    m_lastValidationRequest.clear();
    m_lastValidationParameters = AnalysisParameters();
    m_activeValidationRequest = 0;
    m_activeGenerationRequest = 0;
}

void AnalysisWorkspace::SetInvoicePreview(quint64 requestId, const InvoicePreviewData& preview)
{
    if (m_definition.id != QStringLiteral("purchase-sales-invoices") || requestId == 0
            || requestId != m_activeValidationRequest) return;
    m_invoicePreview = preview;
    m_invoiceWarning = preview.invoiceWarning;
    for (int direction = 0; direction < 2; ++direction)
    {
        m_invoicePages[direction] = 0;
        UpdateInvoicePreviewPage(direction);
    }
}

void AnalysisWorkspace::UpdateInvoicePreviewPage(int direction)
{
    if (m_invoicePanel)
    {
        if (direction == 0) m_invoicePanel->SetPreview(m_invoicePreview);
        return;
    }
    if (!m_invoiceDetailTables[direction]) return;
    QTableWidget* table = m_invoiceDetailTables[direction];
    const QVector<QStringList>& rows = direction == 0 ? m_invoicePreview.purchaseRows : m_invoicePreview.salesRows;
    const int total = direction == 0 ? m_invoicePreview.purchaseCount : m_invoicePreview.salesCount;
    const int pageSize = 3;
    const int maxPage = rows.isEmpty() ? 0 : (rows.size() - 1) / pageSize;
    m_invoicePages[direction] = qBound(0, m_invoicePages[direction], maxPage);
    const int start = m_invoicePages[direction] * pageSize;
    const int visible = qMin(pageSize, rows.size() - start);
    table->setRowCount(visible);
    for (int row = 0; row < visible; ++row)
        for (int column = 0; column < table->columnCount(); ++column)
        {
            QTableWidgetItem* cell = new QTableWidgetItem(rows.at(start + row).value(column));
            cell->setToolTip(cell->text());
            table->setItem(row, column, cell);
        }
    m_invoiceCounts[direction]->setText(total == 0 ? QStringLiteral("共 0 条记录")
        : QStringLiteral("共 %1 条记录 · 当前 %2–%3%4").arg(total).arg(start + 1)
            .arg(start + visible).arg(total > rows.size() ? QStringLiteral(" · 仅预览前 1000 条") : QString()));
    m_invoicePrevious[direction]->setEnabled(m_invoicePages[direction] > 0);
    m_invoiceNext[direction]->setEnabled(m_invoicePages[direction] < maxPage);
}

void AnalysisWorkspace::SetStatus(const QString& state,
                                  const QString& title,
                                  const QString& detail)
{
    if (m_financialDashboard || m_invoicePanel)
        m_statusBanner->setVisible(state == QStringLiteral("error")
            || state == QStringLiteral("warning") || m_generating);
    m_statusBanner->setProperty("state", state);
    m_statusTitle->setText(title);
    m_statusDetail->setText(state=="error" && !detail.isEmpty() ? CustomerError::Safe(detail) : detail);

    QStyle::StandardPixmap icon = QStyle::SP_MessageBoxInformation;
    if (state == "success")
        icon = QStyle::SP_DialogApplyButton;
    else if (state == "warning")
        icon = QStyle::SP_MessageBoxWarning;
    else if (state == "error")
        icon = QStyle::SP_MessageBoxCritical;
    m_statusIcon->setPixmap(style()->standardIcon(icon).pixmap(24, 24));

    m_statusBanner->style()->unpolish(m_statusBanner);
    m_statusBanner->style()->polish(m_statusBanner);

    m_statusAnimation->stop();
    m_statusAnimation->setStartValue(0.72);
    m_statusAnimation->setEndValue(1.0);
    m_statusAnimation->start();
}

void AnalysisWorkspace::UpdateWorkflowState()
{
    if (!ReportParametersReady())
    {
        m_stepIndicator->SetStage(0);
        SetStatus("info",
                  QStringLiteral("请先完善分析参数"),
                  m_invoicePanel ? QStringLiteral("请选择行业") : QStringLiteral("行业、纳税人类型、企业规模和地区均为必填"));
        RefreshGenerateButton();
        return;
    }

    int selectedCount = 0;
    QStringList missingTitles;
    for (int index=0; index<m_fileSlots.count(); ++index)
    {
        FileSlotWidget* fileSlot = m_fileSlots.at(index);
        if (fileSlot->HasFile())
            selectedCount++;
        else if (m_definition.files.at(index).required)
            missingTitles.append(m_definition.files.at(index).title);
    }

    if (selectedCount == 0)
    {
        m_stepIndicator->SetStage(0);
        SetStatus("info",
                  QStringLiteral("请先上传分析文件"),
                  QStringLiteral("需要：%1").arg(missingTitles.join(QStringLiteral("、"))));
    }
    else if (!AllFilesSelected())
    {
        m_stepIndicator->SetStage(0);
        SetStatus("warning",
                  QStringLiteral("文件尚未齐全"),
                  QStringLiteral("还需上传：%1").arg(missingTitles.join(QStringLiteral("、"))));
    }
    else
    {
        m_stepIndicator->SetStage(1);
        SetStatus("info",
                  QStringLiteral("文件已齐全，等待校验"),
                  QStringLiteral("正在检查文件格式、内容和报告期间"));

        const QStringList files = SelectedFiles();
        const AnalysisParameters parameters = SelectedParameters();
        if (files != m_lastValidationRequest || parameters != m_lastValidationParameters)
        {
            m_lastValidationRequest = files;
            m_lastValidationParameters = parameters;
            m_activeValidationRequest = ++m_validationSequence;
            emit ValidationRequested(m_definition.id,
                                     m_activeValidationRequest,
                                     files,
                                     parameters);
        }
    }

    RefreshGenerateButton();
}

void AnalysisWorkspace::RefreshGenerateButton()
{
    UpdateInvoiceFileTable();
    if (m_htmlThemeCombo) m_htmlThemeCombo->setEnabled(!m_generating);
    if (m_taxHtmlThemeCombo) m_taxHtmlThemeCombo->setEnabled(!m_generating);
    if (m_pptThemeCombo) m_pptThemeCombo->setEnabled(!m_generating);
    const bool enabled = ReportParametersReady()
        && m_validationPassed
        && !m_generating;
    const bool wasEnabled = m_generateButton->isEnabled();
    m_generateButton->setEnabled(enabled);
    m_generateButton->setText(m_generating ? QStringLiteral("正在生成…")
        : (m_financialDashboard ? QStringLiteral("出具财税分析报告")
            : (m_reportReady ? QStringLiteral("重新生成报告") : (m_invoicePanel ? InvoiceNotice::Action(m_fileSlots.value(0) && m_fileSlots.first()->HasFile(),
                m_fileSlots.value(1) && m_fileSlots.at(1)->HasFile()) : QStringLiteral("生成报告")))));
    m_generateButton->setAccessibleDescription(
        enabled ? QStringLiteral("开始生成当前模块的分析报告")
                : (m_generating ? QStringLiteral("报告正在生成")
                                : (!ReportParametersReady()
                                    ? QStringLiteral("请先完成分析参数")
                                    : QStringLiteral("文件校验通过后可用"))));

    m_generateAnimation->stop();
    if (enabled && !wasEnabled)
    {
        m_generateAnimation->setStartValue(0.58);
        m_generateAnimation->setEndValue(1.0);
        m_generateAnimation->start();
    }
    else
    {
        m_generateButton->graphicsEffect()->setProperty("opacity", 1.0);
    }
}

void AnalysisWorkspace::UpdateInvoiceFileTable()
{
    if (!m_invoiceFileTable) return;
    for (int row = 0; row < m_fileSlots.size(); ++row)
    {
        const QString path = m_fileSlots.at(row)->FilePath();
        const QFileInfo file(path);
        const QStringList values = QStringList()
            << m_definition.files.at(row).title
            << (path.isEmpty() ? QStringLiteral("尚未选择") : file.fileName())
            << (path.isEmpty() ? QStringLiteral("—") : file.suffix().toUpper())
            << (path.isEmpty() ? QStringLiteral("未导入")
                : (m_validationPassed ? QStringLiteral("校验通过")
                    : (m_statusBanner->property("state").toString() == QStringLiteral("error")
                        ? QStringLiteral("校验未通过") : QStringLiteral("待校验"))));
        for (int column = 0; column < values.size(); ++column)
        {
            QTableWidgetItem* cell = m_invoiceFileTable->item(row, column);
            if (!cell)
            {
                cell = new QTableWidgetItem();
                m_invoiceFileTable->setItem(row, column, cell);
            }
            cell->setText(values.at(column));
        }
    }
}

void AnalysisWorkspace::SetAnalysisReady(quint64 requestId, const AnalysisSummary& summary)
{
    if (!m_themesPanel || requestId == 0 || requestId != m_activeGenerationRequest || m_exporting) return;
    if (summary.analysisId.isEmpty())
    {
        SetModuleError(requestId, QStringLiteral("分析未返回有效结果，请重试"));
        return;
    }
    m_activeGenerationRequest = 0;
    m_generating = false;
    m_reportReady = true;
    m_freshParametersRequired = true;
    m_analysisId = summary.analysisId;
    m_generatedFile.clear();
    m_resultPage->SetSummary(summary);
    if (m_financialPreview.values.isEmpty()) UpdateFinancialDashboard(&summary);
    m_stepIndicator->SetStage(3);
    SetStatus("success", QStringLiteral("分析已完成"), QStringLiteral("可查看简报并选择需要的详细报告"));
    RefreshGenerateButton();
    UpdateExportAppearance();
    if (QScrollArea* area = WorkspaceScrollArea(this)) m_uploadScrollPosition = area->verticalScrollBar()->value();
    m_pages->setCurrentWidget(m_resultPage);
}

void AnalysisWorkspace::UpdateFinancialDashboard(const AnalysisSummary* summary)
{
    if (!m_financialDashboard) return;
    if (summary)
    {
        m_financialPreview.company = summary->company;
        m_financialPreview.period = summary->period;
        m_financialPreview.amountUnit = summary->dashboardAmountUnit;
        m_financialPreview.values = summary->dashboardValues;
    }
    UpdateFinancialIdentity();
    for (FinancialMetricCard* card : m_metricCards)
    {
        bool matched = false;
        const QString name = card->findChild<QLabel*>("financialOverviewLabel")->text();
        for (const AnalysisDashboardValue& item : m_financialPreview.values)
        {
            if (item.label != name) continue;
            card->SetValue(item.value, item.percentage, m_financialPreview.amountUnit);
            matched = true;
            break;
        }
        if (!matched) card->Clear();
    }
}

void AnalysisWorkspace::UpdateFinancialIdentity()
{
    if (!m_financialCompany) return;
    const QString company = AnalysisDisplayCompany(m_financialPreview.company, m_hideCompany && m_hideCompany->isChecked());
    m_financialCompany->setText(QStringLiteral("企业名称：%1").arg(company.isEmpty() ? QStringLiteral("待导入") : company));
    m_financialPeriod->setText(QStringLiteral("报表所属期：%1").arg(m_financialPreview.period.isEmpty()
        ? QStringLiteral("待导入") : m_financialPreview.period));
}

void AnalysisWorkspace::SetFinancialPreview(quint64 requestId, const FinancialPreviewData& preview)
{
    if (!m_financialDashboard || requestId == 0 || requestId != m_activeValidationRequest) return;
    m_financialPreview = preview;
    UpdateFinancialDashboard(nullptr);
}

void AnalysisWorkspace::UpdateImportedFiles()
{
    if (!m_importedFiles) return;
    QStringList names;
    for (const auto& path : SelectedFiles()) names.append(QFileInfo(path).fileName());
    const auto text = names.isEmpty() ? QStringLiteral("尚未导入财务报表") : names.join(QStringLiteral("  ＋  "));
    m_importedFiles->setText(m_importedFiles->fontMetrics().elidedText(text, Qt::ElideMiddle, 960));
    m_importedFiles->setToolTip(text);
}

void AnalysisWorkspace::ImportFinancialFiles()
{
    const QStringList paths = QFileDialog::getOpenFileNames(this, QStringLiteral("选择同一期间的财务报表"),
        QString(), QStringLiteral("财务报表 (*.xls *.xlsx *.pdf)"));
    ApplyFinancialSelection(paths, false);
}

void AnalysisWorkspace::ApplyFinancialSelection(QStringList paths, bool supplement)
{
    if (!m_supplement || paths.isEmpty()) return;
    if (supplement) {
        if (m_missingStatement.isEmpty() || paths.size() != 1 || m_activeValidationRequest
                || m_fileSlots.size() != 2 || !m_fileSlots.first()->HasFile()) return;
        paths.prepend(m_fileSlots.first()->FilePath());
    }
    if (paths.size() > m_fileSlots.size())
    {
        const auto hint = QStringLiteral("请选择一个完整文件，或两份同期间的财务报表。");
        SetStatus("warning", QStringLiteral("文件数量过多"), hint);
        InputFeedback::Show(this, hint);
        return;
    }
    for (int i = 0; i < paths.size(); ++i) {
        if (!m_definition.files.at(i).extensions.contains(QFileInfo(paths.at(i)).suffix(), Qt::CaseInsensitive)) {
            InputFeedback::Show(this, QStringLiteral("请导入 Excel 财务报表或可选中文字的 PDF。"));
            return;
        }
    }
    if (paths.size() == 2 && (paths.first() == paths.last()
            || (QFileInfo::exists(paths.first()) && QFileInfo(paths.first()) == QFileInfo(paths.last())))) {
        InputFeedback::Show(this, QStringLiteral("两次选择的是同一文件，请选择另一张报表。"));
        return;
    }
    if (supplement) {
        // Keep the first file available for another attempt if this pair fails.
        QSignalBlocker blocker(m_fileSlots.last());
        m_fileSlots.last()->SetFilePath(paths.last());
        m_supplement->hide();
        InvalidateAnalysisState();
        UpdateImportedFiles();
        UpdateWorkflowState();
        return;
    }
    for (int index = 0; index < m_fileSlots.size(); ++index)
    {
        QSignalBlocker blocker(m_fileSlots.at(index));
        m_fileSlots.at(index)->SetFilePath(paths.value(index));
    }
    HandleFileChanged();
}

void AnalysisWorkspace::UpdateExportAppearance()
{
    if (!m_resultPage || !m_themesPanel) return;
    QComboBox* active = 0;
    const bool financial = m_resultPage->ReportType() == QStringLiteral("financial");
    if (m_resultPage->Format() == QStringLiteral("html"))
        active = financial ? m_htmlThemeCombo : m_taxHtmlThemeCombo;
    else active = m_pptThemeCombo;
    for (QComboBox* combo : {m_htmlThemeCombo, m_taxHtmlThemeCombo, m_pptThemeCombo})
        if (combo) combo->hide();
    for (QLabel* label : m_themesPanel->findChildren<QLabel*>())
        label->setVisible(label->buddy() == active && active);
    m_themesPanel->setVisible(active != 0);
    m_resultPage->RefreshThemes();
}

void AnalysisWorkspace::HandleExportClicked()
{
    StartExport(false);
}

void AnalysisWorkspace::StartExport(bool inlinePreview)
{
    if (!m_resultPage || m_generating || m_analysisId.isEmpty()) return;
    AnalysisExportRequest request;
    request.analysisId = m_analysisId;
    request.reportType = inlinePreview ? QStringLiteral("financial") : m_resultPage->ReportType();
    request.format = inlinePreview ? QStringLiteral("html") : m_resultPage->Format();
    request.appearance = SelectedParameters().reportAppearance;
    request.hideCompanyName = m_hideCompany && m_hideCompany->isChecked();
    m_pendingFormat = request.format;
    m_activeGenerationRequest = ++m_generationSequence;
    m_exporting = true;
    m_inlineExport = inlinePreview;
    m_generating = true;
    m_resultPage->SetBusy(true);
    m_resultPage->SetExportStatus(QStringLiteral("正在生成所选报告，完成后自动打开…"));
    if (inlinePreview)
    {
        m_inlinePreview->ClearReport();
        SetStatus("info", QStringLiteral("正在生成报告预览"), QStringLiteral("完成后自动展开，可在工作区继续查看参数与文件。"));
    }
    RefreshGenerateButton();
    emit ExportRequested(m_definition.id, m_activeGenerationRequest, request);
}

void AnalysisWorkspace::SetExportReady(quint64 requestId, const QString& path)
{
    if (!m_exporting || requestId == 0 || requestId != m_activeGenerationRequest) return;
    const QFileInfo file(path);
    if (!file.isFile() || file.suffix().toLower() != m_pendingFormat)
    {
        SetModuleError(requestId, QStringLiteral("未找到生成的报告文件，请重试"));
        return;
    }
    m_activeGenerationRequest = 0;
    m_generating = false;
    m_exporting = false;
    m_generatedFile = file.absoluteFilePath();
    if (m_themesPanel) m_stepIndicator->SetStage(4);
    m_resultPage->SetBusy(false);
    const bool inlineExport = m_inlineExport;
    m_inlineExport = false;
    if (m_pendingFormat == QStringLiteral("html"))
    {
        QString error;
        m_reportReady = m_inlinePreview->LoadReport(m_generatedFile, error);
        if (m_financialDashboard) m_inlinePreview->hide();
        SetStatus(m_reportReady ? "success" : "warning",
                  m_reportReady ? QStringLiteral("报告已生成") : QStringLiteral("报告预览不可用"),
                  m_reportReady ? QStringLiteral("下方可快速预览；全屏查看简报与导出选项，浏览器查看完整图表。") : error);
        if (inlineExport)
            m_resultPage->SetExportStatus(m_reportReady ? QString() : error);
    }
    RefreshGenerateButton();
    if (!inlineExport) OpenGeneratedReport();
}

void AnalysisWorkspace::OpenGeneratedReport()
{
    if (!m_resultPage || m_generatedFile.isEmpty() || m_generating) return;
    if (!QFileInfo::exists(m_generatedFile))
    {
        m_resultPage->SetExportStatus(QString());
        CustomerError::Show(m_resultPage,QStringLiteral("报告文件已移动或删除，请重新生成。"));
        return;
    }
    if (QDesktopServices::openUrl(QUrl::fromLocalFile(m_generatedFile)))
        m_resultPage->SetExportStatus(QString());
    else {
        m_resultPage->SetExportStatus(QString());
        CustomerError::Show(m_resultPage,QStringLiteral("报告已生成，未能自动打开。请在保存位置手动打开文件。"));
    }
}

void AnalysisWorkspace::FocusReportEntry(const QString& reportId)
{
    // Navigation preserves imports/results and never starts a report or an export.
    setProperty("reportCenterTarget", reportId);
    if (m_invoiceTabs) {
        m_invoiceTabs->setCurrentIndex(1);
        QPushButton* target = reportId == "turnover"
            ? findChild<QPushButton*>("invoiceTurnoverSettings") : m_generateButton;
        if (target) target->setFocus(Qt::OtherFocusReason);
    } else if (m_definition.id == "financial-statements") {
        QPushButton* target = m_resultPage->findChild<QPushButton*>(
            reportId == "tax" ? "exportTaxReportButton" : "exportReportButton");
        if (target && target->isVisible()) target->setFocus(Qt::OtherFocusReason);
        else if (QPushButton* import = findChild<QPushButton*>("financialImportButton"))
            import->setFocus(Qt::OtherFocusReason);
    }
}
