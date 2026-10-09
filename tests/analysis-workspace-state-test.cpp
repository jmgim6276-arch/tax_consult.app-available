#include "analysisparameterswidget.h"
#include "analysisworkspace.h"
#include "fileslotwidget.h"
#include "inlinepreviewwidget.h"
#include "stepindicator.h"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QSettings>
#include <QTemporaryDir>
#include <QStringList>
#include <QToolButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QTabWidget>
#include <QTableWidget>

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
    StepIndicator* financialSteps = workspace.findChild<StepIndicator*>();
    QComboBox* theme = workspace.findChild<QComboBox*>("financialHtmlThemeCombo");
    QComboBox* taxTheme = workspace.findChild<QComboBox*>("taxHtmlThemeCombo");
    QComboBox* financialPpt = workspace.findChild<QComboBox*>("pptThemeCombo");
    QToolButton* parameterToggle = workspace.findChild<QToolButton*>("analysisParametersToggle");
    QWidget* parameterBody = workspace.findChild<QWidget*>("analysisParametersBody");
    QLabel* parameterSummary = workspace.findChild<QLabel*>("analysisParametersSummary");
    QWidget* financialGroups = workspace.findChild<QWidget*>("financialParameterGroups");
    if (!industry || !taxpayer || !size || !region || !generate || !theme || !taxTheme
            || !parameterToggle || !parameterBody || !parameterSummary || !financialGroups)
        return Fail(QStringLiteral("未找到分析参数或生成按钮"));
    if (!financialSteps || !financialSteps->accessibleDescription().contains(QStringLiteral("/4")))
        return Fail(QStringLiteral("财税体检未显示导入、核对、分析、报告四阶段"));
    if (theme->count() != 6 || theme->currentData().toString() != QStringLiteral("random"))
        return Fail(QStringLiteral("原版六种主题或默认值错误"));
    if (taxTheme->count() != 6 || taxTheme->currentData().toString() != QStringLiteral("random"))
        return Fail(QStringLiteral("税务六种主题或默认值错误"));
    if (!financialPpt || financialPpt->count() != 5
            || financialPpt->findData(QStringLiteral("color")) >= 0
            || financialPpt->currentData().toString() != QStringLiteral("commercial"))
        return Fail(QStringLiteral("PPT must expose exactly five fixed templates"));

    if (!parameterBody->isHidden() || financialGroups->isHidden()
            || financialGroups->findChildren<QRadioButton*>("financialParameterChoice").size() != 18)
        return Fail(QStringLiteral("财税总览的四组原位参数未显示完整选项"));
    if (generate->isEnabled())
        return Fail(QStringLiteral("参数未完整时生成按钮已启用"));

    QRadioButton* manufacturingChoice = nullptr;
    for (QRadioButton* choice : financialGroups->findChildren<QRadioButton*>("financialParameterChoice"))
        if (choice->property("parameterValue").toString() == QStringLiteral("manufacturing"))
            manufacturingChoice = choice;
    if (!manufacturingChoice) return Fail(QStringLiteral("制造业原位选项缺失"));
    manufacturingChoice->click();
    if (industry->currentData().toString() != QStringLiteral("manufacturing")
            || !manufacturingChoice->isChecked())
        return Fail(QStringLiteral("原位选项未更新原有行业字段"));

    if (!SelectValue(industry, QStringLiteral("manufacturing"))
            || !SelectValue(taxpayer, QStringLiteral("general"))
            || !SelectValue(size, QStringLiteral("small-micro"))
            || !SelectValue(region, QStringLiteral("urban")))
    {
        return Fail(QStringLiteral("无法设置第一轮分析参数"));
    }

    if (!parameterBody->isHidden() || !financialGroups->findChildren<QRadioButton*>("financialParameterChoice")
            .at(1)->isChecked() || !parameterSummary->text().contains(QStringLiteral("制造业")))
    {
        return Fail(QStringLiteral("财税总览参数选项未与原有字段同步"));
    }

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
            || validationSnapshot.reportAppearance.pptTheme != QStringLiteral("dark")
            || validationSnapshot.reportAppearance.taxHtmlTheme != QStringLiteral("official"))
        return Fail(QStringLiteral("财务 PPT 模板未独立更新快照"));
    workspace.SetValidationResult(beforePptChange, true, QStringLiteral("stale PPT selection"));
    if (generate->isEnabled()) return Fail(QStringLiteral("stale PPT selection accepted"));
    workspace.SetValidationResult(validationRequestId, true, QStringLiteral("PPT valid"));
    generate->click();
    if (generationRequestId == 0)
        return Fail(QStringLiteral("第一轮未发起生成请求"));
    if (generationSnapshot.industry != QStringLiteral("modern-services"))
        return Fail(QStringLiteral("生成请求未携带已校验的参数快照"));
    if (generationSnapshot.reportAppearance.financialHtmlTheme != QStringLiteral("dark") || theme->isEnabled())
        return Fail(QStringLiteral("生成时主题未冻结在请求快照中"));
    if (generationSnapshot.reportAppearance.taxHtmlTheme != QStringLiteral("official") || taxTheme->isEnabled())
        return Fail(QStringLiteral("生成时税务主题未冻结在请求快照中"));
    if (financialPpt->isEnabled()
            || generationSnapshot.reportAppearance.pptTheme != QStringLiteral("dark"))
        return Fail(QStringLiteral("生成时 PPT 模板未冻结在请求快照中"));
    const QString completedReport = settingsRoot.path() + QStringLiteral("/completed-report.html");
    QFile completedFile(completedReport);
    if (!completedFile.open(QIODevice::WriteOnly)
            || completedFile.write("<html><body>Anonymous report</body></html>") <= 0)
        return Fail(QStringLiteral("无法创建回归所需的匿名 HTML 文件"));
    completedFile.close();
    workspace.SetReportReady(generationRequestId, completedReport);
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
    QComboBox* restoredPpt = restored.findChild<QComboBox*>("pptThemeCombo");
    if (!restoredPpt || restoredPpt->currentData().toString() != QStringLiteral("dark")
            || settings.value(QStringLiteral("reports/pptTheme")).toString() != QStringLiteral("dark"))
        return Fail(QStringLiteral("PPT preference not restored"));
    settings.setValue(QStringLiteral("reports/pptTheme"), QStringLiteral("color"));
    qunsetenv("SYY_LEGACY_PPT_CONFIG");
    AnalysisWorkspace recovered(AnalysisModuleDefinition(QStringLiteral("financial-statements"),
          QStringLiteral("financial"), QStringLiteral("fixed templates"), requirements));
    if (recovered.SelectedParameters().reportAppearance.pptTheme != QStringLiteral("commercial")
            || !recovered.findChild<QComboBox*>("pptThemeCombo"))
        return Fail(QStringLiteral("missing legacy config must not hide native themes"));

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

    QList<FileRequirement> invoiceRequirements;
    invoiceRequirements << FileRequirement(QStringLiteral("purchase-invoices"), QStringLiteral("进项发票"),
                                           QStringLiteral("Excel"), QStringList() << QStringLiteral("xlsx"))
                        << FileRequirement(QStringLiteral("sales-invoices"), QStringLiteral("销项发票"),
                                           QStringLiteral("Excel"), QStringList() << QStringLiteral("xlsx"));
    AnalysisWorkspace invoice(AnalysisModuleDefinition(QStringLiteral("purchase-sales-invoices"),
        QStringLiteral("票据处理"), QStringLiteral("进销项 Excel 分析"), invoiceRequirements));
    QTabWidget* invoiceTabs = invoice.findChild<QTabWidget*>("invoiceWorkflowTabs");
    QTableWidget* invoiceFiles = invoice.findChild<QTableWidget*>("invoiceSelectedFilesTable");
    if (!invoiceTabs || invoiceTabs->count() != 4 || invoiceTabs->currentIndex() != 1
            || invoiceTabs->tabText(0) != QStringLiteral("票据批量处理")
            || invoiceTabs->tabText(1) != QStringLiteral("进销项分析")
            || invoiceTabs->tabText(2) != QStringLiteral("传统电票生成")
            || invoiceTabs->tabText(3) != QStringLiteral("发放工资条")
            || !invoiceFiles || invoiceFiles->rowCount() != 2)
        return Fail(QStringLiteral("票据四页签或真实进销项文件表缺失"));
    for (int index : {0, 2, 3})
    {
        if (invoiceTabs->widget(index)->findChildren<QPushButton*>().size() != 0
                || invoiceTabs->widget(index)->findChild<QLabel*>("invoiceUnavailableDetail") == 0)
            return Fail(QStringLiteral("缺失票据能力显示了可执行按钮或未解释缺口"));
    }
    quint64 invoiceRequestId = 0;
    QObject::connect(&invoice, &AnalysisWorkspace::ValidationRequested,
                     [&](const QString&, quint64 id, const QStringList&, const AnalysisParameters&) {
                         invoiceRequestId = id;
                     });
    AnalysisParameters invoiceParameters;
    invoiceParameters.industry = QStringLiteral("manufacturing");
    invoiceParameters.taxpayerType = QStringLiteral("general");
    invoiceParameters.enterpriseSize = QStringLiteral("small-micro");
    invoiceParameters.region = QStringLiteral("urban");
    invoice.findChild<AnalysisParametersWidget*>()->SetParameters(invoiceParameters);
    QList<FileSlotWidget*> invoiceSlots = invoice.findChildren<FileSlotWidget*>();
    if (invoiceSlots.size() != 2) return Fail(QStringLiteral("进销项文件位数量错误"));
    invoiceSlots.at(0)->SetFilePath(QStringLiteral("C:/anonymous/purchase.xlsx"));
    invoiceSlots.at(1)->SetFilePath(QStringLiteral("C:/anonymous/sales.xlsx"));
    if (invoiceRequestId == 0 || invoiceFiles->item(0, 1)->text() != QStringLiteral("purchase.xlsx")
            || invoiceFiles->item(1, 1)->text() != QStringLiteral("sales.xlsx"))
        return Fail(QStringLiteral("进销项文件列表未反映实际已选文件"));
    const quint64 beforeDuplicateSelection = invoiceRequestId;
    invoiceSlots.at(1)->SetFilePath(QStringLiteral("C:/anonymous/sales.xlsx"));
    if (invoiceRequestId != beforeDuplicateSelection)
        return Fail(QStringLiteral("重复选择同一文件重复发起校验"));
    invoice.SetValidationResult(invoiceRequestId, false, QStringLiteral("字段缺失"));
    if (invoiceFiles->item(0, 3)->text() != QStringLiteral("校验未通过")
            || invoice.findChild<QPushButton*>("primaryButton")->isEnabled())
        return Fail(QStringLiteral("失败校验错误显示成功或开放报告生成"));

    const QString captureDir = QString::fromLocal8Bit(qgetenv("SYY_CAPTURE_DIR"));
    if (!captureDir.isEmpty())
    {
        QDir().mkpath(captureDir);
        QFile styleFile(QDir::current().absoluteFilePath(QStringLiteral("../../app/styles.qss")));
        if (styleFile.open(QIODevice::ReadOnly)) application.setStyleSheet(QString::fromUtf8(styleFile.readAll()));
        AnalysisWorkspace financialCapture(AnalysisModuleDefinition(QStringLiteral("financial-statements"),
            QStringLiteral("财税体检"), QStringLiteral("导入财务报表，核对后分析并生成报告"), requirements));
        QScrollArea financialFrame;
        financialFrame.setWidgetResizable(true);
        financialFrame.setWidget(&financialCapture);
        financialFrame.resize(1120, 720);
        financialFrame.show();
        application.processEvents();
        financialFrame.grab().save(QDir(captureDir).filePath(QStringLiteral("u4-financial-import-1120.png")));
        const QString actualReport = QString::fromLocal8Bit(qgetenv("SYY_REPORT_CAPTURE_PATH"));
        if (!actualReport.isEmpty())
        {
            QString previewError;
            InlinePreviewWidget preview;
            if (!preview.LoadReport(actualReport, previewError))
                return Fail(QStringLiteral("真实报告无法加载到 Qt 预览：%1").arg(previewError));
            preview.SetExpanded(true, false);
            preview.resize(1120, 620);
            preview.show();
            application.processEvents();
            preview.grab().save(QDir(captureDir).filePath(QStringLiteral("u4-report-preview-component-1120.png")));
        }
        financialFrame.takeWidget();
        QScrollArea invoiceFrame;
        invoiceFrame.setWidgetResizable(true);
        invoiceFrame.setWidget(&invoice);
        invoiceFrame.resize(1120, 720);
        invoiceFrame.show();
        application.processEvents();
        invoiceFrame.verticalScrollBar()->setValue(invoiceFrame.verticalScrollBar()->maximum());
        application.processEvents();
        invoiceFrame.grab().save(QDir(captureDir).filePath(QStringLiteral("u4-invoice-validation-error-1120.png")));
        invoiceTabs->setCurrentIndex(0);
        invoiceFrame.verticalScrollBar()->setValue(0);
        application.processEvents();
        invoiceFrame.grab().save(QDir(captureDir).filePath(QStringLiteral("u4-invoice-unavailable-1120.png")));
        invoiceFrame.takeWidget();
    }

    quint64 invoiceGenerationId = 0;
    QObject::connect(&invoice, &AnalysisWorkspace::GenerationRequested,
                     [&](const QString&, quint64 id, const QStringList&, const AnalysisParameters&) {
                         invoiceGenerationId = id;
                     });
    invoiceSlots.at(1)->SetFilePath(QStringLiteral("C:/anonymous/sales-again.xlsx"));
    QTableWidget* purchaseDetails = invoice.findChild<QTableWidget*>("invoicePurchaseDetailsTable");
    QTableWidget* salesDetails = invoice.findChild<QTableWidget*>("invoiceSalesDetailsTable");
    if (!purchaseDetails || !salesDetails || purchaseDetails->columnCount() != 12
            || salesDetails->columnCount() != 12)
        return Fail(QStringLiteral("进销项原版双表结构缺失"));
    InvoicePreviewData preview;
    preview.purchaseCount = 5;
    preview.salesCount = 1;
    for (int index = 0; index < 5; ++index)
        preview.purchaseRows.append(QStringList() << QString::number(index + 1)
            << QStringLiteral("进项-%1").arg(index + 1) << QStringLiteral("匿名企业"));
    preview.salesRows.append(QStringList() << QStringLiteral("1")
        << QStringLiteral("销项-1") << QStringLiteral("匿名企业"));
    invoice.SetInvoicePreview(beforeDuplicateSelection, preview);
    if (purchaseDetails->rowCount() != 0) return Fail(QStringLiteral("旧请求发票预览污染新文件"));
    invoice.SetInvoicePreview(invoiceRequestId, preview);
    if (purchaseDetails->rowCount() != 3 || salesDetails->rowCount() != 1
            || purchaseDetails->item(0, 1)->text() != QStringLiteral("进项-1")
            || salesDetails->item(0, 1)->text() != QStringLiteral("销项-1"))
        return Fail(QStringLiteral("真实发票预览未进入双表"));
    invoice.findChildren<QPushButton*>("invoicePageButton").at(1)->click();
    if (purchaseDetails->rowCount() != 2 || purchaseDetails->item(0, 1)->text() != QStringLiteral("进项-4"))
        return Fail(QStringLiteral("进项分页丢失记录"));
    invoice.SetValidationResult(invoiceRequestId, true, QStringLiteral("测试校验通过"));
    invoice.findChild<QPushButton*>("primaryButton")->click();
    if (invoiceGenerationId == 0) return Fail(QStringLiteral("有效票据文件未进入现有生成链路"));
    invoice.SetReportReady(invoiceGenerationId, QStringLiteral("C:/anonymous/no-output"));
    if (invoice.findChild<QPushButton*>("primaryButton")->text() != QStringLiteral("生成报告")
            || invoice.findChild<QFrame*>("statusBanner")->property("state").toString() != QStringLiteral("error"))
        return Fail(QStringLiteral("无实际输出时错误显示报告已生成"));

    qInfo("PASS: financial lifecycle, four invoice tabs, real file list and unavailable capability state");
    return 0;
}
