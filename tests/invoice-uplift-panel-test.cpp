#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "invoiceupliftpanel.h"
#include "startupappearance.h"
#include <QtTest>
#include <QComboBox>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLineEdit>
#include <QRadioButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QTextBrowser>
#include <QTextDocument>
#include <QTemporaryDir>
#include <QTimer>

namespace {
SmartTaxRequest Request()
{
    SmartTaxRequest request;request.scenarioId=QStringLiteral("invoice-uplift");
    for(const SmartTaxScenario& scenario:SmartTaxEngine::Scenarios())
        if(scenario.id==request.scenarioId)
            for(const SmartTaxField& field:scenario.fields)
                request.values.insert(field.id,field.defaultValue);
    return request;
}

void Fill(SmartTaxWorkspace* workspace,const SmartTaxRequest& request)
{
    // Set the taxpayer first: it changes the available invoice choices.
    const auto choice=[workspace,&request](const char* field) {
        auto combo=workspace->findChild<QComboBox*>(QStringLiteral("smartTaxInput_")+field);
        if(combo)combo->setCurrentIndex(combo->findData(request.values.value(field)));
    };
    choice("general");choice("incomeRate");choice("region");choice("invoiceType");
    for(const char* field:{"gross","burden","supplierUplift"}) {
        auto edit=workspace->findChild<QLineEdit*>(QStringLiteral("smartTaxInput_")+field);
        if(edit)edit->setText(QString::number(request.values.value(field),'f',2));
    }
}

QString Text(const QString& html)
{
    QTextDocument document;document.setHtml(html);
    return document.toPlainText().simplified();
}

QString OriginalText(QString detail)
{
    detail.remove(QStringLiteral("<h3>原版计算过程与说明</h3>"));
    return Text(detail);
}
}

class InvoiceUpliftPanelTest : public QObject {
    Q_OBJECT
private slots:
    void completeOriginalOracle();
    void originalBoundaryContract();
    void previewPaletteContract();
    void referenceSelectionAndCancel();
    void vatReferenceLifecycle();
    void pageContractAndLifecycle();
    void fullOutputMatrix_data();
    void fullOutputMatrix();
    void staleReplyAndReturn();
    void staleMarginSelection();
    void capture();
};

void InvoiceUpliftPanelTest::completeOriginalOracle()
{
    QFile file(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json"));
    QVERIFY(file.open(QIODevice::ReadOnly));
    const auto samples=QJsonDocument::fromJson(file.readAll()).array();
    int compared=0;
    for(const auto& value:samples) {
        const auto sample=value.toObject();
        if(sample.value("scenario").toString()!=QStringLiteral("invoice-uplift"))continue;
        auto request=Request();const auto input=sample.value("input").toObject();
        for(auto it=input.begin();it!=input.end();++it)request.values[it.key()]=it.value().toDouble();
        const auto result=SmartTaxEngine::Calculate(request);
        QVERIFY2(result.ok,qPrintable(result.error));
        const QString narrative=result.detailHtml.mid(result.detailHtml.indexOf(QStringLiteral("<h3>原版计算过程与说明</h3>")));
        const int start=narrative.indexOf("'>")+2;
        const QString original=narrative.mid(start,narrative.size()-start-6);
        const QString hash=QString::fromLatin1(QCryptographicHash::hash(original.toUtf8(),QCryptographicHash::Sha256).toHex());
        QCOMPARE(hash,sample.value("sha256").toString());
        QCOMPARE(Text(InvoiceUpliftUi::FullPreview(result.detailHtml)),OriginalText(result.detailHtml));
        auto wan=request;wan.unit=SmartTaxRequest::TenThousandYuan;wan.values["gross"]/=10000.0;
        const auto equivalent=SmartTaxEngine::Calculate(wan);
        QVERIFY(equivalent.ok);QCOMPARE(equivalent.detailHtml,result.detailHtml);
        ++compared;
    }
    QCOMPARE(compared,144);
}

void InvoiceUpliftPanelTest::originalBoundaryContract()
{
    for(int general:{0,1}) {
        auto request=Request();request.values["general"]=general;
        for(double gross:{0.01,302999.99,303000.0,303000.01,1000000000.0}) {
            request.values["gross"]=gross;request.values["burden"]=general?3:15;
            for(double uplift:{0.0,0.01,99.99}) {
                request.values["supplierUplift"]=uplift;
                QVERIFY(SmartTaxEngine::Calculate(request).ok);
            }
        }
        request.values["supplierUplift"]=0;request.values["gross"]=100000;
        request.values["burden"]=99.99;QVERIFY(SmartTaxEngine::Calculate(request).ok);
        for(const auto& item:QList<QPair<QString,double>>{
                {"gross",0},{"gross",-1},{"gross",1000000000.01},
                {"burden",0},{"burden",-0.01},{"burden",100},{"burden",100.01},
                {"supplierUplift",-0.01},{"supplierUplift",100},{"supplierUplift",100.01}}) {
            auto invalid=request;invalid.values[item.first]=item.second;
            const auto result=SmartTaxEngine::Calculate(invalid);
            QVERIFY2(!result.ok,qPrintable(item.first+"="+QString::number(item.second)));
            QVERIFY(!result.error.isEmpty());
        }
        if(general) {
            request.values["invoiceType"]=3;
            QVERIFY(!SmartTaxEngine::Calculate(request).ok);
        }
    }
}

void InvoiceUpliftPanelTest::referenceSelectionAndCancel()
{
    InvoiceUpliftUi::MarginDialog empty(QStringLiteral("15"));empty.show();
    auto confirm=empty.findChild<QPushButton*>("invoiceUpliftMarginConfirm");
    QVERIFY(confirm);QVERIFY(!confirm->isEnabled());
    QCOMPARE(empty.findChildren<QPushButton*>(QRegularExpression("invoiceUpliftMargin_[0-9]+" )).size(),22);
    auto first=empty.findChild<QPushButton*>("invoiceUpliftMargin_0");
    auto last=empty.findChild<QPushButton*>("invoiceUpliftMargin_21");
    QVERIFY(first && last);QTest::mouseClick(first,Qt::LeftButton);
    QCOMPARE(empty.SelectedPercent(),QStringLiteral("31.08"));QVERIFY(confirm->isEnabled());
    QTest::mouseClick(last,Qt::LeftButton);
    QCOMPARE(empty.SelectedPercent(),QStringLiteral("17.81"));QVERIFY(!first->isChecked());
    QTest::mouseClick(empty.findChild<QPushButton*>("invoiceUpliftMarginCancel"),Qt::LeftButton);
    QCOMPARE(empty.result(),int(QDialog::Rejected));
    InvoiceUpliftUi::MarginDialog reopened(QStringLiteral("31.08"));reopened.show();
    QVERIFY(reopened.findChild<QPushButton*>("invoiceUpliftMargin_0")->isChecked());
    QTest::mouseClick(reopened.findChild<QPushButton*>("invoiceUpliftMarginConfirm"),Qt::LeftButton);
    QCOMPARE(reopened.result(),int(QDialog::Accepted));
}

void InvoiceUpliftPanelTest::vatReferenceLifecycle()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("invoice-uplift"));
    auto request=Request();request.values["general"]=1;request.values["burden"]=5;Fill(workspace,request);
    QTest::qWait(50);
    auto input=workspace->findChild<QLineEdit*>("smartTaxInput_burden");QVERIFY(input);
    const auto choose=[workspace](bool accept,int expected) {
        auto trigger=workspace->findChild<QToolButton*>("invoiceUpliftVatEdit");QVERIFY2(trigger && trigger->isVisible(),qPrintable(QString("trigger=%1 hidden=%2 parentHidden=%3 count=%4").arg(trigger!=nullptr).arg(trigger?trigger->isHidden():false).arg(trigger?trigger->parentWidget()->isHidden():false).arg(workspace->findChildren<QToolButton*>("invoiceUpliftVatEdit").size())));
        QTimer::singleShot(20,[accept,expected](){
            auto dialog=QApplication::activeModalWidget();QVERIFY(dialog);
            QTimer::singleShot(3000,dialog,&QWidget::close);
            auto group=dialog->findChild<QButtonGroup*>("taxBurdenIndustryOptions");QVERIFY(group);
            QCOMPARE(group->buttons().size(),20);QCOMPARE(group->checkedId(),expected);
            QTest::mouseClick(group->button(7),Qt::LeftButton);
            auto actions=dialog->findChild<QDialogButtonBox*>();QVERIFY(actions);
            QTest::mouseClick(actions->button(accept?QDialogButtonBox::Ok:QDialogButtonBox::Cancel),Qt::LeftButton);
        });
        QTest::mouseClick(trigger,Qt::LeftButton);
    };
    choose(false,-1);QCOMPARE(input->text(),QStringLiteral("5.00"));
    QCOMPARE(input->property("invoiceVatIndustry").toInt(),-1);
    choose(true,-1);QCOMPARE(input->text(),QStringLiteral("8.5"));
    QCOMPARE(input->property("invoiceVatIndustry").toInt(),7);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    QTest::mouseClick(calculate,Qt::LeftButton);QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    const auto saved=workspace->ResultHtml();QVERIFY(!saved.isEmpty());
    choose(false,7);QCOMPARE(workspace->ResultHtml(),saved);
    QVERIFY(workspace->OpenScenario("annual-planning"));
    QVERIFY(workspace->OpenScenario("invoice-uplift"));
    input=workspace->findChild<QLineEdit*>("smartTaxInput_burden");
    QCOMPARE(input->text(),QStringLiteral("8.5"));QTest::qWait(50);choose(false,7);
    input->setText(QStringLiteral("4.5"));choose(false,-1);
    choose(true,-1);QVERIFY(workspace->ResultHtml().isEmpty());
    QTimer::singleShot(20,[workspace](){
        auto dialog=QApplication::activeModalWidget();QVERIFY(dialog);
        QTimer::singleShot(3000,dialog,&QWidget::close);
        auto group=dialog->findChild<QButtonGroup*>("taxBurdenIndustryOptions");QVERIFY(group);
        QTest::mouseClick(group->button(0),Qt::LeftButton);
        auto type=workspace->findChild<QComboBox*>("smartTaxInput_general");type->setCurrentIndex(type->findData(0));
        QTest::mouseClick(dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok),Qt::LeftButton);
    });
    QTest::mouseClick(workspace->findChild<QToolButton*>("invoiceUpliftVatEdit"),Qt::LeftButton);
    QCOMPARE(input->text(),QStringLiteral("8.5"));
    QVERIFY(workspace->findChild<QToolButton*>("invoiceUpliftVatEdit")->isHidden());
    QVERIFY(workspace->findChild<QToolButton*>("invoiceUpliftMarginEdit")->isVisible());
}

void InvoiceUpliftPanelTest::previewPaletteContract()
{
    const QString blueSample=QStringLiteral(
        "<h3>原版计算过程与说明</h3><div style='background-color:#103D6B;"
        "border:1px solid #1768B3;color:#F7FBFF;padding:18px;line-height:150%'>"
        "<p><span style='color:#FFFFFF'>原文金额</span>"
        "<span style='color:#8DE5F4'>蓝色说明</span></p></div>");
    const auto preview=InvoiceUpliftUi::FullPreview(blueSample);
    QVERIFY(preview.contains(QStringLiteral("background-color:#FFFFFF"),Qt::CaseInsensitive));
    QVERIFY(preview.contains(QStringLiteral("color:#163A5F"),Qt::CaseInsensitive));
    QVERIFY(preview.contains(QStringLiteral("color:#164B82"),Qt::CaseInsensitive));
    QVERIFY(preview.contains(QStringLiteral("color:#1768B3"),Qt::CaseInsensitive));
    QVERIFY(!preview.contains(QStringLiteral("background-color:#103D6B"),Qt::CaseInsensitive));
    QVERIFY(!preview.contains(QStringLiteral("background:#103D6B"),Qt::CaseInsensitive));
    QVERIFY(preview.contains(QStringLiteral("border:1px solid #1768B3"),Qt::CaseInsensitive));
    QCOMPARE(Text(preview),QStringLiteral("原文金额蓝色说明"));
    const auto shorthand=InvoiceUpliftUi::FullPreview(
        QStringLiteral("<div style='background:#103D6B;color:#103D6B'>保持原文</div>"));
    QVERIFY(shorthand.contains(QStringLiteral("background-color:#FFFFFF"),Qt::CaseInsensitive));
    QVERIFY(shorthand.contains(QStringLiteral("color:#164B82"),Qt::CaseInsensitive));
}

void InvoiceUpliftPanelTest::pageContractAndLifecycle()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("invoice-uplift"));QTest::qWait(50);
    QCOMPARE(workspace->findChild<QLabel*>("pageDescription")->text(),QStringLiteral("开票加点测算"));
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);
    QVERIFY(unit->isHidden());QCOMPARE(unit->currentIndex(),0);
    QVERIFY(workspace->findChild<QPushButton*>("smartTaxBack")->isHidden());
    QVERIFY(workspace->findChild<QPushButton*>("smartTaxOpenReport")->isHidden());
    for(auto button:workspace->findChildren<QToolButton*>())
        if(button->isVisible())QVERIFY(button->text()!=QStringLiteral("?"));
    auto request=Request();request.values["general"]=0;request.values["burden"]=15;
    request.values["gross"]=100000;request.values["supplierUplift"]=5;Fill(workspace,request);
    auto edit=workspace->findChild<QLineEdit*>("smartTaxInput_burden");QVERIFY(edit);
    auto margin=workspace->findChild<QToolButton*>("invoiceUpliftMarginEdit");QVERIFY(margin && margin->isVisible());
    const auto choose=[margin](int index,bool accept) {
        QTimer::singleShot(20,[index,accept](){
            auto dialog=QApplication::activeModalWidget();QVERIFY(dialog);
            QTimer::singleShot(3000,dialog,&QWidget::close);
            auto button=dialog->findChild<QPushButton*>(QStringLiteral("invoiceUpliftMargin_%1").arg(index));QVERIFY(button);
            QTest::mouseClick(button,Qt::LeftButton);
            auto action=dialog->findChild<QPushButton*>(accept?"invoiceUpliftMarginConfirm":"invoiceUpliftMarginCancel");
            QVERIFY(action);QTest::mouseClick(action,Qt::LeftButton);
        });
        QTest::mouseClick(margin,Qt::LeftButton);
    };
    choose(0,false);QCOMPARE(edit->text(),QStringLiteral("15.00"));
    choose(0,true);QCOMPARE(edit->text(),QStringLiteral("31.08"));
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    QTest::mouseClick(calculate,Qt::LeftButton);QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    const auto savedHtml=workspace->ResultHtml();
    auto resultBrowser=workspace->findChild<QTextBrowser*>(QStringLiteral("smartTaxResult"));
    QVERIFY(resultBrowser);
    QVERIFY(resultBrowser->styleSheet().contains(QStringLiteral("background:#FFFFFF"),Qt::CaseInsensitive));
    unit->setCurrentIndex(1);QCOMPARE(unit->currentIndex(),0);QCOMPARE(workspace->ResultHtml(),savedHtml);
    choose(1,false);QCOMPARE(workspace->ResultHtml(),savedHtml);
    choose(1,true);QCOMPARE(edit->text(),QStringLiteral("20.42"));QVERIFY(workspace->ResultHtml().isEmpty());
    auto type=workspace->findChild<QComboBox*>("smartTaxInput_general");QVERIFY(type);
    type->setCurrentIndex(type->findData(1));QVERIFY(margin->isHidden());
    type->setCurrentIndex(type->findData(0));QVERIFY(margin->isVisible());
    auto gross=workspace->findChild<QLineEdit*>("smartTaxInput_gross");QVERIFY(gross);
    for(const QString& invalid:{QString(),QStringLiteral("-1"),QStringLiteral("not-a-number")}) {
        gross->setText(invalid);QTest::mouseClick(calculate,Qt::LeftButton);
        QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(workspace->ResultHtml().isEmpty());
        auto error=workspace->findChild<QWidget*>("smartTaxField_gross")->findChild<QLabel*>("smartTaxInlineError");
        QVERIFY(error && error->isVisible());
    }
}

void InvoiceUpliftPanelTest::fullOutputMatrix_data()
{
    QTest::addColumn<QSize>("viewport");
    QTest::newRow("minimum")<<QSize(1248,828);
    QTest::newRow("wide")<<QSize(1360,860);
}

void InvoiceUpliftPanelTest::fullOutputMatrix()
{
    QFETCH(QSize,viewport);
    MainWindow window;window.resize(viewport);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("invoice-uplift"));QTest::qWait(50);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");
    auto browser=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(calculate && browser);
    QFile file(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
    int compared=0;
    for(const auto& value:QJsonDocument::fromJson(file.readAll()).array()) {
        const auto sample=value.toObject();
        if(sample.value("scenario").toString()!=QStringLiteral("invoice-uplift"))continue;
        auto request=Request();const auto input=sample.value("input").toObject();
        for(auto it=input.begin();it!=input.end();++it)request.values[it.key()]=it.value().toDouble();
        Fill(workspace,request);QTest::mouseClick(calculate,Qt::LeftButton);
        QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        const auto expected=SmartTaxEngine::Calculate(request);QVERIFY(expected.ok);
        QVERIFY(workspace->ResultHtml().contains(expected.detailHtml));
        QTRY_COMPARE(browser->toPlainText().simplified(),OriginalText(expected.detailHtml));
        const QString previewHtml=browser->toHtml();
        QVERIFY(browser->styleSheet().contains(QStringLiteral("background:#FFFFFF"),Qt::CaseInsensitive));
        QVERIFY(previewHtml.contains(QStringLiteral("background-color:#FFFFFF"),Qt::CaseInsensitive));
        QVERIFY(previewHtml.contains(QStringLiteral("color:#163A5F"),Qt::CaseInsensitive));
        QVERIFY(!previewHtml.contains(QStringLiteral("background-color:#103D6B"),Qt::CaseInsensitive));
        QTRY_COMPARE(browser->verticalScrollBar()->maximum(),0);
        QCOMPARE(browser->horizontalScrollBar()->maximum(),0);
        QVERIFY2(browser->document()->size().height()<=browser->viewport()->height()+1,
            qPrintable(QStringLiteral("case %1 document=%2 viewport=%3").arg(compared)
                .arg(browser->document()->size().height()).arg(browser->viewport()->height())));
        for(auto scroll:workspace->findChildren<QScrollArea*>())
            if(scroll->isVisible()) {
                QCOMPARE(scroll->verticalScrollBar()->maximum(),0);
                QCOMPARE(scroll->horizontalScrollBar()->maximum(),0);
            }
        for(int index=0;index<5;++index) {
            auto link=workspace->findChild<QPushButton*>(QStringLiteral("invoiceUpliftFooter_%1").arg(index));
            QVERIFY(link && link->isVisible());
            QVERIFY(link->fontMetrics().width(link->text())<=link->contentsRect().width());
            QVERIFY(window.rect().contains(QRect(link->mapTo(&window,QPoint()),link->size())));
        }
        ++compared;
    }
    QCOMPARE(compared,144);
    QString error;QTemporaryDir directory;QVERIFY(directory.isValid());
    const auto path=directory.filePath("invoice-uplift.html");
    QVERIFY2(workspace->SaveResult(path,&error),qPrintable(error));
    QFile saved(path);QVERIFY(saved.open(QIODevice::ReadOnly));
    QCOMPARE(QString::fromUtf8(saved.readAll()),workspace->ResultHtml());
}

void InvoiceUpliftPanelTest::staleReplyAndReturn()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("invoice-uplift"));
    auto request=Request();request.values["gross"]=123456;Fill(workspace,request);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");
    auto gross=workspace->findChild<QLineEdit*>("smartTaxInput_gross");
    QTest::mouseClick(calculate,Qt::LeftButton);gross->setText("234567.00");
    QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->OpenScenario("annual-planning"));QTest::qWait(20);
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");unit->setCurrentIndex(1);
    QVERIFY(workspace->OpenScenario("invoice-uplift"));QTest::qWait(20);
    QCOMPARE(unit->currentIndex(),0);
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_gross")->text(),QStringLiteral("234567.00"));
    QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->OpenScenario("annual-planning"));QCOMPARE(unit->currentIndex(),1);
}

void InvoiceUpliftPanelTest::staleMarginSelection()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("invoice-uplift"));
    auto request=Request();request.values["general"]=0;request.values["burden"]=15;Fill(workspace,request);
    auto margin=workspace->findChild<QToolButton*>("invoiceUpliftMarginEdit");QVERIFY(margin);
    QTimer::singleShot(20,[workspace](){
        auto dialog=QApplication::activeModalWidget();QVERIFY(dialog);
        QTimer::singleShot(3000,dialog,&QWidget::close);
        QTest::mouseClick(dialog->findChild<QPushButton*>("invoiceUpliftMargin_0"),Qt::LeftButton);
        auto type=workspace->findChild<QComboBox*>("smartTaxInput_general");
        type->setCurrentIndex(type->findData(1));
        QTest::mouseClick(dialog->findChild<QPushButton*>("invoiceUpliftMarginConfirm"),Qt::LeftButton);
    });
    QTest::mouseClick(margin,Qt::LeftButton);
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_burden")->text(),QStringLiteral("15.00"));
    auto type=workspace->findChild<QComboBox*>("smartTaxInput_general");type->setCurrentIndex(type->findData(0));
    QTimer::singleShot(20,[workspace](){
        auto dialog=QApplication::activeModalWidget();QVERIFY(dialog);
        QTimer::singleShot(3000,dialog,&QWidget::close);
        QTest::mouseClick(dialog->findChild<QPushButton*>("invoiceUpliftMargin_0"),Qt::LeftButton);
        QVERIFY(workspace->OpenScenario("annual-planning"));
        QTest::mouseClick(dialog->findChild<QPushButton*>("invoiceUpliftMarginConfirm"),Qt::LeftButton);
    });
    QTest::mouseClick(margin,Qt::LeftButton);
    QVERIFY(workspace->OpenScenario("invoice-uplift"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_burden")->text(),QStringLiteral("15.00"));
    WorkAuthorization authorization;authorization.Grant({QStringLiteral("smart-tax")},30000);
    workspace->SetAuthorization(&authorization);
    margin=workspace->findChild<QToolButton*>("invoiceUpliftMarginEdit");QVERIFY(margin);
    QTimer::singleShot(20,[&authorization](){
        auto dialog=QApplication::activeModalWidget();QVERIFY(dialog);
        QTimer::singleShot(3000,dialog,&QWidget::close);
        QTest::mouseClick(dialog->findChild<QPushButton*>("invoiceUpliftMargin_0"),Qt::LeftButton);
        authorization.Deny();
        QTest::mouseClick(dialog->findChild<QPushButton*>("invoiceUpliftMarginConfirm"),Qt::LeftButton);
    });
    QTest::mouseClick(margin,Qt::LeftButton);
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_burden")->text(),QStringLiteral("15.00"));
    QTest::mouseClick(margin,Qt::LeftButton);QVERIFY(!QApplication::activeModalWidget());
    workspace->SetAuthorization(nullptr);
}

void InvoiceUpliftPanelTest::capture()
{
    const QString target=QString::fromLocal8Bit(qgetenv("SYY_INVOICE_UPLIFT_CAPTURE"));
    if(target.isEmpty())QSKIP("Capture only in the agreed batched visual round.");
    QVERIFY(QDir().mkpath(target));
    for(const QSize viewport:{QSize(1248,828),QSize(1360,860)}) {
        MainWindow window;window.resize(viewport);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("invoice-uplift"));QTest::qWait(80);
        const QString suffix=QStringLiteral("-%1x%2.png").arg(viewport.width()).arg(viewport.height());
        QVERIFY(window.grab().save(target+"/empty"+suffix));
        auto request=Request();request.values["general"]=0;request.values["incomeRate"]=15;
        request.values["gross"]=100000;request.values["burden"]=31.08;request.values["supplierUplift"]=5;
        Fill(workspace,request);auto calculate=workspace->findChild<QPushButton*>("primaryButton");
        QTest::mouseClick(calculate,Qt::LeftButton);QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QTest::qWait(80);QVERIFY(window.grab().save(target+"/result-small"+suffix));
        request.values["general"]=1;request.values["burden"]=3;Fill(workspace,request);
        QTest::mouseClick(calculate,Qt::LeftButton);QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QTest::qWait(80);QVERIFY(window.grab().save(target+"/result-general"+suffix));
    }
    InvoiceUpliftUi::MarginDialog dialog(QStringLiteral("31.08"));dialog.show();QTest::qWait(60);
    QVERIFY(dialog.grab().save(target+"/margin-dialog.png"));
    TaxBurdenUi::IndustryDialog vat(7);vat.show();QTest::qWait(60);
    QVERIFY(vat.grab().save(target+"/vat-dialog.png"));
}

int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc,argv);
    app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    app.setWindowIcon(StartupAppearance::WindowIcon());
    QFile style(QStringLiteral(":/styles/styles.qss"));
    if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    InvoiceUpliftPanelTest test;return QTest::qExec(&test,argc,argv);
}
#include "invoice-uplift-panel-test.moc"
