#include <QtTest>
#include <QApplication>
#include <QComboBox>
#include <QDesktopServices>
#include <QFile>
#include <QLineEdit>
#include <QMessageBox>
#include <QTimer>
#include <QPushButton>
#include <QScrollArea>
#include <QTextBrowser>
#include <QTemporaryDir>
#include <QToolButton>
#include <QStyleOptionComboBox>
#include "companyclosureui.h"
#include "mainwindow.h"
#include "smarttaxworkspace.h"

static bool FillValidClosure(SmartTaxWorkspace* workspace)
{
    const QMap<QString,QString> amounts={
        {"cash","100000"},{"receivables","0"},{"inventory","0"},{"fixedAssets","0"},
        {"intangibles","0"},{"otherReceivables","0"},{"shortLoans","10000"},{"longLoans","0"},
        {"payables","0"},{"payroll","0"},{"taxPayable","0"},{"otherPayables","0"},
        {"capital","50000"},{"capitalReserve","0"},{"surplusReserve","0"},{"retainedProfit","0"},
        {"totalAssets","100000"},{"totalLiabilities","10000"}};
    for(auto it=amounts.constBegin();it!=amounts.constEnd();++it) {
        QLineEdit* field=workspace->findChild<QLineEdit*>("smartTaxInput_"+it.key());
        if(!field)return false;
        if(workspace->findChildren<QLineEdit*>("smartTaxInput_"+it.key()).size()!=1)return false;
        field->setText(it.value());
    }
    return true;
}

class CompanyClosureUiTest : public QObject
{
    Q_OBJECT
    QList<QUrl> opened;
public slots:
    void Capture(const QUrl& url) {opened<<url;}
private slots:
    void init() {opened.clear();QDesktopServices::setUrlHandler("file",this,"Capture");}
    void cleanup() {QDesktopServices::unsetUrlHandler("file");}
    void initTestCase()
    {
        qApp->setStyle("Fusion");
        qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");
        QVERIFY(style.open(QIODevice::ReadOnly));
        qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
    }

    void pageScopeAndThreeBalanceGroups()
    {
        MainWindow window;
        auto workspace=window.findChild<SmartTaxWorkspace*>();
        QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("company-closure"));

        auto back=workspace->findChild<QPushButton*>("smartTaxBack");
        auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");
        auto openReport=workspace->findChild<QPushButton*>("smartTaxOpenReport");
        auto saveHtml=workspace->findChild<QPushButton*>("smartTaxExport");
        QVERIFY(back);QVERIFY(unit);QVERIFY(openReport);QVERIFY(saveHtml);
        QVERIFY(back->isHidden());
        QVERIFY(unit->isHidden());
        QVERIFY(openReport->isHidden());
        QVERIFY(saveHtml->isHidden()==false);
        QCOMPARE(unit->currentIndex(),0);
        for(QToolButton* help:workspace->findChildren<QToolButton*>())
            QVERIFY(!help->objectName().startsWith(QStringLiteral("smartTaxFieldHelp_")));

        const QMap<QString,int> expectedGroup={
            {"taxpayer",0},{"enterprise",0},{"region",0},
            {"cash",1},{"receivables",1},{"inventory",1},{"fixedAssets",1},{"intangibles",1},{"otherReceivables",1},
            {"shortLoans",2},{"longLoans",2},{"payables",2},{"payroll",2},{"taxPayable",2},{"otherPayables",2},
            {"capital",3},{"capitalReserve",3},{"surplusReserve",3},{"retainedProfit",3},
            {"totalAssets",1},{"totalLiabilities",2}};
        for(auto it=expectedGroup.constBegin();it!=expectedGroup.constEnd();++it) {
            QWidget* cell=workspace->findChild<QWidget*>("smartTaxField_"+it.key());
            QVERIFY2(cell,qPrintable(it.key()));
            QWidget* parent=cell->parentWidget();
            while(parent && !parent->objectName().startsWith("companyClosureSection_"))parent=parent->parentWidget();
            QVERIFY2(parent,qPrintable(it.key()+QStringLiteral(" has no closure section")));
            QCOMPARE(parent->objectName(),QStringLiteral("companyClosureSection_")+QString::number(it.value()));
            QVERIFY(cell->parentWidget()->layout()->indexOf(cell)>=0);
        }
        QCOMPARE(expectedGroup.size(),21);
        QWidget* cashCell=workspace->findChild<QWidget*>("smartTaxField_cash");
        QVERIFY(cashCell);
        const auto labels=cashCell->findChildren<QLabel*>("smartTaxFieldLabel");
        QCOMPARE(labels.size(),1);
        QVERIFY(!labels.first()->text().contains(QStringLiteral("（元）")));
        QCOMPARE(cashCell->findChild<QLabel*>("companyClosureYuan")->text(),QStringLiteral("元"));
    }

    void closureFormFitsBothApprovedWindowSizes()
    {
        MainWindow window;
        window.resize(1248,828);
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("company-closure"));
        window.show();QTest::qWait(60);
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
            window.resize(size);QCoreApplication::processEvents();
            QCOMPARE(window.size(),size);
            auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(form);
            QTRY_COMPARE(form->verticalScrollBar()->maximum(),0);
            QTRY_COMPARE(form->horizontalScrollBar()->maximum(),0);
            const QRect viewport(form->viewport()->mapToGlobal(QPoint()),form->viewport()->size());
            QWidget* assets=workspace->findChild<QWidget*>("companyClosureSection_1");
            QWidget* debts=workspace->findChild<QWidget*>("companyClosureSection_2");
            QWidget* equity=workspace->findChild<QWidget*>("companyClosureSection_3");
            QVERIFY(assets);QVERIFY(debts);QVERIFY(equity);
            QVERIFY(assets->geometry().bottom()<debts->geometry().top());
            QVERIFY(debts->geometry().bottom()<equity->geometry().top());
            QCOMPARE(assets->width(),debts->width());QCOMPARE(debts->width(),equity->width());
            auto cell=[workspace](const char* id){return workspace->findChild<QWidget*>(QString("smartTaxField_")+id);};
            QCOMPARE(cell("cash")->y(),cell("receivables")->y());
            QCOMPARE(cell("cash")->y(),cell("inventory")->y());
            QVERIFY(cell("cash")->x()<cell("receivables")->x());
            QVERIFY(cell("receivables")->x()<cell("inventory")->x());
            QVERIFY(cell("totalAssets")->y()>cell("fixedAssets")->y());
            QVERIFY(cell("totalLiabilities")->y()>cell("payroll")->y());

            auto import=workspace->findChild<QPushButton*>("closureImportBalances");QVERIFY(import);
            QVERIFY2(viewport.contains(QRect(import->mapToGlobal(QPoint()),import->size())),"balance import action is clipped");
            for(const char* id:{"taxpayer","enterprise","region"}) {
                auto field=cell(id);QVERIFY(field);
                auto label=field->findChild<QLabel*>("smartTaxFieldLabel");QVERIFY(label);
                QVERIFY2(label->fontMetrics().width(label->text())<=label->contentsRect().width(),qPrintable(label->text()));
                auto choice=field->findChild<QComboBox*>();QVERIFY(choice);
                for(int index=0;index<choice->count();++index) {
                    choice->setCurrentIndex(index);QCoreApplication::processEvents();
                    QStyleOptionComboBox option;option.initFrom(choice);option.rect=choice->rect();
                    const QRect edit=choice->style()->subControlRect(QStyle::CC_ComboBox,&option,QStyle::SC_ComboBoxEditField,choice);
                    QVERIFY2(choice->fontMetrics().width(choice->currentText())<=edit.width(),qPrintable(id+QStringLiteral(" choice is clipped")));
                }
            }
            for(QWidget* cell:workspace->findChildren<QWidget*>())
                if(cell->objectName().startsWith(QStringLiteral("smartTaxField_")) && cell->isVisible())
                    QVERIFY2(viewport.contains(QRect(cell->mapToGlobal(QPoint()),cell->size())),
                        qPrintable(cell->objectName()+QStringLiteral(" is clipped at ")+QString::number(size.width())));
        }
    }

    void directReportOpensOnceAndKeepsFormVisible()
    {
        MainWindow window;window.resize(1248,828);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("company-closure"));QVERIFY(FillValidClosure(workspace));
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
        auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result);
        calculate->click();calculate->click();
        QTRY_COMPARE(opened.size(),1);
        QVERIFY(opened.first().isLocalFile());
        QFile report(opened.first().toLocalFile());QVERIFY(report.open(QIODevice::ReadOnly));
        QCOMPARE(report.readAll(),workspace->ResultHtml().toUtf8());
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
            window.resize(size);QCoreApplication::processEvents();
            QVERIFY(!result->isVisible());
            QVERIFY(!workspace->findChild<QPushButton*>("smartTaxExport")->isVisible());
            auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(form);
            QTRY_COMPARE(form->verticalScrollBar()->maximum(),0);
            QTRY_COMPARE(form->horizontalScrollBar()->maximum(),0);
            const QRect viewport(form->viewport()->mapToGlobal(QPoint()),form->viewport()->size());
            for(QWidget* cell:workspace->findChildren<QWidget*>())
                if(cell->objectName().startsWith("smartTaxField_") && cell->isVisible())
                    QVERIFY(viewport.contains(QRect(cell->mapToGlobal(QPoint()),cell->size())));
            auto status=workspace->findChild<QLabel*>("smartTaxStatus");QVERIFY(status->isVisible());
            QVERIFY(status->text().contains(QStringLiteral("浏览器中另存为")));
        }
        auto cash=workspace->findChild<QLineEdit*>("smartTaxInput_cash");
        cash->setText("bad");calculate->click();QVERIFY(workspace->ResultHtml().isEmpty());
        QCOMPARE(opened.size(),1);QVERIFY(!result->isVisible());
        cash->setText("1000000001");calculate->click();
        QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
        QCOMPARE(opened.size(),1);
        cash->setText("100000");calculate->click();cash->setText("100001");
        QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
        QCOMPARE(opened.size(),1);QVERIFY(!result->isVisible());
        WorkAuthorization authorization;authorization.Grant({"smart-tax"},60000);
        workspace->SetAuthorization(&authorization);
        calculate->click();authorization.Deny();
        QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
        QCOMPARE(opened.size(),1);QVERIFY(!result->isVisible());
        authorization.Grant({"smart-tax"},60000);
        calculate->click();authorization.Deny();authorization.Grant({"smart-tax"},60000);
        QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
        QCOMPARE(opened.size(),1);
        workspace->SetAuthorization(nullptr);
    }

    void oldWanDraftIsNormalizedOnce()
    {
        SmartTaxScenario closure;
        for(const SmartTaxScenario& scenario:SmartTaxEngine::Scenarios())
            if(scenario.id=="company-closure")closure=scenario;
        QVERIFY(!closure.id.isEmpty());
        QVariantMap draft;
        draft.insert("_unit",int(SmartTaxRequest::TenThousandYuan));
        draft.insert("cash",QStringLiteral("1.234567"));
        draft.insert("receivables",QStringLiteral("-0.000001"));
        draft.insert("inventory",QStringLiteral("invalid"));
        draft.insert("fixedAssets",QStringLiteral("1e308"));
        const QVariantMap yuan=CompanyClosureUi::DraftInYuan(draft,closure.fields);
        QCOMPARE(yuan.value("_unit").toInt(),int(SmartTaxRequest::Yuan));
        QCOMPARE(yuan.value("cash").toString(),QStringLiteral("12345.67"));
        QCOMPARE(yuan.value("receivables").toString(),QStringLiteral("-0.01"));
        QCOMPARE(yuan.value("inventory").toString(),QStringLiteral("invalid"));
        QCOMPARE(yuan.value("fixedAssets").toString(),QStringLiteral("1e308"));
        QCOMPARE(CompanyClosureUi::DraftInYuan(yuan,closure.fields),yuan);
    }

    void clearInputsCancelAndConfirm()
    {
        MainWindow window;window.resize(1248,828);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("company-closure"));
        auto cash=workspace->findChild<QLineEdit*>("smartTaxInput_cash");QVERIFY(cash);
        cash->setText(QStringLiteral("12345.67"));
        auto clear=workspace->findChild<QPushButton*>("smartTaxClearResult");QVERIFY(clear);
        QVERIFY(clear->isEnabled());
        QCOMPARE(clear->text(),QStringLiteral("清空以上内容"));
        QTimer::singleShot(50,[](){
            if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))box->button(QMessageBox::No)->click();
        });
        clear->click();QCOMPARE(cash->text(),QStringLiteral("12345.67"));
        qInfo("Closure clear cancellation preserved input");
        QTimer::singleShot(50,[](){
            if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))box->button(QMessageBox::Yes)->click();
        });
        clear->click();
        cash=workspace->findChild<QLineEdit*>("smartTaxInput_cash");QVERIFY(cash);
        QVERIFY(cash->text()!=QStringLiteral("12345.67"));
        QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(FillValidClosure(workspace));
    }

    void legacyWanDraftRestoresAsYuanAndResultStaysSavable()
    {
        MainWindow window;
        window.resize(1248,828);window.show();QTest::qWait(60);
        auto workspace=window.findChild<SmartTaxWorkspace*>();
        QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("company-closure"));
        auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");
        QVERIFY(unit);
        auto cash=workspace->findChild<QLineEdit*>("smartTaxInput_cash");
        QVERIFY(cash);
        cash->setText(QStringLiteral("12345.67"));
        unit->setCurrentIndex(1);
        QCOMPARE(unit->currentIndex(),0);
        QCOMPARE(cash->text(),QStringLiteral("12345.67"));

        QVERIFY(workspace->OpenScenario("equity-structure"));
        QVERIFY(workspace->OpenScenario("company-closure"));
        QCOMPARE(unit->currentIndex(),0);
        QVERIFY(unit->isHidden());
        cash=workspace->findChild<QLineEdit*>("smartTaxInput_cash");
        QVERIFY(cash);
        QCOMPARE(cash->text(),QStringLiteral("12345.67"));

        QVERIFY(FillValidClosure(workspace));
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");
        QVERIFY(calculate);calculate->click();
        QTRY_VERIFY2(!workspace->ResultHtml().isEmpty(),qPrintable(workspace->findChild<QLabel*>("smartTaxStatus")->text()));
        const QString result=workspace->ResultHtml();
        QVERIFY(result.contains(QStringLiteral("注销")));
        QTemporaryDir output;QVERIFY(output.isValid());
        QString error;
        const QString path=output.filePath(QStringLiteral("closure.html"));
        QVERIFY2(workspace->SaveResult(path,&error),qPrintable(error));
        QFile saved(path);QVERIFY(saved.open(QIODevice::ReadOnly));
        QCOMPARE(saved.readAll(),result.toUtf8());

        unit->setCurrentIndex(1);
        QCOMPARE(unit->currentIndex(),0);
        QCOMPARE(workspace->ResultHtml(),result);

        cash->setText(QStringLiteral("not a number"));
        QVERIFY(workspace->ResultHtml().isEmpty());
        calculate->click();
        QVERIFY(workspace->ResultHtml().isEmpty());
        auto cashCell=workspace->findChild<QWidget*>("smartTaxField_cash");QVERIFY(cashCell);
        auto fieldError=cashCell->findChild<QLabel*>("smartTaxInlineError");
        QVERIFY(fieldError && fieldError->isVisible());
        QVERIFY(!fieldError->text().trimmed().isEmpty());
    }

    void earlyAbaPreservesInputsAndRestoresScrollPolicies()
    {
        MainWindow window;
        window.resize(1248,828);window.show();QTest::qWait(60);
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("company-closure"));
        QVERIFY(FillValidClosure(workspace));
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
        calculate->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
        QCOMPARE(opened.size(),1);
        auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");
        auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");
        QVERIFY(result);QVERIFY(form);
        QCOMPARE(result->verticalScrollBar()->maximum(),0);
        QCOMPARE(result->horizontalScrollBar()->maximum(),0);
        const Qt::ScrollBarPolicy resultVertical=result->verticalScrollBarPolicy();
        const Qt::ScrollBarPolicy resultHorizontal=result->horizontalScrollBarPolicy();
        const Qt::ScrollBarPolicy formVertical=form->verticalScrollBarPolicy();

        QVERIFY(workspace->OpenScenario("equity-structure"));
        QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(workspace->OpenScenario("capital-reduction"));
        QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(workspace->OpenScenario("company-closure"));
        QVERIFY(workspace->ResultHtml().isEmpty());
        QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_cash")->text(),QStringLiteral("100000"));
        QCOMPARE(workspace->findChild<QComboBox*>("smartTaxUnit")->currentIndex(),0);
        QCOMPARE(workspace->findChild<QTextBrowser*>("smartTaxResult")->verticalScrollBarPolicy(),resultVertical);
        QCOMPARE(workspace->findChild<QTextBrowser*>("smartTaxResult")->horizontalScrollBarPolicy(),resultHorizontal);
        QCOMPARE(workspace->findChild<QScrollArea*>("smartTaxFormScroll")->verticalScrollBarPolicy(),formVertical);

        QVERIFY(FillValidClosure(workspace));
        calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
        calculate->click();QVERIFY(!calculate->isEnabled());
        QVERIFY(workspace->OpenScenario("equity-structure"));
        QVERIFY(workspace->OpenScenario("capital-reduction"));
        QVERIFY(workspace->OpenScenario("company-closure"));
        QTRY_VERIFY(calculate->isEnabled());
        QCOMPARE(opened.size(),1);
        QVERIFY(workspace->ResultHtml().isEmpty());
        QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_cash")->text(),QStringLiteral("100000"));
    }
};

QTEST_MAIN(CompanyClosureUiTest)
#include "company-closure-ui-test.moc"
