#include <QtTest>
#include <QApplication>
#include <QTemporaryDir>
#include "reportcenterpage.h"
#include <QtGui/private/qzipreader_p.h>
#include <QXmlStreamReader>

class ReportErrorUi : public QObject {
    Q_OBJECT
private slots:
    void equityOnlyWordHasDiagramAndExchangeWithoutUploads() {
        WorkAuthorization auth(false);
        IntegratedReportRequest r;
        r.runtimeRoot=QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT"));
        r.authorization=&auth;r.authorizationRevision=auth.Revision();
        r.includeTax=r.includeFinancial=r.includeClosure=r.includeInvoices=false;
        r.includeEquity=true;r.targetType=0;r.format="docx";
        SmartTaxRequest::Shareholder owner;owner.share=60;r.shareholders<<owner;
        owner.share=40;r.shareholders<<owner;
        const auto draft=IntegratedReportGenerator::Build(r);
        QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));
        QCOMPARE(draft.sections.size(),2);
        QCOMPARE(draft.sections[0].id,QString("equity"));
        QCOMPARE(draft.sections[0].status,QString("ready"));
        QCOMPARE(draft.sections[1].id,QString("exchange"));
        QVERIFY(draft.details.isEmpty());
        QTemporaryDir output;QVERIFY(output.isValid());
        const QString path=output.filePath(QStringLiteral("股权结构 60-40.docx"));
        QString error;
        QVERIFY2(IntegratedReportGenerator::Publish(r,draft,path,{},error),qPrintable(error));
        QZipReader archive(path);
        const auto xml=archive.fileData("word/document.xml");
        QVERIFY(xml.contains(QStringLiteral("股权结构").toUtf8()));
        QVERIFY(xml.contains(QStringLiteral("客户日常交流").toUtf8()));
        QVERIFY(xml.contains("<w:drawing>"));
        QVERIFY(archive.fileData("word/media/image1.png").startsWith(QByteArray::fromHex("89504e470d0a1a0a")));
        QXmlStreamReader reader(xml);while(!reader.atEnd())reader.readNext();QVERIFY(!reader.hasError());
    }
    void cancelledSidecarsRetireOnlyFilesHeldByThisExport(){
        QTemporaryDir root;QVERIFY(root.isValid());
        const auto doc=root.filePath("test.docx");
        ReportInvoiceFile first;first.name=QStringLiteral("发票明细_1234567890abcdef_1.xlsx");
        first.rows=1;first.path=root.filePath("anonymized.xlsx");
        const QByteArray bytes="anonymous";
        first.sha=QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex();
        QFile input(first.path);QVERIFY(input.open(QIODevice::WriteOnly));QCOMPARE(input.write(bytes),qint64(bytes.size()));input.close();
        const auto path=root.filePath(first.name);
        {
            ReportInvoiceOutput staged;
            QVERIFY(staged.prepare({first},doc,[]{return true;}));
#ifdef Q_OS_WIN
            QFile outsider(path);QVERIFY(!outsider.open(QIODevice::WriteOnly|QIODevice::Truncate));
            QVERIFY(!QFile::rename(path,root.filePath("replacement.xlsx")));
#endif
        }
        QVERIFY(!QFileInfo::exists(path));
        {
            ReportInvoiceOutput staged;
            QVERIFY(!staged.prepare({first,first},doc,[]{return true;})); // collision after the first rename
        }
        QVERIFY(!QFileInfo::exists(path));
        QCOMPARE(QDir(root.path()).entryList(QDir::Files|QDir::Hidden),QStringList{"anonymized.xlsx"});
    }
    void largeInvoiceKeepsReportAndDetailsTogether() {
        const QDir output(QString::fromLocal8Bit(qgetenv("SYY_APPENDIX_QA_OUT")));
        const QString path=QString::fromLocal8Bit(qgetenv("SYY_APPENDIX_QA_INPUT"));
        QVERIFY(!path.isEmpty() && QFileInfo(path).isFile() && output.exists());
        WorkAuthorization auth(false);
        IntegratedReportRequest r;
        r.runtimeRoot=QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT"));
        r.authorization=&auth;r.authorizationRevision=auth.Revision();
        r.includeTax=r.includeFinancial=r.includeClosure=r.includeEquity=false;
        r.parameters.industry="manufacturing";r.parameters.taxpayerType="general";
        r.parameters.enterpriseSize="small-micro";r.parameters.region="urban";
        r.purchaseFiles<<path;
        IntegratedReportAttachment file;
        file.invoice=true;file.path=path;file.name="ANONYMOUS-SOURCE";file.module="purchase-sales-invoices";
        file.invoiceAppendixCells=WordInvoiceAppendix::PresentationCost({{"invoice",QJsonObject{}},{"largeInvoice",true}});
        r.attachments<<file;
        r.invoiceTableNotices.append(QJsonObject{{"reason",QStringLiteral("第 2 张工作表未参与计算。")}});
        for (const auto& fmt : QStringList{"html","docx"}) {
            r.format=fmt;
            auto draft=IntegratedReportGenerator::Build(r);
            QVERIFY2(draft.error.isEmpty(),qPrintable(draft.error));
            QVERIFY(!draft.missingAttachments);
            QCOMPARE(draft.details.size(),1);
            QVERIFY(draft.details.first().rows>=50000);
            const auto reminder=QStringLiteral("未参与计算");
            QVERIFY(!draft.confirmationReasons.join(" ").contains(reminder));
            QVERIFY(draft.confirmationReasons.join(" ").contains(QStringLiteral("另存 Excel")));
            for (const auto& section:draft.sections) {
                QVERIFY(!section.html.contains(reminder));
                for (const auto& block:section.nativeWordBlocks)
                    QVERIFY(!block.toObject().value("text").toString().contains(reminder));
            }
            bool invoices=false;
            for(const auto& section:draft.sections)
                if(section.id=="invoices")invoices=section.status=="ready";
            QVERIFY(invoices);
            const auto report=output.filePath("checked."+fmt);
            const auto detail=output.filePath(draft.details.first().name);
            const auto source=draft.details.first().path;
            QString error;
            QVERIFY(!IntegratedReportGenerator::Publish(r,draft,report,{},error));
            QVERIFY(!QFileInfo::exists(report) && !QFileInfo::exists(detail));
            auto cancelled=std::make_shared<std::atomic<bool>>(true);
            QVERIFY(!IntegratedReportGenerator::Publish(r,draft,report,cancelled,error,true));
            QVERIFY(!QFileInfo::exists(report) && !QFileInfo::exists(detail));
            if (fmt=="html") {
                QFile keep(detail);QVERIFY(!keep.exists() && keep.open(QIODevice::WriteOnly));
                QCOMPARE(keep.write("keep"),qint64(4));keep.close();
                QVERIFY(!IntegratedReportGenerator::Publish(r,draft,report,{},error,true));
                QVERIFY(keep.open(QIODevice::ReadOnly));QCOMPARE(keep.readAll(),QByteArray("keep"));keep.close();
                QVERIFY(keep.remove());
                auto broken=draft;
                broken.details.first().sha=QByteArray(64,'0');
                QVERIFY(!IntegratedReportGenerator::Publish(r,broken,report,{},error,true));
                QVERIFY(!QFileInfo::exists(report) && !QFileInfo::exists(detail));
                {ReportInvoiceOutput transaction;QVERIFY(transaction.prepare(draft.details,report,[]{return true;}));}
                QVERIFY(!QFileInfo::exists(detail));
            }
            QVERIFY2(IntegratedReportGenerator::Publish(r,draft,report,{},error,true),qPrintable(error));
            QVERIFY(QFileInfo(report).size()>0 && QFileInfo(detail).size()==QFileInfo(source).size());
            QFile check(detail);QVERIFY(check.open(QIODevice::ReadOnly));
            QCryptographicHash hash(QCryptographicHash::Sha256);
            QVERIFY(hash.addData(&check));QCOMPARE(hash.result().toHex(),draft.details.first().sha);
        }
    }
    void wordPreflightShowsOnlyRetry() {
        QTemporaryDir sandbox;
        QVERIFY(sandbox.isValid());
        const QString blocked = sandbox.filePath("PRIVATE-FINANCIAL-FILENAME");
        QFile file(blocked);
        QVERIFY(file.open(QIODevice::WriteOnly));
        QVERIFY(file.write("not a directory") > 0);
        file.close();

        WorkAuthorization localAuthorization(false);
        ReportCenterPage page(&localAuthorization);
        page.SetOutputDirectory(blocked);
        page.show();
        auto* equity = page.findChild<QCheckBox*>("reportInclude_equity");
        auto* table = page.findChild<QTableWidget*>("integratedShareholders");
        auto* format = page.findChild<QRadioButton*>("integratedFormatWord");
        auto* generate = page.findChild<QPushButton*>("integratedGenerate");
        auto* message = page.findChild<QLabel*>("integratedReportStatus");
        auto* retryLocation = page.findChild<QPushButton*>("integratedRetryLocation");
        QVERIFY(equity && table && format && generate && message && retryLocation);
        equity->setChecked(true);
        QCOMPARE(table->rowCount(), 2);
        auto* first = qobject_cast<QDoubleSpinBox*>(table->cellWidget(0, 1));
        auto* second = qobject_cast<QDoubleSpinBox*>(table->cellWidget(1, 1));
        QVERIFY(first && second);
        first->setValue(60);
        second->setValue(40);
        format->click();
        QTRY_VERIFY_WITH_TIMEOUT(generate->isEnabled(), 10000);
        generate->click();
        QTRY_COMPARE_WITH_TIMEOUT(message->text(), QStringLiteral("请重新尝试"), 15000);
        QVERIFY(retryLocation->isVisible());
        QVERIFY(!page.property("reportCenterBusy").toBool());
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.readAll(), QByteArray("not a directory"));
    }
};
int main(int argc,char** argv) {
    if (IntegratedWordRenderer::IsWorker(argc,argv)) {
        QCoreApplication worker(argc,argv);
        return IntegratedWordRenderer::RunWorker();
    }
    QApplication app(argc,argv);
    ReportErrorUi test;
    return QTest::qExec(&test,argc,argv);
}
#include "report-ui-error.moc"
