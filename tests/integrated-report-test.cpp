#include <QtTest>
#include <cstdlib>
#include <QPdfWriter>
#include <QPainter>
#include <random>
#include <thread>
#include <QTextDocumentFragment>
#include "integratedreportgenerator.h"
#include "parsecwtj.h"
#include "reportbatchimport.h"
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
        const QString theme=QString::fromLocal8Bit(qgetenv("INTEGRATED_THEME"));
        if(!theme.isEmpty()){request.parameters.reportAppearance.financialHtmlTheme=theme;request.parameters.reportAppearance.taxHtmlTheme=theme;}
        request.runtimeRoot=QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT"));
        request.includeEquity=true;SmartTaxRequest::Shareholder owner;owner.share=60;request.shareholders<<owner;owner.share=40;request.shareholders<<owner;
        if(complete){request.financialFiles=QStringList{Path(QStringLiteral("财报.xlsx"))};request.invoiceFiles=QStringList{Path(QStringLiteral("进项.xlsx")),Path(QStringLiteral("销项.xlsx"))};}
        return request;
    }
    static const IntegratedReportSection& Section(const IntegratedReportDraft& draft,const QString& id){
        for(const auto& section:draft.sections)if(section.id==id)return section;
        qFatal("Missing section");return draft.sections.first();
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
    void everyDuplicateOriginRemainsBoundToPublication(){
        QTemporaryDir sources,output;QVERIFY(sources.isValid());const QString a=sources.filePath("a.xlsx"),b=sources.filePath("b.xlsx"),staged=sources.filePath("staged.xlsx");for(const auto& path:QStringList{a,b,staged})QVERIFY(QFile::copy(Path(QStringLiteral("财报.xlsx")),path));QFile input(staged);QVERIFY(input.open(QIODevice::ReadOnly));const QString hash=QString::fromLatin1(QCryptographicHash::hash(input.readAll(),QCryptographicHash::Sha256).toHex());input.close();
        auto request=Request(false);request.includeFinancial=request.includeTax=request.includeInvoices=request.includeClosure=request.includeEquity=false;IntegratedReportAttachment attachment;attachment.path=staged;attachment.name="duplicate";attachment.module="financial-statements";attachment.originalPath=a;attachment.originalPaths=QStringList{a,b};attachment.snapshotHash=hash;request.attachments<<attachment;request.sourceFingerprints[a]=hash;request.sourceFingerprints[b]=hash;
        const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QVERIFY(!draft.document.isEmpty());QFile changed(b);QVERIFY(changed.open(QIODevice::Append));changed.write("changed");changed.close();QString error;const QString target=output.filePath("stale.html");QVERIFY(!IntegratedReportGenerator::Publish(request,draft,target,{},error,true));QVERIFY(!QFileInfo::exists(target));QVERIFY(!Build(request).error.isEmpty());
    }
    void invoiceIdentityStateIsCheckedAndFrozenWithoutAnalysisBodies(){
        auto request=Request(false);request.includeFinancial=request.includeTax=request.includeInvoices=request.includeClosure=request.includeEquity=false;
        const QJsonObject first{{"file",0},{"sheet",0},{"direction","purchase"},{"scope","one-catalog"},{"group",0},{"unknown",false}};
        for(int mask:{0,1,2,4,8,31})for(int mode=0;mode<3;++mode){request.includeFinancial=mask&1;request.includeTax=mask&2;request.includeInvoices=mask&4;request.includeClosure=mask&8;request.includeEquity=mask&16;auto second=first;second["file"]=1;if(mode==0){second["group"]=1;second["unknown"]=true;}else if(mode==1)second["scope"]="another-catalog";else second["conflict"]=true;request.sourceIdentities=QJsonArray{first,second};const auto draft=Build(request);QVERIFY(draft.document.isEmpty());QVERIFY(!draft.error.isEmpty());}
        request.includeFinancial=request.includeTax=request.includeInvoices=request.includeClosure=request.includeEquity=false;
        auto unknown=first;unknown["unknown"]=true;request.sourceIdentities=QJsonArray{unknown};const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QVERIFY(!draft.confirmationReasons.isEmpty());QVERIFY(!draft.document.isEmpty());
        auto changed=request;unknown["direction"]="sales";changed.sourceIdentities=QJsonArray{unknown};QTemporaryDir output;QString error;QVERIFY(!IntegratedReportGenerator::Publish(changed,draft,output.filePath("stale.html"),{},error,true));
        request.sourceCompanies=QStringList{QStringLiteral("匿名甲企业"),QStringLiteral("匿名乙企业")};const auto mixed=Build(request);QVERIFY(mixed.document.isEmpty());QVERIFY(!mixed.error.isEmpty());
    }
    void selectedWorksheetMatchesIndependentStandaloneWorkbook(){
#ifndef INTEGRATED_REPORT_ORACLE
        QSKIP("Exact report comparison uses the deterministic historical oracle target");
#endif
        const QString input=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_AMBIGUOUS")),control=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_SHEET_CONTROL"));if(input.isEmpty()||control.isEmpty())QSKIP("Set anonymous duplicate and standalone fixtures");
        if(qgetenv("INTEGRATED_SHEET_ORACLE_ROLE")=="control"){auto request=Request(false);request.includeEquity=request.includeInvoices=false;request.financialFiles=QStringList{control};const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));for(const auto& id:QStringList{"financial","tax","closure"})Save("sheet-control-"+id+".html",Section(draft,id).html);return;}
        auto storage=std::make_shared<QTemporaryDir>();QJsonObject scan;QString error;const QString runtime=QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT"));
        QVERIFY2(ReportBatchImport::Run(QJsonObject{{"sources",QJsonArray{input}},{"analysisRoles",QJsonArray{"balance","profit"}}},runtime,storage,[]{return true;},scan,error),qPrintable(error));QVERIFY(!scan.value("selection").toObject().value("ready").toBool());
        QJsonObject chosen;const QJsonObject choices{{"balance",QJsonArray{0}},{"profit",QJsonArray{0}},{"sheets",QJsonObject{{"balance",QJsonObject{{"0",2}}}}}};
        QVERIFY2(ReportBatchImport::Run(QJsonObject{{"action","select"},{"files",scan.value("files")},{"choices",choices},{"analysisRoles",QJsonArray{"balance","profit"}}},runtime,storage,[]{return true;},chosen,error),qPrintable(error));
        const auto selection=chosen.value("selection").toObject();QVERIFY(selection.value("ready").toBool());
        auto request=Request(false);request.includeEquity=request.includeInvoices=false;for(const auto& path:selection.value("analysisPaths").toObject().value("financial").toArray())request.financialFiles<<path.toString();
        request.analysisSources=selection.value("analysisSources").toArray();for(const auto& value:request.analysisSources){const auto map=value.toObject();request.sourceFingerprints[map.value("path").toString()]=map.value("sha256").toString();request.sourceFingerprints[map.value("sourcePath").toString()]=map.value("sourceSha256").toString();}
        const auto actual=Build(request);QVERIFY2(actual.error.isEmpty(),qPrintable(actual.error));
        QProcess reference;auto environment=QProcessEnvironment::systemEnvironment();const QString independent=QDir(artifacts).filePath("sheet-independent");environment.insert("INTEGRATED_SHEET_ORACLE_ROLE","control");environment.insert("INTEGRATED_OUTPUT",independent);reference.setProcessEnvironment(environment);reference.start(QCoreApplication::applicationFilePath(),{"selectedWorksheetMatchesIndependentStandaloneWorkbook","-o",independent+".log,txt"});QVERIFY(reference.waitForStarted());QVERIFY(reference.waitForFinished(60000));QCOMPARE(reference.exitCode(),0);
        for(const auto& id:QStringList{"financial","tax","closure"}){Save("sheet-actual-"+id+".html",Section(actual,id).html);QFile expected(QDir(independent).filePath("sheet-control-"+id+".html"));QVERIFY(expected.open(QIODevice::ReadOnly));QCOMPARE(Section(actual,id).status,QString("ready"));QCOMPARE(Section(actual,id).html,QString::fromUtf8(expected.readAll()));}
        auto changed=request;changed.analysisSources=QJsonArray{QJsonObject{{"sheets",QJsonArray{0}}}};QTemporaryDir output;QVERIFY(!IntegratedReportGenerator::Publish(changed,actual,QDir(output.path()).filePath("stale.html"),{},error,true));
        QFile corrupt(request.financialFiles.first());QVERIFY(corrupt.open(QIODevice::Append));corrupt.write("changed");corrupt.close();QVERIFY(!Build(request).error.isEmpty());
    }
    void attachmentIdentityCannotBeBypassedByUncheckingBodies(){
        auto request=Request(false);request.includeFinancial=request.includeTax=request.includeInvoices=request.includeClosure=request.includeEquity=false;
        request.sourceCompanies=QStringList{QStringLiteral("匿名甲企业"),QStringLiteral("匿名乙企业")};const auto draft=Build(request);
        QVERIFY(draft.document.isEmpty());QVERIFY(draft.error.contains(QStringLiteral("企业名称不一致")));
    }
    void selectedRealReportsKeepEveryAppendixCell(){
        QByteArray appendix;
        for(int mask:{31,2,8,4,0}){
            auto request=Request();request.includeFinancial=mask&1;request.includeTax=mask&2;request.includeInvoices=mask&4;request.includeClosure=mask&8;request.includeEquity=mask&16;
            const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));
            const auto cells=QJsonDocument(Section(draft,"appendix").nativeWordBlocks).toJson(QJsonDocument::Compact);QVERIFY(!cells.isEmpty());
            if(appendix.isEmpty())appendix=cells;else QCOMPARE(cells,appendix);
            for(const auto& section:draft.sections)if(section.id!="exchange")QVERIFY2(section.status=="ready",qPrintable(section.id+": "+section.message));
            Save(QStringLiteral("selected-%1.html").arg(mask),draft.document);
        }
    }
    void allGroupSelectionsKeepTemplateAndOnlySelectedBodies(){
        const QMap<QString,int> bits{{"summary",1},{"financial",1},{"health",2},{"tax",2},{"invoices",4},{"closure",8},{"equity",16}};
        for(int mask=0;mask<32;++mask){
            auto request=Request(false);request.includeFinancial=mask&1;request.includeTax=mask&2;request.includeInvoices=mask&4;request.includeClosure=mask&8;request.includeEquity=mask&16;
            const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QSet<QString> actual;
            for(const auto& section:draft.sections)actual.insert(section.id);
            QSet<QString> expected{"exchange"};for(auto it=bits.begin();it!=bits.end();++it)if(mask&it.value())expected.insert(it.key());
            QCOMPARE(actual,expected);QCOMPARE(Section(draft,"exchange").status,QString("template"));
            QVERIFY(draft.document.contains("data-exchange-field"));
            auto changed=request;changed.includeTax=!request.includeTax;QTemporaryDir output;QString error;
            QVERIFY(!IntegratedReportGenerator::Publish(changed,draft,output.filePath("stale.html"),{},error,true));
        }
    }
    void wordDistinguishesUnavailableSourceFromBrokenComponent(){
        QTemporaryDir files;
        QVERIFY(files.isValid());
        auto request=Request(false);
        request.format="docx";
        request.includeFinancial=request.includeTax=request.includeInvoices=request.includeClosure=false;
        const auto noSource=Build(request);
        QVERIFY2(noSource.error.isEmpty(),qPrintable(noSource.error));
        for (const auto& section:noSource.sections) QVERIFY(section.id!="appendix");
        IntegratedReportAttachment attachment;
        attachment.path=files.filePath("original.xlsx");
        attachment.name="original.xlsx";
        attachment.module="financial-statements";
        request.attachments.append(attachment);
        const auto missing=Build(request);
        QVERIFY2(missing.error.isEmpty(),qPrintable(missing.error));
        QCOMPARE(Section(missing,"appendix").status,QString("error"));
        QFile invalid(attachment.path);
        QVERIFY(invalid.open(QIODevice::WriteOnly));
        QCOMPARE(invalid.write("invalid workbook"),qint64(16));invalid.close();
        const auto badSource=Build(request);
        QVERIFY2(badSource.error.isEmpty(),qPrintable(badSource.error));
        QCOMPARE(Section(badSource,"appendix").status,QString("error"));
        request.runtimeRoot=files.path(); // The packaged Python is missing.
        auto error=WordExportDiagnostics::Ok;
        const auto badComponent=IntegratedReportGenerator::Build(request,{},Seed,&error);
        QCOMPARE(badComponent.error,WordExportDiagnostics::RetryMessage());
        QVERIFY(badComponent.document.isEmpty());
        QCOMPARE(error,WordExportDiagnostics::Conversion);
    }
    void attachmentsSurviveAllGroupsDisabled(){
        auto request=Request(false);request.includeFinancial=request.includeTax=request.includeInvoices=request.includeClosure=request.includeEquity=false;
        IntegratedReportAttachment item;item.path=Path(QStringLiteral("财报.xlsx"));item.module="financial-statements";request.attachments<<item;
        const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));
        QCOMPARE(draft.sections.size(),2);QCOMPARE(Section(draft,"appendix").status,QString("ready"));
        QVERIFY(Section(draft,"appendix").html.contains(QStringLiteral("资产负债")));
        QCOMPARE(draft.sections.last().id,QString("exchange"));
    }
    void invoiceTimestampPeriod_data(){
        QTest::addColumn<QString>("name");QTest::addColumn<QString>("expected");QTest::addColumn<bool>("confirm");
        QTest::newRow("month-end")<<QString("month-end")<<QString("2025-12-01 至 2025-12-31")<<false;
        QTest::newRow("cross-year")<<QString("cross-year")<<QString("2025-12-15 至 2026-01-01")<<true;
        QTest::newRow("leap-day")<<QString("leap-day")<<QString("2024-02-29 至 2024-02-29")<<true;
        for(const auto& name:{"bad-day","bad-hour","bad-minute","bad-second","trailing-junk","timezone"})
            QTest::newRow(name)<<QString(name)<<QStringLiteral("未识别开票期间")<<true;
        QTest::newRow("partial")<<QString("partial")<<QStringLiteral("2025-12-01 至 2025-12-31（部分开票日期未识别）")<<true;
    }
    void invoiceTimestampPeriod(){
        QFETCH(QString,name);QFETCH(QString,expected);QFETCH(bool,confirm);
        auto request=Request();request.includeEquity=false;
        request.invoiceFiles=QStringList{Path("invoice-timestamp-"+name+".xlsx"),QString()};
        const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));
        QCOMPARE(Section(draft,"invoices").status,QString("ready"));
        QCOMPARE(Section(draft,"invoices").period,expected);
        QCOMPARE(!draft.confirmationReasons.isEmpty(),confirm);
        if(confirm){QTemporaryDir out;QString error;QVERIFY(!IntegratedReportGenerator::Publish(request,draft,out.filePath("unconfirmed.html"),{},error));}
    }
    void batchSnapshotAndOriginalHashesRejectSameSizeEdits(){
        QTemporaryDir temp;QVERIFY(temp.isValid());
        const QString original=temp.filePath("original.xlsx"),snapshot=temp.filePath("snapshot.xlsx");
        auto write=[](const QString& path,const QByteArray& bytes){QFile file(path);return file.open(QIODevice::WriteOnly)&&file.write(bytes)==bytes.size();};
        QVERIFY(write(original,"AAAA"));QVERIFY(write(snapshot,"AAAA"));
        auto request=Request(false);IntegratedReportAttachment item;item.path=snapshot;item.originalPath=original;item.module="financial-statements";
        item.snapshotHash=QString::fromLatin1(QCryptographicHash::hash("AAAA",QCryptographicHash::Sha256).toHex());request.attachments<<item;request.sourceFingerprints[original]=item.snapshotHash;
        QVERIFY(write(snapshot,"BBBB"));auto changed=Build(request);QVERIFY(changed.error.contains(QStringLiteral("冻结副本已改变")));
        QVERIFY(write(snapshot,"AAAA"));QVERIFY(write(original,"BBBB"));changed=Build(request);QVERIFY(changed.error.contains(QStringLiteral("原资料已改变")));
    }
    void outputFormatIsBoundToFrozenDraft(){
        auto request=Request(false);const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));
        QTemporaryDir output;QString error;auto cancelled=std::make_shared<std::atomic<bool>>(false);
        request.format="docx";
        QVERIFY(!IntegratedReportGenerator::Publish(request,draft,output.filePath("changed.docx"),cancelled,error));
        QVERIFY(QDir(output.path()).entryList(QDir::Files).isEmpty());
        const auto word=Build(request);QVERIFY2(word.error.isEmpty(),qPrintable(word.error));
        // Original chart palettes consume a process-local random stream. Compare
        // every chapter's text/table values, rather than two new random palettes.
        QCOMPARE(word.sections.size(),draft.sections.size());
        for(int i=0;i<word.sections.size();++i){
            QCOMPARE(word.sections[i].id,draft.sections[i].id);QCOMPARE(word.sections[i].title,draft.sections[i].title);
            QCOMPARE(word.sections[i].status,draft.sections[i].status);QCOMPARE(word.sections[i].period,draft.sections[i].period);
            QCOMPARE(QTextDocumentFragment::fromHtml(word.sections[i].html).toPlainText(),QTextDocumentFragment::fromHtml(draft.sections[i].html).toPlainText());
        }
        const QByteArray previous=qgetenv("SYY_WORD_BROWSER_PATH");qputenv("SYY_WORD_BROWSER_PATH","Z:/absent/edge.exe");
        const bool saved=IntegratedReportGenerator::Publish(request,word,output.filePath("missing.docx"),cancelled,error);
        qputenv("SYY_WORD_BROWSER_PATH",previous);QVERIFY(!saved);QVERIFY(error.contains("Edge"));
        QVERIFY(QDir(output.path()).entryList(QDir::Files).isEmpty());
        cancelled->store(true);QVERIFY(!IntegratedReportGenerator::Publish(request,word,output.filePath("cancelled.docx"),cancelled,error));
        QVERIFY(QDir(output.path()).entryList(QDir::Files).isEmpty());
        request.format="unsupported";QVERIFY(!Build(request).error.isEmpty());
    }
    void blockScopeRestoresAcrossThreadsAndFailure(){
        QVERIFY(!HistoricalReportBlocks::Enabled());
        {HistoricalReportBlocks::Scope enabled;QVERIFY(HistoricalReportBlocks::Enabled());
            {HistoricalReportBlocks::Scope disabled(false);QVERIFY(!HistoricalReportBlocks::Enabled());}
            QVERIFY(HistoricalReportBlocks::Enabled());bool otherThread=false;
            std::thread worker([&]{otherThread=HistoricalReportBlocks::Enabled();});worker.join();QVERIFY(!otherThread);
            try{HistoricalReportBlocks::Scope disabled(false);throw 1;}catch(int){}
            QVERIFY(HistoricalReportBlocks::Enabled());
        }
        QVERIFY(!HistoricalReportBlocks::Enabled());
    }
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
    void fullEightChaptersAndIndependentOriginals(){
#ifdef INTEGRATED_REPORT_ORACLE
        // Separate processes give both entries the original's initial static
        // section/color state. Resetting only a seed cannot restore that state.
        if(qgetenv("INTEGRATED_ORACLE_ROLE")=="independent"){IndependentOriginals();return;}
#endif
        const auto request=Request();const auto draft=Build(request);Save("full-diagnostic.html",draft.document.isEmpty()?draft.error:draft.document);
        QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));for(const auto& section:draft.sections)QVERIFY2(section.status==(section.id=="exchange"?"template":"ready"),qPrintable(section.title+": "+section.message));
        QCOMPARE(draft.ReadyCount(),8);QVERIFY(draft.confirmationReasons.isEmpty());
        int chapters=0;auto matches=QRegularExpression("<section\\b[^>]*\\bdata-report-key=").globalMatch(draft.document);
        while(matches.hasNext()){matches.next();++chapters;}QCOMPARE(chapters,9);
        QVERIFY(Section(draft,"financial").html.contains("11.00"));QVERIFY(Section(draft,"financial").html.contains("9.00"));
#ifdef INTEGRATED_REPORT_ORACLE
        QProcess reference;auto environment=QProcessEnvironment::systemEnvironment();
        environment.insert("INTEGRATED_ORACLE_ROLE","independent");environment.insert("INTEGRATED_OUTPUT",QDir(artifacts).filePath("independent"));reference.setProcessEnvironment(environment);
        reference.start(QCoreApplication::applicationFilePath(),{"fullEightChaptersAndIndependentOriginals","-o",QDir(artifacts).filePath("independent.log,txt")});
        QVERIFY(reference.waitForStarted());QVERIFY(reference.waitForFinished(90000));QCOMPARE(reference.exitCode(),0);
        for(const QString& id:QStringList{"financial","tax","invoices","closure","equity"}){
            QFile original(QDir(artifacts).filePath("independent/original-"+id+".html"));QVERIFY(original.open(QIODevice::ReadOnly));
            QString expected=QString::fromUtf8(original.readAll());
            if(id=="financial"||id=="tax"){
                QString rest,moved,error;QVERIFY2(IntegratedReportBlocks::Split(expected,id=="financial"?"financial-summary":"tax-score",rest,moved,error),qPrintable(error));
                QCOMPARE(Section(draft,id).html,rest);QCOMPARE(Section(draft,id=="financial"?"summary":"health").html,moved);
            }else{
                if(id=="closure"){
                    expected.replace(QStringLiteral("企业注销清账分析报告"),QStringLiteral("企业科目建议报告"));
                }
                if(id=="equity")expected.remove(QRegularExpression("<section class='smart-tax-context' id='smart-tax-context'>[\\s\\S]*?</section>"));
                QCOMPARE(Section(draft,id).html,expected);
            }
        }

#endif
        QCOMPARE(draft.sections[0].id,QString("summary"));QCOMPARE(draft.sections[1].id,QString("health"));
        QCOMPARE(draft.presentationChanges.size(),1);
        QCOMPARE(draft.presentationChanges.first().toObject().value("kind").toString(),QString("requested-equity-parameter-panel"));
        QVERIFY(!draft.document.contains("::GenerateReport"));
        QVERIFY(Section(draft,"closure").html.contains(QStringLiteral("请结合实际业务和适用政策复核")));
        QVERIFY(!draft.document.contains("data-report-key='turnover'"));
        QVERIFY(!Section(draft,"financial").html.contains(QStringLiteral("4、总结")));
        QVERIFY(Section(draft,"summary").html.contains(QStringLiteral("风险与挑战")));
        QVERIFY(Section(draft,"health").html.contains("overallScoreChart"));
        QVERIFY(!Section(draft,"tax").html.contains("overallScoreChart"));
        QVERIFY(Section(draft,"appendix").html.contains(QStringLiteral("资产负债表")));
        QVERIFY(!Section(draft,"appendix").html.contains("class='cell-format'"));
        QString error;
        const QString destination=QDir(artifacts).filePath("企业综合分析报告.html");QVERIFY2(IntegratedReportGenerator::Publish(request,draft,destination,{},error),qPrintable(error));
    }
    void partialAndNoSuccessfulChapter(){
        auto request=Request(false);auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.ReadyCount(),1);QCOMPARE(draft.document.count("data-status='missing'"),6);
        request.includeEquity=false;draft=Build(request);QVERIFY(draft.error.isEmpty());QCOMPARE(draft.ReadyCount(),0);QVERIFY(!draft.document.isEmpty());
        request.includeEquity=true;request.shareholders[0].share=59;draft=Build(request);QVERIFY(draft.error.isEmpty());QCOMPARE(Section(draft,"equity").status,QString("error"));
        request=Request(false);request.financialFiles=QStringList{Path(QStringLiteral("损坏.xlsx"))};draft=Build(request);QVERIFY(draft.error.isEmpty());QCOMPARE(draft.ReadyCount(),1);QCOMPARE(Section(draft,"financial").status,QString("error"));QCOMPARE(Section(draft,"closure").status,QString("error"));
    }
    void nativeAppendixRetainsEverySourceCell(){
        auto request=Request();request.format="docx";const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));
        const auto& appendix=Section(draft,"appendix");QVERIFY(!appendix.nativeWordBlocks.isEmpty());
        QList<QJsonArray> tables;QList<int> headerCounts;for(const auto& value:appendix.nativeWordBlocks){const auto block=value.toObject();if(block["kind"].toString()=="table"){tables<<block["rows"].toArray();headerCounts<<block.value("repeatHeaderRows").toInt(1);}}
        int table=0,checkedCells=0;QStringList files=request.financialFiles+request.invoiceFiles;files.removeDuplicates();
        for(const auto& path:files){
            BusinessWorkbookReader reader;FinancialWorkbook workbook;QString error;QVERIFY2(reader.Read(path,workbook,error),qPrintable(error));
            for(int index=0;index<workbook.SheetCount();++index){
                const auto* sheet=workbook.SheetAt(index);QVERIFY(table<tables.size());const auto rows=tables[table++];
                if(request.invoiceFiles.contains(path)){
                    const QStringList labels{QStringLiteral("序号"),QStringLiteral("发票代码"),QStringLiteral("发票号码"),QStringLiteral("数电发票号码"),QStringLiteral("购方识别号"),QStringLiteral("购买方名称"),QStringLiteral("开票日期"),QStringLiteral("金额"),QStringLiteral("税额"),QStringLiteral("价税合计"),QStringLiteral("发票风险等级")};
                    QCOMPARE(rows.size(),sheet->lastRow());QCOMPARE(rows[0].toArray().size(),labels.size());
                    for(int column=0;column<labels.size();++column){
                        QCOMPARE(rows[0].toArray()[column].toObject()["text"].toString(),labels[column]);int source=-1;
                        for(int col=0;col<sheet->lastColumn();++col){QString name=sheet->readText(0,col);if(name==QStringLiteral("购方名称"))name=QStringLiteral("购买方名称");if(name==labels[column])source=col;}
                        for(int row=1;row<sheet->lastRow();++row){const QString actual=rows[row].toArray()[column].toObject()["text"].toString();
                            if(source<0)QVERIFY(actual.isEmpty());
                            else if(sheet->cellType(row,source)==FinancialCellNumber){bool ok=false;const double value=actual.toDouble(&ok);QVERIFY(ok);QCOMPARE(value,sheet->readNumber(row,source));}
                            else QCOMPARE(actual,sheet->readText(row,source));++checkedCells;
                        }
                    }continue;
                }
                const int headerCount=headerCounts[table-1];QVERIFY(headerCount>=1&&headerCount<=13);
                QCOMPARE(rows.size(),sheet->lastRow()+headerCount);
                for(int row=0;row<sheet->lastRow();++row){const auto cells=rows[row+headerCount].toArray();QCOMPARE(cells.size(),sheet->lastColumn()+1);
                    QVERIFY(cells[0].toObject()["text"].toString().startsWith(QString::number(row+1)));
                    for(int column=0;column<sheet->lastColumn();++column){
                        const QString value=cells[column+1].toObject()["text"].toString();
                        if(sheet->cellType(row,column)==FinancialCellNumber){bool ok=false;const double actual=value.toDouble(&ok);QVERIFY(ok);QCOMPARE(actual,sheet->readNumber(row,column));}
                        else QCOMPARE(value,sheet->readText(row,column));
                        ++checkedCells;
                    }
                }
            }
        }
        QCOMPARE(table,tables.size());QVERIFY(checkedCells>0);
        Save("direct-word-source.html",draft.document);
        Save("direct-word-appendix.json",QString::fromUtf8(QJsonDocument(appendix.nativeWordBlocks).toJson()));
        Save("direct-word-deletions.json",QString::fromUtf8(QJsonDocument(draft.presentationChanges).toJson()));
    }
    void financialOnlyAndInvoiceOnly(){
        auto request=Request();request.includeEquity=false;request.invoiceFiles=QStringList{QString(),QString()};auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.ReadyCount(),6);
        request.financialFiles.clear();request.invoiceFiles=QStringList{Path(QStringLiteral("进项.xlsx")),QString()};draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.ReadyCount(),2);QCOMPARE(Section(draft,"invoices").status,QString("ready"));QCOMPARE(Section(draft,"appendix").status,QString("ready"));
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
        Save(QString("identity-%1.json").arg(QTest::currentDataTag()),QString::fromUtf8(QJsonDocument(QJsonObject{{"error",draft.error},{"closureStatus",Section(draft,"closure").status},{"closureCompany",Section(draft,"closure").company},{"closurePeriod",Section(draft,"closure").period},{"confirmations",QJsonArray::fromStringList(draft.confirmationReasons)}}).toJson()));
        if(otherCompany){QVERIFY2(draft.error.contains(QStringLiteral("企业名称不一致")),qPrintable(draft.error));QVERIFY(draft.document.isEmpty());}
        else{QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(Section(draft,"closure").status,QString("ready"));QCOMPARE(Section(draft,"closure").company,QStringLiteral("匿名综合测试企业"));QVERIFY(Section(draft,"closure").period.contains("2025"));QVERIFY(draft.confirmationReasons.isEmpty());}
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
        const auto draft=Build(request);Save(QString("unreadable-%1.json").arg(QTest::currentDataTag()),QString::fromUtf8(QJsonDocument(QJsonObject{{"error",draft.error},{"financialStatus",Section(draft,"financial").status},{"invoiceStatus",Section(draft,"invoices").status},{"equityStatus",Section(draft,"equity").status}}).toJson()));
        QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(Section(draft,"financial").status,QString("error"));QCOMPARE(Section(draft,"closure").status,QString("error"));QCOMPARE(Section(draft,"invoices").status,QString("ready"));QCOMPARE(Section(draft,"equity").status,QString("ready"));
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
        QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(Section(draft,"invoices").status,QString("error"));QCOMPARE(Section(draft,"appendix").status,QString("partial"));QCOMPARE(Section(draft,"financial").status,QString("ready"));QCOMPARE(Section(draft,"closure").status,QString("ready"));QCOMPARE(Section(draft,"equity").status,QString("ready"));
        QTemporaryDir output;QString error;QVERIFY2(IntegratedReportGenerator::Publish(request,draft,output.filePath("partial.html"),{},error),qPrintable(error));
    }
    void closureUnknownCompanyRemainsUnverified(){
        WorkAuthorization auth;auth.Grant({"smart-tax","purchase-sales-invoices"},60000);auto request=Request();request.authorization=&auth;request.authorizationRevision=auth.Revision();request.includeEquity=false;request.financialFiles=QStringList{Path(QStringLiteral("资产负债表-未知企业.xlsx"))};
        const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(Section(draft,"closure").status,QString("ready"));QVERIFY(Section(draft,"closure").company.isEmpty());QCOMPARE(Section(draft,"closure").period,QString("2025-12-31"));QVERIFY(draft.confirmationReasons.join("\n").contains(QStringLiteral("未能识别企业名称")));
        QTemporaryDir output;QString error;QVERIFY(!IntegratedReportGenerator::Publish(request,draft,output.filePath("unconfirmed.html"),{},error));QVERIFY(IntegratedReportGenerator::Publish(request,draft,output.filePath("confirmed.html"),{},error,true));
    }
    void closureIdentityUsesOnlySelectedBalanceSheets(){
        WorkAuthorization auth;auth.Grant({"smart-tax","purchase-sales-invoices"},60000);auto request=Request();request.authorization=&auth;request.authorizationRevision=auth.Revision();request.includeEquity=false;request.financialFiles=QStringList{Path(QStringLiteral("财报-注销源选择.xlsx"))};
        const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(Section(draft,"closure").status,QString("ready"));QCOMPARE(Section(draft,"closure").company,QStringLiteral("匿名综合测试企业"));QCOMPARE(Section(draft,"closure").period,QString("2025-12-31"));QVERIFY(draft.confirmationReasons.isEmpty());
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
        const auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(Section(draft,"invoices").status,QString("denied"));QCOMPARE(Section(draft,"appendix").status,QString("error"));QVERIFY(draft.checkedFiles.isEmpty());QCOMPARE(draft.ReadyCount(),1);
        auth.Grant({"purchase-sales-invoices"},60000);request=Request();request.authorization=&auth;request.authorizationRevision=auth.Revision();request.financialFiles=QStringList{"missing-financial.xlsx"};request.includeEquity=false;
        const auto invoiceDraft=Build(request);QVERIFY2(invoiceDraft.error.isEmpty(),qPrintable(invoiceDraft.error));QCOMPARE(Section(invoiceDraft,"financial").status,QString("denied"));QCOMPARE(Section(invoiceDraft,"closure").status,QString("denied"));QVERIFY(!invoiceDraft.checkedFiles.contains("missing-financial.xlsx"));QCOMPARE(invoiceDraft.ReadyCount(),2);
    }
    void changedSourceRejectedAtPublication(){
        QTemporaryDir temporary;const QString source=temporary.filePath("source.xlsx");QVERIFY(QFile::copy(Path(QStringLiteral("财报.xlsx")),source));auto request=Request(false);request.financialFiles=QStringList{source};const auto draft=Build(request);QVERIFY(draft.error.isEmpty());
        QFile changed(source);QVERIFY(changed.open(QIODevice::Append));changed.write("changed");changed.close();QString error;QVERIFY(!IntegratedReportGenerator::Publish(request,draft,temporary.filePath("stale.html"),{},error));QVERIFY(!QFileInfo::exists(temporary.filePath("stale.html")));
    }
    void yuanWanYuanAndUnsupportedClosure(){
        auto request=Request();request.invoiceFiles=QStringList{QString(),QString()};request.financialFiles=QStringList{Path(QStringLiteral("财报-万元.xlsx"))};auto draft=Build(request);QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));QCOMPARE(draft.ReadyCount(),7);
        request.financialFiles=QStringList{Path(QStringLiteral("财报-零负债.xlsx"))};draft=Build(request);QVERIFY(draft.error.isEmpty());QCOMPARE(Section(draft,"closure").status,QString("inapplicable"));QVERIFY(Section(draft,"closure").message.contains(QStringLiteral("零负债")));
    }
    void pdfUsesExistingReader(){auto request=Request();request.invoiceFiles=QStringList{QString(),QString()};request.financialFiles=QStringList{Path(QStringLiteral("财报.pdf"))};const auto draft=Build(request);for(const auto& section:draft.sections)if(section.id=="financial"||section.id=="tax"||section.id=="closure")QVERIFY2(section.status=="ready",qPrintable(section.title+": "+section.message));QVERIFY(draft.error.isEmpty());}
    void fragmentedPdfPreservesOriginalFailureContract(){
        auto request=Request(false);request.financialFiles=QStringList{QDir(artifacts).filePath("qt-fragmented.pdf")};
        QTemporaryDir output;LegacyBusinessAnalysisAdapter original(output.path());const auto reference=original.Review("financial-statements",request.financialFiles,request.parameters);
        const auto draft=Build(request);QCOMPARE(Section(draft,"financial").status,reference.succeeded?QString("ready"):QString("error"));
        if(!reference.succeeded)QCOMPARE(Section(draft,"financial").message,reference.message);
        QFile evidence(QDir(artifacts).filePath("qt-pdf-baseline.json"));QVERIFY(evidence.open(QIODevice::WriteOnly));evidence.write(QJsonDocument(QJsonObject{{"originalSucceeded",reference.succeeded},{"originalMessage",reference.message},{"aggregateFinancialStatus",Section(draft,"financial").status}}).toJson());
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
            HistoricalReportBlocks::Scope scope(qgetenv("INTEGRATED_BLOCK_MODE")!="off");auto generated=adapter.Export("financial-statements",output);QVERIFY2(generated.succeeded,qPrintable(generated.message));QFile file(generated.reportPath);QVERIFY(file.open(QIODevice::ReadOnly));html=QString::fromUtf8(file.readAll());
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
