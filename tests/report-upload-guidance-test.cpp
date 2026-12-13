#include <QtTest>
#include "reportbatchpanel.h"

class ReportUploadGuidanceTest:public QObject {
    Q_OBJECT
private slots:
    void namesAndRequirementsVisibleBeforeImport(){
        ReportBatchPanel panel;panel.resize(1100,420);panel.show();panel.SetRequestedMaterials({"balance","profit"});
        for(const auto& role:{"balance","profit","cashflow","ledger","purchase","sales"}){
            auto* help=panel.findChild<QLabel*>(QString("reportMaterialHelp_")+role);QVERIFY(help);QVERIFY(help->isVisible());
            QVERIFY(help->text().contains("XLS"));QVERIFY(help->text().contains(QString::fromUtf8("期间")));
        }
        QVERIFY(panel.findChild<QLabel*>("reportMaterial_balance")->text().contains(QString::fromUtf8("必需缺失")));
        QVERIFY(panel.findChild<QLabel*>("reportMaterial_cashflow")->text().contains(QString::fromUtf8("可选")));
        panel.SetRequestedMaterials({"invoice"});
        QVERIFY(panel.findChild<QLabel*>("reportMaterial_balance")->text().contains(QString::fromUtf8("可选")));
        QVERIFY(panel.findChild<QLabel*>("reportMaterial_sales")->text().contains(QString::fromUtf8("至少一类")));
        const QString capture=QString::fromLocal8Bit(qgetenv("SYY_GUIDANCE_CAPTURE"));if(!capture.isEmpty())QVERIFY(panel.grab().save(capture));
    }
    void uploadedMaterialsKeepActionsWithoutNotes(){
        const QString source=QString::fromLocal8Bit(qgetenv("SYY_GUIDANCE_FIXTURE"));QVERIFY(QFileInfo::exists(source));
        WorkAuthorization auth;auth.Grant({"financial-statements","purchase-sales-invoices"},60000);
        ReportBatchPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.resize(1100,450);panel.show();panel.ImportSources({source});
        QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),60000);QVERIFY2(panel.Ready(),qPrintable(panel.findChild<QLabel*>("reportImportStatus")->text()));
        const auto selection=panel.Selection();
        const QByteArray originalHash=QCryptographicHash::hash([&]{QFile f(source);f.open(QIODevice::ReadOnly);return f.readAll();}(),QCryptographicHash::Sha256);
        for (int pass = 0; pass < 2; ++pass) {
            if (pass) {
                panel.ImportSources({source},false);
                QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),60000);
                QVERIFY(panel.Ready());
            }
            QVERIFY(!panel.findChild<QPushButton*>("reportEditFileNotes"));
            QVERIFY(!panel.findChild<QDialog*>("reportFileNotes"));
            for (const auto* id : {"reportImportUpload", "reportReviewFiles", "reportClearFiles"}) {
                auto* action=panel.findChild<QAbstractButton*>(id);
                QVERIFY(action);
                QVERIFY(action->isVisible());
                QVERIFY(action->isEnabled());
            }
            // A fresh scan has a different staging directory and request ID.
            const auto files=panel.Catalog().value("files").toArray();
            QCOMPARE(files.size(),1);
            QCOMPARE(files.first().toObject().value("sha256").toString().toLatin1(),originalHash.toHex());
            QCOMPARE(panel.Selection().value("selected"),selection.value("selected"));
            QCOMPARE(panel.Selection().value("excluded"),selection.value("excluded"));
        }
        QFile f(source);QVERIFY(f.open(QIODevice::ReadOnly));QCOMPARE(QCryptographicHash::hash(f.readAll(),QCryptographicHash::Sha256),originalHash);
    }
};
int main(int argc,char** argv){QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);QApplication app(argc,argv);app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));ReportUploadGuidanceTest test;return QTest::qExec(&test,argc,argv);}
#include "report-upload-guidance-test.moc"
