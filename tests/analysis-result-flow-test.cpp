#include "analysisworkspace.h"
#include "analysisresultwidget.h"
#include "inlinepreviewwidget.h"
#include "readingview.h"
#include <QLineEdit>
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

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    QTemporaryDir temp;
    if (!temp.isValid()) return 1;
    app.setOrganizationName("CaishuiTests");
    app.setApplicationName("AnalysisResultFlow");
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, temp.path());
    const QString config = temp.path() + "/legacy-ppt.ini";
    QSettings settings(config, QSettings::IniFormat);
    settings.setValue("themes/financial", "color");
    settings.setValue("themes/tax", "green");
    settings.sync();
    qputenv("SYY_LEGACY_PPT_CONFIG", config.toLocal8Bit());
    QList<FileRequirement> files;
    files << FileRequirement("financial-statements", QStringLiteral("财务报表文件"), QString(), QStringList() << "xlsx");
    QScrollArea window;
    window.setWidgetResizable(true);
    AnalysisWorkspace workspace(AnalysisModuleDefinition("financial-statements", QStringLiteral("财务报表分析"), QString(), files));
    window.setWidget(&workspace);
    QObject::connect(&workspace, &AnalysisWorkspace::ValidationRequested, &workspace,
            [&](const QString&, quint64 id, const QStringList&, const AnalysisParameters&) {
        workspace.SetValidationResult(id, true, QStringLiteral("校验通过"));
    });
    quint64 reviewId = 0, exportId = 0;
    int reviews = 0, exports = 0, packages = 0;
    AnalysisExportRequest snapshot;
    QObject::connect(&workspace, &AnalysisWorkspace::ReviewRequested, &workspace,
            [&](const QString&, quint64 id, const QStringList&, const AnalysisParameters&) { reviewId = id; ++reviews; });
    QObject::connect(&workspace, &AnalysisWorkspace::GenerationRequested, &workspace,
            [&](const QString&, quint64, const QStringList&, const AnalysisParameters&) { ++packages; });
    QObject::connect(&workspace, &AnalysisWorkspace::ExportRequested, &workspace,
            [&](const QString&, quint64 id, const AnalysisExportRequest& request) { exportId = id; snapshot = request; ++exports; });
    UrlCapture urls;
    QDesktopServices::setUrlHandler("file", &urls, "Capture");
    const auto fail = [](const char* message) { qCritical("FAIL: %s", message); return 1; };
    workspace.SetPreviewReadyState(QStringList() << "synthetic.xlsx");
    QPushButton* analyze = workspace.findChild<QPushButton*>("primaryButton");
    QPushButton* details = workspace.findChild<QPushButton*>("financialDetailsButton");
    QPushButton* generate = workspace.findChild<QPushButton*>("exportReportButton");
    QStackedWidget* pages = workspace.findChild<QStackedWidget*>("analysisPages");
    AnalysisResultWidget* result = workspace.findChild<AnalysisResultWidget*>();
    InlinePreviewWidget* preview = workspace.findChild<InlinePreviewWidget*>();
    if (!preview || !preview->isHidden()) return fail("preview must start hidden");
    if (!details || details->isEnabled()) return fail("financial details must start unavailable");
    const QList<QLabel*> overviewValues = workspace.findChild<QFrame*>("financialOverview")
        ->findChildren<QLabel*>("financialOverviewValue");
    if (overviewValues.size() != 8 || overviewValues.at(0)->text() != QStringLiteral("—"))
        return fail("financial overview must show eight empty source slots");
    QComboBox* type = workspace.findChild<QComboBox*>("reportTypeSelect");
    QComboBox* format = workspace.findChild<QComboBox*>("reportFormatSelect");
    analyze->click(); analyze->click();
    if (reviews != 1 || packages || exports || !urls.opened.isEmpty()) return fail("first click must only analyze once");
    AnalysisSummary summary;
    summary.analysisId = "snapshot-one";
    summary.company = QStringLiteral("示例企业 <合成数据> & 测试");
    summary.period = QStringLiteral("2026年二季度");
    summary.context = QStringLiteral("制造业 / 一般纳税人 / 小微企业 / 城区");
    summary.financialAdvantages << QStringLiteral("营业收入增长，经营保持盈利");
    summary.financialRisks << QStringLiteral("应收账款回收需持续关注");
    summary.financialActions << QStringLiteral("跟踪账龄及收款进度");
    summary.financialConclusion = QStringLiteral("此处为流程验证使用的合成简报。");
    summary.taxScore = 96;
    summary.taxTitle = QStringLiteral("税务健康状况良好");
    summary.taxConclusion = QStringLiteral("以上为合成数据，用于检查结果页与导出流程。");
    summary.taxAdvantages << QStringLiteral("资产类");
    summary.taxRisks << QStringLiteral("税负率指标");
    summary.dashboardAmountUnit = QStringLiteral("万元");
    summary.dashboardValues.append({QStringLiteral("收入金额"), 9.0, false});
    summary.dashboardValues.append({QStringLiteral("毛利率"), 0.4444, true});
    workspace.SetAnalysisReady(reviewId + 1, summary);
    if (pages->currentWidget() == result) return fail("stale analysis switched page");
    if (overviewValues.at(0)->text() != QStringLiteral("—")) return fail("stale analysis changed overview");
    workspace.SetAnalysisReady(reviewId, summary);
    if (!details->isEnabled() || overviewValues.at(0)->text() != QStringLiteral("9.00万元")
            || overviewValues.at(6)->text() != QStringLiteral("44.44%")
            || overviewValues.at(1)->text() != QStringLiteral("—"))
        return fail("real analysis values not placed in the main financial overview");
    window.resize(1058, 788);
    window.show();
    QApplication::processEvents();
    if (window.verticalScrollBar()->maximum() != 0 || window.horizontalScrollBar()->maximum() != 0)
    {
        qCritical("financial scroll: vertical=%d horizontal=%d size=%dx%d",
                  window.verticalScrollBar()->maximum(), window.horizontalScrollBar()->maximum(),
                  window.viewport()->width(), window.viewport()->height());
        return fail("1248x828 financial work area requires scrolling");
    }
    const QList<QLabel*> dashboardValues = result->findChildren<QLabel*>("analysisDashboardValue");
    if (dashboardValues.size() != 2 || dashboardValues.at(0)->text() != QStringLiteral("9.00万元")
            || dashboardValues.at(1)->text() != QStringLiteral("44.44%"))
        return fail("dashboard values did not preserve source units or ratios");
    if (pages->currentWidget() == result || exports != 1 || generate->isEnabled()
            || snapshot.analysisId != summary.analysisId || snapshot.reportType != "financial" || snapshot.format != "html")
        return fail("analysis must request inline financial HTML without leaving the workspace");
    const QString previewPath = temp.path() + QStringLiteral("/中文 预览.html");
    QFile previewFile(previewPath);
    if (!previewFile.open(QIODevice::WriteOnly)) return fail("preview fixture creation");
    previewFile.write("<html><body><h1>Preview</h1><table><tr><td>123.45</td></tr></table><canvas></canvas></body></html>");
    previewFile.close();
    workspace.SetExportReady(exportId + 1, previewPath);
    if (!preview->isHidden()) return fail("stale preview was displayed");
    workspace.SetExportReady(exportId, previewPath);
    if (!preview->isHidden() || !details->isEnabled() || !urls.opened.isEmpty()
            || pages->currentWidget() == result || !analyze->isEnabled())
        return fail("generated report must keep the main dashboard visible");
    details->click();
    if (pages->currentWidget() != result || !generate->isEnabled()) return fail("details action failed");
    result->findChild<QPushButton*>("openGeneratedReportButton")->click();
    if (urls.opened.size() != 1 || urls.opened.last().toLocalFile() != previewPath)
        return fail("report browser action must open its own HTML");
    if (!workspace.findChild<QLabel*>("summaryCompany")->text().contains("<")) return fail("company plain text lost");
    // Reading controls must not request new analysis or alter the export snapshot.
    window.resize(1040, 820);
    window.show();
    QApplication::processEvents();
    ReadingView* reader = result->findChild<ReadingView*>();
    QTextBrowser* body = result->findChild<QTextBrowser*>("analysisSummaryBrowser");
    const QString plain = body->toPlainText();
    reader->SetZoomPercent(200);
    reader->findChild<QToolButton*>("readingFind")->click();
    reader->findChild<QLineEdit*>("readingQuery")->setText(QStringLiteral("税务"));
    body->verticalScrollBar()->setValue(body->verticalScrollBar()->maximum() / 2);
    const int readingPosition = body->verticalScrollBar()->value();
    result->findChild<QPushButton*>("secondaryButton")->click();
    details->click();
    QApplication::processEvents();
    if (reviews != 1 || pages->currentWidget() != result || body->toPlainText() != plain
            || body->verticalScrollBar()->value() != readingPosition)
    {
        qInfo("return reviews=%d page=%d same=%d scroll=%d/%d expected=%d size=%dx%d", reviews, pages->currentIndex(), body->toPlainText() == plain, body->verticalScrollBar()->value(), body->verticalScrollBar()->maximum(), readingPosition, body->width(), body->height());
        return fail("reading operations or return invalidated the completed analysis");
    }
    const quint64 stableReview = reviewId;
    workspace.findChild<QComboBox*>("financialHtmlThemeCombo")->setCurrentIndex(0);
    if (reviews != 1 || !workspace.SelectedParameters().IsComplete() || pages->currentWidget() != result)
        return fail("appearance change invalidated analysis");
    for (int report = 0; report < 2; ++report)
        for (int fileFormat = 0; fileFormat < 2; ++fileFormat)
        {
            type->setCurrentIndex(report); format->setCurrentIndex(fileFormat);
            const int before = exports;
            generate->click(); generate->click();
            if (exports != before + 1 || snapshot.analysisId != summary.analysisId
                    || snapshot.reportType != (report ? "tax" : "financial")
                    || snapshot.format != (fileFormat ? "pptx" : "html")
                    || generate->isEnabled() || type->isEnabled() || format->isEnabled())
                return fail("export request or busy lock invalid");
            const QString path = temp.path() + QStringLiteral("/中文 报告.") + snapshot.format;
            QFile output(path);
            if (!output.open(QIODevice::WriteOnly)) return fail("fixture creation");
            output.write("test"); output.close();
            const int openedBefore = urls.opened.size();
            workspace.SetExportReady(exportId + 1, path);
            if (urls.opened.size() != openedBefore) return fail("stale export opened a file");
            workspace.SetExportReady(exportId, path);
            if (urls.opened.size() != openedBefore + 1 || urls.opened.last().toLocalFile() != path
                    || !generate->isEnabled() || pages->currentWidget() != result)
                return fail("chosen file not opened automatically");
            if (!fileFormat && preview->ReportPath() != path) return fail("new HTML export did not refresh preview");
            if (fileFormat && preview->ReportPath().endsWith("pptx")) return fail("PPTX replaced the HTML preview");
        }
    generate->click();
    workspace.SetModuleError(exportId, QStringLiteral("测试失败，请重试"));
    if (!generate->isEnabled() || pages->currentWidget() != result || reviewId != stableReview)
        return fail("export failure lost analysis or prevented retry");
    generate->click();
    const int beforeMissing = urls.opened.size();
    workspace.SetExportReady(exportId, temp.path() + "/missing.pptx");
    if (urls.opened.size() != beforeMissing || !generate->isEnabled()) return fail("missing export opened or locked UI");
    generate->click();
    const quint64 staleExport = exportId;
    workspace.findChild<FileSlotWidget*>()->SetFilePath("second-company.xlsx");
    workspace.SetExportReady(staleExport, temp.path() + QStringLiteral("/中文 报告.pptx"));
    if (urls.opened.size() != beforeMissing || pages->currentWidget() == result || workspace.SelectedParameters().IsComplete())
        return fail("new input retained prior company or opened stale output");
    if (!preview->isHidden() || !preview->ReportPath().isEmpty() || details->isEnabled()
            || overviewValues.at(0)->text() != QStringLiteral("—"))
        return fail("new company retained old analysis values or preview");

    workspace.SetPreviewReadyState(QStringList() << "third-company.xlsx");
    analyze->click();
    summary.analysisId = "snapshot-three";
    workspace.SetAnalysisReady(reviewId, summary);
    workspace.SetModuleError(exportId, QStringLiteral("合成预览失败"));
    if (!analyze->isEnabled() || !preview->isHidden() || pages->currentWidget() == result)
        return fail("inline export failure must stay in workspace and allow retry");
    const int beforeRetry = exports;
    analyze->click();
    if (exports != beforeRetry + 1 || snapshot.analysisId != summary.analysisId)
        return fail("inline retry must reuse the completed analysis");
    const quint64 invalidatedPreview = exportId;
    QComboBox* industry = workspace.findChild<QComboBox*>("analysisIndustrySelect");
    industry->setCurrentIndex(industry->findData("modern-services"));
    if (!workspace.SelectedParameters().IsComplete() || !preview->isHidden())
        return fail("same-file parameter edit lost unrelated choices or retained stale preview");
    workspace.SetExportReady(invalidatedPreview, previewPath);
    if (!preview->isHidden()) return fail("late preview survived a parameter change");
    QDesktopServices::unsetUrlHandler("file");
    qInfo("PASS: main real-data overview; explicit report/browser; four selected exports; immutable snapshot; stale/busy/retry/parameter-edit/next-company safeguards");
    return 0;
}

#include "analysis-result-flow-test.moc"
