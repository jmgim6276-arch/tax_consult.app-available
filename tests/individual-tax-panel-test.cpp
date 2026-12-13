#include <QtTest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QMessageBox>
#include <QDoubleSpinBox>
#include <QScrollArea>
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
    void authorizedVisualBatch() {
        const QString directory=QString::fromLocal8Bit(qgetenv("SYY_INDIVIDUAL_CAPTURE"));
        if(directory.isEmpty())QSKIP("Native capture is optional and requires the current task's explicit screenshot budget");
        QVERIFY(QDir().mkpath(directory));
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}){
            MainWindow window;window.resize(size);window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("individual-fixed"));
            auto panel=static_cast<IndividualTaxPanel*>(workspace->findChild<QWidget*>("individualTaxPanel"));QVERIFY(panel);
            const QString prefix=directory+"/individual-"+QString::number(size.width());QTest::qWait(100);
            QVERIFY(window.grab().save(prefix+"-empty.png"));
            Set(*panel,0,"gross",5787458);Set(*panel,0,"assessedMonthly",45525);Set(*panel,0,"exemptMonthly",20000);Set(*panel,0,"levyRate",1.5);
            Set(*panel,1,"profitRate",10);Set(*panel,2,"levyRate",2);Set(*panel,3,"cost",20000);Set(*panel,3,"deduct",1);
            Set(*panel,3,"social",407.91);Set(*panel,3,"fund",336);Set(*panel,3,"special",833.67);
            for(int i=0;i<4;++i){panel->Calculate(i);QTRY_VERIFY(Save(*panel,i)->isEnabled());}QTest::qWait(100);
            QVERIFY(window.grab().save(prefix+"-four-results.png"));
            if(size.width()==1248){
                bool captured=false;QTimer::singleShot(80,panel,[&](){auto dialog=panel->findChild<QDialog*>("individualRateDialog");if(dialog){captured=dialog->grab().save(prefix+"-rate-table.png");dialog->reject();}});
                panel->findChild<QPushButton*>("individualRateTable")->click();QVERIFY(captured);
                captured=false;QTimer::singleShot(80,panel,[&](){auto dialog=panel->findChild<SocialContributionDialog*>();if(dialog){captured=dialog->grab().save(prefix+"-social.png");dialog->reject();}});
                panel->findChild<QPushButton*>("individualSocialEdit")->click();QTest::qWait(100);QVERIFY(captured);
                captured=false;QTimer::singleShot(80,panel,[&](){auto dialog=panel->findChild<DeductionItemsDialog*>();if(dialog){captured=dialog->grab().save(prefix+"-deductions.png");dialog->reject();}});
                panel->findChild<QPushButton*>("individualDeductionEdit")->click();QTest::qWait(100);QVERIFY(captured);
            }
            Set(*panel,3,"deduct",0);Set(*panel,3,"individual",0);panel->Calculate(3);QTRY_VERIFY(Save(*panel,3)->isEnabled());QTest::qWait(50);
            QVERIFY(window.grab().save(prefix+"-ordinary-no-deductions.png"));
            auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);QVERIFY(!unit->isVisible());
            unit->setCurrentIndex(1);QCOMPARE(unit->currentIndex(),0);QVERIFY(!panel->UsesWan());
            panel->Calculate(0);QTRY_VERIFY(Save(*panel,0)->isEnabled());QTest::qWait(50);
            QVERIFY(window.grab().save(prefix+"-yuan-only.png"));
            qobject_cast<QLineEdit*>(panel->Inputs(0)["gross"])->clear();panel->Calculate(0);QTest::qWait(50);QVERIFY(window.grab().save(prefix+"-error.png"));
        }
    }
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
    void inlineConfirmCancelReopenAndExpiry() {
        const QByteArray socialBefore=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA"),deductionBefore=qgetenv("SYY_DEDUCTION_RULES_DATA");
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
        qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(QFINDTESTDATA("../app/deduction-items/rules.json")));
        IndividualTaxPanel panel;panel.resize(1100,740);panel.show();panel.SetActive(true);
        Set(panel,3,"gross",5787458);Set(panel,3,"deduct",1);Set(panel,3,"social",407.91);
        auto socialEdit=panel.findChild<QPushButton*>("individualSocialEdit");
        auto deductionEdit=panel.findChild<QPushButton*>("individualDeductionEdit");
        socialEdit->click();auto social=panel.findChild<SocialContributionDialog*>();QVERIFY(social);
        QVERIFY(!social->isWindow());QVERIFY(!QApplication::activeModalWidget());
        social->reject();QCOMPARE(qobject_cast<QLineEdit*>(panel.Inputs(3)["social"])->text(),QString("407.91"));
        socialEdit->click();social=panel.findChild<SocialContributionDialog*>();QVERIFY(social);
        social->findChild<QDoubleSpinBox*>("socialRate_0_0")->setValue(9.0);
        social->findChild<QPushButton*>("socialConfirm")->click();
        const auto expected=SocialContribution::Calculate(social->Selection(),0);
        QCOMPARE(qobject_cast<QLineEdit*>(panel.Inputs(3)["social"])->text().toDouble(),expected.employeeSocial/100.0);
        QCOMPARE(qobject_cast<QLineEdit*>(panel.Inputs(3)["fund"])->text().toDouble(),expected.employeeHousing/100.0);
        socialEdit->click();social=panel.findChild<SocialContributionDialog*>();QVERIFY(social);
        QCOMPARE(social->findChild<QDoubleSpinBox*>("socialRate_0_0")->value(),9.0);social->reject();
        Set(panel,3,"special",833.67);deductionEdit->click();auto deduction=panel.findChild<DeductionItemsDialog*>();QVERIFY(deduction);
        QVERIFY(!deduction->isWindow());QVERIFY(!QApplication::activeModalWidget());deduction->reject();
        QCOMPARE(qobject_cast<QLineEdit*>(panel.Inputs(3)["special"])->text(),QString("833.67"));
        deductionEdit->click();deduction=panel.findChild<DeductionItemsDialog*>();QVERIFY(deduction);
        deduction->findChild<QCheckBox*>("deduction_baby.selected")->setChecked(true);
        QTimer::singleShot(20,deduction,[](){for(QWidget* widget:QApplication::topLevelWidgets())if(auto box=qobject_cast<QMessageBox*>(widget))if(box->isVisible())box->button(QMessageBox::Yes)->click();});
        deduction->findChild<QPushButton*>("deductionConfirm")->click();QVERIFY(deduction->Selection().confirmed);
        const auto selection=deduction->Selection();const double monthly=selection.result.monthlySpecialCents/100.0;
        QCOMPARE(qobject_cast<QLineEdit*>(panel.Inputs(3)["special"])->text().toDouble(),monthly);
        deductionEdit->click();deduction=panel.findChild<DeductionItemsDialog*>();QVERIFY(deduction);
        QCOMPARE(deduction->findChild<QLabel*>("deductionMonthlyTotal")->text(),QString::number(selection.result.previewMonthlyCents/100.0,'f',2));
        for(auto group=selection.state.begin();group!=selection.state.end();++group){const auto values=group.value().toObject();
            for(auto choice=values.begin();choice!=values.end();++choice)if(choice.value().isBool()){
                auto box=deduction->findChild<QCheckBox*>("deduction_"+group.key()+"."+choice.key());if(box)QCOMPARE(box->isChecked(),choice.value().toBool());}}
        deduction->reject();panel.Calculate(3);QTRY_VERIFY(Save(panel,3)->isEnabled());
        qputenv("SYY_DEDUCTION_RULES_DATA","Z:/missing-individual-task-rules.json");QVERIFY(panel.ResultHtml().isEmpty());
        panel.Calculate(3);QVERIFY(!Save(panel,3)->isEnabled());QVERIFY(!panel.findChild<QLabel*>("individualStatus")->text().isEmpty());
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",socialBefore);qputenv("SYY_DEDUCTION_RULES_DATA",deductionBefore);
    }
    void inlineGeometryAndNavigation() {
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
            MainWindow window;window.resize(size);window.show();
            auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("individual-books"));
            auto panel=static_cast<IndividualTaxPanel*>(workspace->findChild<QWidget*>("individualTaxPanel"));QVERIFY(panel);
            Set(*panel,3,"gross",5787458);Set(*panel,3,"deduct",1);Set(*panel,3,"social",407.91);
            for(const QString& name:{QString("individualSocialEdit"),QString("individualDeductionEdit")}) {
                panel->findChild<QPushButton*>(name)->click();QTest::qWait(30);
                auto editor=panel->findChild<QDialog*>();QVERIFY(editor && editor->isVisible());QVERIFY(!editor->isWindow());
                QVERIFY(!QApplication::activeModalWidget());QCOMPARE(window.size(),size);
                QVERIFY(panel->rect().contains(editor->geometry()));
                for(auto child:editor->findChildren<QWidget*>(QString(),Qt::FindDirectChildrenOnly))if(child->isVisible())
                    QVERIFY2(editor->rect().contains(child->geometry()),qPrintable(child->objectName()+" "+QString::number(editor->height())+" "+QString::number(child->geometry().bottom())));
                for(auto scroll:editor->findChildren<QScrollArea*>()) {
                    QCOMPARE(scroll->verticalScrollBar()->maximum(),0);QCOMPARE(scroll->horizontalScrollBar()->maximum(),0);
                }
                QVERIFY(workspace->OpenScenario("salary"));QVERIFY(!editor->isVisible());
                QVERIFY(workspace->OpenScenario("individual-books"));QVERIFY(!panel->findChild<QDialog*>());
                QVERIFY(panel->findChild<QPushButton*>(name)->isVisible());
                QCOMPARE(qobject_cast<QLineEdit*>(panel->Inputs(3)["social"])->text(),QString("407.91"));
            }
            bool allowed=true;panel->authorized=[&](){return allowed;};
            panel->findChild<QPushButton*>("individualSocialEdit")->click();auto editor=panel->findChild<SocialContributionDialog*>();QVERIFY(editor);
            allowed=false;editor->findChild<QPushButton*>("socialConfirm")->click();
            QCOMPARE(qobject_cast<QLineEdit*>(panel->Inputs(3)["social"])->text(),QString("407.91"));
            allowed=true;panel->Calculate(3);panel->findChild<QPushButton*>("individualDeductionEdit")->click();QTest::qWait(100);
            QVERIFY(!Save(*panel,3)->isEnabled());panel->SetActive(false);QVERIFY(!panel->findChild<QDialog*>());
        }
    }
    void workspaceNavigationAndCompleteReport() {
        MainWindow window;window.resize(1248,828);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);QVERIFY(workspace->OpenScenario("individual-fixed"));
        auto panel=static_cast<IndividualTaxPanel*>(workspace->findChild<QWidget*>("individualTaxPanel"));QVERIFY(panel && panel->isVisible());
        Set(*panel,0,"gross",5787458);Set(*panel,0,"assessedMonthly",45525);Set(*panel,0,"exemptMonthly",20000);
        Set(*panel,3,"deduct",1);Set(*panel,3,"social",407.91);
        for(int i=0;i<4;++i){panel->Calculate(i);QTRY_VERIFY(Save(*panel,i)->isEnabled());}
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}){window.resize(size);QTest::qWait(50);
        for(int i=0;i<4;++i){auto output=Output(*panel,i);QVERIFY(output->isVisible());
            QVERIFY2(output->property("individualTextFits").toBool(),qPrintable(QString("section %1, viewport %2x%3, document %4").arg(i).arg(output->viewport()->width()).arg(output->viewport()->height()).arg(output->document()->size().height())));
            QCOMPARE(output->verticalScrollBar()->maximum(),0);QVERIFY(panel->rect().contains(output->mapTo(panel,QPoint(output->width()-1,output->height()-1))));}
        for(auto control:panel->findChildren<QWidget*>())if(control->isVisible() && (qobject_cast<QLineEdit*>(control) || qobject_cast<QPushButton*>(control) || qobject_cast<QComboBox*>(control)))
            QVERIFY2(window.rect().contains(QRect(control->mapTo(&window,QPoint()),control->size())),qPrintable(control->objectName()));
        }
        const QString html=workspace->ResultHtml();QVERIFY(html.contains(QStringLiteral("本次参数")));QVERIFY(html.contains("407.91"));
        for(int i=0;i<4;++i)QVERIFY(html.contains(IndividualTaxPanel::Scenario(i).title));
        auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);QVERIFY(!unit->isVisible());
        auto back=workspace->findChild<QPushButton*>("smartTaxBack");QVERIFY(back);QVERIFY(!back->isVisible());
        QCOMPARE(unit->currentIndex(),0);unit->setCurrentIndex(1);QCOMPARE(unit->currentIndex(),0);QVERIFY(!panel->UsesWan());
        QCOMPARE(qobject_cast<QLineEdit*>(panel->Inputs(0)["gross"])->text(),QString("5787458"));
        for(const QString& other:QStringList{"salary","business-income","individual-company"}){
            panel->Calculate(0);QTRY_VERIFY(Save(*panel,0)->isEnabled());
            QVERIFY(panel->ChangeUnit(true));
            QCOMPARE(qobject_cast<QLineEdit*>(panel->Inputs(0)["gross"])->text(),QString("578.7458"));
            QVERIFY(workspace->OpenScenario(other));QVERIFY(!panel->isVisible());
            if(other!="salary") { QVERIFY(back->isVisible());QVERIFY(unit->isVisible()); }
            QVERIFY(workspace->OpenScenario("individual-fixed"));QVERIFY(panel->isVisible());QVERIFY(workspace->ResultHtml().isEmpty());
            QVERIFY(!unit->isVisible());QVERIFY(!back->isVisible());QCOMPARE(unit->currentIndex(),0);QVERIFY(!panel->UsesWan());
            QVERIFY(panel->findChild<QCheckBox*>("individualDeduct")->isChecked());
            QCOMPARE(qobject_cast<QLineEdit*>(panel->Inputs(0)["gross"])->text(),QString("5787458"));
            QCOMPARE(qobject_cast<QLineEdit*>(panel->Inputs(3)["social"])->text(),QString("407.91"));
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
    void formulaBranchesAndHelp() {
        IndividualTaxPanel panel;panel.resize(1000,680);panel.show();panel.SetActive(true);
        Set(panel,0,"gross",5787458);Set(panel,0,"assessedMonthly",45525);Set(panel,0,"exemptMonthly",20000);Set(panel,0,"levyRate",1.5);
        Set(panel,1,"profitRate",10);Set(panel,2,"levyRate",2);Set(panel,3,"cost",20000);Set(panel,3,"deduct",1);
        Set(panel,3,"social",407.91);Set(panel,3,"fund",336);Set(panel,3,"special",833.67);
        for(int i=0;i<4;++i){panel.Calculate(i);QTRY_VERIFY(Save(panel,i)->isEnabled());}
        QVERIFY(Output(panel,0)->toPlainText().contains("67487.35"));QVERIFY(Output(panel,1)->toPlainText().contains("67685.24"));QVERIFY(Output(panel,2)->toPlainText().contains("94783.13"));
        for(int i=0;i<3;++i)QVERIFY(!Output(panel,i)->toPlainText().contains(QStringLiteral("－附加税")));
        const auto books=Output(panel,3)->toPlainText();QVERIFY2(books.contains("5637810.40"),qPrintable(books));QVERIFY2(books.contains("1590483.64"),qPrintable(books));
        for(const auto& amount:QStringList{"60000.00","4894.92","4032.00","10004.04"})QVERIFY(books.contains(amount));
        Set(panel,0,"gross",100000);panel.Calculate(0);QTRY_VERIFY(Save(panel,0)->isEnabled());QVERIFY(Output(panel,0)->toPlainText().contains(QStringLiteral("未超免征额度")));
        Set(panel,0,"gross",300000);panel.Calculate(0);QTRY_VERIFY(Save(panel,0)->isEnabled());QVERIFY(Output(panel,0)->toPlainText().contains(QStringLiteral("基数＝核定额度－免征额度")));
        Set(panel,3,"deduct",0);Set(panel,3,"cost",400000);panel.Calculate(3);QTRY_VERIFY(Save(panel,3)->isEnabled());QVERIFY(Output(panel,3)->toPlainText().contains(QStringLiteral("非正所得")));
        Set(panel,3,"cost",0);Set(panel,3,"individual",0);panel.Calculate(3);QTRY_VERIFY(Save(panel,3)->isEnabled());QVERIFY(Output(panel,3)->toPlainText().contains(QStringLiteral("不适用个体户减半")));
        QString rates;QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<QDialog*>("individualRateDialog");if(dialog){rates=dialog->findChild<QTextBrowser*>("individualRateText")->toPlainText();dialog->reject();}});
        panel.findChild<QPushButton*>("individualRateTable")->click();QVERIFY(rates.contains("65500"));QVERIFY(rates.contains("40500"));
        QString costs;QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<SourceInfoDialog*>();if(dialog){costs=dialog->findChild<QTextBrowser*>("sourceInfoText")->toPlainText();dialog->reject();}});
        panel.findChild<QPushButton*>("individualCostHelp")->click();QVERIFY(costs.contains(QStringLiteral("不参与本页计算")));
    }
};
int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    IndividualTaxPanelTest test;return QTest::qExec(&test,argc,argv);
}
#include "individual-tax-panel-test.moc"
