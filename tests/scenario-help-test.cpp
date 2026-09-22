#include <QtTest>
#include <QTextBrowser>
#include <QPushButton>
#include <QToolButton>
#include <QLineEdit>
#include <QScrollBar>
#include <QClipboard>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "dialogs/scenariohelpdialog.h"
#include "dialogs/qlwbcdlg.h"
#include "dialogs/qgzchdlg.h"
#include "dialogs/calculatordialogsession.h"
#include "smarttaxworkspace.h"
#include "readingview.h"
static SmartTaxScenario Scenario(const QString& id) {for(const auto& s:SmartTaxEngine::Scenarios())if(s.id==id)return s;return SmartTaxScenario();}
class ScenarioHelpTest : public QObject {
    Q_OBJECT
private slots:
    void metadataAndOriginalText() {
        QFile file(":/smart-tax/source-help.json");QVERIFY(file.open(QIODevice::ReadOnly));auto tips=QJsonDocument::fromJson(file.readAll()).object();
        for(const auto& scenario:SmartTaxEngine::Scenarios()){
            const auto html=ScenarioHelpDialog::Html(scenario);QVERIFY(html.contains(scenario.title.toHtmlEscaped()));
            for(const auto& f:scenario.fields)QVERIFY(html.contains("name='field-"+f.id+"'"));
            for(const auto& f:scenario.recordColumns)QVERIFY(html.contains("name='record-"+f.id+"'"));
            QVERIFY(html.contains(QStringLiteral("历史对照")));QVERIFY(html.contains(scenario.basis.toHtmlEscaped()));
        }
        const auto html=ScenarioHelpDialog::Html(Scenario("labor-payments"));
        for(const auto& paragraph:tips["qlwbcdlg"].toArray())QVERIFY(html.contains(paragraph.toString().toHtmlEscaped().replace('\n',"<br>")));
    }
    void readerStateAndGeometry() {
        ScenarioHelpDialog dialog(Scenario("annual-planning"));dialog.Open();
        auto browser=dialog.findChild<QTextBrowser*>("scenarioHelpText");auto reader=dialog.findChild<ReadingView*>();const auto text=browser->toPlainText();
        reader->SetZoomPercent(140);dialog.findChild<QToolButton*>("readingFind")->click();auto query=dialog.findChild<QLineEdit*>("readingQuery");query->setText(QStringLiteral("金额"));QVERIFY(!browser->extraSelections().isEmpty());
        dialog.findChild<QPushButton*>("scenarioHelpCopy")->click();QCOMPARE(QApplication::clipboard()->text(),text);
        QTest::qWait(50);browser->verticalScrollBar()->setValue(browser->verticalScrollBar()->maximum()/2);const int position=browser->verticalScrollBar()->value();QVERIFY(position>0);
        dialog.hide();dialog.Open();QTest::qWait(50);QCOMPARE(browser->verticalScrollBar()->value(),position);QCOMPARE(query->text(),QStringLiteral("金额"));QCOMPARE(reader->ZoomPercent(),140);QCOMPARE(browser->toPlainText(),text);
        reader->SetZoomPercent(100);
        for(const QSize size:{QSize(900,680),QSize(640,480)}){dialog.resize(size);QTest::qWait(50);QCOMPARE(dialog.size(),size);QVERIFY(dialog.rect().contains(dialog.findChild<QPushButton*>("scenarioHelpCopy")->mapTo(&dialog,QPoint())));QDir().mkpath("capture");QVERIFY(dialog.grab().save(QString("capture/scenario-help-%1.png").arg(size.width())));}
        dialog.Open("original");QTest::qWait(50);QVERIFY(browser->verticalScrollBar()->value()>0);
    }
    void workspaceKeepsInputAndResult() {
        SmartTaxWorkspace workspace;workspace.resize(1200,800);workspace.show();QVERIFY(workspace.OpenScenario("salary"));
        workspace.findChild<QLineEdit*>("smartTaxInput_salary")->setText("12000");workspace.findChild<QPushButton*>("primaryButton")->click();QTRY_VERIFY(!workspace.ResultHtml().isEmpty());const auto result=workspace.ResultHtml();
        workspace.findChild<QToolButton*>("smartTaxFieldHelp_salary")->click();auto help=workspace.findChild<ScenarioHelpDialog*>("scenarioHelp_salary");QVERIFY(help && help->isVisible());help->hide();
        QCOMPARE(workspace.findChild<QLineEdit*>("smartTaxInput_salary")->text(),QString("12000"));QCOMPARE(workspace.ResultHtml(),result);
        workspace.findChild<QPushButton*>("smartTaxSourceHelp")->click();QCOMPARE(workspace.findChild<ScenarioHelpDialog*>("scenarioHelp_salary"),help);help->hide();
        QVERIFY(workspace.OpenScenario("monthly-payroll"));workspace.findChild<QPushButton*>("smartTaxRecordHelp")->click();QVERIFY(workspace.findChild<ScenarioHelpDialog*>("scenarioHelp_monthly-payroll")->isVisible());
    }
    void legacyDialogEntries() {
        QLWBCDlg labor;labor.show();auto session=labor.Session();session->Activate("labor-payments");session->SetValues("labor-payments",{{"gross",50000},{"payments",2}});
        auto button=labor.findChild<QPushButton*>("calculatorHelp_labor-payments");QVERIFY(button);button->click();auto help=labor.findChild<ScenarioHelpDialog*>("scenarioHelp_labor-payments");QVERIFY(help && help->isVisible());help->hide();QCOMPARE(session->Values("labor-payments")["gross"],50000.0);
        labor.findChild<QToolButton*>("calculatorFieldHelp_labor-payments_gross")->click();QVERIFY(help->isVisible());help->hide();
        QGZCHDlg wage;wage.show();wage.resize(740,600);QTest::qWait(50);QCOMPARE(wage.size(),QSize(740,600));wage.findChild<QPushButton*>("calculatorHelp_annual-planning")->click();QVERIFY(wage.findChild<ScenarioHelpDialog*>("scenarioHelp_annual-planning")->isVisible());
    }
};
QTEST_MAIN(ScenarioHelpTest)
#include "scenario-help-test.moc"
