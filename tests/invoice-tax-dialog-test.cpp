#include <QtTest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QPushButton>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QTextDocument>
#include <QListWidget>
#include "dialogs/qkpjsdlg.h"
#include "dialogs/calculatordialogsession.h"
#include "mainwindow.h"
class InvoiceTaxDialogTest : public QObject
{
    Q_OBJECT
private slots:
    void originalThreeCasesPerMode() {
        QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));const auto cases=QJsonDocument::fromJson(file.readAll()).array();
        QKPJSDlg dialog;dialog.show();auto session=dialog.Session();
        for(const QString id:{"invoice-general","invoice-small"}){
            QList<QJsonObject> selected;for(const auto& item:cases)if(item.toObject()["scenario"]==id)selected<<item.toObject();QVERIFY(selected.size()>=3);
            for(int index:{0,selected.size()/2,selected.size()-1}){
                const auto sample=selected[index];const auto input=sample["input"].toObject();SmartTaxRequest request;request.scenarioId=id;
                for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id==id)for(const auto& f:scenario.fields)request.values[f.id]=f.defaultValue;
                for(auto it=input.begin();it!=input.end();++it)request.values[it.key()]=it.value().toDouble();
                const auto result=SmartTaxEngine::Calculate(request);QVERIFY2(result.ok,qPrintable(result.error));const auto expected=sample["output"].toObject();
                for(auto it=expected.begin();it!=expected.end();++it){bool found=false;for(const auto& row:result.rows)if(row.id==it.key()){found=true;QVERIFY(std::abs(row.value-it.value().toDouble())<0.000001);}QVERIFY(found);}
                QVERIFY(session->Activate(id));session->SetValues(id,request.values);QSignalSpy shown(session,SIGNAL(CalculationShown(QString)));
                const auto button=dialog.findChild<QPushButton*>(id=="invoice-general"?"pushButton_calc":"calculatorCalculate_"+id);button->click();QTRY_COMPARE(shown.count(),1);
                dialog.findChild<QPushButton*>("calculatorShowAll_"+id)->click();QTextDocument text;text.setHtml(session->ResultHtml(id));
                QCOMPARE(dialog.findChild<QPlainTextEdit*>("calculatorOutput_"+id)->toPlainText(),text.toPlainText());
            }
            for(const QSize size:{QSize(940,680),QSize(740,600)}){dialog.resize(size);QTest::qWait(50);QCOMPARE(dialog.size(),size);QDir().mkpath("capture");QVERIFY(dialog.grab().save(QString("capture/%1-%2.png").arg(id).arg(size.width())));}
        }
    }
    void entryKeyboardAndValidation() {
        MainWindow window;window.show();window.findChild<QListWidget*>("moduleList")->setCurrentRow(2);
        const auto entry=window.findChild<QPushButton*>("calculatorDialog_qkpjs");QVERIFY(entry);entry->click();const auto dialog=window.findChild<QKPJSDlg*>();QVERIFY(dialog && dialog->isVisible());
        const auto session=dialog->Session();session->SetValues("invoice-general",{{"gross",113000},{"cost",56500}});
        QSignalSpy shown(session,SIGNAL(CalculationShown(QString)));auto gross=dialog->findChild<QLineEdit*>("lineEdit_kphsje");
        gross->setFocus();QTest::keyClick(gross,Qt::Key_Return);QTRY_COMPARE(shown.count(),1);QVERIFY(!session->ResultHtml("invoice-general").isEmpty());
        dialog->findChild<QPushButton*>("pushButton_reset")->click();QVERIFY(session->ResultHtml("invoice-general").isEmpty());QCOMPARE(gross->text(),QString("113000"));
        gross->setText("0");dialog->findChild<QPushButton*>("pushButton_calc")->click();QTest::qWait(50);QCOMPARE(shown.count(),1);
        session->Activate("invoice-small");session->SetValues("invoice-small",{{"gross",5000001}});auto calculate=dialog->findChild<QPushButton*>("calculatorCalculate_invoice-small");calculate->click();QTRY_VERIFY(calculate->isEnabled());QVERIFY(session->ResultHtml("invoice-small").isEmpty());
        session->SetValues("invoice-small",{{"gross",100000}});calculate->click();QTRY_COMPARE(shown.count(),2);
        QTemporaryDir directory;QString error;QVERIFY(session->SaveResult("invoice-small",directory.filePath("invoice.html"),error));
        session->Activate("invoice-general");QCOMPARE(session->Values("invoice-general")["cost"],56500.0);
    }
};
QTEST_MAIN(InvoiceTaxDialogTest)
#include "invoice-tax-dialog-test.moc"
