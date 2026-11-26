#include <QtTest>
#include <QApplication>
#include <QCheckBox>
#include <QCryptographicHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollBar>
#include <QTabBar>
#include <QTimer>
#include "salaryraisepanel.h"
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "workauthorization.h"
#include <QSplitter>
#include <QScrollArea>

namespace {
SmartTaxRequest Example()
{
    SmartTaxRequest request;request.scenarioId="salary-raise";
    for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id==request.scenarioId)
        for(const auto& field:scenario.fields)request.values[field.id]=field.defaultValue;
    return request;
}
QMap<QString,QWidget*> Inputs()
{
    QMap<QString,QWidget*> inputs;
    const auto request=Example();
    for(auto it=request.values.constBegin();it!=request.values.constEnd();++it) {
        auto edit=new QLineEdit(QString::number(it.value(),it.key()=="raiseMonth"?'g':'f',it.key()=="raiseMonth"?12:2));
        edit->setObjectName("smartTaxInput_"+it.key());inputs[it.key()]=edit;
    }
    return inputs;
}
QString Text(const QString& html) {QTextDocument document;document.setHtml(html);return document.toPlainText();}
}

class SalaryRaiseTest : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase();
    void completeOriginalOracle();
    void inputsAndCompleteResult();
    void monthAndUnit();
    void socialConfirmAndCancel();
    void deductionsConfirmAndCancel();
    void sharedDocumentStyleRestored();
    void budgetAndInvalidInputs();
    void workspaceResultAndDraft();
    void workspaceActionsAtShortHeights_data();
    void workspaceActionsAtShortHeights();
    void workspacePopupsAndStaleReply();
    void workspaceConsumersRestore();
    void captureForReview();
};

void SalaryRaiseTest::initTestCase()
{
    qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(QStringLiteral(":/styles/styles.qss"));QVERIFY(style.open(QIODevice::ReadOnly));
    qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFINDTESTDATA("../app/assets/social-contribution/regions.json").toLocal8Bit());
    qputenv("SYY_DEDUCTION_RULES_DATA",QFINDTESTDATA("../app/deduction-items/rules.json").toLocal8Bit());
    qputenv("SYY_REDUCE_MOTION","1");
}

void SalaryRaiseTest::completeOriginalOracle()
{
    QFile oracle(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json"));QVERIFY(oracle.open(QIODevice::ReadOnly));
    int compared=0;
    for(const auto value:QJsonDocument::fromJson(oracle.readAll()).array()) {
        const auto sample=value.toObject();if(sample["scenario"].toString()!="salary-raise")continue;
        auto request=Example();const auto input=sample["input"].toObject();
        for(auto it=input.constBegin();it!=input.constEnd();++it)request.values[it.key()]=it.value().toDouble();
        const auto result=SmartTaxEngine::Calculate(request);QVERIFY2(result.ok,qPrintable(result.error));
        const QString narrative=result.detailHtml.mid(result.detailHtml.indexOf(QStringLiteral("<h3>原版计算过程与说明</h3>")));
        const int start=narrative.indexOf("'>")+2;
        const QString original=narrative.mid(start,narrative.size()-start-6);
        QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(original.toUtf8(),QCryptographicHash::Sha256).toHex()),sample["sha256"].toString());
        const QString preview=Text(SalaryRaisePanel::PreviewHtml(result.detailHtml));
        const QString expected=Text(original + QStringLiteral("<p>工资部分应纳税所得额 ⓘ</p>"));
        QCOMPARE(preview,expected);++compared;
    }
    QCOMPARE(compared,44);
}

void SalaryRaiseTest::inputsAndCompleteResult()
{
    SalaryRaiseState state;auto result=new QTextBrowser;auto actions=new QWidget;
    SalaryRaisePanel panel(Inputs(),&state,actions,result,[](){});
    panel.resize(780,600);panel.move(30,30);panel.show();QTest::qWait(30);
    const auto inputs=panel.Fields();const int right=inputs["salary"]->mapTo(&panel,QPoint(inputs["salary"]->width(),0)).x();
    for(QWidget* input:inputs)QCOMPARE(input->mapTo(&panel,QPoint(input->width(),0)).x(),right);
    const auto calculated=SmartTaxEngine::Calculate(Example());QVERIFY(calculated.ok);panel.ShowResult(calculated);
    QTest::qWait(20);
    QVERIFY(result->toPlainText().contains(QStringLiteral("税后年收入")));
    QVERIFY(!result->toPlainText().contains(QChar(0x2026)));
    QCOMPARE(result->verticalScrollBarPolicy(),Qt::ScrollBarAlwaysOff);
    QCOMPARE(result->horizontalScrollBarPolicy(),Qt::ScrollBarAlwaysOff);
    QVERIFY(result->document()->size().height()<=result->viewport()->height());
    panel.resize(640,600);QTest::qWait(20);
    QVERIFY(result->document()->size().height()<=result->viewport()->height());
}

void SalaryRaiseTest::monthAndUnit()
{
    SalaryRaiseState state;int changes=0;
    SalaryRaisePanel panel(Inputs(),&state,new QWidget,new QTextBrowser,[&](){++changes;});
    auto month=qobject_cast<QComboBox*>(panel.Fields()["raiseMonth"]);QVERIFY(month);
    QCOMPARE(month->count(),11);QCOMPARE(month->itemData(0).toInt(),2);QCOMPARE(month->itemData(10).toInt(),12);
    QCOMPARE(month->currentData().toInt(),7);
    month->setCurrentIndex(0);QCOMPARE(changes,1);
    panel.SetUnit(SmartTaxRequest::TenThousandYuan);
    QCOMPARE(panel.findChild<QLabel*>("salaryRaiseUnit_raise")->text(),QStringLiteral("万元/月"));
    QCOMPARE(panel.findChild<QLabel*>("salaryRaiseUnit_salary")->text(),QStringLiteral("万元"));
}

void SalaryRaiseTest::socialConfirmAndCancel()
{
    SalaryRaiseState state;int changes=0;
    SalaryRaisePanel panel(Inputs(),&state,new QWidget,new QTextBrowser,[&](){++changes;});
    QString displayedSocial,displayedFund;bool sawDialog=false;
    QTimer::singleShot(0,&panel,[&](){
        auto dialog=panel.findChild<SocialContributionDialog*>();if(!dialog)return;sawDialog=true;
        displayedSocial=dialog->findChild<QLineEdit*>("socialTotal_0")->text();
        displayedFund=dialog->findChild<QLineEdit*>("socialTotal_1")->text();
        dialog->findChild<QPushButton*>("socialConfirm")->click();
    });
    panel.OpenSocial();QVERIFY(sawDialog);QVERIFY(!state.social.regionId.isEmpty());QCOMPARE(changes,1);
    QCOMPARE(qobject_cast<QLineEdit*>(panel.Fields()["social"])->text().toDouble(),displayedSocial.toDouble());
    QCOMPARE(qobject_cast<QLineEdit*>(panel.Fields()["fund"])->text().toDouble(),displayedFund.toDouble());
    const auto saved=state.social;
    QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<SocialContributionDialog*>();if(dialog)dialog->reject();});
    panel.OpenSocial();QCOMPARE(changes,1);QCOMPARE(state.social.regionId,saved.regionId);
    panel.SetUnit(SmartTaxRequest::TenThousandYuan);
    QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<SocialContributionDialog*>();if(dialog)dialog->findChild<QPushButton*>("socialConfirm")->click();});
    panel.OpenSocial();
    QCOMPARE(qobject_cast<QLineEdit*>(panel.Fields()["social"])->text().toDouble(),displayedSocial.toDouble()/10000.0);
    qobject_cast<QLineEdit*>(panel.Fields()["social"])->setText("0.01");QVERIFY(state.social.regionId.isEmpty());
}

void SalaryRaiseTest::deductionsConfirmAndCancel()
{
    SalaryRaiseState state;int changes=0;
    SalaryRaisePanel panel(Inputs(),&state,new QWidget,new QTextBrowser,[&](){++changes;});
    QTimer::singleShot(0,&panel,[&](){
        auto dialog=panel.findChild<DeductionItemsDialog*>();if(!dialog)return;
        QTimer::singleShot(20,&panel,[](){for(QWidget* widget:QApplication::topLevelWidgets())
            if(auto box=qobject_cast<QMessageBox*>(widget))if(box->isVisible())box->button(QMessageBox::Yes)->click();});
        dialog->findChild<QPushButton*>("deductionConfirm")->click();
    });
    panel.OpenDeductions();QVERIFY(state.deductions.confirmed);QCOMPARE(changes,1);
    QCOMPARE(qobject_cast<QLineEdit*>(panel.Fields()["special"])->text().toDouble(),state.deductions.result.monthlySpecialCents/100.0);
    const QString saved=qobject_cast<QLineEdit*>(panel.Fields()["special"])->text();
    QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<DeductionItemsDialog*>();if(dialog)dialog->reject();});
    panel.OpenDeductions();QCOMPARE(changes,1);QCOMPARE(qobject_cast<QLineEdit*>(panel.Fields()["special"])->text(),saved);
    qobject_cast<QLineEdit*>(panel.Fields()["special"])->setText("1234");QVERIFY(!state.deductions.confirmed);
}

void SalaryRaiseTest::budgetAndInvalidInputs()
{
    for(const QString& field:QStringList{"salary","raise","bonus"}) {
        auto request=Example();request.values[field]=0;QVERIFY(!SmartTaxEngine::Calculate(request).ok);
        request.values[field]=-1;QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    }
    auto request=Example();request.values["raiseMonth"]=1;QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.values["raiseMonth"]=13;QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request=Example();request.values["raiseMonth"]=12;request.values["bonus"]=10000001;QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request=Example();const auto yuan=SmartTaxEngine::Calculate(request);QVERIFY(yuan.ok);
    request.unit=SmartTaxRequest::TenThousandYuan;
    for(auto it=request.values.begin();it!=request.values.end();++it)if(it.key()!="raiseMonth")it.value()/=10000.0;
    const auto wan=SmartTaxEngine::Calculate(request);QVERIFY(wan.ok);QCOMPARE(wan.detailHtml,yuan.detailHtml);
}

void SalaryRaiseTest::sharedDocumentStyleRestored()
{
    SalaryRaiseState state;QWidget owner;auto result=new QTextBrowser(&owner);auto actions=new QWidget(&owner);
    const QString original=QStringLiteral("p{margin-bottom:17px;}");result->document()->setDefaultStyleSheet(original);
    auto panel=new SalaryRaisePanel(Inputs(),&state,actions,result,[](){},&owner);
    // The workspace takes its borrowed widgets back before destroying the scenario panel.
    result->setParent(&owner);actions->setParent(&owner);delete panel;
    QCOMPARE(result->document()->defaultStyleSheet(),original);
}

void SalaryRaiseTest::workspaceResultAndDraft()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);QVERIFY(workspace->OpenScenario("salary-raise"));
    auto set=[&](const QString& field,double value){workspace->findChild<QLineEdit*>("smartTaxInput_"+field)->setText(QString::number(value,'f',2));};
    auto request=Example();request.values["salary"]=30000;request.values["bonus"]=6000;request.values["raiseMonth"]=5;
    request.values["social"]=671;request.values["fund"]=488;request.values["special"]=444;
    for(auto it=request.values.constBegin();it!=request.values.constEnd();++it)if(it.key()!="raiseMonth")set(it.key(),it.value());
    auto month=workspace->findChild<QComboBox*>("smartTaxInput_raiseMonth");QVERIFY(month);month->setCurrentIndex(month->findData(5));
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    QTest::qWait(25);QVERIFY(calculate->isVisible());
    for(auto button:QList<QPushButton*>{calculate,workspace->findChild<QPushButton*>("smartTaxClearResult")}) {
        QVERIFY(button);QVERIFY(button->height()>=button->minimumSizeHint().height());
        QVERIFY(button->parentWidget()->rect().contains(button->geometry()));
    }
    auto formScroll=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(formScroll);
    qInfo()<<"SALARY_RAISE_LAYOUT"<<formScroll->geometry()<<formScroll->mapTo(workspace,QPoint())
           <<calculate->geometry()<<calculate->mapTo(workspace,QPoint())
           <<calculate->parentWidget()->objectName()<<calculate->parentWidget()->geometry();
    QVERIFY(formScroll->mapTo(workspace,QPoint(0,formScroll->height())).y()<calculate->mapTo(workspace,QPoint()).y());
    calculate->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
    QTest::qWait(25); // Let the real viewport receive its layout geometry.
    auto browser=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(browser);
    QCOMPARE(browser->toPlainText(),Text(SalaryRaisePanel::PreviewHtml(SmartTaxEngine::Calculate(request).detailHtml)));
    QCOMPARE(browser->verticalScrollBarPolicy(),Qt::ScrollBarAlwaysOff);
    qInfo("Workspace result: document %.1f, viewport %d, widget %d, width %d",
        browser->document()->size().height(),browser->viewport()->height(),browser->height(),browser->viewport()->width());
    QVERIFY(browser->document()->size().height()<=browser->viewport()->height());
    auto panel=workspace->findChild<QWidget*>("salaryRaisePanel");QVERIFY(panel);
    const int right=month->mapTo(panel,QPoint(month->width(),0)).x();
    for(const QString& id:request.values.keys()) {
        QWidget* input=id=="raiseMonth"?static_cast<QWidget*>(month):workspace->findChild<QLineEdit*>("smartTaxInput_"+id);
        QCOMPARE(input->mapTo(panel,QPoint(input->width(),0)).x(),right);
    }
    workspace->findChild<QPushButton*>("smartTaxClearResult")->click();QVERIFY(workspace->ResultHtml().isEmpty());
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_salary")->text().toDouble(),30000.0);
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);unit->setCurrentIndex(1);
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_salary")->text().toDouble(),3.0);
    QCOMPARE(workspace->findChild<QLabel*>("salaryRaiseUnit_raise")->text(),QStringLiteral("万元/月"));
    QVERIFY(workspace->OpenScenario("annual-planning"));QVERIFY(workspace->OpenScenario("salary-raise"));
    QCOMPARE(workspace->findChild<QComboBox*>("smartTaxInput_raiseMonth")->currentData().toInt(),5);
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_salary")->text().toDouble(),3.0);
    QCOMPARE(workspace->findChild<QLabel*>("salaryRaiseUnit_raise")->text(),QStringLiteral("万元/月"));
    calculate->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
    QCOMPARE(browser->toPlainText(),Text(SalaryRaisePanel::PreviewHtml(SmartTaxEngine::Calculate(request).detailHtml)));
    set("salary",-1);calculate->click();QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->findChild<QLineEdit*>("smartTaxInput_salary")->property("inputError").toBool());
}

void SalaryRaiseTest::workspaceActionsAtShortHeights_data()
{
    QTest::addColumn<int>("height");
    for (int height : {650, 720, 760, 828})
        QTest::newRow(qPrintable(QString::number(height))) << height;
}

void SalaryRaiseTest::workspaceActionsAtShortHeights()
{
    QFETCH(int, height);
    MainWindow window;
    window.setAttribute(Qt::WA_DontShowOnScreen);
    window.resize(1248, height);
    window.show();
    auto* workspace = window.findChild<SmartTaxWorkspace*>();
    auto* category = window.findChild<QPushButton*>("smartTaxCategory_salary");
    QVERIFY(category && category->isVisible());
    QTest::mouseClick(category, Qt::LeftButton);
    auto* tabs = workspace->findChild<QTabBar*>("smartTaxScenario");
    QVERIFY(tabs);
    int raiseTab = 0;
    while (raiseTab < tabs->count() && tabs->tabData(raiseTab) != "salary-raise")
        ++raiseTab;
    QVERIFY(raiseTab < tabs->count());
    auto openTab = [&](int index) {
        QTest::mouseClick(tabs, Qt::LeftButton, Qt::NoModifier, tabs->tabRect(index).center());
    };
    openTab(raiseTab);
    QTRY_VERIFY(workspace->findChild<QWidget*>("salaryRaisePanel"));
    auto* panel = workspace->findChild<QWidget*>("salaryRaisePanel");
    auto* scroll = window.findChild<QScrollArea*>("smartTaxScrollArea");
    auto* calculate = panel->findChild<QPushButton*>("primaryButton");
    auto* clear = panel->findChild<QPushButton*>("smartTaxClearResult");
    auto* result = panel->findChild<QTextBrowser*>("smartTaxResult");
    QVERIFY(scroll && calculate && clear && result);
    const QMap<QString, QString> sample{{"raise", "2000"}, {"salary", "30000"}, {"bonus", "6000"}};
    for (auto it = sample.constBegin(); it != sample.constEnd(); ++it) {
        auto* input = panel->findChild<QLineEdit*>("smartTaxInput_" + it.key());
        QVERIFY(input);
        input->setText(it.value());
    }
    auto clickExposedButton = [&](QPushButton* button) {
        QVERIFY(button);
        scroll->ensureWidgetVisible(button, 0, 4);
        QTRY_COMPARE(button->visibleRegion().boundingRect(), button->rect());
        auto* hit = window.childAt(button->mapTo(&window, button->rect().center()));
        QCOMPARE(hit, static_cast<QWidget*>(button));
        QTest::mouseClick(hit, Qt::LeftButton);
    };
    clickExposedButton(calculate);
    QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
    auto* bar = scroll->verticalScrollBar();
    bar->setValue(bar->maximum());
    QTRY_VERIFY(result->visibleRegion().contains(result->rect().bottomLeft() + QPoint(2, -2)));
    QVERIFY(result->document()->size().height() <= result->viewport()->height());
    clickExposedButton(clear);
    QTRY_VERIFY(workspace->ResultHtml().isEmpty());
    bar->setValue(0);
    openTab(0);
    QTRY_VERIFY(!workspace->findChild<QWidget*>("salaryRaisePanel"));
    openTab(raiseTab);
    QTRY_VERIFY(workspace->findChild<QWidget*>("salaryRaisePanel"));
    auto* restored = workspace->findChild<QWidget*>("salaryRaisePanel");
    auto* restoredSalary = restored->findChild<QLineEdit*>("smartTaxInput_salary");
    QVERIFY(restoredSalary);
    QCOMPARE(restoredSalary->text().toDouble(), 30000.0);
    clickExposedButton(restored->findChild<QPushButton*>("primaryButton"));
    QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
}

void SalaryRaiseTest::workspacePopupsAndStaleReply()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("salary-raise"));
    QString shownSocial,shownFund;
    QTimer::singleShot(0,&window,[&](){
        auto dialog=window.findChild<SocialContributionDialog*>();if(!dialog)return;
        shownSocial=dialog->findChild<QLineEdit*>("socialTotal_0")->text();shownFund=dialog->findChild<QLineEdit*>("socialTotal_1")->text();
        dialog->findChild<QPushButton*>("socialConfirm")->click();
    });
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_social")->click();
    QVERIFY(!shownSocial.isEmpty());QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_social")->text(),shownSocial);
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_fund")->text(),shownFund);
    QVERIFY(workspace->OpenScenario("bonus-planning"));QVERIFY(workspace->OpenScenario("salary-raise"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_social")->text(),shownSocial);
    QTimer::singleShot(0,&window,[&](){auto dialog=window.findChild<SocialContributionDialog*>();if(dialog)dialog->reject();});
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_social")->click();
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();
    workspace->findChild<QLineEdit*>("smartTaxInput_raise")->setText("2500");
    QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
    calculate->click();QVERIFY(workspace->OpenScenario("boss-income"));QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->OpenScenario("salary-raise"));calculate->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
    const QString saved=workspace->ResultHtml();
    QTimer::singleShot(0,&window,[&](){auto dialog=window.findChild<DeductionItemsDialog*>();if(dialog)dialog->reject();});
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_special")->click();QCOMPARE(workspace->ResultHtml(),saved);
    WorkAuthorization authorization;workspace->SetAuthorization(&authorization);
    calculate->click();QVERIFY(!workspace->ResultHtml().isEmpty());
    workspace->SetAuthorization(nullptr);
}

void SalaryRaiseTest::workspaceConsumersRestore()
{
    const QStringList consumers={"salary","annual-planning","bonus-planning","boss-income","batch-planning"};
    MainWindow window,baseline;window.resize(1248,828);baseline.resize(1248,828);window.show();baseline.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();auto oracle=baseline.findChild<SmartTaxWorkspace*>();
    for(const QString& id:consumers) {
        QVERIFY(workspace->OpenScenario("salary-raise"));QVERIFY(workspace->OpenScenario(id));QVERIFY(oracle->OpenScenario(id));QTest::qWait(25);
        auto actual=workspace->findChild<QTextBrowser*>("smartTaxResult");auto expected=oracle->findChild<QTextBrowser*>("smartTaxResult");
        QCOMPARE(actual->minimumHeight(),expected->minimumHeight());QCOMPARE(actual->maximumHeight(),expected->maximumHeight());
        QCOMPARE(actual->sizePolicy(),expected->sizePolicy());QCOMPARE(actual->styleSheet(),expected->styleSheet());
        QCOMPARE(actual->document()->defaultStyleSheet(),expected->document()->defaultStyleSheet());
        QCOMPARE(actual->verticalScrollBarPolicy(),expected->verticalScrollBarPolicy());
        for(const QString& name:QStringList{"smartTaxFormScroll","smartTaxResult","smartTaxActionHost"}) {
            auto widget=workspace->findChild<QWidget*>(name);auto original=oracle->findChild<QWidget*>(name);
            QCOMPARE(widget->minimumSize(),original->minimumSize());QCOMPARE(widget->maximumSize(),original->maximumSize());
            QCOMPARE(widget->sizePolicy(),original->sizePolicy());
            auto parentLayout=qobject_cast<QBoxLayout*>(widget->parentWidget()->layout());
            auto originalLayout=qobject_cast<QBoxLayout*>(original->parentWidget()->layout());
            QVERIFY(parentLayout);QVERIFY(originalLayout);
            QCOMPARE(parentLayout->stretch(parentLayout->indexOf(widget)),originalLayout->stretch(originalLayout->indexOf(original)));
        }
        for(const QString& name:QStringList{"primaryButton","smartTaxClearResult"}) {
            auto button=workspace->findChild<QPushButton*>(name);auto original=oracle->findChild<QPushButton*>(name);
            QCOMPARE(button->minimumSize(),original->minimumSize());QCOMPARE(button->maximumSize(),original->maximumSize());
            QCOMPARE(button->styleSheet(),original->styleSheet());QCOMPARE(button->font(),original->font());
        }
    }
}

void SalaryRaiseTest::captureForReview()
{
    const QString directory=QString::fromLocal8Bit(qgetenv("SYY_SALARY_RAISE_CAPTURE"));
    if(directory.isEmpty())QSKIP("on-demand salary-raise screenshots");
    QVERIFY(QDir().mkpath(directory));
    MainWindow window;window.move(0,0);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    for(const QSize& size:QList<QSize>{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QVERIFY(workspace->OpenScenario("salary-raise"));
        auto month=workspace->findChild<QComboBox*>("smartTaxInput_raiseMonth");month->setCurrentIndex(month->findData(5));
        const QMap<QString,double> sample={{"raise",2000},{"salary",30000},{"bonus",6000},{"social",671},{"fund",488},{"special",444}};
        for(auto it=sample.constBegin();it!=sample.constEnd();++it)
            workspace->findChild<QLineEdit*>("smartTaxInput_"+it.key())->setText(QString::number(it.value(),'f',2));
        workspace->findChild<QPushButton*>("smartTaxClearResult")->click();QVERIFY(workspace->ResultHtml().isEmpty());
        QTest::qWait(60);
        QVERIFY(window.grab().save(directory+QStringLiteral("/empty-%1x%2.png").arg(size.width()).arg(size.height())));
        workspace->findChild<QPushButton*>("primaryButton")->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());QTest::qWait(60);
        auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");
        QVERIFY(result->document()->size().height()<=result->viewport()->height());
        QVERIFY(window.grab().save(directory+QStringLiteral("/result-%1x%2.png").arg(size.width()).arg(size.height())));
        auto scroll=workspace->findChild<QScrollArea*>("smartTaxFormScroll");
        qInfo("Capture %dx%d: actual %dx%d, page scroll %d, text %.1f/viewport %d",size.width(),size.height(),
            window.width(),window.height(),scroll->verticalScrollBar()->maximum(),result->document()->size().height(),result->viewport()->height());
    }
    bool socialCaptured=false,specialCaptured=false;
    QTimer::singleShot(0,&window,[&](){auto dialog=window.findChild<SocialContributionDialog*>();if(dialog){
        socialCaptured=dialog->grab().save(directory+"/social-dialog.png");dialog->reject();}});
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_social")->click();QVERIFY(socialCaptured);
    QTimer::singleShot(0,&window,[&](){auto dialog=window.findChild<DeductionItemsDialog*>();if(dialog){
        specialCaptured=dialog->grab().save(directory+"/deduction-dialog.png");dialog->reject();}});
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_special")->click();QVERIFY(specialCaptured);
}

QTEST_MAIN(SalaryRaiseTest)
#include "salary-raise-test.moc"
