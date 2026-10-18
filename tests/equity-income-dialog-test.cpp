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
#include <QRadioButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QStackedWidget>
#include <QFileDialog>
#include <QScreen>
#include <QTimer>
#include <QVariantAnimation>
#include <QToolButton>
#include <QTabWidget>
#include <QTabBar>
#include <QTextDocument>
#include "dialogs/qgqdlg.h"
#include "dialogs/calculatordialogsession.h"
#include "dialogs/calculatorcontroller.h"
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "workauthorization.h"

namespace {
void Edit(QGQDlg& dialog, const char* name, const QString& text) { dialog.findChild<QLineEdit*>(name)->setText(text); }
void Amounts(QGQDlg& dialog, const QString& gross = "100000") {
    Edit(dialog, "calculatorInput_equity-income_gross", gross);
}
QPushButton* Calculate(QGQDlg& dialog) { return dialog.findChild<QPushButton*>("calculatorCalculate_equity-income"); }
QString VisibleOriginal(const QString& html) {
    QTextDocument document; document.setHtml(html);
    const QString text = document.toPlainText();
    return text.left(text.lastIndexOf(QStringLiteral("\n本次参数（金额：元）"))).split('\n').mid(3).join('\n');
}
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
    void initTestCase() {
        qApp->setStyle("Fusion");
        qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
        QFile style(":/styles/styles.qss"); QVERIFY(style.open(QIODevice::ReadOnly));
        qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
        qInfo() << "Platform" << QGuiApplication::platformName()
                << "DPI" << QGuiApplication::primaryScreen()->logicalDotsPerInch()
                << "DPR" << QGuiApplication::primaryScreen()->devicePixelRatio();
    }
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
            if (it.key() != "qgq") ++count;
            QCOMPARE(dialogs.size(), count);
            QDialog* opened = nullptr;
            for (auto dialog : dialogs) if (dialog->isVisible()) opened = dialog;
            if (it.key() == "qgq") {
                opened = window.findChild<QGQDlg*>();
                QVERIFY(opened && !opened->isWindow());
                QCOMPARE(opened->window(), static_cast<QWidget*>(&window));
            }
            QVERIFY(opened); QCOMPARE(QString(opened->metaObject()->className()), it.value());
            opened->close();
            QVERIFY(QMetaObject::invokeMethod(workspace, "CalculatorDialogRequested", Q_ARG(QString, it.key())));
            QVERIFY(opened->isVisible());
            QCOMPARE(window.findChildren<QDialog*>(QString(), Qt::FindDirectChildrenOnly).size(), count);
            opened->close();
        }
        auto equity = window.findChild<QGQDlg*>(); QVERIFY(equity);
        QVERIFY(QMetaObject::invokeMethod(workspace, "CalculatorDialogRequested", Q_ARG(QString, QString("dividend"))));
        QVERIFY(equity->isVisible()); QCOMPARE(equity->findChild<QTabWidget*>()->count(), 1);
        QCOMPARE(equity->Session()->Values("equity-income")["mode"], 0.0);
        QCOMPARE(window.findChildren<QDialog*>(QString(), Qt::FindDirectChildrenOnly).size(), 4);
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
        Amounts(dialog);
        QVERIFY(!dialog.findChild<QLineEdit*>("price"));
        QVERIFY(!dialog.findChild<QLineEdit*>("cost"));
        QVERIFY(!dialog.findChild<QLineEdit*>("share"));
        QCOMPARE(session->Values("equity-income")["gross"], 100000.0);
        QSignalSpy shown(session, SIGNAL(CalculationShown(QString)));
        Calculate(dialog)->click(); Calculate(dialog)->click(); QTRY_COMPARE(shown.count(), 1);
        const QString html = session->ResultHtml("equity-income");
        QVERIFY(!html.contains(QStringLiteral("转让方：")));
        QVERIFY(!html.contains(QStringLiteral("对应原始实缴投资：")));
        SmartTaxRequest expected; expected.scenarioId = "equity-income"; expected.values = session->Values("equity-income");
        const auto result = SmartTaxEngine::Calculate(expected); QVERIFY(result.ok); QVERIFY(html.contains(result.detailHtml));
        auto output = dialog.findChild<QPlainTextEdit*>("calculatorOutput_equity-income");
        QCOMPARE(output->toPlainText(), VisibleOriginal(html));
        QVERIFY(html.contains(QStringLiteral("本次参数（金额：元）")));
        QVERIFY(!output->toPlainText().contains(QStringLiteral("本次参数")));
        QCOMPARE(output->font().pixelSize(), 16);
        QVERIFY(!dialog.findChild<QPushButton*>("close"));
        QVERIFY(!dialog.findChild<QPushButton*>("sourceInfo_qgqfhzrjsdlg"));
        QVERIFY(!dialog.findChild<QWidget*>("calculatorPage_dividend"));
        QVERIFY(!dialog.findChild<QTabWidget*>()->tabBar()->isVisible());
        for (const QString& removed : {QStringLiteral("股权分红与转让"),
             QStringLiteral("按提供的原版源码恢复各分支；报告内原版表述和适用条件需结合本次业务复核。"),
             QStringLiteral("原版计算过程与说明")}) {
            QVERIFY(html.contains(removed)); QVERIFY(!output->toPlainText().contains(removed));
        }
        auto numeric = output->document()->find(QStringLiteral("20%"));
        QVERIFY(!numeric.isNull()); QCOMPARE(numeric.charFormat().foreground().color(), QColor("#087F5B"));
        QTemporaryDir directory; QString error;
        QVERIFY(session->SaveResult("equity-income", directory.filePath(QStringLiteral("股权测算.html")), error));
        QFile saved(directory.filePath(QStringLiteral("股权测算.html"))); QVERIFY(saved.open(QIODevice::ReadOnly)); QCOMPARE(saved.readAll(), html.toUtf8());
        Amounts(dialog, "25000"); QVERIFY(session->ResultHtml("equity-income").isEmpty());
        QCOMPARE(session->Values("equity-income")["gross"], 25000.0);
        Calculate(dialog)->click(); QTRY_COMPARE(shown.count(), 2);
        session->SetValues("equity-income", {{"investor", 3}}); QVERIFY(session->ResultHtml("equity-income").isEmpty());
        QVERIFY(!session->SaveResult("equity-income", directory.filePath("stale.html"), error));
    }

    void validationAndModes() {
        QGQDlg dialog; dialog.show(); auto session = dialog.Session();
        QSignalSpy shown(session, SIGNAL(CalculationShown(QString)));
        for (const QString gross : {QString(), QString("abc"), QString("-1"), QString("0"), QString("1000000000001"), QString("1e3"), QString("50000.001")}) {
            Amounts(dialog, gross); Calculate(dialog)->click(); QTest::qWait(10); QCOMPARE(shown.count(), 0); QVERIFY(session->ResultHtml("equity-income").isEmpty());
        }
        Amounts(dialog, "0.01"); QCOMPARE(session->Values("equity-income")["gross"], 0.01);
        Calculate(dialog)->click(); QTRY_COMPARE(shown.count(), 1);
        session->SetValues("equity-income", {{"investor", 1}, {"target", 2}});
        Calculate(dialog)->click(); QTRY_VERIFY(!dialog.findChildren<CalculatorController*>().first()->IsBusy());
        QCOMPARE(shown.count(), 1); QVERIFY(session->ResultHtml("equity-income").isEmpty());
        session->SetValues("equity-income", {{"target", 0}, {"incomeRate", 25}});
        Calculate(dialog)->click(); QTRY_COMPARE(shown.count(), 2);
        auto mode = dialog.findChild<QComboBox*>("calculatorInput_equity-income_mode");
        mode->setCurrentIndex(0); QVERIFY(!dialog.findChild<QWidget*>("transferDetails"));
        session->SetValues("equity-income", {{"gross", 80000}}); Calculate(dialog)->click(); QTRY_COMPARE(shown.count(), 3);
        QVERIFY(!session->ResultHtml("equity-income").contains(QStringLiteral("转让方：")));
        mode->setCurrentIndex(1); QCOMPARE(session->Values("equity-income")["gross"], 80000.0);
        mode->setCurrentIndex(0); QCOMPARE(session->Values("equity-income")["gross"], 80000.0);
        QVERIFY(!session->Activate("dividend"));
        session->SetValues("equity-income", {{"gross", 10000}, {"investor", 0}, {"target", 0}});
        Calculate(dialog)->click(); QTRY_COMPARE(shown.count(), 4);
        SmartTaxRequest legacy; legacy.scenarioId = "dividend"; legacy.values = {{"gross", 10000}};
        const auto originalDividend = SmartTaxEngine::Calculate(legacy); QVERIFY(originalDividend.ok);
        auto output = dialog.findChild<QPlainTextEdit*>("calculatorOutput_equity-income");
        for (const auto& row : originalDividend.rows)
            QVERIFY(output->toPlainText().contains(QString::number(row.value, 'g', 15)));
    }

    void referenceChoicesAndCompleteResults() {
        QGQDlg dialog; dialog.resize(1000, 760); dialog.show();
        auto session = dialog.Session();
        QSignalSpy shown(session, SIGNAL(CalculationShown(QString)));
        auto output = dialog.findChild<QPlainTextEdit*>("calculatorOutput_equity-income");
        auto gross = dialog.findChild<QLineEdit*>("calculatorInput_equity-income_gross");
        QVERIFY(!gross->isReadOnly());
        for (auto help : dialog.findChildren<QToolButton*>())
            if (help->objectName().startsWith("calculatorFieldHelp_")) QVERIFY(!help->isVisible());
        for (int investor = 0; investor < 4; ++investor) {
            auto choice = dialog.findChild<QRadioButton*>("calculatorInput_equity-income_investor_choice_" + QString::number(investor));
            QVERIFY(choice && choice->isVisible()); choice->click(); QVERIFY(choice->isChecked());
            QCOMPARE(session->Values("equity-income")["investor"], double(investor));
            auto rate = dialog.findChild<QRadioButton*>("calculatorInput_equity-income_incomeRate_choice_0");
            QCOMPARE(rate->isVisible(), investor == 1);
            for (int mode = 0; mode < 2; ++mode) {
                dialog.findChild<QRadioButton*>("calculatorInput_equity-income_mode_choice_" + QString::number(mode))->click();
                for (int target = 0; target < (investor == 0 ? 3 : 2); ++target) {
                    dialog.findChild<QRadioButton*>("calculatorInput_equity-income_target_choice_" + QString::number(target))->click();
                    Amounts(dialog, "46566"); const int count = shown.count();
                    Calculate(dialog)->click(); QTRY_COMPARE(shown.count(), count + 1);
                    SmartTaxRequest expected; expected.scenarioId = "equity-income"; expected.values = session->Values("equity-income");
                    const auto result = SmartTaxEngine::Calculate(expected); QVERIFY(result.ok);
                    QVERIFY(session->ResultHtml("equity-income").contains(result.detailHtml));
                    QCOMPARE(output->toPlainText(), VisibleOriginal(session->ResultHtml("equity-income")));
                    QCOMPARE(dialog.findChildren<QGQDlg*>().size(), 0);
                    dialog.findChild<QPushButton*>("calculatorClear_equity-income")->click();
                    QVERIFY(output->toPlainText().isEmpty()); QVERIFY(session->ResultHtml("equity-income").isEmpty());
                    QCOMPARE(gross->text(), QString("46566"));
                }
            }
        }
        session->SetValues("equity-income", {{"investor", 1}, {"target", 0}, {"mode", 1}});
        for (int rate = 0; rate < 3; ++rate) {
            auto choice = dialog.findChild<QRadioButton*>("calculatorInput_equity-income_incomeRate_choice_" + QString::number(rate));
            choice->click(); QVERIFY(choice->isChecked());
            QCOMPARE(session->Values("equity-income")["incomeRate"], QList<double>({25, 15, 5}).at(rate));
        }
        auto model = dialog.findChild<QComboBox*>("calculatorInput_equity-income_investor"); model->setCurrentIndex(-1);
        for (int i = 0; i < 4; ++i)
            QVERIFY(!dialog.findChild<QRadioButton*>("calculatorInput_equity-income_investor_choice_" + QString::number(i))->isChecked());
        const int count = shown.count(); Calculate(dialog)->click(); QTest::qWait(20); QCOMPARE(shown.count(), count);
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
        Calculate(*dialog)->click(); Amounts(*dialog, "25000"); QTest::qWait(100);
        QCOMPARE(shown.count(), 0); QVERIFY(session->ResultHtml("equity-income").isEmpty());
        Calculate(*dialog)->click(); QTRY_COMPARE(shown.count(), 1);
        WorkAuthorization authorization; authorization.Grant({"smart-tax"}, 10000); dialog->SetAuthorization(&authorization);
        Amounts(*dialog, "30000"); Calculate(*dialog)->click(); authorization.Deny();
        QTest::qWait(200); QCOMPARE(shown.count(), 1);
        QVERIFY(session->ResultHtml("equity-income").isEmpty());
        QVERIFY(dialog->findChild<QLineEdit*>("calculatorInput_equity-income_gross")->text().isEmpty());
        dialog->SetAuthorization(nullptr);
        dialog->close(); window.findChild<QLineEdit*>("smartTaxSearch")->setText(QStringLiteral("个人股东分红"));
        entry->click(); QVERIFY(dialog->isVisible());
        QCOMPARE(dialog->findChild<QTabWidget*>()->count(), 1);
        QCOMPARE(session->Values("equity-income")["mode"], 0.0);
    }

    void embeddedNavigationAndAnimation() {
        MainWindow window; window.show();
        auto workspace = window.findChild<SmartTaxWorkspace*>();
        auto entry = window.findChild<QPushButton*>("smartTaxCategory_equity-income"); entry->click();
        auto page = window.findChild<QGQDlg*>(); QVERIFY(page && page->isVisible());
        QVERIFY(!page->isWindow()); QCOMPARE(page->window(), static_cast<QWidget*>(&window));
        Amounts(*page, "46566");
        page->findChild<QRadioButton*>("calculatorInput_equity-income_investor_choice_3")->click();
        auto diagram = page->findChild<QWidget*>("equityInvestmentDiagram"); QVERIFY(diagram);
        auto animation = diagram->findChild<QVariantAnimation*>(); QVERIFY(animation);
        QTRY_COMPARE(animation->state(), QAbstractAnimation::Stopped);
        QCOMPARE(animation->duration(), 220);
        workspace->ShowHome(); QVERIFY(!page->isVisible()); QVERIFY(entry->isVisible());
        entry->click(); QCOMPARE(page->Session()->Values("equity-income")["gross"], 46566.0);
        window.findChild<QLineEdit*>("workspaceSearch")->setText(QStringLiteral("个人股东分红"));
        QVERIFY(!page->isVisible()); entry->click(); QVERIFY(page->isVisible());
        QCOMPARE(page->findChild<QTabWidget*>()->count(), 1);
        QCOMPARE(page->Session()->Values("equity-income")["mode"], 0.0);
        QCOMPARE(page->Session()->Values("equity-income")["investor"], 0.0);
        QCOMPARE(page->Session()->Values("equity-income")["target"], 0.0);
        QTest::keyClick(page, Qt::Key_Escape); QVERIFY(entry->isVisible());
        window.findChild<QLineEdit*>("workspaceSearch")->clear(); entry->click();
        auto modules = window.findChild<QListWidget*>("moduleList");
        modules->setCurrentRow(1); QVERIFY(!page->isVisible());
        modules->setCurrentRow(0); QVERIFY(page->isVisible());
        QMetaObject::invokeMethod(modules, "itemClicked", Q_ARG(QListWidgetItem*, modules->item(0)));
        QVERIFY(!page->isVisible()); QVERIFY(entry->isVisible());
        entry->click(); QTest::keyClick(page, Qt::Key_Escape); QVERIFY(entry->isVisible());
        QVERIFY(workspace->OpenScenario("salary")); QVERIFY(!page->isVisible());
        workspace->ShowHome(); entry->click(); QVERIFY(page->isVisible());
        QCOMPARE(page->Session()->Values("equity-income")["gross"], 46566.0);
        page->findChild<QRadioButton*>("calculatorInput_equity-income_investor_choice_1")->click();
        page->reject(); QCOMPARE(animation->state(), QAbstractAnimation::Stopped);
    }

    void embeddedLayoutAndCapture() {
        MainWindow window; window.show();
        auto workspace = window.findChild<SmartTaxWorkspace*>();
        auto entry = window.findChild<QPushButton*>("smartTaxCategory_equity-income"); entry->click();
        auto page = window.findChild<QGQDlg*>(); QVERIFY(page);
        QStringList failures;
        const QString captureDirectory = QString::fromLocal8Bit(qgetenv("EQUITY_CAPTURE_DIR"));
        if (!captureDirectory.isEmpty()) QVERIFY(QDir().mkpath(captureDirectory));
        for (const QSize size : {QSize(1248, 828), QSize(1360, 860)}) {
            window.resize(size); QTest::qWait(60);
            for (int state = 0; state < 4; ++state) {
                const QString id = "equity-income";
                page->Session()->Activate(id);
                page->Session()->SetValues("equity-income", {{"mode", state == 1 || state == 3 ? 0.0 : 1.0},
                    {"investor", state == 1 ? 1.0 : (state == 2 ? 3.0 : 0.0)}, {"target", 0}, {"incomeRate", 5}});
                auto edit = page->findChild<QLineEdit*>("calculatorInput_" + id + "_gross");
                edit->setText(state == 0 ? "" : (state == 2 ? "46566" : "100000"));
                if (state > 0) {
                    QSignalSpy shown(page->Session(), SIGNAL(CalculationShown(QString)));
                    page->findChild<QPushButton*>("calculatorCalculate_" + id)->click(); QTRY_COMPARE(shown.count(), 1);
                }
                QTest::qWait(260);
                auto output = page->findChild<QPlainTextEdit*>("calculatorOutput_" + id);
                if (!captureDirectory.isEmpty() && (state == 1 || state == 2)) {
                    const QString path = QDir(captureDirectory).filePath(QString("equity-%1x%2-state%3.png").arg(size.width()).arg(size.height()).arg(state));
                    QVERIFY(window.grab().save(path)); qInfo() << "CAPTURE" << path;
                }
                if (window.size() != size) failures << QString("window grew beyond %1x%2").arg(size.width()).arg(size.height());
                if (output->viewport()->height() < 120) failures << "result viewport below 120px";
                if (output->horizontalScrollBar()->maximum() != 0) failures << "result has horizontal scroll";
                auto content = page->findChild<QWidget*>("calculatorPage_" + id);
                auto inputScroll = content->findChild<QScrollArea*>();
                if (inputScroll->widget()->width() > inputScroll->viewport()->width()) failures << "input form horizontally clipped";
                if (id == "equity-income" && inputScroll->verticalScrollBar()->maximum() != 0) failures << "equity choices require vertical scrolling";
                for (auto control : page->findChildren<QWidget*>()) {
                    if (!control->isVisible() || !(qobject_cast<QLineEdit*>(control) || qobject_cast<QRadioButton*>(control) || qobject_cast<QPushButton*>(control))) continue;
                    const QRect bounds(control->mapTo(page, QPoint()), control->size());
                    if (!page->rect().contains(bounds)) failures << "outside page: " + control->objectName();
                    if (control->height() < control->fontMetrics().height() + 2) failures << "clipped text height: " + control->objectName();
                }
            }
        }
        workspace->ShowHome();
        QVERIFY2(failures.isEmpty(), qPrintable(failures.join('\n')));
    }

    void saveDialogCancelAndConfirm() {
        // Test the actual save action on the native Qt platform with a Qt file
        // dialog. OS file-picker automation/visual parity is a separate scope.
        QApplication::setAttribute(Qt::AA_DontUseNativeDialogs, true);
        QGQDlg page; page.show(); Amounts(page, "46566");
        QSignalSpy shown(page.Session(), SIGNAL(CalculationShown(QString)));
        Calculate(page)->click(); QTRY_COMPARE(shown.count(), 1);
        const QString original = page.Session()->ResultHtml("equity-income");
        QPushButton* save = nullptr;
        auto content = page.findChild<QWidget*>("calculatorPage_equity-income");
        for (auto button : content->findChildren<QPushButton*>())
            if (button->text() == QStringLiteral("另存结果")) save = button;
        QVERIFY(save && save->isEnabled());
        QTemporaryDir directory; QVERIFY(directory.isValid());
        const QString path = directory.filePath(QStringLiteral("股权完整结果.html"));
        for (bool accept : {false, true}) {
            bool handled = false;
            QTimer timer; timer.setInterval(25);
            connect(&timer, &QTimer::timeout, &page, [&] {
                auto dialog = qobject_cast<QFileDialog*>(QApplication::activeModalWidget());
                if (!dialog) return;
                handled = true; timer.stop();
                if (accept) {
                    dialog->setDirectory(directory.path());
                    auto name = dialog->findChild<QLineEdit*>("fileNameEdit");
                    QVERIFY(name);
                    name->setText(QFileInfo(path).fileName());
                    qInfo() << "SAVE_SELECTION" << dialog->selectedFiles();
                    QMetaObject::invokeMethod(dialog, "accept", Qt::QueuedConnection);
                } else dialog->reject();
            });
            timer.start(); save->click(); timer.stop(); QVERIFY(handled);
            QCOMPARE(page.Session()->ResultHtml("equity-income"), original);
            QCOMPARE(QFile::exists(path), accept);
        }
        QFile saved(path); QVERIFY(saved.open(QIODevice::ReadOnly)); QCOMPARE(saved.readAll(), original.toUtf8());
        QApplication::setAttribute(Qt::AA_DontUseNativeDialogs, false);
    }
};
int main(int argc, char** argv) {
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc, argv);
    EquityIncomeDialogTests tests; return QTest::qExec(&tests, argc, argv);
}
#include "equity-income-dialog-test.moc"
