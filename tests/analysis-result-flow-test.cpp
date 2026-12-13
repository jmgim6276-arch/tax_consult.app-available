#include "analysisworkspace.h"
#include "analysisresultwidget.h"
#include "inlinepreviewwidget.h"
#include "readingview.h"
#include <QLineEdit>
#include <cstdio>
#include <QScrollBar>
#include <QScrollArea>
#include <QToolButton>
#include "fileslotwidget.h"
#include <QApplication>
#include <QComboBox>
#include <QDesktopServices>
#include <QFile>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QSettings>
#include <QStackedWidget>
#include <QTemporaryDir>
#include <QTextBrowser>
#include <QUrl>

class UrlCapture : public QObject
{
    Q_OBJECT
public:
    QList<QUrl> opened;
public slots:
    void Capture(const QUrl& url) { opened.append(url); }
};

#include <QCheckBox>
#include <QRadioButton>
#include <QTest>

int main(int argc, char** argv)
{
    QApplication application(argc, argv);
    QTemporaryDir temporary;
    application.setOrganizationName("CaishuiTests");
    application.setApplicationName("FinancialReviewFlow");
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, temporary.path());
    QList<FileRequirement> requirements;
    requirements << FileRequirement("financial-statements", QStringLiteral("财务报表"), QString(), {"xlsx"});
    QScrollArea window;
    window.setWidgetResizable(true);
    AnalysisWorkspace workspace(AnalysisModuleDefinition("financial-statements", QStringLiteral("财税体检"), QString(), requirements));
    window.setWidget(&workspace);
    window.resize(1058, 788);
    window.show();
    quint64 validationId = 0;
    quint64 reviewId = 0;
    quint64 exportId = 0;
    int validations = 0;
    int reviews = 0;
    int exports = 0;
    AnalysisExportRequest snapshot;
    AnalysisParameters context;
    QObject::connect(&workspace, &AnalysisWorkspace::ValidationRequested, &workspace,
        [&](const QString&, quint64 request, const QStringList&, const AnalysisParameters&) {
            validationId = request;
            ++validations;
        });
    QObject::connect(&workspace, &AnalysisWorkspace::ReviewRequested, &workspace,
        [&](const QString&, quint64 request, const QStringList&, const AnalysisParameters& parameters) {
            reviewId = request;
            context = parameters;
            ++reviews;
        });
    QObject::connect(&workspace, &AnalysisWorkspace::ExportRequested, &workspace,
        [&](const QString&, quint64 request, const AnalysisExportRequest& exportRequest) {
            exportId = request;
            snapshot = exportRequest;
            ++exports;
        });
    UrlCapture urls;
    QDesktopServices::setUrlHandler("file", &urls, "Capture");
    const auto fail = [](const char* message) { std::fprintf(stderr, "FAIL: %s\n", message); return 1; };
    QPushButton* analyze = workspace.findChild<QPushButton*>("primaryButton");
    QStackedWidget* pages = workspace.findChild<QStackedWidget*>("analysisPages");
    AnalysisResultWidget* result = workspace.findChild<AnalysisResultWidget*>();
    if (!analyze || !result || analyze->isEnabled()
            || workspace.findChild<QPushButton*>("financialDetailsButton"))
        return fail("empty state or single navigation action invalid");
    workspace.findChild<FileSlotWidget*>()->SetFilePath("anonymous.xlsx");
    FinancialPreviewData preview;
    preview.company = QStringLiteral("匿名财税验收有限公司");
    preview.period = QStringLiteral("2026年一季度");
    preview.amountUnit = QStringLiteral("万元");
    preview.values = {{QStringLiteral("收入金额"), 9.0, false},
        {QStringLiteral("成本金额"), 5.0, false}, {QStringLiteral("税金金额"), 0.18, false},
        {QStringLiteral("费用金额（期间费用）"), 1.98, false},
        {QStringLiteral("利润金额（利润总额）"), -1.84, false},
        {QStringLiteral("营业利润率"), -0.2, true}, {QStringLiteral("毛利率"), 0.4444, true},
        {QStringLiteral("净利率"), -0.2044, true}};
    workspace.SetFinancialPreview(validationId, preview);
    workspace.SetValidationResult(validationId, true, QStringLiteral("valid"));
    QTest::qWait(1500);
    QWidget* amountCard = workspace.findChildren<QWidget*>("financialOverviewCard").at(0);
    if (amountCard->findChild<QLabel*>("financialOverviewValue")->text() != QStringLiteral("9.00")
            || amountCard->property("targetValue").toDouble() != 9.0)
        return fail("automatic import value did not settle to the parsed amount");
    const int stableValidations = validations;
    QComboBox* industry = workspace.findChild<QComboBox*>("analysisIndustrySelect");
    industry->setCurrentIndex(industry->findData("manufacturing"));
    if (validations != stableValidations || amountCard->property("targetValue").toDouble() != 9.0)
        return fail("parameter change reparsed or cleared displayed data");
    analyze->click();
    analyze->click();
    if (reviews != 1 || context.industry != QStringLiteral("manufacturing") || exports != 0)
        return fail("analysis did not freeze parameters or generated an unsolicited export");
    AnalysisSummary summary;
    summary.analysisId = "financial-snapshot";
    summary.company = preview.company;
    summary.period = preview.period;
    summary.financialRisks = QStringList() << QStringLiteral("获利效率偏低");
    summary.financialRiskDetails = QStringList() << QStringLiteral("营业利润为负，需要结合原始凭证核对。");
    summary.financialActions = QStringList() << QStringLiteral("核对成本与费用");
    summary.financialActionDetails = QStringList() << QStringLiteral("核对期间费用构成，不改变已导入金额。");
    summary.taxTitle = QStringLiteral("需核验的涉税指标");
    summary.taxConclusion = QStringLiteral("本结果为风险提示，不等同于违法结论。");
    summary.taxRisks = QStringList() << QStringLiteral("税负率指标");
    summary.taxRiskDetails = QStringList() << QStringLiteral("完整税务说明必须进入连续正文。");
    summary.financialConclusion = QStringLiteral("匿名结论\n").repeated(40);
    summary.dashboardAmountUnit = preview.amountUnit;
    summary.dashboardValues = preview.values;
    workspace.SetAnalysisReady(reviewId, summary);
    if (pages->currentWidget() != result || exports != 0)
        return fail("analysis did not navigate directly, or exported without explicit choice");
    QTextBrowser* body = result->findChild<QTextBrowser*>("analysisSummaryBrowser");
    const QString plain = body->toPlainText();
    if (!plain.contains(QStringLiteral("完整税务说明")) || !plain.contains(QStringLiteral("营业利润为负"))
            || !plain.contains(QStringLiteral("核对期间费用构成"))
            || !result->findChildren<QLabel*>("analysisDashboardValue").isEmpty())
        return fail("full source descriptions missing or duplicate dashboard remains");
    QCheckBox* hidden = result->findChild<QCheckBox*>("resultHideCompany");
    if (!hidden->isChecked() || result->findChild<QLabel*>("summaryCompany")->text().contains(preview.company))
        return fail("default company masking missing");
    hidden->setChecked(false);
    if (!result->findChild<QLabel*>("summaryCompany")->text().contains(preview.company)
            || workspace.findChild<QCheckBox*>("financialHideCompany")->isChecked())
        return fail("company visibility did not synchronize across pages");
    hidden->setChecked(true);
    QComboBox* format = result->findChild<QComboBox*>("reportFormatSelect");
    for (int mode = 0; mode < 2; ++mode)
    {
        format->setCurrentIndex(mode);
        const QList<QToolButton*> themes = result->findChildren<QToolButton*>("reportThemeTile");
        if (themes.size() != 6) return fail("six visual themes missing");
        for (QToolButton* tile : themes)
            if (tile->icon().isNull()) return fail("genuine theme preview asset missing");
        themes.last()->click();
        if (mode == 1 && workspace.SelectedParameters().reportAppearance.pptTheme != QStringLiteral("color"))
            return fail("mixed five-style PPT not selectable");
        for (int report = 0; report < 2; ++report)
        {
            QPushButton* generate = result->findChild<QPushButton*>(report ? "exportTaxReportButton" : "exportReportButton");
            const int before = exports;
            generate->click();
            generate->click();
            if (exports != before + 1 || snapshot.analysisId != summary.analysisId
                    || snapshot.reportType != (report ? "tax" : "financial")
                    || snapshot.format != (mode ? "pptx" : "html")
                    || !snapshot.hideCompanyName || generate->isEnabled() || hidden->isEnabled())
                return fail("selected export, masking snapshot or busy lock invalid");
            const QString path = temporary.path() + QStringLiteral("/anonymous-report.") + snapshot.format;
            QFile output(path);
            if (!output.open(QIODevice::WriteOnly)) return fail("output fixture unavailable");
            output.write("<html><body>Anonymous UI contract fixture</body></html>");
            output.close();
            const int opened = urls.opened.size();
            workspace.SetExportReady(exportId + 1, path);
            if (urls.opened.size() != opened) return fail("stale export opened");
            workspace.SetExportReady(exportId, path);
            if (result->findChild<QPushButton*>("openGeneratedReportButton"))
                return fail("unexpected second open button after automatic opening");
            if (urls.opened.size() != opened + 1 || !generate->isEnabled() || pages->currentWidget() != result)
                return fail("actual selected path not opened or state not restored");
        }
    }
    ReadingView* reader = result->findChild<ReadingView*>();
    reader->SetZoomPercent(140);
    QTest::qWait(30);
    body->verticalScrollBar()->setValue(body->verticalScrollBar()->maximum() / 2);
    const int position = body->verticalScrollBar()->value();
    result->findChild<QPushButton*>("financialReportBack")->click();
    analyze->click();
    QTest::qWait(30);
    if (reviews != 1 || pages->currentWidget() != result || body->verticalScrollBar()->value() != position)
        return fail("back navigation did not preserve analysis and reading position");
    result->findChild<QPushButton*>("exportReportButton")->click();
    workspace.SetModuleError(exportId, QStringLiteral("cannot write"));
    if (!result->findChild<QPushButton*>("exportReportButton")->isEnabled() || pages->currentWidget() != result)
        return fail("failed export prevented retry or lost result");
    result->findChild<QPushButton*>("exportReportButton")->click();
    const quint64 staleExport = exportId;
    workspace.findChild<FileSlotWidget*>()->SetFilePath("next-company.xlsx");
    workspace.SetExportReady(staleExport, temporary.path() + "/anonymous-report.pptx");
    workspace.SetAnalysisReady(reviewId, summary);
    if (pages->currentWidget() == result || analyze->isEnabled()
            || amountCard->property("hasValue").toBool()
            || workspace.SelectedParameters().industry != QStringLiteral("software-internet"))
        return fail("changed input retained previous result or context");
    workspace.SetValidationResult(validationId, false, QStringLiteral("report period conflict"));
    if (analyze->isEnabled()) return fail("invalid import enabled analysis");
    if (!AnalysisDisplayCompany(QStringLiteral("AB"), true).contains('*')
            || AnalysisDisplayCompany(preview.company, false) != preview.company)
        return fail("short company masking or unmasked original invalid");
    QDesktopServices::unsetUrlHandler("file");
    window.takeWidget();
    std::fprintf(stderr, "PASS: automatic import, stable data, direct navigation, full findings, 12 preview assets, four exports, mask, stale/busy/retry/back safeguards\n");
    return 0;
}

#include "analysis-result-flow-test.moc"
