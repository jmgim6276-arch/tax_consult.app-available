#include <QtTest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QCryptographicHash>
#include <QPushButton>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QTextDocument>
#include <QListWidget>
#include "dialogs/qlwbcdlg.h"
#include "dialogs/calculatordialogsession.h"
#include "dialogs/calculatorcontroller.h"
#include "mainwindow.h"
#include "workauthorization.h"
namespace {
QMap<QString,double> Values(const QJsonObject& object){QMap<QString,double> values;for(auto it=object.begin();it!=object.end();++it)values[it.key()]=it.value().toDouble();return values;}
SmartTaxRequest Request(const QString& id,const QMap<QString,double>& input){SmartTaxRequest r;r.scenarioId=id;for(const auto& s:SmartTaxEngine::Scenarios())if(s.id==id)for(const auto& f:s.fields)r.values[f.id]=f.defaultValue;for(auto it=input.begin();it!=input.end();++it)r.values[it.key()]=it.value();return r;}
double Value(const SmartTaxResult& result,const QString& id){for(const auto& row:result.rows)if(row.id==id)return row.value;return -999999;}
QJsonArray Array(const QString& file){QFile f(file);if(!f.open(QIODevice::ReadOnly))return {};return QJsonDocument::fromJson(f.readAll()).array();}
}
class LaborDialogTest : public QObject
{
    Q_OBJECT
private slots:
    void paymentsOriginalFunctionOracle() {
        QFile file(QFINDTESTDATA("smart-tax/oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
        const auto cases=QJsonDocument::fromJson(file.readAll()).object()["cases"].toArray();int checked=0;
        for(const auto& item:cases){const auto object=item.toObject();const auto input=object["input"].toArray(),output=object["output"].toArray();
            if(object["kind"]!="labor" || input[0].toDouble()<=0 || input[0].toDouble()>1000000)continue;
            for(int count:{1,2,100}){
                const auto request=Request("labor-payments",{{"gross",input[0].toDouble()*count},{"payments",double(count)},{"region",input[1].toDouble()},{"surchargeFactor",input[2].toDouble()}});
                const auto r=SmartTaxEngine::Calculate(request);QVERIFY(r.ok);
                QVERIFY(std::abs(Value(r,"perIncomeTax")-output[4].toDouble())<0.000001);
                QVERIFY(std::abs(Value(r,"vat")-output[2].toDouble()*count)<0.000001);
                QVERIFY(std::abs(Value(r,"tax")-(output[2].toDouble()+output[3].toDouble()+output[4].toDouble())*count)<0.00001);
                ++checked;
            }
        }QVERIFY(checked>30);qInfo("Verified %d source-function oracle/payment-count combinations",checked);
        for(double count:{0.0,-1.0,1.5,101.0}){auto request=Request("labor-payments",{{"gross",10000},{"payments",count}});QVERIFY(!SmartTaxEngine::Calculate(request).ok);}
    }
    void threeOriginalCasesPerMode() {
        const auto cases=Array(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json"));QVERIFY(!cases.isEmpty());
        QLWBCDlg dialog;dialog.show();auto session=dialog.Session();
        for(const QString id:{"labor-net","personal-business","personal-business-net"}){
            QList<QJsonObject> selected;for(const auto& item:cases)if(item.toObject()["scenario"]==id)selected<<item.toObject();QVERIFY(selected.size()>=3);
            for(int index:{0,selected.size()/2,selected.size()-1}){
                const auto object=selected[index];const auto request=Request(id,Values(object["input"].toObject()));
                const auto result=SmartTaxEngine::Calculate(request);QVERIFY(result.ok);
                const auto narrative=result.detailHtml.mid(result.detailHtml.indexOf(QStringLiteral("<h3>原版计算过程与说明</h3>")));
                const int start=narrative.indexOf("'>")+2;const auto text=narrative.mid(start,narrative.size()-start-6);
                QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(text.toUtf8(),QCryptographicHash::Sha256).toHex()),object["sha256"].toString());
                QVERIFY(session->Activate(id));session->SetValues(id,request.values);QSignalSpy shown(session,SIGNAL(CalculationShown(QString)));
                const QString button=id=="labor-net"?"pushButton_dcsqje":id=="personal-business"?"pushButton_jysd":"calculatorCalculate_"+id;
                dialog.findChild<QPushButton*>(button)->click();QTRY_COMPARE(shown.count(),1);QVERIFY(session->ResultHtml(id).contains(text));
                dialog.findChild<QPushButton*>("calculatorShowAll_"+id)->click();
                QTextDocument expected;expected.setHtml(session->ResultHtml(id));
                const QString output=id=="labor-net"?"plainTextEdit_dcsqje":id=="personal-business"?"plainTextEdit_jysd":"calculatorOutput_"+id;
                QCOMPARE(dialog.findChild<QPlainTextEdit*>(output)->toPlainText(),expected.toPlainText());
            }
        }
        const auto settlement=Array(QFINDTESTDATA("smart-tax/dialog-oracle.json"));QList<QJsonObject> selected;
        for(const auto& item:settlement)if(item.toObject()["scenario"]=="labor-settlement")selected<<item.toObject();QVERIFY(selected.size()>=3);
        for(int index:{0,selected.size()/2,selected.size()-1}){
            const auto object=selected[index];const auto request=Request("labor-settlement",Values(object["input"].toObject()));
            const auto result=SmartTaxEngine::Calculate(request);QVERIFY(result.ok);const auto expected=object["output"].toObject();
            for(auto it=expected.begin();it!=expected.end();++it)QVERIFY(std::abs(Value(result,it.key())-it.value().toDouble())<0.000001);
            session->Activate(request.scenarioId);session->SetValues(request.scenarioId,request.values);QSignalSpy shown(session,SIGNAL(CalculationShown(QString)));
            dialog.findChild<QPushButton*>("pushButton_hsqj")->click();QTRY_COMPARE(shown.count(),1);QVERIFY(session->ResultHtml(request.scenarioId).contains(QStringLiteral("不能作为申报")));
        }
        session->Activate("labor-payments");session->SetValues("labor-payments",{{"gross",30000},{"payments",2}});
        QSignalSpy shown(session,SIGNAL(CalculationShown(QString)));dialog.findChild<QPushButton*>("pushButton_dcjs")->click();QTRY_COMPARE(shown.count(),1);
        dialog.findChild<QPushButton*>("calculatorShowAll_labor-payments")->click();
        QTemporaryDir directory;QString error;QVERIFY(session->SaveResult("labor-payments",directory.filePath("result.html"),error));
        QFile exported(directory.filePath("result.html"));QVERIFY(exported.open(QIODevice::ReadOnly));QCOMPARE(exported.readAll(),session->ResultHtml("labor-payments").toUtf8());
        QVERIFY(!session->SaveResult("labor-payments",directory.filePath("missing/result.html"),error));
        for(const QSize size:{QSize(940,680),QSize(740,600)}){dialog.resize(size);QTest::qWait(50);QCOMPARE(dialog.size(),size);QDir().mkpath("capture");QVERIFY(dialog.grab().save(QString("capture/labor-%1.png").arg(size.width())));}
    }
    void lifecycleAndEntry() {
        CalculatorController controller;int completed=0;connect(&controller,&CalculatorController::Completed,this,[&](const SmartTaxResult&){++completed;});
        auto request=Request("labor-net",{{"net",10000}});QVERIFY(controller.Start(request));QVERIFY(!controller.Start(request));controller.Invalidate();QTRY_VERIFY(!controller.IsBusy());QCOMPARE(completed,0);
        WorkAuthorization authorization;controller.SetAuthorization(&authorization);QVERIFY(!controller.Start(request));
        MainWindow window;window.show();window.findChild<QListWidget*>("moduleList")->setCurrentRow(2);
        auto entry=window.findChild<QPushButton*>("calculatorDialog_qlwbc");QVERIFY(entry);entry->click();
        auto dialog=window.findChild<QLWBCDlg*>();QVERIFY(dialog && dialog->isVisible());auto session=dialog->Session();
        session->SetValues("labor-payments",{{"gross",10000},{"payments",2}});QSignalSpy shown(session,SIGNAL(CalculationShown(QString)));
        dialog->findChild<QPushButton*>("pushButton_dcjs")->click();session->Activate("labor-net");QTest::qWait(100);QCOMPARE(shown.count(),0);
        session->Activate("labor-payments");QCOMPARE(session->Values("labor-payments")["gross"],10000.0);
        dialog->findChild<QPushButton*>("pushButton_dcjs")->click();QTRY_COMPARE(shown.count(),1);
        dialog->findChild<QLineEdit*>("lineEdit_dbzfje")->setText("20000");QVERIFY(session->ResultHtml("labor-payments").isEmpty());
        dialog->findChild<QPushButton*>("pushButton_dcjs")->click();dialog->close();QTest::qWait(100);QCOMPARE(shown.count(),1);
        dialog->SetAuthorization(&authorization);QTest::qWait(150);QVERIFY(dialog->findChild<QLineEdit*>("lineEdit_dbzfje")->text().isEmpty());
    }
};
QTEST_MAIN(LaborDialogTest)
#include "labor-dialog-test.moc"
