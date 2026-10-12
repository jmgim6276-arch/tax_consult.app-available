#include <QtTest>
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "monthlypayrollpanel.h"
#include "calamineprocessworkbookreader.h"
#include <QPushButton>
#include <QTableWidget>
#include <QScrollArea>
#include <QScrollBar>
#include <QLabel>
#include <QTabBar>
#include <QLineEdit>
#include <QTemporaryDir>
#include <QFile>
#include <QDir>
#include <QApplication>
#include <QFontMetrics>
class MonthlyPayrollPanelTest : public QObject {
    Q_OBJECT
    static QList<MonthlyEmployeePayroll::Input> Employees(int count) {
        QList<MonthlyEmployeePayroll::Input> rows;
        for(int i=0;i<count;++i){MonthlyEmployeePayroll::Input input;input.name=QStringLiteral("匿名员工%1").arg(i+1);
            input.priorGross=1000000;input.basic=500000;input.priorSocial=100000;input.priorSpecial=200000;input.priorPaid=6000;
            input.amount=1000000;input.social=80000;input.fund=20000;input.special=200000;rows<<input;}
        return rows;
    }
    void CheckGeometry(MainWindow& window,MonthlyPayrollPanel* panel) {
        auto table=panel->findChild<QTableWidget*>("monthlyEmployeeTable");QVERIFY(table);
        auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
        QCOMPARE(outer->verticalScrollBar()->maximum(),0);QCOMPARE(outer->horizontalScrollBar()->maximum(),0);
        QCOMPARE(table->verticalScrollBar()->maximum(),0);QCOMPARE(table->horizontalScrollBar()->maximum(),0);
        QCOMPARE(table->columnCount(),12);
        auto tabs=panel->parentWidget()->findChild<QTabBar*>("smartTaxScenario");QVERIFY(tabs);
        auto firstInstruction=panel->findChild<QLabel*>("monthlyInstruction0");QVERIFY(firstInstruction);
        const int instructionTop=firstInstruction->mapTo(&window,QPoint()).y();
        const int tabsBottom=tabs->mapTo(&window,QPoint(0,tabs->height())).y();
        QVERIFY(instructionTop>=tabsBottom && instructionTop-tabsBottom<=24);
        if(table->rowCount()>0) {
            int rowsHeight=0;for(int row=0;row<table->rowCount();++row)rowsHeight+=table->rowHeight(row);
            QVERIFY(rowsHeight<=table->viewport()->height());
            QVERIFY(table->visualItemRect(table->item(0,6)).bottom()<table->viewport()->height());
        }
        for(int col=0;col<12;++col){QString header=table->horizontalHeaderItem(col)->text();header.remove('\n');QCOMPARE(header,MonthlyEmployeeIo::Headers()[col]);
            QVERIFY(table->columnWidth(col)>0);QVERIFY(!table->isColumnHidden(col));}
        int total=0;for(int col=0;col<12;++col)total+=table->columnWidth(col);QVERIFY(total<=table->viewport()->width());
        for(const char* name:{"monthlyImport","monthlyClearGross","monthlyClearNet","monthlyCalculate","monthlyExport","monthlyClearAll","monthlySummary","monthlyStatus"}) {
            auto widget=panel->findChild<QWidget*>(name);QVERIFY2(widget && widget->isVisible(),name);
            QVERIFY2(window.rect().contains(QRect(widget->mapTo(&window,QPoint()),widget->size())),name);
            for(QWidget* parent=widget->parentWidget();parent && parent!=&window;parent=parent->parentWidget())
                QVERIFY2(parent->rect().contains(QRect(widget->mapTo(parent,QPoint()),widget->size())),name);
        }
        for(int i=0;i<4;++i){auto label=panel->findChild<QLabel*>("monthlyInstruction"+QString::number(i));QVERIFY(label && label->isVisible());QVERIFY(label->height()>=label->heightForWidth(label->width()));}
    }
private slots:
    void initTestCase(){qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(style.readAll()));}
    void wholePageAndCaptures() {
        MainWindow window;window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("monthly-payroll"));
        auto panel=workspace->findChild<MonthlyPayrollPanel*>();QVERIFY(panel);
        const QString captures=QString::fromLocal8Bit(qgetenv("SYY_MONTHLY_CAPTURE_DIR"));if(!captures.isEmpty())QVERIFY(QDir().mkpath(captures));
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
            window.resize(size);QTest::qWait(150);panel->ClearInputs();CheckGeometry(window,panel);
            if(!captures.isEmpty())QVERIFY(window.grab().save(captures+QString("/empty-%1.png").arg(size.width())));
            panel->SetInputs(Employees(3));QVERIFY(panel->Calculate());QTest::qWait(100);CheckGeometry(window,panel);
            auto table=panel->findChild<QTableWidget*>("monthlyEmployeeTable");QCOMPARE(table->item(0,11)->text(),QString("60.00"));QCOMPARE(table->item(0,7)->text(),QString("8940.00"));
            if(!captures.isEmpty())QVERIFY(window.grab().save(captures+QString("/result-%1.png").arg(size.width())));
        }
    }
    void allEmployeesExportAndPageState() {
        MainWindow window;window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("monthly-payroll"));
        auto panel=workspace->findChild<MonthlyPayrollPanel*>();panel->SetInputs(Employees(200));QTest::qWait(150);CheckGeometry(window,panel);
        auto table=panel->findChild<QTableWidget*>("monthlyEmployeeTable");const int shown=table->rowCount();QVERIFY(shown<200);
        panel->findChild<QPushButton*>("monthlyNext")->click();QCOMPARE(table->item(0,0)->text(),QStringLiteral("匿名员工%1").arg(shown+1));
        table->item(0,6)->setText("12000.00");QVERIFY(panel->Calculate());
        QTemporaryDir temp;QString error;const QString path=temp.filePath("all-employees.xlsx");QVERIFY2(workspace->SaveResult(path,&error),qPrintable(error));
        FinancialWorkbook workbook;CalamineProcessWorkbookReader reader;QVERIFY2(reader.Read(path,workbook,error),qPrintable(error));
        QCOMPARE(workbook.SheetAt(0)->lastRow(),202);QCOMPARE(workbook.SheetAt(0)->readText(201,0),QStringLiteral("匿名员工200"));
        QCOMPARE(workbook.SheetAt(0)->readNumber(shown+2,6),12000.0);
        panel->findChild<QPushButton*>("monthlyPrevious")->click();QCOMPARE(table->item(0,0)->text(),QStringLiteral("匿名员工1"));
        table->item(0,8)->setText("900.00");QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(!workspace->SaveResult(path,&error));CheckGeometry(window,panel);
        const QString captures=QString::fromLocal8Bit(qgetenv("SYY_MONTHLY_CAPTURE_DIR"));
        if(!captures.isEmpty())QVERIFY(window.grab().save(captures+"/employees-200-invalidated.png"));
    }
    void originalMonthlyEntryAndScenarioRestoration() {
        MainWindow window;window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("annual-planning"));
        auto income=workspace->findChild<QLineEdit*>("smartTaxInput_gross");QVERIFY(income);income->setText("500000.00");
        workspace->findChild<QPushButton*>("smartTaxAnnualMonthly")->click();QTest::qWait(100);
        auto panel=workspace->findChild<MonthlyPayrollPanel*>();QVERIFY(panel && panel->isVisible());panel->SetInputs(Employees(2));QVERIFY(panel->Calculate());
        QVERIFY(workspace->OpenScenario("salary"));QVERIFY(!panel->isVisible());auto salary=workspace->findChild<QLineEdit*>("smartTaxInput_salary");QVERIFY(salary);salary->setText("10000.00");
        workspace->findChild<QPushButton*>("primaryButton")->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
        QVERIFY(workspace->OpenScenario("monthly-payroll"));QCOMPARE(panel->EmployeeCount(),2);QVERIFY(panel->isVisible());QVERIFY(workspace->ResultHtml().contains("8940.00"));CheckGeometry(window,panel);
        QVERIFY(workspace->OpenScenario("annual-planning"));QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_gross")->text(),QString("500000.00"));
        QVERIFY(workspace->OpenScenario("batch-planning"));QVERIFY(workspace->findChild<QPushButton*>("primaryButton")->isVisible());QVERIFY(!panel->isVisible());
    }
    void largeAmountsAndLongName() {
        MainWindow window;window.show();window.resize(1248,828);auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("monthly-payroll"));
        auto panel=workspace->findChild<MonthlyPayrollPanel*>();auto inputs=Employees(3);
        inputs[0].name=QString(100,QChar(0x7532));inputs[0].amount=100000000000LL;inputs[0].social=100000000000LL;
        panel->SetInputs(inputs);QTest::qWait(150);QVERIFY(panel->Calculate());CheckGeometry(window,panel);
        auto table=panel->findChild<QTableWidget*>("monthlyEmployeeTable");QCOMPARE(table->item(0,6)->text(),QString("1000000000.00"));
        for(int col=1;col<12;++col){QFont font=table->font();font.setPixelSize(11);
            while(font.pixelSize()>9 && QFontMetrics(font).width(table->item(0,col)->text())>table->columnWidth(col)-8)font.setPixelSize(font.pixelSize()-1);
            QVERIFY(QFontMetrics(font).width(table->item(0,col)->text())<=table->columnWidth(col)-8);}
        QFont font=table->font();font.setPixelSize(11);QVERIFY(table->rowHeight(0)>=QFontMetrics(font).boundingRect(QRect(0,0,table->columnWidth(0)-8,10000),Qt::TextWordWrap,inputs[0].name).height()+8);
        const QString captures=QString::fromLocal8Bit(qgetenv("SYY_MONTHLY_CAPTURE_DIR"));
        if(!captures.isEmpty())QVERIFY(window.grab().save(captures+"/long-name-max-money-1248.png"));
    }
};
QTEST_MAIN(MonthlyPayrollPanelTest)
#include "monthly-payroll-panel-test.moc"
