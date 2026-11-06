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
if (!financialPpt || financialPpt->count() != 6
            || financialPpt->findData(QStringLiteral("color")) < 0)
        return Fail(QStringLiteral("PPT fixed and mixed styles unavailable"));
    if (!workspace.SelectedParameters().IsComplete() || generate->isEnabled())
        return Fail(QStringLiteral("defaults must be complete, but empty files must not enable analysis"));
    if (workspace.SelectedParameters().industry != QStringLiteral("software-internet")
            || workspace.SelectedParameters().region != QStringLiteral("town"))
        return Fail(QStringLiteral("confirmed per-company defaults missing"));
    if (!parameterBody->isHidden() || financialGroups->isHidden()
            || financialGroups->findChildren<QRadioButton*>("financialParameterChoice").size() != 18)
        return Fail(QStringLiteral("financial single-selection groups missing"));
    const QList<FileSlotWidget*> fileSlots = workspace.findChildren<FileSlotWidget*>();
    FileSlotWidget* financialStatements = fileSlots.at(0);
    quint64 validationRequestId = 0;
    quint64 generationRequestId = 0;
    int validationCount = 0;
    AnalysisParameters generationSnapshot;
    QObject::connect(&workspace, &AnalysisWorkspace::ValidationRequested,
        [&](const QString&, quint64 request, const QStringList&, const AnalysisParameters&) {
            validationRequestId = request;
            ++validationCount;
        });
    QObject::connect(&workspace, &AnalysisWorkspace::ReviewRequested,
        [&](const QString&, quint64 request, const QStringList&, const AnalysisParameters& parameters) {
            generationRequestId = request;
            generationSnapshot = parameters;
        });
    financialStatements->SetFilePath(QStringLiteral("C:/anonymous/company-a.xlsx"));
    const quint64 firstValidation = validationRequestId;
    SelectValue(industry, QStringLiteral("manufacturing"));
    if (validationCount != 1 || validationRequestId != firstValidation)
        return Fail(QStringLiteral("parameter edit reparsed files before import finished"));
    FinancialPreviewData financialPreview;
    financialPreview.company = QStringLiteral("匿名财税测试有限公司");
    financialPreview.period = QStringLiteral("2026年一季度");
    financialPreview.amountUnit = QStringLiteral("万元");
    financialPreview.values.append({QStringLiteral("收入金额"), 9.0, false});
    financialPreview.values.append({QStringLiteral("利润金额（利润总额）"), -1.84, false});
    financialPreview.values.append({QStringLiteral("毛利率"), 0.44, true});
    workspace.SetFinancialPreview(validationRequestId, financialPreview);
    workspace.SetValidationResult(validationRequestId, true, QStringLiteral("valid"));
    if (!generate->isEnabled()) return Fail(QStringLiteral("valid import did not enable analysis"));
    const QList<QWidget*> cards = workspace.findChildren<QWidget*>("financialOverviewCard");
    if (cards.size() != 8 || cards.at(0)->property("targetValue").toDouble() != 9.0
            || cards.at(4)->property("targetValue").toDouble() != -1.84)
        return Fail(QStringLiteral("automatic preview did not preserve amounts and negative profit"));
    SelectValue(industry, QStringLiteral("modern-services"));
    SelectValue(taxpayer, QStringLiteral("general"));
    SelectValue(theme, QStringLiteral("dark"));
    SelectValue(taxTheme, QStringLiteral("official"));
    SelectValue(financialPpt, QStringLiteral("color"));
    if (validationCount != 1 || !generate->isEnabled()
            || cards.at(0)->property("targetValue").toDouble() != 9.0)
        return Fail(QStringLiteral("business or appearance choices cleared the parsed dashboard"));
    generate->click();
    if (generationRequestId == 0 || generationSnapshot.industry != QStringLiteral("modern-services")
            || generationSnapshot.taxpayerType != QStringLiteral("general")
            || generationSnapshot.reportAppearance.pptTheme != QStringLiteral("color"))
        return Fail(QStringLiteral("analysis did not freeze the final context"));
    const quint64 staleGeneration = generationRequestId;
    financialStatements->SetFilePath(QStringLiteral("C:/anonymous/company-b.xlsx"));
    workspace.SetModuleError(staleGeneration, QStringLiteral("stale failure"));
    workspace.SetFinancialPreview(firstValidation, financialPreview);
    workspace.SetValidationResult(firstValidation, true, QStringLiteral("stale validation"));
    if (generate->isEnabled() || cards.at(0)->property("hasValue").toBool()
            || workspace.SelectedParameters().industry != QStringLiteral("software-internet")
            || workspace.SelectedParameters().taxpayerType != QStringLiteral("small-scale"))
        return Fail(QStringLiteral("new company retained prior context or accepted stale values"));
    QList<FileRequirement> invoiceRequirements;
    invoiceRequirements << FileRequirement(QStringLiteral("purchase-invoices"), QStringLiteral("进项发票"),
                                           QStringLiteral("Excel"), QStringList() << QStringLiteral("xlsx"))
                        << FileRequirement(QStringLiteral("sales-invoices"), QStringLiteral("销项发票"),
                                           QStringLiteral("Excel"), QStringList() << QStringLiteral("xlsx"));
    AnalysisWorkspace invoice(AnalysisModuleDefinition(QStringLiteral("purchase-sales-invoices"),
        QStringLiteral("票据处理"), QStringLiteral("进销项 Excel 分析"), invoiceRequirements));
    QTabWidget* invoiceTabs = invoice.findChild<QTabWidget*>("invoiceWorkflowTabs");
    QTableWidget* invoiceFiles = invoice.findChild<QTableWidget*>("invoiceSelectedFilesTable");
    if (!invoiceTabs || invoiceTabs->count() != 3 || invoiceTabs->currentIndex() != 1
            || invoiceTabs->tabText(0) != QStringLiteral("票据批量处理")
            || invoiceTabs->tabText(1) != QStringLiteral("进销项分析")
            || invoiceTabs->tabText(2) != QStringLiteral("发放工资条")
            || !invoiceFiles || invoiceFiles->rowCount() != 2)
        return Fail(QStringLiteral("票据三页签或真实进销项文件表缺失"));
    if (!invoiceTabs->widget(0)->findChild<QTableWidget*>("invoiceBatchFilesTable")
            || !invoiceTabs->widget(0)->findChild<QLabel*>("invoicePdfStatus"))
        return Fail(QStringLiteral("票据 PDF 面板缺失"));
    QWidget* payslip = invoiceTabs->widget(2);
    if (!payslip->findChild<QTableWidget*>("payslipTable")
            || !payslip->findChild<QPushButton*>("payslipImport")
            || !payslip->findChild<QPushButton*>("payslipPreview")
            || !payslip->findChild<QPushButton*>("payslipExport")
            || !payslip->findChild<QPushButton*>("payslipSend")
            || payslip->findChild<QLabel*>("invoiceUnavailableDetail"))
        return Fail(QStringLiteral("工资条真实导入预览导出控件缺失或仍显示占位"));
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
    if (purchaseDetails->rowCount() != 5 || salesDetails->rowCount() != 1
            || purchaseDetails->item(0, 1)->text() != QStringLiteral("进项-1")
            || salesDetails->item(0, 1)->text() != QStringLiteral("销项-1"))
        return Fail(QStringLiteral("真实发票预览未进入双表"));
    if (purchaseDetails->item(4, 1)->text() != QStringLiteral("进项-5"))
        return Fail(QStringLiteral("进项完整滚动列表丢失记录"));
    invoice.SetValidationResult(invoiceRequestId, true, QStringLiteral("测试校验通过"));
    invoice.findChild<QPushButton*>("primaryButton")->click();
    if (invoiceGenerationId == 0) return Fail(QStringLiteral("有效票据文件未进入现有生成链路"));
    invoice.SetReportReady(invoiceGenerationId, QStringLiteral("C:/anonymous/no-output"));
    if (invoice.findChild<QPushButton*>("primaryButton")->text() != QStringLiteral("生成进销项分析报告")
            || invoice.findChild<QFrame*>("statusBanner")->property("state").toString() != QStringLiteral("error"))
        return Fail(QStringLiteral("无实际输出时错误显示报告已生成"));

    const QString retainedSales = invoiceSlots.at(1)->FilePath();
    const quint64 beforeClearRequest = invoiceRequestId;
    invoice.findChild<QPushButton*>("invoiceClearPurchase")->click();
    if (!invoiceSlots.at(0)->FilePath().isEmpty() || invoiceSlots.at(1)->FilePath() != retainedSales
            || purchaseDetails->rowCount() != 0 || salesDetails->rowCount() != 0)
        return Fail(QStringLiteral("独立清空没有保留另一侧文件或失效旧预览"));
    invoice.SetInvoicePreview(beforeClearRequest, preview);
    if (purchaseDetails->rowCount() != 0)
        return Fail(QStringLiteral("清空后迟到预览污染当前状态"));
    qInfo("PASS: financial lifecycle, invoice scrolling/independent clear, stale replies and missing outputs");
    return 0;
}
