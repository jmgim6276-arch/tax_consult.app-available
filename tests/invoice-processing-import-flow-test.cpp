#include "analysisworkspace.h"
#include "invoiceprocessingpanel.h"
#include "legacybusinessanalysisadapter.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QScrollArea>
#include <QScrollBar>
#include <QDebug>
int main(int argc, char** argv) {
    QApplication app(argc, argv);
    app.setStyle("Fusion"); app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
    QFile style("app/styles.qss"); if(style.open(QIODevice::ReadOnly)) app.setStyleSheet(QString::fromUtf8(style.readAll()));
    if(app.arguments().size() != 3) return 2;
    qputenv("SYY_EXCEL_PARSER_PATH", app.arguments().at(2).toLocal8Bit());
    const QDir fixtures(app.arguments().at(1));
    AnalysisWorkspace workspace(AnalysisModuleDefinition("purchase-sales-invoices", QStringLiteral("票据处理"), QString(),
        {FileRequirement("purchase", QStringLiteral("进项"), QString(), {"xls", "xlsx"}),
         FileRequirement("sales", QStringLiteral("销项"), QString(), {"xls", "xlsx"})}));
    LegacyBusinessAnalysisAdapter adapter;
    workspace.SetAuthorization(nullptr);
    int validations=0, failures=0;
    QObject::connect(&workspace, &AnalysisWorkspace::ValidationRequested, [&](const QString& module, quint64 id, const QStringList& paths, const AnalysisParameters& parameters) {
        ++validations;
        const auto result=adapter.Validate(module,paths,parameters);
        workspace.SetInvoicePreview(id,result.invoicePreview);
        workspace.SetValidationResult(id,result.passed,result.message);
    });
    QObject::connect(&workspace, &AnalysisWorkspace::InvoiceImportRequested, [&](quint64 id, quint64 revision, const QStringList& paths) {
        const auto result=adapter.PreviewInvoices(paths);
        workspace.SetInvoiceImportResult(id,revision,result.passed,result.message,result.invoicePreview);
    });
    auto* panel=workspace.findChild<InvoiceProcessingAnalysisPanel*>("invoiceProcessingAnalysisPanel");
    const auto check=[&](bool passed,const char* message){if(passed) qInfo("PASS: %s",message); else {qCritical("FAIL: %s",message);++failures;}};
    // Same callback used after the real QFileDialog returns the selected path.
    panel->selectFile(1,fixtures.filePath("sales.xlsx"));
    app.processEvents();
    check(panel->tables[1]->rowCount()==1,"one selected sales XLSX immediately populates its table without report parameters");
    panel->selectFile(0,fixtures.filePath("purchase.xlsx"));
    app.processEvents();
    check(panel->tables[0]->rowCount()==1 && panel->tables[1]->rowCount()==1,"both selected XLSX files show real rows before report settings");
    QScrollArea frame; frame.setWidgetResizable(true); frame.setWidget(&workspace);
    frame.resize(1048,758); frame.show();app.processEvents();
    check(frame.verticalScrollBar()->maximum()==0,"invoice page fits viewport without whole-page vertical scrolling");
    check(frame.horizontalScrollBar()->maximum()==0,"invoice page fits viewport without whole-page horizontal scrolling");
    frame.takeWidget();
    qInfo("RESULT: validations=%d failures=%d",validations,failures);
    return failures ? 1:0;
}
