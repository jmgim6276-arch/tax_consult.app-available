#include <QtTest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QListWidget>
#include <QTemporaryDir>
#include <QTabBar>
#include <QScrollArea>
#include "invoicetaxpanel.h"
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "startupappearance.h"
#include "workauthorization.h"

class InvoiceTaxPanelTest:public QObject
{
    Q_OBJECT
    SmartTaxRequest Request(const QJsonObject& item) {
        SmartTaxRequest request;request.scenarioId=item["scenario"].toString();
        for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id==request.scenarioId)
            for(const auto& field:scenario.fields)request.values[field.id]=field.defaultValue;
        const auto input=item["input"].toObject();
        for(auto it=input.begin();it!=input.end();++it)request.values[it.key()]=it.value().toDouble();
        return request;
    }
private slots:
    void originalNumbersAndUnits() {
        QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));int count=0;
        for(const auto& value:QJsonDocument::fromJson(file.readAll()).array()){
            const auto item=value.toObject();if(!item["scenario"].toString().startsWith("invoice-"))continue;
            auto request=Request(item);const auto expected=item["output"].toObject();
            for(int unit=0;unit<2;++unit){
                auto selected=request;selected.unit=static_cast<SmartTaxRequest::Unit>(unit);
                if(unit)for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id==selected.scenarioId)
                    for(const auto& field:scenario.fields)if(field.kind==SmartTaxField::Money)selected.values[field.id]/=10000;
                const auto result=SmartTaxEngine::Calculate(selected);QVERIFY2(result.ok,qPrintable(result.error));
                for(auto it=expected.begin();it!=expected.end();++it)QVERIFY2(std::abs(InvoiceTaxDetail::Value(result,it.key())-it.value().toDouble())<0.000001,qPrintable(it.key()));
            }
            ++count;
        }
        QCOMPARE(count,2016);
    }
    void originalFullText() {
        QFile file(QFINDTESTDATA("invoice-tax/expected-original.qz"));QVERIFY(file.open(QIODevice::ReadOnly));
        const auto cases=QJsonDocument::fromJson(qUncompress(file.readAll())).array();QCOMPARE(cases.size(),2016);
        for(const auto& value:cases){const auto item=value.toObject();const auto request=Request(item);const auto result=SmartTaxEngine::Calculate(request);QVERIFY(result.ok);
            const QString expected=item["html"].toString().replace("\\n","\n");
            QCOMPARE(InvoiceTaxDetail::OriginalHtml(result,request.scenarioId=="invoice-small"),expected);
        }
    }
    void interactionAndLifecycle() {
        MainWindow window;window.resize(1248,828);window.show();
        const auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);QVERIFY(workspace->OpenScenario("invoice-general"));
        auto panel=static_cast<InvoiceTaxPanel*>(window.findChild<QWidget*>("invoiceTaxPanel"));QVERIFY(panel);QVERIFY(panel->isVisible());
        auto fields=panel->Inputs();auto gross=qobject_cast<QLineEdit*>(fields["gross"]);auto cost=qobject_cast<QLineEdit*>(fields["cost"]);
        gross->setText("113000");cost->setText("56500");panel->Calculate();QTRY_VERIFY(!panel->ResultHtml().isEmpty());
        QVERIFY(panel->OriginalHtml().contains(QStringLiteral("缴分红个税")));QVERIFY(panel->OriginalHtml().contains(QStringLiteral("综和税负")));
        QVERIFY(panel->OriginalHtml().contains(QStringLiteral("销项税额：13000.00 元")));QVERIFY(panel->OriginalHtml().contains(QStringLiteral("进项税额：6500.00 元")));
        QTemporaryDir temp;QString error;const auto saved=temp.filePath("invoice.html");QVERIFY(workspace->SaveResult(saved,&error));QFile file(saved);QVERIFY(file.open(QIODevice::ReadOnly));QCOMPARE(QString::fromUtf8(file.readAll()),panel->ResultHtml());
        QVERIFY(panel->ResultHtml().contains(QStringLiteral("background-color:#050f28")));
        QVERIFY(!workspace->SaveResult(temp.path(),&error));QVERIFY(!error.isEmpty());QVERIFY(workspace->SaveResult(temp.filePath("invoice.csv"),&error));
        panel->ClearResult();QVERIFY(panel->ResultHtml().isEmpty());QCOMPARE(gross->text(),QStringLiteral("113000"));
        auto unit=window.findChild<QComboBox*>("smartTaxUnit");unit->setCurrentIndex(1);QCOMPARE(gross->text(),QStringLiteral("11.300000"));
        window.findChild<QRadioButton*>("invoiceTaxSmall")->click();QCOMPARE(panel->ScenarioId(),QStringLiteral("invoice-small"));QCOMPARE(gross->text(),QStringLiteral("11.300000"));
        panel->Calculate();QTRY_VERIFY(!panel->ResultHtml().isEmpty());
        window.findChild<QPushButton*>("invoiceTaxGoIndividual")->click();QVERIFY(!panel->isVisible());QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(workspace->OpenScenario("invoice-small"));QCOMPARE(gross->text(),QStringLiteral("11.300000"));QCOMPARE(unit->currentIndex(),1);QVERIFY(panel->ResultHtml().isEmpty());
        gross->setText("0");panel->Calculate();QVERIFY(panel->ResultHtml().isEmpty());QVERIFY(!window.findChild<QLabel*>("invoiceTaxStatus")->text().isEmpty());
        gross->setText("100");panel->Calculate();cost->setText("3");QTest::qWait(100);QVERIFY(panel->ResultHtml().isEmpty());
        QVERIFY(workspace->OpenScenario("corporate-income"));QVERIFY(!panel->isVisible());QVERIFY(window.findChild<QTabBar*>("smartTaxScenario")->isVisible());
        QVERIFY(workspace->OpenScenario("invoice-general"));gross->setText("113000");unit->setCurrentIndex(0);gross->setText("113000");cost->setText("56500");
        auto controller=panel->findChild<CalculatorController*>();QVERIFY(controller);QTRY_VERIFY(!controller->IsBusy());
        panel->Calculate();QVERIFY(workspace->OpenScenario("property-sale"));QTest::qWait(100);QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(workspace->OpenScenario("invoice-general"));QVERIFY(panel->ResultHtml().isEmpty());
        WorkAuthorization authorization;authorization.Grant(QSet<QString>{"smart-tax"},10000);
        workspace->SetAuthorization(&authorization);QString permissionMessage;
        QTimer::singleShot(30,[&](){if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget())){permissionMessage=box->text();box->accept();}});
        panel->materialRequested(QStringLiteral("签订销售合同"));workspace->SetAuthorization(nullptr);
        QCOMPARE(permissionMessage,QStringLiteral("合同资料尚未开通或权限已失效，请在“账号与设备”中查看。"));
    }
    void validationHelpAndExpiry() {
        InvoiceTaxPanel panel;panel.resize(1000,700);panel.SetActive(true);panel.show();
        bool allowed=true;panel.allowed=[&](){return allowed;};
        auto fields=panel.Inputs();auto gross=qobject_cast<QLineEdit*>(fields["gross"]);auto cost=qobject_cast<QLineEdit*>(fields["cost"]);
        gross->setText("1.001");QVERIFY(!panel.SetUnit(SmartTaxRequest::TenThousandYuan));QCOMPARE(panel.Unit(),SmartTaxRequest::Yuan);
        for(const QString& text:{QString(),QStringLiteral("-1"),QStringLiteral("NaN"),QStringLiteral("inf"),QStringLiteral("0")}){
            gross->setText(text);panel.Calculate();QVERIFY(panel.ResultHtml().isEmpty());QVERIFY(!panel.findChild<QLabel*>("invoiceTaxStatus")->text().isEmpty());
        }
        gross->setText("113000");cost->setText("200000");panel.Calculate();QTRY_VERIFY(!panel.ResultHtml().isEmpty());
        QVERIFY(panel.OriginalHtml().contains(QStringLiteral("增值税净额（原版）")));QVERIFY(panel.OriginalHtml().contains(QStringLiteral("-10008.85")));
        panel.SetScenario("invoice-small");gross->setText("5000001");panel.Calculate();QTRY_VERIFY(!panel.findChild<CalculatorController*>()->IsBusy());QVERIFY(panel.ResultHtml().isEmpty());
        gross->setText("100000");panel.Calculate();allowed=false;QTest::qWait(80);QVERIFY(panel.ResultHtml().isEmpty());
        allowed=true;panel.Calculate();QTRY_VERIFY(!panel.ResultHtml().isEmpty());
        auto help=panel.findChild<QPushButton*>("invoiceTaxHelp_label_qylx_tip");QVERIFY(help);
        for(int i=0;i<2;++i){QTimer::singleShot(30,[](){if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))box->accept();});help->click();}
        panel.ClearResult();QString error;QTemporaryDir temp;QVERIFY(!panel.SaveResult(temp.filePath("empty.html"),&error));
    }
    void layoutAndOptionalCapture() {
        MainWindow window;window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        const QString capture=QString::fromLocal8Bit(qgetenv("SYY_INVOICE_CAPTURE_DIR"));if(!capture.isEmpty())QDir().mkpath(capture);
        for(const QSize size:{QSize(1248,828),QSize(1360,860)})for(const QString& scenario:{QStringLiteral("invoice-general"),QStringLiteral("invoice-small")}){
            window.resize(size);QVERIFY(workspace->OpenScenario(scenario));auto panel=static_cast<InvoiceTaxPanel*>(window.findChild<QWidget*>("invoiceTaxPanel"));QVERIFY(panel);
            auto fields=panel->Inputs();qobject_cast<QLineEdit*>(fields["gross"])->setText("113000");qobject_cast<QLineEdit*>(fields["cost"])->setText("56500");qobject_cast<QLineEdit*>(fields["expenses"])->setText("300.12");
            panel->Calculate();QTRY_VERIFY(!panel->ResultHtml().isEmpty());QTest::qWait(80);panel->FitResult();
            QCOMPARE(window.size(),size);
            QVERIFY(window.findChild<QPushButton*>("smartTaxBack")->width()<=130);
            QVERIFY(window.findChild<QComboBox*>("smartTaxUnit")->width()<=100);
            const auto radio=panel->findChild<QRadioButton*>("invoiceTaxGeneral");QVERIFY(radio);
            QVERIFY(radio->mapTo(panel,QPoint()).x()<=160);
            QVERIFY(std::abs(panel->Inputs()["region"]->mapTo(panel,QPoint()).x()-radio->mapTo(panel,QPoint()).x())<=2);
            auto result=panel->findChild<QTextBrowser*>("invoiceTaxResult");QVERIFY(result);QVERIFY2(result->property("invoiceContentFits").toBool(),qPrintable(QString("%1 %2x%3 content=%4 viewport=%5").arg(scenario).arg(size.width()).arg(size.height()).arg(result->document()->size().height()).arg(result->viewport()->height())));
            QCOMPARE(result->verticalScrollBar()->maximum(),0);QCOMPARE(result->horizontalScrollBar()->maximum(),0);
            QVERIFY(result->property("invoiceFontPixels").toInt()>=12);
            for(auto widget:panel->findChildren<QWidget*>())if(widget->isVisible() && (qobject_cast<QLineEdit*>(widget)||qobject_cast<QComboBox*>(widget)||qobject_cast<QPushButton*>(widget))){const QRect area(widget->mapTo(panel,QPoint()),widget->size());QVERIFY2(panel->rect().contains(area),qPrintable(widget->objectName()));}
            for(auto label:panel->findChildren<QLabel*>())if(label->isVisible()){
                const auto available=label->contentsRect();const auto bounds=label->fontMetrics().boundingRect(QRect(0,0,available.width(),10000),label->wordWrap()?Qt::TextWordWrap:Qt::TextSingleLine,label->text());
                QVERIFY2(bounds.height()<=available.height()+2 && bounds.width()<=available.width()+2,qPrintable(QString("label '%1' requires %2x%3, available %4x%5").arg(label->text()).arg(bounds.width()).arg(bounds.height()).arg(available.width()).arg(available.height())));
            }
            for(auto scroll:window.findChildren<QScrollArea*>())if(scroll->isVisible())QCOMPARE(scroll->verticalScrollBar()->maximum(),0);
            if(!capture.isEmpty())QVERIFY(window.grab().save(capture+QString("/%1-%2-success.png").arg(scenario).arg(size.width())));
            panel->ClearResult();if(!capture.isEmpty())QVERIFY(window.grab().save(capture+QString("/%1-%2-empty.png").arg(scenario).arg(size.width())));
        }
    }
};
int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication application(argc,argv);
    application.setStyle("Fusion");
    application.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    application.setWindowIcon(StartupAppearance::WindowIcon());
    QFile styleFile(":/styles/styles.qss");
    if(styleFile.open(QIODevice::ReadOnly|QIODevice::Text))application.setStyleSheet(QString::fromUtf8(styleFile.readAll()));
    InvoiceTaxPanelTest test;return QTest::qExec(&test,argc,argv);
}
#include "invoice-tax-panel-test.moc"
