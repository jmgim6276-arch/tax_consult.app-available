#include <QtTest>
#include "monthlypayrollpanel.h"
#include "financialworkbook.h"
#include "calamineprocessworkbookreader.h"
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QTemporaryDir>
#include <QFile>
using namespace MonthlyEmployeePayroll;
class MonthlyEmployeeTest : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase() {
        const QString path=QString::fromLocal8Bit(qgetenv("SYY_MONTHLY_FIXTURE_PATH"));if(path.isEmpty())return;
        QList<Input> inputs;for(int i=1;i<=3;++i){Input input;input.name=QStringLiteral("匿名员工%1").arg(i);
            input.priorGross=1000000;input.basic=500000;input.priorSocial=100000;input.priorSpecial=200000;input.priorPaid=6000;
            input.social=80000;input.fund=20000;input.special=200000;input.amount=-1;inputs<<input;}
        QFile file(path);QVERIFY(file.open(QIODevice::WriteOnly));const QByteArray bytes=MonthlyEmployeeIo::Workbook(inputs,nullptr,PriorPeriodBasic);
        QCOMPARE(file.write(bytes),qint64(bytes.size()));
    }
    void ordinaryPriorAndCurrent() {
        Input input;input.name=QStringLiteral("匿名员工甲");input.priorGross=1000000;input.basic=500000;
        input.priorSocial=100000;input.priorSpecial=200000;input.priorPaid=6000;
        input.amount=1000000;input.social=100000;input.special=200000;
        const auto result=Calculate({input},PriorPeriodBasic);QVERIFY(result.ok);
        QCOMPARE(result.rows[0].tax,qint64(6000));QCOMPARE(result.rows[0].net,qint64(894000));
        input.basic=1000000;const auto current=Calculate({input},CurrentPeriodBasic);QVERIFY(current.ok);
        QCOMPARE(current.tax,result.tax);QCOMPARE(current.net,result.net);
        input.basic=6000000;QCOMPARE(Calculate({input},PriorPeriodBasic).rows[0].cumulativeBasic,qint64(6000000));
    }
    void inverseAndBoundaries() {
        const qint64 limits[]={3600000,14400000,30000000,42000000,66000000,96000000};
        const qint64 taxes[]={108000,1188000,4308000,7308000,14508000,25008000};
        for(int i=0;i<6;++i)for(int delta:{-1,0,1}) {
            Input input;input.name="anonymous";input.amount=limits[i]+500000+delta;
            const auto forward=Calculate({input},PriorPeriodBasic);QVERIFY(forward.ok);
            // A one-fen move at these boundaries rounds to the same tax fen.
            QCOMPARE(forward.tax,taxes[i]);input.netToGross=true;input.amount=forward.net;
            const auto inverse=Calculate({input},PriorPeriodBasic);QVERIFY(inverse.ok);QCOMPARE(inverse.net,forward.net);
        }
        Input input;input.name="anonymous";input.priorGross=9000000;input.basic=1500000;input.priorPaid=250000;
        input.social=100000;input.fund=50000;input.special=200000;input.amount=3000000;
        const auto forward=Calculate({input},PriorPeriodBasic);QVERIFY(forward.ok);
        input.netToGross=true;input.amount=forward.net;QCOMPARE(Calculate({input},PriorPeriodBasic).net,forward.net);
    }
    void zeroNegativeAndNoPartial() {
        Input input;input.name="anonymous";QVERIFY(Calculate({input},PriorPeriodBasic).ok);
        input.priorPaid=10000;QCOMPARE(Calculate({input},PriorPeriodBasic).tax,qint64(0));
        input.social=1000;QCOMPARE(Calculate({input},PriorPeriodBasic).net,qint64(-1000));
        Input invalid=input;invalid.amount=-1;const auto result=Calculate({input,invalid},PriorPeriodBasic);
        QVERIFY(!result.ok);QVERIFY(result.rows.isEmpty());QCOMPARE(result.gross,qint64(0));
        invalid=input;invalid.basic=6000001;QVERIFY(!Calculate({invalid},PriorPeriodBasic).ok);
        qint64 money=0;QVERIFY(ParseMoney("1000000000.00",money));QCOMPARE(money,qint64(100000000000));
        for(const QString& text:{QString(),QString("-1"),QString("0.001"),QString("nan"),QString("1000000000.01")})QVERIFY(!ParseMoney(text,money));
    }
    void importAtomicAndExcelRoundTrip() {
        FinancialWorksheet sheet("anonymous",3,12);const auto headers=MonthlyEmployeeIo::Headers();
        auto text=[&](int row,int col,const QString& value){FinancialCell cell;cell.type=FinancialCellText;cell.text=value;sheet.SetCell(row,col,cell);};
        for(int col=0;col<12;++col)text(0,11-col,headers[col]);
        for(int col=1;col<11;++col)if(col!=7)text(1,11-col,col==6?"10000.00":"0.00");text(1,11,"anonymous");
        FinancialWorkbook book;book.AddSheet(sheet);QList<Input> inputs;QString error;
        QVERIFY2(MonthlyEmployeeIo::ReadWorkbook(book,inputs,error),qPrintable(error));QCOMPARE(inputs.size(),1);QCOMPARE(inputs[0].amount,qint64(1000000));
        const auto previous=inputs;text(1,10,"-1");FinancialWorkbook invalid;invalid.AddSheet(sheet);
        QVERIFY(!MonthlyEmployeeIo::ReadWorkbook(invalid,inputs,error));QCOMPARE(inputs.size(),previous.size());QCOMPARE(inputs[0].amount,previous[0].amount);
        QTemporaryDir temp;QVERIFY(temp.isValid());const QString path=temp.filePath("anonymous.xlsx");
        QFile file(path);QVERIFY(file.open(QIODevice::WriteOnly));const QByteArray bytes=MonthlyEmployeeIo::Workbook(previous,nullptr,PriorPeriodBasic);QVERIFY(bytes.startsWith("PK"));QCOMPARE(file.write(bytes),qint64(bytes.size()));file.close();
        QList<Input> loaded;QVERIFY2(MonthlyEmployeeIo::Read(path,loaded,error),qPrintable(error));QCOMPARE(loaded[0].amount,previous[0].amount);
        const auto result=Calculate(previous,PriorPeriodBasic);QVERIFY(result.ok);
        const QString resultPath=temp.filePath("result.xlsx");QFile resultFile(resultPath);QVERIFY(resultFile.open(QIODevice::WriteOnly));resultFile.write(MonthlyEmployeeIo::Workbook(previous,&result,PriorPeriodBasic));resultFile.close();
        FinancialWorkbook resultBook;CalamineProcessWorkbookReader reader;QVERIFY2(reader.Read(resultPath,resultBook,error),qPrintable(error));
        QCOMPARE(resultBook.SheetAt(0)->readNumber(2,11),150.0);QCOMPARE(resultBook.SheetAt(0)->readNumber(2,7),9850.0);
    }
    void panelEditingInvalidationAndExport() {
        MonthlyPayrollPanel panel(PriorPeriodBasic,true);panel.SetActive(true);panel.resize(1000,650);panel.show();
        Input input;input.name="anonymous";input.amount=1000000;panel.SetInputs({input});QVERIFY(panel.Calculate());
        auto table=panel.findChild<QTableWidget*>("monthlyEmployeeTable");QVERIFY(table);QCOMPARE(table->columnCount(),12);
        QCOMPARE(table->item(0,11)->text(),QString("150.00"));QVERIFY(!panel.ResultHtml().isEmpty());
        table->item(0,7)->setText("9800.00");QVERIFY(panel.ResultHtml().isEmpty());QVERIFY(table->item(0,6)->text().isEmpty());QVERIFY(panel.Calculate());QCOMPARE(table->item(0,7)->text(),QString("9800.00"));
        QTemporaryDir temp;QString error;QVERIFY2(panel.SaveResult(temp.filePath("result.xlsx"),&error),qPrintable(error));
        panel.findChild<QPushButton*>("monthlyClearNet")->click();QVERIFY(!panel.Calculate());QVERIFY(!panel.SaveResult(temp.filePath("stale.xlsx"),&error));
        panel.findChild<QPushButton*>("monthlyClearAll")->click();QCOMPARE(panel.EmployeeCount(),0);
    }
    void failedAndStaleImportPreservesState() {
        MonthlyPayrollPanel panel(PriorPeriodBasic,true);panel.SetActive(true);panel.resize(1000,650);panel.show();
        Input input;input.name="anonymous";input.amount=1000000;panel.SetInputs({input});QVERIFY(panel.Calculate());const QString before=panel.ResultHtml();
        QVERIFY(panel.StartImport("missing.xlsx"));QTRY_VERIFY(!panel.ImportRunning());QCOMPARE(panel.EmployeeCount(),1);QCOMPARE(panel.ResultHtml(),before);
        QVERIFY(panel.StartImport("missing.xlsx"));panel.SetActive(false);panel.SetInputs({input,input});QTRY_VERIFY(!panel.ImportRunning());QCOMPARE(panel.EmployeeCount(),2);
        panel.SetAuthorizationCheck([](){return false;});QVERIFY(!panel.Calculate());QVERIFY(!panel.StartImport("missing.xlsx"));
    }
};
QTEST_MAIN(MonthlyEmployeeTest)
#include "monthly-employee-test.moc"
