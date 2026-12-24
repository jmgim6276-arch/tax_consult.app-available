#include "fileslotwidget.h"
#include "financialimportfeedback.h"
#include "inputfeedback.h"
#include "customererror.h"
#include "analysisworkspace.h"
#include "analysisresultwidget.h"
#include <QComboBox>
#include "invoiceprocessingpdfpanel.h"
#include "payslippanel.h"
#include "reportbatchpanel.h"
#include "monthlypayrollpanel.h"
#include <QtTest>
#include <QScrollBar>
#include "adaptivewindow.h"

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
    void sharedPromptPresentation() {
        CustomerPromptStyle::Policy policy(qApp);
        QWidget panel;
        panel.setStyleSheet("QPushButton { background: red; padding: 12px; } QLabel { font-size: 24px; }");
        panel.show();
        InputFeedback::Show(&panel, QStringLiteral("请重新尝试"));
        QTRY_VERIFY(popup(panel));
        auto* prompt = popup(panel);
        const auto promptStyle = prompt->styleSheet();
        auto* body = prompt->findChild<QLabel*>("inputFeedbackText");
        auto* action = prompt->findChild<QPushButton*>();
        QVERIFY(body && action && prompt->property("customerPrompt").toBool());
        QCOMPARE(body->font().pixelSize(), 14);
        QCOMPARE(body->textFormat(), Qt::PlainText);
        QCOMPARE(action->text(), QStringLiteral("知道了"));
        QVERIFY(action->property("primaryPromptAction").toBool());
        QTest::mouseClick(action, Qt::LeftButton);
        QVERIFY(!popup(panel));

        QMessageBox update(QMessageBox::Information, QStringLiteral("更新已准备好"),
                           QStringLiteral("是否立即重启？"), QMessageBox::NoButton, &panel);
        auto* now = update.addButton(QStringLiteral("立即重启"), QMessageBox::AcceptRole);
        auto* later = update.addButton(QStringLiteral("稍后"), QMessageBox::RejectRole);
        update.setDefaultButton(later);
        update.setEscapeButton(later);
        update.ensurePolished();
        QVERIFY(update.property("customerPrompt").toBool());
        CustomerPromptStyle::finish(&update);
        QCOMPARE(update.styleSheet(), promptStyle);
        QCOMPARE(update.icon(), QMessageBox::Information);
        QVERIFY(now->property("primaryPromptAction").toBool());
        QVERIFY(!later->property("primaryPromptAction").toBool());
        QVERIFY(update.defaultButton()==later && update.escapeButton()==later);
        QCOMPARE(later->text(), QStringLiteral("稍后"));
        QDialog form;
        form.ensurePolished();
        QVERIFY(!form.property("customerPrompt").toBool());
    }
    void promptTextAndButtonsFit() {
        AdaptiveWindow::Policy adapt(qApp);
        CustomerPromptStyle::Policy policy(qApp);
        QWidget panel;
        panel.show();
        const QString longText = QStringLiteral("请核对资产负债表与利润表的报告期间。\n").repeated(70)
            + QStringLiteral("最后一行");
        InputFeedback::Show(&panel, longText);
        QTRY_VERIFY(popup(panel));
        auto* box=popup(panel);
        auto* body=box->findChild<QPlainTextEdit*>("promptTextViewport");
        auto* button=box->findChild<QPushButton*>();
        QVERIFY(body && button && body->isReadOnly());
        QTRY_VERIFY(body->verticalScrollBar()->maximum()>0);
        QCOMPARE(body->toPlainText(), longText);
        QCOMPARE(body->horizontalScrollBar()->maximum(), 0);
        QVERIFY(!box->property("adaptiveDialog").toBool());
        const auto geometry=[box](QWidget* widget) {
            return QRect(widget->mapTo(box,QPoint()), widget->size());
        };
        QVERIFY(box->rect().contains(geometry(body)));
        QVERIFY(box->rect().contains(geometry(button)));
        QVERIFY(!geometry(body).intersects(geometry(button)));
        QVERIFY(button->width() >= button->fontMetrics().size(Qt::TextShowMnemonic, button->text()).width()+24);
        body->moveCursor(QTextCursor::End);
        body->ensureCursorVisible();
        QTRY_VERIFY(body->cursorRect().bottom()<body->viewport()->height());
        QTest::mouseClick(button,Qt::LeftButton);
        QVERIFY(!popup(panel));
    }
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
        QVERIFY(popup(panel));
        QCOMPARE(popup(panel)->findChild<QLabel*>("inputFeedbackText")->text(),
                 FinancialImportFeedback::Message(FinancialImportFeedback::Issue::MissingIncome));
        if (qEnvironmentVariableIsSet("SYY_CAPTURE_PROMPTS")) {
            QTest::qWait(50);
            QVERIFY(popup(panel)->grab().save(QString::fromLocal8Bit(qgetenv("SYY_CAPTURE_PROMPTS"))+"/missing.png"));
        }
        popup(panel)->accept();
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
        QVERIFY(popup(panel));
        QCOMPARE(popup(panel)->findChild<QLabel*>("inputFeedbackText")->text(),
                 FinancialImportFeedback::Message(FinancialImportFeedback::Issue::MissingBalance));
        popup(panel)->accept();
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
    void financialFailureUsesOnlyPlainGuidance() {
        AnalysisWorkspace panel(AnalysisModuleDefinition("financial-statements",QStringLiteral("财税体检"),{}, {financial()}));
        quint64 validation=0, review=0, job=0;
        connect(&panel,&AnalysisWorkspace::ValidationRequested,this,[&](const QString&,quint64 id){validation=id;});
        connect(&panel,&AnalysisWorkspace::ReviewRequested,this,[&](const QString&,quint64 id){review=id;});
        connect(&panel,&AnalysisWorkspace::ExportRequested,this,[&](const QString&,quint64 id){job=id;});
        panel.show();
        auto* slot=panel.findChild<FileSlotWidget*>();
        QVERIFY(slot);
        const auto raw=QStringLiteral("PPT 生成失败：{\"error\":\"SyntaxError\",\"file\":\"<frozen runpy>\",\"line\":259}");
        slot->SetFilePath("first.xlsx");
        panel.SetValidationResult(validation,false,raw);
        QVERIFY(popup(panel));
        QVERIFY(panel.findChild<QFrame*>("statusBanner")->isHidden());
        popup(panel)->accept();
        slot->SetFilePath("second.xlsx");
        panel.SetValidationResult(validation,true,QString());
        auto* analyze=panel.findChild<QPushButton*>("primaryButton");
        QVERIFY(analyze && analyze->isEnabled());
        analyze->click();
        QVERIFY(review);
        AnalysisSummary summary;
        summary.analysisId="anonymous";
        panel.SetAnalysisReady(review,summary);
        auto* result=panel.findChild<AnalysisResultWidget*>();
        QVERIFY(result && result->isVisible());
        auto* format=result->findChild<QComboBox*>("reportFormatSelect");
        auto* status=result->findChild<QLabel*>("financialExportStatus");
        QVERIFY(format && status);
        for (auto name: {"exportReportButton","exportTaxReportButton"}) {
            format->setCurrentIndex(format->findData("pptx"));
            auto* generate=result->findChild<QPushButton*>(name);
            QVERIFY(generate && generate->isEnabled());
            generate->click();
            QVERIFY(job && !generate->isEnabled());
            panel.SetModuleError(job+1,raw);
            QVERIFY(!popup(panel));
            panel.SetModuleError(job,raw);
            QVERIFY(generate->isEnabled() && popup(panel));
            QVERIFY(status->text().isEmpty());
            auto* body=popup(panel)->findChild<QLabel*>("inputFeedbackText");
            QVERIFY(body && body->textFormat()==Qt::PlainText);
            QVERIFY(body->text().contains("PPT") && body->text().contains(QStringLiteral("重试")));
            for (auto* label:panel.findChildren<QLabel*>())
                QVERIFY(!label->text().contains("SyntaxError") && !label->text().contains("runpy"));
            if (qEnvironmentVariableIsSet("SYY_CAPTURE_PROMPTS")) {
                QTest::qWait(50);
                QVERIFY(popup(panel)->grab().save(QString::fromLocal8Bit(qgetenv("SYY_CAPTURE_PROMPTS"))+"/"+name+".png"));
            }
            popup(panel)->accept();
            panel.SetModuleError(job,raw);
            QVERIFY(!popup(panel));
        }
    }
    void payrollParserMissing() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const auto var="SYY_EXCEL_PARSER_PATH";
        const auto previous=qgetenv(var);
        qputenv(var,dir.filePath("missing/excel-parser.exe").toLocal8Bit());
        MonthlyPayrollPanel panel(MonthlyEmployeePayroll::PriorPeriodBasic, true);
        panel.show();
        panel.SetActive(true);
        const bool started=panel.StartImport(dir.filePath("demo.xlsx"));
        QElapsedTimer timer;
        timer.start();
        while(panel.ImportRunning() && timer.elapsed()<5000) QTest::qWait(10);
        if(previous.isNull()) qunsetenv(var); else qputenv(var,previous);
        QVERIFY(started && !panel.ImportRunning());
        auto* status=panel.findChild<QLabel*>("monthlyStatus");
        QVERIFY(status && status->text().isEmpty() && popup(panel));
        auto* hint=popup(panel)->findChild<QLabel*>("inputFeedbackText");
        QVERIFY(hint && hint->text().contains(QStringLiteral("重新安装税参谋")));
        QVERIFY(!hint->text().contains(".exe") && !hint->text().contains("demo"));
    }
    void customerDiagnosticBoundary() {
        QTemporaryDir temp;
        QVERIFY(temp.isValid());
        const auto old=qgetenv("LOCALAPPDATA");
        qputenv("LOCALAPPDATA",temp.path().toLocal8Bit());
        const QStringList failures{
            QStringLiteral("Unable to read workbook: D:\\anonymous\\hidden.xlsx"),
            QStringLiteral("请检查：{\"error\":\"SyntaxError\",\"line\":259}"),
            QStringLiteral("无法保存：Permission denied"), QStringLiteral("No such file or directory"),
            QStringLiteral("运行失败，Win32 2"), QStringLiteral("无法写入报告资源：assets/historical/example.js"),
            QStringLiteral("报告图表转换失败：unknown chart variable: hidden"),
            QStringLiteral("无法导出：<frozen runpy>"),QStringLiteral("启动失败：QProcess"),
            QStringLiteral("导入失败：hidden@example.invalid")};
        for(const auto& text:failures) {
            const auto safe=CustomerError::Safe(text);
            QVERIFY(safe==CustomerError::Retry() || safe==CustomerError::Read() ||
                    safe==QStringLiteral("没有权限访问文件。请检查文件夹权限，或更换位置后重试。"));
        }
        QCOMPARE(CustomerError::Safe(QStringLiteral("未找到 Excel 解析组件 excel-parser.exe")),CustomerError::Repair());
        const auto guidance=QStringLiteral("第 3 行金额格式有误，请检查后重新导入。");
        QCOMPARE(CustomerError::Safe(guidance),guidance);
        if (old.isNull()) qunsetenv("LOCALAPPDATA"); else qputenv("LOCALAPPDATA",old);
        QDir logs(temp.filePath(QStringLiteral("税参谋2.0/日志/操作异常")));
        const auto entries=logs.entryList({"*.log"},QDir::Files);
        QVERIFY(!entries.isEmpty());
        for (const auto& name:entries) {
            QFile log(logs.filePath(name)); QVERIFY(log.open(QIODevice::ReadOnly));
            for(const auto& line:log.readAll().split('\n'))if(!line.isEmpty())
                QVERIFY(QRegularExpression("^[0-9]{2} [0-9]{2}:[0-9]{2} (component|read|save|busy|timeout|internal)$")
                        .match(QString::fromLatin1(line)).hasMatch());
        }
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
        auto* status=panel.findChild<QLabel*>("reportImportStatus");
        QVERIFY(status);
        QCOMPARE(status->text(),CustomerError::Repair());
        QCOMPARE(popup(panel)->findChild<QLabel*>("inputFeedbackText")->text(),status->text());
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
        popup(panel)->accept();
        slot->SetFilePath("third.xlsx");
        panel.SetInvoiceImportResult(id,revision,false,QStringLiteral("进项：未找到 Excel 解析组件 excel-parser.exe"),InvoicePreviewData());
        auto* status=panel.findChild<QLabel*>("invoiceImportStatus");
        QVERIFY(status && popup(panel));
        QVERIFY(!status->text().contains(".exe") && !status->toolTip().contains(".exe"));
        QVERIFY(popup(panel)->findChild<QLabel*>("inputFeedbackText")->text().contains(QStringLiteral("重新安装")));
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
