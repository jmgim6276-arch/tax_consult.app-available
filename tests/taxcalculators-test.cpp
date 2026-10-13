#include <QtTest>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <cmath>
#include "taxcalculators.h"
#include "historicaltaxcalculations.h"
using namespace HistoricalTaxCalculations;

class TaxCalculatorsTest : public QObject
{
    Q_OBJECT
private slots:
    void originalOracle();
    void salary2024();
    void rateTables();
    void allocationEdges();
    void separateOnly();
    void legacyLaborSignature();
    void industryRates();
};

void TaxCalculatorsTest::originalOracle()
{
    QFile file(QFINDTESTDATA("smart-tax/oracle.json"));
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QJsonArray cases = QJsonDocument::fromJson(file.readAll()).object()["cases"].toArray();
    QCOMPARE(cases.size(), 3564);
    for (int index = 0; index < cases.size(); ++index) {
        const QJsonObject c = cases[index].toObject();
        const QJsonArray a = c["input"].toArray(), expected = c["output"].toArray();
        const QString kind = c["kind"].toString();
        const double x = a[0].toDouble();
        QJsonArray actual;
        if (kind == "salary") actual = {GetGZGS(x)};
        else if (kind == "bonus") actual = {GetNZJGS(x)};
        else if (kind == "business") actual = {GetCZGTH_GS(x)};
        else if (kind == "labor") {
            double taxable, expense, vat, surcharge, tax;
            int rate = GetLWBC_yjse(x, a[1].toInt(), taxable, expense, vat, surcharge, tax, a[2].toDouble());
            actual = {taxable, expense, vat, surcharge, tax, rate};
        } else if (kind == "comparison") {
            double salaryTax, bonusTax, mergedTax, tax;
            bool merged = GetGZOptgs(x, a[1].toDouble(), salaryTax, bonusTax, mergedTax, tax);
            actual = {salaryTax, bonusTax, mergedTax, tax, merged};
        } else if (kind == "allocation") {
            double salary, bonus, tax, salaryTax;
            bool merged = GetMingsGZNZJ(x, a[1].toDouble(), a[2].toInt(), salary, bonus, tax, salaryTax);
            actual = {salary, bonus, tax, salaryTax, merged};
        } else QFAIL("Unknown original oracle kind");
        QCOMPARE(actual.size(), expected.size());
        for (int i = 0; i < actual.size(); ++i) {
            if (expected[i].isBool()) QCOMPARE(actual[i].toBool(), expected[i].toBool());
            else QVERIFY2(std::abs(actual[i].toDouble() - expected[i].toDouble()) < 0.000001,
                          qPrintable(kind + " case " + QString::number(index)));
        }
    }
}

void TaxCalculatorsTest::salary2024()
{
    // Annual TAXABLE income, after deductions; not monthly gross salary.
    // Independent 2024 applicable statutory table; source recorded in docs/tax-calculators-extraction-20260922.md.
    const double amounts[] = {-1, 0, 10000, 36000, 144000, 300000, 420000, 660000, 960000, 1200000};
    const double taxes[] = {0, 0, 300, 1080, 11880, 43080, 73080, 145080, 250080, 358080};
    for (int i = 0; i < 10; ++i)
        QVERIFY(std::abs(GetGZGS(amounts[i]) - taxes[i]) < 0.000001);
    const double bounds[] = {36000,144000,300000,420000,660000,960000};
    const double at[] = {1080,11880,43080,73080,145080,250080};
    const double rates[] = {.03,.10,.20,.25,.30,.35,.45};
    for (int i = 0; i < 6; ++i) {
        QVERIFY(std::abs(GetGZGS(bounds[i]-.01) - (at[i]-.01*rates[i])) < .000001);
        QVERIFY(std::abs(GetGZGS(bounds[i]+.01) - (at[i]+.01*rates[i+1])) < .000001);
    }
}

void TaxCalculatorsTest::rateTables()
{
    typedef void (*RateFunction)(double, int&, int&);
    struct Row { double amount; int rate, deduction; };
    const Row salary[] = {{-1,3,0},{0,3,0},{10000,3,0},{36000,3,0},{36000.01,10,2520},
        {144000,10,2520},{144000.01,20,16920},{300000,20,16920},{300000.01,25,31920},
        {420000,25,31920},{420000.01,30,52920},{660000,30,52920},{660000.01,35,85920},
        {960000,35,85920},{960000.01,45,181920},{1200000,45,181920}};
    const Row bonus[] = {{-1,3,0},{0,3,0},{10000,3,0},{36000,3,0},{36000.01,10,210},
        {144000,10,210},{144000.01,20,1410},{300000,20,1410},{300000.01,25,2660},
        {420000,25,2660},{420000.01,30,4410},{660000,30,4410},{660000.01,35,7160},
        {960000,35,7160},{960000.01,45,15160},{1200000,45,15160}};
    const Row labor[] = {{-1,20,0},{0,20,0},{10000,20,0},{20000,20,0},{20000.01,30,2000},
        {50000,30,2000},{50000.01,40,7000},{1000000,40,7000}};
    const Row business[] = {{-1,5,0},{0,5,0},{10000,5,0},{30000,5,0},{30000.01,10,1500},
        {90000,10,1500},{90000.01,20,10500},{300000,20,10500},{300000.01,30,40500},
        {500000,30,40500},{500000.01,35,65500},{3000000,35,65500}};
    auto check = [](RateFunction function, const Row* rows, int count) {
        for (int i = 0; i < count; ++i) {
            int rate = -99, deduction = -99;
            function(rows[i].amount, rate, deduction);
            QCOMPARE(rate, rows[i].rate); QCOMPARE(deduction, rows[i].deduction);
        }
    };
    check(GetGZSL_KCS, salary, 16); check(GetNZJSL_KCS, bonus, 16);
    check(GetLWBCSL_KCS, labor, 8); check(GetGTHSL_KCS, business, 12);
}

void TaxCalculatorsTest::allocationEdges()
{
    struct Row { double gross, salary, bonus, tax, salaryTax; bool merged; };
    const Row rows[] = {{-1200,-100,0,0,0,true},{0,0,0,0,0,true},{60000,5000,0,0,0,true},
        {600,50,0,0,0,true},{1000000,58350,299800,197690,139140,false}};
    for (const Row& row : rows) {
        double salary=-99, bonus=-99, tax=-99, salaryTax=-99;
        QCOMPARE(GetMingsGZNZJ(row.gross,60000,12,salary,bonus,tax,salaryTax), row.merged);
        QVERIFY(std::abs(salary-row.salary)<.000001); QVERIFY(std::abs(bonus-row.bonus)<.000001);
        QVERIFY(std::abs(tax-row.tax)<.000001); QVERIFY(std::abs(salaryTax-row.salaryTax)<.000001);
    }
}

void TaxCalculatorsTest::separateOnly()
{
    struct Row { double salary, bonus, total; };
    const Row rows[] = {{-100,0,0},{0,0,0},{0,36000,1080},{10000,10000,600},{1200000,1200000,882920}};
    for (const Row& row : rows) {
        double salaryTax,bonusTax,mergedTax,minimum;
        QVERIFY(!GetGZOptgs(row.salary,row.bonus,salaryTax,bonusTax,mergedTax,minimum,true));
        QVERIFY(std::abs(minimum-row.total)<.000001);
        QCOMPARE(mergedTax,minimum); QCOMPARE(salaryTax+bonusTax,minimum);
    }
}

void TaxCalculatorsTest::legacyLaborSignature()
{
    // Function pointer proves the original seven-argument signature remains available.
    typedef int (*LegacyLabor)(double,int,double&,double&,double&,double&,double&);
    LegacyLabor function = &GetLWBC_yjse;
    const double amounts[] = {-100,0,800,1010,4040,101000,1000000};
    for (double amount : amounts) for (int region = 0; region < 3; ++region) {
        double a,b,c,d,e,aa,bb,cc,dd,ee;
        QCOMPARE(function(amount,region,a,b,c,d,e),GetLWBC_yjse(amount,region,aa,bb,cc,dd,ee,.5));
        QCOMPARE(a,aa); QCOMPARE(b,bb); QCOMPARE(c,cc); QCOMPARE(d,dd); QCOMPARE(e,ee);
    }
}

void TaxCalculatorsTest::industryRates()
{
    struct Row { const char* industry; int rate; const char* description; };
    const Row rows[] = {
        {"畜牧业",9,"一般纳税人销售非自产的畜牧初级产品，适用9%的增值税税率，如一般纳税人的商贸企业从养殖户手中收购生猪后直接销售，适用9%的税率"},
        {"咨询服务",6,"咨询服务属于现代服务，一般纳税人从事现代服务的，增值税税率6%"},
        {"批发业",13,"一般纳税人从事批发零售的，增值税税率13%"},
        {"物业服务",6,"一般纳税人从事物业服务的，增值税税率6%"},
        {"动产租赁",13,"一般纳税人出租动产的，如机械设备、汽车等，增值税税率13%"},
        {"",0,"unchanged"},{"0",0,"unchanged"},{"-1",0,"unchanged"},
        {"未登记行业",0,"unchanged"}};
    for (const Row& row : rows) {
        QString description = "unchanged";
        QCOMPARE(GetYBNSR_ZZSSL(QString::fromUtf8(row.industry),description),row.rate);
        QCOMPARE(description,QString::fromUtf8(row.description));
    }
    QString description = "unchanged";
    QCOMPARE(GetYBNSR_ZZSSL(QString(10000,QChar('X')),description),0);
    QCOMPARE(description,QString("unchanged"));
}
QTEST_GUILESS_MAIN(TaxCalculatorsTest)
#include "taxcalculators-test.moc"
