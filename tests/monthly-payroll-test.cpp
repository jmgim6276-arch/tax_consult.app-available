#include <QtTest>
#include "monthlypayroll.h"
#include <cmath>
using namespace MonthlyPayroll;
class MonthlyPayrollTest : public QObject
{
    Q_OBJECT
private slots:
    void ordinaryAndCumulative() {
        Request request;
        for(int i=1;i<=12;++i){Month month;month.month=i;month.amount=1000000;month.social=100000;month.special=200000;request.months<<month;}
        const auto r=Calculate(request);QVERIFY(r.ok);QCOMPARE(r.rows.size(),12);
        for(const auto& row:r.rows){QCOMPARE(row.tax,qint64(6000));QCOMPARE(row.net,qint64(894000));}
        QCOMPARE(r.totals.paid,qint64(72000));
        request.prior.gross=1000000;request.prior.social=100000;request.prior.special=200000;request.prior.paid=6000;
        request.months.removeFirst();const auto resumed=Calculate(request);QVERIFY(resumed.ok);
        QCOMPARE(resumed.totals.paid,r.totals.paid);QCOMPARE(resumed.rows.first().tax,qint64(6000));
    }
    void annual60000OfficialExample() {
        Request request;request.year=2021;request.deductionMode=2;
        for(int i=1;i<=12;++i){Month month;month.month=i;month.amount=800000;month.social=200000;request.months<<month;}
        const auto r=Calculate(request);QVERIFY(r.ok);
        for(int i=0;i<10;++i)QCOMPARE(r.rows[i].tax,qint64(0));
        QCOMPARE(r.rows[10].tax,qint64(18000));QCOMPARE(r.rows[11].tax,qint64(18000));
        QCOMPARE(r.totals.paid,qint64(36000));
        request.year=2020;QVERIFY(!Calculate(request).ok);
    }
    void firstIncomeAndNoRefund() {
        Request request;request.year=2020;request.entryMonth=9;request.deductionMode=1;
        Month month;month.month=9;month.amount=4500000;request.months<<month;
        auto r=Calculate(request);QVERIFY(r.ok);QCOMPARE(r.rows[0].basic,qint64(4500000));QCOMPARE(r.rows[0].tax,qint64(0));
        request.deductionMode=0;r=Calculate(request);QVERIFY(r.ok);QCOMPARE(r.rows[0].tax,qint64(148000));
        request.entryMonth=1;request.prior.gross=1000000;request.prior.paid=6000;request.months[0].amount=0;
        r=Calculate(request);QVERIFY(r.ok);QCOMPARE(r.rows[0].tax,qint64(0));QCOMPARE(r.totals.paid,qint64(6000));
    }
    void boundaries() {
        const qint64 limits[]={3600000,14400000,30000000,42000000,66000000,96000000};
        const qint64 taxes[]={108000,1188000,4308000,7308000,14508000,25008000};
        const int rates[]={3,10,20,25,30,35,45};
        for(int i=0;i<6;++i)for(int delta:{-1,0,1}){
            Request request;Month month;month.amount=limits[i]+500000+delta;request.months<<month;
            const auto r=Calculate(request);QVERIFY(r.ok);
            const qint64 expected=taxes[i]+qint64(std::floor(double(delta*(delta<0?rates[i]:rates[i+1]))/100+.5));
            QCOMPARE(r.rows[0].tax,expected);
        }
    }
    void inverseToFen() {
        for(qint64 amount:{0LL,1LL,500000LL,850000LL,4100000LL,14900000LL,100000000LL}){
            Request request;Month month;month.amount=amount;request.months<<month;
            const auto forward=Calculate(request);QVERIFY(forward.ok);
            request.months[0].netToGross=true;request.months[0].amount=forward.rows[0].net;
            const auto inverse=Calculate(request);QVERIFY2(inverse.ok,qPrintable(inverse.error));
            QCOMPARE(inverse.rows[0].net,forward.rows[0].net);
            request.months[0].netToGross=false;request.months[0].amount=inverse.rows[0].gross;
            QCOMPARE(Calculate(request).rows[0].net,forward.rows[0].net);
        }
    }
    void invalidInput() {
        Request request;Month month;request.months<<month;
        QVERIFY(Calculate(request).ok);
        request.months[0].amount=-1;QVERIFY(!Calculate(request).ok);request.months[0].amount=0;
        request.months[0].exempt=1;QVERIFY(!Calculate(request).ok);request.months[0].exempt=0;
        request.months<<month;QVERIFY(!Calculate(request).ok);
        request.months[1].month=3;QVERIFY(!Calculate(request).ok);
        request.months[0].month=2;request.months[1].month=1;QVERIFY(!Calculate(request).ok);
        request.months.clear();QVERIFY(!Calculate(request).ok);
    }
    void inverseWithPriorAndDeductions() {
        Request request;request.prior.gross=9000000;request.prior.social=300000;request.prior.paid=250000;
        Month month;month.month=4;month.amount=3000000;month.exempt=100000;month.social=100000;
        month.special=200000;month.other=50000;month.relief=1000;request.months<<month;
        const auto forward=Calculate(request);QVERIFY(forward.ok);
        request.months[0].netToGross=true;request.months[0].amount=forward.rows[0].net;
        const auto inverse=Calculate(request);QVERIFY(inverse.ok);QCOMPARE(inverse.rows[0].net,forward.rows[0].net);
        request.months[0].netToGross=false;request.months[0].amount=inverse.rows[0].gross;
        QCOMPARE(Calculate(request).rows[0].net,forward.rows[0].net);
        request.deductionMode=1;request.year=2020;QVERIFY(!Calculate(request).ok);
        request.year=2027;QVERIFY(!Calculate(request).ok);
    }
};
QTEST_GUILESS_MAIN(MonthlyPayrollTest)
#include "monthly-payroll-test.moc"
