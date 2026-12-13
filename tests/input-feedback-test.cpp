#include "fileslotwidget.h"
#include "financialimportfeedback.h"
#include "inputfeedback.h"
#include "analysisworkspace.h"
#include "invoiceprocessingpdfpanel.h"
#include "payslippanel.h"
#include "reportbatchpanel.h"
#include "monthlypayrollpanel.h"
#include <QtTest>

namespace {
FileRequirement financial() {
    return FileRequirement("statement", QStringLiteral("财务报表"), QString(), {"xls","xlsx","pdf"});
}

QDialog* popup(QWidget& panel) {
    for (auto* box : panel.findChildren<QDialog*>("inputFeedback"))
        if (box->isVisible()) return box;
    return nullptr;
}
}

class InputFeedbackTest : public QObject {
    Q_OBJECT
private slots:
    void wrongFileKeepsSelection() {
        FileSlotWidget slot(financial());
        slot.show();
        slot.SetFilePath("kept.xlsx");
        QSignalSpy selections(&slot, &FileSlotWidget::FileChanged);
        slot.SetFilePath("hidden-name.txt");
        slot.SetFilePath("hidden-name.txt");
        QCOMPARE(slot.FilePath(), QString("kept.xlsx"));
        QCOMPARE(selections.size(), 0);
        QVERIFY(popup(slot));
        QCOMPARE(slot.findChildren<QDialog*>("inputFeedback").size(), 1);
        QCOMPARE(popup(slot)->findChild<QLabel*>("inputFeedbackText")->textFormat(), Qt::PlainText);
        QVERIFY(popup(slot)->findChild<QLabel*>("inputFeedbackText")->text().contains("XLSX"));
        QVERIFY(!popup(slot)->findChild<QLabel*>("inputFeedbackText")->text().contains("hidden-name"));
        popup(slot)->accept();
        slot.SetFilePath("valid.PDF");
        QCOMPARE(slot.FilePath(), QString("valid.PDF"));
        QCOMPARE(selections.size(), 1);
        QVERIFY(!popup(slot));
    }
    void multipleDropsDoNotUseFirstFile() {
        FileSlotWidget slot(financial());
        slot.show();
        slot.SetFilePath("kept.pdf");
        QMimeData data;
        data.setUrls({QUrl::fromLocalFile("D:/anonymous/one.pdf"), QUrl::fromLocalFile("D:/anonymous/two.pdf")});
        QDragEnterEvent drag(QPoint(2,2), Qt::CopyAction, &data, Qt::LeftButton, Qt::NoModifier);
        QApplication::sendEvent(&slot,&drag);
        QVERIFY(!popup(slot));
        QDropEvent drop(QPointF(2,2), Qt::CopyAction, &data, Qt::LeftButton, Qt::NoModifier);
        QApplication::sendEvent(&slot,&drop);
        QCOMPARE(slot.FilePath(), QString("kept.pdf"));
        QVERIFY(!drop.isAccepted());
        QVERIFY(popup(slot));
    }
    void financialValidationOnlyCurrent() {
        AnalysisWorkspace panel(AnalysisModuleDefinition("financial-statements",QStringLiteral("财税体检"),QString(),{financial()}));
        quint64 id = 0;
        connect(&panel,&AnalysisWorkspace::ValidationRequested,this,[&](const QString&, quint64 value){ id=value; });
        panel.show();
        auto* slot=panel.findChild<FileSlotWidget*>();
        QVERIFY(slot);
        slot->SetFilePath("one.xlsx");
        const auto old=id;
        slot->SetFilePath("two.xlsx");
        QVERIFY(old && old!=id);
        panel.SetValidationResult(old,false,QStringLiteral("已失效"));
        QVERIFY(!popup(panel));
        panel.SetValidationResult(id,false,QStringLiteral("hidden-name 未找到利润表"));
        QVERIFY(popup(panel));
        QVERIFY(popup(panel)->findChild<QLabel*>("inputFeedbackText")->text().contains(QStringLiteral("利润表")));
        QVERIFY(!popup(panel)->findChild<QLabel*>("inputFeedbackText")->text().contains("hidden-name"));
        QCOMPARE(slot->FilePath(),QString("two.xlsx"));
    }
    void separateStatementsKeepFirstFile() {
        FileRequirement secondary("secondary", QStringLiteral("补充报表"), {}, {"xls","xlsx","pdf"}, false);
        AnalysisWorkspace panel(AnalysisModuleDefinition("financial-statements",QStringLiteral("财税体检"),{}, {financial(),secondary}));
        quint64 id=0;
        QStringList picked;
        connect(&panel,&AnalysisWorkspace::ValidationRequested,this,[&](const QString&,quint64 request,const QStringList& paths){
            id=request;
            picked=paths;
        });
        panel.show();
        auto choose = [&](const QStringList& paths,bool supplement) {
            return QMetaObject::invokeMethod(&panel,"ApplyFinancialSelection", Qt::DirectConnection,
                                             Q_ARG(QStringList,paths),Q_ARG(bool,supplement));
        };
        auto* add=panel.findChild<QPushButton*>("financialSupplementButton");
        auto* generate=panel.findChild<QPushButton*>("primaryButton");
        QVERIFY(add && generate);
        QVERIFY(add->isHidden());
        QVERIFY(choose({"a.pdf"},false));
        QVERIFY(id != 0);
        panel.SetValidationResult(id,false,FinancialImportFeedback::Message(FinancialImportFeedback::Issue::MissingIncome));
        QVERIFY(!generate->isEnabled());
        QVERIFY(add->isVisible() && add->text()==QStringLiteral("补充利润表"));
        QVERIFY(panel.findChild<QFrame*>("statusBanner")->isHidden());
        QVERIFY(!popup(panel));
        const auto first=id;
        QVERIFY(choose({},true));
        QCOMPARE(id,first);
        QCOMPARE(panel.SelectedFiles(),QStringList{"a.pdf"});
        QVERIFY(choose({"a.pdf"},true));
        QCOMPARE(id,first);
        QVERIFY(popup(panel));
        popup(panel)->accept();
        QVERIFY(choose({"b.pdf"},true));
        QCOMPARE(picked,QStringList({"a.pdf","b.pdf"}));
        QVERIFY(id!=first);
        panel.SetValidationResult(first,true,QString());
        QVERIFY(!generate->isEnabled());
        panel.SetValidationResult(id,false,QStringLiteral("资产负债表与利润表报告期间不匹配"));
        QVERIFY(!generate->isEnabled() && add->isVisible());
        QVERIFY(popup(panel));
        popup(panel)->accept();
        QVERIFY(choose({"c.pdf"},true));
        QCOMPARE(picked,QStringList({"a.pdf","c.pdf"}));
        panel.SetValidationResult(id,true,QString());
        QVERIFY(generate->isEnabled() && add->isHidden());
        QVERIFY(!popup(panel));
        QVERIFY(panel.findChild<QFrame*>("statusBanner")->isHidden());
        QVERIFY(choose({"b.pdf"},false));
        QCOMPARE(picked,QStringList({"b.pdf"}));
        panel.SetValidationResult(id,false,FinancialImportFeedback::Message(FinancialImportFeedback::Issue::MissingBalance));
        QCOMPARE(add->text(),QStringLiteral("补充资产负债表"));
        QVERIFY(!popup(panel));
        QVERIFY(choose({"a.pdf"},true));
        QCOMPARE(picked,QStringList({"b.pdf","a.pdf"}));
        panel.SetValidationResult(id,true,QString());
        QVERIFY(generate->isEnabled() && !popup(panel));
        QVERIFY(choose({"d.pdf","e.pdf"},false));
        QCOMPARE(picked,QStringList({"d.pdf","e.pdf"}));
        panel.SetValidationResult(id,true,QString());
        QVERIFY(generate->isEnabled() && add->isHidden());
        QVERIFY(!popup(panel));
    }
    void reportCancelAndFailure() {
        WorkAuthorization auth(false);
        ReportBatchPanel panel;
        QVERIFY(!panel.findChild<QPushButton*>("reportEditFileNotes"));
        panel.SetAuthorization(&auth);
        panel.show();
        panel.ImportSources({});
        QVERIFY(!panel.Busy());
        QVERIFY(!popup(panel));
        panel.ImportSources({"D:/anonymous/missing.pdf"});
        panel.Cancel();
        QTRY_VERIFY(!panel.Busy());
        QVERIFY(!popup(panel));
        panel.ImportSources({"D:/anonymous/missing.pdf"});
        QTRY_VERIFY(!panel.Busy());
        QVERIFY(popup(panel));
        QVERIFY(!popup(panel)->findChild<QLabel*>("inputFeedbackText")->text().contains("missing.pdf"));
        QVERIFY(!panel.HasFiles());
    }
    void noPayrollOrWrongFile() {
        WorkAuthorization auth(false);
        PayslipPanel panel;
        panel.SetAuthorization(&auth);
        panel.show();
        panel.Load(QString());
        QVERIFY(!popup(panel));
        auto* choose=panel.findChild<QPushButton*>("payslipDisplayColumns");
        QVERIFY(choose);
        choose->click();
        QVERIFY(popup(panel));
        QVERIFY(popup(panel)->findChild<QLabel*>("inputFeedbackText")->text().contains(QStringLiteral("工资条")));
        popup(panel)->accept();
        panel.Load("wrong.pdf");
        QVERIFY(popup(panel));
        QVERIFY(popup(panel)->findChild<QLabel*>("inputFeedbackText")->text().contains("Excel"));
    }
    void invoiceImportOnlyCurrent() {
        WorkAuthorization auth(false);
        const QList<FileRequirement> inputs{
            FileRequirement("purchase-invoices", QStringLiteral("进项发票"), QString(), {"xlsx"}),
            FileRequirement("sales-invoices", QStringLiteral("销项发票"), QString(), {"xlsx"})};
        AnalysisWorkspace panel(AnalysisModuleDefinition("purchase-sales-invoices",QStringLiteral("票据处理"),QString(),inputs));
        panel.SetAuthorization(&auth);
        quint64 id=0, revision=0;
        connect(&panel, &AnalysisWorkspace::InvoiceImportRequested, this, [&](quint64 value, quint64 rev){
            id=value;
            revision=rev;
        });
        panel.show();
        auto* slot=panel.findChild<FileSlotWidget*>();
        QVERIFY(slot);
        slot->SetFilePath("one.xlsx");
        const auto old=id;
        slot->SetFilePath("two.xlsx");
        QVERIFY(old && id!=old);
        panel.SetInvoiceImportResult(old,revision,false,"anonymous",InvoicePreviewData());
        QVERIFY(!popup(panel));
        panel.SetInvoiceImportResult(id,revision,false,"anonymous",InvoicePreviewData());
        QVERIFY(popup(panel));
        const auto text=popup(panel)->findChild<QLabel*>("inputFeedbackText")->text();
        QVERIFY(text.contains(QStringLiteral("开票日期")));
        QVERIFY(!text.contains("anonymous"));
        panel.findChild<QTabWidget*>("invoiceWorkflowTabs")->setCurrentIndex(0);
        QVERIFY(!popup(panel));
    }
    void preciseGuidanceDoesNotQuoteInput() {
        const auto wage=InputFeedback::PayrollGuidance(QStringLiteral("第 8 行同时填写发放工资和到手工资；private"));
        QVERIFY(wage.contains("8") && wage.contains(QStringLiteral("到手工资")) && !wage.contains("private"));
        QVERIFY(InputFeedback::PayrollGuidance("D:/private.xlsx").isEmpty());
        const auto mail=InputFeedback::PayslipIssue(12,false,false);
        QVERIFY(mail.contains("12") && mail.contains(QStringLiteral("邮箱")));
        const auto occupied=InputFeedback::Guidance(QStringLiteral("文件正被其他程序占用 private"),{});
        QVERIFY(occupied.contains("WPS") && !occupied.contains("private"));
        QVERIFY(!InputFeedback::Guidance(QStringLiteral("文件损坏"),{}).contains(QStringLiteral("占用")));
        const auto period=InputFeedback::Guidance(QStringLiteral("资产负债表与利润表报告期间不匹配 private"),{});
        QVERIFY(period.contains(QStringLiteral("期间不同")) && !period.contains("private"));
        const auto subject=InputFeedback::Guidance(QStringLiteral("所选发票包含不同企业"),{});
        QVERIFY(subject.contains(QStringLiteral("购买方")) && subject.contains(QStringLiteral("销售方")));
    }
    void payrollCalculateWithoutInput() {
        MonthlyPayrollPanel panel(MonthlyEmployeePayroll::PriorPeriodBasic, true);
        panel.show();
        auto* calculate=panel.findChild<QPushButton*>("monthlyCalculate");
        QVERIFY(calculate);
        calculate->click();
        QVERIFY(popup(panel));
        QVERIFY(popup(panel)->findChild<QLabel*>("inputFeedbackText")->text().contains(QStringLiteral("综合所得")));
        QCOMPARE(panel.EmployeeCount(),0);
    }
    void pdfDropRejectsMixedFormats() {
        WorkAuthorization auth(false);
        InvoiceProcessingPdfPanel panel;
        panel.SetAuthorization(&auth);
        panel.show();
        QMimeData data;
        data.setUrls({QUrl::fromLocalFile("D:/anonymous/one.pdf"), QUrl::fromLocalFile("D:/anonymous/another.xlsx")});
        QDragEnterEvent drag(QPoint(2,2), Qt::CopyAction, &data, Qt::LeftButton, Qt::NoModifier);
        QApplication::sendEvent(&panel,&drag);
        QVERIFY(!popup(panel));
        QDropEvent drop(QPointF(2,2), Qt::CopyAction, &data, Qt::LeftButton, Qt::NoModifier);
        QApplication::sendEvent(&panel,&drop);
        QVERIFY(!panel.IsBusy());
        QVERIFY(!drop.isAccepted());
        QVERIFY(popup(panel));
        QCOMPARE(panel.findChild<QTableWidget*>("invoiceBatchFilesTable")->rowCount(),0);
    }
    void pdfQueueGuard() {
        InvoiceProcessingPdfPanel panel;
        panel.show();
        QStringList files;
        while(files.size()<101)files.append("anonymous.pdf");
        panel.SetFiles(files);
        QVERIFY(popup(panel));
        QVERIFY(popup(panel)->findChild<QLabel*>("inputFeedbackText")->text().contains("100"));
        QCOMPARE(panel.findChild<QTableWidget*>("invoiceBatchFilesTable")->rowCount(),0);
    }
};
QTEST_MAIN(InputFeedbackTest)
#include "input-feedback-test.moc"
