#include <QtTest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QCryptographicHash>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QCheckBox>
#include <QTableWidget>
#include <QListWidget>
#include <QPlainTextEdit>
#include <QTextDocument>
#include "dialogs/qgzchdlg.h"
#include "dialogs/deductionitemsdialog.h"
#include "dialogs/socialcontributiondialog.h"
#include "dialogs/annualplanningcontroller.h"
#include "dialogs/stepplaintext.h"
#include "mainwindow.h"
#include "modulecatalog.h"
#include "smarttaxworkspace.h"
#include <QTabBar>
#include <QMessageBox>
#include <QTimer>

namespace {
QMap<QString,double> Inputs(const QJsonObject& item)
{
    QMap<QString,double> values;
    const auto object=item["input"].toObject();
    for (auto it=object.begin();it!=object.end();++it) values[it.key()]=it.value().toDouble();
    return values;
}
QString Narrative(const SmartTaxResult& result)
{
    const int start=result.detailHtml.indexOf("<div ");
    const int body=result.detailHtml.indexOf('>',start)+1;
    return result.detailHtml.mid(body,result.detailHtml.indexOf("</div>",body)-body);
}
void ChooseSocial(QGZCHDlg* dialog,QCheckBox* choice)
{
    const QString data=QFINDTESTDATA("../app/assets/social-contribution/regions.json");
    if(!data.isEmpty())qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",data.toLocal8Bit());
    QTimer::singleShot(0,dialog,[dialog](){
        if(auto popup=dialog->findChild<SocialContributionDialog*>())
            popup->findChild<QPushButton*>("socialConfirm")->click();
    });
    choice->click();
}
}
class QGZCHDialogTest : public QObject
{
    Q_OBJECT
    QJsonArray m_oracle;
private slots:
    void deductionEntry() {
        const QString data=QFINDTESTDATA("../app/deduction-items/rules.json");QVERIFY(!data.isEmpty());
        qputenv("SYY_DEDUCTION_RULES_DATA",data.toLocal8Bit());
        QGZCHDlg dialog;dialog.show();
        auto edit=dialog.findChild<QPushButton*>("deductionItemsEdit");QVERIFY(edit);
        auto field=dialog.findChild<QLineEdit*>("lineEdit_zxfjkc");QVERIFY(field);
        QTimer::singleShot(0,&dialog,[&dialog](){
            if(auto popup=dialog.findChild<DeductionItemsDialog*>())
                popup->findChild<QPushButton*>("deductionCancel")->click();
        });
        edit->click();QCOMPARE(field->text(),QStringLiteral("0"));
        QTimer::singleShot(0,&dialog,[&dialog](){
            if(auto popup=dialog.findChild<DeductionItemsDialog*>()) {
                QTimer::singleShot(20,&dialog,[](){
                    for(QWidget* widget:QApplication::topLevelWidgets())
                        if(auto box=qobject_cast<QMessageBox*>(widget))if(box->isVisible())box->button(QMessageBox::Yes)->click();
                });
                popup->findChild<QPushButton*>("deductionConfirm")->click();
            }
        });
        edit->click();QCOMPARE(field->text(),QStringLiteral("8900.00"));
        qunsetenv("SYY_DEDUCTION_RULES_DATA");
    }
    void initTestCase() {
        QFile file(QFINDTESTDATA("smart-tax-restoration/payroll-oracle.json"));
        QVERIFY(file.open(QIODevice::ReadOnly));
        m_oracle=QJsonDocument::fromJson(file.readAll()).array();
        QVERIFY(!m_oracle.isEmpty());
    }
    void originalThreeModes() {
        QSet<int> modes;
        for (const auto& value:m_oracle) {
            const auto item=value.toObject();
            if (item["scenario"]!="annual-planning" || !item["error"].toString().isEmpty()) continue;
            const auto inputs=Inputs(item);
            const int mode=int(inputs["linked"]);
            if (modes.contains(mode) || inputs["gross"]<300000 || inputs["months"]!=12) continue;
            AnnualPlanningController controller;
            SmartTaxResult result; bool finished=false;
            connect(&controller,&AnnualPlanningController::Completed,this,[&](const SmartTaxResult& r){result=r;finished=true;});
            QVERIFY(controller.Start(inputs));
            QVERIFY(!controller.Start(inputs));
            QTRY_VERIFY(finished); QVERIFY2(result.ok,qPrintable(result.error));
            QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(Narrative(result).toUtf8(),QCryptographicHash::Sha256).toHex()),item["sha256"].toString());
            QGZCHDlg dialog; dialog.SetValues(inputs); dialog.show();
            QSignalSpy shown(&dialog,SIGNAL(CalculationShown()));
            if(mode!=0) {
                auto choice=dialog.findChild<QCheckBox*>(mode==1?"checkBox_sb_change":"checkBox_sbgjj_change");
                QVERIFY(choice);choice->setChecked(false);ChooseSocial(&dialog,choice);
                QVERIFY(choice->isChecked());
                if(mode==1)dialog.findChild<QLineEdit*>("lineEdit_gjj")->setText(QString::number(inputs["fund"],'f',2));
            }
            dialog.findChild<QPushButton*>("pushButton_calc")->click();
            if(mode==0) {
                QCOMPARE(shown.count(),0);
                QVERIFY(dialog.findChild<QLabel*>("status")->text().contains(QStringLiteral("社保配置")));
            } else {
                QTRY_COMPARE(shown.count(),1);
                dialog.findChild<QPushButton*>("pushButton_showAll")->click();
                QVERIFY(dialog.ResultText().contains(QStringLiteral("月工资")));
                auto table=dialog.findChild<QTableWidget*>("tableWidget");
                QCOMPARE(table->rowCount(),3); QCOMPARE(table->columnCount(),6);
                QVERIFY(dialog.findChild<QLineEdit*>("lineEdit_sb")->isReadOnly());
                if(mode==2)QVERIFY(dialog.findChild<QLineEdit*>("lineEdit_gjj")->isReadOnly());
                else QVERIFY(!dialog.findChild<QLineEdit*>("lineEdit_gjj")->isReadOnly());
                for (int row=0;row<table->rowCount();++row) {
                    for(int column=0;column<table->columnCount();++column)
                        QVERIFY(table->item(row,column));
                }
            }
            QDir().mkpath("capture");
            dialog.resize(940,680); QTest::qWait(30);
            QVERIFY(dialog.grab().save(QString("capture/qgzch-mode-%1-940.png").arg(mode)));
            dialog.resize(740,600); QTest::qWait(30);
            QVERIFY(dialog.grab().save(QString("capture/qgzch-mode-%1-740.png").arg(mode)));
            QVERIFY(dialog.findChild<QPushButton*>("pushButton_calc")->isVisible());
            const QString gross=dialog.findChild<QLineEdit*>("lineEdit_zsr")->text();
            dialog.findChild<QPushButton*>("pushButton_reset")->click();
            QVERIFY(dialog.ResultText().isEmpty());
            QCOMPARE(dialog.findChild<QLineEdit*>("lineEdit_zsr")->text(),gross);
            modes.insert(mode);
        }
        QCOMPARE(modes,QSet<int>({0,1,2}));
        qunsetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
    }
    void invalidationAndAuthorization() {
        auto inputs=Inputs(m_oracle[0].toObject());
        AnnualPlanningController controller;
        int completed=0;
        connect(&controller,&AnnualPlanningController::Completed,this,[&](const SmartTaxResult&){++completed;});
        QVERIFY(controller.Start(inputs)); controller.Invalidate();
        QTRY_VERIFY(!controller.IsBusy()); QCOMPARE(completed,0);
        WorkAuthorization authorization;
        controller.SetAuthorization(&authorization);
        QVERIFY(!controller.Start(inputs));
        authorization.Grant(QSet<QString>{"smart-tax"},10000);
        QVERIFY(controller.Start(inputs)); authorization.Deny();
        QTRY_VERIFY(!controller.IsBusy()); QCOMPARE(completed,0);
        QGZCHDlg dialog; dialog.SetValues(inputs); dialog.show();
        QSignalSpy shown(&dialog,SIGNAL(CalculationShown()));
        dialog.findChild<QPushButton*>("pushButton_calc")->click();
        dialog.findChild<QLineEdit*>("lineEdit_zsr")->setText("bad-input");
        QTRY_VERIFY(dialog.findChild<QPushButton*>("pushButton_calc")->isEnabled());
        QCOMPARE(shown.count(),0); QVERIFY(dialog.ResultText().isEmpty());
        dialog.findChild<QPushButton*>("pushButton_calc")->click();
        QTRY_VERIFY(!dialog.findChild<QLabel*>("status")->text().contains(QStringLiteral("正在")));
        QVERIFY(!dialog.findChild<QLabel*>("status")->text().isEmpty());
        QVERIFY(dialog.ResultText().isEmpty());
        dialog.SetAuthorization(&authorization);
        QTRY_VERIFY(!dialog.isVisible());
        QVERIFY(dialog.findChild<QLineEdit*>("lineEdit_zsr")->text().isEmpty());
    }
    void entryAndModes() {
        QCOMPARE(ModuleCatalog::DefaultModules().size(),5);
        QVERIFY(ModuleCatalog::CalculatorDialogs().first().first=="qgzch");
        MainWindow window; window.show();
        window.findChild<QListWidget*>("moduleList")->setCurrentRow(2);
        auto entry=window.findChild<QPushButton*>("calculatorDialog_qgzch"); QVERIFY(entry);
        entry->click();
        auto dialog=window.findChild<QGZCHDlg*>(); QVERIFY(dialog); QVERIFY(dialog->isVisible());
        auto social=dialog->findChild<QCheckBox*>("checkBox_sb_change");
        auto both=dialog->findChild<QCheckBox*>("checkBox_sbgjj_change");
        ChooseSocial(dialog,social); QVERIFY(social->isChecked());
        ChooseSocial(dialog,both); QVERIFY(both->isChecked()); QVERIFY(!social->isChecked());
        ChooseSocial(dialog,social); QVERIFY(social->isChecked()); QVERIFY(!both->isChecked());
        auto monthly=dialog->findChild<QPushButton*>("pushButton_month");QVERIFY(monthly);monthly->click();
        QVERIFY(!dialog->isVisible());
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        auto tabs=workspace->findChild<QTabBar*>();QVERIFY(tabs);
        QCOMPARE(tabs->tabData(tabs->currentIndex()).toString(),QString("monthly-payroll"));
    }
    void stepText() {
        QPlainTextEdit output; int line=0,character=0;
        QStringList text={"<p>工资<strong>100</strong>元</p>","","<p>税额0元</p>"};
        QVERIFY(!StepShowPlainText(line,character,&output,text));
        QCOMPARE(output.toPlainText(),QStringLiteral("工"));
        int iterations=0;
        while (!StepShowPlainText(line,character,&output,text)) QVERIFY(++iterations<100);
        QVERIFY(output.toPlainText().contains(QStringLiteral("税额0元")));
        text.clear(); line=0; character=0;
        QVERIFY(StepShowPlainText(line,character,&output,text));
    }
};
QTEST_MAIN(QGZCHDialogTest)
#include "qgzch-dialog-test.moc"
