#include <QtTest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QMessageBox>
#include "individualtaxpanel.h"
#include "mainwindow.h"
#include "smarttaxworkspace.h"

class IndividualTaxPanelTest : public QObject
{
    Q_OBJECT
    void Set(IndividualTaxPanel& panel,int index,const QString& key,double value) {
        const auto inputs=panel.Inputs(index);
        if(auto edit=qobject_cast<QLineEdit*>(inputs.value(key)))edit->setText(QString::number(value,'g',15));
        else if(auto combo=qobject_cast<QComboBox*>(inputs.value(key)))combo->setCurrentIndex(combo->findData(value));
        else if(key=="individual")panel.findChild<QRadioButton*>(value==1?"individualBooksIndividual":"individualBooksOrdinary")->setChecked(true);
        else if(key=="deduct")panel.findChild<QCheckBox*>("individualDeduct")->setChecked(value==1);
        else QFAIL(qPrintable("Unknown field: "+key));
    }
    QPushButton* Save(IndividualTaxPanel& panel,int i){return panel.findChild<QPushButton*>("individualSave_"+IndividualTaxPanel::Id(i));}
    QTextBrowser* Output(IndividualTaxPanel& panel,int i){return panel.findChild<QTextBrowser*>("individualResult_"+IndividualTaxPanel::Id(i));}
private slots:
    void completeIndividualOracle() {
        QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
        const auto cases=QJsonDocument::fromJson(file.readAll()).array();int compared=0;
        for(const auto& value:cases){const auto sample=value.toObject();const QString id=sample["scenario"].toString();if(!IndividualTaxPanel::Handles(id))continue;
            SmartTaxScenario scenario;for(int i=0;i<4;++i)if(IndividualTaxPanel::Id(i)==id)scenario=IndividualTaxPanel::Scenario(i);
            for(auto unit:{SmartTaxRequest::Yuan,SmartTaxRequest::TenThousandYuan}){
                SmartTaxRequest request;request.scenarioId=id;request.unit=unit;const auto input=sample["input"].toObject();
                for(const auto& field:scenario.fields){double amount=input.contains(field.id)?input[field.id].toDouble():field.defaultValue;
                    if(unit==SmartTaxRequest::TenThousandYuan && field.kind==SmartTaxField::Money)amount/=10000;request.values[field.id]=amount;}
                const auto result=SmartTaxEngine::Calculate(request);QVERIFY2(result.ok,qPrintable(id+": "+result.error));
                const auto expected=sample["output"].toObject();for(auto it=expected.begin();it!=expected.end();++it){bool found=false;
                    for(const auto& row:result.rows)if(row.id==it.key()){found=true;QVERIFY2(std::abs(row.value-it.value().toDouble())<0.000001,qPrintable(id+" "+it.key()));}QVERIFY(found);}
            }++compared;
        }QCOMPARE(compared,1176);qInfo("Compared 1176 individual oracle cases in yuan and ten-thousand-yuan units");
    }
    void popupConfirmCancelReopenAndExpiry() {
        const QByteArray socialBefore=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA"),deductionBefore=qgetenv("SYY_DEDUCTION_RULES_DATA");
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
        qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(QFINDTESTDATA("../app/deduction-items/rules.json")));
        IndividualTaxPanel panel;panel.show();panel.SetActive(true);Set(panel,3,"gross",5787458);Set(panel,3,"deduct",1);Set(panel,3,"social",407.91);
        auto socialEdit=panel.findChild<QPushButton*>("individualSocialEdit");auto deductionEdit=panel.findChild<QPushButton*>("individualDeductionEdit");
        QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<SocialContributionDialog*>();QVERIFY(dialog);dialog->reject();});socialEdit->click();
        QCOMPARE(qobject_cast<QLineEdit*>(panel.Inputs(3)["social"])->text(),QString("407.91"));
        double social=0,fund=0;
        QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<SocialContributionDialog*>();QVERIFY(dialog);
            dialog->findChild<QPushButton*>("socialConfirm")->click();const auto amounts=SocialContribution::Calculate(dialog->Selection(),0);
            social=amounts.employeeSocial/100.0;fund=amounts.employeeHousing/100.0;});socialEdit->click();
        QCOMPARE(qobject_cast<QLineEdit*>(panel.Inputs(3)["social"])->text().toDouble(),social);
        QCOMPARE(qobject_cast<QLineEdit*>(panel.Inputs(3)["fund"])->text().toDouble(),fund);
        QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<SocialContributionDialog*>();QVERIFY(dialog);QVERIFY(dialog->Selection().IsValid());dialog->reject();});socialEdit->click();
        Set(panel,3,"special",833.67);
        QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<DeductionItemsDialog*>();QVERIFY(dialog);dialog->reject();});deductionEdit->click();
        QCOMPARE(qobject_cast<QLineEdit*>(panel.Inputs(3)["special"])->text(),QString("833.67"));
        double monthly=0,previewMonthly=0;QJsonObject confirmedState;
        QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<DeductionItemsDialog*>();QVERIFY(dialog);
            QTimer::singleShot(20,dialog,[](){for(QWidget* widget:QApplication::topLevelWidgets())if(auto box=qobject_cast<QMessageBox*>(widget))if(box->isVisible())box->button(QMessageBox::Yes)->click();});
            dialog->findChild<QPushButton*>("deductionConfirm")->click();QVERIFY(dialog->Selection().confirmed);monthly=dialog->Selection().result.monthlySpecialCents/100.0;
            previewMonthly=dialog->Selection().result.previewMonthlyCents/100.0;confirmedState=dialog->Selection().state;});deductionEdit->click();
        QCOMPARE(qobject_cast<QLineEdit*>(panel.Inputs(3)["special"])->text().toDouble(),monthly);
        QString reopenedMonthly;bool choicesRestored=true;
        QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<DeductionItemsDialog*>();QVERIFY(dialog);
            reopenedMonthly=dialog->findChild<QLabel*>("deductionMonthlyTotal")->text();
            for(auto group=confirmedState.begin();group!=confirmedState.end();++group){const auto values=group.value().toObject();
                for(auto choice=values.begin();choice!=values.end();++choice)if(choice.value().isBool()){
                    auto box=dialog->findChild<QCheckBox*>("deduction_"+group.key()+"."+choice.key());if(box && box->isChecked()!=choice.value().toBool())choicesRestored=false;}}
            dialog->reject();});deductionEdit->click();
        QCOMPARE(reopenedMonthly,QString::number(previewMonthly,'f',2));QVERIFY(choicesRestored);
        QCOMPARE(qobject_cast<QLineEdit*>(panel.Inputs(3)["special"])->text().toDouble(),monthly);
        panel.Calculate(3);QTRY_VERIFY(Save(panel,3)->isEnabled());
        qputenv("SYY_DEDUCTION_RULES_DATA","Z:/missing-individual-task-rules.json");QVERIFY(panel.ResultHtml().isEmpty());
        panel.Calculate(3);QVERIFY(!Save(panel,3)->isEnabled());QVERIFY(!panel.findChild<QLabel*>("individualStatus")->text().isEmpty());
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",socialBefore);qputenv("SYY_DEDUCTION_RULES_DATA",deductionBefore);
    }
    void workspaceNavigationAndCompleteReport() {
        MainWindow window;window.resize(1248,828);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);QVERIFY(workspace->OpenScenario("individual-fixed"));
        auto panel=static_cast<IndividualTaxPanel*>(workspace->findChild<QWidget*>("individualTaxPanel"));QVERIFY(panel && panel->isVisible());
        Set(*panel,0,"gross",5787458);Set(*panel,0,"assessedMonthly",45525);Set(*panel,0,"exemptMonthly",20000);
        Set(*panel,3,"deduct",1);Set(*panel,3,"social",407.91);
        for(int i=0;i<4;++i){panel->Calculate(i);QTRY_VERIFY(Save(*panel,i)->isEnabled());}
        QTest::qWait(50);
        for(int i=0;i<4;++i){auto output=Output(*panel,i);QVERIFY(output->isVisible());
            QVERIFY2(output->property("individualTextFits").toBool(),qPrintable(QString("section %1, viewport %2x%3, document %4").arg(i).arg(output->viewport()->width()).arg(output->viewport()->height()).arg(output->document()->size().height())));
            QCOMPARE(output->verticalScrollBar()->maximum(),0);QVERIFY(panel->rect().contains(output->mapTo(panel,QPoint(output->width()-1,output->height()-1))));}
        const QString html=workspace->ResultHtml();QVERIFY(html.contains(QStringLiteral("本次参数")));QVERIFY(html.contains("407.91"));
        for(int i=0;i<4;++i)QVERIFY(html.contains(IndividualTaxPanel::Scenario(i).title));
        auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);unit->setCurrentIndex(1);QVERIFY(panel->UsesWan());
        for(const QString& other:QStringList{"salary","business-income","individual-company"}){
            panel->Calculate(0);QTRY_VERIFY(Save(*panel,0)->isEnabled());
            QVERIFY(workspace->OpenScenario(other));QVERIFY(!panel->isVisible());
            QVERIFY(workspace->OpenScenario("individual-fixed"));QVERIFY(panel->isVisible());QVERIFY(workspace->ResultHtml().isEmpty());
            QCOMPARE(qobject_cast<QLineEdit*>(panel->Inputs(0)["gross"])->text(),QString("578.7458"));
            QVERIFY(panel->UsesWan());QVERIFY(panel->findChild<QCheckBox*>("individualDeduct")->isChecked());
            QCOMPARE(qobject_cast<QLineEdit*>(panel->Inputs(3)["social"])->text(),QString("0.040791"));
        }
    }
    void oracleRowsAndCompleteSave() {
        QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));const auto all=QJsonDocument::fromJson(file.readAll()).array();
        IndividualTaxPanel panel;panel.resize(1000,680);panel.show();panel.SetActive(true);
        QTemporaryDir directory;QVERIFY(directory.isValid());
        for(int i=0;i<4;++i){
            QList<QJsonObject> cases;for(const auto& value:all)if(value.toObject()["scenario"].toString()==IndividualTaxPanel::Id(i))cases<<value.toObject();QVERIFY(cases.size()>=3);
            for(int pick:{0,cases.size()/2,cases.size()-1}){
                const auto sample=cases[pick];const auto input=sample["input"].toObject();
                for(const auto& field:IndividualTaxPanel::Scenario(i).fields)Set(panel,i,field.id,field.defaultValue);
                for(const auto& field:IndividualTaxPanel::Scenario(i).fields)
                    if(input.contains(field.id))Set(panel,i,field.id,input[field.id].toDouble());
                panel.Calculate(i);QTRY_VERIFY(Save(panel,i)->isEnabled());
                const auto expected=sample["output"].toObject();const QString plain=Output(panel,i)->toPlainText();
                for(const QString& key:QStringList{"vat","surcharge","incomeTax","tax"}){
                    QVERIFY(expected.contains(key));QVERIFY2(plain.contains(QString::number(expected[key].toDouble(),'f',2)),qPrintable(key+": "+plain));
                }
                QString error;const auto path=directory.filePath("result.html");QVERIFY2(panel.SaveResult(path,&error,i),qPrintable(error));
                QFile saved(path);QVERIFY(saved.open(QIODevice::ReadOnly));QTextDocument doc;doc.setHtml(QString::fromUtf8(saved.readAll()));
                QVERIFY(doc.toPlainText().contains(plain.trimmed()));QVERIFY(doc.toPlainText().contains(QStringLiteral("本次参数")));
                QVERIFY(doc.toPlainText().contains(IndividualTaxPanel::Scenario(i).basis));
                QVERIFY(!panel.SaveResult(directory.path(),&error,i));QVERIFY(!error.isEmpty());
            }
        }
    }
    void invalidationUnitsAndAuthorization() {
        IndividualTaxPanel panel;panel.resize(1000,680);panel.show();bool allowed=true;panel.authorized=[&](){return allowed;};panel.SetActive(true);
        Set(panel,0,"gross",5787458);Set(panel,0,"assessedMonthly",45525);Set(panel,0,"exemptMonthly",20000);Set(panel,0,"levyRate",1.5);
        Set(panel,1,"profitRate",10);Set(panel,2,"levyRate",2);Set(panel,3,"cost",20000);Set(panel,3,"deduct",1);
        Set(panel,3,"social",407.91);Set(panel,3,"fund",336);Set(panel,3,"special",833.67);
        for(int i=0;i<4;++i){panel.Calculate(i);QTRY_VERIFY(Save(panel,i)->isEnabled());}
        const QString before=Output(panel,0)->toPlainText();
        Set(panel,1,"profitRate",11);QVERIFY(Output(panel,1)->toPlainText().isEmpty());QCOMPARE(Output(panel,0)->toPlainText(),before);
        QVERIFY(panel.ChangeUnit(true));QVERIFY(panel.ResultHtml().isEmpty());QCOMPARE(qobject_cast<QLineEdit*>(panel.Inputs(0)["gross"])->text().toDouble(),578.7458);
        panel.Calculate(0);QTRY_VERIFY(Save(panel,0)->isEnabled());QCOMPARE(Output(panel,0)->toPlainText(),before);
        QString error;qobject_cast<QLineEdit*>(panel.Inputs(0)["gross"])->setText("wrong");QVERIFY(!panel.ChangeUnit(false,&error));QVERIFY(panel.UsesWan());
        QVERIFY(!error.isEmpty());panel.Calculate(0);QVERIFY(panel.ResultHtml().isEmpty());QVERIFY(!Save(panel,0)->isEnabled());
        Set(panel,0,"gross",578.7458);panel.Calculate(0);Set(panel,0,"gross",100);QTest::qWait(100);QVERIFY(Output(panel,0)->toPlainText().isEmpty());
        panel.Calculate(0);QTRY_VERIFY(Save(panel,0)->isEnabled());allowed=false;QTest::qWait(200);QVERIFY(panel.ResultHtml().isEmpty());QVERIFY(!Save(panel,0)->isEnabled());
        allowed=true;panel.Calculate(0);panel.SetActive(false);QTest::qWait(100);QVERIFY(panel.ResultHtml().isEmpty());
        panel.SetActive(true);QCOMPARE(qobject_cast<QLineEdit*>(panel.Inputs(0)["gross"])->text(),QString("100"));
    }
    void independentControlsAndMissingArticles() {
        IndividualTaxPanel panel;panel.resize(1000,680);panel.show();panel.SetActive(true);
        for(const auto& key:QStringList{"social","fund","special"})QVERIFY(!panel.Inputs(3)[key]->isEnabled());
        panel.findChild<QCheckBox*>("individualDeduct")->setChecked(true);
        for(const auto& key:QStringList{"social","fund","special"})QVERIFY(panel.Inputs(3)[key]->isEnabled());
        panel.hasArticle=[](const QString& id){return id=="article-2-9";};panel.RefreshArticles();
        for(auto button:panel.findChildren<QPushButton*>("individualArticle"))QCOMPARE(button->isEnabled(),button->property("articleId").toString()=="article-2-9");
        Set(panel,0,"gross",100000);Set(panel,0,"assessedMonthly",0);Set(panel,0,"exemptMonthly",0);panel.Calculate(0);
        QTRY_VERIFY(panel.findChild<QLabel*>("individualStatus")->text().contains(QStringLiteral("至少输入一项")));QVERIFY(panel.ResultHtml().isEmpty());
        Set(panel,0,"gross",-1);panel.Calculate(0);QVERIFY(panel.findChild<QLabel*>("individualStatus")->text().contains(QStringLiteral("大于0")));
    }
};
QTEST_MAIN(IndividualTaxPanelTest)
#include "individual-tax-panel-test.moc"
