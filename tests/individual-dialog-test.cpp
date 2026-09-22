#include <QtTest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QPushButton>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QTextDocument>
#include <QListWidget>
#include "dialogs/qgthdlg.h"
#include "dialogs/calculatordialogsession.h"
#include "mainwindow.h"
#include "workauthorization.h"
class IndividualDialogTest : public QObject
{
    Q_OBJECT
private slots:
    void originalThreeCasesPerMode() {
        QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));const auto cases=QJsonDocument::fromJson(file.readAll()).array();
        QGTHDlg dialog;dialog.show();auto session=dialog.Session();
        const QMap<QString,QString> buttons={{"individual-fixed","pushButton_calcdqde"},{"individual-profit","pushButton_calchdlrl"},{"individual-levy","pushButton_calchdfzl"},{"individual-books","pushButton_calcczzs"}};
        for(auto mode=buttons.begin();mode!=buttons.end();++mode){
            QList<QJsonObject> selected;for(const auto& item:cases)if(item.toObject()["scenario"]==mode.key())selected<<item.toObject();QVERIFY(selected.size()>=3);
            for(int index:{0,selected.size()/2,selected.size()-1}){
                const auto sample=selected[index];const auto input=sample["input"].toObject();SmartTaxRequest request;request.scenarioId=mode.key();
                for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id==mode.key())for(const auto& f:scenario.fields)request.values[f.id]=f.defaultValue;
                for(auto it=input.begin();it!=input.end();++it)request.values[it.key()]=it.value().toDouble();
                const auto result=SmartTaxEngine::Calculate(request);QVERIFY2(result.ok,qPrintable(result.error));const auto expected=sample["output"].toObject();
                for(auto it=expected.begin();it!=expected.end();++it){bool found=false;for(const auto& row:result.rows)if(row.id==it.key()){found=true;QVERIFY(std::abs(row.value-it.value().toDouble())<0.000001);}QVERIFY(found);}
                QVERIFY(session->Activate(mode.key()));session->SetValues(mode.key(),request.values);QSignalSpy shown(session,SIGNAL(CalculationShown(QString)));
                dialog.findChild<QPushButton*>(mode.value())->click();QTRY_COMPARE(shown.count(),1);QVERIFY(!session->ResultHtml(mode.key()).isEmpty());
                dialog.findChild<QPushButton*>("calculatorShowAll_"+mode.key())->click();QTextDocument text;text.setHtml(session->ResultHtml(mode.key()));
                QCOMPARE(dialog.findChild<QPlainTextEdit*>("calculatorOutput_"+mode.key())->toPlainText(),text.toPlainText());
            }
            for(const QSize size:{QSize(940,680),QSize(740,600)}){dialog.resize(size);QTest::qWait(50);QCOMPARE(dialog.size(),size);
                auto button=dialog.findChild<QPushButton*>(mode.value());QVERIFY(button->isVisible());QVERIFY(dialog.rect().contains(button->mapTo(&dialog,QPoint())));
                QDir().mkpath("capture");QVERIFY(dialog.grab().save(QString("capture/%1-%2.png").arg(mode.key()).arg(size.width())));}
        }
    }
    void entryAndInvalidation() {
        MainWindow window;window.show();window.findChild<QListWidget*>("moduleList")->setCurrentRow(2);
        auto entry=window.findChild<QPushButton*>("calculatorDialog_qgth");QVERIFY(entry);entry->click();auto dialog=window.findChild<QGTHDlg*>();QVERIFY(dialog && dialog->isVisible());
        auto session=dialog->Session();session->Activate("individual-fixed");session->SetValues("individual-fixed",{{"gross",100000},{"assessedMonthly",30000}});
        QSignalSpy shown(session,SIGNAL(CalculationShown(QString)));auto calculate=dialog->findChild<QPushButton*>("pushButton_calcdqde");calculate->click();QTRY_COMPARE(shown.count(),1);
        session->Activate("individual-books");session->Activate("individual-fixed");QCOMPARE(session->Values("individual-fixed")["gross"],100000.0);
        QTemporaryDir directory;QString error;QVERIFY(session->SaveResult("individual-fixed",directory.filePath("result.html"),error));
        dialog->findChild<QLineEdit*>("lineEdit_sr")->setText("-1");QVERIFY(session->ResultHtml("individual-fixed").isEmpty());calculate->click();QTRY_VERIFY(calculate->isEnabled());QCOMPARE(shown.count(),1);
        WorkAuthorization denied;dialog->SetAuthorization(&denied);QTest::qWait(150);QVERIFY(dialog->findChild<QLineEdit*>("lineEdit_sr")->text().isEmpty());
    }
};
QTEST_MAIN(IndividualDialogTest)
#include "individual-dialog-test.moc"
