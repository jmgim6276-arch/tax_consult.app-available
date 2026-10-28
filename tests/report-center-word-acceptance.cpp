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
    void nativeInputsToEightChapterWord(){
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
        auto* batch=static_cast<ReportBatchPanel*>(report->findChild<QWidget*>("reportBatchPanel"));QVERIFY(batch);batch->ImportSources(paths);
        QElapsedTimer importTimer;importTimer.start();while(batch->Busy()&&importTimer.elapsed()<180000)QTest::qWait(30);
        QVERIFY2(batch->Ready(),qPrintable(report->findChild<QLabel*>("reportImportStatus")->text()));
        AnalysisParameters parameters;parameters.industry="manufacturing";parameters.taxpayerType="general";parameters.enterpriseSize="small-micro";parameters.region="urban";
        report->findChild<AnalysisParametersWidget*>("integratedParameters")->SetParameters(parameters);
        auto* theme=report->findChild<QComboBox*>("integratedTheme");theme->setCurrentIndex(theme->findData("simple"));
        QVERIFY(!report->findChild<QComboBox*>("integratedFormat"));
        report->findChild<QGroupBox*>("integratedEquity")->setChecked(true);auto* owners=report->findChild<QTableWidget*>("integratedShareholders");
        static_cast<QDoubleSpinBox*>(owners->cellWidget(0,1))->setValue(60);static_cast<QDoubleSpinBox*>(owners->cellWidget(1,1))->setValue(40);
        report->findChild<QPushButton*>("integratedGenerate")->click();QElapsedTimer htmlTimer;htmlTimer.start();
        while(htmlTimer.elapsed()<180000){QTest::qWait(30);
            if(auto* confirmation=window.findChild<QMessageBox*>("integratedPeriodConfirmation"))if(confirmation->isVisible())confirmation->done(QMessageBox::Yes);
            if(!report->property("reportCenterBusy").toBool()&&!window.findChild<QMessageBox*>("integratedPeriodConfirmation"))break;}
        QCOMPARE(opened.size(),1);QVERIFY(opened.first().toLocalFile().endsWith(".html"));
        QFile html(opened.first().toLocalFile());QVERIFY(html.open(QIODevice::ReadOnly));const QByteArray htmlBytes=html.readAll();
        QCOMPARE(htmlBytes.count("data-report-key="),8);QVERIFY(htmlBytes.contains(QStringLiteral("购买方名称").toUtf8()));
        QVERIFY(!htmlBytes.contains(QStringLiteral("原行列范围").toUtf8()));
        QString frozenWordHtml;QJsonArray frozenAppendix;
        report->findChild<QPushButton*>("integratedGenerateWord")->click();QElapsedTimer timer;timer.start();
        while(timer.elapsed()<180000){
            QTest::qWait(30);
            for(auto* thread:report->findChildren<QThread*>())if(auto* job=dynamic_cast<IntegratedReportTask*>(thread))if(job->publishing&&!job->draft.document.isEmpty()){
                frozenWordHtml=job->draft.document;for(const auto& section:job->draft.sections)if(section.id=="appendix")frozenAppendix=section.nativeWordBlocks;
            }
            if(auto* confirmation=window.findChild<QMessageBox*>("integratedPeriodConfirmation"))if(confirmation->isVisible())confirmation->done(QMessageBox::Yes);
            if(!report->property("reportCenterBusy").toBool()&&!window.findChild<QMessageBox*>("integratedPeriodConfirmation"))break;
        }
        QVERIFY2(!report->property("reportCenterBusy").toBool(),"UI worker timeout");
        const QString status=report->findChild<QLabel*>("integratedReportStatus")->text();QVERIFY2(opened.size()==2,qPrintable(status));
        const QString path=opened.last().toLocalFile();QVERIFY(path.endsWith(".docx"));QZipReader zip(path);const QByteArray xml=zip.fileData("word/document.xml");
        QVERIFY(xml.contains(" TOC "));QCOMPARE(xml.count("w:pStyle w:val=\"Heading1\""),8);
        // Legacy tax variants select different chart layouts. Compare against
        // this export's frozen source, never an earlier generation's count.
        QVERIFY(!frozenWordHtml.isEmpty());QByteArray reference;QString referenceError;QJsonObject snapshot;
        QVERIFY2(IntegratedWordRenderer::Build(frozenWordHtml,reference,referenceError,[]{return true;},nullptr,&snapshot,&frozenAppendix),qPrintable(referenceError));
        int expectedImages=0;for(const auto& section:snapshot.value("sections").toArray())for(const auto& block:section.toObject().value("blocks").toArray())if(block.toObject().value("kind").toString()=="image")++expectedImages;
        QCOMPARE(xml.count("<w:drawing>"),expectedImages);QVERIFY(expectedImages>0);
        QFile frozen(QDir(output).filePath("frozen-word-source.html"));QVERIFY(frozen.open(QIODevice::WriteOnly));frozen.write(frozenWordHtml.toUtf8());frozen.close();
        int expectedSourceTables=0;for(const auto& block:frozenAppendix)if(block.toObject().value("kind").toString()=="table")++expectedSourceTables;
        const int appendixStart=xml.lastIndexOf("<w:pStyle w:val=\"Heading1\"");QVERIFY(appendixStart>=0);
        QCOMPARE(xml.mid(appendixStart).count("<w:tbl>"),expectedSourceTables); // No horizontal duplication.
        if(!pdfInput)QCOMPARE(expectedSourceTables,4);
        QList<int> tableColumns;QXmlStreamReader reader(xml);int columns=0;
        while(!reader.atEnd()){reader.readNext();if(reader.isStartElement()&&reader.name()=="tbl")columns=0;
            if(reader.isStartElement()&&reader.name()=="gridCol")++columns;
            if(reader.isEndElement()&&reader.name()=="tbl")tableColumns<<columns;}
        QVERIFY(!reader.hasError());QVERIFY(tableColumns.size()>=4);
        QCOMPARE(tableColumns[tableColumns.size()-1],11);QCOMPARE(tableColumns[tableColumns.size()-2],11);
        QVERIFY(xml.contains(QStringLiteral("附件").toUtf8()));QVERIFY(xml.contains(QStringLiteral("经营优势与亮点").toUtf8()));
        QVERIFY(!report->findChild<QPushButton*>("integratedOpen"));
        QSaveFile evidence(QDir(output).filePath("native-word-result.json"));QVERIFY(evidence.open(QIODevice::WriteOnly));
        evidence.write(QJsonDocument(QJsonObject{{"passed",true},{"source",QString::fromLocal8Bit(qgetenv("SYY_ACCEPTANCE_SOURCE"))},{"package",root},{"docx",path},{"financialInput",pdfInput?"pdf":"xlsx"},{"chapters",8},{"images",expectedImages},{"tables",xml.count("<w:tbl>")},{"uiStatus",status},{"screenshots",0},{"method","Same-source native MainWindow/ReportCenterPage; package inputs/runtime; actual Edge; image count checked against this export's frozen HTML"}}).toJson());QVERIFY(evidence.commit());
        QDesktopServices::unsetUrlHandler("file");
    }
};
QTEST_MAIN(WordAcceptance)
#include "report-center-word-acceptance.moc"
