#include <QtTest>
#include <QMovie>
#include <QPointer>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QApplication>
#include <QTimer>
#include <QScrollArea>
#include "vehicletradepanel.h"
#include "mainwindow.h"
#include "smarttaxworkspace.h"

static SmartTaxRequest Example(int side) {
    SmartTaxRequest r;r.scenarioId=side==0?"vehicle-purchase":"vehicle-sale";
    for(const auto& s:SmartTaxEngine::Scenarios())if(s.id==r.scenarioId)
        for(const auto& f:s.fields)r.values[f.id]=f.hasDefault?f.defaultValue:0;
    r.values["gross"]=side==0?226000:113000;r.values["residual"]=side==0?0:80000;
    return r;
}
class VehicleTradeTest:public QObject {
    Q_OBJECT
private slots:
    void companyCarGuide_data()
    {
        QTest::addColumn<QString>("scenario");
        QTest::newRow("purchase") << QStringLiteral("vehicle-purchase");
        QTest::newRow("sale") << QStringLiteral("vehicle-sale");
    }

    void companyCarGuide()
    {
        QFETCH(QString, scenario);
        SmartTaxWorkspace workspace;
        workspace.resize(1058, 788);
        workspace.show();
        QVERIFY(workspace.OpenScenario(scenario));

        QPushButton* entry = nullptr;
        for (auto* button : workspace.findChildren<QPushButton*>()) {
            if (button->isVisibleTo(&workspace)
                && button->text() == QStringLiteral("公司买车的注意事项")) {
                entry = button;
                break;
            }
        }
        QVERIFY(entry);
        QVERIFY2(entry->isEnabled(), "The installed company-car guide must be available on each route.");
        QCOMPARE(entry->property("originalHelpId").toString(), QString("company-car-notes"));
        QTest::mouseClick(entry, Qt::LeftButton);
        auto* dialog = workspace.findChild<QDialog*>("originalHelp_company-car-notes");
        QVERIFY(dialog);
        QTRY_VERIFY(dialog->isVisible());
        QCOMPARE(dialog->windowTitle(), QStringLiteral("公司买车的 3 个注意事项"));

        QPointer<QMovie> movie = dialog->findChild<QMovie*>("originalHelpMovie");
        QVERIFY(movie && movie->isValid());
        QCOMPARE(movie->frameCount(), 67);
        auto* replay = dialog->findChild<QPushButton*>("originalHelpReplay");
        QVERIFY(replay);
        QVERIFY(!replay->isVisible());
        QCOMPARE(movie->state(), QMovie::Running);
        for (int frame = movie->currentFrameNumber() + 1; frame < movie->frameCount(); ++frame)
            QVERIFY(movie->jumpToNextFrame());
        QCOMPARE(movie->state(), QMovie::Paused);
        QTRY_VERIFY(replay->isVisible());
        QTest::mouseClick(replay, Qt::LeftButton);
        QCOMPARE(movie->state(), QMovie::Running);
        QCOMPARE(movie->currentFrameNumber(), 0);
        QVERIFY(!replay->isVisible());
        dialog->close();
        QTRY_VERIFY(movie.isNull());
    }

    void originalOracle() {
        QFile texts(QFINDTESTDATA("vehicle-trade-text-oracle.json"));QVERIFY(texts.open(QIODevice::ReadOnly));
        const auto textCases=QJsonDocument::fromJson(texts.readAll()).array();int textIndex=0;
        QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
        int purchase=0,sale=0;
        for(const auto& value:QJsonDocument::fromJson(file.readAll()).array()){
            auto c=value.toObject();QString id=c["scenario"].toString();if(id!="vehicle-purchase"&&id!="vehicle-sale")continue;
            const int side=id=="vehicle-sale";auto request=Example(side);
            auto input=c["input"].toObject();for(auto it=input.begin();it!=input.end();++it)request.values[it.key()]=it.value().toDouble();
            auto result=SmartTaxEngine::Calculate(request);QVERIFY2(result.ok,qPrintable(result.error));
            auto output=c["output"].toObject();for(auto it=output.begin();it!=output.end();++it)
                QVERIFY2(std::abs(VehicleTradeText::Value(result,it.key())-it.value().toDouble())<0.000001,qPrintable(id+" "+it.key()));
            const QString html=VehicleTradeText::Html(request,result);QVERIFY(!html.isEmpty());QVERIFY(!html.contains("nan",Qt::CaseInsensitive));
            const auto textCase=textCases.at(textIndex++).toObject();QCOMPARE(textCase["input"].toObject(),input);
            QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(html.toUtf8(),QCryptographicHash::Sha256).toHex()),textCase["htmlSha256"].toString());
            QTextDocument doc;doc.setHtml(html);const QString plain=doc.toPlainText();
            for(const QString& key:side?QStringList{"vat","surcharge","incomeTax"}:QStringList{"credit","surchargeReduction","incomeReduction"}){
                const double amount=VehicleTradeText::Value(result,key);
                if(amount>0)QVERIFY2(plain.contains(QString::number(amount,'f',2)),qPrintable(id+" omitted "+key+" "+plain));
            }
            side?++sale:++purchase;
        }
        QCOMPARE(purchase,432);QCOMPARE(sale,864);
        QCOMPARE(textIndex,1296);QCOMPARE(textCases.size(),1728);
        for(;textIndex<textCases.size();++textIndex){
            const auto c=textCases.at(textIndex).toObject();auto request=Example(0);const auto input=c["input"].toObject();
            for(auto it=input.begin();it!=input.end();++it)request.values[it.key()]=it.value().toDouble();
            const auto result=SmartTaxEngine::Calculate(request);QVERIFY(result.ok);
            QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(VehicleTradeText::Html(request,result).toUtf8(),QCryptographicHash::Sha256).toHex()),c["htmlSha256"].toString());
        }
    }
    void boundariesAndOriginalText() {
        auto request=Example(0);request.values["specialInvoice"]=0;
        for(double basis:{4999999.99,5000000.0,5000000.01}){
            request.values["gross"]=basis;request.values["years"]=4;request.values["residual"]=0;
            auto result=SmartTaxEngine::Calculate(request);QVERIFY(result.ok);
            QCOMPARE(VehicleTradeText::Value(result,"deduction"),basis<=5000000?basis:basis/4);
            auto html=VehicleTradeText::Html(request,result);QVERIFY(html.contains(basis<=5000000?QStringLiteral("一次性"):QStringLiteral("平均年限法")));
        }
        request.values["years"]=1.5;QVERIFY(!SmartTaxEngine::Calculate(request).ok);
        request.values["years"]=4;request.values["residual"]=request.values["gross"];QVERIFY(!SmartTaxEngine::Calculate(request).ok);
        request=Example(0);request.values["annualVehicleCosts"]=50000;
        auto result=SmartTaxEngine::Calculate(request);QString html=VehicleTradeText::Html(request,result);
        QVERIFY(html.contains(QStringLiteral("含保险/保养/维修/加油费/充电费/过路费/停车费等")));
        QVERIFY(html.contains(QString::number(VehicleTradeText::Value(result,"legacyCombinedBenefit"),'f',2)));
        request.values["gross"]=-1;QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    }
    void controlsIsolationAndStaleReply() {
        VehicleTradePanel panel;panel.resize(1000,740);panel.show();panel.SetActive(true);
        panel.SetRequest(0,Example(0));panel.SetRequest(1,Example(1));panel.Calculate(0);panel.Calculate(1);
        QTRY_VERIFY(panel.LastResult(0).ok);QTRY_VERIFY(panel.LastResult(1).ok);
        auto saleHtml=panel.Browser(1)->toPlainText();
        panel.Clear(0);QVERIFY(panel.Browser(0)->toPlainText().isEmpty());QCOMPARE(panel.Browser(1)->toPlainText(),saleHtml);
        panel.Calculate(0);qobject_cast<QLineEdit*>(panel.Input(0,"gross"))->setText("300000");QTest::qWait(25);QVERIFY(!panel.LastResult(0).ok);
        panel.Calculate(0);panel.SetActive(false);QTest::qWait(25);QVERIFY(!panel.LastResult(0).ok);panel.SetActive(true);
        auto general=qobject_cast<QComboBox*>(panel.Input(0,"general"));general->setCurrentIndex(general->findData(0));
        QVERIFY(panel.ResultHtml().isEmpty());QVERIFY(panel.Input(1,"credited")->isHidden());
        auto ordinary=panel.findChild<QRadioButton*>("vehicle_-1_general_0");QVERIFY(ordinary && ordinary->isChecked());
        auto normal=panel.findChild<QRadioButton*>("vehicle_-1_general_1");QTest::mouseClick(normal,Qt::LeftButton);
        QCOMPARE(general->currentData().toInt(),1);QVERIFY(!ordinary->isChecked());QVERIFY(panel.Input(1,"credited")->isVisible());
        QTest::mouseClick(ordinary,Qt::LeftButton);QCOMPARE(general->currentData().toInt(),0);
        for(int type=0;type<4;++type){auto radio=panel.findChild<QRadioButton*>("vehicle_1_invoiceType_"+QString::number(type));QVERIFY(radio && radio->isVisible());QTest::mouseClick(radio,Qt::LeftButton);QCOMPARE(panel.Request(1).values.value("invoiceType"),double(type));}
        panel.Calculate(0);QTRY_VERIFY(panel.LastResult(0).ok);
        panel.Calculate(0);panel.hide();QTest::qWait(25);QVERIFY(!panel.LastResult(0).ok);panel.show();
        qobject_cast<QLineEdit*>(panel.Input(0,"gross"))->clear();panel.Calculate(0);QVERIFY(!panel.LastResult(0).ok);
        QVERIFY(panel.Browser(0)->toPlainText().contains(QStringLiteral("请填写")));
        panel.SetRequest(0,Example(0));panel.SetAuthorizationCheck([](){return false;});panel.Calculate(0);
        QVERIFY(panel.Browser(0)->toPlainText().contains(QStringLiteral("权限")));QVERIFY(panel.ResultHtml().isEmpty());
    }
    void completeSaveAndInvoiceDialog() {
        VehicleTradePanel panel;panel.resize(1000,740);panel.show();panel.SetActive(true);
        QTemporaryDir dir;QString error;QVERIFY(!panel.SaveResult(dir.filePath("empty.html"),&error));
        panel.SetRequest(0,Example(0));panel.SetRequest(1,Example(1));panel.Calculate(0);panel.Calculate(1);
        QTRY_VERIFY(panel.LastResult(0).ok&&panel.LastResult(1).ok);
        QVERIFY(panel.SaveResult(dir.filePath("both.html"),&error));QFile file(dir.filePath("both.html"));QVERIFY(file.open(QIODevice::ReadOnly));QCOMPARE(file.readAll(),panel.ResultHtml().toUtf8());
        QVERIFY(!panel.SaveResult(dir.filePath("missing/fail.html"),&error));
        int dialogs=0;for(int round=0;round<2;++round){QTimer::singleShot(20,&panel,[&](){auto dialog=panel.findChild<QDialog*>("vehicleInvoiceDialog");if(dialog){++dialogs;dialog->reject();}});panel.findChild<QPushButton*>("vehicleInvoicePreview")->click();}
        QCOMPARE(dialogs,2);QVERIFY(panel.LastResult(0).ok);QVERIFY(panel.LastResult(1).ok);
    }
    void workspaceAndGeometry() {
        MainWindow window;window.resize(1248,828);window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("vehicle-purchase"));QTest::qWait(80);
        auto panel=static_cast<VehicleTradePanel*>(workspace->findChild<QWidget*>("vehicleTradePanel"));QVERIFY(panel);QVERIFY(panel->isVisible());
        QVERIFY(!workspace->findChild<QPushButton*>("smartTaxBack")->isVisible());QVERIFY(!workspace->findChild<QComboBox*>("smartTaxUnit")->isVisible());
        panel->SetRequest(0,Example(0));panel->SetRequest(1,Example(1));panel->Calculate(0);panel->Calculate(1);
        QTRY_VERIFY(panel->LastResult(0).ok&&panel->LastResult(1).ok);QTest::qWait(320);
        qInfo()<<"PANEL_GEOMETRY"<<panel->size()<<"RESULTS"<<panel->Browser(0)->viewport()->size()<<panel->Browser(0)->document()->size()<<panel->Browser(1)->viewport()->size()<<panel->Browser(1)->document()->size();
        QVERIFY2(panel->ResultsFit(),"Complete source text must fit without scrolling or shrinking type");
        for(const QSize size:{QSize(1248,828),QSize(1360,860)})for(int general:{0,1})for(double gross:{226000.0,6000000.0,1000000000.0}){
            window.resize(size);auto purchaseCase=Example(0),saleCase=Example(1);
            purchaseCase.values["general"]=saleCase.values["general"]=general;
            purchaseCase.values["gross"]=gross;purchaseCase.values["annualVehicleCosts"]=50000;purchaseCase.values["residual"]=10000;
            panel->SetRequest(0,purchaseCase);panel->SetRequest(1,saleCase);panel->Calculate(0);panel->Calculate(1);
            QTRY_VERIFY(panel->LastResult(0).ok&&panel->LastResult(1).ok);QTest::qWait(30);
            qInfo()<<"LONG_TEXT_GEOMETRY"<<size<<general<<gross<<panel->Browser(0)->viewport()->size()<<panel->Browser(0)->document()->size()<<panel->Browser(1)->viewport()->size()<<panel->Browser(1)->document()->size();
            QVERIFY2(panel->ResultsFit(),"Original long result must fit completely at both acceptance sizes");
            QCOMPARE(window.size(),size);
            QVERIFY(window.rect().contains(QRect(panel->mapTo(&window,QPoint()),panel->size())));
            for(auto scroll:window.findChildren<QScrollArea*>())if(scroll->isVisible()){
                QCOMPARE(scroll->verticalScrollBar()->maximum(),0);QCOMPARE(scroll->horizontalScrollBar()->maximum(),0);
            }
        }
        for(auto scroll:window.findChildren<QScrollArea*>())if(scroll->isVisible())QCOMPARE(scroll->verticalScrollBar()->maximum(),0);
        const QString purchase=qobject_cast<QLineEdit*>(panel->Input(0,"gross"))->text();
        QVERIFY(workspace->OpenScenario("salary"));QVERIFY(!panel->isVisible());QVERIFY(workspace->OpenScenario("vehicle-sale"));
        QVERIFY(panel->isVisible());QCOMPARE(qobject_cast<QLineEdit*>(panel->Input(0,"gross"))->text(),purchase);
        QVERIFY(workspace->OpenScenario("vehicle-rental"));QVERIFY(!panel->isVisible());QVERIFY(workspace->OpenScenario("vehicle-purchase"));
        QCOMPARE(qobject_cast<QLineEdit*>(panel->Input(0,"gross"))->text(),purchase);
        workspace->ShowHome();QVERIFY(!panel->isVisible());QVERIFY(workspace->OpenScenario("vehicle-purchase"));QVERIFY(panel->isVisible());
    }
};
int main(int argc,char** argv) {
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    VehicleTradeTest test;return QTest::qExec(&test,argc,argv);
}
#include "vehicle-trade-test.moc"
