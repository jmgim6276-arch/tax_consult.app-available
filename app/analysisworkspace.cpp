#include "analysisworkspace.h"

#include "analysisparameterswidget.h"
#include "fileslotwidget.h"
#include "stepindicator.h"
#include "analysisresultwidget.h"

#include <QEasingCurve>
#include <QFrame>
#include <QGraphicsOpacityEffect>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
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
#include <QDesktopServices>
#include <QUrl>

namespace {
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
      m_financialPptThemeCombo(0),
      m_taxPptThemeCombo(0),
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
      m_pages(0), m_uploadPage(0), m_themesPanel(0), m_resultPage(0), m_exporting(false)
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
    rootLayout->setContentsMargins(48, 38, 48, 36);
    rootLayout->setSpacing(0);

    QLabel* titleLabel = new QLabel(m_definition.title, this);
    titleLabel->setObjectName("pageTitle");

    QLabel* descriptionLabel = new QLabel(m_definition.description, this);
    descriptionLabel->setObjectName("pageDescription");
    descriptionLabel->setWordWrap(true);

    m_stepIndicator = new StepIndicator(this);

    m_parametersWidget = new AnalysisParametersWidget(this);
    connect(m_parametersWidget, &AnalysisParametersWidget::ParametersChanged,
            this, &AnalysisWorkspace::HandleParametersChanged);

    QGridLayout* filesLayout = new QGridLayout();
    filesLayout->setSpacing(22);
    for (int index=0; index<m_definition.files.count(); ++index)
    {
        const FileRequirement& requirement = m_definition.files.at(index);
        FileSlotWidget* fileSlot = new FileSlotWidget(requirement, this);
        m_fileSlots.append(fileSlot);
        if (m_definition.files.count() == 1)
            filesLayout->addWidget(fileSlot, 0, 0, 1, 2);
        else
            filesLayout->addWidget(fileSlot, index / 2, index % 2);
        connect(fileSlot, &FileSlotWidget::FileChanged,
                this, &AnalysisWorkspace::HandleFileChanged);
    }
    filesLayout->setColumnStretch(0, 1);
    filesLayout->setColumnStretch(1, 1);

    m_statusBanner = new QFrame(this);
    m_statusBanner->setObjectName("statusBanner");
    m_statusBanner->setProperty("state", "info");
    m_statusBanner->setMinimumHeight(76);

    QHBoxLayout* statusLayout = new QHBoxLayout(m_statusBanner);
    statusLayout->setContentsMargins(18, 14, 18, 14);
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

    m_generateButton = new QPushButton(QStringLiteral("生成报告"), this);
    m_generateButton->setObjectName("primaryButton");
    m_generateButton->setIcon(style()->standardIcon(QStyle::SP_DialogSaveButton));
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

    QHBoxLayout* actionLayout = new QHBoxLayout();
    actionLayout->setContentsMargins(0, 0, 0, 0);
    actionLayout->setSpacing(10);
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
        const QString overridePath = QString::fromLocal8Bit(qgetenv("SYY_LEGACY_PPT_CONFIG"));
        const QString configPath = overridePath.isEmpty()
                ? QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("legacy-ppt.ini"))
                : overridePath;
        if (!overridePath.isEmpty() || QFileInfo::exists(configPath))
        {
            QSettings configuration(configPath, QSettings::IniFormat);
            configuration.setIniCodec("UTF-8");
            const auto addPptTheme = [&](const QString& label, const char* objectName,
                                         const QString& preference, const QString& configKey, int column) {
                QLabel* fieldLabel = new QLabel(label, this);
                QComboBox* combo = new QComboBox(this);
                combo->setObjectName(objectName);
                combo->setAccessibleName(label);
                fieldLabel->setBuddy(combo);
                combo->setMinimumWidth(120);
                for (const AnalysisParameterOption& option : PresentationThemeOptions())
                    combo->addItem(option.label, option.value);
                const QString configured = configuration.value(configKey, QStringLiteral("commercial")).toString();
                const QString savedTheme = settings.value(preference, configured).toString();
                int index = combo->findData(savedTheme);
                if (index < 0) index = combo->findData(configured);
                combo->setCurrentIndex(index >= 0 ? index : 0);
                themesLayout->addWidget(fieldLabel, 1, column);
                themesLayout->addWidget(combo, 1, column + 1);
                connect(combo, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
                        this, &AnalysisWorkspace::HandleReportThemeChanged);
                return combo;
            };
            m_financialPptThemeCombo = addPptTheme(QStringLiteral("财务 PPTX 模板"), "financialPptThemeCombo",
                    QStringLiteral("reports/financialPptTheme"), QStringLiteral("themes/financial"), 0);
            m_taxPptThemeCombo = addPptTheme(QStringLiteral("税务 PPTX 模板"), "taxPptThemeCombo",
                    QStringLiteral("reports/taxPptTheme"), QStringLiteral("themes/tax"), 2);
        }
        m_resultPage = new AnalysisResultWidget(m_themesPanel, m_pages);
        m_pages->addWidget(m_resultPage);
        connect(m_resultPage, &AnalysisResultWidget::ExportClicked, this, &AnalysisWorkspace::HandleExportClicked);
        connect(m_resultPage, &AnalysisResultWidget::SelectionChanged, this, &AnalysisWorkspace::UpdateExportAppearance);
        connect(m_resultPage, &AnalysisResultWidget::OpenClicked, this, &AnalysisWorkspace::OpenGeneratedReport);
        connect(m_resultPage, &AnalysisResultWidget::BackClicked, this, [this]() { m_pages->setCurrentWidget(m_uploadPage); });
        UpdateExportAppearance();
    }
    actionLayout->addStretch();
    m_cancelButton = new QPushButton(QStringLiteral("取消本次任务"), this);
    m_cancelButton->setObjectName("cancelAnalysisButton");
    m_cancelButton->setProperty("secondaryAction", true);
    m_cancelButton->setVisible(false);
    connect(m_cancelButton, &QPushButton::clicked, this, &AnalysisWorkspace::CancelCurrentTask);
    actionLayout->addWidget(m_cancelButton);
    actionLayout->addWidget(m_generateButton, 0, Qt::AlignBottom);

    rootLayout->addWidget(titleLabel);
    rootLayout->addSpacing(8);
    rootLayout->addWidget(descriptionLabel);
    if (m_resultPage) {
        m_recentPanel = new QFrame(m_uploadPage);
        m_recentPanel->setObjectName("recentAnalysisPanel");
        QVBoxLayout* recentLayout = new QVBoxLayout(m_recentPanel);
        recentLayout->setContentsMargins(16, 14, 16, 14);
        recentLayout->setSpacing(10);
        QLabel* heading = new QLabel(QStringLiteral("最近一次成功分析"), m_recentPanel);
        heading->setObjectName("statusTitle");
        recentLayout->addWidget(heading);
        m_recentMetadata = new QLabel(m_recentPanel);
        m_recentMetadata->setObjectName("recentAnalysisMetadata");
        m_recentMetadata->setTextFormat(Qt::PlainText);
        m_recentMetadata->setWordWrap(true);
        m_recentMetadata->setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::TextSelectableByKeyboard);
        recentLayout->addWidget(m_recentMetadata);
        m_recentMetrics = new QLabel(m_recentPanel);
        m_recentMetrics->setObjectName("recentAnalysisMetrics");
        m_recentMetrics->setTextFormat(Qt::RichText);
        m_recentMetrics->setWordWrap(true);
        m_recentMetrics->setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::TextSelectableByKeyboard);
        recentLayout->addWidget(m_recentMetrics);
        m_recentButton = new QPushButton(QStringLiteral("查看上次结果与导出"), m_recentPanel);
        m_recentButton->setObjectName("openRecentAnalysisButton");
        m_recentButton->setProperty("secondaryAction", true);
        recentLayout->addWidget(m_recentButton, 0, Qt::AlignLeft);
        connect(m_recentButton, &QPushButton::clicked, this, [this]() {
            if (!m_generating && !m_recentSummary.analysisId.isEmpty())
                m_pages->setCurrentWidget(m_resultPage);
        });
        connect(m_resultPage, &AnalysisResultWidget::OpenFolderClicked, this, &AnalysisWorkspace::OpenReportFolder);
        connect(m_resultPage, &AnalysisResultWidget::CancelClicked, this, &AnalysisWorkspace::CancelCurrentTask);
        rootLayout->addSpacing(20);
        rootLayout->addWidget(m_recentPanel);
        QLabel* newTitle = new QLabel(QStringLiteral("新分析"), m_uploadPage);
        newTitle->setObjectName("statusTitle");
        rootLayout->addSpacing(24);
        rootLayout->addWidget(newTitle);
        UpdateRecentOverview();
    }
    rootLayout->addSpacing(14);
    rootLayout->addWidget(m_parametersWidget);
    rootLayout->addSpacing(20);
    rootLayout->addWidget(m_stepIndicator);
    rootLayout->addSpacing(22);
    rootLayout->addLayout(filesLayout, 1);
    rootLayout->addSpacing(20);
    rootLayout->addWidget(m_statusBanner);
    rootLayout->addSpacing(20);
    rootLayout->addLayout(actionLayout);

    UpdateWorkflowState();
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
        if (fileSlot->HasFile())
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
    if (m_financialPptThemeCombo)
        parameters.reportAppearance.financialPptTheme = m_financialPptThemeCombo->currentData().toString();
    if (m_taxPptThemeCombo)
        parameters.reportAppearance.taxPptTheme = m_taxPptThemeCombo->currentData().toString();
    return parameters;
}

void AnalysisWorkspace::HandleReportThemeChanged()
{
    if (!m_htmlThemeCombo || m_generating) return;
    QSettings settings;
    settings.setValue(QStringLiteral("reports/financialHtmlTheme"), m_htmlThemeCombo->currentData());
    if (m_taxHtmlThemeCombo)
        settings.setValue(QStringLiteral("reports/taxHtmlTheme"), m_taxHtmlThemeCombo->currentData());
    if (m_financialPptThemeCombo)
        settings.setValue(QStringLiteral("reports/financialPptTheme"), m_financialPptThemeCombo->currentData());
    if (m_taxPptThemeCombo)
        settings.setValue(QStringLiteral("reports/taxPptTheme"), m_taxPptThemeCombo->currentData());
    if (!m_recentSummary.analysisId.isEmpty()) return;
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
    if (!m_exporting) m_generating = false;
    m_reportReady = false;
    m_validationPassed = passed && AllFilesSelected();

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
        SetStatus("error",
                  QStringLiteral("文件校验未通过"),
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
                  m_resultPage ? QStringLiteral("正在分析报表") : QStringLiteral("正在生成报告"),
                  m_resultPage ? QStringLiteral("完成后进入分析简报，再选择需要的详细报告")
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

    m_activeGenerationRequest = 0;
    m_generating = false;
    m_reportReady = true;
    m_freshParametersRequired = true;
    m_completedReportParameters = SelectedParameters();
    m_stepIndicator->SetStage(3);
    SetStatus("success",
              QStringLiteral("报告已生成"),
              reportPath.isEmpty() ? QStringLiteral("报告已经可以查看或导出")
                                   : QStringLiteral("保存位置：%1").arg(reportPath));
    RefreshGenerateButton();
}

void AnalysisWorkspace::SetModuleError(quint64 requestId, const QString& message)
{
    if (requestId == 0 || requestId != m_activeGenerationRequest)
        return;

    m_activeGenerationRequest = 0;
    m_generating = false;
    if (m_exporting && m_resultPage)
    {
        m_exporting = false;
        m_resultPage->SetBusy(false);
        QString detail = message.isEmpty() ? QStringLiteral("报告生成失败，请重试") : message;
        if (!m_generatedFile.isEmpty())
            detail += QStringLiteral("\n可再次打开上次成功文件：%1").arg(QFileInfo(m_generatedFile).fileName());
        m_resultPage->SetExportStatus(detail, !m_generatedFile.isEmpty());
        RefreshGenerateButton();
        return;
    }
    m_reportReady = false;
    m_stepIndicator->SetStage(m_validationPassed ? 2 : 1);
    SetStatus("error",
              QStringLiteral("报告生成失败"),
              message.isEmpty() ? QStringLiteral("请检查文件后重试") : message);
    RefreshGenerateButton();
}

void AnalysisWorkspace::HandleFileChanged()
{
    const bool startsNewAnalysis = m_freshParametersRequired;
    InvalidateAnalysisState();
    if (startsNewAnalysis)
    {
        m_freshParametersRequired = false;
        m_completedReportParameters = AnalysisParameters();
        QSignalBlocker blocker(m_parametersWidget);
        m_parametersWidget->Clear();
    }
    UpdateWorkflowState();
}

void AnalysisWorkspace::HandleParametersChanged()
{
    if (m_freshParametersRequired)
    {
        const AnalysisParameters selected = SelectedParameters();
        AnalysisParameters freshParameters;
        if (selected.industry != m_completedReportParameters.industry)
            freshParameters.industry = selected.industry;
        if (selected.taxpayerType != m_completedReportParameters.taxpayerType)
            freshParameters.taxpayerType = selected.taxpayerType;
        if (selected.enterpriseSize != m_completedReportParameters.enterpriseSize)
            freshParameters.enterpriseSize = selected.enterpriseSize;
        if (selected.region != m_completedReportParameters.region)
            freshParameters.region = selected.region;

        m_freshParametersRequired = false;
        m_completedReportParameters = AnalysisParameters();
        QSignalBlocker blocker(m_parametersWidget);
        m_parametersWidget->SetParameters(freshParameters);
    }
    InvalidateAnalysisState();
    UpdateWorkflowState();
}

void AnalysisWorkspace::HandleGenerateClicked()
{
    if (!m_validationPassed || !m_parametersWidget->IsComplete() || m_generating)
        return;

    if (m_resultPage && !m_analysisId.isEmpty())
    {
        m_pages->setCurrentWidget(m_resultPage);
        return;
    }

    m_activeGenerationRequest = ++m_generationSequence;
    SetGenerating(m_activeGenerationRequest, true);
    if (m_resultPage)
    {
        emit ReviewRequested(m_definition.id, m_activeGenerationRequest, SelectedFiles(), SelectedParameters());
        return;
    }
    emit GenerationRequested(m_definition.id,
                             m_activeGenerationRequest,
                             SelectedFiles(),
                             SelectedParameters());
}

bool AnalysisWorkspace::AllFilesSelected() const
{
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
    if (m_exporting && m_resultPage)
        m_resultPage->SetExportStatus(QStringLiteral("本次导出已取消；上次生成的文件仍可打开。"), !m_generatedFile.isEmpty());
    m_analysisId.clear();
    m_pendingFormat.clear();
    m_exporting = false;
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

void AnalysisWorkspace::SetStatus(const QString& state,
                                  const QString& title,
                                  const QString& detail)
{
    m_statusBanner->setProperty("state", state);
    m_statusTitle->setText(title);
    m_statusDetail->setText(detail);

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
    if (!m_parametersWidget->IsComplete())
    {
        m_stepIndicator->SetStage(0);
        SetStatus("info",
                  QStringLiteral("请先完善分析参数"),
                  QStringLiteral("行业、纳税人类型、企业规模和地区均为必填"));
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
    if (m_recentButton) m_recentButton->setEnabled(!m_generating);
    if (m_cancelButton) m_cancelButton->setVisible(m_generating && !m_exporting);
    if (m_htmlThemeCombo) m_htmlThemeCombo->setEnabled(!m_generating);
    if (m_taxHtmlThemeCombo) m_taxHtmlThemeCombo->setEnabled(!m_generating);
    if (m_financialPptThemeCombo) m_financialPptThemeCombo->setEnabled(!m_generating);
    if (m_taxPptThemeCombo) m_taxPptThemeCombo->setEnabled(!m_generating);
    const bool enabled = m_parametersWidget->IsComplete()
        && m_validationPassed
        && !m_generating;
    const bool wasEnabled = m_generateButton->isEnabled();
    m_generateButton->setEnabled(enabled);
    m_generateButton->setText(m_generating ? (m_resultPage ? QStringLiteral("正在分析…") : QStringLiteral("正在生成…"))
                                           : (!m_analysisId.isEmpty() ? QStringLiteral("查看分析简报")
                                           : (m_reportReady ? QStringLiteral("重新生成报告")
                                                            : QStringLiteral("生成报告"))));
    m_generateButton->setAccessibleDescription(
        enabled ? QStringLiteral("开始生成当前模块的分析报告")
                : (m_generating ? QStringLiteral("报告正在生成")
                                : (!m_parametersWidget->IsComplete()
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

void AnalysisWorkspace::SetAnalysisReady(quint64 requestId, const AnalysisSummary& summary)
{
    if (!m_resultPage || requestId == 0 || requestId != m_activeGenerationRequest || m_exporting) return;
    if (summary.analysisId.isEmpty())
    {
        SetModuleError(requestId, QStringLiteral("分析未返回有效结果，请重试"));
        return;
    }
    m_activeGenerationRequest = 0;
    m_generating = false;
    m_reportReady = true;
    m_freshParametersRequired = true;
    m_completedReportParameters = SelectedParameters();
    m_analysisId = summary.analysisId;
    m_recentSummary = summary;
    m_generatedFile.clear();
    m_resultPage->SetSummary(summary);
    UpdateRecentOverview();
    m_stepIndicator->SetStage(3);
    SetStatus("success", QStringLiteral("分析已完成"), QStringLiteral("可查看简报并选择需要的详细报告"));
    RefreshGenerateButton();
    UpdateExportAppearance();
    m_pages->setCurrentWidget(m_resultPage);
}

void AnalysisWorkspace::UpdateExportAppearance()
{
    if (!m_resultPage || !m_themesPanel) return;
    QComboBox* active = 0;
    const bool financial = m_resultPage->ReportType() == QStringLiteral("financial");
    if (m_resultPage->Format() == QStringLiteral("html"))
        active = financial ? m_htmlThemeCombo : m_taxHtmlThemeCombo;
    else active = financial ? m_financialPptThemeCombo : m_taxPptThemeCombo;
    for (QComboBox* combo : {m_htmlThemeCombo, m_taxHtmlThemeCombo, m_financialPptThemeCombo, m_taxPptThemeCombo})
        if (combo) combo->setVisible(combo == active);
    for (QLabel* label : m_themesPanel->findChildren<QLabel*>())
        label->setVisible(label->buddy() == active && active);
    m_themesPanel->setVisible(active != 0);
}

void AnalysisWorkspace::HandleExportClicked()
{
    if (!m_resultPage || m_generating || m_recentSummary.analysisId.isEmpty()) return;
    AnalysisExportRequest request;
    request.analysisId = m_recentSummary.analysisId;
    request.reportType = m_resultPage->ReportType();
    request.format = m_resultPage->Format();
    request.appearance = SelectedParameters().reportAppearance;
    m_pendingFormat = request.format;
    m_activeGenerationRequest = ++m_generationSequence;
    m_exporting = true;
    m_generating = true;
    m_resultPage->SetBusy(true);
    m_resultPage->SetExportStatus(QStringLiteral("正在生成所选报告，完成后自动打开…"), false);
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
    m_resultPage->SetBusy(false);
    RefreshGenerateButton();
    OpenGeneratedReport();
}

void AnalysisWorkspace::OpenGeneratedReport()
{
    if (!m_resultPage || m_generatedFile.isEmpty() || m_generating) return;
    if (!QFileInfo::exists(m_generatedFile))
    {
        m_resultPage->SetExportStatus(QStringLiteral("报告文件已移动或删除，请重新生成"), false);
        return;
    }
    if (QDesktopServices::openUrl(QUrl::fromLocalFile(m_generatedFile)))
        m_resultPage->SetExportStatus(QStringLiteral("已生成并调用默认程序打开：%1").arg(QFileInfo(m_generatedFile).fileName()), true);
    else
        m_resultPage->SetExportStatus(QStringLiteral("报告已生成，未能打开。请检查 HTML 或 PPTX 的默认程序后点击“再次打开报告”。"), true);
}

void AnalysisWorkspace::OpenReportFolder()
{
    if (!m_resultPage || m_generatedFile.isEmpty() || m_generating) return;
    const QFileInfo file(m_generatedFile);
    if (!file.isFile()) {
        m_resultPage->SetExportStatus(QStringLiteral("报告文件已移动或删除，请重新生成"), false);
        return;
    }
    const bool opened = QDesktopServices::openUrl(QUrl::fromLocalFile(file.absolutePath()));
    m_resultPage->SetExportStatus(opened ? QStringLiteral("已调用系统打开报告所在文件夹")
            : QStringLiteral("报告已生成，未能打开文件夹。保存位置：%1").arg(file.absolutePath()), true);
}

void AnalysisWorkspace::UpdateRecentOverview()
{
    if (!m_recentPanel) return;
    const bool available = !m_recentSummary.analysisId.isEmpty();
    m_recentMetadata->setText(available
        ? QStringLiteral("企业：%1\n报告期间：%2\n分析时间：%3\n%4")
            .arg(m_recentSummary.company, m_recentSummary.period,
                 m_recentSummary.analyzedAt.isValid() ? m_recentSummary.analyzedAt.toLocalTime().toString("yyyy-MM-dd HH:mm:ss")
                                                     : QStringLiteral("未提供"), m_recentSummary.context)
        : QStringLiteral("本次运行尚无成功分析。请在下方填写新分析。"));
    m_recentMetrics->setText(available && !m_recentSummary.metrics.isEmpty()
        ? AnalysisResultWidget::MetricsHtml(m_recentSummary.metrics, false) : QString());
    m_recentMetrics->setVisible(available && !m_recentSummary.metrics.isEmpty());
    m_recentButton->setVisible(available);
}

void AnalysisWorkspace::CancelCurrentTask()
{
    if (!m_generating) return;
    // Background work may finish, but its callback can no longer mutate this UI.
    m_activeGenerationRequest = 0;
    m_generating = false;
    m_exporting = false;
    if (m_resultPage) {
        m_resultPage->SetBusy(false);
        m_resultPage->SetExportStatus(QStringLiteral("已取消本次任务；上次成功结果仍可查看。"), !m_generatedFile.isEmpty());
    }
    SetStatus("info", QStringLiteral("已取消本次任务"), QStringLiteral("上次成功结果保留，可重新开始分析。"));
    RefreshGenerateButton();
}

void AnalysisWorkspace::ClearSession()
{
    InvalidateAnalysisState();
    m_recentSummary = AnalysisSummary();
    m_generatedFile.clear();
    m_completedReportParameters = AnalysisParameters();
    m_freshParametersRequired = false;
    {
        QSignalBlocker blocker(m_parametersWidget);
        m_parametersWidget->Clear();
    }
    for (FileSlotWidget* slot : m_fileSlots) {
        QSignalBlocker blocker(slot);
        slot->SetFilePath(QString());
    }
    if (m_resultPage) m_resultPage->SetSummary(AnalysisSummary());
    UpdateRecentOverview();
    UpdateWorkflowState();
}
