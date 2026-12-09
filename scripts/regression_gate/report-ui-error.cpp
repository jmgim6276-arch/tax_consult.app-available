#include <QtTest>
#include <QApplication>
#include <QTemporaryDir>
#include "reportcenterpage.h"

class ReportErrorUi : public QObject {
    Q_OBJECT
private slots:
    void wordPreflightShowsOnlyRetry() {
        QTemporaryDir sandbox;
        QVERIFY(sandbox.isValid());
        const QString blocked = sandbox.filePath("PRIVATE-FINANCIAL-FILENAME");
        QFile file(blocked);
        QVERIFY(file.open(QIODevice::WriteOnly));
        QVERIFY(file.write("not a directory") > 0);
        file.close();

        WorkAuthorization localAuthorization(false);
        ReportCenterPage page(&localAuthorization);
        page.SetOutputDirectory(blocked);
        page.show();
        auto* equity = page.findChild<QCheckBox*>("reportInclude_equity");
        auto* table = page.findChild<QTableWidget*>("integratedShareholders");
        auto* format = page.findChild<QRadioButton*>("integratedFormatWord");
        auto* generate = page.findChild<QPushButton*>("integratedGenerate");
        auto* message = page.findChild<QLabel*>("integratedReportStatus");
        auto* retryLocation = page.findChild<QPushButton*>("integratedRetryLocation");
        QVERIFY(equity && table && format && generate && message && retryLocation);
        equity->setChecked(true);
        QCOMPARE(table->rowCount(), 2);
        auto* first = qobject_cast<QDoubleSpinBox*>(table->cellWidget(0, 1));
        auto* second = qobject_cast<QDoubleSpinBox*>(table->cellWidget(1, 1));
        QVERIFY(first && second);
        first->setValue(60);
        second->setValue(40);
        format->click();
        QTRY_VERIFY_WITH_TIMEOUT(generate->isEnabled(), 10000);
        generate->click();
        QTRY_COMPARE_WITH_TIMEOUT(message->text(), QStringLiteral("请重新尝试"), 15000);
        QVERIFY(retryLocation->isVisible());
        QVERIFY(!page.property("reportCenterBusy").toBool());
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.readAll(), QByteArray("not a directory"));
    }
};
QTEST_MAIN(ReportErrorUi)
#include "report-ui-error.moc"
