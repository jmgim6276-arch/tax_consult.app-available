#include <QtTest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QCryptographicHash>
#include <QTemporaryDir>
#include <QTimer>
#include <QCheckBox>
#include <QMessageBox>
#include <QAbstractButton>
#include "personalinvoicepanel.h"
#include "smarttaxworkspace.h"
#include "mainwindow.h"
#include <QScrollArea>
#include <QScrollBar>

namespace {
QLineEdit* Field(PersonalInvoicePanel* panel,PersonalInvoicePanel::Area area,const QString& key)
{return panel->findChild<QLineEdit*>(QStringLiteral("personalInvoiceInput_%1_%2").arg(int(area)).arg(key));}
PersonalInvoicePanel::Area Area(const QString& id)
{return id.startsWith("personal-business")?PersonalInvoicePanel::Business:id=="labor-net"?PersonalInvoicePanel::Net:
    id=="labor-settlement"?PersonalInvoicePanel::Settlement:PersonalInvoicePanel::Payments;}
void Fill(PersonalInvoicePanel* panel,const QString& id,const QMap<QString,double>& values)
{
    panel->Activate(id);const auto area=Area(id);
    if(area==PersonalInvoicePanel::Business) {
        panel->findChild<QRadioButton*>(values.value("assessed")>0?"personalInvoiceAssessed":"personalInvoiceActual")->setChecked(true);
        Field(panel,area,"amount")->setText(QString::number(values.value(id.endsWith("-net")?"net":"gross"),'f',2));
    }
    if(values.contains("region"))panel->findChild<QComboBox*>("personalInvoiceRegion")->setCurrentIndex(int(values["region"]));
    if(values.contains("surchargeFactor")) {
        auto combo=panel->findChild<QComboBox*>("personalInvoiceSurcharge");combo->setCurrentIndex(combo->findData(values["surchargeFactor"]));
    }
    for(auto it=values.begin();it!=values.end();++it)if(auto field=Field(panel,area,it.key()))field->setText(QString::number(it.value(),'f',2));
}
QMap<QString,double> Values(const QJsonObject& object)
{QMap<QString,double> values;for(auto it=object.begin();it!=object.end();++it)values[it.key()]=it.value().toDouble();return values;}
QJsonArray Cases(const QString& path)
{QFile file(path);if(!file.open(QIODevice::ReadOnly))return {};return QJsonDocument::fromJson(file.readAll()).array();}
}

class PersonalInvoiceTest : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase(){
        QApplication::setStyle(QStringLiteral("Fusion"));
        QApplication::setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(QStringLiteral(":/styles/styles.qss"));QVERIFY(style.open(QIODevice::ReadOnly));
        qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
    }
    void originalOutputAndImmutableSave()
    {
        const auto cases=Cases(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json"));QVERIFY(!cases.isEmpty());int checked=0;
        for(const QString id:{"labor-net","personal-business","personal-business-net"}) {
            QList<QJsonObject> selected;for(const auto& item:cases)if(item.toObject()["scenario"]==id)selected<<item.toObject();QVERIFY(selected.size()>=3);
            for(int index:{0,selected.size()/2,selected.size()-1}) {
                SmartTaxWorkspace workspace;QVERIFY(workspace.OpenScenario(id));
                auto panel=workspace.findChild<PersonalInvoicePanel*>("personalInvoicePanel");QVERIFY(panel);panel->SetActive(true);
                Fill(panel,id,Values(selected[index]["input"].toObject()));const auto request=panel->Request(Area(id));
                QCOMPARE(request.unit,SmartTaxRequest::Yuan);QCOMPARE(request.scenarioId,id);
                const auto result=SmartTaxEngine::Calculate(request);QVERIFY2(result.ok,qPrintable(result.error));
                const auto narrative=result.detailHtml.mid(result.detailHtml.indexOf(QStringLiteral("<h3>原版计算过程与说明</h3>")));
                const int start=narrative.indexOf("'>")+2;const auto originalText=narrative.mid(start,narrative.size()-start-6);
                QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(originalText.toUtf8(),QCryptographicHash::Sha256).toHex()),selected[index]["sha256"].toString());
                panel->Calculate(Area(id));QTRY_VERIFY(!panel->AreaHtml(Area(id)).isEmpty());
                QVERIFY(panel->AreaHtml(Area(id)).contains(originalText));
                QTextDocument expected;expected.setHtml(originalText);
                auto compact=panel->findChild<QTextBrowser*>(QStringLiteral("personalInvoiceResult_%1").arg(int(Area(id))));
                QString preview=compact->toPlainText();
                if(id=="labor" || id=="labor-payments") {
                    const double count=id=="labor"?1:request.values.value("payments");
                    double vat=0;for(const auto& row:result.rows)if(row.id=="vat")vat=row.value;
                    const QString extra=QStringLiteral("单次不含税金额 ⓘ：%1 元").arg((request.values.value("gross")-vat)/count,0,'f',2);
                    QVERIFY(preview.endsWith(extra));preview.chop(extra.size());
                }
                QCOMPARE(preview.simplified(),expected.toPlainText().simplified());
                QTemporaryDir directory;QString error;const QString path=directory.filePath("result.html");
                QVERIFY2(panel->SaveResult(Area(id),path,&error),qPrintable(error));QFile saved(path);QVERIFY(saved.open(QIODevice::ReadOnly));
                QCOMPARE(saved.readAll(),panel->AreaHtml(Area(id)).toUtf8());++checked;
            }
        }
        QCOMPARE(checked,9);
    }
    void copyResultsAndMaterialActions()
    {
        PersonalInvoicePanel panel;panel.SetActive(true);
        panel.render=[](const SmartTaxResult&,const QString& id){return QStringLiteral("<html><body><p>%1 完整结果</p></body></html>").arg(id);};
        QApplication::clipboard()->setText("sentinel");
        QVERIFY(!panel.CopyResult(PersonalInvoicePanel::Payments));
        for(const QString id:{"personal-business","labor-payments","labor-net","labor-settlement"}) {
            const auto area=Area(id);
            Fill(&panel,id,{{"gross",30000},{"net",20000},{"payments",2},{"assessed",1},{"profitRate",10},
                {"prepaid",0},{"salaryAnnual",240000},{"social",400},{"fund",100},{"special",1000}});
            panel.Calculate(area);QTRY_VERIFY(!panel.AreaHtml(area).isEmpty());
            auto copy=panel.findChild<QPushButton*>(QStringLiteral("personalInvoiceCopy_%1").arg(int(area)));
            QVERIFY(copy);QVERIFY(copy->isEnabled());copy->click();
            QCOMPARE(QApplication::clipboard()->mimeData()->html(),panel.AreaHtml(area));
            QTextDocument document;document.setHtml(panel.AreaHtml(area));
            QCOMPARE(QApplication::clipboard()->text(),document.toPlainText());
            panel.Clear(area);QVERIFY(!copy->isEnabled());QVERIFY(!panel.CopyResult(area));
        }
        QPushButton available("available"),missing("missing");missing.setEnabled(false);
        int count=0;connect(&available,&QPushButton::clicked,[&count](){++count;});
        panel.SetMaterialActions({&available,&missing});
        auto links=panel.findChildren<QPushButton*>("personalInvoiceMaterialLink");QCOMPARE(links.size(),2);
        links[0]->click();QCOMPARE(count,1);QVERIFY(!links[1]->isEnabled());
        panel.SetActive(false);links[0]->click();QCOMPARE(count,1);
        panel.SetMaterialActions({});QVERIFY(panel.findChildren<QPushButton*>("personalInvoiceMaterialLink").isEmpty());
        panel.SetActive(true);
        panel.SetReferenceLink("test","Article",true,[&count](){++count;});
        auto reference=panel.findChild<QPushButton*>("personalInvoiceReference_test");QVERIFY(reference);
        reference->click();QCOMPARE(count,2);
        panel.SetReferenceLink("test","Article",false,[&count](){++count;});
        QCOMPARE(panel.findChildren<QPushButton*>("personalInvoiceReference_test").size(),1);
        QVERIFY(!reference->isEnabled());reference->click();QCOMPARE(count,2);
        panel.SetReferenceLink("test","Article",true,[&count](){++count;});
        panel.SetActive(false);reference->click();QCOMPARE(count,2);
    }
    void materialHostRefreshAndNavigation()
    {
        QTemporaryDir directory;QVERIFY(directory.isValid());
        QFile index(directory.filePath("index.json"));QVERIFY(index.open(QIODevice::WriteOnly));
        index.write(R"({"schemaVersion":1,"entries":[{"id":"missing","title":"Missing fixture","collection":"contracts","path":"missing.docx","scenarios":["labor"]}],"relatedCategories":{"labor":["test-category"]}})");index.close();
        const auto old=qgetenv("SYY_LIBRARY_PATH");qputenv("SYY_LIBRARY_PATH",directory.path().toLocal8Bit());
        SmartTaxWorkspace workspace;qputenv("SYY_LIBRARY_PATH",old);
        QVERIFY(workspace.OpenScenario("labor"));
        auto panel=workspace.findChild<PersonalInvoicePanel*>("personalInvoicePanel");QVERIFY(panel);panel->SetActive(true);
        QSignalSpy browse(&workspace,SIGNAL(BrowseMaterialsRequested(QString)));
        auto links=panel->findChildren<QPushButton*>("personalInvoiceMaterialLink");QCOMPARE(links.size(),2);
        for(auto link:links) {
            if(link->property("resourceId").toString()=="missing")QVERIFY(!link->isEnabled());
            if(link->property("resourceCategory").toString()=="test-category")link->click();
        }
        QCOMPARE(browse.size(),1);QCOMPARE(browse.first().first().toString(),QStringLiteral("test-category"));
        QVERIFY(workspace.OpenScenario("salary"));QVERIFY(workspace.OpenScenario("labor"));panel->SetActive(true);
        QCOMPARE(panel->findChildren<QPushButton*>("personalInvoiceMaterialLink").size(),2);
        QVERIFY(workspace.OpenScenario("labor-net"));
        QVERIFY(panel->findChildren<QPushButton*>("personalInvoiceMaterialLink").isEmpty());
    }
    void compactReferenceOutputAndGeometry()
    {
        MainWindow window;window.resize(1248,828);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);QVERIFY(workspace->OpenScenario("labor"));
        auto panel=workspace->findChild<PersonalInvoicePanel*>("personalInvoicePanel");QVERIFY(panel);
        panel->SetActive(true);
        QVERIFY(workspace->OpenScenario("personal-business"));
        Fill(panel,"personal-business",{{"gross",52544242},{"assessed",1},{"profitRate",10},{"prepaid",2000},{"region",1}});
        panel->Calculate(PersonalInvoicePanel::Business);QTRY_VERIFY(!panel->AreaHtml(PersonalInvoicePanel::Business).isEmpty());
        QVERIFY(workspace->OpenScenario("labor-payments"));
        Fill(panel,"labor-payments",{{"gross",542544},{"payments",1},{"region",1},{"surchargeFactor",0.5}});
        panel->Calculate(PersonalInvoicePanel::Payments);QTRY_VERIFY(!panel->AreaHtml(PersonalInvoicePanel::Payments).isEmpty());
        QVERIFY(workspace->OpenScenario("labor-net"));
        Fill(panel,"labor-net",{{"net",45445},{"region",1}});
        panel->Calculate(PersonalInvoicePanel::Net);QTRY_VERIFY(!panel->AreaHtml(PersonalInvoicePanel::Net).isEmpty());
        QVERIFY(workspace->OpenScenario("labor-settlement"));
        Fill(panel,"labor-settlement",{{"gross",444454},{"salaryAnnual",0},{"social",402.26},{"fund",168},{"special",5833.67},{"region",1}});
        panel->Calculate(PersonalInvoicePanel::Settlement);QTRY_VERIFY(!panel->AreaHtml(PersonalInvoicePanel::Settlement).isEmpty());
        const auto output=[panel](int area){return panel->findChild<QTextBrowser*>(QStringLiteral("personalInvoiceResult_%1").arg(area));};
        QVERIFY(output(0)->toPlainText().contains("520240.02"));
        QVERIFY(output(1)->toPlainText().contains("164787.69"));QVERIFY(output(1)->toPlainText().contains("372116.00"));
        QVERIFY(output(3)->toPlainText().contains("26075.12"));QVERIFY(output(3)->toPlainText().contains("107653.98"));
        for(int area=0;area<4;++area) {
            QVERIFY(!output(area)->toPlainText().contains(QStringLiteral("本次参数")));
            QVERIFY(panel->AreaHtml(PersonalInvoicePanel::Area(area)).contains(QStringLiteral("本次参数")));
            QTRY_VERIFY2(output(area)->document()->size().height()<=output(area)->viewport()->height()+1,"Compact narrative clipped vertically");
            QVERIFY2(output(area)->document()->idealWidth()<=output(area)->viewport()->width()+1,"Compact narrative clipped horizontally");
        }
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
            window.resize(size);QTest::qWait(50);QCOMPARE(window.size(),size);
            for(auto parent=panel->parentWidget();parent;parent=parent->parentWidget())if(auto scroll=qobject_cast<QScrollArea*>(parent)) {
                QCOMPARE(scroll->verticalScrollBar()->maximum(),0);QCOMPARE(scroll->horizontalScrollBar()->maximum(),0);
            }
            for(int area=0;area<4;++area) {
                QVERIFY(output(area)->document()->size().height()<=output(area)->viewport()->height()+1);
                QVERIFY(output(area)->document()->idealWidth()<=output(area)->viewport()->width()+1);
            }
            const QString capture=QString::fromLocal8Bit(qgetenv("SYY_PERSONAL_CAPTURE"));
            if(!capture.isEmpty()) {
                QDir().mkpath(capture);
                QVERIFY(window.grab().save(QDir(capture).filePath(QStringLiteral("personal-invoice-%1x%2.png").arg(size.width()).arg(size.height()))));
            }
        }
        window.close();
    }
    void monthlyAmountsAndPaymentsOracle()
    {
        SmartTaxWorkspace workspace;QVERIFY(workspace.OpenScenario("labor-settlement"));
        auto panel=workspace.findChild<PersonalInvoicePanel*>("personalInvoicePanel");QVERIFY(panel);panel->SetActive(true);
        Fill(panel,"labor-settlement",{{"gross",100000},{"salaryAnnual",240000},{"social",402.26},{"fund",168},{"special",3000},{"region",1}});
        const auto settlement=panel->Request(PersonalInvoicePanel::Settlement);
        QCOMPARE(settlement.values["social"],402.26);QCOMPARE(settlement.values["fund"],168.0);QCOMPARE(settlement.values["special"],3000.0);
        QVERIFY(SmartTaxEngine::Calculate(settlement).ok);
        for(int count:{1,2,100}) {
            Fill(panel,"labor-payments",{{"gross",30000},{"payments",double(count)},{"region",1},{"surchargeFactor",0.5}});
            const auto request=panel->Request(PersonalInvoicePanel::Payments);QVERIFY(SmartTaxEngine::Calculate(request).ok);
            QCOMPARE(request.values["gross"],30000.0);QCOMPARE(request.values["payments"],double(count));
        }
        for(const QString invalid:{QStringLiteral("0"),QStringLiteral("-1"),QStringLiteral("1.5"),QStringLiteral("101")}) {
            Field(panel,PersonalInvoicePanel::Payments,"payments")->setText(invalid);
            QVERIFY(!SmartTaxEngine::Calculate(panel->Request(PersonalInvoicePanel::Payments)).ok);
        }
    }
    void independentResultsAndStaleReplies()
    {
        SmartTaxWorkspace workspace;QVERIFY(workspace.OpenScenario("labor-payments"));
        auto panel=workspace.findChild<PersonalInvoicePanel*>("personalInvoicePanel");QVERIFY(panel);panel->SetActive(true);
        Fill(panel,"labor-payments",{{"gross",30000},{"payments",2},{"region",0},{"surchargeFactor",0.5}});
        panel->Calculate(PersonalInvoicePanel::Payments);QTRY_VERIFY(!panel->AreaHtml(PersonalInvoicePanel::Payments).isEmpty());
        const auto payments=panel->AreaHtml(PersonalInvoicePanel::Payments);
        Field(panel,PersonalInvoicePanel::Net,"net")->setText("10000");panel->Calculate(PersonalInvoicePanel::Net);
        QTRY_VERIFY(!panel->AreaHtml(PersonalInvoicePanel::Net).isEmpty());QCOMPARE(panel->AreaHtml(PersonalInvoicePanel::Payments),payments);
        panel->Clear(PersonalInvoicePanel::Net);QCOMPARE(panel->AreaHtml(PersonalInvoicePanel::Payments),payments);
        panel->Calculate(PersonalInvoicePanel::Net);Field(panel,PersonalInvoicePanel::Net,"net")->setText("12000");QTest::qWait(150);
        QVERIFY(panel->AreaHtml(PersonalInvoicePanel::Net).isEmpty());
        panel->findChild<QComboBox*>("personalInvoiceRegion")->setCurrentIndex(1);
        for(int i=0;i<PersonalInvoicePanel::AreaCount;++i)QVERIFY(panel->AreaHtml(PersonalInvoicePanel::Area(i)).isEmpty());
    }
    void modesAndABA()
    {
        SmartTaxWorkspace workspace;QVERIFY(workspace.OpenScenario("personal-business"));
        auto panel=workspace.findChild<PersonalInvoicePanel*>("personalInvoicePanel");QVERIFY(panel);panel->SetActive(true);
        Fill(panel,"personal-business",{{"gross",100000},{"assessed",1},{"profitRate",10},{"costOrProfitRate",0},{"prepaid",2000},{"region",1}});
        panel->findChild<QRadioButton*>("personalInvoiceBusinessNet")->setChecked(true);Field(panel,PersonalInvoicePanel::Business,"amount")->setText("50000");
        panel->findChild<QRadioButton*>("personalInvoiceBusinessGross")->setChecked(true);QCOMPARE(Field(panel,PersonalInvoicePanel::Business,"amount")->text(),QStringLiteral("100000.00"));
        QVERIFY(workspace.OpenScenario("salary"));QVERIFY(panel->isHidden());
        QVERIFY(workspace.OpenScenario("individual-books"));QVERIFY(panel->isHidden());
        QVERIFY(workspace.OpenScenario("personal-business"));QCOMPARE(Field(panel,PersonalInvoicePanel::Business,"amount")->text(),QStringLiteral("100000.00"));
        QCOMPARE(panel->Request(PersonalInvoicePanel::Business).unit,SmartTaxRequest::Yuan);
        QVERIFY(!workspace.findChild<QPushButton*>("smartTaxBack")->isVisible());
        WorkAuthorization authorization;authorization.Grant({"smart-tax"},30000);panel->SetAuthorization(&authorization);
        panel->Calculate(PersonalInvoicePanel::Business);authorization.Deny();panel->SetActive(false);QTest::qWait(150);
        QVERIFY(panel->ResultHtml().isEmpty());panel->SetActive(true);QVERIFY(Field(panel,PersonalInvoicePanel::Business,"amount")->text().isEmpty());
    }
    void socialDialogConfirmCancelAndReopen()
    {
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
        QList<SocialContributionRules> regions;QString error;QVERIFY2(SocialContribution::Load(&regions,&error),qPrintable(error));QVERIFY(!regions.isEmpty());
        PersonalInvoicePanel panel;panel.SetActive(true);auto action=panel.findChild<QToolButton*>("personalInvoiceSocialAction");QVERIFY(action);
        const auto expected=SocialContribution::Calculate(regions.first(),0);bool visited=false,accepted=false;
        QTimer::singleShot(0,&panel,[&](){
            auto dialog=panel.findChild<SocialContributionDialog*>("socialContributionDialog");if(!dialog)return;
            visited=true;dialog->findChild<QPushButton*>("socialRegion_0")->click();
            QVERIFY(dialog->findChild<QPushButton*>("socialConfirm")->isEnabled());
            dialog->findChild<QPushButton*>("socialConfirm")->click();
            accepted=dialog->result()==QDialog::Accepted;
        });
        QTimer::singleShot(2000,&panel,[&](){if(auto dialog=panel.findChild<QDialog*>("socialContributionDialog"))dialog->reject();});
        action->click();QVERIFY(visited);QVERIFY(accepted);
        QCOMPARE(Field(&panel,PersonalInvoicePanel::Settlement,"social")->text().toDouble(),expected.employeeSocial/100.0);
        QCOMPARE(Field(&panel,PersonalInvoicePanel::Settlement,"fund")->text().toDouble(),expected.employeeHousing/100.0);
        Field(&panel,PersonalInvoicePanel::Settlement,"social")->setText("123.45");visited=false;
        QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<QDialog*>("socialContributionDialog");if(!dialog)return;visited=true;dialog->findChild<QPushButton*>("socialCancel")->click();});
        action->click();QVERIFY(visited);QCOMPARE(Field(&panel,PersonalInvoicePanel::Settlement,"social")->text(),QStringLiteral("123.45"));
        QTimer::singleShot(0,&panel,[&](){if(auto dialog=panel.findChild<QDialog*>("socialContributionDialog"))dialog->reject();});action->click();
        QCOMPARE(Field(&panel,PersonalInvoicePanel::Settlement,"social")->text(),QStringLiteral("123.45"));
    }
    void deductionMonthlyAmountAndQualificationCancel()
    {
        QVERIFY(DeductionItems::Load().IsValid());
        PersonalInvoicePanel panel;panel.SetActive(true);auto action=panel.findChild<QToolButton*>("personalInvoiceDeductionAction");QVERIFY(action);
        bool visited=false,accepted=false,declined=false;
        QTimer::singleShot(0,&panel,[&](){
            auto dialog=panel.findChild<DeductionItemsDialog*>("deductionItemsDialog");if(!dialog)return;visited=true;
            for(const QString& group:QStringList{"baby","child","housing_loan","housing_rent","elderly","education","medical","supplements"}) {
                auto selected=dialog->findChild<QCheckBox*>("deduction_"+group+".selected");QVERIFY(selected);selected->setChecked(false);
            }
            dialog->findChild<QCheckBox*>("deduction_education.selected")->setChecked(true);
            dialog->findChild<QCheckBox*>("deduction_education.degree")->setChecked(false);
            dialog->findChild<QCheckBox*>("deduction_education.certificate")->setChecked(true);
            QTimer::singleShot(0,&panel,[&](){
                auto message=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());QVERIFY(message);
                auto yes=message->button(QMessageBox::Yes);QVERIFY(yes);yes->click();
            });
            dialog->findChild<QPushButton*>("deductionConfirm")->click();
            accepted=dialog->result()==QDialog::Accepted;
            if(accepted){QVERIFY(dialog->Selection().result.annualCertificateCents>0);QCOMPARE(dialog->Selection().result.monthlySpecialCents,qint64(0));}
        });
        QTimer::singleShot(2000,&panel,[&](){if(auto dialog=panel.findChild<QDialog*>("deductionItemsDialog"))dialog->reject();});
        action->click();QVERIFY(visited);QVERIFY(accepted);
        // An annual certificate appears in the dialog's monthly preview, but is
        // not part of the original settlement's monthly-special input.
        QCOMPARE(Field(&panel,PersonalInvoicePanel::Settlement,"special")->text().toDouble(),0.0);
        Field(&panel,PersonalInvoicePanel::Settlement,"special")->setText("888.00");visited=false;
        QTimer::singleShot(0,&panel,[&](){
            auto dialog=panel.findChild<DeductionItemsDialog*>("deductionItemsDialog");if(!dialog)return;visited=true;
            dialog->findChild<QCheckBox*>("deduction_housing_loan.selected")->setChecked(true);
            QTimer::singleShot(0,&panel,[&](){
                auto message=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());QVERIFY(message);
                auto no=message->button(QMessageBox::No);QVERIFY(no);no->click();
            });
            dialog->findChild<QPushButton*>("deductionConfirm")->click();
            declined=dialog->result()!=QDialog::Accepted;
            dialog->findChild<QPushButton*>("deductionCancel")->click();
        });
        action->click();QVERIFY(visited);QVERIFY(declined);QCOMPARE(Field(&panel,PersonalInvoicePanel::Settlement,"special")->text(),QStringLiteral("888.00"));
    }
};
QTEST_MAIN(PersonalInvoiceTest)
#include "personal-invoice-test.moc"
