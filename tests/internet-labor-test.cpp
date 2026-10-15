#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "internetlaborpanel.h"
#include "dialogs/deductionitemsdialog.h"
#include "dialogs/socialcontributiondialog.h"

#include <QApplication>
#include <QComboBox>
#include <QCheckBox>
#include <QFile>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QSplitter>
#include <QTextBrowser>
#include <QTemporaryDir>
#include <QToolButton>
#include <QTest>
#include <QTimer>

namespace {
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
        }
        QTimer::singleShot(0,dialog,[dialog](){
            QMessageBox* box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
            if(box && box->button(QMessageBox::Yes))box->done(QMessageBox::Yes);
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
    void originalMonthlyTableFitsInlineWidth();
    void pageLayoutAndFixedYuan();
    void popupCancelReopenAndInlineResult();
    void abaRestoresInputsAndInvalidatesResults();
};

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

void InternetLaborTest::popupCancelReopenAndInlineResult()
{
    UseLocalRules();
    MainWindow window;SmartTaxWorkspace* workspace=nullptr;
    PrepareWindow(&window,&workspace,QSize(1248,828));QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario(QStringLiteral("internet-labor")));

    ConfirmSocial(workspace,true);
    QTRY_VERIFY(!workspace->findChild<SocialContributionDialog*>());
    ConfirmSocial(workspace,false);
    QTRY_VERIFY(!workspace->findChild<SocialContributionDialog*>());
    QVERIFY(!Input(workspace,"social")->text().isEmpty());
    QVERIFY(!Input(workspace,"fund")->text().isEmpty());

    ConfirmDeduction(workspace,true);
    QTRY_VERIFY(!workspace->findChild<DeductionItemsDialog*>());
    QVERIFY(!Input(workspace,"special")->text().isEmpty());
    QCOMPARE(workspace->findChild<QComboBox*>("smartTaxInput_employed")->currentData().toInt(),0);
    QCOMPARE(Input(workspace,"month1")->text().toDouble(),10000.0);
    for(int month=1;month<=12;++month)
        Input(workspace,QStringLiteral("month%1").arg(month))->setText(QStringLiteral("10000"));

    workspace->findChild<QPushButton*>("primaryButton")->click();
    QTRY_VERIFY(workspace->ResultHtml().contains(QStringLiteral("年度汇算")));
    QTextBrowser* result=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result);
    const QString visible=result->toPlainText();
    QVERIFY(visible.contains(QStringLiteral("原版计算过程与说明")));
    QVERIFY(visible.contains(QStringLiteral("最终整体缴税")));
    QVERIFY(visible.contains(QStringLiteral("12 月")));
    QVERIFY(visible.contains(QStringLiteral("1 月")));
    QVERIFY(visible.contains(QStringLiteral("全年互联网劳务收入")));
    QCOMPARE(result->verticalScrollBar()->maximum(),0);
    QCOMPARE(result->horizontalScrollBar()->maximum(),0);

    QTemporaryDir directory;QVERIFY(directory.isValid());
    QString error;const QString path=directory.filePath(QStringLiteral("internet-labor.html"));
    QVERIFY2(workspace->SaveResult(path,&error),qPrintable(error));
    QFile saved(path);QVERIFY(saved.open(QIODevice::ReadOnly));
    QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
    for(const QSize& size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QTest::qWait(40);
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
    QCOMPARE(Input(workspace,"month1")->text(),QStringLiteral("35000"));
    QCOMPARE(Input(workspace,"salaryAnnual")->text(),QStringLiteral("120000"));
    QCOMPARE(employed->currentData().toInt(),1);
    QVERIFY(workspace->ResultHtml().isEmpty());
    QCOMPARE(workspace->findChild<QComboBox*>("smartTaxUnit")->currentIndex(),0);
    QTest::qWait(30);
    QVERIFY(workspace->findChild<QSplitter*>("smartTaxBodySplitter")->isVisible());
}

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
    InternetLaborTest test;
    return QTest::qExec(&test,argc,argv);
}
#include "internet-labor-test.moc"
