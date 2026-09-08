#include "analysisworkspace.h"

#include "analysisparameterswidget.h"
#include "fileslotwidget.h"
#include "stepindicator.h"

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
      m_statusAnimation(0),
      m_generateAnimation(0),
      m_validationPassed(false),
      m_generating(false),
      m_reportReady(false),
      m_freshParametersRequired(false),
      m_validationSequence(0),
      m_activeValidationRequest(0),
      m_generationSequence(0),
      m_activeGenerationRequest(0)
{
    setObjectName("analysisWorkspace");

    QVBoxLayout* rootLayout = new QVBoxLayout(this);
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
        actionLayout->addWidget(themeLabel);
        actionLayout->addWidget(m_htmlThemeCombo);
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
        actionLayout->addWidget(taxThemeLabel);
        actionLayout->addWidget(m_taxHtmlThemeCombo);
        connect(m_taxHtmlThemeCombo, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
                this, &AnalysisWorkspace::HandleReportThemeChanged);
    }
    actionLayout->addStretch();
    actionLayout->addWidget(m_generateButton);

    rootLayout->addWidget(titleLabel);
    rootLayout->addSpacing(8);
    rootLayout->addWidget(descriptionLabel);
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
    return parameters;
}

void AnalysisWorkspace::HandleReportThemeChanged()
{
    if (!m_htmlThemeCombo || m_generating) return;
    QSettings settings;
    settings.setValue(QStringLiteral("reports/financialHtmlTheme"), m_htmlThemeCombo->currentData());
    if (m_taxHtmlThemeCombo)
        settings.setValue(QStringLiteral("reports/taxHtmlTheme"), m_taxHtmlThemeCombo->currentData());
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
                  QStringLiteral("正在生成报告"),
                  QStringLiteral("请保持软件运行，完成后会在此处提示"));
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

    m_activeGenerationRequest = ++m_generationSequence;
    SetGenerating(m_activeGenerationRequest, true);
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
    if (m_htmlThemeCombo) m_htmlThemeCombo->setEnabled(!m_generating);
    if (m_taxHtmlThemeCombo) m_taxHtmlThemeCombo->setEnabled(!m_generating);
    const bool enabled = m_parametersWidget->IsComplete()
        && m_validationPassed
        && !m_generating;
    const bool wasEnabled = m_generateButton->isEnabled();
    m_generateButton->setEnabled(enabled);
    m_generateButton->setText(m_generating ? QStringLiteral("正在生成…")
                                           : (m_reportReady ? QStringLiteral("重新生成报告")
                                                            : QStringLiteral("生成报告")));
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
