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
    void remarksFollowContentIdentityAndBatchLifetime(){
        const QJsonObject a{{"sha256","hash-a"},{"sources",QJsonArray{"same.xlsx"}}},b{{"sha256","hash-b"},{"sources",QJsonArray{"same.xlsx"}}};
        const QJsonArray original{a,b};ReportBatchNotes notes;
        notes.Set(ReportBatchNotes::Key(a),"A");notes.Set(ReportBatchNotes::Key(b),"B");
        notes.Reconcile(QJsonArray{b,a},QJsonArray{},false);
        QCOMPARE(notes.Get("hash-a"),QString("A"));QCOMPARE(notes.Get("hash-b"),QString("B"));
        notes.Reconcile(QJsonArray{b,a,QJsonObject{{"sha256","hash-c"}}},QJsonArray{0},false);
        QCOMPARE(notes.Get("hash-a"),QString("A"));QVERIFY(notes.Get("hash-b").isEmpty());
        QCOMPARE(original,QJsonArray({a,b}));
        notes.Reconcile(original,QJsonArray{},true);QVERIFY(notes.Get("hash-a").isEmpty());
        notes.Set("hash-a","A");notes.Clear();QVERIFY(notes.Get("hash-a").isEmpty());
    }
    void unicodeLimitDoesNotSplitSurrogates(){
        uint point=0x1f600;const QString emoji=QString::fromUcs4(&point,1);QString text;
        for(int i=0;i<501;++i)text+=emoji;
        ReportBatchNotes notes;notes.Set("a",text);const QString limited=notes.Get("a");
        QCOMPARE(limited.toUcs4().size(),500);QCOMPARE(limited.size(),1000);
        QVERIFY(!limited.contains(QChar::ReplacementCharacter));
        notes.Set("a","");QVERIFY(notes.Get("a").isEmpty());notes.Set("",text);QVERIFY(notes.Get("").isEmpty());
    }
    void realImportNotesDoNotChangeCatalogOrSelection(){
        const QString source=QString::fromLocal8Bit(qgetenv("SYY_GUIDANCE_FIXTURE"));QVERIFY(QFileInfo::exists(source));
        WorkAuthorization auth;auth.Grant({"financial-statements","purchase-sales-invoices"},60000);
        ReportBatchPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.resize(1100,450);panel.show();panel.ImportSources({source});
        QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),60000);QVERIFY2(panel.Ready(),qPrintable(panel.findChild<QLabel*>("reportImportStatus")->text()));
        const auto catalog=panel.Catalog(),selection=panel.Selection();const QByteArray originalHash=QCryptographicHash::hash([&]{QFile f(source);f.open(QIODevice::ReadOnly);return f.readAll();}(),QCryptographicHash::Sha256);
        panel.findChild<QPushButton*>("reportEditFileNotes")->click();auto* dialog=panel.findChild<QDialog*>("reportFileNotes");QVERIFY(dialog);
        auto* table=dialog->findChild<QTableWidget*>("reportFileNotesTable");QCOMPARE(table->rowCount(),1);
        auto* edit=qobject_cast<QTextEdit*>(table->cellWidget(0,2));QVERIFY(edit);edit->setPlainText(QString::fromUtf8("仅本地备注，不参与计算"));
        dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Save)->click();QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
        QCOMPARE(panel.Catalog(),catalog);QCOMPARE(panel.Selection(),selection);
        panel.findChild<QPushButton*>("reportEditFileNotes")->click();dialog=panel.findChild<QDialog*>("reportFileNotes");QVERIFY(dialog);
        table=dialog->findChild<QTableWidget*>("reportFileNotesTable");edit=qobject_cast<QTextEdit*>(table->cellWidget(0,2));QCOMPARE(edit->toPlainText(),QString::fromUtf8("仅本地备注，不参与计算"));
        dialog->reject();QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
        panel.ImportSources({source},false);QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),60000);QVERIFY(panel.Ready());
        panel.findChild<QPushButton*>("reportEditFileNotes")->click();dialog=panel.findChild<QDialog*>("reportFileNotes");QVERIFY(dialog);table=dialog->findChild<QTableWidget*>("reportFileNotesTable");
        QCOMPARE(qobject_cast<QTextEdit*>(table->cellWidget(0,2))->toPlainText(),QString::fromUtf8("仅本地备注，不参与计算"));dialog->reject();
        QFile f(source);QVERIFY(f.open(QIODevice::ReadOnly));QCOMPARE(QCryptographicHash::hash(f.readAll(),QCryptographicHash::Sha256),originalHash);
    }
};
int main(int argc,char** argv){QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);QApplication app(argc,argv);app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));ReportUploadGuidanceTest test;return QTest::qExec(&test,argc,argv);}
#include "report-upload-guidance-test.moc"
