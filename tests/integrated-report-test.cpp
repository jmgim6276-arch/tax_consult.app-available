#include <QtTest>
#include <cstdlib>
#include <QPdfWriter>
#include <QPainter>
#include <random>
#include "integratedreportgenerator.h"
#include "parsecwtj.h"
#ifdef INTEGRATED_REPORT_ORACLE
static std::mt19937 oracleRandom(100);
static unsigned oracleSeed=100;
std::mt19937& IntegratedOracleRandom(){return oracleRandom;}
unsigned IntegratedOracleSeed(){return oracleSeed;}
#endif

class IntegratedReportTest : public QObject {
    Q_OBJECT
    QString fixtures, artifacts;
    WorkAuthorization authorization{false};
    IntegratedReportRequest Request(bool complete=true) {
        IntegratedReportRequest request;request.authorization=&authorization;request.authorizationRevision=authorization.Revision();
        request.hideCompany=false;request.parameters.industry="manufacturing";request.parameters.taxpayerType="general";
        request.parameters.enterpriseSize="small-micro";request.parameters.region="urban";
        request.parameters.reportAppearance.financialHtmlTheme="simple";request.parameters.reportAppearance.taxHtmlTheme="simple";
        request.runtimeRoot=QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT"));
        request.includeEquity=true;SmartTaxRequest::Shareholder owner;owner.share=60;request.shareholders<<owner;owner.share=40;request.shareholders<<owner;
        if(complete){request.financialFiles=QStringList{Path(QStringLiteral("财报.xlsx"))};request.invoiceFiles=QStringList{Path(QStringLiteral("进项.xlsx")),Path(QStringLiteral("销项.xlsx"))};}
        return request;
    }
    QString Path(const QString& name)const{return QDir(fixtures).filePath(name);}
    static void Seed(int phase){qsrand(100+phase);std::srand(100+phase);
#ifdef INTEGRATED_REPORT_ORACLE
        oracleSeed=100+phase;oracleRandom.seed(oracleSeed);
#endif
    }
    IntegratedReportDraft Build(const IntegratedReportRequest& request){return IntegratedReportGenerator::Build(request,{},Seed);}
    void Save(const QString& name,const QString& text){QFile file(QDir(artifacts).filePath(name));QVERIFY(file.open(QIODevice::WriteOnly));QVERIFY(file.write(text.toUtf8())>0);}
private slots:
    void initTestCase(){
        fixtures=QString::fromLocal8Bit(qgetenv("INTEGRATED_FIXTURES"));artifacts=QString::fromLocal8Bit(qgetenv("INTEGRATED_OUTPUT"));QVERIFY(!fixtures.isEmpty());QVERIFY(!artifacts.isEmpty());QVERIFY(QDir().mkpath(artifacts));
        BusinessWorkbookReader reader;FinancialWorkbook workbook;QString error;QVERIFY2(reader.Read(Path(QStringLiteral("财报.xlsx")),workbook,error),qPrintable(error));
        QPdfWriter pdf(QDir(artifacts).filePath("qt-fragmented.pdf"));pdf.setResolution(96);pdf.setPageSize(QPagedPaintDevice::A4);pdf.setPageOrientation(QPageLayout::Landscape);
        QPainter painter(&pdf);painter.setFont(QFont(QStringLiteral("Microsoft YaHei"),9));
        painter.drawText(QPointF(20,24),QStringLiteral("合成财务报表测试资料，2025年12月31日，单位：元"));pdf.newPage();
        const int columns[]={20,205,310,430,700,840};
        for(int index=0;index<workbook.SheetCount();++index){if(index)pdf.newPage();const auto* sheet=workbook.SheetAt(index);
            for(int row=0;row<sheet->lastRow();++row)for(int col=0;col<qMin(6,sheet->lastColumn());++col){const QString text=sheet->cellType(row,col)==FinancialCellNumber?QString::number(sheet->readNumber(row,col),'g',15):sheet->readText(row,col);painter.drawText(QPointF(columns[col],24+row*22),text);}}
    }
    void fullSixChaptersAndIndependentOriginals(){
#ifdef INTEGRATED_REPORT_ORACLE
        // Separate processes give both entries the original's initial static
        // section/color state. Resetting only a seed cannot restore that state.
        if(qgetenv("INTEGRATED_ORACLE_ROLE")=="independent"){IndependentOriginals();return;}
#endif
        const auto request=Request();const auto draft=Build(request);Save("full-diagnostic.html",draft.document.isEmpty()?draft.error:draft.document);
        QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));for(const auto& section:draft.sections)QVERIFY2(section.status=="ready",qPrintable(section.title+": "+section.message));
        QCOMPARE(draft.ReadyCount(),6);QVERIFY(draft.confirmationReasons.isEmpty());QCOMPARE(draft.document.count("data-report-key="),6);
        QVERIFY(draft.sections[0].html.contains("11.00"));QVERIFY(draft.sections[0].html.contains("9.00"));
#ifdef INTEGRATED_REPORT_ORACLE
        QProcess reference;auto environment=QProcessEnvironment::systemEnvironment();
        environment.insert("INTEGRATED_ORACLE_ROLE","independent");environment.insert("INTEGRATED_OUTPUT",QDir(artifacts).filePath("independent"));reference.setProcessEnvironment(environment);
        reference.start(QCoreApplication::applicationFilePath(),{"fullSixChaptersAndIndependentOriginals","-o",QDir(artifacts).filePath("independent.log,txt")});
        QVERIFY(reference.waitForStarted());QVERIFY(reference.waitForFinished(90000));QCOMPARE(reference.exitCode(),0);
        for(int i:{0,1,2,4,5}){const QString name="original-"+draft.sections[i].id+".html";QFile original(QDir(artifacts).filePath("independent/"+name));QVERIFY(original.open(QIODevice::ReadOnly));
            Save("combined-"+draft.sections[i].id+".html",draft.sections[i].html);
            QVERIFY2(QString::fromUtf8(original.readAll())==draft.sections[i].html,qPrintable("Full "+draft.sections[i].id+" HTML differs from independent original entry"));}
#endif
        QString error;
        const QString destination=QDir(artifacts).filePath("企业综合分析报告.html");QVERIFY2(IntegratedReportGenerator::Publish(request,draft,destination,{},error),qPrintable(error));
    }
    void partialAndNoSuccessfulChapter(){
        auto request=Request(false);auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.ReadyCount(),1);QCOMPARE(draft.document.count("data-status='missing'"),5);
        request.includeEquity=false;draft=Build(request);QVERIFY(!draft.error.isEmpty());QVERIFY(draft.document.isEmpty());
        request.includeEquity=true;request.shareholders[0].share=59;draft=Build(request);QVERIFY(!draft.error.isEmpty());QCOMPARE(draft.sections[5].status,QString("error"));
        request=Request(false);request.financialFiles=QStringList{Path(QStringLiteral("损坏.xlsx"))};draft=Build(request);QVERIFY(draft.error.isEmpty());QCOMPARE(draft.ReadyCount(),1);QCOMPARE(draft.sections[0].status,QString("error"));QCOMPARE(draft.sections[4].status,QString("error"));
    }
    void financialOnlyAndInvoiceOnly(){
        auto request=Request();request.includeEquity=false;request.invoiceFiles=QStringList{QString(),QString()};auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.ReadyCount(),3);
        request.financialFiles.clear();request.invoiceFiles=QStringList{Path(QStringLiteral("进项.xlsx")),QString()};draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.ReadyCount(),2);QCOMPARE(draft.sections[2].status,QString("ready"));QCOMPARE(draft.sections[3].status,QString("ready"));
    }
    void differentCompanyRejected(){auto request=Request();request.invoiceFiles=QStringList{Path(QStringLiteral("进项-其他企业.xlsx")),QString()};auto draft=Build(request);QVERIFY(draft.error.contains(QStringLiteral("企业名称不一致")));QVERIFY(draft.document.isEmpty());}
    void closureSourceIdentity_data(){
        QTest::addColumn<bool>("financialAllowed");QTest::addColumn<bool>("balanceOnly");QTest::addColumn<bool>("otherCompany");
        QTest::newRow("financial-denied-conflict")<<false<<false<<true;
        QTest::newRow("financial-denied-same")<<false<<false<<false;
        QTest::newRow("review-failed-conflict")<<true<<true<<true;
        QTest::newRow("review-failed-same")<<true<<true<<false;
    }
    void closureSourceIdentity(){
        QFETCH(bool,financialAllowed);QFETCH(bool,balanceOnly);QFETCH(bool,otherCompany);
        WorkAuthorization auth;QSet<QString> modules{"smart-tax","purchase-sales-invoices"};if(financialAllowed)modules.insert("financial-statements");auth.Grant(modules,60000);
        auto request=Request();request.authorization=&auth;request.authorizationRevision=auth.Revision();request.includeEquity=false;
        if(balanceOnly)request.financialFiles=QStringList{Path(QStringLiteral("资产负债表-单表.xlsx"))};
        request.invoiceFiles=QStringList{Path(otherCompany?QStringLiteral("进项-其他企业.xlsx"):QStringLiteral("进项.xlsx")),QString()};
        BusinessWorkbookReader baselineReader;FinancialWorkbook baseline;QString baselineError;QVERIFY(baselineReader.Read(request.financialFiles[0],baseline,baselineError));CWBB baselineReport;
        const bool baselineParsed=ParseCWTJ::GetZCFZB_Content(baseline.SheetAt(0),baselineReport.zcfzb,baselineError);
        Save(QString("source-metadata-%1.json").arg(QTest::currentDataTag()),QString::fromUtf8(QJsonDocument(QJsonObject{{"parsed",baselineParsed},{"error",baselineError},{"company",baselineReport.zcfzb.strGS},{"periodEnd",baselineReport.zcfzb.dateSSQEnd.toString(Qt::ISODate)},{"reported",baselineReport.zcfzb.dateBSRQ.toString(Qt::ISODate)}}).toJson()));
        const auto draft=Build(request);
        Save(QString("identity-%1.json").arg(QTest::currentDataTag()),QString::fromUtf8(QJsonDocument(QJsonObject{{"error",draft.error},{"closureStatus",draft.sections[4].status},{"closureCompany",draft.sections[4].company},{"closurePeriod",draft.sections[4].period},{"confirmations",QJsonArray::fromStringList(draft.confirmationReasons)}}).toJson()));
        if(otherCompany){QVERIFY2(draft.error.contains(QStringLiteral("企业名称不一致")),qPrintable(draft.error));QVERIFY(draft.document.isEmpty());}
        else{QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.sections[4].status,QString("ready"));QCOMPARE(draft.sections[4].company,QStringLiteral("匿名综合测试企业"));QVERIFY(draft.sections[4].period.contains("2025"));QVERIFY(draft.confirmationReasons.isEmpty());}
    }
    void initiallyUnreadableFinancialIsChapterFailure_data(){
        QTest::addColumn<int>("initialState");
        QTest::newRow("missing-before-start")<<0;QTest::newRow("unreadable-directory")<<1;QTest::newRow("empty-readable-file")<<2;
    }
    void initiallyUnreadableFinancialIsChapterFailure(){
        QFETCH(int,initialState);QTemporaryDir input;
        auto request=Request();request.financialFiles=QStringList{input.filePath("missing.xlsx")};
        if(initialState==1)QVERIFY(QDir().mkpath(request.financialFiles[0]));
        if(initialState==2){QFile empty(request.financialFiles[0]);QVERIFY(empty.open(QIODevice::WriteOnly));}
        const auto draft=Build(request);Save(QString("unreadable-%1.json").arg(QTest::currentDataTag()),QString::fromUtf8(QJsonDocument(QJsonObject{{"error",draft.error},{"financialStatus",draft.sections[0].status},{"invoiceStatus",draft.sections[2].status},{"equityStatus",draft.sections[5].status}}).toJson()));
        QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.sections[0].status,QString("error"));QCOMPARE(draft.sections[4].status,QString("error"));QCOMPARE(draft.sections[2].status,QString("ready"));QCOMPARE(draft.sections[5].status,QString("ready"));
        QTemporaryDir output;QString error;QVERIFY2(IntegratedReportGenerator::Publish(request,draft,output.filePath("partial.html"),{},error),qPrintable(error));
        if(initialState==1)QVERIFY(QDir().rmdir(request.financialFiles[0]));
        if(initialState==2)QVERIFY(QFile::remove(request.financialFiles[0]));
        QVERIFY(QFile::copy(Path(QStringLiteral("财报.xlsx")),request.financialFiles[0]));
        QVERIFY(!IntegratedReportGenerator::Publish(request,draft,output.filePath("changed-after-build.html"),{},error));QVERIFY(!QFileInfo::exists(output.filePath("changed-after-build.html")));
    }
    void initialAvailabilityChangesInvalidateJob_data(){
        QTest::addColumn<int>("mutation");QTest::newRow("file-disappears")<<0;QTest::newRow("file-appears")<<1;QTest::newRow("directory-becomes-file")<<2;QTest::newRow("content-changes")<<3;
    }
    void initialAvailabilityChangesInvalidateJob(){
        QFETCH(int,mutation);QTemporaryDir input;const QString path=input.filePath("changed.xlsx");
        const QString original=Path(QStringLiteral("财报.xlsx"));if(mutation==0||mutation==3)QVERIFY(QFile::copy(original,path));if(mutation==2)QVERIFY(QDir().mkpath(path));
        auto request=Request();request.financialFiles=QStringList{path};bool changed=false;
        const auto draft=IntegratedReportGenerator::Build(request,{},[&](int phase){Seed(phase);if(phase!=0||changed)return;
            if(mutation==0)changed=QFile::remove(path);
            else if(mutation==1)changed=QFile::copy(original,path);
            else if(mutation==2)changed=QDir().rmdir(path)&&QFile::copy(original,path);
            else{QFile content(path);changed=content.open(QIODevice::Append)&&content.write("changed")>0;}
        });
        QVERIFY(changed);QVERIFY(draft.error.contains(QStringLiteral("已改变")));QVERIFY(draft.document.isEmpty());
        QTemporaryDir output;QString error;QVERIFY(!IntegratedReportGenerator::Publish(request,draft,output.filePath("stale.html"),{},error,true));QVERIFY(!QFileInfo::exists(output.filePath("stale.html")));
    }
    void initiallyUnreadableInvoiceIsChapterFailure(){
        QTemporaryDir input;auto request=Request();request.invoiceFiles=QStringList{input.filePath("missing.xlsx"),QString()};const auto draft=Build(request);
        QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.sections[2].status,QString("error"));QCOMPARE(draft.sections[3].status,QString("error"));QCOMPARE(draft.sections[0].status,QString("ready"));QCOMPARE(draft.sections[4].status,QString("ready"));QCOMPARE(draft.sections[5].status,QString("ready"));
        QTemporaryDir output;QString error;QVERIFY2(IntegratedReportGenerator::Publish(request,draft,output.filePath("partial.html"),{},error),qPrintable(error));
    }
    void closureUnknownCompanyRemainsUnverified(){
        WorkAuthorization auth;auth.Grant({"smart-tax","purchase-sales-invoices"},60000);auto request=Request();request.authorization=&auth;request.authorizationRevision=auth.Revision();request.includeEquity=false;request.financialFiles=QStringList{Path(QStringLiteral("资产负债表-未知企业.xlsx"))};
        const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.sections[4].status,QString("ready"));QVERIFY(draft.sections[4].company.isEmpty());QCOMPARE(draft.sections[4].period,QString("2025-12-31"));QVERIFY(draft.confirmationReasons.join("\n").contains(QStringLiteral("未能识别企业名称")));
        QTemporaryDir output;QString error;QVERIFY(!IntegratedReportGenerator::Publish(request,draft,output.filePath("unconfirmed.html"),{},error));QVERIFY(IntegratedReportGenerator::Publish(request,draft,output.filePath("confirmed.html"),{},error,true));
    }
    void closureIdentityUsesOnlySelectedBalanceSheets(){
        WorkAuthorization auth;auth.Grant({"smart-tax","purchase-sales-invoices"},60000);auto request=Request();request.authorization=&auth;request.authorizationRevision=auth.Revision();request.includeEquity=false;request.financialFiles=QStringList{Path(QStringLiteral("财报-注销源选择.xlsx"))};
        const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.sections[4].status,QString("ready"));QCOMPARE(draft.sections[4].company,QStringLiteral("匿名综合测试企业"));QCOMPARE(draft.sections[4].period,QString("2025-12-31"));QVERIFY(draft.confirmationReasons.isEmpty());
    }
    void crossPeriodConfirmationAndSnapshot(){
        auto request=Request();request.invoiceFiles=QStringList{Path(QStringLiteral("进项-跨期.xlsx")),QString()};auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QVERIFY(!draft.confirmationReasons.isEmpty());
        QTemporaryDir output;QString error;const QString path=output.filePath("confirmed.html");QVERIFY(!IntegratedReportGenerator::Publish(request,draft,path,{},error));QVERIFY(!QFileInfo::exists(path));
        auto changed=request;changed.parameters.region="town";QVERIFY(!IntegratedReportGenerator::Publish(changed,draft,path,{},error,true));QVERIFY(!QFileInfo::exists(path));
        QVERIFY(IntegratedReportGenerator::Publish(request,draft,path,{},error,true));QVERIFY(QFileInfo::exists(path));
        QFile existing(path);QVERIFY(existing.open(QIODevice::ReadOnly));const auto before=existing.readAll();existing.close();QVERIFY(!IntegratedReportGenerator::Publish(request,draft,path,{},error,true));QVERIFY(existing.open(QIODevice::ReadOnly));QCOMPARE(existing.readAll(),before);
    }
    void authorizationRevisionObjectAndCancellation(){
        WorkAuthorization auth;auth.Grant({"smart-tax"},60000);auto request=Request(false);request.authorization=&auth;request.authorizationRevision=auth.Revision();auto draft=Build(request);QVERIFY(draft.error.isEmpty());
        QTemporaryDir output;QString error;const QString path=output.filePath("forbidden.html");auth.Deny();auth.Grant({"smart-tax"},60000);QVERIFY(!IntegratedReportGenerator::Publish(request,draft,path,{},error));
        WorkAuthorization other;other.Grant({"smart-tax"},60000);request.authorization=&other;QVERIFY(!IntegratedReportGenerator::Publish(request,draft,path,{},error));
        request=Request(false);draft=Build(request);auto cancellation=std::make_shared<std::atomic<bool>>(true);QVERIFY(!IntegratedReportGenerator::Publish(request,draft,path,cancellation,error));QVERIFY(!QFileInfo::exists(path));
    }
    void unauthorizedInputsNotRead(){
        WorkAuthorization auth;auth.Grant({"smart-tax"},60000);auto request=Request(false);request.authorization=&auth;request.authorizationRevision=auth.Revision();request.invoiceFiles=QStringList{"missing-purchase.xlsx",QString()};
        const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.sections[2].status,QString("denied"));QCOMPARE(draft.sections[3].status,QString("denied"));QVERIFY(draft.checkedFiles.isEmpty());QCOMPARE(draft.ReadyCount(),1);
        auth.Grant({"purchase-sales-invoices"},60000);request=Request();request.authorization=&auth;request.authorizationRevision=auth.Revision();request.financialFiles=QStringList{"missing-financial.xlsx"};request.includeEquity=false;
        const auto invoiceDraft=Build(request);QVERIFY2(invoiceDraft.error.isEmpty(),qPrintable(invoiceDraft.error));QCOMPARE(invoiceDraft.sections[0].status,QString("denied"));QCOMPARE(invoiceDraft.sections[4].status,QString("denied"));QVERIFY(!invoiceDraft.checkedFiles.contains("missing-financial.xlsx"));QCOMPARE(invoiceDraft.ReadyCount(),2);
    }
    void changedSourceRejectedAtPublication(){
        QTemporaryDir temporary;const QString source=temporary.filePath("source.xlsx");QVERIFY(QFile::copy(Path(QStringLiteral("财报.xlsx")),source));auto request=Request(false);request.financialFiles=QStringList{source};const auto draft=Build(request);QVERIFY(draft.error.isEmpty());
        QFile changed(source);QVERIFY(changed.open(QIODevice::Append));changed.write("changed");changed.close();QString error;QVERIFY(!IntegratedReportGenerator::Publish(request,draft,temporary.filePath("stale.html"),{},error));QVERIFY(!QFileInfo::exists(temporary.filePath("stale.html")));
    }
    void yuanWanYuanAndUnsupportedClosure(){
        auto request=Request();request.invoiceFiles=QStringList{QString(),QString()};request.financialFiles=QStringList{Path(QStringLiteral("财报-万元.xlsx"))};auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.ReadyCount(),4);
        request.financialFiles=QStringList{Path(QStringLiteral("财报-零负债.xlsx"))};draft=Build(request);QVERIFY(draft.error.isEmpty());QCOMPARE(draft.sections[4].status,QString("inapplicable"));QVERIFY(draft.sections[4].message.contains(QStringLiteral("零负债")));
    }
    void pdfUsesExistingReader(){auto request=Request();request.invoiceFiles=QStringList{QString(),QString()};request.financialFiles=QStringList{Path(QStringLiteral("财报.pdf"))};const auto draft=Build(request);for(const auto& section:draft.sections)if(section.id=="financial"||section.id=="tax"||section.id=="closure")QVERIFY2(section.status=="ready",qPrintable(section.title+": "+section.message));QVERIFY(draft.error.isEmpty());}
    void fragmentedPdfPreservesOriginalFailureContract(){
        auto request=Request(false);request.financialFiles=QStringList{QDir(artifacts).filePath("qt-fragmented.pdf")};
        QTemporaryDir output;LegacyBusinessAnalysisAdapter original(output.path());const auto reference=original.Review("financial-statements",request.financialFiles,request.parameters);
        const auto draft=Build(request);QCOMPARE(draft.sections[0].status,reference.succeeded?QString("ready"):QString("error"));
        if(!reference.succeeded)QCOMPARE(draft.sections[0].message,reference.message);
        QFile evidence(QDir(artifacts).filePath("qt-pdf-baseline.json"));QVERIFY(evidence.open(QIODevice::WriteOnly));evidence.write(QJsonDocument(QJsonObject{{"originalSucceeded",reference.succeeded},{"originalMessage",reference.message},{"aggregateFinancialStatus",draft.sections[0].status}}).toJson());
    }
    void embeddedAssetsAndUntrustedMetadata(){
        auto request=Request(false);request.company=QStringLiteral("<script>不执行</script>&企业");const auto draft=Build(request);
        QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QVERIFY(draft.document.contains("&lt;script&gt;"));QVERIFY(!draft.document.contains(QStringLiteral("<script>不执行</script>")));
        for(const auto& section:draft.sections)if(section.status=="ready"){
            const QRegularExpression tags("<(?:script|link|img)\\b[^>]*\\b(?:src|href)=[\"']([^\"']+)[\"']",QRegularExpression::CaseInsensitiveOption);
            auto matches=tags.globalMatch(section.html);while(matches.hasNext())QVERIFY(matches.next().captured(1).startsWith("data:"));
        }
        QString unsafe="<script src='assets/historical/../../resources.qrc'></script>",error;
        QVERIFY(!IntegratedReportDocument::EmbedAssets(unsafe,error));
        QVERIFY(!error.isEmpty());
    }
private:
#ifdef INTEGRATED_REPORT_ORACLE
    void IndependentOriginals(){
        const auto request=Request();QTemporaryDir original;LegacyBusinessAnalysisAdapter adapter(original.path());Seed(0);
        const auto review=adapter.Review("financial-statements",request.financialFiles,request.parameters);QVERIFY2(review.succeeded,qPrintable(review.message));
        QString error,html;
        for(int i=0;i<2;++i){AnalysisExportRequest output;output.analysisId=review.summary.analysisId;output.reportType=i==0?"financial":"tax";output.format="html";output.hideCompanyName=false;output.appearance=request.parameters.reportAppearance;
            const auto generated=adapter.Export("financial-statements",output);QVERIFY2(generated.succeeded,qPrintable(generated.message));QFile file(generated.reportPath);QVERIFY(file.open(QIODevice::ReadOnly));html=QString::fromUtf8(file.readAll());
            QVERIFY2(IntegratedReportDocument::EmbedAssets(html,error),qPrintable(error));Save(i==0?"original-financial.html":"original-tax.html",html);}
        Seed(2);InvoiceAnalysisResult invoices;InvoiceImportController importer;
        QVERIFY(importer.ImportAndAnalyze(request.invoiceFiles[0],request.invoiceFiles[1],request.parameters.Summary(),invoices,error));
        QVERIFY(HistoricalInvoiceRenderer::Build(invoices,ehy_ZZY,html,error));QVERIFY(IntegratedReportDocument::EmbedAssets(html,error));Save("original-invoices.html",html);
        BusinessWorkbookReader reader;FinancialWorkbook workbook;QVERIFY(reader.Read(request.financialFiles[0],workbook,error));SmartTaxRequest closure;closure.scenarioId="company-closure";
        QVERIFY(ClosureBalanceImport::Extract(workbook,closure.values,error));closure.values["taxpayer"]=1;closure.values["enterprise"]=0;closure.values["region"]=0;
        Seed(4);auto result=SmartTaxEngine::Calculate(closure);QVERIFY(result.ok);html=result.reportHtml;QVERIFY(IntegratedReportDocument::EmbedAssets(html,error));Save("original-closure.html",html);
        SmartTaxRequest equity;equity.scenarioId="equity-structure";equity.values["targetType"]=0;equity.shareholders=request.shareholders;Seed(5);result=SmartTaxEngine::Calculate(equity);QVERIFY(result.ok);html=result.reportHtml;
        QVERIFY(IntegratedReportDocument::EmbedAssets(html,error));Save("original-equity.html",html);
    }
#endif
};
QTEST_MAIN(IntegratedReportTest)
#include "integrated-report-test.moc"
