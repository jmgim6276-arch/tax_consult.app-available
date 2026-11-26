#include "salarymeasurementpanel.h"
#include <QtTest>
#include <QTimer>
#include <QScrollBar>
#include <QMessageBox>
#include <QTextBlock>
#include <QTextLayout>

class SalaryMeasurementTest : public QObject
{
    Q_OBJECT
private slots:
    void parseMoneyAndUnits();
    void salaryBoundaries_data();
    void salaryBoundaries();
    void bonusBoundaries_data();
    void bonusBoundaries();
    void screenshotBonusAndComparison();
    void resultOrderFromOutputSample();
    void monthlyIncomeAndAnnualRemainder();
    void invalidInputs();
    void independentResultsAndInvalidation();
    void monthsUnitsAndEmptyFund();
    void contributionConfirmationAndCancel();
    void deductionConfirmationAndManualOverride();
    void noAuthorization();
    void fieldsAndIcons();
};
namespace {
QLineEdit* Input(SalaryMeasurementPanel& panel,const char* name)
{
    return panel.findChild<QLineEdit*>(QStringLiteral("smartTaxInput_")+name);
}
QTextBrowser* Browser(SalaryMeasurementPanel& panel,const char* name)
{
    return panel.findChild<QTextBrowser*>(name);
}
}

void SalaryMeasurementTest::parseMoneyAndUnits()
{
    qint64 value=-1;
    QVERIFY(SalaryMeasurement::ParseMoney("",false,true,&value));QCOMPARE(value,qint64(0));
    QVERIFY(!SalaryMeasurement::ParseMoney("",false,false,&value));
    QVERIFY(SalaryMeasurement::ParseMoney("400000.01",false,false,&value));QCOMPARE(value,qint64(40000001));
    QVERIFY(SalaryMeasurement::ParseMoney("40.000001",true,false,&value));QCOMPARE(value,qint64(40000001));
    for(const QString& invalid:QStringList{"-1","NaN","inf","1.001","1000000000.01","abc"})
        QVERIFY2(!SalaryMeasurement::ParseMoney(invalid,false,false,&value),qPrintable(invalid));
    QVERIFY(!SalaryMeasurement::ParseMoney("0.0000001",true,false,&value));
}
void SalaryMeasurementTest::salaryBoundaries_data()
{
    QTest::addColumn<qint64>("taxable");QTest::addColumn<qint64>("tax");
    // Independent values from the progressive annual schedule; input/outputs in fen.
    const qint64 boundaries[]={0,3600000,14400000,30000000,42000000,66000000,96000000};
    const qint64 exact[]={0,108000,1188000,4308000,7308000,14508000,25008000};
    const int ratesAbove[]={3,10,20,25,30,35,45};
    for(int index=0;index<7;++index) {
        if(boundaries[index]>0)QTest::newRow(qPrintable(QString("lower-%1").arg(index)))<<boundaries[index]-100<<exact[index]-ratesAbove[index-1];
        QTest::newRow(qPrintable(QString("exact-%1").arg(index)))<<boundaries[index]<<exact[index];
        QTest::newRow(qPrintable(QString("upper-%1").arg(index)))<<boundaries[index]+100<<exact[index]+ratesAbove[index];
    }
}
void SalaryMeasurementTest::salaryBoundaries()
{
    QFETCH(qint64,taxable);QFETCH(qint64,tax);
    SalaryMeasurement::Input request;request.income=taxable+6000000;
    const auto result=SalaryMeasurement::CalculateWage(request);
    QVERIFY2(result.ok,qPrintable(result.error));QCOMPARE(result.taxable,taxable);QCOMPARE(result.tax,tax);
}
void SalaryMeasurementTest::bonusBoundaries_data()
{
    QTest::addColumn<qint64>("gross");QTest::addColumn<qint64>("tax");
    const qint64 thresholds[]={3600000,14400000,30000000,42000000,66000000,96000000};
    const qint64 exact[]={108000,1419000,5859000,10234000,19359000,32884000};
    const qint64 above[]={339000,2739000,7234000,12159000,22384000,41684000};
    for(int index=0;index<6;++index) {
        QTest::newRow(qPrintable(QString("lower-%1").arg(index)))<<thresholds[index]-1<<exact[index];
        QTest::newRow(qPrintable(QString("exact-%1").arg(index)))<<thresholds[index]<<exact[index];
        QTest::newRow(qPrintable(QString("upper-%1").arg(index)))<<thresholds[index]+1<<above[index];
    }
}
void SalaryMeasurementTest::bonusBoundaries()
{
    QFETCH(qint64,gross);QFETCH(qint64,tax);
    const auto result=SalaryMeasurement::CalculateBonus(gross);QVERIFY(result.ok);QCOMPARE(result.tax,tax);QCOMPARE(result.net,gross-tax);
}
void SalaryMeasurementTest::screenshotBonusAndComparison()
{
    const auto bonus=SalaryMeasurement::CalculateBonus(400000000);
    QVERIFY(bonus.ok);QCOMPARE(bonus.tax,qint64(178484000));QCOMPARE(bonus.net,qint64(221516000));QCOMPARE(bonus.comparisonBonus,qint64(0));
    SalaryMeasurement::Input request;request.income=40000000;request.bonus=400000000;
    request.social=248677;request.fund=239688;
    const auto result=SalaryMeasurement::CalculateComparison(request);
    QVERIFY(result.ok);QCOMPARE(result.wage.tax,qint64(3935924));QCOMPARE(result.mergedTax,qint64(174470829));
    QCOMPARE(result.separateTax,qint64(182419924));QCOMPARE(result.separateTax-result.mergedTax,qint64(7949095));
}
void SalaryMeasurementTest::resultOrderFromOutputSample()
{
    SalaryMeasurementPanel panel;panel.resize(1000,680);panel.show();
    Input(panel,"salary")->setText("400000");Input(panel,"social")->setText("2486.77");
    Input(panel,"fund")->setText("2396.88");Input(panel,"bonus")->setText("4000000");panel.CalculateCombined();
    QTest::qWait(20);
    const auto wage=Browser(panel,"salaryWageResult")->toPlainText().split('\n');
    QCOMPARE(wage.size(),3);QVERIFY(wage[0].startsWith(QStringLiteral("总个税：39359.24元(应纳税所得额：")));
    QVERIFY(wage[1].startsWith(QStringLiteral("总到手：")));QVERIFY(wage[2].startsWith(QStringLiteral("平均每月个税：")));
    QVERIFY(wage[2].contains(QStringLiteral("平均每月到手：")));
    const auto bonus=Browser(panel,"salaryBonusResult")->toPlainText().split('\n');
    QCOMPARE(bonus.size(),3);QCOMPARE(bonus[0],QStringLiteral("个税：1784840.00元，税负率：44.62%，到手：2215160.00元"));
    QCOMPARE(bonus[1],QStringLiteral("年终奖发放金额未踩中“雷区”"));QCOMPARE(bonus[2],QStringLiteral("可直接发放"));
    auto comparison=Browser(panel,"salaryCombinedResult");auto lines=comparison->toPlainText().split('\n');
    QCOMPARE(lines.size(),3);QVERIFY(lines[0].startsWith(QStringLiteral("【合并计税】的个税：")));
    QVERIFY(lines[1].startsWith(QStringLiteral("工资和年终奖分别【单独计税】的个税相加为：")));
    QVERIFY(lines[1].contains("(=39359.24+1784840.00)"));
    QCOMPARE(lines[2],QStringLiteral("【合并计税】的个税比【单独计税】省：79490.95元"));
    // Anonymous high-income case exercises the other direction; the cropped
    // reference does not reveal its wage inputs, so those are not guessed.
    Input(panel,"salary")->setText("4800000");panel.CalculateCombined();QTest::qWait(20);
    lines=comparison->toPlainText().split('\n');
    QCOMPARE(lines[2],QStringLiteral("【单独计税】的个税比【合并计税】省：15160.00元"));
    for(auto block=comparison->document()->begin();block.isValid();block=block.next())
        QCOMPARE(block.layout()->lineCount(),1);
    Input(panel,"salary")->setText("60000");Input(panel,"social")->clear();Input(panel,"fund")->clear();
    Input(panel,"bonus")->setText("36000");panel.CalculateCombined();
    QVERIFY(comparison->toPlainText().contains(QStringLiteral("【合并计税】与【单独计税】的个税相同（精确到分）")));
}
void SalaryMeasurementTest::monthlyIncomeAndAnnualRemainder()
{
    SalaryMeasurement::Input request;request.annual=false;request.months=6;request.income=800000;
    auto wage=SalaryMeasurement::CalculateWage(request);QVERIFY(wage.ok);QCOMPARE(wage.gross,qint64(4800000));QCOMPARE(wage.tax,qint64(54000));
    auto details=SalaryMeasurement::MonthlyDetails(wage);QVERIFY(details.ok);QCOMPARE(details.rows.size(),6);
    QCOMPARE(details.totals.gross,wage.gross);QCOMPARE(details.totals.paid,wage.tax);
    request.annual=true;request.income=24000001;wage=SalaryMeasurement::CalculateWage(request);
    details=SalaryMeasurement::MonthlyDetails(wage);QVERIFY(details.ok);QCOMPARE(details.rows.size(),12);
    QCOMPARE(details.totals.gross,qint64(24000001));QCOMPARE(details.rows.last().gross,qint64(2000001));
    QCOMPARE(details.totals.paid,wage.tax);
    QVERIFY(details.rows.first().tax!=details.rows.last().tax); // Cumulative withholding, not annual tax / 12.
}
void SalaryMeasurementTest::invalidInputs()
{
    SalaryMeasurement::Input request;QVERIFY(!SalaryMeasurement::CalculateWage(request).ok);
    request.income=-1;QVERIFY(!SalaryMeasurement::CalculateWage(request).ok);
    request.income=100000;request.fund=100001;QVERIFY(!SalaryMeasurement::CalculateWage(request).ok);
    request.fund=0;request.social=-1;QVERIFY(!SalaryMeasurement::CalculateWage(request).ok);
    request.social=0;request.months=0;QVERIFY(!SalaryMeasurement::CalculateWage(request).ok);
    request.months=12;request.linked=2;QVERIFY(!SalaryMeasurement::CalculateWage(request).ok);
    QVERIFY(!SalaryMeasurement::CalculateBonus(0).ok);QVERIFY(!SalaryMeasurement::CalculateBonus(-1).ok);
}
void SalaryMeasurementTest::independentResultsAndInvalidation()
{
    SalaryMeasurementPanel panel;panel.resize(1000,680);panel.show();
    Input(panel,"bonus")->setText("4000000");panel.CalculateBonus();
    QVERIFY(Browser(panel,"salaryBonusResult")->toPlainText().contains("1784840.00"));
    QVERIFY(Browser(panel,"salaryWageResult")->toPlainText().isEmpty());
    Input(panel,"salary")->setText("240000");panel.CalculateWage();
    QVERIFY(Browser(panel,"salaryWageResult")->toPlainText().contains("19080.00"));
    QVERIFY(!Browser(panel,"salaryBonusResult")->toPlainText().isEmpty());
    panel.CalculateCombined();QVERIFY(!Browser(panel,"salaryCombinedResult")->toPlainText().isEmpty());
    Input(panel,"special")->setText("1000");
    QVERIFY(Browser(panel,"salaryWageResult")->toPlainText().isEmpty());
    QVERIFY(Browser(panel,"salaryCombinedResult")->toPlainText().isEmpty());
    QVERIFY(!Browser(panel,"salaryBonusResult")->toPlainText().isEmpty());
    panel.CalculateWage();Input(panel,"bonus")->setText("36000");
    QVERIFY(Browser(panel,"salaryBonusResult")->toPlainText().isEmpty());
    QVERIFY(!Browser(panel,"salaryWageResult")->toPlainText().isEmpty());
    panel.ClearResults();QVERIFY(panel.ResultHtml().isEmpty());QCOMPARE(Input(panel,"salary")->text(),QString("240000"));
}
void SalaryMeasurementTest::monthsUnitsAndEmptyFund()
{
    SalaryMeasurementPanel panel;panel.show();Input(panel,"salary")->setText("8000");
    panel.findChild<QRadioButton*>("salaryIncomeMonthly")->click();
    const auto months=qobject_cast<QComboBox*>(panel.Inputs().value("months"));QVERIFY(months->isVisible());months->setCurrentIndex(5);
    QVERIFY(Input(panel,"fund")->text().isEmpty());QVERIFY(Input(panel,"fund")->placeholderText().isEmpty());
    panel.CalculateWage();QVERIFY(Browser(panel,"salaryWageResult")->toPlainText().contains("540.00"));
    QVERIFY(panel.ChangeUnit(true));QCOMPARE(Input(panel,"salary")->text(),QString("0.800000"));
    panel.CalculateWage();QVERIFY(Browser(panel,"salaryWageResult")->toPlainText().contains("540.00"));
    panel.findChild<QRadioButton*>("salaryIncomeAnnual")->click();QVERIFY(!months->isVisible());
    Input(panel,"salary")->setText("24.000001");panel.CalculateWage();
    panel.findChild<QPushButton*>("salaryMonthlyDetails")->click();
    auto dialog=panel.findChild<QDialog*>("salaryMonthlyDialog");QVERIFY(dialog);
    auto table=dialog->findChild<QTableWidget*>("salaryMonthlyTable");QCOMPARE(table->rowCount(),12);
    QCOMPARE(table->item(11,1)->text(),QString("20000.01"));
    Input(panel,"salary")->setText("25");QVERIFY(!dialog->isVisible());
}
void SalaryMeasurementTest::contributionConfirmationAndCancel()
{
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
    SalaryMeasurementPanel panel;Input(panel,"salary")->setText("240000");panel.CalculateWage();
    const QString before=Browser(panel,"salaryWageResult")->toPlainText();
    QTimer::singleShot(0,&panel,[&panel](){auto dialog=panel.findChild<SocialContributionDialog*>();if(dialog)dialog->reject();});
    panel.findChild<QCheckBox*>("salaryLinkedBoth")->click();
    QVERIFY(!panel.findChild<QCheckBox*>("salaryLinkedBoth")->isChecked());QCOMPARE(Browser(panel,"salaryWageResult")->toPlainText(),before);
    QTimer::singleShot(0,&panel,[&panel](){
        auto dialog=panel.findChild<SocialContributionDialog*>();if(!dialog)return;
        auto region=dialog->findChild<QPushButton*>("socialRegion_heilongjiang");if(region)region->click();
        auto confirm=dialog->findChild<QPushButton*>("socialConfirm");if(confirm)confirm->click();
    });
    panel.findChild<QCheckBox*>("salaryLinkedSocial")->click();
    QVERIFY(panel.findChild<QCheckBox*>("salaryLinkedSocial")->isChecked());QVERIFY(Input(panel,"social")->isReadOnly());
    QVERIFY(!Input(panel,"fund")->isReadOnly());QVERIFY(Input(panel,"fund")->text().isEmpty());
    panel.CalculateWage();QVERIFY(!Browser(panel,"salaryWageResult")->toPlainText().isEmpty());
    const QString old=Input(panel,"social")->text();Input(panel,"salary")->setText("120000");
    QVERIFY(Input(panel,"social")->text()!=old);QVERIFY(Browser(panel,"salaryWageResult")->toPlainText().isEmpty());
    qunsetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
}
void SalaryMeasurementTest::deductionConfirmationAndManualOverride()
{
    qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(QFINDTESTDATA("../app/deduction-items/rules.json")));
    SalaryMeasurementPanel panel;Input(panel,"salary")->setText("500000");Input(panel,"special")->setText("3000");
    QTimer::singleShot(0,&panel,[&panel](){auto dialog=panel.findChild<DeductionItemsDialog*>();if(dialog)dialog->reject();});
    panel.findChild<QToolButton*>("salaryFieldHelp_special")->click();QCOMPARE(Input(panel,"special")->text(),QString("3000"));
    QTimer::singleShot(0,&panel,[&panel](){
        auto dialog=panel.findChild<DeductionItemsDialog*>();if(!dialog)return;
        QTimer::singleShot(20,&panel,[](){
            for(QWidget* widget:QApplication::topLevelWidgets())if(auto box=qobject_cast<QMessageBox*>(widget))
                if(box->isVisible())box->button(QMessageBox::Yes)->click();
        });
        dialog->findChild<QPushButton*>("deductionConfirm")->click();
    });
    panel.findChild<QToolButton*>("salaryFieldHelp_special")->click();
    QCOMPARE(Input(panel,"special")->text(),QString("8900.00"));panel.CalculateWage();
    QVERIFY(Browser(panel,"salaryWageResult")->toPlainText().contains("46580.00"));
    Input(panel,"special")->setText("3000");panel.CalculateWage();
    QVERIFY(Browser(panel,"salaryWageResult")->toPlainText().contains("69080.00"));
    QVERIFY(!Input(panel,"special")->property("computedFieldState").isValid());
    qunsetenv("SYY_DEDUCTION_RULES_DATA");
}
void SalaryMeasurementTest::noAuthorization()
{
    SalaryMeasurementPanel panel;panel.authorized=[](){return false;};Input(panel,"bonus")->setText("4000000");panel.CalculateBonus();
    QVERIFY(panel.ResultHtml().isEmpty());QVERIFY(panel.findChild<QLabel*>("salaryMeasurementError")->text().contains(QStringLiteral("无有效权限")));
}
void SalaryMeasurementTest::fieldsAndIcons()
{
    SalaryMeasurementPanel panel;panel.resize(1000,680);panel.show();QTest::qWait(20);
    const int right=Input(panel,"salary")->mapTo(&panel,QPoint(Input(panel,"salary")->width(),0)).x();
    for(const char* key:{"social","fund","special","bonus"})
        QCOMPARE(Input(panel,key)->mapTo(&panel,QPoint(Input(panel,key)->width(),0)).x(),right);
    for(bool edit:{false,true}) {
        const auto image=(edit?FieldIcons::edit():FieldIcons::help()).pixmap(20,20).toImage();
        QVERIFY(!image.isNull());
        int left=0,rightHalf=0;
        for(int y=0;y<image.height();++y)for(int x=0;x<image.width();++x)if(qAlpha(image.pixel(x,y))>0)
            x<image.width()/2?++left:++rightHalf;
        QVERIFY(left>0);QVERIFY(rightHalf>0);
    }
}
QTEST_MAIN(SalaryMeasurementTest)
#include "salary-measurement-test.moc"
