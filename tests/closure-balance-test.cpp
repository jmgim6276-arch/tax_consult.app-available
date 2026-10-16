#include <QtTest>
#include <QComboBox>
#include <QTableWidget>
#include <QCheckBox>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QTimer>
#include <QPdfWriter>
#include <QPainter>
#include "closurebalanceimport.h"
#include "dialogs/closurebalanceimportdialog.h"
#include "businessworkbookreader.h"
#include "smarttaxworkspace.h"
#include "mainwindow.h"
static void Text(FinancialWorksheet& sheet,int row,int col,const QString& text){FinancialCell cell;cell.type=FinancialCellText;cell.text=text;sheet.SetCell(row,col,cell);}
static void Number(FinancialWorksheet& sheet,int row,int col,double value){FinancialCell cell;cell.type=FinancialCellNumber;cell.number=value;sheet.SetCell(row,col,cell);}
static FinancialWorkbook Example(){
    FinancialWorksheet sheet(QStringLiteral("资产负债表"),8,6);
    Text(sheet,0,0,QStringLiteral("合成企业 / 2026 年二季度 / 金额单位：万元"));
    Text(sheet,1,0,QStringLiteral("资产"));Text(sheet,1,1,QStringLiteral("期初余额"));Text(sheet,1,2,QStringLiteral("期末余额"));Text(sheet,1,3,QStringLiteral("负债与权益"));Text(sheet,1,4,QStringLiteral("期初余额"));Text(sheet,1,5,QStringLiteral("期末余额"));
    Text(sheet,2,0,QStringLiteral("存货"));Number(sheet,2,1,12);Number(sheet,2,2,0);
    Text(sheet,3,0,QStringLiteral("货币资金"));Number(sheet,3,1,99);Number(sheet,3,2,1.234567);
    Text(sheet,3,3,QStringLiteral("未分配利润"));Number(sheet,3,4,18);Number(sheet,3,5,-2);
    Text(sheet,4,0,QStringLiteral("应收账款"));Text(sheet,4,2,"-");
    Text(sheet,5,0,QStringLiteral("资产总计"));Number(sheet,5,2,10);
    Text(sheet,5,3,QStringLiteral("负债合计"));Number(sheet,5,5,3);
    FinancialWorkbook book;book.AddSheet(sheet);FinancialWorksheet income(QStringLiteral("利润表"),2,2);Text(income,0,0,QStringLiteral("利润表，本期金额不是注销余额"));book.AddSheet(income);return book;
}
static void ClearDash(ClosureBalanceImportDialog& dialog){auto preview=dialog.findChild<QTableWidget*>("closureMapping");for(int row=0;row<preview->rowCount();++row)if(preview->item(row,0)->text()==QStringLiteral("应收账款"))preview->selectRow(row);dialog.findChild<QPushButton*>("closureClearMapping")->click();}
class ClosureBalanceTest : public QObject {
    Q_OBJECT
private slots:
    void initTestCase(){
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
    }
    void keyboardMappingAndReconfirmation(){
        ClosureBalanceImportDialog dialog;
        dialog.SetWorkbook(Example(),"synthetic.xlsx");dialog.show();
        auto source=dialog.findChild<QTableWidget*>("closureSource");
        auto preview=dialog.findChild<QTableWidget*>("closureMapping");
        auto reviewed=dialog.findChild<QCheckBox*>("closureReviewed");
        auto apply=dialog.findChild<QPushButton*>("closureApply");
        dialog.findChild<QComboBox*>("closureUnit")->setCurrentIndex(2);
        ClearDash(dialog);reviewed->setChecked(true);QVERIFY(apply->isEnabled());
        preview->selectRow(0);source->setCurrentCell(3,1);source->setFocus();
        QTest::keyClick(source,Qt::Key_Return);
        QVERIFY(!reviewed->isChecked());QVERIFY(!apply->isEnabled());
        QCOMPARE(dialog.Values()["cash"],990000.0);
        QVERIFY(dialog.isVisible());
        source->setCurrentCell(3,2);QTest::keyClick(source,Qt::Key_Return);
        QCOMPARE(dialog.Values()["cash"],12345.67);
        QVERIFY(source->item(0,0)->toolTip().contains(QStringLiteral("2026 年二季度")));
    }
    void amountAndMapping(){
        const auto book=Example();const auto& sheet=*book.SheetAt(0);const auto map=ClosureBalanceImport::Suggest(sheet);
        QCOMPARE(map["cash"],QPoint(2,3));QCOMPARE(map["retainedProfit"],QPoint(5,3));QVERIFY(!map.contains("payroll"));
        double value=777;QString error;QVERIFY(!ClosureBalanceImport::Amount(sheet,map["cash"],0,value,error));QCOMPARE(value,777.0);
        QVERIFY(ClosureBalanceImport::Amount(sheet,map["cash"],10000,value,error));QCOMPARE(value,12345.67);
        QVERIFY(ClosureBalanceImport::Amount(sheet,map["inventory"],1,value,error));QCOMPARE(value,0.0);
        QVERIFY(ClosureBalanceImport::Amount(sheet,map["retainedProfit"],10000,value,error));QCOMPARE(value,-20000.0);
        QVERIFY(!ClosureBalanceImport::Amount(sheet,map["receivables"],1,value,error));QVERIFY(!ClosureBalanceImport::Amount(sheet,QPoint(2,7),1,value,error));
        FinancialWorksheet invalid("invalid",1,6);Text(invalid,0,0,"1,234.56");Text(invalid,0,1,"12,34.56");Number(invalid,0,2,10000000.01);Number(invalid,0,3,0.001);Text(invalid,0,4,"#VALUE!");
        QVERIFY(ClosureBalanceImport::Amount(invalid,QPoint(0,0),1,value,error));QCOMPARE(value,1234.56);
        for(int c=1;c<6;++c)QVERIFY(!ClosureBalanceImport::Amount(invalid,QPoint(c,0),1,value,error));
        auto duplicate=sheet;Text(duplicate,6,0,QStringLiteral("货币资金"));Number(duplicate,6,2,500);QVERIFY(!ClosureBalanceImport::Suggest(duplicate).contains("cash"));
        auto noClosing=sheet;Text(noClosing,1,2,QStringLiteral("本期发生额"));QVERIFY(!ClosureBalanceImport::Suggest(noClosing).contains("cash"));
    }
    void reviewAndGeometry(){
        ClosureBalanceImportDialog dialog;dialog.SetWorkbook(Example(),"synthetic.xlsx");dialog.show();auto unit=dialog.findChild<QComboBox*>("closureUnit");auto reviewed=dialog.findChild<QCheckBox*>("closureReviewed");auto apply=dialog.findChild<QPushButton*>("closureApply");
        reviewed->setChecked(true);QVERIFY(!apply->isEnabled());unit->setCurrentIndex(2);QVERIFY(!reviewed->isChecked());reviewed->setChecked(true);QVERIFY(!apply->isEnabled());ClearDash(dialog);
        QCOMPARE(dialog.Values()["inventory"],0.0);QVERIFY(!dialog.Values().contains("receivables"));QCOMPARE(dialog.Values()["cash"],12345.67);reviewed->setChecked(true);QVERIFY(apply->isEnabled());
        for(const QSize size:{QSize(1080,740),QSize(740,600)}){dialog.resize(size);QTest::qWait(50);QCOMPARE(dialog.size(),size);QVERIFY(dialog.rect().contains(apply->mapTo(&dialog,QPoint())));if(qEnvironmentVariableIsSet("SYY_CAPTURE_CLOSURE")){QDir().mkpath("capture");QVERIFY(dialog.grab().save(QString("capture/closure-import-final-%1.png").arg(size.width())));}}
        dialog.findChild<QComboBox*>("closureSheet")->setCurrentIndex(1);QCOMPARE(unit->currentIndex(),0);QVERIFY(!reviewed->isChecked());QVERIFY(dialog.Values().isEmpty());
    }
    void confirmCancelAndStale(){
        MainWindow window;window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);QVERIFY(workspace->OpenScenario("company-closure"));auto cash=workspace->findChild<QLineEdit*>("smartTaxInput_cash");cash->setText("99");auto open=workspace->findChild<QPushButton*>("closureImportBalances");QVERIFY(open);
        QTimer::singleShot(50,[workspace](){auto dialog=workspace->findChild<ClosureBalanceImportDialog*>();QVERIFY(dialog);dialog->SetWorkbook(Example(),"synthetic.xlsx");dialog->reject();});open->click();QCOMPARE(cash->text(),QString("99"));
        QTimer::singleShot(50,[workspace](){auto dialog=workspace->findChild<ClosureBalanceImportDialog*>();QVERIFY(dialog);dialog->SetWorkbook(Example(),"synthetic.xlsx");dialog->findChild<QComboBox*>("closureUnit")->setCurrentIndex(2);ClearDash(*dialog);dialog->findChild<QCheckBox*>("closureReviewed")->setChecked(true);dialog->findChild<QPushButton*>("closureApply")->click();});open->click();QCOMPARE(cash->text(),QString("12345.67"));QVERIFY(workspace->findChild<QLineEdit*>("smartTaxInput_receivables")->text().isEmpty());QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_inventory")->text(),QString("0.00"));QVERIFY(workspace->ResultHtml().isEmpty());
        cash->setText("88");QTimer::singleShot(50,[workspace,cash](){auto dialog=workspace->findChild<ClosureBalanceImportDialog*>();dialog->SetWorkbook(Example(),"synthetic.xlsx");dialog->findChild<QComboBox*>("closureUnit")->setCurrentIndex(2);ClearDash(*dialog);dialog->findChild<QCheckBox*>("closureReviewed")->setChecked(true);cash->setText("77");dialog->findChild<QPushButton*>("closureApply")->click();});open->click();QCOMPARE(cash->text(),QString("77"));
    }
    void actualWorkers(){
        QVERIFY2(!qgetenv("SYY_EXCEL_PARSER_PATH").isEmpty(),"Set SYY_EXCEL_PARSER_PATH; this acceptance test must run a real worker.");
        BusinessWorkbookReader reader;FinancialWorkbook book;QString error;
        for(const char* file:{"closure-balance/annual-yuan.xlsx","closure-balance/quarter-wan.xlsx"}){
            QVERIFY2(reader.Read(QFINDTESTDATA(file),book,error),qPrintable(error));const auto sheet=book.SheetAt(0);QVERIFY(sheet);auto map=ClosureBalanceImport::Suggest(*sheet);QVERIFY(map.contains("cash"));double value=0;QVERIFY(ClosureBalanceImport::Amount(*sheet,map["cash"],QString(file).contains("wan")?10000:1,value,error));QCOMPARE(value,12345.67);
        }
        QVERIFY(!reader.Read(QFINDTESTDATA("closure-balance/encrypted.xlsx"),book,error));QVERIFY(!error.isEmpty());
        QTemporaryDir dir;const auto corrupt=dir.filePath("corrupt.xlsx");QFile f(corrupt);QVERIFY(f.open(QIODevice::WriteOnly));f.write("not a workbook");f.close();QVERIFY(!reader.Read(corrupt,book,error));QVERIFY(!error.isEmpty());
        ClosureBalanceImportDialog dialog;dialog.show();QVERIFY(dialog.Start(corrupt));QVERIFY(!dialog.Start(corrupt));QTRY_VERIFY(dialog.findChild<QLabel*>("closureImportStatus")->text().startsWith(QStringLiteral("导入失败")));QVERIFY(dialog.Values().isEmpty());
        QVERIFY2(!qgetenv("SYY_PDF_PARSER_PATH").isEmpty(),"Set SYY_PDF_PARSER_PATH to the real PDFium worker.");
        for(bool scan:{false,true}){
            const auto path=dir.filePath(scan?"scanned.pdf":"text.pdf");{QPdfWriter pdf(path);pdf.setResolution(72);QPainter p(&pdf);p.setFont(QFont("SimSun",12));if(scan){QImage image(300,80,QImage::Format_RGB32);image.fill(Qt::white);QPainter text(&image);text.drawText(5,30,"Image only, no PDF text");text.end();p.drawImage(30,30,image);}else{p.drawText(30,30,QStringLiteral("资产负债表 合成企业 2026-06-30 单位：元"));p.drawText(30,60,QStringLiteral("项目"));p.drawText(220,60,QStringLiteral("期末余额"));p.drawText(30,90,QStringLiteral("货币资金"));p.drawText(220,90,"12345.67");}p.end();}
            const bool ok=reader.Read(path,book,error);if(scan){QVERIFY(!ok);QVERIFY(!error.isEmpty());}else{QVERIFY2(ok,qPrintable(error));QVERIFY(book.SheetCount()>0);bool amountFound=false;for(int s=0;s<book.SheetCount();++s){const auto sheet=book.SheetAt(s);for(int r=0;r<sheet->lastRow();++r)for(int c=0;c<sheet->lastColumn();++c){double value=0;if(ClosureBalanceImport::Amount(*sheet,QPoint(c,r),1,value,error) && value==12345.67)amountFound=true;}}QVERIFY(amountFound);}
        }
    }
    void missingDuplicateAndLimits(){
        ClosureBalanceImportDialog dialog;
        dialog.SetWorkbook(FinancialWorkbook(),"empty.xlsx");QVERIFY(dialog.Values().isEmpty());
        FinancialWorkbook large;large.AddSheet(FinancialWorksheet("large",2001,1));
        dialog.SetWorkbook(large,"large.xlsx");QVERIFY(dialog.Values().isEmpty());
        QVERIFY(dialog.findChild<QLabel*>("closureImportStatus")->text().contains(QStringLiteral("超过预览范围")));
        dialog.SetWorkbook(Example(),"synthetic.xlsx");dialog.show();
        auto unit=dialog.findChild<QComboBox*>("closureUnit");unit->setCurrentIndex(2);ClearDash(dialog);
        auto preview=dialog.findChild<QTableWidget*>("closureMapping");auto source=dialog.findChild<QTableWidget*>("closureSource");
        preview->selectRow(1);source->setCurrentCell(3,2);source->setFocus();QTest::keyClick(source,Qt::Key_Return);
        dialog.findChild<QCheckBox*>("closureReviewed")->setChecked(true);
        QVERIFY(!dialog.findChild<QPushButton*>("closureApply")->isEnabled());
        ClearDash(dialog);unit->setCurrentIndex(1);QVERIFY(!dialog.findChild<QCheckBox*>("closureReviewed")->isChecked());
        double value=0;QString error;FinancialWorksheet boundary("boundary",1,3);
        Number(boundary,0,0,10000000);Number(boundary,0,1,-10000000);Number(boundary,0,2,-10000000.01);
        QVERIFY(ClosureBalanceImport::Amount(boundary,QPoint(0,0),1,value,error));QCOMPARE(value,10000000.0);
        QVERIFY(ClosureBalanceImport::Amount(boundary,QPoint(1,0),1,value,error));QCOMPARE(value,-10000000.0);
        QVERIFY(!ClosureBalanceImport::Amount(boundary,QPoint(2,0),1,value,error));
    }
    void unitScenarioAndAuthorization(){
        WorkAuthorization authorization;authorization.Grant({"smart-tax"},60000);
        MainWindow window(nullptr,&authorization);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("company-closure"));
        workspace->findChild<QComboBox*>("smartTaxUnit")->setCurrentIndex(1);
        auto open=workspace->findChild<QPushButton*>("closureImportBalances");
        QTimer::singleShot(50,[workspace](){auto dialog=workspace->findChild<ClosureBalanceImportDialog*>();dialog->SetWorkbook(Example(),"synthetic.xlsx");dialog->findChild<QComboBox*>("closureUnit")->setCurrentIndex(2);ClearDash(*dialog);dialog->findChild<QCheckBox*>("closureReviewed")->setChecked(true);dialog->findChild<QPushButton*>("closureApply")->click();});
        open->click();QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_cash")->text(),QString("12345.67"));QVERIFY(workspace->ResultHtml().isEmpty());
        QTimer::singleShot(50,[workspace,&authorization](){auto dialog=workspace->findChild<ClosureBalanceImportDialog*>();dialog->SetWorkbook(Example(),"synthetic.xlsx");authorization.Deny();});
        open->click();QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_cash")->text(),QString("12345.67"));
        authorization.Grant({"smart-tax"},60000);
        QTimer::singleShot(50,[workspace](){auto dialog=workspace->findChild<ClosureBalanceImportDialog*>();dialog->SetWorkbook(Example(),"synthetic.xlsx");dialog->findChild<QComboBox*>("closureUnit")->setCurrentIndex(2);ClearDash(*dialog);dialog->findChild<QCheckBox*>("closureReviewed")->setChecked(true);QVERIFY(workspace->OpenScenario("salary"));dialog->findChild<QPushButton*>("closureApply")->click();});
        open->click();QVERIFY(!workspace->findChild<QLineEdit*>("smartTaxInput_cash"));QVERIFY(workspace->ResultHtml().isEmpty());
    }
};
QTEST_MAIN(ClosureBalanceTest)
#include "closure-balance-test.moc"
