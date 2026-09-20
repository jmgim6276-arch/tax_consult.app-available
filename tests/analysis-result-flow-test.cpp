#include "analysisworkspace.h"
#include "analysisresultwidget.h"
#include "readingview.h"
#include "analysisdetailcomposer.h"
#include <QLineEdit>
#include <QScrollBar>
#include <QScrollArea>
#include <QToolButton>
#include "fileslotwidget.h"
#include <QApplication>
#include <QComboBox>
#include <QDesktopServices>
#include <QFile>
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
    QScrollArea surface;
    surface.setWidgetResizable(true);
    AnalysisWorkspace workspace(AnalysisModuleDefinition("financial-statements", QStringLiteral("财务报表分析"), QString(), files));
    surface.setWidget(&workspace);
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
    QPushButton* generate = workspace.findChild<QPushButton*>("exportReportButton");
    QStackedWidget* pages = workspace.findChild<QStackedWidget*>("analysisPages");
    AnalysisResultWidget* result = workspace.findChild<AnalysisResultWidget*>();
    QComboBox* type = workspace.findChild<QComboBox*>("reportTypeSelect");
    QComboBox* format = workspace.findChild<QComboBox*>("reportFormatSelect");
    analyze->click(); analyze->click();
    if (reviews != 1 || packages || exports || !urls.opened.isEmpty()) return fail("first click must only analyze once");
    AnalysisSummary summary;
    summary.analysisId = "snapshot-one";
    FinancialStatementValues balance;
    balance.statement=QStringLiteral("资产负债表"); balance.period=QStringLiteral("2025年度");
    balance.unit=QStringLiteral("元"); balance.unitState=FinancialUnitState::Known;
    balance.currentColumn=QStringLiteral("期末余额"); balance.comparisonColumn=QStringLiteral("年初余额");
    FinancialValueRow cash;
    cash.label=cash.key=QStringLiteral("货币资金"); cash.originalItem=cash.label;
    cash.current.state=cash.comparison.state=FinancialValueState::Present;
    cash.current.value=123.45; cash.comparison.value=100;
    cash.current.location="C5"; cash.comparison.location="D5";
    balance.rows.append(cash);
    summary.balanceDetails=AnalysisDetailComposer::Balance(balance);
    FinancialStatementValues income=balance;
    income.statement=QStringLiteral("利润表"); income.currentColumn=QStringLiteral("本期金额");
    income.comparisonColumn=QStringLiteral("上年同期金额");
    income.rows[0].key="dyysr"; income.rows[0].label=QStringLiteral("营业收入");
    income.rows[0].originalItem=income.rows[0].label;
    summary.incomeDetails=AnalysisDetailComposer::Income(income,false);
    summary.analyzedAt = QDateTime(QDate(2026, 9, 20), QTime(10, 30));
    AnalysisDisplayMetric metric;
    metric.label = QStringLiteral("营业收入"); metric.value = "123.45";
    metric.unit = QStringLiteral("万元"); metric.basis = QStringLiteral("本期金额");
    metric.source = QStringLiteral("利润表 <合成>");
    summary.metrics << metric;
    metric.label = QStringLiteral("财务费用"); metric.value.clear();
    metric.unavailableReason = QStringLiteral("源模型未区分真实零值与缺项");
    summary.metrics << metric;
    summary.company = QStringLiteral("示例企业 <合成数据> & 测试");
    summary.period = QStringLiteral("2026年二季度");
    summary.context = QStringLiteral("制造业 / 一般纳税人 / 小微企业 / 城区");
    summary.financialAdvantages << QStringLiteral("营业收入增长，经营保持盈利");
    summary.financialRisks << QStringLiteral("应收账款回收需持续关注");
    summary.financialActions << QStringLiteral("跟踪账龄及收款进度");
    summary.financialConclusion = QStringLiteral("此处为流程验证使用的合成简报。");
    AnalysisFinding basis;
    basis.id="basis-flow"; basis.ruleId="synthetic-flow"; basis.kind="advantage";
    basis.title=summary.financialAdvantages.first(); basis.explanation=QStringLiteral("合成依据原文，不可因导航而变化。");
    basis.approvalStatus=QStringLiteral("待核准");
    basis.evidence={{"fin.is.dyysr",QStringLiteral("营业收入"),QStringLiteral("123.45 万元")}};
    summary.financialFindings.append(basis);
    summary.taxScore = 96;
    summary.taxTitle = QStringLiteral("税务健康状况良好");
    summary.taxConclusion = QStringLiteral("以上为合成数据，用于检查结果页与导出流程。");
    summary.taxAdvantages << QStringLiteral("资产类");
    summary.taxRisks << QStringLiteral("税负率指标");
    workspace.SetAnalysisReady(reviewId + 1, summary);
    if (pages->currentWidget() == result) return fail("stale analysis switched page");
    workspace.SetAnalysisReady(reviewId, summary);
    if (pages->currentWidget() != result || !generate->isEnabled()) return fail("analysis did not open result page");
    if (!workspace.findChild<QLabel*>("summaryCompany")->text().contains("<")) return fail("company plain text lost");
    // Reading controls must not request new analysis or alter the export snapshot.
    surface.resize(1040, 820);
    surface.show();
    QApplication::processEvents();
    ReadingView* reader = result->findChild<ReadingView*>();
    QTextBrowser* body = result->findChild<QTextBrowser*>("analysisSummaryBrowser");
    const QString plain = body->toPlainText();
    const quint64 beforeNavigation=reviewId;
    body->anchorClicked(QUrl("#basis-flow"));
    body->anchorClicked(QUrl("#fin.is.dyysr"));
    reader->findChild<QToolButton*>("readingBack")->click();
    reader->findChild<QToolButton*>("readingBack")->click();
    if (reviewId!=beforeNavigation || body->toPlainText()!=plain) return fail("basis navigation changed analysis or content");
    reader->SetZoomPercent(200);
    reader->findChild<QToolButton*>("readingFind")->click();
    reader->findChild<QLineEdit*>("readingQuery")->setText(QStringLiteral("税务"));
    body->verticalScrollBar()->setValue(body->verticalScrollBar()->maximum());
    const int readingPosition = body->verticalScrollBar()->value();
    result->findChild<QPushButton*>("secondaryButton")->click();
    analyze->click();
    if (reviews != 1 || pages->currentWidget() != result || body->toPlainText() != plain
            || body->verticalScrollBar()->value() != readingPosition) {
        qInfo("return evidence reviews=%d samePage=%d sameText=%d scroll=%d/%d size=%dx%d", reviews,
              pages->currentWidget() == result, body->toPlainText() == plain,
              body->verticalScrollBar()->value(), readingPosition, workspace.width(), workspace.height());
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
    QLabel* recent = workspace.findChild<QLabel*>("recentAnalysisMetadata");
    QPushButton* openRecent = workspace.findChild<QPushButton*>("openRecentAnalysisButton");
    if (!recent || !openRecent || !recent->text().contains(summary.company)
            || !recent->text().contains("2026-09-20 10:30:00"))
        return fail("editing new files lost recent-success metadata");
    openRecent->click();
    workspace.findChild<QComboBox*>("financialHtmlThemeCombo")->setCurrentIndex(1);
    if (pages->currentWidget() != result || body->toPlainText() != plain
            || !body->toPlainText().contains(QStringLiteral("123.45 万元"))
            || !body->toPlainText().contains(QStringLiteral("利润表 <合成>"))
            || !body->toPlainText().contains(metric.unavailableReason))
        return fail("recent result content, units, source or missing reason lost");
    generate->click();
    if (snapshot.analysisId != "snapshot-one") return fail("new draft polluted recent export snapshot");
    workspace.SetModuleError(exportId, "synthetic failure");
    QPushButton* folder = workspace.findChild<QPushButton*>("openReportFolderButton");
    folder->click();
    if (urls.opened.last().toLocalFile() != temp.path()) return fail("report folder action lost last successful artifact");
    generate->click();
    const quint64 cancelledExport = exportId;
    const int openedBeforeCancel = urls.opened.size();
    result->findChild<QPushButton*>("cancelReportExportButton")->click();
    workspace.SetExportReady(cancelledExport, temp.path() + QStringLiteral("/中文 报告.pptx"));
    if (urls.opened.size() != openedBeforeCancel || !generate->isEnabled())
        return fail("cancelled export opened a file or prevented retry");
    result->findChild<QPushButton*>("secondaryButton")->click();
    workspace.SetPreviewReadyState(QStringList() << "second-company.xlsx");
    analyze->click();
    const quint64 failedReview = reviewId;
    workspace.SetModuleError(failedReview, "synthetic analysis failure");
    if (!recent->text().contains(summary.company) || !openRecent->isEnabled())
        return fail("failed analysis replaced the last success");
    analyze->click();
    const quint64 cancelledReview = reviewId;
    workspace.findChild<QPushButton*>("cancelAnalysisButton")->click();
    AnalysisSummary next = summary; next.analysisId = "snapshot-two"; next.company = "replacement";
    workspace.SetAnalysisReady(cancelledReview, next);
    if (!recent->text().contains(summary.company)) return fail("cancelled callback replaced success");
    analyze->click();
    workspace.SetAnalysisReady(reviewId, next);
    if (!recent->text().contains("replacement") || recent->text().contains(summary.company))
        return fail("successful replacement did not update overview");
    workspace.ClearSession();
    workspace.SetAnalysisReady(reviewId, summary);
    workspace.SetExportReady(exportId, temp.path() + QStringLiteral("/中文 报告.pptx"));
    if (recent->text().contains("replacement") || recent->text().contains(summary.company)
            || body->toPlainText().contains("123.45") || !workspace.SelectedFiles().isEmpty()
            || workspace.SelectedParameters().IsComplete() || !openRecent->isHidden()
            || pages->currentWidget() == result)
        return fail("session reset leaked old data or accepted a queued callback");
    if (!QFile::exists(temp.path() + QStringLiteral("/中文 报告.pptx")))
        return fail("session reset deleted an exported file");
    QDesktopServices::unsetUrlHandler("file");
    qInfo("PASS: two-stage analysis; four selected exports; immutable snapshot; auto-open Unicode file URLs; stale/busy/error/next-company safeguards");
    return 0;
}

#include "analysis-result-flow-test.moc"
