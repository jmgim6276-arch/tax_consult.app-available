#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "internetlaborpanel.h"
#include "dialogs/deductionitemsdialog.h"
#include "dialogs/socialcontributiondialog.h"

#include <QApplication>
#include <QComboBox>
#include <QCheckBox>
#include <QFile>
#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPropertyAnimation>
#include <QRadioButton>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QSplitter>
#include <QTextBrowser>
#include <QTextBlock>
#include <QTextLayout>
#include <QStyleOptionFrame>
#include <QTemporaryDir>
#include <QToolButton>
#include <QTest>
#include <QTimer>
#include <QMutex>
#include <QWaitCondition>
#include <QThread>
#include <cstdlib>

namespace {
void CaptureApproved(QWidget* widget,const QString& name)
{
    const QString directory=QString::fromLocal8Bit(qgetenv("SYY_INTERNET_LABOR_CAPTURE_DIR"));
    if(directory.isEmpty())return;
    if(qEnvironmentVariableIntValue("SYY_INTERNET_LABOR_CAPTURE_MAIN_ONLY") && !name.startsWith("result-"))return;
    const QString path=QDir(directory).filePath(name+QStringLiteral(".png"));
    if(!QDir(directory).exists() || QFile::exists(path))qFatal("Capture destination missing or already used");
    QTest::qWait(250);
    if(!widget->grab().save(path))qFatal("Approved capture failed");
}

int ModuleRow(QListWidget* menu, const QString& id)
{
    for (int row = 0; row < menu->count(); ++row)
        if (menu->item(row)->data(Qt::UserRole).toString() == id) return row;
    return -1;
}

void PrepareWindow(MainWindow* window, SmartTaxWorkspace** workspace, QSize size)
{
    window->resize(size);
    QListWidget* menu=window->findChild<QListWidget*>("moduleList");
    if(menu)menu->setCurrentRow(ModuleRow(menu,QStringLiteral("smart-tax")));
    window->show();
    QTest::qWait(30);
    *workspace=window->findChild<SmartTaxWorkspace*>();
}

void UseLocalRules()
{
    const QString social=QFINDTESTDATA("../app/assets/social-contribution/regions.json");
    const QString deductions=QFINDTESTDATA("../app/deduction-items/rules.json");
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(social));
    qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(deductions));
}

QLineEdit* Input(SmartTaxWorkspace* workspace,const QString& id)
{
    return workspace->findChild<QLineEdit*>(QStringLiteral("smartTaxInput_")+id);
}

void ConfirmDeduction(SmartTaxWorkspace* workspace, bool toggleEducation)
{
    QToolButton* open=workspace->findChild<QToolButton*>("smartTaxFieldHelp_special");
    if(!open)return;
    QTimer::singleShot(0,workspace,[workspace,toggleEducation](){
        DeductionItemsDialog* dialog=workspace->findChild<DeductionItemsDialog*>();
        if(!dialog)return;
        if(toggleEducation) {
            if(QCheckBox* education=dialog->findChild<QCheckBox*>("deduction_education.degree"))
                education->setChecked(true);
            CaptureApproved(dialog,QStringLiteral("deduction-settings"));
        }
        QTimer::singleShot(20,dialog,[](){
            for(QWidget* widget:QApplication::topLevelWidgets())
                if(auto box=qobject_cast<QMessageBox*>(widget))
                    if(box->isVisible() && box->button(QMessageBox::Yes))box->button(QMessageBox::Yes)->click();
        });
        if(QPushButton* confirm=dialog->findChild<QPushButton*>("deductionConfirm"))confirm->click();
    });
    open->click();
}

void ConfirmSocial(SmartTaxWorkspace* workspace, bool cancel)
{
    QToolButton* open=workspace->findChild<QToolButton*>("smartTaxFieldHelp_social");
    if(!open)return;
    QTimer::singleShot(0,workspace,[workspace,cancel](){
        SocialContributionDialog* dialog=workspace->findChild<SocialContributionDialog*>();
        if(!dialog)return;
        if(cancel) {
            if(QPushButton* button=dialog->findChild<QPushButton*>("socialRegion_1"))button->click();
            CaptureApproved(dialog,QStringLiteral("social-settings"));
            if(QPushButton* button=dialog->findChild<QPushButton*>("socialCancel"))button->click();
        } else if(QPushButton* button=dialog->findChild<QPushButton*>("socialConfirm"))button->click();
    });
    open->click();
}
}

class InternetLaborTest : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase() {qInfo("InternetLaborTest process PID: %lld",QCoreApplication::applicationPid());}
    void originalMonthlyTableFitsInlineWidth();
    void paintedContentFitsWithoutOverlap();
    void pageLayoutAndFixedYuan();
    void monthlyQuickFillAndFixedWindow();
    void originalSettlementFitsBothEmploymentStates();
    void popupCancelReopenAndInlineResult();
    void abaRestoresInputsAndInvalidatesResults();
};

void InternetLaborTest::paintedContentFitsWithoutOverlap()
{
    MainWindow window;SmartTaxWorkspace* workspace=nullptr;
    PrepareWindow(&window,&workspace,QSize(1248,828));QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario(QStringLiteral("internet-labor")));
    SmartTaxRequest request;request.scenarioId="internet-labor";
    for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id==request.scenarioId)
        for(const auto& field:scenario.fields)request.values[field.id]=field.defaultValue;
    for(int month=1;month<=12;++month)request.values[QStringLiteral("month%1").arg(month)]=70000;
    const auto result=SmartTaxEngine::Calculate(request);QVERIFY(result.ok);
    InternetLaborPanel::ShowResult(workspace,result.detailHtml,false);
    QStringList failures;
    for(const QSize& size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QTest::qWait(250);
        auto annual=workspace->findChild<QTextBrowser*>("internetLaborAnnualResult");
        qreal previousBottom=-1;
        for(QTextBlock block=annual->document()->begin();block.isValid();block=block.next()) {
            auto layout=block.layout();
            for(int index=0;index<layout->lineCount();++index) {
                const auto line=layout->lineAt(index);
                const qreal top=layout->position().y()+line.y();
                if(!block.text().trimmed().isEmpty()) {
                    if(top+0.1<previousBottom)failures<<QStringLiteral("overlapping text: top %1 previous bottom %2").arg(top).arg(previousBottom);
                    previousBottom=top+line.height();
                }
            }
        }
        auto panel=workspace->findChild<QWidget*>("internetLaborPanel");
        for(auto edit:panel->findChildren<QLineEdit*>())if(edit->isVisible()) {
            if(edit->height()<edit->minimumSizeHint().height())failures<<QStringLiteral("input below styled minimum: %1 actual=%2 minimum=%3 style=%4").arg(edit->objectName()).arg(edit->height()).arg(edit->minimumSizeHint().height()).arg(edit->styleSheet());
            if(!edit->visibleRegion().contains(edit->rect()))failures<<"clipped input: "+edit->objectName();
            QStyleOptionFrame option;option.initFrom(edit);option.rect=edit->rect();
            const QRect contents=edit->style()->subElementRect(QStyle::SE_LineEditContents,&option,edit);
            if(edit->objectName()=="smartTaxInput_social" || edit->objectName()=="smartTaxInput_special")
                qInfo("Input geometry %s window=%dx%d actual=%d minimum=%d contents=%d font=%d",qPrintable(edit->objectName()),size.width(),size.height(),edit->height(),edit->minimumSizeHint().height(),contents.height(),edit->fontMetrics().height());
            if(contents.height()<edit->fontMetrics().height()+2)failures<<QStringLiteral("clipped input text: %1 contents=%2 font=%3").arg(edit->objectName()).arg(contents.height()).arg(edit->fontMetrics().height());
        }
        for(QWidget* parent=workspace->parentWidget();parent;parent=parent->parentWidget())
            if(auto scroll=qobject_cast<QScrollArea*>(parent))
                if(scroll->verticalScrollBar()->maximum()!=0 || scroll->horizontalScrollBar()->maximum()!=0)
                    failures<<QStringLiteral("outer scroll %1: vertical %2 horizontal %3").arg(scroll->objectName()).arg(scroll->verticalScrollBar()->maximum()).arg(scroll->horizontalScrollBar()->maximum());
        auto status=workspace->findChild<QLabel*>("smartTaxStatus");
        if(status->isVisible() && !status->visibleRegion().contains(status->rect()))failures<<"clipped status";
    }
    QVERIFY2(failures.isEmpty(),qPrintable(failures.join('\n')));
}

void InternetLaborTest::originalMonthlyTableFitsInlineWidth()
{
    SmartTaxRequest request; request.scenarioId=QStringLiteral("internet-labor");
    for(const SmartTaxScenario& scenario:SmartTaxEngine::Scenarios())
        if(scenario.id==request.scenarioId)
            for(const SmartTaxField& field:scenario.fields)
                request.values[field.id]=field.defaultValue;
    const SmartTaxResult result=SmartTaxEngine::Calculate(request);
    QVERIFY2(result.ok,qPrintable(result.error));
    QVERIFY(result.detailHtml.contains(QStringLiteral("width='1000'")));
    QTextDocument original; original.setHtml(result.detailHtml);
    QTextBrowser browser;
    for(int width:{800,912}) {
        InternetLaborPanel::SetCompleteResultSize(&browser,result.detailHtml,width,13);
        QCOMPARE(browser.toPlainText(),original.toPlainText());
        const qreal actual=browser.document()->size().width();
        QVERIFY2(actual<=width,qPrintable(QStringLiteral("document width %1 exceeds %2").arg(actual).arg(width)));
    }
}

void InternetLaborTest::pageLayoutAndFixedYuan()
{
    MainWindow window;SmartTaxWorkspace* workspace=nullptr;
    PrepareWindow(&window,&workspace,QSize(1248,828));QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario(QStringLiteral("internet-labor")));
    QTest::qWait(25);
    QVERIFY(workspace->findChild<QLineEdit*>("internetLaborQuickIncome"));
    QVERIFY(workspace->findChild<QTextBrowser*>("internetLaborMonthlyResult"));
    QVERIFY(workspace->findChild<QTextBrowser*>("internetLaborAnnualResult"));

    QPushButton* allCategories=workspace->findChild<QPushButton*>("smartTaxBack");QVERIFY(allCategories);
    QVERIFY(allCategories->isHidden());
    QComboBox* unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);
    QVERIFY(unit->isHidden());QCOMPARE(unit->currentIndex(),0);
    unit->setCurrentIndex(1);QCOMPARE(unit->currentIndex(),0);
    QSplitter* body=workspace->findChild<QSplitter*>("smartTaxBodySplitter");QVERIFY(body);
    QCOMPARE(body->orientation(),Qt::Vertical);

    for(int month=1;month<=12;++month) {
        const QString id=QStringLiteral("month%1").arg(month);
        QVERIFY(Input(workspace,id));
        QWidget* cell=workspace->findChild<QWidget*>(QStringLiteral("smartTaxField_")+id);
        QVERIFY(cell);
        QToolButton* help=workspace->findChild<QToolButton*>(QStringLiteral("smartTaxFieldHelp_")+id);
        QVERIFY(!help);
    }
    QVERIFY(workspace->findChild<QToolButton*>("smartTaxFieldHelp_social"));
    QVERIFY(workspace->findChild<QToolButton*>("smartTaxFieldHelp_special"));
    QCOMPARE(workspace->findChild<QScrollArea*>("smartTaxFormScroll")->verticalScrollBarPolicy(),Qt::ScrollBarAlwaysOff);
    QCOMPARE(workspace->findChild<QTextBrowser*>("smartTaxResult")->verticalScrollBarPolicy(),Qt::ScrollBarAlwaysOff);
    QCOMPARE(workspace->findChild<QTextBrowser*>("smartTaxResult")->horizontalScrollBarPolicy(),Qt::ScrollBarAlwaysOff);
}

void InternetLaborTest::monthlyQuickFillAndFixedWindow()
{
    MainWindow window;SmartTaxWorkspace* workspace=nullptr;
    PrepareWindow(&window,&workspace,QSize(1248,828));QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario(QStringLiteral("internet-labor")));
    auto quick=workspace->findChild<QLineEdit*>("internetLaborQuickIncome");QVERIFY(quick);
    quick->setText(QStringLiteral("70000"));
    workspace->findChild<QPushButton*>("internetLaborQuickApply")->click();
    for(int month=1;month<=12;++month)QCOMPARE(Input(workspace,QStringLiteral("month%1").arg(month))->text(),QStringLiteral("70000"));
    QCOMPARE(workspace->findChild<QLineEdit*>("internetLaborAnnualIncome")->text(),QStringLiteral("840000.00"));
    workspace->findChild<QPushButton*>("internetLaborCalculateMonthly")->click();
    auto monthly=workspace->findChild<QTextBrowser*>("internetLaborMonthlyResult");
    auto annual=workspace->findChild<QTextBrowser*>("internetLaborAnnualResult");
    QTRY_VERIFY(monthly->toPlainText().contains(QStringLiteral("12 月")));
    QVERIFY(annual->toPlainText().isEmpty());
    QVERIFY(!workspace->ResultHtml().contains(QStringLiteral("汇算清缴")));
    for(const QSize& size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QTest::qWait(40);QCOMPARE(window.size(),size);
        for(auto browser:{monthly,annual}) {
            QVERIFY2(browser->visibleRegion().contains(browser->rect()),qPrintable(QStringLiteral("Clipped %1 rect=%2x%3 visible=%4x%5 at=%6,%7 parent=%8x%9").arg(browser->objectName()).arg(browser->width()).arg(browser->height()).arg(browser->visibleRegion().boundingRect().width()).arg(browser->visibleRegion().boundingRect().height()).arg(browser->mapTo(&window,QPoint()).x()).arg(browser->mapTo(&window,QPoint()).y()).arg(browser->parentWidget()->width()).arg(browser->parentWidget()->height())));
            const QPoint bottom=browser->mapTo(&window,browser->rect().bottomRight());
            QVERIFY2(window.rect().contains(bottom),qPrintable(QStringLiteral("bottom %1,%2 outside %3x%4").arg(bottom.x()).arg(bottom.y()).arg(size.width()).arg(size.height())));
            QVERIFY2(browser->document()->size().height()<=browser->viewport()->height(),qPrintable(QStringLiteral("%1: document %2 > viewport %3").arg(browser->objectName()).arg(browser->document()->size().height()).arg(browser->viewport()->height())));
            QVERIFY(browser->document()->size().width()<=browser->viewport()->width());
            QCOMPARE(browser->verticalScrollBar()->maximum(),0);QCOMPARE(browser->horizontalScrollBar()->maximum(),0);
        }
    }
    workspace->findChild<QPushButton*>("internetLaborClearIncome")->click();
    QVERIFY(monthly->toPlainText().isEmpty());QVERIFY(workspace->ResultHtml().isEmpty());
    workspace->findChild<QPushButton*>("internetLaborCalculateMonthly")->click();
    QTest::qWait(100);QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->findChild<QLabel*>("smartTaxStatus")->text().contains(QStringLiteral("至少")));
}

void InternetLaborTest::originalSettlementFitsBothEmploymentStates()
{
    QFile fixture(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json"));QVERIFY(fixture.open(QIODevice::ReadOnly));
    const QJsonArray cases=QJsonDocument::fromJson(fixture.readAll()).array();
    MainWindow window;SmartTaxWorkspace* workspace=nullptr;
    PrepareWindow(&window,&workspace,QSize(1248,828));QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario(QStringLiteral("internet-labor")));
    auto monthly=workspace->findChild<QTextBrowser*>("internetLaborMonthlyResult");
    auto annual=workspace->findChild<QTextBrowser*>("internetLaborAnnualResult");
    int tested=0;
    for(const QJsonValue& value:cases) {
        const auto item=value.toObject();if(item.value("scenario").toString()!="internet-labor")continue;
        ++tested;SmartTaxRequest request;request.scenarioId="internet-labor";
        const auto values=item.value("input").toObject();
        for(auto it=values.begin();it!=values.end();++it)request.values[it.key()]=it.value().toDouble();
        const SmartTaxResult result=SmartTaxEngine::Calculate(request);
        QVERIFY2(result.ok,qPrintable(result.error));
        auto employed=workspace->findChild<QComboBox*>("smartTaxInput_employed");
        employed->setCurrentIndex(employed->findData(request.values.value("employed")));
        for(const QSize& size:{QSize(1248,828),QSize(1360,860)}) {
            window.resize(size);QTest::qWait(10);
            InternetLaborPanel::ShowResult(workspace,result.detailHtml,false);
            QCOMPARE(annual->findChild<QPropertyAnimation*>()->state(),QAbstractAnimation::Running);
            QTest::qWait(250);
            QCOMPARE(window.size(),size);
            QString original=result.detailHtml;
            original.remove(QRegularExpression(QStringLiteral("<h3[^>]*>.*?</h3>"),QRegularExpression::DotMatchesEverythingOption));
            QTextDocument document;document.setHtml(original);
            QCOMPARE((monthly->toPlainText()+" "+annual->toPlainText()).simplified(),document.toPlainText().simplified());
            for(auto browser:{monthly,annual}) {
            QVERIFY2(browser->visibleRegion().contains(browser->rect()),qPrintable(QStringLiteral("case %1 window %2x%3: ").arg(tested).arg(size.width()).arg(size.height())+QStringLiteral("Clipped %1 rect=%2x%3 visible=%4x%5 at=%6,%7 parent=%8x%9").arg(browser->objectName()).arg(browser->width()).arg(browser->height()).arg(browser->visibleRegion().boundingRect().width()).arg(browser->visibleRegion().boundingRect().height()).arg(browser->mapTo(&window,QPoint()).x()).arg(browser->mapTo(&window,QPoint()).y()).arg(browser->parentWidget()->width()).arg(browser->parentWidget()->height())));
                QVERIFY(window.rect().contains(browser->mapTo(&window,browser->rect().bottomRight())));
                QVERIFY2(browser->document()->size().height()<=browser->viewport()->height(),qPrintable(QStringLiteral("case %1 %2: %3 > %4").arg(tested).arg(browser->objectName()).arg(browser->document()->size().height()).arg(browser->viewport()->height())));
                QVERIFY(browser->document()->size().width()<=browser->viewport()->width());
                QCOMPARE(browser->verticalScrollBar()->maximum(),0);QCOMPARE(browser->horizontalScrollBar()->maximum(),0);
            }
        }
    }
    QCOMPARE(tested,42);
    auto animation=annual->findChild<QPropertyAnimation*>();QVERIFY(animation);
    QCOMPARE(animation->state(),QAbstractAnimation::Stopped);
    InternetLaborPanel::ShowResult(workspace,monthly->property("internetLaborOriginalHtml").toString()+annual->property("internetLaborOriginalHtml").toString(),false);
    QCOMPARE(animation->state(),QAbstractAnimation::Running);
    Input(workspace,"month1")->setText(QStringLiteral("12345"));
    QCOMPARE(animation->state(),QAbstractAnimation::Stopped);QVERIFY(annual->toPlainText().isEmpty());
}

void InternetLaborTest::popupCancelReopenAndInlineResult()
{
    UseLocalRules();
    MainWindow window;SmartTaxWorkspace* workspace=nullptr;
    PrepareWindow(&window,&workspace,QSize(1248,828));QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario(QStringLiteral("internet-labor")));

    workspace->findChild<QPushButton*>("internetLaborCalculateAnnual")->click();
    QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->findChild<QLabel*>("smartTaxStatus")->text().contains(QStringLiteral("社保")));
    const QString socialBefore=Input(workspace,"social")->text();
    ConfirmSocial(workspace,true);
    QTRY_VERIFY(!workspace->findChild<SocialContributionDialog*>());
    QCOMPARE(Input(workspace,"social")->text(),socialBefore);
    ConfirmSocial(workspace,false);
    QTRY_VERIFY(!workspace->findChild<SocialContributionDialog*>());
    QVERIFY(!Input(workspace,"social")->text().isEmpty());
    QVERIFY(!Input(workspace,"fund")->text().isEmpty());

    const QString specialBefore=Input(workspace,"special")->text();
    QTimer::singleShot(0,workspace,[workspace](){
        auto dialog=workspace->findChild<DeductionItemsDialog*>();
        if(!dialog)return;
        if(auto selected=dialog->findChild<QCheckBox*>("deduction_education.selected"))selected->toggle();
        dialog->findChild<QPushButton*>("deductionCancel")->click();
    });
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_special")->click();
    QCOMPARE(Input(workspace,"special")->text(),specialBefore);
    ConfirmDeduction(workspace,true);
    QTRY_VERIFY(!workspace->findChild<DeductionItemsDialog*>());
    QVERIFY(!Input(workspace,"special")->text().isEmpty());
    const QString confirmedSpecial=Input(workspace,"special")->text();
    ConfirmDeduction(workspace,false);
    QCOMPARE(Input(workspace,"special")->text(),confirmedSpecial);
    QCOMPARE(workspace->findChild<QComboBox*>("smartTaxInput_employed")->currentData().toInt(),0);
    QCOMPARE(Input(workspace,"month1")->text().toDouble(),10000.0);
    for(int month=1;month<=12;++month)
        Input(workspace,QStringLiteral("month%1").arg(month))->setText(QStringLiteral("70000"));

    workspace->findChild<QPushButton*>("internetLaborCalculateAnnual")->click();
    QTRY_VERIFY(workspace->ResultHtml().contains(QStringLiteral("年度汇算")));
    QTextBrowser* result=workspace->findChild<QTextBrowser*>("internetLaborAnnualResult");QVERIFY(result);
    auto monthly=workspace->findChild<QTextBrowser*>("internetLaborMonthlyResult");QVERIFY(monthly);
    QVERIFY(result->toPlainText().contains(QStringLiteral("最终整体缴税")));
    QVERIFY(result->toPlainText().contains(QStringLiteral("汇算清缴")));
    QVERIFY(monthly->toPlainText().contains(QStringLiteral("12 月")));
    QVERIFY(monthly->toPlainText().contains(QStringLiteral("1 月")));
    QCOMPARE(result->verticalScrollBar()->maximum(),0);
    QCOMPARE(result->horizontalScrollBar()->maximum(),0);

    QTemporaryDir directory;QVERIFY(directory.isValid());
    QString error;const QString path=directory.filePath(QStringLiteral("internet-labor.html"));
    QVERIFY2(workspace->SaveResult(path,&error),qPrintable(error));
    QFile saved(path);QVERIFY(saved.open(QIODevice::ReadOnly));
    QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
    for(const QSize& size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QTest::qWait(40);
        CaptureApproved(&window,QStringLiteral("result-%1x%2").arg(size.width()).arg(size.height()));
        QCOMPARE(window.size(),size);
        const QPoint bottom=result->mapTo(&window,result->rect().bottomRight());
        QVERIFY2(window.rect().contains(bottom),qPrintable(QStringLiteral("result bottom %1,%2 outside %3x%4")
            .arg(bottom.x()).arg(bottom.y()).arg(size.width()).arg(size.height())));
        QVERIFY(result->document()->size().height()<=result->viewport()->height());
        QVERIFY(result->document()->size().width()<=result->viewport()->width());
    }
    Input(workspace,"month1")->setText(QStringLiteral("20000"));
    QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(result->toPlainText().isEmpty());
    window.resize(1248,828);QTest::qWait(30);
    QVERIFY(result->toPlainText().isEmpty());
}

void InternetLaborTest::abaRestoresInputsAndInvalidatesResults()
{
    MainWindow window;SmartTaxWorkspace* workspace=nullptr;
    PrepareWindow(&window,&workspace,QSize(1360,860));QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario(QStringLiteral("internet-labor")));
    Input(workspace,"month1")->setText(QStringLiteral("35000"));
    QComboBox* employed=workspace->findChild<QComboBox*>("smartTaxInput_employed");QVERIFY(employed);
    employed->setCurrentIndex(employed->findData(1));
    Input(workspace,"salaryAnnual")->setText(QStringLiteral("120000"));
    QVERIFY(workspace->OpenScenario(QStringLiteral("salary")));
    QVERIFY(workspace->OpenScenario(QStringLiteral("monthly-payroll")));
    QVERIFY(workspace->OpenScenario(QStringLiteral("internet-labor")));
    employed=workspace->findChild<QComboBox*>("smartTaxInput_employed");QVERIFY(employed);
    QCOMPARE(workspace->findChildren<QComboBox*>("smartTaxInput_employed").size(),1);
    QCOMPARE(Input(workspace,"month1")->text(),QStringLiteral("35000"));
    QCOMPARE(Input(workspace,"salaryAnnual")->text(),QStringLiteral("120000"));
    QCOMPARE(employed->currentData().toInt(),1);
    QVERIFY(workspace->ResultHtml().isEmpty());
    QCOMPARE(workspace->findChild<QComboBox*>("smartTaxUnit")->currentIndex(),0);
    QTest::qWait(30);
    QVERIFY(workspace->findChild<QSplitter*>("smartTaxBodySplitter")->isVisible());
}

class TestWatchdog : public QThread
{
public:
    void Finish() {m_mutex.lock();m_finished=true;m_wake.wakeAll();m_mutex.unlock();wait();}
protected:
    void run() override {
        m_mutex.lock();
        if(!m_finished && !m_wake.wait(&m_mutex,60000) && !m_finished)std::_Exit(124);
        m_mutex.unlock();
    }
private:
    QMutex m_mutex;QWaitCondition m_wake;bool m_finished=false;
};

int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc,argv);
    app.setStyle("Fusion");
    app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(QStringLiteral(":/styles/styles.qss"));
    if(!style.open(QIODevice::ReadOnly))return 2;
    app.setStyleSheet(QString::fromUtf8(style.readAll()));
    TestWatchdog watchdog;watchdog.start();
    InternetLaborTest test;
    const int result=QTest::qExec(&test,argc,argv);
    watchdog.Finish();return result;
}
#include "internet-labor-test.moc"
