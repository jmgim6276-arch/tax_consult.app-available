#include "smarttaxworkspace.h"
#include "mainwindow.h"
#include "propertyrentalpanel.h"
#include "startupappearance.h"
#include <QtTest>
#include <QPushButton>
#include <QListWidget>
#include <QScrollBar>
#include <QScrollArea>
#include <QDir>
#include <QToolButton>
#include <QTemporaryDir>
#include <QFile>
#include <QStyleOptionButton>

class PropertyRentalUiTest : public QObject {
    Q_OBJECT
private slots:
    void receiptMode()
    {
        SmartTaxWorkspace page;page.resize(1050,720);page.show();QVERIFY(page.OpenScenario("property-rental"));
        auto rent=page.findChild<QLineEdit*>("smartTaxInput_rent");
        auto receipt=page.findChild<QCheckBox*>("propertyRentalReceipt");
        auto calculate=page.findChild<QPushButton*>("primaryButton");
        rent->setText("666");
        QVERIFY(receipt->isVisible());
        QCOMPARE(receipt->text(),QStringLiteral("不含税1000元以下直接用收据入账"));
        receipt->setChecked(true);
        QVERIFY(!page.findChild<QRadioButton*>("propertyRental_landlordPays1")->isVisible());
        QVERIFY(!page.findChild<QLineEdit*>("smartTaxInput_months")->isVisible());
        calculate->click();QTRY_VERIFY(calculate->isEnabled());
        QVERIFY(page.ResultHtml().contains(QStringLiteral("白条入账")));
        QVERIFY(page.ResultHtml().contains(QStringLiteral("13.32")));
        receipt->setChecked(false);QVERIFY(page.ResultHtml().isEmpty());
        QVERIFY(page.findChild<QRadioButton*>("propertyRental_landlordPays1")->isVisible());
        calculate->click();QTRY_VERIFY(calculate->isEnabled());
        QVERIFY(!page.ResultHtml().contains(QStringLiteral("白条入账")));
    }
    void buttonTextFits()
    {
        SmartTaxWorkspace page;QVERIFY(page.OpenScenario("vehicle-rental"));
        auto button=page.findChild<QPushButton*>("primaryButton");const QString previous=button->styleSheet();
        QVERIFY(page.OpenScenario("property-rental"));button->ensurePolished();
        for(QStyle::State state:{QStyle::State(QStyle::State_Enabled),QStyle::State(QStyle::State_Enabled|QStyle::State_HasFocus),
            QStyle::State(QStyle::State_Enabled|QStyle::State_MouseOver),QStyle::State(QStyle::State_Enabled|QStyle::State_Sunken),QStyle::State(QStyle::State_None)}) {
            QStyleOptionButton option;option.initFrom(button);option.text=button->text();option.state=state;
            const QRect content=button->style()->subElementRect(QStyle::SE_PushButtonContents,&option,button);
            qInfo()<<"button content"<<content<<"font height"<<option.fontMetrics.height()<<"state"<<int(state);
            QVERIFY(content.height()>=option.fontMetrics.height());
            QVERIFY(content.width()>=option.fontMetrics.boundingRect(button->text()).width());
        }
        QVERIFY(page.OpenScenario("vehicle-rental"));QCOMPARE(button->styleSheet(),previous);
    }
    void requiredMonthlyRent()
    {
        SmartTaxWorkspace page;QVERIFY(page.OpenScenario("property-rental"));
        auto rent=page.findChild<QLineEdit*>("smartTaxInput_rent");
        auto calculate=page.findChild<QPushButton*>("primaryButton");
        QVERIFY(rent);QVERIFY(calculate);
        for(const QString& value : {QString(),QString("0"),QString("0.00"),QString("-0")}) {
            rent->setText("800");calculate->click();QTRY_VERIFY(calculate->isEnabled());
            QVERIFY(!page.ResultHtml().isEmpty());
            rent->setText(value);calculate->click();
            QVERIFY(calculate->isEnabled());QVERIFY(page.ResultHtml().isEmpty());
            bool found=false;
            for(auto label:page.findChildren<QLabel*>())
                if(label->text()==QStringLiteral("请输入月租金"))found=true;
            QVERIFY(found);
        }
        rent->setText("0.01");calculate->click();QTRY_VERIFY(calculate->isEnabled());
        QVERIFY(!page.ResultHtml().isEmpty());
        rent->setText("-1");calculate->click();QTRY_VERIFY(calculate->isEnabled());
        QVERIFY(page.ResultHtml().isEmpty());
    }
    void lifecycle()
    {
        SmartTaxWorkspace page;page.resize(1050,720);page.show();QVERIFY(page.OpenScenario("property-rental"));
        auto input=[&](const char* id){return page.findChild<QLineEdit*>(QStringLiteral("smartTaxInput_")+id);};
        auto combo=[&](const char* id){return page.findChild<QComboBox*>(QStringLiteral("smartTaxInput_")+id);};
        auto calculate=page.findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
        auto panel=page.findChild<QWidget*>("propertyRentalPanel");QVERIFY(panel);
        QVERIFY(page.findChild<QComboBox*>("smartTaxUnit")->isHidden());QVERIFY(page.findChild<QPushButton*>("smartTaxBack")->isHidden());
        for(auto help:panel->findChildren<QToolButton*>())QVERIFY(!help->isVisible());
        input("rent")->setText("80000");input("months")->setText("12");
        page.findChild<QRadioButton*>("propertyRental_residential0")->click();
        page.findChild<QRadioButton*>("propertyRental_ordinaryInvoice0")->click();
        QCOMPARE(combo("residential")->currentData().toInt(),0);QVERIFY(!page.findChild<QRadioButton*>("propertyRental_residential1")->isChecked());
        calculate->click();QTRY_VERIFY(calculate->isEnabled());QVERIFY(!page.ResultHtml().isEmpty());
        auto result=page.findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result->toPlainText().contains(QStringLiteral("合计交税：")));
        QCOMPARE(result->verticalScrollBarPolicy(),Qt::ScrollBarAlwaysOff);
        QTemporaryDir saved;QString error;QVERIFY(page.SaveResult(saved.filePath("租房.html"),&error));
        QFile file(saved.filePath("租房.html"));QVERIFY(file.open(QIODevice::ReadOnly));QCOMPARE(file.readAll(),page.ResultHtml().toUtf8());
        auto lease=page.findChild<QLineEdit*>("propertyRentalLeaseMonths");lease->setText("24");QVERIFY(page.ResultHtml().isEmpty());
        combo("assessed")->setCurrentIndex(combo("assessed")->findData(1));QVERIFY(input("levyRate")->isVisible());
        calculate->click();QVERIFY(page.OpenScenario("vehicle-rental"));QTRY_VERIFY(calculate->isEnabled());QVERIFY(page.ResultHtml().isEmpty());
        auto unit=page.findChild<QComboBox*>("smartTaxUnit");QVERIFY(!unit->isHidden());unit->setCurrentIndex(1);
        QVERIFY(page.OpenScenario("property-rental"));QCOMPARE(unit->currentIndex(),0);QVERIFY(unit->isHidden());
        QCOMPARE(input("rent")->text(),QString("80000"));QCOMPARE(input("months")->text(),QString("12"));
        QVERIFY(page.findChild<QRadioButton*>("propertyRental_residential0")->isChecked());
        QVERIFY(input("levyRate")->isVisible());
        QCOMPARE(page.findChild<QLineEdit*>("propertyRentalLeaseMonths")->text(),QString("24"));QVERIFY(page.ResultHtml().isEmpty());
        input("rent")->setText("-1");calculate->click();QTRY_VERIFY(calculate->isEnabled());QVERIFY(page.ResultHtml().isEmpty());
        input("rent")->setText("800");calculate->click();QTRY_VERIFY(calculate->isEnabled());QVERIFY(!page.ResultHtml().isEmpty());
        page.findChild<QPushButton*>("smartTaxClearResult")->click();QVERIFY(page.ResultHtml().isEmpty());
        QVERIFY(page.OpenScenario("vehicle-rental"));QCOMPARE(unit->currentIndex(),1);
    }
    void viewport_data() {QTest::addColumn<QSize>("size");QTest::newRow("1248")<<QSize(1248,828);QTest::newRow("1360")<<QSize(1360,860);}
    void viewport()
    {
        QFETCH(QSize,size);MainWindow window;window.resize(size);window.show();
        auto navigation=window.findChild<QListWidget*>("moduleList");QVERIFY(navigation);
        for(int i=0;i<navigation->count();++i)if(navigation->item(i)->data(Qt::UserRole).toString()=="smart-tax")navigation->setCurrentRow(i);
        auto page=window.findChild<SmartTaxWorkspace*>();QVERIFY(page);QVERIFY(page->OpenScenario("property-rental"));QTest::qWait(150);
        page->findChild<QLineEdit*>("smartTaxInput_rent")->setText("80000");page->findChild<QLineEdit*>("smartTaxInput_months")->setText("12");
        page->findChild<QRadioButton*>("propertyRental_residential0")->click();page->findChild<QRadioButton*>("propertyRental_ordinaryInvoice0")->click();
        auto calculate=page->findChild<QPushButton*>("primaryButton");calculate->click();QTRY_VERIFY(calculate->isEnabled());QTest::qWait(100);
        auto result=page->findChild<QTextBrowser*>("smartTaxResult");
        auto panel=page->findChild<QWidget*>("propertyRentalPanel");QVERIFY(panel);
        for(auto control:panel->findChildren<QWidget*>())if(control->isVisible() &&
            (qobject_cast<QLineEdit*>(control) || qobject_cast<QRadioButton*>(control) || qobject_cast<QComboBox*>(control))) {
            QVERIFY2(panel->rect().contains(QRect(control->mapTo(panel,QPoint()),control->size())),qPrintable(control->objectName()+" outside form"));
            QVERIFY2(control->mapTo(&window,QPoint(0,control->height())).y()<calculate->mapTo(&window,QPoint()).y(),qPrintable(control->objectName()+" overlaps actions"));
        }
        qInfo()<<"viewport"<<window.size()<<"result"<<result->viewport()->size()<<"document"<<result->document()->size();
        if(qEnvironmentVariableIntValue("SYY_PROPERTY_RENTAL_CAPTURE")) {
            QDir().mkpath("capture");QVERIFY(window.grab().save(QString("capture/property-rental-%1.png").arg(size.width())));
        }
        QVERIFY(!page->ResultHtml().isEmpty());
        QVERIFY2(result->document()->size().height()<=result->viewport()->height(),"Full original text is clipped");
        QVERIFY(result->mapTo(&window,QPoint(0,result->height())).y()<=window.height());
        for(auto scroll:window.findChildren<QScrollArea*>())if(scroll->isVisible())QVERIFY(!scroll->verticalScrollBar()->isVisible());
    }
};
int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc,argv);app.setStyle("Fusion");
    app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    app.setWindowIcon(StartupAppearance::WindowIcon());
    QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    PropertyRentalUiTest test;return QTest::qExec(&test,argc,argv);
}
#include "property-rental-ui-test.moc"
