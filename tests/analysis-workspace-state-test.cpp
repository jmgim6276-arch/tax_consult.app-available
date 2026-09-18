#include "analysisparameterswidget.h"
#include "analysisworkspace.h"
#include "fileslotwidget.h"

#include <QApplication>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QSettings>
#include <QTemporaryDir>
#include <QStringList>
#include <QToolButton>

namespace
{
int Fail(const QString& message)
{
    qCritical("FAIL: %s", qPrintable(message));
    return 1;
}

bool SelectValue(QComboBox* comboBox, const QString& value)
{
    const int index = comboBox ? comboBox->findData(value) : -1;
    if (index < 0)
        return false;
    comboBox->setCurrentIndex(index);
    return true;
}
}

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    QTemporaryDir settingsRoot;
    if (!settingsRoot.isValid()) return Fail(QStringLiteral("temporary settings directory unavailable"));
    application.setOrganizationName(QStringLiteral("CaishuiTests"));
    application.setApplicationName(QStringLiteral("WorkspaceThemeState"));
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, settingsRoot.path());
    const QString pptConfigPath = settingsRoot.path() + QStringLiteral("/legacy-ppt.ini");
    QSettings pptConfig(pptConfigPath, QSettings::IniFormat);
    pptConfig.setValue(QStringLiteral("themes/financial"), QStringLiteral("green"));
    pptConfig.setValue(QStringLiteral("themes/tax"), QStringLiteral("red"));
    pptConfig.sync();
    qputenv("SYY_LEGACY_PPT_CONFIG", pptConfigPath.toLocal8Bit());

    AnalysisParameters invalidParameters;
    invalidParameters.industry = QStringLiteral("not-a-real-industry");
    invalidParameters.taxpayerType = QStringLiteral("general");
    invalidParameters.enterpriseSize = QStringLiteral("small-micro");
    invalidParameters.region = QStringLiteral("urban");
    if (invalidParameters.IsComplete())
        return Fail(QStringLiteral("非空但无效的参数值被视为完整"));

    QList<FileRequirement> requirements;
    requirements
        << FileRequirement(QStringLiteral("financial-statements"),
                           QStringLiteral("财务报表文件"),
                           QStringLiteral("测试"),
                           QStringList() << QStringLiteral("xlsx"))
        << FileRequirement(QStringLiteral("supplemental-statements"),
                           QStringLiteral("补充财务报表（可选）"),
                           QStringLiteral("测试"),
                           QStringList() << QStringLiteral("xlsx"),
                           false);
    AnalysisWorkspace workspace(
        AnalysisModuleDefinition(QStringLiteral("financial-statements"),
                                 QStringLiteral("财务报表分析"),
                                 QStringLiteral("状态回归测试"),
                                 requirements));

    QComboBox* industry = workspace.findChild<QComboBox*>("analysisIndustrySelect");
    QComboBox* taxpayer = workspace.findChild<QComboBox*>("analysisTaxpayerTypeSelect");
    QComboBox* size = workspace.findChild<QComboBox*>("analysisEnterpriseSizeSelect");
    QComboBox* region = workspace.findChild<QComboBox*>("analysisRegionSelect");
    QPushButton* generate = workspace.findChild<QPushButton*>("primaryButton");
    QComboBox* theme = workspace.findChild<QComboBox*>("financialHtmlThemeCombo");
    QComboBox* taxTheme = workspace.findChild<QComboBox*>("taxHtmlThemeCombo");
    QComboBox* financialPpt = workspace.findChild<QComboBox*>("financialPptThemeCombo");
    QComboBox* taxPpt = workspace.findChild<QComboBox*>("taxPptThemeCombo");
    QToolButton* parameterToggle = workspace.findChild<QToolButton*>("analysisParametersToggle");
    QWidget* parameterBody = workspace.findChild<QWidget*>("analysisParametersBody");
    QLabel* parameterSummary = workspace.findChild<QLabel*>("analysisParametersSummary");
    if (!industry || !taxpayer || !size || !region || !generate || !theme || !taxTheme
            || !parameterToggle || !parameterBody || !parameterSummary)
        return Fail(QStringLiteral("未找到分析参数或生成按钮"));
    if (theme->count() != 6 || theme->currentData().toString() != QStringLiteral("random"))
        return Fail(QStringLiteral("原版六种主题或默认值错误"));
    if (taxTheme->count() != 6 || taxTheme->currentData().toString() != QStringLiteral("random"))
        return Fail(QStringLiteral("税务六种主题或默认值错误"));
    if (!financialPpt || !taxPpt || financialPpt->count() != 6 || taxPpt->count() != 6
            || financialPpt->findData(QStringLiteral("color")) < 0
            || taxPpt->findData(QStringLiteral("color")) < 0
            || financialPpt->currentData().toString() != QStringLiteral("green")
            || taxPpt->currentData().toString() != QStringLiteral("red"))
        return Fail(QStringLiteral("PPT 五套固定模板及彩色混配选项未正确继承配置"));

    parameterToggle->setChecked(false);
    if (!parameterToggle->isChecked() || parameterBody->isHidden())
        return Fail(QStringLiteral("参数未完整时仍允许折叠必填项"));
    if (generate->isEnabled())
        return Fail(QStringLiteral("参数未完整时生成按钮已启用"));

    if (!SelectValue(industry, QStringLiteral("manufacturing"))
            || !SelectValue(taxpayer, QStringLiteral("general"))
            || !SelectValue(size, QStringLiteral("small-micro"))
            || !SelectValue(region, QStringLiteral("urban")))
    {
        return Fail(QStringLiteral("无法设置第一轮分析参数"));
    }

    parameterToggle->setChecked(false);
    if (!parameterBody->isHidden()
            || !parameterSummary->text().contains(QStringLiteral("制造业")))
    {
        return Fail(QStringLiteral("参数完整后无法折叠并查看中文摘要"));
    }
    parameterToggle->setChecked(true);

    FileSlotWidget* financialStatements = 0;
    FileSlotWidget* supplementalStatements = 0;
    for (FileSlotWidget* slot : workspace.findChildren<FileSlotWidget*>())
    {
        if (slot->RequirementId() == QStringLiteral("financial-statements"))
            financialStatements = slot;
        else if (slot->RequirementId() == QStringLiteral("supplemental-statements"))
            supplementalStatements = slot;
    }
    if (!financialStatements || !supplementalStatements)
        return Fail(QStringLiteral("未找到两个财务报表文件位"));

    quint64 validationRequestId = 0;
    quint64 generationRequestId = 0;
    AnalysisParameters validationSnapshot;
    AnalysisParameters generationSnapshot;
    QObject::connect(
        &workspace,
        &AnalysisWorkspace::ValidationRequested,
        [&](const QString&, quint64 requestId, const QStringList&, const AnalysisParameters& parameters) {
            validationRequestId = requestId;
            validationSnapshot = parameters;
        });
    QObject::connect(
        &workspace,
        &AnalysisWorkspace::ReviewRequested,
        [&](const QString&, quint64 requestId, const QStringList&, const AnalysisParameters& parameters) {
            generationRequestId = requestId;
            generationSnapshot = parameters;
        });

    financialStatements->SetFilePath(QStringLiteral("C:/anonymous/company-a-statements.xlsx"));
    if (validationRequestId == 0)
        return Fail(QStringLiteral("单个多报表工作簿选择后未发起校验"));
    if (workspace.SelectedFiles().count() != 1)
        return Fail(QStringLiteral("未选的可选文件位被传给了解析器"));

    const quint64 staleValidationRequestId = validationRequestId;
    if (validationSnapshot.industry != QStringLiteral("manufacturing"))
        return Fail(QStringLiteral("校验请求未携带参数快照"));

    if (!SelectValue(industry, QStringLiteral("modern-services")))
        return Fail(QStringLiteral("无法在校验期间修改行业参数"));
    if (validationRequestId == staleValidationRequestId
            || validationSnapshot.industry != QStringLiteral("modern-services"))
    {
        return Fail(QStringLiteral("参数变化后未发起新的校验快照"));
    }

    workspace.SetValidationResult(staleValidationRequestId, true, QStringLiteral("过期校验结果"));
    if (generate->isEnabled())
        return Fail(QStringLiteral("过期校验结果错误启用了生成按钮"));

    workspace.SetValidationResult(validationRequestId, true, QStringLiteral("测试校验通过"));
    if (!generate->isEnabled())
        return Fail(QStringLiteral("第一轮校验通过后生成按钮未启用"));

    const quint64 beforeThemeChange = validationRequestId;
    if (!SelectValue(theme, QStringLiteral("dark"))
            || !workspace.SelectedParameters().IsComplete()
            || validationRequestId == beforeThemeChange
            || validationSnapshot.reportAppearance.financialHtmlTheme != QStringLiteral("dark"))
        return Fail(QStringLiteral("主题变化未保留业务参数并更新校验快照"));
    workspace.SetValidationResult(beforeThemeChange, true, QStringLiteral("过期主题校验"));
    if (generate->isEnabled()) return Fail(QStringLiteral("过期主题校验错误启用了生成按钮"));
    workspace.SetValidationResult(validationRequestId, true, QStringLiteral("主题校验通过"));

    const quint64 beforeTaxThemeChange = validationRequestId;
    const AnalysisParameters beforeTaxTheme = workspace.SelectedParameters();
    if (!SelectValue(taxTheme, QStringLiteral("official"))
            || validationRequestId == beforeTaxThemeChange
            || workspace.SelectedParameters() == beforeTaxTheme
            || !workspace.SelectedParameters().IsComplete()
            || validationSnapshot.reportAppearance.taxHtmlTheme != QStringLiteral("official")
            || validationSnapshot.reportAppearance.financialHtmlTheme != QStringLiteral("dark"))
        return Fail(QStringLiteral("税务主题未独立更新请求快照"));
    workspace.SetValidationResult(beforeTaxThemeChange, true, QStringLiteral("过期税务主题校验"));
    if (generate->isEnabled()) return Fail(QStringLiteral("过期税务主题校验错误启用了生成按钮"));
    workspace.SetValidationResult(validationRequestId, true, QStringLiteral("税务主题校验通过"));
    const quint64 beforePptChange = validationRequestId;
    const AnalysisParameters beforePpt = workspace.SelectedParameters();
    if (!SelectValue(financialPpt, QStringLiteral("dark"))
            || validationRequestId == beforePptChange || workspace.SelectedParameters() == beforePpt
            || !workspace.SelectedParameters().IsComplete()
            || validationSnapshot.reportAppearance.financialPptTheme != QStringLiteral("dark")
            || validationSnapshot.reportAppearance.taxPptTheme != QStringLiteral("red")
            || validationSnapshot.reportAppearance.taxHtmlTheme != QStringLiteral("official"))
        return Fail(QStringLiteral("财务 PPT 模板未独立更新快照"));
    const quint64 beforeTaxPptChange = validationRequestId;
    const AnalysisParameters beforeTaxPpt = workspace.SelectedParameters();
    if (!SelectValue(taxPpt, QStringLiteral("color"))
            || validationRequestId == beforeTaxPptChange || workspace.SelectedParameters() == beforeTaxPpt
            || validationSnapshot.reportAppearance.taxPptTheme != QStringLiteral("color")
            || validationSnapshot.reportAppearance.financialPptTheme != QStringLiteral("dark")
            || validationSnapshot.reportAppearance.financialHtmlTheme != QStringLiteral("dark"))
        return Fail(QStringLiteral("税务 PPT 模板未独立更新快照"));
    workspace.SetValidationResult(beforeTaxPptChange, true, QStringLiteral("过期 PPT 模板校验"));
    if (generate->isEnabled()) return Fail(QStringLiteral("过期 PPT 模板校验错误启用了生成按钮"));
    workspace.SetValidationResult(validationRequestId, true, QStringLiteral("PPT 模板校验通过"));
    generate->click();
    if (generationRequestId == 0)
        return Fail(QStringLiteral("第一轮未发起生成请求"));
    if (generationSnapshot.industry != QStringLiteral("modern-services"))
        return Fail(QStringLiteral("生成请求未携带已校验的参数快照"));
    if (generationSnapshot.reportAppearance.financialHtmlTheme != QStringLiteral("dark") || theme->isEnabled())
        return Fail(QStringLiteral("生成时主题未冻结在请求快照中"));
    if (generationSnapshot.reportAppearance.taxHtmlTheme != QStringLiteral("official") || taxTheme->isEnabled())
        return Fail(QStringLiteral("生成时税务主题未冻结在请求快照中"));
    if (financialPpt->isEnabled() || taxPpt->isEnabled()
            || generationSnapshot.reportAppearance.financialPptTheme != QStringLiteral("dark")
            || generationSnapshot.reportAppearance.taxPptTheme != QStringLiteral("color"))
        return Fail(QStringLiteral("生成时 PPT 模板未冻结在请求快照中"));
    workspace.SetReportReady(generationRequestId, QStringLiteral("C:/anonymous/report"));
    if (!theme->isEnabled() || !SelectValue(theme, QStringLiteral("retro"))
            || !workspace.SelectedParameters().IsComplete()
            || generationSnapshot.reportAppearance.financialHtmlTheme != QStringLiteral("dark"))
        return Fail(QStringLiteral("完成后切换主题破坏业务参数或已发出的快照"));
    QSettings settings;
    if (settings.value(QStringLiteral("reports/financialHtmlTheme")).toString() != QStringLiteral("retro"))
        return Fail(QStringLiteral("主题选择未保存"));
    AnalysisWorkspace restored(AnalysisModuleDefinition(QStringLiteral("financial-statements"),
        QStringLiteral("财务报表分析"), QStringLiteral("主题偏好测试"), requirements));
    QComboBox* restoredTheme = restored.findChild<QComboBox*>("financialHtmlThemeCombo");
    if (!restoredTheme || restoredTheme->currentData().toString() != QStringLiteral("retro"))
        return Fail(QStringLiteral("新窗口未恢复主题偏好"));
    QComboBox* restoredTaxTheme = restored.findChild<QComboBox*>("taxHtmlThemeCombo");
    if (!taxTheme->isEnabled() || !restoredTaxTheme || restoredTaxTheme->currentData().toString() != QStringLiteral("official"))
        return Fail(QStringLiteral("新窗口未恢复独立税务主题偏好"));
    QComboBox* restoredFinancialPpt = restored.findChild<QComboBox*>("financialPptThemeCombo");
    QComboBox* restoredTaxPpt = restored.findChild<QComboBox*>("taxPptThemeCombo");
    if (!financialPpt->isEnabled() || !taxPpt->isEnabled() || !restoredFinancialPpt || !restoredTaxPpt
            || restoredFinancialPpt->currentData().toString() != QStringLiteral("dark")
            || restoredTaxPpt->currentData().toString() != QStringLiteral("color"))
        return Fail(QStringLiteral("新窗口未恢复分别保存的 PPT 模板偏好"));

    // Invalid old preferences recover to configured themes; color is now a valid choice.
    settings.setValue(QStringLiteral("reports/financialPptTheme"), QStringLiteral("unknown-color"));
    settings.setValue(QStringLiteral("reports/taxPptTheme"), QStringLiteral("unknown"));
    AnalysisWorkspace recovered(AnalysisModuleDefinition(QStringLiteral("financial-statements"),
        QStringLiteral("财务报表分析"), QStringLiteral("模板偏好恢复测试"), requirements));
    if (recovered.SelectedParameters().reportAppearance.financialPptTheme != QStringLiteral("green")
            || recovered.SelectedParameters().reportAppearance.taxPptTheme != QStringLiteral("red"))
        return Fail(QStringLiteral("失效的 PPT 偏好未恢复为已配置模板"));
    qunsetenv("SYY_LEGACY_PPT_CONFIG");
    AnalysisWorkspace unconfigured(AnalysisModuleDefinition(QStringLiteral("financial-statements"),
        QStringLiteral("财务报表分析"), QStringLiteral("通用模式测试"), requirements));
    if (unconfigured.findChild<QComboBox*>("financialPptThemeCombo")
            || !unconfigured.SelectedParameters().reportAppearance.financialPptTheme.isEmpty())
        return Fail(QStringLiteral("通用模式错误显示原版 PPT 模板选择"));

    // Reproduce the review finding: the operator edits one parameter before
    // replacing a completed report's file. Unchanged parameters from company A
    // must not silently remain selected for company B.
    if (!SelectValue(industry, QStringLiteral("software-internet")))
        return Fail(QStringLiteral("无法修改第二轮行业参数"));
    if (generationSnapshot.industry != QStringLiteral("modern-services"))
        return Fail(QStringLiteral("界面变化修改了已发出的生成参数快照"));
    financialStatements->SetFilePath(QStringLiteral("C:/anonymous/company-b-statements.xlsx"));

    const AnalysisParameters nextParameters = workspace.SelectedParameters();
    if (!nextParameters.taxpayerType.isEmpty()
            || !nextParameters.enterpriseSize.isEmpty()
            || !nextParameters.region.isEmpty())
    {
        return Fail(QStringLiteral("新一轮分析静默复用了上一企业的未修改参数"));
    }
    if (nextParameters.IsComplete())
        return Fail(QStringLiteral("新一轮分析在重新确认全部参数前被视为完整"));
    if (generate->isEnabled())
        return Fail(QStringLiteral("新一轮参数未确认时生成按钮仍可用"));

    qInfo("PASS: HTML themes, five fixed PPT templates plus mixed-color mode, configuration defaults, persistence, immutable snapshots, stale validation and next-company reset");
    return 0;
}
