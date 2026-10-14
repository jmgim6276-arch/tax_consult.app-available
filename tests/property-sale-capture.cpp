// Explicit, separately scheduled visual batch. Never part of the no-capture suite.
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include <QtTest>
#include <QApplication>
#include <QComboBox>
#include <QDateEdit>
#include <QDialog>
#include <QDir>
#include <QFile>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QTextBrowser>

class PropertySaleCapture : public QObject {
    Q_OBJECT
private slots:
    void batch() {
        const QString path=QString::fromLocal8Bit(qgetenv("SYY_PROPERTY_SALE_CAPTURE_DIR"));
        QVERIFY2(!path.isEmpty(),"An explicitly approved batch directory is required");
        QVERIFY(QDir().mkpath(path));
        MainWindow window;window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
            window.resize(size);QVERIFY(workspace->OpenScenario("property-sale"));
            const QString prefix=path+QString("/%1x%2-").arg(size.width()).arg(size.height());
            auto type=workspace->findChild<QComboBox*>("smartTaxInput_propertyType");type->setCurrentIndex(0);
            workspace->findChild<QComboBox*>("smartTaxUnit")->setCurrentIndex(0);
            workspace->findChild<QComboBox*>("smartTaxInput_region")->setCurrentIndex(1);
            workspace->findChild<QComboBox*>("smartTaxInput_onlyHome")->setCurrentIndex(0);
            workspace->findChild<QComboBox*>("smartTaxInput_priceProof")->setCurrentIndex(0);
            workspace->findChild<QDateEdit*>("smartTaxInput_purchaseDate")->setDate(QDate(2021,9,7));
            workspace->findChild<QDateEdit*>("smartTaxInput_asOfDate")->setDate(QDate(2026,9,8));
            auto sale=workspace->findChild<QLineEdit*>("smartTaxInput_salePrice");sale->setText("2000000.00");
            workspace->findChild<QLineEdit*>("smartTaxInput_originalPrice")->setText("1200000.00");
            workspace->findChild<QLineEdit*>("smartTaxInput_deedTax")->setText("36000.00");
            workspace->findChild<QLineEdit*>("smartTaxInput_assessedRate")->setText("5");
            QTest::qWait(80);QVERIFY(window.grab().save(prefix+"empty.png"));
            auto calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();
            QTRY_VERIFY(calculate->isEnabled());QVERIFY(!workspace->ResultHtml().isEmpty());
            QTest::qWait(80);QVERIFY(window.grab().save(prefix+"residential.png"));
            QTest::mouseClick(workspace->findChild<QRadioButton*>("propertySaleNonResidential"),Qt::LeftButton);
            calculate->click();QTRY_VERIFY(calculate->isEnabled());QVERIFY(!workspace->ResultHtml().isEmpty());
            QTest::qWait(80);QVERIFY(window.grab().save(prefix+"non-residential.png"));
            auto extras=workspace->findChild<QDialog*>("smartTaxPropertySaleExtrasDialog");
            extras->show();QTest::qWait(80);QVERIFY(extras->grab().save(prefix+"extras.png"));extras->reject();
            sale->setText("bad");calculate->click();QTest::qWait(80);
            QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(window.grab().save(prefix+"error.png"));
        }
    }
};
int main(int argc,char** argv) {
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    PropertySaleCapture capture;return QTest::qExec(&capture,argc,argv);
}
#include "property-sale-capture.moc"
