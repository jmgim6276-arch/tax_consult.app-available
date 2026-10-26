#include <QtTest>
#include <QDesktopServices>
#include <QUrl>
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
        MainWindow window;window.show();
        QPushButton* navigation=nullptr;for(auto* button:window.findChildren<QPushButton*>("secondaryNavigation"))if(button->text()==QStringLiteral("报告中心"))navigation=button;
        QVERIFY(navigation);navigation->click();auto* report=static_cast<ReportCenterPage*>(window.findChild<QWidget*>("reportCenterPage"));QVERIFY(report);report->SetOutputDirectory(output);
        const QDir samples(QDir(root).filePath(QStringLiteral("匿名测试资料")));
        const bool pdfInput=qgetenv("SYY_WORD_INPUT_PDF")=="1";
        const QMap<QString,QString> names{{"integrated-financial",pdfInput?QStringLiteral("财报.pdf"):QStringLiteral("财报.xlsx")},{"integrated-purchase",QStringLiteral("进项.xlsx")},{"integrated-sales",QStringLiteral("销项.xlsx")}};
        for(auto* slot:report->findChildren<FileSlotWidget*>())if(names.contains(slot->RequirementId())){const QString path=samples.filePath(names.value(slot->RequirementId()));QVERIFY(QFileInfo::exists(path));slot->SetFilePath(path);}
        AnalysisParameters parameters;parameters.industry="manufacturing";parameters.taxpayerType="general";parameters.enterpriseSize="small-micro";parameters.region="urban";
        report->findChild<AnalysisParametersWidget*>("integratedParameters")->SetParameters(parameters);
        auto* theme=report->findChild<QComboBox*>("integratedTheme");theme->setCurrentIndex(theme->findData("simple"));
        auto* format=report->findChild<QComboBox*>("integratedFormat");QCOMPARE(format->currentData().toString(),QString("html"));format->setCurrentIndex(format->findData("docx"));
        report->findChild<QGroupBox*>("integratedEquity")->setChecked(true);auto* owners=report->findChild<QTableWidget*>("integratedShareholders");
        static_cast<QDoubleSpinBox*>(owners->cellWidget(0,1))->setValue(60);static_cast<QDoubleSpinBox*>(owners->cellWidget(1,1))->setValue(40);
        report->findChild<QPushButton*>("integratedGenerate")->click();QElapsedTimer timer;timer.start();
        while(timer.elapsed()<180000){
            QTest::qWait(30);
            if(auto* confirmation=window.findChild<QMessageBox*>("integratedPeriodConfirmation"))if(confirmation->isVisible())confirmation->done(QMessageBox::Yes);
            if(!report->property("reportCenterBusy").toBool()&&!window.findChild<QMessageBox*>("integratedPeriodConfirmation"))break;
        }
        QVERIFY2(!report->property("reportCenterBusy").toBool(),"UI worker timeout");
        const QString status=report->findChild<QLabel*>("integratedReportStatus")->text();QVERIFY2(opened.size()==1,qPrintable(status));
        const QString path=opened.first().toLocalFile();QVERIFY(path.endsWith(".docx"));QZipReader zip(path);const QByteArray xml=zip.fileData("word/document.xml");
        QVERIFY(xml.contains(" TOC "));QCOMPARE(xml.count("w:pStyle w:val=\"Heading1\""),8);QCOMPARE(xml.count("<w:drawing>"),29);
        QVERIFY(xml.count("<w:tbl>")>=34);QVERIFY(xml.contains(QStringLiteral("附件").toUtf8()));QVERIFY(xml.contains(QStringLiteral("经营优势与亮点").toUtf8()));
        QVERIFY(report->findChild<QPushButton*>("integratedOpen")->isEnabled());
        QSaveFile evidence(QDir(output).filePath("native-word-result.json"));QVERIFY(evidence.open(QIODevice::WriteOnly));
        evidence.write(QJsonDocument(QJsonObject{{"passed",true},{"source",QString::fromLocal8Bit(qgetenv("SYY_ACCEPTANCE_SOURCE"))},{"package",root},{"docx",path},{"financialInput",pdfInput?"pdf":"xlsx"},{"chapters",8},{"images",29},{"tables",xml.count("<w:tbl>")},{"uiStatus",status},{"screenshots",0},{"method","Same-source native MainWindow/ReportCenterPage; package inputs/runtime; real installed Edge and native OOXML"}}).toJson());QVERIFY(evidence.commit());
        QDesktopServices::unsetUrlHandler("file");
    }
};
QTEST_MAIN(WordAcceptance)
#include "report-center-word-acceptance.moc"
