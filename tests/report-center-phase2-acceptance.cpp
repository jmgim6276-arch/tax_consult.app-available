#include <QtTest>
#include <QDesktopServices>
#include <QUrl>
#include "mainwindow.h"
#include "reportcenterpage.h"

class AcceptanceReportCenter : public QObject {
    Q_OBJECT
    QList<QUrl> opened;
public slots:
    void capture(const QUrl& url){opened<<url;}
private slots:
    void completePackageInputsToEightChapterReport(){
        const QString root=QString::fromLocal8Bit(qgetenv("SYY_ACCEPTANCE_PACKAGE_ROOT"));
        const QString output=QString::fromLocal8Bit(qgetenv("SYY_ACCEPTANCE_OUTPUT"));QVERIFY(!root.isEmpty()&&!output.isEmpty());
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
        QDesktopServices::setUrlHandler("file",this,"capture");
        MainWindow window;window.show();
        QPushButton* navigation=nullptr;for(auto* button:window.findChildren<QPushButton*>("secondaryNavigation"))if(button->text()==QStringLiteral("报告中心"))navigation=button;
        QVERIFY(navigation);navigation->click();auto* report=static_cast<ReportCenterPage*>(window.findChild<QWidget*>("reportCenterPage"));QVERIFY(report);report->SetOutputDirectory(output);
        const QDir samples(QDir(root).filePath(QStringLiteral("匿名测试资料")));
        const QMap<QString,QString> names{{"integrated-financial",QStringLiteral("财报.xlsx")},{"integrated-purchase",QStringLiteral("进项.xlsx")},{"integrated-sales",QStringLiteral("销项.xlsx")}};
        for(auto* slot:report->findChildren<FileSlotWidget*>())if(names.contains(slot->RequirementId())){const QString file=samples.filePath(names.value(slot->RequirementId()));QVERIFY(QFileInfo::exists(file));slot->SetFilePath(file);}
        AnalysisParameters parameters;parameters.industry="manufacturing";parameters.taxpayerType="general";parameters.enterpriseSize="small-micro";parameters.region="urban";
        report->findChild<AnalysisParametersWidget*>("integratedParameters")->SetParameters(parameters);
        auto* theme=report->findChild<QComboBox*>("integratedTheme");theme->setCurrentIndex(theme->findData("simple"));
        report->findChild<QGroupBox*>("integratedEquity")->setChecked(true);auto* owners=report->findChild<QTableWidget*>("integratedShareholders");
        static_cast<QDoubleSpinBox*>(owners->cellWidget(0,1))->setValue(60);static_cast<QDoubleSpinBox*>(owners->cellWidget(1,1))->setValue(40);
        report->findChild<QPushButton*>("integratedGenerate")->click();QElapsedTimer timer;timer.start();
        while(report->property("reportCenterBusy").toBool()&&timer.elapsed()<120000)QTest::qWait(30);
        QVERIFY2(!report->property("reportCenterBusy").toBool(),"UI worker timeout");
        const QString status=report->findChild<QLabel*>("integratedReportStatus")->text();QCOMPARE(opened.size(),1);
        const QString path=opened.first().toLocalFile();QFile html(path);QVERIFY2(html.open(QIODevice::ReadOnly),qPrintable(status));const QString document=QString::fromUtf8(html.readAll());
        QCOMPARE(document.count("data-report-key="),8);QCOMPARE(document.count("data-status='ready'"),8);QVERIFY(!document.contains("data-status='error'"));
        QSaveFile evidence(QDir(output).filePath("native-eight-chapter-result.json"));QVERIFY(evidence.open(QIODevice::WriteOnly));
        evidence.write(QJsonDocument(QJsonObject{{"status","passed"},{"source",QString::fromLocal8Bit(qgetenv("SYY_ACCEPTANCE_SOURCE"))},{"package",root},{"html",path},{"readyChapters",8},{"uiStatus",status},{"screenshots",0},{"method","Same-source native MainWindow/ReportCenterPage test entry; exact package inputs and runtime; application EXE independently health/install checked"}}).toJson());QVERIFY(evidence.commit());
        QDesktopServices::unsetUrlHandler("file");
    }
};
QTEST_MAIN(AcceptanceReportCenter)
#include "report-center-phase2-acceptance.moc"
