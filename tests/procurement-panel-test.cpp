#include <QtTest>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QScrollBar>
#include "procurementpanel.h"
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "startupappearance.h"
#include <QFontDatabase>
#include <QScrollArea>

class ProcurementPanelTest : public QObject
{
    Q_OBJECT
    static QTableWidget* Table(ProcurementUi::Panel& panel,int mode)
    {return panel.findChild<QTableWidget*>(mode?"procurementSaleTable":"procurementNoSaleTable");}
    static void Inputs(ProcurementUi::Panel& panel,const QJsonObject& values)
    {
        auto enterprise=panel.findChild<QButtonGroup*>("procurementEnterprise");
        enterprise->button(values["incomeRate"].toInt())->setChecked(true);
        auto taxpayer=panel.findChild<QButtonGroup*>("procurementTaxpayer");
        taxpayer->button(values["general"].toInt())->click();
        auto region=panel.findChild<QComboBox*>("procurementRegion");region->setCurrentIndex(values["region"].toInt());
        auto invoice=panel.findChild<QComboBox*>("procurementInvoiceType");invoice->setCurrentIndex(values["invoiceType"].toInt());
        panel.findChild<QLineEdit*>("procurementSalePrice")->setText(QString::number(values["salePrice"].toDouble(),'f',2));
        for(int mode=0;mode<2;++mode){const QSignalBlocker block(Table(panel,mode));for(int col=2;col<9;++col)Table(panel,mode)->item(0,col)->setText(QString::number(values["quote"+QString::number(col)].toDouble(),'f',2));}
        panel.Calculate();
    }
private slots:
    void initTestCase()
    {
        if(QGuiApplication::platformName()=="offscreen") {
            QVERIFY(QFontDatabase::addApplicationFont("C:/Windows/Fonts/msyh.ttc")>=0);

        }
    }
    void init()
    {
        QApplication::setStyle("Fusion");QApplication::setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
    }
    void workspaceSwitchAndRestore()
    {
        MainWindow window;window.resize(1248,828);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("procurement"));QTest::qWait(50);
        auto panel=static_cast<ProcurementUi::Panel*>(workspace->findChild<QWidget*>("procurementPanel"));QVERIFY(panel && panel->isVisible());
        QVERIFY(!workspace->findChild<QPushButton*>("smartTaxBack")->isVisible());
        auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(!unit->isVisible());QCOMPARE(unit->currentIndex(),0);
        Table(*panel,0)->item(0,2)->setText("65432");panel->Calculate();QTest::qWait(30);const QString snapshot=workspace->ResultHtml();QVERIFY(!snapshot.isEmpty());
        QTemporaryDir dir;QString error;QVERIFY(workspace->SaveResult(dir.filePath("both.html"),&error));
        QFile saved(dir.filePath("both.html"));QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),snapshot.toUtf8());
        for(int mode=0;mode<2;++mode){auto grid=Table(*panel,mode);qInfo()<<"GRID"<<mode<<window.size()<<panel->geometry()<<grid->geometry()<<grid->viewport()->size()<<grid->rowHeight(0)<<grid->verticalHeader()->minimumSectionSize();QCOMPARE(grid->verticalScrollBar()->maximum(),0);QCOMPARE(grid->horizontalScrollBar()->maximum(),0);
            QVERIFY(window.rect().contains(QRect(grid->mapTo(&window,QPoint()),grid->size())));
            for(int row=0;row<grid->rowCount();++row)for(int col=0;col<9;++col){auto item=grid->item(row,col);const QRect rect=grid->visualItemRect(item);QVERIFY(grid->viewport()->rect().contains(rect));
                QFont font=grid->font();if(row==grid->rowCount()-1)font.setBold(true);
                const QRect bounds=QFontMetrics(font).boundingRect(rect.adjusted(3,2,-3,-2),Qt::AlignCenter|Qt::TextWrapAnywhere,item->text());
                QVERIFY2(bounds.height()<=rect.height()-4,qPrintable(QString("integrated clipped row=%1 col=%2 text=%3").arg(row).arg(col).arg(item->text())));}
            qInfo()<<"PROCUREMENT_VIEWPORT"<<window.size()<<panel->size()<<grid->size();}
        auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);QCOMPARE(outer->verticalScrollBar()->maximum(),0);QCOMPARE(outer->horizontalScrollBar()->maximum(),0);
        QVERIFY(workspace->OpenScenario("loan-personal"));QVERIFY(!panel->isVisible());QVERIFY(unit->isVisible());unit->setCurrentIndex(1);
        QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(workspace->OpenScenario("procurement"));QTest::qWait(20);QVERIFY(panel->isVisible());QCOMPARE(workspace->ResultHtml(),snapshot);QCOMPARE(Table(*panel,0)->item(0,2)->text(),QString("65432"));QCOMPARE(unit->currentIndex(),0);
        QVERIFY(workspace->OpenScenario("loan-personal"));QCOMPARE(unit->currentIndex(),1);
        QVERIFY(workspace->OpenScenario("procurement"));QCOMPARE(workspace->ResultHtml(),snapshot);
        QVERIFY(workspace->OpenScenario("loan-personal"));
        for(auto edit:workspace->findChildren<QLineEdit*>())if(edit->isVisible()&&edit->objectName().startsWith("smartTaxInput_"))edit->setText("10");
        QVERIFY(QMetaObject::invokeMethod(workspace,"Calculate",Qt::DirectConnection));
        QVERIFY(workspace->OpenScenario("procurement"));QTest::qWait(500);QCOMPARE(workspace->ResultHtml(),snapshot);
        QVERIFY(workspace->OpenScenario("salary"));QVERIFY(!panel->isVisible());
        QVERIFY(workspace->OpenScenario("procurement"));QCOMPARE(workspace->ResultHtml(),snapshot);
    }
    void originalTables()
    {
        QFile file(QFINDTESTDATA("smart-tax-restoration/table-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
        const QJsonArray cases=QJsonDocument::fromJson(file.readAll()).array();ProcurementUi::Panel panel;int count=0;
        for(const auto& value:cases){const auto example=value.toObject();if(example["scenario"].toString()!="procurement")continue;
            const auto input=example["input"].toObject();Inputs(panel,input);const int mode=input["withSale"].toInt();
            QVERIFY2(panel.Result(mode).ok,qPrintable(panel.Result(mode).error));auto table=Table(panel,mode);const auto expected=example["table"].toArray();
            for(int row=1;row<table->rowCount();++row)for(int col=2;col<9;++col)
                QVERIFY2(table->item(row,col)->text()==expected[row].toArray()[col].toString(),qPrintable(QString("case %1 cell %2,%3 actual=%4 expected=%5").arg(count).arg(row).arg(col).arg(table->item(row,col)->text(),expected[row].toArray()[col].toString())));
            QCOMPARE(panel.Request(mode).unit,SmartTaxRequest::Yuan);++count;
        }
        QCOMPARE(count,324);
    }
    void independentInputsErrorsAndSave()
    {
        ProcurementUi::Panel panel;QTemporaryDir dir;QString error;
        QVERIFY(panel.ResultHtml().isEmpty());QVERIFY(!panel.SaveResult(dir.filePath("empty.html"),&error));
        panel.Calculate();QVERIFY(panel.Result(0).ok);QVERIFY(panel.Result(1).ok);
        const QString sale=panel.Result(1).detailHtml;
        Table(panel,0)->item(0,2)->setText("50000.00");QCOMPARE(panel.Result(1).detailHtml,sale);
        const QString cost=panel.Result(0).detailHtml;
        Table(panel,1)->item(0,3)->setText("51000.00");QCOMPARE(panel.Result(0).detailHtml,cost);
        const auto checkError=[&](const QString& input){Table(panel,0)->item(0,2)->setText(input);return !panel.Result(0).ok&&Table(panel,0)->item(5,2)->text().isEmpty();};
        QVERIFY(checkError("oops"));QVERIFY(checkError("-1"));QVERIFY(checkError("0.001"));QVERIFY(checkError("10000000000000"));
        Table(panel,0)->item(0,2)->setText("50000");QVERIFY(panel.Result(0).ok);
        for(int col=2;col<9;++col)Table(panel,0)->item(0,col)->setText("0");
        QVERIFY(!panel.Result(0).ok);QVERIFY(panel.Result(1).ok);
        Table(panel,0)->item(0,2)->setText("50000");QVERIFY(panel.Result(0).ok);
        QVERIFY(Table(panel,0)->item(5,3)->text().isEmpty());
        QCOMPARE(Table(panel,0)->item(5,2)->background().color(),QColor("#DDF2E6"));
        panel.findChild<QLineEdit*>("procurementSalePrice")->setText("0");QVERIFY(!panel.Result(1).ok);QVERIFY(panel.Result(0).ok);
        panel.findChild<QLineEdit*>("procurementSalePrice")->setText("150000");QVERIFY(panel.Result(1).ok);
        QVERIFY(panel.SaveResult(dir.filePath("both.html"),&error));QFile saved(dir.filePath("both.html"));QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),panel.ResultHtml().toUtf8());
        QVERIFY(panel.ResultHtml().contains(panel.Result(0).detailHtml));QVERIFY(panel.ResultHtml().contains(panel.Result(1).detailHtml));
        QCOMPARE(panel.findChild<QLabel*>("procurementNoSaleError")->text(),panel.Result(0).conclusion);
        QCOMPARE(panel.findChild<QLabel*>("procurementSaleError")->text(),panel.Result(1).conclusion);
        QVERIFY(!panel.SaveResult(dir.filePath("missing/file.html"),&error));
        panel.canCalculate=[](){return false;};Table(panel,0)->item(0,2)->setText("70000");QVERIFY(!panel.Result(0).ok);QVERIFY(panel.Result(1).ok);
        QVERIFY(Table(panel,0)->item(5,2)->text().isEmpty());panel.canCalculate=[](){return true;};panel.Calculate();QVERIFY(panel.Result(0).ok);

    }
    void saveDialogCancelAndReopen()
    {
        QApplication::setAttribute(Qt::AA_DontUseNativeDialogs,true);
        ProcurementUi::Panel panel;panel.resize(1000,720);panel.show();panel.Calculate();const QString snapshot=panel.ResultHtml();
        for(int round=0;round<2;++round){bool seen=false;QTimer timer;timer.setInterval(10);
            connect(&timer,&QTimer::timeout,&panel,[&](){for(auto widget:QApplication::topLevelWidgets())if(auto dialog=qobject_cast<QFileDialog*>(widget)){seen=true;dialog->reject();}});
            timer.start();panel.findChild<QPushButton*>("procurementSave")->click();timer.stop();QVERIFY(seen);QCOMPARE(panel.ResultHtml(),snapshot);}
        QApplication::setAttribute(Qt::AA_DontUseNativeDialogs,false);
    }
    void keyboardCommitCancelAndGeometry()
    {
        ProcurementUi::Panel panel;panel.resize(1000,720);panel.show();QTest::qWait(30);
        auto table=Table(panel,0);auto cell=table->item(0,2);const QString before=cell->text();
        table->setCurrentItem(cell);table->editItem(cell);QTest::qWait(10);
        auto editor=table->findChild<QLineEdit*>("procurementQuoteEditor");QVERIFY(editor);editor->setText("65432");QTest::keyClick(editor,Qt::Key_Escape);QCOMPARE(cell->text(),before);QTest::qWait(20);
        table->editItem(cell);QTest::qWait(10);editor=table->findChild<QLineEdit*>("procurementQuoteEditor");QVERIFY(editor);editor->setText("65432");QTest::keyClick(editor,Qt::Key_Return);QTRY_COMPARE(cell->text(),QString("65432"));QVERIFY(panel.Result(0).ok);
        table->item(0,2)->setText("999999999.99");panel.Calculate();QTest::qWait(30);
        for(int mode=0;mode<2;++mode){auto grid=Table(panel,mode);QCOMPARE(grid->verticalScrollBar()->maximum(),0);QCOMPARE(grid->horizontalScrollBar()->maximum(),0);
            QVERIFY(panel.rect().contains(grid->geometry()));
            for(int row=0;row<grid->rowCount();++row)for(int col=0;col<grid->columnCount();++col){auto item=grid->item(row,col);const QRect rect=grid->visualItemRect(item);QVERIFY(grid->viewport()->rect().contains(rect));
                QFont font=grid->font();if(row==grid->rowCount()-1)font.setBold(true);
                const QRect bounds=QFontMetrics(font).boundingRect(rect.adjusted(3,2,-3,-2),Qt::AlignCenter|Qt::TextWrapAnywhere,item->text());
                QVERIFY2(bounds.height()<=rect.height()-4,qPrintable(QString("clipped row=%1 col=%2 text=%3 height=%4 available=%5").arg(row).arg(col).arg(item->text()).arg(bounds.height()).arg(rect.height()-4)));}}
    }
};
int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc,argv);
    app.setWindowIcon(StartupAppearance::WindowIcon());
    ProcurementPanelTest test;return QTest::qExec(&test,argc,argv);
}
#include "procurement-panel-test.moc"
