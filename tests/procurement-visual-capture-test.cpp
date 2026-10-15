#include <QtTest>
#include <QDir>
#include <QFile>
#include <QScrollArea>
#include <QTableWidget>
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "procurementpanel.h"
#include "startupappearance.h"

class ProcurementVisualCaptureTest : public QObject
{
    Q_OBJECT
private slots:
    void quoteEditorActivationWithoutCapture()
    {
        MainWindow window;window.resize(1248,828);window.show();QTest::qWait(30);
        SmartTaxWorkspace* workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("procurement"));QCoreApplication::processEvents();
        auto panel=static_cast<ProcurementUi::Panel*>(workspace->findChild<QWidget*>("procurementPanel"));QVERIFY(panel&&panel->isVisible());
        panel->Calculate();QTRY_VERIFY(panel->Result(0).ok&&panel->Result(1).ok);
        auto noSale=panel->findChild<QTableWidget*>("procurementNoSaleTable");QVERIFY(noSale);
        auto cell=noSale->item(0,2);const QRect cellRect=noSale->visualItemRect(cell);QVERIFY(cellRect.isValid());
        QCOMPARE(noSale->indexAt(cellRect.center()).row(),0);QCOMPARE(noSale->indexAt(cellRect.center()).column(),2);
        QTest::mouseClick(noSale->viewport(),Qt::LeftButton,Qt::NoModifier,cellRect.center());QCoreApplication::processEvents();
        QTest::mouseDClick(noSale->viewport(),Qt::LeftButton,Qt::NoModifier,cellRect.center());
        QTRY_VERIFY(noSale->findChild<QLineEdit*>("procurementQuoteEditor")&&noSale->findChild<QLineEdit*>("procurementQuoteEditor")->isVisible());
    }
    void errorStateWithoutCapture()
    {
        MainWindow window;window.resize(1248,828);window.show();QTest::qWait(30);
        SmartTaxWorkspace* workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("procurement"));QCoreApplication::processEvents();
        auto panel=static_cast<ProcurementUi::Panel*>(workspace->findChild<QWidget*>("procurementPanel"));QVERIFY(panel&&panel->isVisible());
        panel->Calculate();QTRY_VERIFY(panel->Result(0).ok&&panel->Result(1).ok);
        auto noSale=panel->findChild<QTableWidget*>("procurementNoSaleTable");QVERIFY(noSale);
        noSale->item(0,2)->setText(QStringLiteral("not-a-price"));panel->Calculate();
        auto noSaleError=panel->findChild<QLabel*>("procurementNoSaleError");
        auto saleError=panel->findChild<QLabel*>("procurementSaleError");QVERIFY(noSaleError&&saleError);
        QTRY_VERIFY(noSaleError->isVisible());QVERIFY(saleError->isVisible());
        QCOMPARE(noSale->item(0,2)->text(),QStringLiteral("not-a-price"));
        QVERIFY(!panel->Result(0).ok);QVERIFY(panel->Result(1).ok);
        QCOMPARE(saleError->text(),panel->Result(1).conclusion);
        QCOMPARE(noSale->item(0,2)->text(),QStringLiteral("not-a-price"));
    }
    void authorizedErrorStateOnly()
    {
        const QString destination=QString::fromLocal8Bit(qgetenv("SYY_PROCUREMENT_CAPTURE_DIR"));
        QVERIFY2(!destination.isEmpty(),"Set the approved error-only output folder.");
        QVERIFY(!QDir(destination).exists());
        MainWindow window;window.resize(1248,828);window.show();
        QVERIFY(QTest::qWaitForWindowExposed(&window));
        SmartTaxWorkspace* workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("procurement"));QCoreApplication::processEvents();
        auto panel=static_cast<ProcurementUi::Panel*>(workspace->findChild<QWidget*>("procurementPanel"));QVERIFY(panel&&panel->isVisible());
        panel->Calculate();QTRY_VERIFY(panel->Result(0).ok&&panel->Result(1).ok);
        auto noSale=panel->findChild<QTableWidget*>("procurementNoSaleTable");QVERIFY(noSale);
        QTRY_COMPARE(noSale->verticalScrollBar()->maximum(),0);
        noSale->item(0,2)->setText(QStringLiteral("not-a-price"));panel->Calculate();
        auto noSaleError=panel->findChild<QLabel*>("procurementNoSaleError");
        auto saleError=panel->findChild<QLabel*>("procurementSaleError");QVERIFY(noSaleError&&saleError);
        QTRY_VERIFY(noSaleError->isVisible());QVERIFY(saleError->isVisible());
        QCOMPARE(noSale->item(0,2)->text(),QStringLiteral("not-a-price"));
        QVERIFY(!panel->Result(0).ok);QVERIFY(panel->Result(1).ok);
        QCOMPARE(saleError->text(),panel->Result(1).conclusion);
        QCOMPARE(noSale->item(0,2)->text(),QStringLiteral("not-a-price"));
        QCoreApplication::processEvents();QVERIFY(window.size()==QSize(1248,828));
        QVERIFY(QDir().mkpath(destination));
        const QString imagePath=QDir(destination).filePath(QStringLiteral("03-inline-error-1248x828.png"));
        QVERIFY(window.grab().save(imagePath));
        QFile evidence(QDir(destination).filePath(QStringLiteral("round.txt")));
        QVERIFY(evidence.open(QIODevice::WriteOnly|QIODevice::Text));
        const QByteArray description="Authorized separate error-only round; one image only; 1248x828; no initial/result recapture.\n";
        QCOMPARE(evidence.write(description),qint64(description.size()));QVERIFY(evidence.flush());
    }
    void authorizedRound()
    {
        const QString destination=QString::fromLocal8Bit(qgetenv("SYY_PROCUREMENT_CAPTURE_DIR"));
        QVERIFY2(!destination.isEmpty(),"Set the approved round output folder.");
        QVERIFY(QDir().mkpath(destination));
        MainWindow window;window.resize(1248,828);window.show();
        QVERIFY(QTest::qWaitForWindowExposed(&window));
        SmartTaxWorkspace* workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("procurement"));QCoreApplication::processEvents();
        auto panel=static_cast<ProcurementUi::Panel*>(workspace->findChild<QWidget*>("procurementPanel"));QVERIFY(panel&&panel->isVisible());
        auto save=[&](const QString& name){QCoreApplication::processEvents();QVERIFY(window.size()==QSize(1248,828));QVERIFY(window.grab().save(QDir(destination).filePath(name)));};
        save(QStringLiteral("01-initial-1248x828.png"));

        panel->Calculate();QTRY_VERIFY(panel->Result(0).ok);QTRY_VERIFY(panel->Result(1).ok);
        auto noSale=panel->findChild<QTableWidget*>("procurementNoSaleTable");
        auto sale=panel->findChild<QTableWidget*>("procurementSaleTable");QVERIFY(noSale&&sale);
        QTRY_COMPARE(noSale->verticalScrollBar()->maximum(),0);QTRY_COMPARE(sale->verticalScrollBar()->maximum(),0);
        QVERIFY(!noSale->item(noSale->rowCount()-1,2)->text().isEmpty());
        QVERIFY(!sale->item(sale->rowCount()-1,2)->text().isEmpty());
        save(QStringLiteral("02-both-results-1248x828.png"));

        auto cell=noSale->item(0,2);const QRect cellRect=noSale->visualItemRect(cell);QVERIFY(cellRect.isValid());
        QCOMPARE(noSale->indexAt(cellRect.center()).row(),0);QCOMPARE(noSale->indexAt(cellRect.center()).column(),2);
        QTest::mouseClick(noSale->viewport(),Qt::LeftButton,Qt::NoModifier,cellRect.center());QCoreApplication::processEvents();
        QTest::mouseDClick(noSale->viewport(),Qt::LeftButton,Qt::NoModifier,cellRect.center());
        QTRY_VERIFY(noSale->findChild<QLineEdit*>("procurementQuoteEditor")&&noSale->findChild<QLineEdit*>("procurementQuoteEditor")->isVisible());
        auto editor=noSale->findChild<QLineEdit*>("procurementQuoteEditor");QVERIFY(editor);
        editor->setText(QStringLiteral("not-a-price"));QTest::keyClick(editor,Qt::Key_Return);
        QTRY_VERIFY(panel->findChild<QLabel*>("procurementNoSaleError")->isVisible());
        QVERIFY(!panel->Result(0).ok);QVERIFY(panel->Result(1).ok);
        QVERIFY(!panel->findChild<QLabel*>("procurementSaleError")->isVisible());
        QCOMPARE(noSale->item(0,2)->text(),QStringLiteral("not-a-price"));
        save(QStringLiteral("03-inline-error-1248x828.png"));

        QFile evidence(QDir(destination).filePath(QStringLiteral("round.txt")));
        QVERIFY(evidence.open(QIODevice::WriteOnly|QIODevice::Text));
        const QByteArray description="Round limit 1; approved images 3; window 1248x828; initial/result/inline-error; no dialog; no external sample data.\n";
        QCOMPARE(evidence.write(description),qint64(description.size()));
        QVERIFY(evidence.flush());
    }
};

int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc,argv);
    app.setWindowIcon(StartupAppearance::WindowIcon());
    app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    ProcurementVisualCaptureTest test;return QTest::qExec(&test,argc,argv);
}
#include "procurement-visual-capture-test.moc"
