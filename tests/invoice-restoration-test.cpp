#include "legacybusinessanalysisadapter.h"
#include "invoiceimportcontroller.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QDebug>
int main(int argc, char** argv) {
    QApplication app(argc, argv);
    const QDir fixtures(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_FIXTURES")));
    const bool local=!qgetenv("INVOICE_LOCAL_PURCHASE").isEmpty();
    const QStringList files=local ? QStringList{QString::fromLocal8Bit(qgetenv("INVOICE_LOCAL_PURCHASE")),QString::fromLocal8Bit(qgetenv("INVOICE_LOCAL_SALES"))}
        : QStringList{fixtures.filePath("purchase.xlsx"),fixtures.filePath("sales.xlsx")};
    LegacyBusinessAnalysisAdapter adapter;
    AnalysisParameters parameters;parameters.industry=local?"software-internet":"manufacturing";
    int failed=0;
    const auto expect=[&](bool ok,const char* label){qInfo("%s: %s",ok?"PASS":"FAIL",label);if(!ok)++failed;};
    expect(adapter.Validate("purchase-sales-invoices",files,parameters).passed,"invoice requires industry, not financial-only parameters");
    expect(adapter.Validate("purchase-sales-invoices",{"",files[1]},parameters).passed,"original sales-only report is supported");
    parameters.taxpayerType="general";parameters.enterpriseSize="small-micro";parameters.region="urban";
    const auto generated=adapter.Generate("purchase-sales-invoices",files,parameters);
    expect(generated.succeeded,"report output generated");
    QFile html(QDir(generated.reportPath).filePath(QStringLiteral("发票分析报告.html")));
    html.open(QIODevice::ReadOnly);const QString text=QString::fromUtf8(html.readAll());
    expect(text.contains(QStringLiteral("聚焦进销项匹配，筑牢企业财税根基")),"original invoice report template is used");
    expect(text.contains(QStringLiteral("整体分析")),"original overall analysis section is present");
    if(local){QFile marker(QString::fromLocal8Bit(qgetenv("INVOICE_LOCAL_MARKER")));if(marker.open(QIODevice::WriteOnly))marker.write(html.fileName().toUtf8());}
    if(!local){
        InvoiceImportController importer;InvoiceAnalysisResult result;QString error;
        expect(!importer.ImportAndAnalyze("","","",result,error),"both empty rejected");
        expect(!importer.ImportAndAnalyze(files[0],fixtures.filePath("corrupt.xlsx"),"",result,error)
               && result.purchaseRecords.isEmpty() && result.salesRecords.isEmpty(),"bad nonempty side clears partial result");
        expect(!importer.ImportAndAnalyze(files[0],fixtures.filePath("mismatch-sales.xlsx"),"",result,error)
               && result.purchaseRecords.isEmpty(),"company mismatch remains rejected and clears result");
        QVector<InvoiceRecord> raw;
        expect(importer.ImportFile(fixtures.filePath("raw-fields.xlsx"),raw,error)&&raw.size()==3,"original label fixture parsed");
        if(raw.size()==3){
            expect(raw[0].rawTaxRate==QStringLiteral("免税") && raw[1].rawTaxRate==QStringLiteral("不征税") && raw[2].rawTaxRate=="3%","tax labels preserved");
            expect(raw[0].rawQuantity.isEmpty() && raw[1].rawQuantity=="0" && raw[0].rawUnitPrice.isEmpty() && raw[1].rawUnitPrice=="0","empty and zero preserved");
            expect(raw[0].taxRate==0 && raw[1].taxRate==0 && raw[2].taxRate==3,"existing numeric semantics unchanged (percent text remains percentage points)");
        }
    }
    return failed?1:0;
}
