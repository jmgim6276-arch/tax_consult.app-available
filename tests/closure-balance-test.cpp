#include <QtTest>
#include <QComboBox>
#include <QDesktopServices>
#include <QCheckBox>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QScrollArea>
#include <QScrollBar>
#include <QTimer>
#include <QFileDialog>
#include <QPdfWriter>
#include <QPainter>
#include <QJsonDocument>
#include <QJsonObject>
#include <functional>
#include <limits>
#include "closurebalanceimport.h"
#include "dialogs/closurebalanceimportdialog.h"
#include "businessworkbookreader.h"
#include "smarttaxworkspace.h"
#include "mainwindow.h"

static void Text(FinancialWorksheet& sheet,int row,int col,const QString& text){FinancialCell cell;cell.type=FinancialCellText;cell.text=text;sheet.SetCell(row,col,cell);}
static void Number(FinancialWorksheet& sheet,int row,int col,double value){FinancialCell cell;cell.type=FinancialCellNumber;cell.number=value;sheet.SetCell(row,col,cell);}
static FinancialWorkbook Book(const FinancialWorksheet& sheet){FinancialWorkbook book;book.AddSheet(sheet);return book;}
static FinancialWorksheet Example(const QString& unit=QStringLiteral("元"))
{
    FinancialWorksheet sheet(QStringLiteral("资产负债表"),8,6);
    Text(sheet,0,0,QStringLiteral("匿名企业 / 2026年二季度 / 单位：")+unit);
    Text(sheet,1,1,QStringLiteral("期初余额"));Text(sheet,1,2,QStringLiteral("期末余额"));
    Text(sheet,1,4,QStringLiteral("年初余额"));Text(sheet,1,5,QStringLiteral("期末余额"));
    Text(sheet,2,0,QStringLiteral("存货"));Number(sheet,2,1,900);Number(sheet,2,2,0);
    Text(sheet,3,0,QStringLiteral("货币资金"));Number(sheet,3,1,99);Number(sheet,3,2,unit==QStringLiteral("万元")?1.234567:12345.67);
    Text(sheet,3,3,QStringLiteral("未分配利润"));Number(sheet,3,4,18);Number(sheet,3,5,unit==QStringLiteral("万元")?-2:-20000);
    Text(sheet,4,0,QStringLiteral("应收账款"));Text(sheet,4,2,"-");
    Text(sheet,5,0,QStringLiteral("资产总计"));Number(sheet,5,2,unit==QStringLiteral("万元")?10:100000);
    Text(sheet,5,3,QStringLiteral("负债合计"));Number(sheet,5,5,unit==QStringLiteral("万元")?3:30000);
    return sheet;
}
// Retains only the customer's layout pattern: no customer names, IDs or amounts.
static FinancialWorksheet WidePdfLayout()
{
    FinancialWorksheet sheet(QStringLiteral("资产负债表-PDF-1"),39,14);
    Text(sheet,0,7,QStringLiteral("资产负债表"));Text(sheet,3,13,QStringLiteral("单位：元"));
    Text(sheet,4,4,QStringLiteral("期末余额"));Text(sheet,4,5,QStringLiteral("年初余额"));
    Text(sheet,4,12,QStringLiteral("期末余额"));Text(sheet,4,13,QStringLiteral("年初余额"));
    const QList<QPair<QString,QPoint>> fields={
        {QStringLiteral("货币资金"),{0,6}},{QStringLiteral("应收账款"),{0,9}},
        {QStringLiteral("存货"),{0,14}},{QStringLiteral("固定资产账面价值"),{1,26}},
        {QStringLiteral("无形资产"),{0,31}},{QStringLiteral("其他应收款"),{0,13}},
        {QStringLiteral("短期借款"),{7,6}},{QStringLiteral("长期借款"),{7,18}},
        {QStringLiteral("应付账款"),{7,8}},{QStringLiteral("应付职工薪酬"),{7,10}},
        {QStringLiteral("应交税费"),{7,11}},{QStringLiteral("其他应付款"),{7,14}},
        {QStringLiteral("实收资本（或股本）"),{8,31}},{QStringLiteral("资本公积"),{7,32}},
        {QStringLiteral("盈余公积"),{7,33}},{QStringLiteral("未分配利润"),{7,34}},
        {QStringLiteral("资产合计"),{0,37}},{QStringLiteral("30负债合计"),{7,23}}};
    for(int i=0;i<fields.size();++i) {
        const auto p=fields.at(i).second;const int closing=p.x()<7?4:12;
        Text(sheet,p.y(),p.x(),fields.at(i).first);
        Number(sheet,p.y(),closing-2,i+1); // Row numbers must never become balances.
        Number(sheet,p.y(),closing,(i+1)*101.25);
        Number(sheet,p.y(),closing+1,90000+i); // Distinct opening balances.
    }
    return sheet;
}
static void Choose(const QString& path)
{
    const QString absolute=QFileInfo(path).absoluteFilePath();
    QTimer::singleShot(0,[absolute](){
        auto chooser=qobject_cast<QFileDialog*>(QApplication::activeModalWidget());
        QVERIFY(chooser);QVERIFY(QFileInfo(absolute).isFile());
        chooser->setDirectory(QFileInfo(absolute).absolutePath());chooser->selectFile(absolute);
        auto name=chooser->findChild<QLineEdit*>("fileNameEdit");QVERIFY(name);name->setText(absolute);
        QTimer::singleShot(100,chooser,[chooser,absolute](){
            QVERIFY(QMetaObject::invokeMethod(chooser,"accept",Qt::DirectConnection));
        });
    });
}
class OnImportShown : public QObject {
public:
    std::function<void()> action;bool ran=false;
    bool eventFilter(QObject* object,QEvent* event) override {
        if(!ran && event->type()==QEvent::Show && object->objectName()=="closureBalanceImport"){
            ran=true;action();
        }
        return false;
    }
};
class ClosureBalanceTest : public QObject {
    Q_OBJECT
public slots:
    void Capture(const QUrl&) {}
private slots:
    void init(){QDesktopServices::setUrlHandler("file",this,"Capture");}
    void cleanup(){QDesktopServices::unsetUrlHandler("file");}
    void initTestCase(){
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
    }
    void longWideTableAndNetBalances(){
        const auto sheet=WidePdfLayout();auto map=ClosureBalanceImport::Suggest(sheet);
        QCOMPARE(map.size(),18);QCOMPARE(map["shortLoans"],QPoint(12,6));QCOMPARE(map["capital"],QPoint(12,31));
        QCOMPARE(map["totalAssets"],QPoint(4,37));QCOMPARE(map["totalLiabilities"],QPoint(12,23));
        QMap<QString,double> values;QString error;
        QVERIFY2(ClosureBalanceImport::Extract(Book(sheet),values,error),qPrintable(error));
        QCOMPARE(values.size(),18);QCOMPARE(values["shortLoans"],708.75);QCOMPARE(values["retainedProfit"],1620.0);
        QCOMPARE(values["totalAssets"],1721.25);QCOMPARE(values["totalLiabilities"],1822.5);
        auto net=Example();Text(net,6,0,QStringLiteral("固定资产"));Number(net,6,2,900);
        Text(net,7,0,QStringLiteral("固定资产净值"));Number(net,7,2,700);
        QVERIFY2(ClosureBalanceImport::Extract(Book(net),values,error),qPrintable(error));QCOMPARE(values["fixedAssets"],700.0);
        FinancialWorksheet longTable(QStringLiteral("资产负债表"),45,3);
        Text(longTable,1,1,QStringLiteral("年初金额"));Text(longTable,1,2,QStringLiteral("期末金额"));
        Text(longTable,40,0,QStringLiteral("货币资金"));Number(longTable,40,1,900);Number(longTable,40,2,1234.56);
        QVERIFY2(ClosureBalanceImport::Extract(Book(longTable),values,error),qPrintable(error));QCOMPARE(values["cash"],1234.56);
    }
    void defaultsUnitsAndSheetSelection(){
        FinancialWorkbook book;FinancialWorksheet cover(QStringLiteral("说明"),2,2);book.AddSheet(cover);
        FinancialWorksheet income(QStringLiteral("利润表"),3,3);Text(income,0,2,QStringLiteral("期末余额"));
        Text(income,1,0,QStringLiteral("货币资金"));Number(income,1,2,999999);book.AddSheet(income);book.AddSheet(Example());
        QMap<QString,double> values;QString error;
        QVERIFY2(ClosureBalanceImport::Extract(book,values,error),qPrintable(error));
        QCOMPARE(values.size(),18);QCOMPARE(values["cash"],12345.67);QCOMPARE(values["inventory"],0.0);
        QCOMPARE(values["receivables"],0.0);QCOMPARE(values["payroll"],0.0);QCOMPARE(values["retainedProfit"],-20000.0);
        QVERIFY2(ClosureBalanceImport::Extract(Book(Example(QStringLiteral("万元"))),values,error),qPrintable(error));
        QCOMPARE(values["cash"],12345.67);QCOMPARE(values["retainedProfit"],-20000.0);
        auto unspecified=Example();Text(unspecified,0,0,QStringLiteral("匿名资产负债表"));
        QVERIFY(ClosureBalanceImport::Extract(Book(unspecified),values,error));QCOMPARE(values["cash"],12345.67);
    }
    void pdfHeaderAlignmentAndBlankSafety(){
        FinancialWorksheet sheet(QStringLiteral("资产负债表-PDF-1"),3,5);
        Text(sheet,0,4,QStringLiteral("期末余额"));Text(sheet,1,1,QStringLiteral("货币资金"));Number(sheet,1,3,1234.56);
        QMap<QString,double> values;QString error;
        QVERIFY2(ClosureBalanceImport::Extract(Book(sheet),values,error),qPrintable(error));QCOMPARE(values["cash"],1234.56);
        Text(sheet,0,2,QStringLiteral("年初余额"));
        QVERIFY(ClosureBalanceImport::Extract(Book(sheet),values,error));QCOMPARE(values["cash"],0.0);
        Text(sheet,0,2,QString());Text(sheet,0,3,QStringLiteral("行次"));
        QVERIFY(ClosureBalanceImport::Extract(Book(sheet),values,error));QCOMPARE(values["cash"],0.0);
        FinancialWorksheet twoSided(QStringLiteral("资产负债表"),2,6);
        Text(twoSided,0,0,QStringLiteral("资产"));Text(twoSided,0,2,QStringLiteral("期末余额"));
        Text(twoSided,0,3,QStringLiteral("负债与权益"));Text(twoSided,0,5,QStringLiteral("期末余额"));
        Text(twoSided,1,0,QStringLiteral("货币资金"));Number(twoSided,1,2,1234.56);
        QVERIFY(ClosureBalanceImport::Extract(Book(twoSided),values,error));QCOMPARE(values["cash"],1234.56);
    }
    void explicitHeaderUnitsAreNeverDefaulted(){
        const QStringList closing={QStringLiteral("期末余额"),QStringLiteral("期末数"),QStringLiteral("期末金额"),
            QStringLiteral("年末余额"),QStringLiteral("年末数"),QStringLiteral("年末金额"),QStringLiteral("本期期末余额"),
            QStringLiteral("本年期末余额"),QStringLiteral("本年末余额"),QStringLiteral("本月末余额"),QStringLiteral("期末"),QStringLiteral("年末")};
        QMap<QString,double> values;QString error;
        for(const auto& header:closing)for(int headerRow:{1,30})for(const auto& unit:{QStringLiteral("元"),QStringLiteral("万元")}) {
            FinancialWorksheet sheet(QStringLiteral("资产负债表"),35,3);
            Text(sheet,headerRow,1,QStringLiteral("年初余额"));
            Text(sheet,headerRow,2,header+QStringLiteral("（人民币")+unit+QStringLiteral("）"));
            Text(sheet,headerRow+1,0,QStringLiteral("货币资金"));
            Number(sheet,headerRow+1,1,999);Number(sheet,headerRow+1,2,2.5);
            QVERIFY2(ClosureBalanceImport::Extract(Book(sheet),values,error),qPrintable(header+error));
            QCOMPARE(values["cash"],unit==QStringLiteral("万元")?25000.0:2.5);
        }
        // A declaration below row 25 is still authoritative, and a later
        // conflicting or unsupported declaration must not silently become yuan.
        FinancialWorksheet sheet(QStringLiteral("资产负债表"),36,3);
        Text(sheet,28,0,QStringLiteral("单位：万元"));Text(sheet,30,2,QStringLiteral("期末"));
        Text(sheet,31,0,QStringLiteral("货币资金"));Number(sheet,31,2,2.5);
        QVERIFY2(ClosureBalanceImport::Extract(Book(sheet),values,error),qPrintable(error));QCOMPARE(values["cash"],25000.0);
        Text(sheet,0,0,QStringLiteral("单位：元"));
        QVERIFY(!ClosureBalanceImport::Extract(Book(sheet),values,error));QVERIFY(values.isEmpty());
        Text(sheet,0,0,QString());
        for(const auto& unit:{QStringLiteral("千元"),QStringLiteral("百元"),QStringLiteral("亿元")}) {
            Text(sheet,28,0,QStringLiteral("单位：")+unit);
            QVERIFY(!ClosureBalanceImport::Extract(Book(sheet),values,error));QVERIFY(values.isEmpty());
            Text(sheet,28,0,QString());Text(sheet,30,2,QStringLiteral("期末（")+unit+QStringLiteral("）"));
            QVERIFY(!ClosureBalanceImport::Extract(Book(sheet),values,error));QVERIFY(values.isEmpty());
            Text(sheet,30,2,QStringLiteral("期末"));
        }
    }
    void amountFormatsAndLimits(){
        FinancialWorksheet sheet("amount",1,12);
        Text(sheet,0,0,"1,234.56");Text(sheet,0,1,QStringLiteral("（1,234.56）"));Text(sheet,0,2,QStringLiteral("－"));
        Text(sheet,0,3,"12,34.56");Text(sheet,0,4,"#VALUE!");Number(sheet,0,5,0.001);
        Number(sheet,0,6,1000000000);Number(sheet,0,7,-1000000000);Number(sheet,0,8,1000000000.001);
        Number(sheet,0,9,-1000000000.001);Text(sheet,0,10,"invalid");
        double value=777;QString error;
        QVERIFY(!ClosureBalanceImport::Amount(sheet,QPoint(0,0),0,value,error));QCOMPARE(value,777.0);
        QVERIFY(ClosureBalanceImport::Amount(sheet,QPoint(0,0),1,value,error));QCOMPARE(value,1234.56);
        QVERIFY(ClosureBalanceImport::Amount(sheet,QPoint(1,0),1,value,error));QCOMPARE(value,-1234.56);
        for(int col:{2,11}){QVERIFY(ClosureBalanceImport::Amount(sheet,QPoint(col,0),1,value,error));QCOMPARE(value,0.0);}
        for(int col:{3,4,8,9,10})QVERIFY(!ClosureBalanceImport::Amount(sheet,QPoint(col,0),1,value,error));
        QVERIFY(ClosureBalanceImport::Amount(sheet,QPoint(5,0),1,value,error));QCOMPARE(value,0.0);
        QVERIFY(ClosureBalanceImport::Amount(sheet,QPoint(6,0),1,value,error));QCOMPARE(value,1000000000.0);
        QVERIFY(ClosureBalanceImport::Amount(sheet,QPoint(7,0),1,value,error));QCOMPARE(value,-1000000000.0);
        QVERIFY(!ClosureBalanceImport::Amount(sheet,QPoint(12,0),1,value,error));
        for(const auto& pair:QList<QPair<double,double>>{{1.005,1.01},{-1.005,-1.01},
            {1.0049,1.00},{-1.0049,-1.00},{1.0051,1.01},{-1.0051,-1.01},
            {999999999.994,999999999.99},{999999999.995,1000000000.0}}) {
            Number(sheet,0,0,pair.first);
            QVERIFY(ClosureBalanceImport::Amount(sheet,QPoint(0,0),1,value,error));QCOMPARE(value,pair.second);
        }
        Number(sheet,0,0,-0.0001005);
        QVERIFY(ClosureBalanceImport::Amount(sheet,QPoint(0,0),10000,value,error));QCOMPARE(value,-1.01);
        for(double raw:{std::numeric_limits<double>::infinity(),-std::numeric_limits<double>::infinity(),
            std::numeric_limits<double>::quiet_NaN()}) {
            Number(sheet,0,0,raw);QVERIFY(!ClosureBalanceImport::Amount(sheet,QPoint(0,0),1,value,error));
        }
    }
    void ambiguityAndReadErrorsNeverBecomeZeros(){
        QMap<QString,double> values;QString error;auto duplicate=Example();
        Text(duplicate,6,0,QStringLiteral("货币资金"));Number(duplicate,6,2,500);
        QVERIFY(!ClosureBalanceImport::Suggest(duplicate).contains("cash"));
        QVERIFY(!ClosureBalanceImport::Extract(Book(duplicate),values,error));QVERIFY(values.isEmpty());
        auto missingHeader=Example();Text(missingHeader,1,2,QStringLiteral("本期发生额"));
        QVERIFY(!ClosureBalanceImport::Extract(Book(missingHeader),values,error));QVERIFY(values.isEmpty());
        auto wrongAmount=Example();Text(wrongAmount,3,2,"#VALUE!");
        QVERIFY(!ClosureBalanceImport::Extract(Book(wrongAmount),values,error));QVERIFY(values.isEmpty());
        auto mixed=Example();Text(mixed,0,3,QStringLiteral("单位：万元"));
        QVERIFY(!ClosureBalanceImport::Extract(Book(mixed),values,error));QVERIFY(values.isEmpty());
        QVERIFY(!ClosureBalanceImport::Extract(Book(Example(QStringLiteral("千元"))),values,error));
        FinancialWorkbook periods;periods.AddSheet(Example());auto another=Example();Number(another,3,2,500);periods.AddSheet(another);
        QVERIFY(!ClosureBalanceImport::Extract(periods,values,error));QVERIFY(values.isEmpty());
        QVERIFY(!ClosureBalanceImport::Extract(FinancialWorkbook(),values,error));QVERIFY(values.isEmpty());
        FinancialWorksheet large("large",2001,1);QVERIFY(!ClosureBalanceImport::Extract(Book(large),values,error));
    }
    void largeBalancesAndFractionalYuan(){
        auto sheet=Example();
        Number(sheet,3,2,13579135.268);Number(sheet,5,2,87654321.568);
        Number(sheet,3,5,-12345678.715);Number(sheet,5,5,54321098.12);
        QMap<QString,double> values;QString error;
        QVERIFY2(ClosureBalanceImport::Extract(Book(sheet),values,error),qPrintable(error));
        QCOMPARE(values["cash"],13579135.27);QCOMPARE(values["totalAssets"],87654321.57);
        QCOMPARE(values["retainedProfit"],-12345678.72);QCOMPARE(values["totalLiabilities"],54321098.12);
        ClosureBalanceImportDialog dialog;QSignalSpy accepted(&dialog,&QDialog::accepted);
        dialog.SetWorkbook(Book(sheet),"anonymous-large.xlsx");QCOMPARE(accepted.count(),1);
        QCOMPARE(dialog.Values(),values);
    }
    void acceptsWithoutReviewControls(){
        ClosureBalanceImportDialog dialog;QSignalSpy accepted(&dialog,&QDialog::accepted);
        QVERIFY(!dialog.findChild<QComboBox*>("closureUnit"));QVERIFY(!dialog.findChild<QCheckBox*>("closureReviewed"));
        QVERIFY(!dialog.findChild<QPushButton*>("closureApply"));
        dialog.SetWorkbook(Book(Example()),"synthetic.xlsx");QCOMPARE(accepted.count(),1);
        QCOMPARE(dialog.Values().size(),18);QCOMPARE(dialog.Values()["cash"],12345.67);QCOMPARE(dialog.Values()["receivables"],0.0);
        auto invalid=Example();Text(invalid,3,2,"#VALUE!");
        dialog.SetWorkbook(Book(invalid),"invalid.xlsx");QVERIFY(dialog.Values().isEmpty());QVERIFY(!dialog.Error().isEmpty());
    }
    void actualWorkers(){
        QVERIFY2(!qgetenv("SYY_EXCEL_PARSER_PATH").isEmpty(),"Real Calamine worker is required.");
        BusinessWorkbookReader reader;FinancialWorkbook book;QString error;QMap<QString,double> values;
        for(const char* file:{"closure-balance/annual-yuan.xlsx","closure-balance/quarter-wan.xlsx"}){
            QVERIFY2(reader.Read(QFINDTESTDATA(file),book,error),qPrintable(error));
            QVERIFY2(ClosureBalanceImport::Extract(book,values,error),qPrintable(error));QCOMPARE(values.size(),18);
            QCOMPARE(values["cash"],12345.67);QCOMPARE(values["receivables"],0.0);QCOMPARE(values["payroll"],0.0);
        }
        QVERIFY(!reader.Read(QFINDTESTDATA("closure-balance/encrypted.xlsx"),book,error));QVERIFY(!error.isEmpty());
        QTemporaryDir dir;const auto corrupt=dir.filePath("corrupt.xlsx");QFile f(corrupt);QVERIFY(f.open(QIODevice::WriteOnly));f.write("not a workbook");f.close();
        QVERIFY(!reader.Read(corrupt,book,error));QVERIFY(!error.isEmpty());
        ClosureBalanceImportDialog dialog;QSignalSpy rejected(&dialog,&QDialog::rejected);QVERIFY(dialog.Start(corrupt));QVERIFY(!dialog.Start(corrupt));
        QTRY_COMPARE(rejected.count(),1);QVERIFY(dialog.Values().isEmpty());QVERIFY(dialog.Error().startsWith(QStringLiteral("导入失败")));
        QVERIFY2(!qgetenv("SYY_PDF_PARSER_PATH").isEmpty(),"Real PDFium worker is required.");
        for(bool scan:{false,true}){
            const auto path=dir.filePath(scan?"scanned.pdf":"text.pdf");
            {QPdfWriter pdf(path);pdf.setResolution(72);QPainter p(&pdf);p.setFont(QFont("SimSun",12));
                if(scan){QImage image(300,80,QImage::Format_RGB32);image.fill(Qt::white);QPainter text(&image);text.drawText(5,30,"Image only, no PDF text");text.end();p.drawImage(30,30,image);}
                else {p.drawText(30,30,QStringLiteral("资产负债表 匿名企业 单位：元"));p.drawText(30,60,QStringLiteral("项目"));p.drawText(220,60,QStringLiteral("期末余额"));p.drawText(30,90,QStringLiteral("货币资金"));p.drawText(220,90,"12345.67");}p.end();}
            const bool ok=reader.Read(path,book,error);
            if(scan){QVERIFY(!ok);QVERIFY(!error.isEmpty());}
            else {
                QVERIFY2(ok,qPrintable(error));
                QVERIFY2(ClosureBalanceImport::Extract(book,values,error),qPrintable(error));QCOMPARE(values["cash"],12345.67);QCOMPARE(values.size(),18);
            }
        }
    }
    void fileSelectionAutofillsAndCancelPreserves(){
        MainWindow window;window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);QVERIFY(workspace->OpenScenario("company-closure"));
        auto cash=workspace->findChild<QLineEdit*>("smartTaxInput_cash");cash->setText("99");
        auto open=workspace->findChild<QPushButton*>("closureImportBalances");QVERIFY(open);
        QTimer::singleShot(0,[](){auto chooser=qobject_cast<QFileDialog*>(QApplication::activeModalWidget());QVERIFY(chooser);chooser->reject();});
        open->click();QCOMPARE(cash->text(),QString("99"));
        Choose(QFINDTESTDATA("closure-balance/annual-yuan.xlsx"));open->click();
        QCOMPARE(cash->text(),QString("12345.67"));QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_receivables")->text(),QString("0.00"));
        QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_payroll")->text(),QString("0.00"));
        QCOMPARE(workspace->findChild<QComboBox*>("smartTaxUnit")->currentIndex(),0);QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(workspace->findChild<QLabel*>("smartTaxStatus")->isVisible());
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);calculate->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
        const QString previous=workspace->ResultHtml();
        QTemporaryDir dir;const auto bad=dir.filePath("bad.xlsx");QFile file(bad);QVERIFY(file.open(QIODevice::WriteOnly));file.write("bad");file.close();
        Choose(bad);open->click();QCOMPARE(cash->text(),QString("12345.67"));QCOMPARE(workspace->ResultHtml(),previous);
        Choose(QFINDTESTDATA("closure-balance/quarter-wan.xlsx"));open->click();QVERIFY(workspace->ResultHtml().isEmpty());
        QCOMPARE(cash->text(),QString("12345.67"));
        // Optional local acceptance input; never store customer data in the repo.
        if(!qgetenv("SYY_CLOSURE_PRIVATE_PDF").isEmpty()) {
            QFile oracle(QString::fromLocal8Bit(qgetenv("SYY_CLOSURE_PRIVATE_ORACLE")));
            QVERIFY(oracle.open(QIODevice::ReadOnly));const auto expected=QJsonDocument::fromJson(oracle.readAll()).object();
            QCOMPARE(expected.size(),18);
            BusinessWorkbookReader reader;FinancialWorkbook book;QString error;QMap<QString,double> values;
            QVERIFY2(reader.Read(QString::fromLocal8Bit(qgetenv("SYY_CLOSURE_PRIVATE_PDF")),book,error),qPrintable(error));
            QVERIFY2(ClosureBalanceImport::Extract(book,values,error),qPrintable(error));
            for(auto it=expected.begin();it!=expected.end();++it)
                QVERIFY2(values.value(it.key())==it.value().toDouble(),qPrintable(it.key()+QStringLiteral(" private mapper mismatch")));
            Choose(QString::fromLocal8Bit(qgetenv("SYY_CLOSURE_PRIVATE_PDF")));open->click();
            for(auto it=expected.begin();it!=expected.end();++it) {
                const auto input=workspace->findChild<QLineEdit*>("smartTaxInput_"+it.key());QVERIFY(input);
                QVERIFY2(input->text()==QString::number(it.value().toDouble(),'f',2),qPrintable(it.key()+QStringLiteral(" private source mismatch")));
            }
            for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
                window.resize(size);QCoreApplication::processEvents();QCOMPARE(window.size(),size);
                auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(form);
                QTRY_COMPARE(form->verticalScrollBar()->maximum(),0);QTRY_COMPARE(form->horizontalScrollBar()->maximum(),0);
                const QRect viewport(form->viewport()->mapToGlobal(QPoint()),form->viewport()->size());
                for(const char* name:{"companyClosureFooter","companyClosureSection_3"}) {
                    const auto widget=workspace->findChild<QWidget*>(name);QVERIFY(widget);QVERIFY(widget->isVisible());
                    QVERIFY2(viewport.contains(QRect(widget->mapToGlobal(QPoint()),widget->size())),name);
                }
                // The status is a sibling of the scroll area in the input panel.
                const auto status=workspace->findChild<QLabel*>("smartTaxStatus");QVERIFY(status->isVisible());
                QVERIFY(window.rect().contains(QRect(status->mapTo(&window,QPoint()),status->size())));
            }
            SmartTaxRequest request;request.scenarioId="company-closure";request.unit=SmartTaxRequest::Yuan;
            for(auto it=expected.begin();it!=expected.end();++it)request.values[it.key()]=it.value().toDouble();
            for(const char* id:{"taxpayer","enterprise","region"})
                request.values[id]=workspace->findChild<QComboBox*>(QString("smartTaxInput_")+id)->currentData().toDouble();
            const auto reference=SmartTaxEngine::Calculate(request);QVERIFY2(reference.ok,qPrintable(reference.error));
            for(auto it=expected.begin();it!=expected.end();++it)
                QVERIFY2(reference.inputsInYuan.value(it.key())==it.value().toDouble(),qPrintable(it.key()+QStringLiteral(" private engine mismatch")));
            calculate->click();QTRY_COMPARE(workspace->ResultHtml(),reference.reportHtml);
            qInfo("Private source acceptance: all 18 balances autofilled correctly without confirmation.");
        }
    }
    void verticalPdfRowNumbersDoNotBecomeBalances(){
        // Generic PDF layout splits the vertical index header around the period
        // header row. A blank closing balance must not fall back to its row code.
        FinancialWorksheet generic(QStringLiteral("资产负债表-PDF-1"),5,4);
        Text(generic,0,1,QStringLiteral("行"));Text(generic,1,0,QStringLiteral("资产"));
        Text(generic,1,2,QStringLiteral("期末余额"));Text(generic,1,3,QStringLiteral("年初余额"));
        Text(generic,2,1,QStringLiteral("次"));Text(generic,3,0,QStringLiteral("货币资金"));
        Number(generic,3,1,1);Number(generic,3,2,12345.67);Number(generic,3,3,87654.32);
        Text(generic,4,0,QStringLiteral("资本公积"));Number(generic,4,1,49);
        QMap<QString,double> values;QString error;
        QVERIFY2(ClosureBalanceImport::Extract(Book(generic),values,error),qPrintable(error));
        QCOMPARE(values["capitalReserve"],0.0);QCOMPARE(values["cash"],12345.67);
        QTemporaryDir directory;const QString path=directory.filePath("vertical-rows.pdf");
        {QPdfWriter pdf(path);pdf.setResolution(72);QPainter p(&pdf);p.setFont(QFont("SimSun",12));
            p.drawText(30,30,QStringLiteral("资产负债表 匿名企业 单位：元"));
            p.drawText(30,62,QStringLiteral("资产"));p.drawText(150,53,QStringLiteral("行"));
            p.drawText(150,71,QStringLiteral("次"));p.drawText(240,62,QStringLiteral("期末余额"));
            p.drawText(380,62,QStringLiteral("年初余额"));
            p.drawText(30,105,QStringLiteral("货币资金"));p.drawText(150,105,"1");
            p.drawText(240,105,"12345.67");p.drawText(380,105,"87654.32");
            p.drawText(30,135,QStringLiteral("资本公积"));p.drawText(150,135,"49");p.end();}
        BusinessWorkbookReader reader;FinancialWorkbook book;
        QVERIFY2(reader.Read(path,book,error),qPrintable(error));
        QVERIFY2(ClosureBalanceImport::Extract(book,values,error),qPrintable(error));
        QCOMPARE(values["cash"],12345.67);QCOMPARE(values["capitalReserve"],0.0);
    }
    void changedInputsAndAuthorizationRejectStaleFill(){
        WorkAuthorization authorization;authorization.Grant({"smart-tax"},60000);
        MainWindow window(nullptr,&authorization);window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("company-closure"));
        auto cash=workspace->findChild<QLineEdit*>("smartTaxInput_cash");cash->setText("99");
        OnImportShown hook;qApp->installEventFilter(&hook);
        hook.action=[cash](){cash->setText("77");};
        Choose(QFINDTESTDATA("closure-balance/annual-yuan.xlsx"));workspace->findChild<QPushButton*>("closureImportBalances")->click();
        QVERIFY(hook.ran);QCOMPARE(cash->text(),QString("77"));
        hook.ran=false;hook.action=[workspace](){
            auto dialog=workspace->findChild<ClosureBalanceImportDialog*>();QVERIFY(dialog);
            QTimer::singleShot(0,dialog,&QDialog::reject);
        };
        Choose(QFINDTESTDATA("closure-balance/annual-yuan.xlsx"));workspace->findChild<QPushButton*>("closureImportBalances")->click();
        QVERIFY(hook.ran);QCOMPARE(cash->text(),QString("77"));
        hook.ran=false;hook.action=[&authorization](){authorization.Deny();};
        Choose(QFINDTESTDATA("closure-balance/annual-yuan.xlsx"));workspace->findChild<QPushButton*>("closureImportBalances")->click();
        QVERIFY(hook.ran);QCOMPARE(cash->text(),QString("77"));
        // Revoke and re-grant synchronously while the real reader is in flight.
        // A polling Allows() check can miss this entire transition; its old
        // result must still be discarded by the request's authorization revision.
        authorization.Grant({"smart-tax"},60000);hook.ran=false;
        hook.action=[&authorization](){authorization.Deny();authorization.Grant({"smart-tax"},60000);};
        Choose(QFINDTESTDATA("closure-balance/annual-yuan.xlsx"));workspace->findChild<QPushButton*>("closureImportBalances")->click();
        QVERIFY(hook.ran);QVERIFY(authorization.Allows("smart-tax"));QCOMPARE(cash->text(),QString("77"));
        authorization.Grant({"smart-tax"},60000);hook.ran=false;hook.action=[workspace](){QVERIFY(workspace->OpenScenario("salary"));};
        Choose(QFINDTESTDATA("closure-balance/annual-yuan.xlsx"));workspace->findChild<QPushButton*>("closureImportBalances")->click();
        QVERIFY(hook.ran);QVERIFY(!workspace->findChild<QLineEdit*>("smartTaxInput_cash"));QVERIFY(workspace->ResultHtml().isEmpty());
        qApp->removeEventFilter(&hook);
    }
};
int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication app(argc,argv);
    ClosureBalanceTest test;
    return QTest::qExec(&test,argc,argv);
}
#include "closure-balance-test.moc"
