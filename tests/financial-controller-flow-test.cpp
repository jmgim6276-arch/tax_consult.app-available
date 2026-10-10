#include "mainwindow.h"
#include "analysisworkspace.h"
#include "analysisresultwidget.h"
#include "businessanalysiscontroller.h"
#include "legacybusinessanalysisadapter.h"
#include "fileslotwidget.h"
#include <QApplication>
#include <QFileInfo>
#include <QFrame>
#include <QListWidget>
#include <QPushButton>
#include <QRadioButton>
#include <QSettings>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>

class FinancialControllerFlowTest : public QObject
{
    Q_OBJECT
private slots:
    void realWorkbookThroughQueuedController()
    {
        const QString workbook = QString::fromLocal8Bit(qgetenv("SYY_FINANCIAL_TEST_WORKBOOK"));
        QVERIFY(QFileInfo(workbook).isFile());
        QVERIFY(QFileInfo(QString::fromLocal8Bit(qgetenv("SYY_EXCEL_PARSER_PATH"))).isFile());
        QTemporaryDir settings;
        QSettings::setDefaultFormat(QSettings::IniFormat);
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, settings.path());
        MainWindow window;
        BusinessAnalysisController controller(&window, new LegacyBusinessAnalysisAdapter);
        QListWidget* navigation = window.findChild<QListWidget*>("moduleList");
        QVERIFY(navigation);
        for (int index = 0; index < navigation->count(); ++index)
            if (navigation->item(index)->data(Qt::UserRole).toString() == QStringLiteral("financial-statements"))
                navigation->setCurrentRow(index);
        AnalysisWorkspace* finance = nullptr;
        for (AnalysisWorkspace* candidate : window.findChildren<AnalysisWorkspace*>())
            if (candidate->ModuleId() == QStringLiteral("financial-statements")) finance = candidate;
        QVERIFY(finance);
        QSignalSpy validations(finance, &AnalysisWorkspace::ValidationRequested);
        QSignalSpy reviews(finance, &AnalysisWorkspace::ReviewRequested);
        QSignalSpy exports(finance, &AnalysisWorkspace::ExportRequested);
        QPushButton* analyze = finance->findChild<QPushButton*>("primaryButton");
        finance->findChildren<FileSlotWidget*>().first()->SetFilePath(workbook);
        QTRY_VERIFY(analyze->isEnabled());
        QCOMPARE(validations.count(), 1);
        QCOMPARE(reviews.count(), 0);
        const QList<QFrame*> cards = finance->findChild<QFrame*>("financialOverview")
            ->findChildren<QFrame*>("financialOverviewCard");
        QCOMPARE(cards.size(), 8);
        QVERIFY(cards.first()->property("hasValue").toBool());
        QCOMPARE(cards.first()->property("targetValue").toDouble(), 9.0);
        QCOMPARE(cards.at(4)->property("targetValue").toDouble(), 1.84);
        const QList<QRadioButton*> choices = finance->findChildren<QRadioButton*>();
        for (QRadioButton* choice : choices)
            if (choice->text() == QStringLiteral("制造业")) choice->click();
        QCOMPARE(finance->SelectedParameters().industry, QStringLiteral("manufacturing"));
        QCOMPARE(validations.count(), 1);
        QCOMPARE(cards.first()->property("targetValue").toDouble(), 9.0);
        analyze->click();
        analyze->click();
        AnalysisResultWidget* result = finance->findChild<AnalysisResultWidget*>();
        QTRY_VERIFY(!result->isHidden());
        QCOMPARE(reviews.count(), 1);
        QCOMPARE(exports.count(), 0);
        QCOMPARE(cards.first()->property("targetValue").toDouble(), 9.0);
        result->findChild<QPushButton*>("financialReportBack")->click();
        analyze->click();
        QCOMPARE(reviews.count(), 1);
        QVERIFY(!result->isHidden());
    }
};

int main(int argc, char** argv)
{
    QApplication application(argc, argv);
    application.setOrganizationName("CaishuiTests");
    application.setApplicationName("FinancialQueuedController");
    FinancialControllerFlowTest test;
    return QTest::qExec(&test, argc, argv);
}
#include "financial-controller-flow-test.moc"
