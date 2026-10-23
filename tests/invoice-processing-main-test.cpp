#include "mainwindow.h"
#include "analysisworkspace.h"
#include "analysisparameterswidget.h"
#include "businessanalysiscontroller.h"
#include "legacybusinessanalysisadapter.h"
#include "invoiceprocessingpanel.h"
#include "invoiceprocessingpdfpanel.h"
#include "inlinepreviewwidget.h"
#include <QDesktopServices>
#include <QtTest>
#include <QListWidget>
#include <QScrollArea>
#include <QScrollBar>
#include <QTabWidget>
#include <QFile>
#include <QDir>
#include <QScreen>

class InvoiceAuthorizationAdapter : public BusinessAnalysisAdapter {
public:
    WorkAuthorization* authorization;
    int mode=0, calls=0;
    explicit InvoiceAuthorizationAdapter(WorkAuthorization* value):authorization(value){}
    AnalysisValidationResult Validate(const QString&,const QStringList&,const AnalysisParameters&) override { return AnalysisValidationResult(false); }
    AnalysisGenerationResult Generate(const QString&,const QStringList&,const AnalysisParameters&) override { return AnalysisGenerationResult(false); }
    AnalysisValidationResult PreviewInvoices(const QStringList&) override {
        ++calls;
        if(mode==1) {authorization->Deny();authorization->Grant({"purchase-sales-invoices"},60000);}
        if(mode==2) authorization->Grant({"purchase-sales-invoices"},60000);
        if(mode==3) {authorization->Grant({"purchase-sales-invoices"},1);QTest::qWait(5);}
        AnalysisValidationResult result(true); result.invoicePreview.salesCount=1;
        result.invoicePreview.salesRows.append(QStringList()<<"fixture");return result;
    }
};

class InvoiceMainTest : public QObject {
    Q_OBJECT
    QList<QUrl> opened;
public slots:
    void Capture(const QUrl& url) { opened.append(url); }
private slots:
    void init() { opened.clear(); QDesktopServices::setUrlHandler("file", this, "Capture"); }
    void cleanup() { QDesktopServices::unsetUrlHandler("file"); }
    void workerAuthorizationBoundary() {
        WorkAuthorization authorization;
        auto* adapter=new InvoiceAuthorizationAdapter(&authorization);
        BusinessAnalysisWorker worker(adapter); worker.SetAuthorization(&authorization);
        int replies=0;bool passed=false;InvoicePreviewData returned;
        connect(&worker,&BusinessAnalysisWorker::InvoiceImportFinished,[&](quint64,quint64,bool ok,const QString&,const InvoicePreviewData& rows){++replies;passed=ok;returned=rows;});
        worker.PreviewInvoices(1,authorization.Revision(),{"","source.xlsx"});
        QCOMPARE(adapter->calls,0);QVERIFY(!passed);
        for(int mode : {1,2,3}) {
            authorization.Grant({"purchase-sales-invoices"},60000);adapter->mode=mode;
            worker.PreviewInvoices(mode+1,authorization.Revision(),{"","source.xlsx"});
            QVERIFY(!passed);QCOMPARE(returned.salesRows.size(),0);
        }
        authorization.Grant({"purchase-sales-invoices"},60000);adapter->mode=0;
        worker.PreviewInvoices(5,authorization.Revision(),{"","source.xlsx"});
        QVERIFY(passed);QCOMPARE(returned.salesRows.size(),1);QCOMPARE(replies,5);
        class OriginalMock : public BusinessAnalysisAdapter {
        public:
            AnalysisValidationResult Validate(const QString&,const QStringList&,const AnalysisParameters&) override{return {};}
            AnalysisGenerationResult Generate(const QString&,const QStringList&,const AnalysisParameters&) override{return {};}
        } originalMock;
        QVERIFY(!originalMock.PreviewInvoices({"",""}).passed);
    }
    void actualQueuedImportAndGeometry() {
        WorkAuthorization authorization(false);
        MainWindow window(nullptr, &authorization);
        BusinessAnalysisController controller(&window, new LegacyBusinessAnalysisAdapter);
        AnalysisWorkspace* workspace = nullptr;
        for (auto* candidate : window.findChildren<AnalysisWorkspace*>())
            if (candidate->ModuleId() == "purchase-sales-invoices") workspace = candidate;
        QVERIFY(workspace);
        for (auto* list : window.findChildren<QListWidget*>())
            for (int row=0; row<list->count(); ++row)
                if(list->item(row)->data(Qt::UserRole).toString()=="purchase-sales-invoices") list->setCurrentRow(row);
        auto* panel=workspace->findChild<InvoiceProcessingAnalysisPanel*>("invoiceProcessingAnalysisPanel");
        auto* tabs=workspace->findChild<QTabWidget*>("invoiceWorkflowTabs");
        auto* generate=workspace->findChild<QPushButton*>("primaryButton");
        const QDir fixtures(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_FIXTURES")));
        QVERIFY(QFileInfo(fixtures.filePath("sales.xlsx")).isFile());
        window.resize(1248,828); window.show();
        panel->selectFile(1,fixtures.filePath("sales.xlsx"));
        QTRY_COMPARE(panel->tables[1]->rowCount(),1);
        QCOMPARE(panel->tables[1]->item(0,2)->text(),QStringLiteral("匿名客户"));
        QCOMPARE(panel->tables[1]->item(0,5)->text(),QString("20000.00"));
        QVERIFY(!generate->isEnabled());
        AnalysisParameters industryOnly;industryOnly.industry="manufacturing";
        workspace->findChild<AnalysisParametersWidget*>()->SetParameters(industryOnly);
        QTRY_VERIFY(generate->isEnabled());
        QVERIFY(!workspace->findChild<QPushButton*>("invoiceMoreParameters"));
        panel->selectFile(0,fixtures.filePath("purchase.xlsx"));
        QTRY_COMPARE(panel->tables[0]->rowCount(),1);
        QCOMPARE(panel->tables[0]->item(0,2)->text(),QStringLiteral("匿名供应商"));
        QCOMPARE(panel->tables[0]->item(0,5)->text(),QString("10000.00"));
        QTRY_VERIFY(generate->isEnabled());
        QScrollArea* area=nullptr;
        for(QWidget* parent=workspace->parentWidget();parent;parent=parent->parentWidget())
            if((area=qobject_cast<QScrollArea*>(parent))) break;
        QVERIFY(area);
        const QString capture=QString::fromLocal8Bit(qgetenv("INVOICE_MAIN_CAPTURE_DIR"));
        for(const QSize size : {QSize(1248,828),QSize(1360,860)}) {
            window.resize(size);
            for(int page : {1,0}) {
                tabs->setCurrentIndex(page); QCoreApplication::processEvents();
                QCOMPARE(area->verticalScrollBar()->maximum(),0);
                QCOMPARE(area->horizontalScrollBar()->maximum(),0);
                QVERIFY(workspace->width()<=area->viewport()->width());
                QVERIFY(workspace->height()<=area->viewport()->height());
                if(page==1) {
                    const QRect button(generate->mapTo(area->viewport(),QPoint()),generate->size());
                    QVERIFY2(area->viewport()->rect().contains(button),"report action must be fully inside viewport");
                    QVERIFY(panel->tables[0]->height()>=100 && panel->tables[1]->height()>=100);
                } else {
                    for(const char* name : {"invoiceBatchMergeGroup","invoiceBatchReimbursementGroup","invoiceBatchExcelGroup","invoiceBatchConvertGroup"}) {
                        auto* group=workspace->findChild<QGroupBox*>(name); QVERIFY(group);
                        QVERIFY2(area->viewport()->rect().contains(QRect(group->mapTo(area->viewport(),QPoint()),group->size())),"batch group must fit viewport");
                    }
                }
                if(!capture.isEmpty()) {
                    QVERIFY(QDir().mkpath(capture));
                    QVERIFY(window.grab().save(QDir(capture).filePath(QString("main-%1-%2.png").arg(size.width()).arg(page))));
                }
            }
        }
        tabs->setCurrentIndex(1);
        auto* parameters=workspace->findChild<AnalysisParametersWidget*>();
        AnalysisParameters values; values.industry="manufacturing";values.taxpayerType="general";values.enterpriseSize="small-micro";values.region="urban";
        parameters->SetParameters(values);
        QTRY_VERIFY(generate->isEnabled());
        generate->click();
        QTRY_COMPARE(opened.size(), 1);
        QVERIFY(!workspace->findChild<QPushButton*>("invoiceViewReport"));
        QVERIFY(opened.last().isLocalFile());
        QFile report(opened.last().toLocalFile());
        QVERIFY(report.open(QIODevice::ReadOnly));
        QVERIFY(report.readAll().contains("<html"));
        QCOMPARE(QFileInfo(report).fileName(), QStringLiteral("发票分析报告.html"));
        QVERIFY(workspace->findChild<InlinePreviewWidget*>()->isHidden());
        QVERIFY(!QApplication::activeModalWidget());
        panel->clearButtons[0]->click();
        QCOMPARE(panel->tables[0]->rowCount(),0); QCOMPARE(panel->tables[1]->rowCount(),1);
        QVERIFY(!generate->isEnabled());
        QCOMPARE(opened.size(), 1);
        panel->selectFile(0,fixtures.filePath("missing-header.xlsx"));
        QTRY_VERIFY(workspace->findChild<QLabel*>("invoiceImportStatus")->property("state").toString()=="error");
        QCOMPARE(panel->tables[0]->rowCount(),0); QCOMPARE(panel->tables[1]->rowCount(),1);
        QVERIFY(!generate->isEnabled());
        panel->selectFile(0,fixtures.filePath("purchase.xlsx"));
        panel->clearButtons[0]->click();
        QTest::qWait(250);
        QCOMPARE(panel->tables[0]->rowCount(),0); QCOMPARE(panel->tables[1]->rowCount(),1);
        QTRY_VERIFY(generate->isEnabled());
        generate->click();
        QTRY_COMPARE(opened.size(), 2); // A sales-only report opens as well.
        QVERIFY(QFileInfo(opened.last().toLocalFile()).isFile());
    }
    void authorizationRevisionAndStaleReplies() {
        WorkAuthorization first;
        first.Grant({"purchase-sales-invoices"},60000);
        WorkAuthorization second; second.Grant({"purchase-sales-invoices"},60000);
        AnalysisWorkspace workspace(AnalysisModuleDefinition("purchase-sales-invoices",QStringLiteral("票据处理"),QString(),
            {FileRequirement("purchase",QStringLiteral("进项"),QString(),{"xlsx"}),FileRequirement("sales",QStringLiteral("销项"),QString(),{"xlsx"})}));
        workspace.SetAuthorization(&first);
        quint64 id=0,revision=0;
        connect(&workspace,&AnalysisWorkspace::InvoiceImportRequested,[&](quint64 request,quint64 generation,const QStringList&){id=request;revision=generation;});
        auto* panel=workspace.findChild<InvoiceProcessingAnalysisPanel*>("invoiceProcessingAnalysisPanel");
        const QString source=QDir(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_FIXTURES"))).filePath("sales.xlsx");
        InvoicePreviewData preview;preview.salesCount=1;preview.salesRows.append(QStringList()<<"1"<<"fixture");
        const auto choose=[&]{panel->clearButtons[1]->click();panel->selectFile(1,source);QVERIFY(id>0);};
        choose(); first.Deny();first.Grant({"purchase-sales-invoices"},60000);
        workspace.SetInvoiceImportResult(id,revision,true,"old",preview);QCOMPARE(panel->tables[1]->rowCount(),0);
        choose();first.Grant({"purchase-sales-invoices"},60000);
        workspace.SetInvoiceImportResult(id,revision,true,"renewed",preview);QCOMPARE(panel->tables[1]->rowCount(),0);
        choose();workspace.SetAuthorization(&second);
        workspace.SetInvoiceImportResult(id,revision,true,"replaced",preview);QCOMPARE(panel->tables[1]->rowCount(),0);
        choose();const quint64 staleId=id;const quint64 staleRevision=revision;choose();
        workspace.SetInvoiceImportResult(staleId,staleRevision,true,"stale",preview);QCOMPARE(panel->tables[1]->rowCount(),0);
        workspace.SetInvoiceImportResult(id,revision,true,"new",preview);QCOMPARE(panel->tables[1]->rowCount(),1);
        second.Grant({"purchase-sales-invoices"},1);choose();QTest::qWait(5);
        workspace.SetInvoiceImportResult(id,revision,true,"expired",preview);QCOMPARE(panel->tables[1]->rowCount(),0);
    }
};
int main(int argc,char** argv) {
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    if(app.primaryScreen()) qInfo("Platform=%s logicalDpi=%.2f devicePixelRatio=%.2f",qPrintable(app.platformName()),app.primaryScreen()->logicalDotsPerInch(),app.primaryScreen()->devicePixelRatio());
    app.setOrganizationName("CaishuiInvoiceTests");app.setApplicationName("InvoiceSupplement20261018");
    QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    InvoiceMainTest test;return QTest::qExec(&test,argc,argv);
}
#include "invoice-processing-main-test.moc"
