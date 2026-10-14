#include <QtTest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QCryptographicHash>
#include <QTemporaryDir>
#include <QTimer>
#include "personalinvoicepanel.h"
#include "smarttaxworkspace.h"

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
                QTemporaryDir directory;QString error;const QString path=directory.filePath("result.html");
                QVERIFY2(panel->SaveResult(Area(id),path,&error),qPrintable(error));QFile saved(path);QVERIFY(saved.open(QIODevice::ReadOnly));
                QCOMPARE(saved.readAll(),panel->AreaHtml(Area(id)).toUtf8());++checked;
            }
        }
        QCOMPARE(checked,9);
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
};
QTEST_MAIN(PersonalInvoiceTest)
#include "personal-invoice-test.moc"
