#include "invoiceprocessingpdfpanel.h"
#include <QtTest>
#include <QPdfWriter>
#include <QPainter>

class PdfPanelTest : public QObject {
    Q_OBJECT
private slots:
    void invoiceScopeAndAbnormalReviewOnly() {
        QCOMPARE(InvoiceNotice::Action(true,false),QStringLiteral("生成进项分析报告"));
        QCOMPARE(InvoiceNotice::Action(false,true),QStringLiteral("生成销项分析报告"));
        QCOMPARE(InvoiceNotice::Action(true,true),QStringLiteral("生成进销项分析报告"));
        QWidget parent;
        QVERIFY(InvoiceNotice::Confirm(&parent,QString()));
        QVERIFY(!parent.findChild<QMessageBox*>());
        const auto row=[](QString name,QString id,QString number,QString hash) {
            return QJsonObject{{"fields",QJsonObject{{"buyer",name},{"buyerId",id},{"number",number}}},
                               {"sha256",hash},{"included",true}};
        };
        const auto first=row("synthetic A","ID-A","0001","hash1");
        const auto second=row("synthetic A","ID-B","0002","hash2");
        QVERIFY(InvoiceBatchReimbursementWarning({first},"synthetic A","ID-A",false).isEmpty());
        const QJsonArray input{first,second,second,row("synthetic A","ID-A","0001","hash3"),row("","","","hash4")};
        const auto message=InvoiceBatchReimbursementWarning(input,"synthetic A","ID-A",true);
        QVERIFY(message.contains(QStringLiteral("其他购买方 2 张")));
        QVERIFY(message.contains(QStringLiteral("疑似重复 2 张")));
        QVERIFY(message.contains(QStringLiteral("购买方未识别 1 张")));
        QVERIFY(message.contains(QStringLiteral("已报销")));
        QVERIFY(!message.contains("synthetic")&&!message.contains("ID-A")&&!message.contains("hash1")&&!message.contains("0001"));
        for (const auto choice : {QMessageBox::No,QMessageBox::Yes}) {
            QTimer::singleShot(25,&parent,[choice]{
                auto* prompt=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
                if(!prompt){if(auto* modal=qobject_cast<QDialog*>(QApplication::activeModalWidget()))modal->reject();QFAIL("review missing");}
                const bool safe=prompt->defaultButton()==prompt->button(QMessageBox::No);
                prompt->button(choice)->click();
                QVERIFY(safe);
            });
            QCOMPARE(InvoiceNotice::Confirm(&parent,message),choice==QMessageBox::Yes);
        }
    }
    void portraitWrappedGenerationAndVisibleFailure() {
        const QString runtime=QString::fromLocal8Bit(qgetenv("INVOICE_BATCH_COMPLETE_RUNTIME"));QVERIFY(!runtime.isEmpty());
        for(const int scenario:{0,1,2,3,4,5,6,7,8,9}){
            const int lines=scenario==0?5:40;bool interrupted=false;
            QTemporaryDir dir;const QString source=dir.filePath("wrapped.pdf");
            const QString script=QStringLiteral("import sys\nsys.path.insert(0,sys.argv[1]+'/invoicebatch-deps')\nfrom reportlab.pdfgen import canvas\nfrom reportlab.pdfbase import pdfmetrics\nfrom reportlab.pdfbase.cidfonts import UnicodeCIDFont\npdfmetrics.registerFont(UnicodeCIDFont('STSong-Light'))\nc=canvas.Canvas(sys.argv[2],pagesize=(595,842));c.setFont('STSong-Light',10)\nfor x,y,t in [(300,800,'发票号码:12345678901234567890'),(300,780,'开票日期:2026年11月06日'),(30,740,'名称:合成购买方'),(320,740,'名称:合成销售方'),(40,680,'项目名称'),(200,680,'单价'),(290,680,'数量'),(390,680,'金额'),(460,680,'税率'),(540,680,'税额'),(200,650,'20.00'),(290,650,'1'),(390,650,'20.00'),(460,650,'0%'),(540,650,'0.00'),(40,150,'合计'),(390,150,'¥20.00'),(540,150,'¥0.00'),(30,120,'价税合计（大写）'),(380,120,'（小写）¥20.00'),(30,80,'开票人:合成人')]:c.drawString(x,y,t)\nfor i in range(int(sys.argv[3])):c.drawString(20,650-i*12,'合成运输服务明细')\nc.save()\n");
            QProcess fixture;fixture.start(runtime+"/runtime/python/python.exe",{"-B","-c",script,runtime,source,QString::number(lines)});QVERIFY(fixture.waitForFinished());QCOMPARE(fixture.exitCode(),0);
            WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},scenario==9?10000:60000);InvoiceProcessingPdfPanel panel;panel.SetAuthorization(&auth);panel.SetBatchRuntime(runtime);panel.SetWorkerPath(PdfHelperPaths::Directory(QDir(runtime)).filePath("invoice-processing-pdf-worker.exe"));panel.resize(1240,720);panel.show();panel.SetFiles({source});QTRY_VERIFY(!panel.IsBusy());
            panel.findChild<QRadioButton*>("invoiceReimbursementPortrait")->click();int folders=0,success=0,failure=0,reviews=0;QTimer driver;driver.setInterval(20);
            connect(&driver,&QTimer::timeout,&panel,[&]{
                if(auto* review=dynamic_cast<InvoiceBatchReview*>(QApplication::activeModalWidget())){++reviews;review->reject();}
                if(auto* folder=qobject_cast<QFileDialog*>(QApplication::activeModalWidget())){++folders;folder->setDirectory(dir.path());folder->selectFile(dir.path());if(auto* edit=folder->findChild<QLineEdit*>("fileNameEdit"))edit->setText(dir.path());QMetaObject::invokeMethod(folder,"done",Qt::DirectConnection,Q_ARG(int,QDialog::Accepted));
                    if(scenario>=2&&scenario<=5)QTimer::singleShot(0,&panel,[&]{QVERIFY(panel.IsBusy());interrupted=true;if(scenario==2)panel.Cancel("test cancel");else if(scenario==3)panel.SetFiles({source});else if(scenario==4)auth.Deny();else panel.hide();});}
                for(auto* box:panel.findChildren<QMessageBox*>())if(box->isVisible()){
                    if(box->objectName()=="invoiceBatchCompletionPrompt"){++success;box->button(QMessageBox::No)->click();}
                    if(box->objectName()=="invoiceBatchFailurePrompt"){if(!failure)++failure;QVERIFY(box->text().contains(QStringLiteral("概要过长")));if(scenario<6)box->accept();}
                }
            });driver.start();QPushButton* generate=nullptr;for(auto* b:panel.findChildren<QPushButton*>())if(b->text()==QStringLiteral("生成报销单"))generate=b;QVERIFY(generate);generate->click();
            QElapsedTimer elapsed;elapsed.start();while(!success&&!failure&&!(interrupted&&!panel.IsBusy())&&elapsed.elapsed()<15000)QTest::qWait(20);
            if(scenario>=2&&scenario<=5){QVERIFY(interrupted);QTest::qWait(400);}
            QCOMPARE(folders,1);QCOMPARE(reviews,0);QCOMPARE(success,scenario==0?1:0);QCOMPARE(failure,scenario==1||scenario>=6?1:0);QVERIFY(!panel.IsBusy());
            QCOMPARE(QDir(dir.path()).entryList({QStringLiteral("票据处理_*")},QDir::Dirs).size(),lines==5?1:0);
            if(scenario>=6){
                driver.stop();QPointer<QMessageBox> box=panel.findChild<QMessageBox*>("invoiceBatchFailurePrompt");QVERIFY(box&&box->isVisible());
                if(scenario==6)auth.Deny();else if(scenario==7)panel.SetFiles({source});else if(scenario==8)panel.hide();
                QTRY_VERIFY_WITH_TIMEOUT(!box||!box->isVisible(),12000);
                QCOMPARE(QDir(dir.path()).entryList(QDir::AllEntries|QDir::Hidden|QDir::NoDotAndDotDot).size(),1);
            }
        }
    }
    void conversionCancellationAndRevocationRemoveStaging() {
        const QString runtime=QString::fromLocal8Bit(qgetenv("INVOICE_BATCH_COMPLETE_RUNTIME"));if(runtime.isEmpty())QSKIP("Complete private runtime required");
        const QString source=QString::fromLocal8Bit(qgetenv("INVOICE_OFD_FIXTURE"));QFile file(source);QVERIFY(file.open(QIODevice::ReadOnly));const QString hash=QString::fromLatin1(QCryptographicHash::hash(file.readAll(),QCryptographicHash::Sha256).toHex());file.close();
        QJsonArray inputs;for(int i=0;i<80;++i)inputs.append(QJsonObject{{"path",source},{"sha256",hash}});
        QTemporaryDir dir;WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);InvoiceBatchTasks tasks(this);tasks.SetRuntime(runtime);bool done=false,failed=false;
        const QJsonObject request{{"operation","ofd"},{"inputs",inputs},{"destinationDirectory",dir.path()}};
        auto success=[&](const QJsonObject&,const QString&){done=true;};auto failure=[&](const QString&){failed=true;};
        tasks.Start(request,&auth,[]{return true;},success,failure);QTest::qWait(800);QVERIFY(tasks.Busy());tasks.Cancel();QVERIFY(!tasks.Busy());QVERIFY(!done);QCOMPARE(QDir(dir.path()).entryList(QDir::AllEntries|QDir::Hidden|QDir::NoDotAndDotDot).size(),0);
        tasks.Start(request,&auth,[]{return true;},success,failure);QTest::qWait(800);QVERIFY(tasks.Busy());auth.Deny();QTRY_VERIFY(!tasks.Busy());QVERIFY(failed);QVERIFY(!done);QCOMPARE(QDir(dir.path()).entryList(QDir::AllEntries|QDir::Hidden|QDir::NoDotAndDotDot).size(),0);
    }
    void fourDataActionsPromptAfterPublishing() {
        const QString runtime=QString::fromLocal8Bit(qgetenv("INVOICE_BATCH_COMPLETE_RUNTIME"));
        if(runtime.isEmpty())QSKIP("Complete private runtime is required for four-action integration");
        QTemporaryDir dir;const QString source=dir.filePath("synthetic.pdf");QVERIFY(QFile::copy(QString::fromLocal8Bit(qgetenv("INVOICE_PDF_FIXTURE")),source));
        WorkAuthorization auth(false);InvoiceProcessingPdfPanel panel;panel.SetAuthorization(&auth);panel.SetBatchRuntime(runtime);panel.SetWorkerPath(PdfHelperPaths::Directory(QDir(runtime)).filePath("invoice-processing-pdf-worker.exe"));panel.SetFiles({source,source});QTRY_VERIFY(!panel.IsBusy());
        auto* queue=panel.findChild<QTableWidget*>("invoiceBatchFilesTable");for(int row=0;row<2;++row)queue->item(row,0)->setCheckState(Qt::Unchecked);
        QVERIFY(panel.findChild<QRadioButton*>("invoiceReimbursementXlsx")->isChecked());QVERIFY(panel.findChild<QRadioButton*>("invoiceReimbursementLandscape")->isChecked());
        panel.findChild<QRadioButton*>("invoiceExcelFirstItem")->click();QVERIFY(panel.findChild<QRadioButton*>("invoiceReimbursementXlsx")->isChecked());
        int prompts=0,reviews=0,confirmations=0,folders=0;QTimer driver;driver.setInterval(30);
        connect(&driver,&QTimer::timeout,&panel,[&]{

            if(auto* review=dynamic_cast<InvoiceBatchReview*>(QApplication::activeModalWidget())){++reviews;review->reject();return;}
            if(auto* warning=panel.findChild<QMessageBox*>("invoiceReviewConfirmation")){
                ++confirmations;warning->button(confirmations==1?QMessageBox::No:QMessageBox::Yes)->click();return;
            }
            if(auto* dialog=qobject_cast<QFileDialog*>(QApplication::activeModalWidget())){++folders;const bool folder=dialog->fileMode()==QFileDialog::Directory||dialog->fileMode()==QFileDialog::DirectoryOnly;const QString selected=folder?dir.path():QString::fromLocal8Bit(qgetenv("INVOICE_OFD_FIXTURE"));dialog->setDirectory(folder?dir.path():QFileInfo(selected).absolutePath());dialog->selectFile(selected);if(auto* edit=dialog->findChild<QLineEdit*>("fileNameEdit"))edit->setText(selected);QMetaObject::invokeMethod(dialog,"done",Qt::DirectConnection,Q_ARG(int,QDialog::Accepted));return;}
            for(auto* box:panel.findChildren<QMessageBox*>("invoiceBatchCompletionPrompt"))if(box->isVisible()){++prompts;box->button(QMessageBox::No)->click();}
        });driver.start();
        for(auto* button:panel.findChildren<QPushButton*>())
            if(button->text()==QStringLiteral("生成报销单")){button->click();break;}
        QTRY_COMPARE(confirmations,1);
        QCOMPARE(folders,0);QCOMPARE(prompts,0);QVERIFY(!panel.IsBusy());
        QCOMPARE(queue->rowCount(),2);
        QVERIFY(!panel.findChild<QLabel*>("invoicePdfStatus")->text().contains(QStringLiteral("正在处理")));
        for(const QString& label:{QStringLiteral("导出 Excel"),QStringLiteral("生成报销单"),QStringLiteral("全部转图片"),QStringLiteral("OFD 格式转 PDF")}){
            const int before=prompts;QPushButton* action=nullptr;for(auto* button:panel.findChildren<QPushButton*>())if(button->text()==label){action=button;break;}QVERIFY(action);QVERIFY(action->isEnabled());action->click();QElapsedTimer elapsed;elapsed.start();while(prompts==before&&elapsed.elapsed()<20000)QTest::qWait(20);QVERIFY2(prompts==before+1,qPrintable(panel.findChild<QLabel*>("invoicePdfStatus")->text()));QVERIFY(!panel.IsBusy());
        }
        QCOMPARE(QDir(dir.path()).entryList({QStringLiteral("票据处理_*")},QDir::Dirs).size(),4);
        QCOMPARE(confirmations,2);QCOMPARE(reviews,0);QVERIFY(queue->item(1,5)->text().contains(QStringLiteral("重复")));
        int images=0,reimbursements=0;for(const auto& folder:QDir(dir.path()).entryList({QStringLiteral("票据处理_*")},QDir::Dirs)){QDir output(dir.filePath(folder));images+=output.entryList({"*.png"},QDir::Files).size();if(output.exists(QStringLiteral("费用报销单.xlsx"))){++reimbursements;QProcess reader;reader.start(runtime+"/runtime/python/python.exe",{"-B","-c","import sys,zipfile,xml.etree.ElementTree as E;z=zipfile.ZipFile(sys.argv[1]);r=E.fromstring(z.read('xl/worksheets/sheet1.xml'));n={'s':'http://schemas.openxmlformats.org/spreadsheetml/2006/main'};d={c.get('r'):c.find('s:v',n).text for c in r.findall('.//s:c',n) if c.find('s:v',n) is not None};assert float(d['I7'])==float(d['S7']);assert float(d['P3'])==2*float(d['I7'])",output.filePath(QStringLiteral("费用报销单.xlsx"))});QVERIFY(reader.waitForFinished());QCOMPARE(reader.exitCode(),0);}}
        QCOMPARE(images,2);QCOMPARE(reimbursements,1);QVERIFY(panel.findChild<QProgressBar*>("invoiceBatchProgress")->isHidden());
    }
    void companyCandidatesNormalizeNamesWithoutChangingRecords() {
        QJsonArray records;for(const auto& pair:QList<QPair<QString,QString>>{{QStringLiteral("合成（北京）公司"),"ID1"},{QStringLiteral("合成 (北京) 公司"),"ID1"},{QStringLiteral("合成(北京)公司"),"ID2"},{QStringLiteral("其它公司"),"ID3"}})records.append(QJsonObject{{"fields",QJsonObject{{"buyer",pair.first},{"buyerId",pair.second}}},{"included",true}});
        const QJsonArray original=records;QStringList labels;const auto names=InvoiceBatchCompanies(records,labels);
        QCOMPARE(names.size(),3);QCOMPARE(names.first(),QStringLiteral("合成（北京）公司"));QVERIFY(labels[0].contains("ID1"));QVERIFY(labels[1].contains("ID2"));QCOMPARE(labels[2],QStringLiteral("其它公司"));QCOMPARE(records,original);
    }
    void companySelectionRequiresExplicitChoiceAndSupportsCancel() {
        QWidget parent;QString company="unchanged";
        QTimer::singleShot(10,&parent,[]{auto* dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);QVERIFY(!dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->isEnabled());dialog->reject();});
        QVERIFY(!InvoiceBatchChooseCompany(&parent,{"Company A","Company B"},company));QCOMPARE(company,QString("unchanged"));
        QTimer::singleShot(10,&parent,[]{auto* dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());auto* table=dialog->findChild<QTableWidget*>("invoiceBatchCompanyTable");table->selectRow(1);QMetaObject::invokeMethod(table,"cellDoubleClicked",Qt::DirectConnection,Q_ARG(int,1),Q_ARG(int,0));});
        QVERIFY(InvoiceBatchChooseCompany(&parent,{"Company A","Company B"},company));QCOMPARE(company,QString("Company B"));
        QVERIFY(InvoiceBatchChooseCompany(&parent,{"Company C"},company));QCOMPARE(company,QString("Company C"));
    }
    void companyCancelAndRevocationDoNotPublishOrDiscardEditsOnMergeSelection() {
        const QString runtime=QString::fromLocal8Bit(qgetenv("INVOICE_BATCH_COMPLETE_RUNTIME"));QVERIFY(!runtime.isEmpty());
        const QString source=QString::fromLocal8Bit(qgetenv("INVOICE_PDF_FIXTURE"));QTemporaryDir dir;WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);
        InvoiceProcessingPdfPanel panel;panel.SetAuthorization(&auth);panel.SetBatchRuntime(runtime);panel.SetWorkerPath(PdfHelperPaths::Directory(QDir(runtime)).filePath("invoice-processing-pdf-worker.exe"));panel.SetFiles({source,source});QTRY_VERIFY(!panel.IsBusy());
        int reviews=0,companies=0,folders=0;bool revoke=false;QTimer driver;driver.setInterval(20);
        connect(&driver,&QTimer::timeout,&panel,[&]{
            if(auto* review=dynamic_cast<InvoiceBatchReview*>(QApplication::activeModalWidget())){++reviews;auto* table=review->findChild<QTableWidget*>("invoiceBatchReviewTable");QVERIFY(table->isColumnHidden(0));table->item(0,9)->setText("Company A");table->item(1,9)->setText("Company B");review->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();return;}
            if(auto* dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget())){if(dialog->objectName()=="invoiceBatchCompanyDialog"){++companies;if(revoke){auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);dialog->findChild<QTableWidget*>()->selectRow(1);dialog->accept();}else dialog->reject();return;}}
            if(auto* dialog=qobject_cast<QFileDialog*>(QApplication::activeModalWidget())){++folders;dialog->reject();}
        });driver.start();
        QPushButton *edit=nullptr,*generate=nullptr;for(auto* button:panel.findChildren<QPushButton*>()){if(button->text()==QStringLiteral("修正识别信息（可选）"))edit=button;if(button->text()==QStringLiteral("生成报销单"))generate=button;}QVERIFY(edit);QVERIFY(generate);edit->click();QTRY_COMPARE(reviews,1);
        auto* queue=panel.findChild<QTableWidget*>("invoiceBatchFilesTable");queue->item(0,0)->setCheckState(Qt::Unchecked);queue->item(1,0)->setCheckState(Qt::Unchecked);
        generate->click();QCOMPARE(companies,1);QCOMPARE(reviews,1);QCOMPARE(folders,0);
        revoke=true;generate->click();QCOMPARE(companies,2);QCOMPARE(folders,0);QVERIFY(!panel.findChild<QMessageBox*>("invoiceBatchCompletionPrompt"));QCOMPARE(QDir(dir.path()).entryList(QDir::AllEntries|QDir::Hidden|QDir::NoDotAndDotDot).size(),0);
    }
    void folderAuthorizationAbaRejectsOldRecognizedRecords() {
        const QString runtime=QString::fromLocal8Bit(qgetenv("INVOICE_BATCH_COMPLETE_RUNTIME"));QVERIFY(!runtime.isEmpty());
        const QString source=QString::fromLocal8Bit(qgetenv("INVOICE_PDF_FIXTURE"));QTemporaryDir dir;WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);
        InvoiceProcessingPdfPanel panel;panel.SetAuthorization(&auth);panel.SetBatchRuntime(runtime);panel.SetWorkerPath(PdfHelperPaths::Directory(QDir(runtime)).filePath("invoice-processing-pdf-worker.exe"));panel.SetFiles({source});QTRY_VERIFY(!panel.IsBusy());
        int folders=0;QTimer driver;driver.setInterval(20);connect(&driver,&QTimer::timeout,&panel,[&]{if(auto* dialog=qobject_cast<QFileDialog*>(QApplication::activeModalWidget())){++folders;auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);dialog->setDirectory(dir.path());dialog->selectFile(dir.path());QMetaObject::invokeMethod(dialog,"done",Qt::DirectConnection,Q_ARG(int,QDialog::Accepted));}});driver.start();
        QPushButton* exportButton=nullptr;for(auto* button:panel.findChildren<QPushButton*>())if(button->text()==QStringLiteral("导出 Excel"))exportButton=button;QVERIFY(exportButton);exportButton->click();QTRY_COMPARE(folders,1);QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(!panel.findChild<QMessageBox*>("invoiceBatchCompletionPrompt"));QCOMPARE(QDir(dir.path()).entryList(QDir::AllEntries|QDir::Hidden|QDir::NoDotAndDotDot).size(),0);
    }
    void dataWorkerPublishesXlsxAndRejectsChangedSource() {
        QTemporaryDir dir;QVERIFY(dir.isValid());const QString source=dir.filePath("source.pdf");
        {QPdfWriter writer(source);QPainter painter(&writer);painter.drawText(100,100,"Synthetic invoice");}
        QFile f(source);QVERIFY(f.open(QIODevice::ReadOnly));const QString hash=QString::fromLatin1(QCryptographicHash::hash(f.readAll(),QCryptographicHash::Sha256).toHex());f.close();
        const QJsonArray inputs{QJsonObject{{"path",source},{"sha256",hash}}};
        WorkAuthorization auth(false);InvoiceBatchTasks tasks(this);tasks.SetRuntime(QString::fromLocal8Bit(qgetenv("INVOICE_BATCH_RUNTIME")));
        bool finished=false;QString error,output;QJsonArray records;
        tasks.Start(QJsonObject{{"operation","recognize"},{"inputs",inputs}},&auth,[]{return true;},[&](const QJsonObject& r,const QString&){records=r.value("records").toArray();finished=true;},[&](const QString& e){error=e;finished=true;});
        QTRY_VERIFY(finished);QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(records.size(),1);
        finished=false;
        QJsonObject request{{"operation","excel"},{"inputs",inputs},{"records",records},{"destinationDirectory",dir.path()}};
        tasks.Start(request,&auth,[]{return true;},[&](const QJsonObject&,const QString& p){output=p;finished=true;},[&](const QString& e){error=e;finished=true;});
        QTRY_VERIFY(finished);QVERIFY2(error.isEmpty(),qPrintable(error));QVERIFY(QFileInfo(output).size()>0);
        QFile xlsx(output);QVERIFY(xlsx.open(QIODevice::ReadOnly));QCOMPARE(xlsx.read(2),QByteArray("PK"));
        QVERIFY(f.open(QIODevice::Append));f.write("changed");f.close();finished=false;
        tasks.Start(request,&auth,[]{return true;},[&](const QJsonObject&,const QString&){QFAIL("Changed source published");},[&](const QString& e){error=e;finished=true;});
        QTRY_VERIFY(finished);QVERIFY(!error.isEmpty());QCOMPARE(QDir(dir.path()).entryList({QStringLiteral("票据处理_*")},QDir::Dirs).size(),1);
    }
    void reviewPreservesEditsAndParticipation() {
        QJsonObject record{{"fields",QJsonObject{{"number","12345678901234567890"}}},{"included",true},{"reviewed",false}};
        QWidget parent;InvoiceBatchReview dialog(QJsonArray{record},&parent);auto* table=dialog.findChild<QTableWidget*>("invoiceBatchReviewTable");
        table->item(0,0)->setCheckState(Qt::Unchecked);table->item(0,5)->setText("98765432109876543210");
        dialog.findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
        const auto saved=dialog.Records()[0].toObject();QVERIFY(!saved.value("included").toBool());QVERIFY(!saved.value("reviewed").toBool());QVERIFY(saved.value("manuallyEdited").toBool());QCOMPARE(saved.value("fields").toObject().value("number").toString(),QString("98765432109876543210"));
    }
    void itemEditingKeepsStableSource() {
        QJsonObject item{{"id","original-item"},{"name","original"},{"source",QJsonObject{{"page",2},{"y",300}}}};
        QJsonObject record{{"items",QJsonArray{item}},{"originalItems",QJsonArray{item}}};QWidget parent;InvoiceBatchReview review(QJsonArray{record},&parent);
        review.findChild<QTableWidget*>("invoiceBatchReviewTable")->selectRow(0);
        QTimer::singleShot(10,&review,[&]{auto* dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);auto* grid=dialog->findChild<QTableWidget*>();QVERIFY(grid);grid->item(0,0)->setText("changed");dialog->accept();});
        for(auto* button:review.findChildren<QPushButton*>())if(button->text()==QStringLiteral("商品明细 / 原文")){button->click();break;}
        review.findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();const auto saved=review.Records()[0].toObject().value("items").toArray()[0].toObject();QCOMPARE(saved.value("name").toString(),QString("changed"));QCOMPARE(saved.value("id").toString(),QString("original-item"));QCOMPARE(saved.value("source").toObject().value("page").toInt(),2);
    }
    void completionPromptChoicesAndInvalidation() {
        QWidget parent;
        bool current = true;
        int opened = 0;
        QPointer<QMessageBox> box = InvoiceBatchAskOpen(&parent, "generated.pdf", [&] { return current; }, [&] { ++opened; });
        QVERIFY(box); box->button(QMessageBox::No)->click(); QCOMPARE(opened, 0);
        box = InvoiceBatchAskOpen(&parent, "generated.pdf", [&] { return current; }, [&] { ++opened; });
        box->button(QMessageBox::Yes)->click(); QCOMPARE(opened, 1);
        box = InvoiceBatchAskOpen(&parent, "generated.pdf", [&] { return current; }, [&] { ++opened; });
        current = false; box->button(QMessageBox::Yes)->click(); QCOMPARE(opened, 1);
        QVERIFY(!InvoiceBatchAskOpen(&parent, "stale.pdf", [&] { return current; }, [&] { ++opened; }));
    }
    void publishedOutputPromptsOnceAndKeepsDeclinedFile() {
        QTemporaryDir directory;
        const QString source = directory.filePath("input.pdf"), output = directory.filePath("output.pdf");
        { QPdfWriter writer(source); QPainter painter(&writer); painter.drawText(100, 100, "Invoice 42.00"); }
        WorkAuthorization authorization(false);
        InvoiceProcessingPdfPanel panel; panel.SetAuthorization(&authorization);
        panel.SetWorkerPath(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_WORKER")));
        panel.SetFiles({source}); QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(!panel.findChild<QMessageBox*>("invoiceBatchCompletionPrompt"));
        panel.StartMerge(output); QTRY_VERIFY(!panel.IsBusy());
        auto* box = panel.findChild<QMessageBox*>("invoiceBatchCompletionPrompt");
        QVERIFY(box); QVERIFY(QFileInfo::exists(output));
        QCOMPARE(panel.findChildren<QMessageBox*>("invoiceBatchCompletionPrompt").size(), 1);
        box->button(QMessageBox::No)->click(); QTest::qWait(10);
        QVERIFY(QFileInfo::exists(output));
        panel.StartMerge(output); QTest::qWait(10);
        QVERIFY(!panel.findChild<QMessageBox*>("invoiceBatchCompletionPrompt"));
        panel.StartMerge(directory.filePath("cancelled.pdf")); panel.Cancel(QString()); QTest::qWait(50);
        QVERIFY(!panel.findChild<QMessageBox*>("invoiceBatchCompletionPrompt"));
    }
    void buildAuthorizationBoundary() {
        WorkAuthorization denied;
        QCOMPARE(InvoicePdfAuthorization(&denied), &denied);
        QVERIFY(!InvoicePdfAuthorization(&denied)->Allows("purchase-sales-invoices"));
#ifdef CAISHUI_ACCOUNT_CLIENT
        QVERIFY(InvoicePdfAuthorization(nullptr) == nullptr);
#else
        QVERIFY(InvoicePdfAuthorization(nullptr)->Allows("purchase-sales-invoices"));
#endif
    }
    void rejectsMissingAuthorizationAndWorker() {
        InvoiceProcessingPdfPanel panel;
        panel.SetFiles({"missing.pdf"});
        QVERIFY(!panel.IsBusy());
        QVERIFY(panel.findChild<QLabel*>("invoicePdfStatus")->text().contains(QStringLiteral("未授权")));
        WorkAuthorization authorization(false); panel.SetAuthorization(&authorization);
        panel.SetWorkerPath("missing-worker.exe"); panel.SetFiles({"missing.pdf"});
        QCOMPARE(panel.findChild<QLabel*>("invoicePdfStatus")->text(),CustomerError::Repair());
    }
    void realWorkerLifecycle() {
        QTemporaryDir directory; QVERIFY(directory.isValid());
        const QString source = directory.filePath("source.pdf");
        { QPdfWriter writer(source); QPainter painter(&writer); painter.drawText(100, 100, "Invoice 12345.67"); }
        WorkAuthorization authorization;
        authorization.Grant({"purchase-sales-invoices"}, 60000);
        InvoiceProcessingPdfPanel panel; panel.SetAuthorization(&authorization);
        panel.SetWorkerPath(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_WORKER")));
        panel.SetFiles({source}); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(panel.findChild<QTableWidget*>("invoiceBatchFilesTable")->item(0, 3)->text(), QString("1"));
        const QString output = directory.filePath("merged.pdf");
        panel.StartMerge(output); QTRY_VERIFY(!panel.IsBusy()); QVERIFY(QFileInfo(output).size() > 0);
        QFile saved(output); QVERIFY(saved.open(QIODevice::ReadOnly)); const QByteArray original = saved.readAll(); saved.close();
        panel.StartMerge(output); QVERIFY(!panel.IsBusy()); QVERIFY(saved.open(QIODevice::ReadOnly)); QCOMPARE(saved.readAll(), original); saved.close();
        const QString cancelled = directory.filePath("cancelled.pdf");
        panel.StartMerge(cancelled); panel.Cancel("cancel"); QTest::qWait(200); QVERIFY(!QFileInfo::exists(cancelled));
        const QString revoked = directory.filePath("revoked.pdf");
        panel.StartMerge(revoked); authorization.Deny(); QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(!QFileInfo::exists(revoked));
        authorization.Grant({"purchase-sales-invoices"}, 0);
        panel.SetFiles({source}); QVERIFY(!panel.IsBusy());
        authorization.Grant({"purchase-sales-invoices"}, 60000);
        panel.SetFiles({source}); authorization.Deny(); QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(panel.findChild<QLabel*>("invoicePdfStatus")->text().contains(QStringLiteral("失效")));
        panel.SetFiles({source}); QVERIFY(!panel.IsBusy());
        authorization.Grant({"purchase-sales-invoices"}, 60000);
        panel.SetFiles({source}); QTRY_VERIFY(!panel.IsBusy());
        panel.StartMerge(directory.filePath("restored.pdf")); QTRY_VERIFY(!panel.IsBusy()); QVERIFY(QFileInfo::exists(directory.filePath("restored.pdf")));
        panel.SetTimeout(1); panel.SetFiles({source}); QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(panel.findChild<QLabel*>("invoicePdfStatus")->text().contains(QStringLiteral("超时")));
        panel.SetFiles({}); QCOMPARE(panel.findChild<QTableWidget*>("invoiceBatchFilesTable")->rowCount(), 0);
        panel.SetTimeout(60000); panel.SetFiles({source}); panel.SetFiles({});
        QTest::qWait(150); QCOMPARE(panel.findChild<QTableWidget*>("invoiceBatchFilesTable")->rowCount(), 0);
        panel.SetWorkerPath(source); panel.SetFiles({source}); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(panel.findChild<QLabel*>("invoicePdfStatus")->text(),CustomerError::Repair());
    }
    void refusesChangedSourceAndAuthorizationRevision() {
        QTemporaryDir directory; QVERIFY(directory.isValid());
        const QString source = directory.filePath("source.pdf");
        { QPdfWriter writer(source); QPainter painter(&writer); painter.drawText(100, 100, "Original invoice"); }
        WorkAuthorization authorization;
        authorization.Grant({"purchase-sales-invoices"}, 60000);
        InvoiceProcessingPdfPanel panel; panel.SetAuthorization(&authorization);
        panel.SetWorkerPath(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_WORKER")));
        panel.SetFiles({source}); QTRY_VERIFY(!panel.IsBusy());
        { QPdfWriter writer(source); QPainter painter(&writer); painter.drawText(100, 100, "Replaced invoice 9876"); }
        const QString changed = directory.filePath("changed.pdf");
        panel.StartMerge(changed); QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(!QFileInfo::exists(changed));
        panel.SetFiles({source}); QTRY_VERIFY(!panel.IsBusy());
        const QString stale = directory.filePath("stale.pdf");
        panel.StartMerge(stale);
        authorization.Deny(); authorization.Grant({"purchase-sales-invoices"}, 60000);
        QTRY_VERIFY(!panel.IsBusy()); QVERIFY(!QFileInfo::exists(stale));
        const QString recovered = directory.filePath("recovered.pdf");
        panel.StartMerge(recovered); QTRY_VERIFY(!panel.IsBusy()); QVERIFY(QFileInfo::exists(recovered));
        const QString swapped = directory.filePath("swapped.pdf");
        WorkAuthorization replacement(false);
        panel.StartMerge(swapped); panel.SetAuthorization(&replacement);
        QTRY_VERIFY(!panel.IsBusy()); QVERIFY(!QFileInfo::exists(swapped));
    }
    void duplicateQueueReviewStaysInline() {
        QTemporaryDir directory; QVERIFY(directory.isValid());
        const QString file=directory.filePath("synthetic.pdf");
        { QPdfWriter writer(file); QPainter painter(&writer); painter.drawText(100,100,"TEST"); }
        WorkAuthorization auth(false);
        InvoiceProcessingPdfPanel panel;panel.SetAuthorization(&auth);
        panel.SetWorkerPath(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_WORKER")));
        panel.show();panel.SetFiles({file,file});QTRY_VERIFY(!panel.IsBusy());
        auto* status=panel.findChild<QLabel*>("invoicePdfStatus");
        QVERIFY(status->text().contains(QStringLiteral("重复 1 个")));
        QVERIFY(!panel.findChild<QDialog*>("inputFeedback"));
        panel.findChild<QTableWidget*>("invoiceBatchFilesTable")->selectRow(1);
        panel.findChild<QPushButton*>("invoiceBatchUp")->click();QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(status->text().contains(QStringLiteral("重复 1 个")));
        QVERIFY(!panel.findChild<QDialog*>("inputFeedback"));
        const QString bad=directory.filePath("broken.pdf");
        { QFile invalid(bad);QVERIFY(invalid.open(QIODevice::WriteOnly));invalid.write("broken"); }
        panel.SetFiles({file,bad,file});QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(panel.findChild<QDialog*>("inputFeedback"));
    }
    void queueRecoveryOrderingAndDuplicates() {
        QTemporaryDir directory; QVERIFY(directory.isValid());
        const QString first = directory.filePath("first.pdf"), second = directory.filePath("second.pdf"), bad = directory.filePath("broken.pdf");
        { QPdfWriter writer(first); QPainter painter(&writer); painter.drawText(100, 100, "FIRST"); }
        { QPdfWriter writer(second); QPainter painter(&writer); painter.drawText(100, 100, "SECOND"); }
        { QFile file(bad); QVERIFY(file.open(QIODevice::WriteOnly)); file.write("broken"); }
        WorkAuthorization authorization(false);
        InvoiceProcessingPdfPanel panel; panel.SetAuthorization(&authorization);
        panel.SetWorkerPath(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_WORKER")));
        auto* table = panel.findChild<QTableWidget*>("invoiceBatchFilesTable");
        panel.SetFiles({first, bad, second, first}); QTRY_VERIFY(!panel.IsBusy());
        const QString status=panel.findChild<QLabel*>("invoicePdfStatus")->text();
        QVERIFY(status.contains(QStringLiteral("无法使用 1 个"))&&status.contains(QStringLiteral("重复 1 个")));
        QCOMPARE(table->item(0, 3)->text(), QString("1")); QCOMPARE(table->item(2, 3)->text(), QString("1"));
        QVERIFY(table->item(3, 5)->text().contains(QStringLiteral("重复")));
        const QString validOnly = directory.filePath("valid-only.pdf"); panel.StartMerge(validOnly);
        QTRY_VERIFY(!panel.IsBusy()); QVERIFY(QFileInfo::exists(validOnly));
        QCOMPARE(table->rowCount(), 4); QVERIFY(table->item(1, 5)->text().contains(QStringLiteral("不参与")));
        table->selectRow(1); panel.findChild<QPushButton*>("invoiceBatchRemove")->click(); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->rowCount(), 3);
        table->selectRow(1); panel.findChild<QPushButton*>("invoiceBatchUp")->click(); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->item(0, 2)->text(), QString("second.pdf"));
        panel.findChild<QPushButton*>("invoiceBatchDown")->click(); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->item(0, 2)->text(), QString("first.pdf"));
        const QString allowed = directory.filePath("allowed.pdf");
        panel.StartMerge(allowed); QTRY_VERIFY(!panel.IsBusy()); QVERIFY(QFileInfo::exists(allowed));
        QStringList excessive; for (int i = 0; i < 101; ++i) excessive.append(first);
        panel.SetFiles(excessive); QCOMPARE(table->rowCount(), 3); QVERIFY(!panel.IsBusy());
        panel.SetFiles({first, second}); table->selectRow(0); panel.findChild<QPushButton*>("invoiceBatchRemove")->click();
        QTRY_VERIFY(!panel.IsBusy()); QCOMPARE(table->rowCount(), 1); QCOMPARE(table->item(0, 2)->text(), QString("second.pdf"));
    }
    void participationSurvivesReorderAppendAndCancelsOldJob() {
        QTemporaryDir directory; QVERIFY(directory.isValid());
        const QString a = directory.filePath("a.pdf"), b = directory.filePath("b.pdf");
        { QPdfWriter writer(a); QPainter painter(&writer); painter.drawText(100,100,"A"); }
        { QPdfWriter writer(b); QPainter painter(&writer); painter.drawText(100,100,"B"); }
        WorkAuthorization authorization(false); InvoiceProcessingPdfPanel panel; panel.SetAuthorization(&authorization);
        panel.SetWorkerPath(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_WORKER")));
        auto* table = panel.findChild<QTableWidget*>("invoiceBatchFilesTable");
        panel.SetFiles({a,a}); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->item(0,0)->checkState(), Qt::Checked); QCOMPARE(table->item(1,0)->checkState(), Qt::Checked);
        table->item(0,0)->setCheckState(Qt::Unchecked);
        table->selectRow(0); panel.findChild<QPushButton*>("invoiceBatchDown")->click(); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->item(0,0)->checkState(), Qt::Checked); QCOMPARE(table->item(1,0)->checkState(), Qt::Unchecked);
        panel.SetFiles({a,a,b}); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->item(1,0)->checkState(), Qt::Unchecked); QCOMPARE(table->item(2,0)->checkState(), Qt::Checked);
        const QString stale = directory.filePath("stale-selection.pdf"); panel.StartMerge(stale);
        table->item(2,0)->setCheckState(Qt::Unchecked); QTRY_VERIFY(!panel.IsBusy()); QVERIFY(!QFileInfo::exists(stale));
        table->item(0,0)->setCheckState(Qt::Unchecked);
        const QString empty = directory.filePath("empty-selection.pdf"); panel.StartMerge(empty);
        QVERIFY(!panel.IsBusy()); QVERIFY(!QFileInfo::exists(empty));
        QVERIFY(panel.findChild<QLabel*>("invoicePdfStatus")->text().contains(QStringLiteral("勾选 0")));
    }
    void failureIdentifiesOriginalQueueRow() {
        QTemporaryDir directory; QVERIFY(directory.isValid());
        const QString good=directory.filePath("good.pdf"), bad=directory.filePath("bad.pdf"), stamp=directory.filePath("stamp.pdf");
        { QPdfWriter writer(good); QPainter painter(&writer); painter.drawText(100,100,"GOOD"); }
        { QFile file(bad); QVERIFY(file.open(QIODevice::WriteOnly)); file.write("broken"); }
        { QFile file(stamp); QVERIFY(file.open(QIODevice::WriteOnly)); file.write(
            "%PDF-1.4\n1 0 obj << /Type /Catalog /Pages 2 0 R >> endobj\n"
            "2 0 obj << /Type /Pages /Kids [3 0 R] /Count 1 >> endobj\n"
            "3 0 obj << /Type /Page /Parent 2 0 R /MediaBox [0 0 595 842] /Annots [4 0 R] >> endobj\n"
            "4 0 obj << /Type /Annot /Subtype /Stamp /Rect [50 50 150 150] /F 4 /AP << /N 5 0 R >> >> endobj\n"
            "5 0 obj << /Type /XObject /Subtype /Form /BBox [0 0 100 100] /Length 27 >> stream\n1 0 0 rg 0 0 100 100 re f\nendstream\nendobj\n"
            "trailer << /Root 1 0 R >>\n%%EOF"); }
        WorkAuthorization authorization(false); InvoiceProcessingPdfPanel panel; panel.SetAuthorization(&authorization);
        panel.SetWorkerPath(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_WORKER")));
        auto* table=panel.findChild<QTableWidget*>("invoiceBatchFilesTable");
        auto* status=panel.findChild<QLabel*>("invoicePdfStatus");
        panel.findChildren<QRadioButton*>().at(1)->click();
        panel.SetFiles({bad,good,stamp,stamp}); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->item(2,3)->text(),QString("1"));
        panel.StartMerge(directory.filePath("first.pdf")); QTRY_VERIFY(!panel.IsBusy());
        QVERIFY2(status->text().contains(QStringLiteral("第 3 项第 1 页")),qPrintable(status->text()));
        table->item(1,0)->setCheckState(Qt::Unchecked); table->item(2,0)->setCheckState(Qt::Unchecked);
        panel.StartMerge(directory.filePath("second.pdf")); QTRY_VERIFY(!panel.IsBusy());
        QVERIFY2(status->text().contains(QStringLiteral("第 4 项第 1 页")),qPrintable(status->text()));
        table->selectRow(3); panel.findChild<QPushButton*>("invoiceBatchUp")->click(); QTRY_VERIFY(!panel.IsBusy());
        panel.StartMerge(directory.filePath("third.pdf")); QTRY_VERIFY(!panel.IsBusy());
        QVERIFY2(status->text().contains(QStringLiteral("第 3 项第 1 页")),qPrintable(status->text()));
        QVERIFY(!status->text().contains("stamp.pdf"));
        for(const char* name:{"first.pdf","second.pdf","third.pdf"}) QVERIFY(!QFileInfo::exists(directory.filePath(name)));
    }
    void cancellationAndRevocationDuringCrop() {
        QTemporaryDir directory; QVERIFY(directory.isValid());
        const QString source=directory.filePath("many-pages.pdf");
        { QPdfWriter writer(source); QPainter painter(&writer);
          for(int i=0;i<200;++i) { if(i) QVERIFY(writer.newPage()); painter.drawText(100,100,QString("Synthetic invoice %1").arg(i)); } }
        WorkAuthorization authorization; authorization.Grant({"purchase-sales-invoices"},60000);
        InvoiceProcessingPdfPanel panel;panel.SetAuthorization(&authorization);
        panel.SetWorkerPath(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_WORKER")));
        panel.SetFiles({source});QTRY_VERIFY(!panel.IsBusy());
        panel.findChild<QCheckBox*>("invoiceBatchSmartCrop")->setChecked(true);
        const QString cancelled=directory.filePath("cancelled-crop.pdf");
        panel.StartMerge(cancelled);QTest::qWait(80);QVERIFY(panel.IsBusy());panel.Cancel("cancelled");
        QVERIFY(!panel.IsBusy());QVERIFY(!QFileInfo::exists(cancelled));
        const QString revoked=directory.filePath("revoked-crop.pdf");
        panel.StartMerge(revoked);QTest::qWait(80);QVERIFY(panel.IsBusy());authorization.Deny();
        QTRY_VERIFY(!panel.IsBusy());QVERIFY(!QFileInfo::exists(revoked));
    }
};
int main(int argc,char** argv) { QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);QApplication app(argc,argv);PdfPanelTest test;return QTest::qExec(&test,argc,argv); }
#include "invoice-processing-pdf-panel-test.moc"
