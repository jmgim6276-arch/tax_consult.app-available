#include <QtTest>
#include <QDesktopServices>
#include <QUrl>
#include <QXmlStreamReader>
#include <QtGui/private/qzipreader_p.h>
#include "mainwindow.h"
#include "reportcenterpage.h"

class WordAcceptance:public QObject {
    Q_OBJECT
    QList<QUrl> opened;
public slots:
    void capture(const QUrl& url){opened<<url;}
private slots:
    void nativeInputsToNineChapterWord(){
        const QString root=QString::fromLocal8Bit(qgetenv("SYY_ACCEPTANCE_PACKAGE_ROOT"));
        const QString output=QString::fromLocal8Bit(qgetenv("SYY_ACCEPTANCE_OUTPUT"));QVERIFY(!root.isEmpty()&&!output.isEmpty());
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
        QDesktopServices::setUrlHandler("file",this,"capture");
        MainWindow window;window.resize(1366,768);window.show();
        QPushButton* navigation=nullptr;for(auto* button:window.findChildren<QPushButton*>("secondaryNavigation"))if(button->text()==QStringLiteral("报告中心"))navigation=button;
        QVERIFY(navigation);navigation->click();window.resize(1366,768);QCOMPARE(window.size(),QSize(1366,768));auto* report=static_cast<ReportCenterPage*>(window.findChild<QWidget*>("reportCenterPage"));QVERIFY(report);report->SetOutputDirectory(output);
        const QDir samples(QDir(root).filePath(QStringLiteral("匿名测试资料")));
        const bool pdfInput=qgetenv("SYY_WORD_INPUT_PDF")=="1";
        const QMap<QString,QString> names{{"integrated-financial",pdfInput?QStringLiteral("财报.pdf"):QStringLiteral("财报.xlsx")},{"integrated-purchase",QStringLiteral("进项.xlsx")},{"integrated-sales",QStringLiteral("销项.xlsx")}};
        QStringList paths;for(const auto& name:names){const auto path=samples.filePath(name);QVERIFY(QFileInfo::exists(path));paths<<path;}
        const QString customInput=QString::fromLocal8Bit(qgetenv("SYY_ACCEPTANCE_INPUT_DIR"));
        if(!customInput.isEmpty())paths=QStringList{customInput};
        auto* batch=static_cast<ReportBatchPanel*>(report->findChild<QWidget*>("reportBatchPanel"));QVERIFY(batch);batch->ImportSources(paths);
        QElapsedTimer importTimer;importTimer.start();while(batch->Busy()&&importTimer.elapsed()<180000)QTest::qWait(30);
        const QString chosenFinancial=QString::fromLocal8Bit(qgetenv("SYY_ACCEPTANCE_FINANCIAL_NAME"));
        if(!batch->Ready()&&!chosenFinancial.isEmpty()){
            report->findChild<QPushButton*>("reportReviewFiles")->click();QDialog* review=nullptr;
            for(auto* dialog:batch->findChildren<QDialog*>())if(dialog->isVisible())review=dialog;QVERIFY(review);
            int selected=-1;const auto files=batch->Catalog().value("files").toArray();
            for(int i=0;i<files.size();++i)for(const auto& source:files[i].toObject().value("sources").toArray())if(QFileInfo(source.toString()).fileName()==chosenFinancial)selected=i;
            QVERIFY(selected>=0);const auto combos=review->findChildren<QComboBox*>();QVERIFY(combos.size()>=2);
            for(int i=0;i<2;++i){int option=combos[i]->findData(selected);const QString sheet=QString::fromLocal8Bit(qgetenv("SYY_ACCEPTANCE_BALANCE_SHEET"));if(i==0&&!sheet.isEmpty())for(int j=0;j<combos[i]->count();++j)if(combos[i]->itemData(j).toInt()==selected&&combos[i]->itemText(j).endsWith(" / "+sheet))option=j;QVERIFY(option>=0);combos[i]->setCurrentIndex(option);}
            review->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
            importTimer.restart();while(batch->Busy()&&importTimer.elapsed()<180000)QTest::qWait(30);
        }
        QVERIFY2(batch->Ready(),qPrintable(report->findChild<QLabel*>("reportImportStatus")->text()));
        AnalysisParameters parameters;parameters.industry="manufacturing";parameters.taxpayerType="general";parameters.enterpriseSize="small-micro";parameters.region="urban";
        report->findChild<AnalysisParametersWidget*>("integratedParameters")->SetParameters(parameters);
        auto* theme=report->findChild<QComboBox*>("integratedTheme");theme->setCurrentIndex(theme->findData("simple"));
        QVERIFY(!report->findChild<QComboBox*>("integratedFormat"));
        report->findChild<QCheckBox*>("reportInclude_equity")->setChecked(true);auto* owners=report->findChild<QTableWidget*>("integratedShareholders");
        static_cast<QDoubleSpinBox*>(owners->cellWidget(0,1))->setValue(60);static_cast<QDoubleSpinBox*>(owners->cellWidget(1,1))->setValue(40);
        QTRY_VERIFY_WITH_TIMEOUT(!report->property("reportReadinessBusy").toBool(),60000);QVERIFY(report->findChild<QPushButton*>("integratedGenerate")->isEnabled());
        report->findChild<QPushButton*>("integratedGenerate")->click();QElapsedTimer htmlTimer;htmlTimer.start();
        while(htmlTimer.elapsed()<180000){QTest::qWait(30);
            if(auto* confirmation=window.findChild<QMessageBox*>("integratedPeriodConfirmation"))if(confirmation->isVisible())confirmation->done(QMessageBox::Yes);
            if(!report->property("reportCenterBusy").toBool()&&!window.findChild<QMessageBox*>("integratedPeriodConfirmation"))break;}
        QCOMPARE(opened.size(),1);QVERIFY(opened.first().toLocalFile().endsWith(".html"));
        QFile html(opened.first().toLocalFile());QVERIFY(html.open(QIODevice::ReadOnly));const QByteArray htmlBytes=html.readAll();
        int chapterCount=0;auto chapterMatches=QRegularExpression("<section\\b[^>]*\\bdata-report-key=").globalMatch(QString::fromUtf8(htmlBytes));
        while(chapterMatches.hasNext()){chapterMatches.next();++chapterCount;}
        QCOMPARE(chapterCount,9);QVERIFY(htmlBytes.contains(QStringLiteral("购买方名称").toUtf8()));
        QVERIFY(!htmlBytes.contains(QStringLiteral("原行列范围").toUtf8()));
        QString frozenWordHtml;QJsonArray frozenAppendix;
        // Limit the stress condition to this isolated acceptance process and the actual Word click.
        const auto originalTemp=qgetenv("TEMP"), originalTmp=qgetenv("TMP"), wordTemp=qgetenv("SYY_ACCEPTANCE_WORD_TEMP");
        if (!wordTemp.isEmpty()) {qputenv("TEMP",wordTemp);qputenv("TMP",wordTemp);}
        report->findChild<QRadioButton*>("integratedFormatWord")->setChecked(true);report->findChild<QPushButton*>("integratedGenerate")->click();QElapsedTimer timer;timer.start();
        while(timer.elapsed()<180000){
            QTest::qWait(30);
            for(auto* thread:report->findChildren<QThread*>())if(auto* job=dynamic_cast<IntegratedReportTask*>(thread))if(job->publishing&&!job->draft.document.isEmpty()){
                frozenWordHtml=job->draft.document;for(const auto& section:job->draft.sections)if(section.id=="appendix")frozenAppendix=section.nativeWordBlocks;
            }
            if(auto* confirmation=window.findChild<QMessageBox*>("integratedPeriodConfirmation"))if(confirmation->isVisible())confirmation->done(QMessageBox::Yes);
            if(!report->property("reportCenterBusy").toBool()&&!window.findChild<QMessageBox*>("integratedPeriodConfirmation"))break;
        }
        QVERIFY2(!report->property("reportCenterBusy").toBool(),"UI worker timeout");
        if (!wordTemp.isEmpty()) {qputenv("TEMP",originalTemp);qputenv("TMP",originalTmp);}
        const QString status=report->findChild<QLabel*>("integratedReportStatus")->text();QVERIFY2(opened.size()==2,qPrintable(status));
        const QString path=opened.last().toLocalFile();QVERIFY(path.endsWith(".docx"));QZipReader zip(path);const QByteArray xml=zip.fileData("word/document.xml");
        QVERIFY(xml.contains(" TOC "));QCOMPARE(xml.count("w:pStyle w:val=\"Heading1\""),9);
        // Legacy tax variants select different chart layouts. Compare against
        // this export's frozen source, never an earlier generation's count.
        QVERIFY(!frozenWordHtml.isEmpty());QByteArray reference;QString referenceError;QJsonObject snapshot;
        QVERIFY2(IntegratedWordRenderer::Build(frozenWordHtml,reference,referenceError,[]{return true;},nullptr,&snapshot,&frozenAppendix),qPrintable(referenceError));
        int expectedImages=0;for(const auto& section:snapshot.value("sections").toArray())for(const auto& block:section.toObject().value("blocks").toArray())if(block.toObject().value("kind").toString()=="image")++expectedImages;
        QCOMPARE(xml.count("<w:drawing>"),expectedImages);QVERIFY(expectedImages>0);
        // Keep the complete frozen collection for ordered text/cell/image ledgers.
        // This is a second capture of exactly the UI export's frozen HTML; a
        // randomized word-cloud raster may differ from the first export.
        QFile referenceFile(QDir(output).filePath("reference.docx"));QVERIFY(referenceFile.open(QIODevice::WriteOnly));referenceFile.write(reference);referenceFile.close();
        QFile snapshotFile(QDir(output).filePath("reference.docx.snapshot.json"));QVERIFY(snapshotFile.open(QIODevice::WriteOnly));snapshotFile.write(QJsonDocument(snapshot).toJson());snapshotFile.close();
        QFile appendixFile(QDir(output).filePath("native-appendix.json"));QVERIFY(appendixFile.open(QIODevice::WriteOnly));appendixFile.write(QJsonDocument(frozenAppendix).toJson());appendixFile.close();
        QStringList actualAlts,expectedAlts;QXmlStreamReader drawings(xml);
        while(!drawings.atEnd()){drawings.readNext();if(drawings.isStartElement()&&drawings.name()=="docPr")actualAlts<<drawings.attributes().value("descr").toString();}
        for(const auto& section:snapshot.value("sections").toArray())for(const auto& block:section.toObject().value("blocks").toArray())if(block.toObject().value("kind").toString()=="image")expectedAlts<<block.toObject().value("alt").toString();
        QCOMPARE(actualAlts,expectedAlts); // Not only a total count: preserve every ordered image identity.
        QFile frozen(QDir(output).filePath("frozen-word-source.html"));QVERIFY(frozen.open(QIODevice::WriteOnly));frozen.write(frozenWordHtml.toUtf8());frozen.close();
        int expectedSourceTables=0;for(const auto& block:frozenAppendix)if(block.toObject().value("kind").toString()=="table")++expectedSourceTables;
        const int exchangeStart=xml.lastIndexOf("<w:pStyle w:val=\"Heading1\"");QVERIFY(exchangeStart>=0);
        const int appendixStart=xml.lastIndexOf("<w:pStyle w:val=\"Heading1\"",exchangeStart-1);QVERIFY(appendixStart>=0);
        QCOMPARE(xml.mid(appendixStart,exchangeStart-appendixStart).count("<w:tbl>"),expectedSourceTables); // No horizontal duplication.
        QCOMPARE(xml.mid(exchangeStart).count("<w:tbl>"),2);QVERIFY(xml.contains(QStringLiteral("交流内容留存").toUtf8()));
        if(customInput.isEmpty()){
            for (const auto& block:frozenAppendix) QVERIFY(block.toObject().value("text").toString()!=QStringLiteral("附件生成失败。"));
            if (!pdfInput) {QCOMPARE(frozenAppendix.size(),14);QCOMPARE(expectedSourceTables,4);}
        }
        QList<int> tableColumns;QXmlStreamReader reader(xml);int columns=0;
        while(!reader.atEnd()){reader.readNext();if(reader.isStartElement()&&reader.name()=="tbl")columns=0;
            if(reader.isStartElement()&&reader.name()=="gridCol")++columns;
            if(reader.isEndElement()&&reader.name()=="tbl")tableColumns<<columns;}
        QVERIFY(!reader.hasError());QVERIFY(tableColumns.size()>=4);
        if(customInput.isEmpty()){QCOMPARE(tableColumns[tableColumns.size()-3],11);QCOMPARE(tableColumns[tableColumns.size()-4],11);}
        QVERIFY(xml.contains(QStringLiteral("附件").toUtf8()));QVERIFY(xml.contains(QStringLiteral("经营优势与亮点").toUtf8()));
        QVERIFY(!report->findChild<QPushButton*>("integratedOpen"));
        // Qt returns false when the local-file URL handler cannot accept the open.
        // Exercise this branch on a verified saved file without changing Windows associations.
        QDesktopServices::setUrlHandler("file",this,"missingReportHandler");
        report->findChild<QPushButton*>("integratedGenerate")->click();
        QCOMPARE(report->findChild<QLabel*>("integratedReportStatus")->text(),QStringLiteral("请重新尝试"));
        QVERIFY(report->findChild<QPushButton*>("integratedRetryLocation")->isVisible());
        QVERIFY(QFileInfo(path).size()>0);
        QCOMPARE(opened.size(),2);
        QDesktopServices::setUrlHandler("file",this,"capture");
        report->findChild<QPushButton*>("integratedGenerate")->click();
        QCOMPARE(opened.size(),3);QCOMPARE(opened.last().toLocalFile(),path);
        QSaveFile evidence(QDir(output).filePath("native-word-result.json"));QVERIFY(evidence.open(QIODevice::WriteOnly));
        evidence.write(QJsonDocument(QJsonObject{{"passed",true},{"source",QString::fromLocal8Bit(qgetenv("SYY_ACCEPTANCE_SOURCE"))},{"package",root},{"docx",path},{"financialInput",pdfInput?"pdf":"xlsx"},{"chapters",9},{"images",expectedImages},{"tables",xml.count("<w:tbl>")},{"uiStatus",status},{"screenshots",0},{"method","Same-source native MainWindow/ReportCenterPage; package inputs/runtime; actual Edge; image count checked against this export's frozen HTML"}}).toJson());QVERIFY(evidence.commit());
        QDesktopServices::unsetUrlHandler("file");
    }
};
int main(int argc,char** argv){
    if(IntegratedWordRenderer::IsWorker(argc,argv)){QCoreApplication worker(argc,argv);return IntegratedWordRenderer::RunWorker();}
    QApplication application(argc,argv);WordAcceptance test;
    return QTest::qExec(&test,argc,argv);
}
#include "report-center-word-acceptance.moc"
