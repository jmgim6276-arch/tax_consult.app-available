#include <QtTest>
#include <QComboBox>
#include <QCryptographicHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLineEdit>
#include <QListWidget>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QTextDocument>
#include "dialogs/qgqdlg.h"
#include "dialogs/calculatordialogsession.h"
#include "dialogs/calculatorcontroller.h"
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "workauthorization.h"

namespace {
void Edit(QGQDlg& dialog, const char* name, const QString& text) { dialog.findChild<QLineEdit*>(name)->setText(text); }
void Amounts(QGQDlg& dialog, const QString& price = "150000", const QString& cost = "50000", const QString& share = "10") {
    Edit(dialog, "price", price); Edit(dialog, "cost", cost); Edit(dialog, "share", share);
}
QPushButton* Calculate(QGQDlg& dialog) { return dialog.findChild<QPushButton*>("calculatorCalculate_equity-income"); }
SmartTaxRequest Request(const QJsonObject& values) {
    SmartTaxRequest request; request.scenarioId = "equity-income";
    for (auto it = values.begin(); it != values.end(); ++it) request.values[it.key()] = it.value().toDouble();
    return request;
}
}

class EquityIncomeDialogTests : public QObject
{
    Q_OBJECT
private slots:
    void dialogsCreatedOnDemand() {
        WorkAuthorization authorization;
        MainWindow window(nullptr, &authorization); window.show();
        auto workspace = window.findChild<SmartTaxWorkspace*>(); QVERIFY(workspace);
        QVERIFY(window.findChildren<QDialog*>(QString(), Qt::FindDirectChildrenOnly).isEmpty());
        QVERIFY(QMetaObject::invokeMethod(workspace, "CalculatorDialogRequested", Q_ARG(QString, QString("qgq"))));
        QVERIFY(window.findChildren<QDialog*>(QString(), Qt::FindDirectChildrenOnly).isEmpty());
        authorization.Grant({"smart-tax"}, 60000);
        const QMap<QString, QString> classes = {{"qgzch", "QGZCHDlg"}, {"qlwbc", "QLWBCDlg"},
            {"qgth", "QGTHDlg"}, {"qkpjs", "QKPJSDlg"}, {"qgq", "QGQDlg"}};
        int count = 0;
        for (auto it = classes.constBegin(); it != classes.constEnd(); ++it) {
            QVERIFY(QMetaObject::invokeMethod(workspace, "CalculatorDialogRequested", Q_ARG(QString, it.key())));
            const auto dialogs = window.findChildren<QDialog*>(QString(), Qt::FindDirectChildrenOnly);
            QCOMPARE(dialogs.size(), ++count);
            QDialog* opened = nullptr;
            for (auto dialog : dialogs) if (dialog->isVisible()) opened = dialog;
            QVERIFY(opened); QCOMPARE(QString(opened->metaObject()->className()), it.value());
            opened->close();
            QVERIFY(QMetaObject::invokeMethod(workspace, "CalculatorDialogRequested", Q_ARG(QString, it.key())));
            QVERIFY(opened->isVisible());
            QCOMPARE(window.findChildren<QDialog*>(QString(), Qt::FindDirectChildrenOnly).size(), count);
            opened->close();
        }
        auto equity = window.findChild<QGQDlg*>(); QVERIFY(equity);
        QVERIFY(QMetaObject::invokeMethod(workspace, "CalculatorDialogRequested", Q_ARG(QString, QString("dividend"))));
        QVERIFY(equity->isVisible()); QCOMPARE(equity->findChild<QTabWidget*>()->currentIndex(), 1);
        QCOMPARE(window.findChildren<QDialog*>(QString(), Qt::FindDirectChildrenOnly).size(), 5);
        equity->close(); authorization.Deny();
        QVERIFY(QMetaObject::invokeMethod(workspace, "CalculatorDialogRequested", Q_ARG(QString, QString("qgq"))));
        QVERIFY(!equity->isVisible());
    }

    void originalOracle() {
        QFile file(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json")); QVERIFY(file.open(QIODevice::ReadOnly));
        const auto cases = QJsonDocument::fromJson(file.readAll()).array();
        int checked = 0;
        QSet<int> investors, modes;
        for (const auto& item : cases) {
            const auto object = item.toObject();
            if (object["scenario"] != "equity-income") continue;
            const auto request = Request(object["input"].toObject());
            const auto result = SmartTaxEngine::Calculate(request); QVERIFY2(result.ok, qPrintable(result.error));
            const QString narrative = result.detailHtml.mid(result.detailHtml.indexOf(QStringLiteral("<h3>原版计算过程与说明</h3>")));
            const int start = narrative.indexOf("'>") + 2;
            const QString text = narrative.mid(start, narrative.size() - start - 6);
            QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(text.toUtf8(), QCryptographicHash::Sha256).toHex()), object["sha256"].toString());
            investors.insert(int(request.values["investor"])); modes.insert(int(request.values["mode"])); ++checked;
        }
        QVERIFY(checked > 30); QCOMPARE(investors.size(), 4); QCOMPARE(modes.size(), 2);
        qInfo("Verified %d original equity dialogue outputs without changing golden data", checked);
    }

    void mappingOutputAndSave() {
        QGQDlg dialog; dialog.show(); auto session = dialog.Session();
        Amounts(dialog); Edit(dialog, "seller", QStringLiteral("合成甲方 <测试> &")); Edit(dialog, "buyer", QStringLiteral("合成乙方"));
        dialog.findChild<QComboBox*>("relationship")->setCurrentIndex(2);
        QCOMPARE(session->Values("equity-income")["gross"], 100000.0);
        QSignalSpy shown(session, SIGNAL(CalculationShown(QString)));
        Calculate(dialog)->click(); Calculate(dialog)->click(); QTRY_COMPARE(shown.count(), 1);
        const QString html = session->ResultHtml("equity-income");
        QVERIFY(html.contains(QStringLiteral("合成甲方 &lt;测试&gt; &amp;")));
        QVERIFY(html.contains(QStringLiteral("10%")) && html.contains(QStringLiteral("不再重复乘算")));
        QVERIFY(html.contains(QStringLiteral("有关联关系")));
        SmartTaxRequest expected; expected.scenarioId = "equity-income"; expected.values = session->Values("equity-income");
        const auto result = SmartTaxEngine::Calculate(expected); QVERIFY(result.ok); QVERIFY(html.contains(result.detailHtml));
        dialog.findChild<QPushButton*>("calculatorShowAll_equity-income")->click();
        auto output = dialog.findChild<QPlainTextEdit*>("calculatorOutput_equity-income");
        QTextDocument plain; plain.setHtml(html); QCOMPARE(output->toPlainText(), plain.toPlainText());
        QCOMPARE(output->font().pixelSize(), 13);
        QTemporaryDir directory; QString error;
        QVERIFY(session->SaveResult("equity-income", directory.filePath(QStringLiteral("股权测算.html")), error));
        QFile saved(directory.filePath(QStringLiteral("股权测算.html"))); QVERIFY(saved.open(QIODevice::ReadOnly)); QCOMPARE(saved.readAll(), html.toUtf8());
        Edit(dialog, "share", "25"); QVERIFY(session->ResultHtml("equity-income").isEmpty());
        QCOMPARE(session->Values("equity-income")["gross"], 100000.0);
        Calculate(dialog)->click(); QTRY_COMPARE(shown.count(), 2);
        Edit(dialog, "buyer", QStringLiteral("另一合成受让方")); QVERIFY(session->ResultHtml("equity-income").isEmpty());
    }

    void validationAndModes() {
        QGQDlg dialog; dialog.show(); auto session = dialog.Session();
        QSignalSpy shown(session, SIGNAL(CalculationShown(QString)));
        for (const QString price : {QString(), QString("abc"), QString("-1"), QString("0"), QString("50000"), QString("49999.99"), QString("50000.001")}) {
            Amounts(dialog, price); Calculate(dialog)->click(); QTest::qWait(10); QCOMPARE(shown.count(), 0); QVERIFY(session->ResultHtml("equity-income").isEmpty());
        }
        for (const QString share : {QString(), QString("0"), QString("-1"), QString("100.01")}) {
            Amounts(dialog, "50000.01", "50000", share); Calculate(dialog)->click(); QTest::qWait(10); QCOMPARE(shown.count(), 0);
        }
        Amounts(dialog, "50000.01", "50000", "100"); QCOMPARE(session->Values("equity-income")["gross"], 0.01);
        Calculate(dialog)->click(); QTRY_COMPARE(shown.count(), 1);
        session->SetValues("equity-income", {{"investor", 1}, {"target", 2}});
        Calculate(dialog)->click(); QTRY_VERIFY(!dialog.findChildren<CalculatorController*>().first()->IsBusy());
        QCOMPARE(shown.count(), 1); QVERIFY(session->ResultHtml("equity-income").isEmpty());
        session->SetValues("equity-income", {{"target", 0}, {"incomeRate", 25}});
        Calculate(dialog)->click(); QTRY_COMPARE(shown.count(), 2);
        auto mode = dialog.findChild<QComboBox*>("calculatorInput_equity-income_mode");
        mode->setCurrentIndex(0); QVERIFY(dialog.findChild<QWidget*>("transferDetails")->isHidden());
        session->SetValues("equity-income", {{"gross", 80000}}); Calculate(dialog)->click(); QTRY_COMPARE(shown.count(), 3);
        QVERIFY(!session->ResultHtml("equity-income").contains(QStringLiteral("转让方：")));
        mode->setCurrentIndex(1); QCOMPARE(session->Values("equity-income")["gross"], 0.01);
        mode->setCurrentIndex(0); QCOMPARE(session->Values("equity-income")["gross"], 80000.0);
        session->Activate("dividend"); session->SetValues("dividend", {{"gross", 10000}});
        dialog.findChild<QPushButton*>("calculatorCalculate_dividend")->click(); QTRY_COMPARE(shown.count(), 4);
        QVERIFY(session->ResultHtml("dividend").contains("2000.00"));
    }

    void lifecycleAuthorizationAndCard() {
        MainWindow window; window.show(); window.findChild<QListWidget*>("moduleList")->setCurrentRow(0);
        auto entry = window.findChild<QPushButton*>("smartTaxCategory_equity-income"); QVERIFY(entry);
        entry->click(); auto dialog = window.findChild<QGQDlg*>(); QVERIFY(dialog && dialog->isVisible());
        QCOMPARE(window.findChildren<QGQDlg*>().size(), 1); entry->click(); QCOMPARE(window.findChildren<QGQDlg*>().size(), 1);
        auto session = dialog->Session(); Amounts(*dialog);
        QSignalSpy shown(session, SIGNAL(CalculationShown(QString)));
        Calculate(*dialog)->click(); dialog->reject(); QTest::qWait(100); QCOMPARE(shown.count(), 0);
        entry->click(); QVERIFY(dialog->isVisible()); QCOMPARE(session->Values("equity-income")["gross"], 100000.0);
        Calculate(*dialog)->click(); Edit(*dialog, "seller", QStringLiteral("变更后的合成转让方")); QTest::qWait(100);
        QCOMPARE(shown.count(), 0); QVERIFY(session->ResultHtml("equity-income").isEmpty());
        Calculate(*dialog)->click(); QTRY_COMPARE(shown.count(), 1);
        WorkAuthorization authorization; authorization.Grant({"smart-tax"}, 10000); dialog->SetAuthorization(&authorization);
        Edit(*dialog, "buyer", "synthetic buyer"); Calculate(*dialog)->click(); authorization.Deny();
        QTest::qWait(200); QCOMPARE(shown.count(), 1);
        QVERIFY(session->ResultHtml("equity-income").isEmpty()); QVERIFY(dialog->findChild<QLineEdit*>("seller")->text().isEmpty());
        QVERIFY(dialog->findChild<QLineEdit*>("buyer")->text().isEmpty()); QVERIFY(dialog->findChild<QLineEdit*>("price")->text().isEmpty());
        dialog->SetAuthorization(nullptr);
        dialog->close(); window.findChild<QLineEdit*>("smartTaxSearch")->setText(QStringLiteral("个人股东分红"));
        entry->click(); QVERIFY(dialog->isVisible());
        QCOMPARE(dialog->findChild<QTabWidget*>()->currentIndex(), 1);
    }
};
QTEST_MAIN(EquityIncomeDialogTests)
#include "equity-income-dialog-test.moc"
