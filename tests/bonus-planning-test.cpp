#include "bonusplanningpanel.h"
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include <QtTest>
#include <QApplication>
#include <QCheckBox>
#include <QJsonDocument>
#include <QMessageBox>
#include <QListWidget>
#include <QScrollArea>
#include <QJsonArray>
#include <QTemporaryDir>
#include <QTextDocumentFragment>
#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {
QVariantMap Example()
{
    return {{"salary","100000"},{"bonus","1000000"},{"months",12},{"social","2486.77"},
        {"fund","2396.88"},{"special","444"},{"salaryFloor",0},{"minimumSalary","0"},{"_unit",0}};
}
QVariantMap MinimumWindowExample()
{
    return {{"salary","70000"},{"bonus","200"},{"months",12},{"social","792.33"},
        {"fund","188.30"},{"special","3500"},{"salaryFloor",1},{"minimumSalary","2120"},{"_unit",0}};
}
QString Plain(const SmartTaxResult& result) {return QTextDocumentFragment::fromHtml(result.detailHtml).toPlainText();}
QLineEdit* Input(QWidget& panel,const char* name) {return panel.findChild<QLineEdit*>("smartTaxInput_"+QString::fromLatin1(name));}
bool VisibleThroughAncestors(QWidget* child,QWidget* window)
{
    if(!child->isVisible())return false;
    for(QWidget* ancestor=child->parentWidget();ancestor;ancestor=ancestor->parentWidget()) {
        if(!ancestor->rect().contains(QRect(child->mapTo(ancestor,QPoint()),child->size())))return false;
        if(ancestor==window)return true;
    }
    return false;
}
}

class BonusPlanningTest : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase()
    {
        qputenv("SYY_MINIMUM_WAGE_DATA",QFile::encodeName(QFINDTESTDATA("../app/minimum-wage/regions.json")));
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
        qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(QFINDTESTDATA("../app/deduction-items/rules.json")));
        qputenv("SYY_REDUCE_MOTION","1");
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));
        qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
    }
    void minimumWageSelectionAndFailure()
    {
        MinimumWageCatalog catalog;QString error;QVERIFY2(catalog.Load(&error),qPrintable(error));
        QCOMPARE(catalog.regions.size(),32);QCOMPARE(catalog.recordedOn,QString("2026-10-12"));
        QCOMPARE(catalog.regions.at(5).name,QString::fromUtf8("辽宁"));QCOMPARE(catalog.regions.at(5).FirstTier(),2100.0);
        MinimumWageDialog dialog(catalog.Select(5));dialog.show();QTest::qWait(10);
        auto table=dialog.findChild<QTableWidget*>("minimumWageRegions");QVERIFY(table);
        table->setCurrentCell(5,2);table->selectRow(5);
        dialog.findChild<QPushButton*>("minimumWageConfirm")->click();
        QCOMPARE(dialog.result(),int(QDialog::Accepted));QCOMPARE(dialog.Selection().yuan,2100.0);
        QVERIFY(MinimumWageCatalog::IsCurrent(dialog.Selection(),&error));
        const QByteArray path=qgetenv("SYY_MINIMUM_WAGE_DATA");
        QTemporaryDir temp;QVERIFY(temp.isValid());const QString bad=temp.path()+"/regions.json";
        qputenv("SYY_MINIMUM_WAGE_DATA",QFile::encodeName(bad));
        QVERIFY(!catalog.Load(&error));QVERIFY(catalog.regions.isEmpty());
        MinimumWageDialog missingDialog{MinimumWageSelection()};
        QVERIFY(!missingDialog.findChild<QPushButton*>("minimumWageConfirm")->isEnabled());
        QFile file(bad);QVERIFY(file.open(QIODevice::WriteOnly));file.write("{\"schema_version\":1}");file.close();
        QVERIFY(!catalog.Load(&error));QVERIFY(!MinimumWageCatalog::IsCurrent(dialog.Selection(),&error));
        qputenv("SYY_MINIMUM_WAGE_DATA",path);
    }
    void resultAndInputLifecycle()
    {
        BonusPlanningState state;BonusPlanningPanel panel(state,SmartTaxRequest::Yuan);panel.resize(920,650);panel.show();
        int completed=0;panel.completed=[&completed](const SmartTaxResult&){++completed;};panel.Restore(Example());panel.Calculate();
        QTRY_COMPARE(completed,1);const auto original=panel.LastResult();QVERIFY(original.ok);
        const QString text=Plain(original);
        for(const char* value:{"440000.00","660000.00","648900.69","29.50%","1492495.51","88250.00","340000.00","56666.67"})
            QVERIFY2(text.contains(value),qPrintable(QString::fromLatin1(value)+" absent: "+text));
        auto browser=panel.findChild<QTextBrowser*>("bonusResult");QVERIFY(browser);
        QTRY_VERIFY(browser->document()->size().height()<=browser->viewport()->height());
        QVERIFY(!browser->verticalScrollBar()->isVisible());QVERIFY(!browser->horizontalScrollBar()->isVisible());
        QVERIFY(browser->toPlainText().contains(QString::fromUtf8("为避免月工资波动过大")));
        Input(panel,"salary")->setText("100001");QVERIFY(!panel.LastResult().ok);QVERIFY(browser->toPlainText().isEmpty());
        panel.Restore(Example());QVERIFY(panel.SetUnit(SmartTaxRequest::TenThousandYuan));panel.Calculate();
        QTRY_COMPARE(completed,2);QCOMPARE(Plain(panel.LastResult()),text);
        const auto draft=panel.Draft();QCOMPARE(draft.value("salary").toString(),QString("10.000000"));
        QVERIFY(panel.SetUnit(SmartTaxRequest::Yuan));
        QCOMPARE(panel.Draft().value("_unit").toInt(),0);
        Input(panel,"salary")->setText("invalid");QVERIFY(!panel.SetUnit(SmartTaxRequest::TenThousandYuan));
        QCOMPARE(Input(panel,"bonus")->text(),QString("1000000.00"));
        Input(panel,"salary")->setText("12.345");QVERIFY(!panel.SetUnit(SmartTaxRequest::TenThousandYuan));
    }
    void floorModesAndCancel()
    {
        BonusPlanningState state;BonusPlanningPanel panel(state,SmartTaxRequest::Yuan);panel.show();panel.Restore(Example());
        auto mode=panel.findChild<QComboBox*>("smartTaxInput_salaryFloor");auto custom=panel.findChild<QLineEdit*>("bonusCustomMinimum");
        QTimer::singleShot(0,[](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);dialog->reject();});
        panel.findChild<QRadioButton*>("bonusSalaryFloor_1")->click();QCOMPARE(mode->currentIndex(),0);QVERIFY(state.minimum.regionId.isEmpty());
        QTimer::singleShot(0,[](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
            auto table=dialog->findChild<QTableWidget*>("minimumWageRegions");QVERIFY(table);table->setCurrentCell(5,1);table->selectRow(5);
            dialog->findChild<QPushButton*>("minimumWageConfirm")->click();});
        panel.findChild<QRadioButton*>("bonusSalaryFloor_1")->click();QCOMPARE(mode->currentIndex(),1);
        QCOMPARE(Input(panel,"minimumSalary")->text(),QString("2100.00"));
        QVERIFY(panel.findChild<QRadioButton*>("bonusSalaryFloor_1")->text().contains("2100"));
        QVERIFY(panel.findChild<QToolButton*>("bonusMinimumWageEdit")->isVisible());
        panel.findChild<QRadioButton*>("bonusSalaryFloor_2")->click();QVERIFY(!custom->isReadOnly());custom->setText("3000");
        QCOMPARE(Input(panel,"minimumSalary")->text(),QString("3000"));
        panel.findChild<QRadioButton*>("bonusSalaryFloor_0")->click();QVERIFY(custom->isReadOnly());
        QVERIFY(!panel.findChild<QToolButton*>("bonusMinimumWageEdit")->isVisible());
        panel.findChild<QRadioButton*>("bonusSalaryFloor_2")->click();QCOMPARE(Input(panel,"minimumSalary")->text(),QString("3000"));
        panel.Calculate();Input(panel,"bonus")->setText("1000001");QTest::qWait(50);QVERIFY(!panel.LastResult().ok);
    }
    void deductionAndSocialDialogs()
    {
        BonusPlanningState state;BonusPlanningPanel panel(state,SmartTaxRequest::Yuan);panel.Restore(Example());panel.show();
        const auto draft=panel.Draft();
        for(const char* action:{"bonusSocialEdit","bonusDeductionEdit"}) {
            QTimer::singleShot(0,[](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);dialog->reject();});
            panel.findChild<QToolButton*>(action)->click();QCOMPARE(panel.Draft(),draft);
        }
        QTimer::singleShot(0,[](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
            dialog->findChild<QPushButton*>("socialRegion_0")->click();dialog->findChild<QPushButton*>("socialConfirm")->click();});
        panel.findChild<QToolButton*>("bonusSocialEdit")->click();QVERIFY(state.social.IsValid());
        const auto amounts=SocialContribution::Calculate(state.social,0);
        QCOMPARE(Input(panel,"social")->text().toDouble(),amounts.employeeSocial/100.0);
        QCOMPARE(Input(panel,"fund")->text().toDouble(),amounts.employeeHousing/100.0);
        QTimer::singleShot(0,[](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
            auto confirm=dialog->findChild<QPushButton*>("deductionConfirm");QVERIFY(confirm);
            QTimer::singleShot(0,[](){auto review=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());QVERIFY(review);review->button(QMessageBox::Yes)->click();});
            confirm->click();
            if(dialog->isVisible())dialog->reject();});
        panel.findChild<QToolButton*>("bonusDeductionEdit")->click();QVERIFY(state.deductions.confirmed);
        QCOMPARE(Input(panel,"special")->text().toDouble(),state.deductions.result.monthlySpecialCents/100.0);
        Input(panel,"special")->setText("444");QVERIFY(!state.deductions.confirmed);
    }
    void emptyNegativeAndPermission()
    {
        BonusPlanningState state;BonusPlanningPanel panel(state,SmartTaxRequest::Yuan);panel.show();
        panel.Calculate();QVERIFY(panel.findChild<QLabel*>("bonusError")->isVisible());
        auto draft=Example();draft["social"]=QString();draft["fund"]=QString();draft["special"]=QString();
        panel.Restore(draft);panel.Calculate();QTRY_VERIFY(panel.LastResult().ok);
        Input(panel,"social")->setText("-1");panel.Calculate();QVERIFY(!panel.LastResult().ok);
        panel.Restore(Example());panel.allowed=[](){return false;};panel.Calculate();QVERIFY(!panel.LastResult().ok);
    }
    void inputAlignment()
    {
        for(const QSize size:{QSize(920,650),QSize(1032,690)}) {
            BonusPlanningState state;BonusPlanningPanel panel(state,SmartTaxRequest::Yuan);panel.resize(size);panel.show();QTest::qWait(10);
            const int right=Input(panel,"salary")->mapTo(&panel,QPoint(Input(panel,"salary")->width(),0)).x();
            for(const char* id:{"bonus","social","fund","special"})
                QCOMPARE(Input(panel,id)->mapTo(&panel,QPoint(Input(panel,id)->width(),0)).x(),right);
            auto months=panel.findChild<QComboBox*>("smartTaxInput_months");QCOMPARE(months->mapTo(&panel,QPoint(months->width(),0)).x(),right);
        }
    }
    void modesMonthsAndDraftRestore()
    {
        MinimumWageCatalog catalog;QVERIFY(catalog.Load());BonusPlanningState state;state.minimum=catalog.Select(5);
        for(int floor=0;floor<3;++floor)for(int months:{1,6,12}) {
            auto draft=Example();draft["salaryFloor"]=floor;draft["months"]=months;draft["_custom"]="2500";
            BonusPlanningPanel panel(state,SmartTaxRequest::Yuan);panel.Restore(draft);panel.Calculate();QTRY_VERIFY(panel.LastResult().ok);
            SmartTaxRequest oracle;oracle.scenarioId="bonus-planning";oracle.values=panel.LastResult().inputsInYuan;
            const auto expected=SmartTaxEngine::Calculate(oracle);QVERIFY(expected.ok);QCOMPARE(Plain(panel.LastResult()),Plain(expected));
            BonusPlanningPanel restored(state,SmartTaxRequest::Yuan);restored.Restore(panel.Draft());
            QCOMPARE(restored.Draft(),panel.Draft());
        }
    }
    void mainWindowSwitchDraftUnitAndExports()
    {
        MainWindow window;window.resize(1248,828);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);QVERIFY(workspace->OpenScenario("bonus-planning"));
        auto panel=static_cast<BonusPlanningPanel*>(workspace->findChild<QWidget*>("bonusPlanningPanel"));QVERIFY(panel);
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
        QTRY_VERIFY(calculate->isVisible());
        auto scroll=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(scroll);
        QTRY_VERIFY(scroll->viewport()->mapTo(workspace,QPoint(0,scroll->viewport()->height())).y()<=calculate->mapTo(workspace,QPoint()).y());
        QCOMPARE(scroll->verticalScrollBar()->maximum(),0);
        panel->Restore(Example());QVERIFY(QMetaObject::invokeMethod(workspace,"Calculate",Qt::DirectConnection));
        QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
        auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
            window.resize(size);QTest::qWait(50);
            for(auto link:panel->findChildren<QPushButton*>("bonusArticleLink"))
                QTRY_VERIFY(link->mapTo(outer->viewport(),QPoint(0,link->height())).y()<=outer->viewport()->height());
        }
        QTemporaryDir temp;QString error;QVERIFY(workspace->SaveResult(temp.path()+"/result.html",&error));
        QVERIFY(workspace->ResultHtml().contains("88250.00"));
        auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);unit->setCurrentIndex(1);
        QCOMPARE(Input(*workspace,"salary")->text(),QString("10.000000"));QVERIFY(workspace->ResultHtml().isEmpty());
        const QVariantMap draft=panel->Draft();
        for(const char* id:{"salary","annual-planning","batch-planning"}) {
            QVERIFY(workspace->OpenScenario(id));QTest::qWait(10);
            QVERIFY(!workspace->findChild<QWidget*>("bonusPlanningPanel"));
            if(QString::fromLatin1(id)=="salary") {
                auto salary=workspace->findChild<QWidget*>("salaryMeasurementPanel");
                QTRY_VERIFY(salary && salary->isVisible());
                QVERIFY(salary->findChild<QPushButton*>("salaryCalculateWage")->isVisible());
            } else {
                QTRY_VERIFY(workspace->findChild<QScrollArea*>("smartTaxFormScroll")->isVisible());
                if(QString::fromLatin1(id)!="batch-planning")QVERIFY(workspace->findChild<QPushButton*>("primaryButton")->isVisible());
            }
            QVERIFY(workspace->OpenScenario("bonus-planning"));
            panel=static_cast<BonusPlanningPanel*>(workspace->findChild<QWidget*>("bonusPlanningPanel"));QVERIFY(panel);
            QCOMPARE(panel->Draft(),draft);QVERIFY(workspace->ResultHtml().isEmpty());
        }
        QTimer::singleShot(0,[](){auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());QVERIFY(box);box->button(QMessageBox::Yes)->click();});
        QVERIFY(QMetaObject::invokeMethod(workspace,"Reset",Qt::DirectConnection));
        QCOMPARE(Input(*workspace,"salary")->text(),QString());
        panel=static_cast<BonusPlanningPanel*>(workspace->findChild<QWidget*>("bonusPlanningPanel"));panel->Restore(Example());panel->Calculate();
        QVERIFY(workspace->OpenScenario("salary"));QTest::qWait(50);QVERIFY(workspace->ResultHtml().isEmpty());
    }
    void mainWindowPermissionAndSnapshotRestore()
    {
        WorkAuthorization authorization;authorization.Grant({"smart-tax","tax-library"},60000);
        MainWindow window(nullptr,&authorization);window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("bonus-planning"));
        auto panel=static_cast<BonusPlanningPanel*>(workspace->findChild<QWidget*>("bonusPlanningPanel"));panel->Restore(Example());
        QTimer::singleShot(0,[](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
            dialog->findChild<QPushButton*>("socialRegion_1")->click();dialog->findChild<QPushButton*>("socialConfirm")->click();});
        panel->findChild<QToolButton*>("bonusSocialEdit")->click();
        const QVariantMap draft=panel->Draft();
        QVERIFY(workspace->OpenScenario("annual-planning"));QVERIFY(workspace->OpenScenario("bonus-planning"));
        panel=static_cast<BonusPlanningPanel*>(workspace->findChild<QWidget*>("bonusPlanningPanel"));QCOMPARE(panel->Draft(),draft);
        bool restored=false;
        QTimer::singleShot(0,[&restored](){auto dialog=qobject_cast<SocialContributionDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
            restored=dialog->Selection().IsValid();dialog->reject();});
        panel->findChild<QToolButton*>("bonusSocialEdit")->click();QVERIFY(restored);QCOMPARE(panel->Draft(),draft);
        panel->Calculate();authorization.Deny();QTest::qWait(80);QVERIFY(workspace->ResultHtml().isEmpty());
        panel->Calculate();QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(panel->findChild<QLabel*>("bonusError")->isVisible());
    }
    void mainWindowExitToMultiSourceGeometry()
    {
        MainWindow window;window.resize(1248,828);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        for(const char* previous:{"salary","bonus-planning"}) {
            QVERIFY(workspace->OpenScenario(previous));QTest::qWait(30);
            QVERIFY(workspace->OpenScenario("multi-source-income"));QTest::qWait(50);
            auto fields=workspace->findChild<QWidget*>("smartTaxMultiSourceFields");QVERIFY(fields);
            auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
            auto scroll=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(scroll);
            QTRY_VERIFY(fields->mapTo(workspace,QPoint(0,fields->height())).y()<=calculate->mapTo(workspace,QPoint()).y());
            QCOMPARE(scroll->verticalScrollBar()->maximum(),0);
        }
    }
    void minimumNativeWindowKeepsWholePage_data()
    {
        QTest::addColumn<int>("heightLoss");
        QTest::newRow("observed-client")<<0;
        QTest::newRow("extra-height-loss39")<<39;
    }
    void minimumNativeWindowKeepsWholePage()
    {
        QFETCH(int,heightLoss);
        MainWindow window;window.show();
        // Exercise the user-observed client area even when the test desktop
        // can satisfy the larger nominal Qt minimum. Production limits stay intact.
        window.setMinimumSize(0,0);
#ifdef Q_OS_WIN
        QVERIFY(::SetWindowPos(reinterpret_cast<HWND>(window.winId()),nullptr,0,0,1248,828,
            SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE));
#else
        window.resize(1232,789);
#endif
        QTest::qWait(50);
        QCOMPARE(window.size(),QSize(1232,789));
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("bonus-planning"));
        auto panel=static_cast<BonusPlanningPanel*>(workspace->findChild<QWidget*>("bonusPlanningPanel"));QVERIFY(panel);
        MinimumWageCatalog catalog;QVERIFY(catalog.Load());
        QTimer::singleShot(0,[](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
            auto table=dialog->findChild<QTableWidget*>("minimumWageRegions");table->setCurrentCell(6,0);table->selectRow(6);
            dialog->findChild<QPushButton*>("minimumWageConfirm")->click();});
        panel->findChild<QRadioButton*>("bonusSalaryFloor_1")->click();
        panel->Restore(MinimumWindowExample());panel->Calculate();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
        QTest::qWait(50);
        qInfo()<<"MINIMUM_BONUS_VIEWPORT"<<window.size()<<window.frameGeometry().size();
        auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
        auto browser=panel->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(browser);
        QVERIFY(browser->toPlainText().contains(QString::fromUtf8("为当地最低工资取整")));
        for(const char* value:{"2150.00","68050.00","151189.73","17.99%","677242.71","17077.62","67850.00","11308.33"})
            QVERIFY2(browser->toPlainText().contains(value),value);
        QTRY_VERIFY(browser->document()->size().height()<=browser->viewport()->height());
        // Keep the unrelated sidebar's minimum intact and simulate 39px less
        // usable module height. The nominal frame alone is not a fit check.
        const int observedViewportHeight=outer->height();
        {
            outer->setFixedHeight(observedViewportHeight-heightLoss);QTest::qWait(50);
            QCOMPARE(outer->height(),observedViewportHeight-heightLoss);
            auto fits=[&](){
                for(auto link:panel->findChildren<QPushButton*>("bonusArticleLink")) {
                    if(!link->isVisible() || link->mapTo(outer->viewport(),QPoint(0,link->height())).y()>outer->viewport()->height() ||
                       link->mapTo(panel->parentWidget(),QPoint(0,link->height())).y()>panel->parentWidget()->height() ||
                       !VisibleThroughAncestors(link,&window))return false;
                }
                return outer->verticalScrollBar()->maximum()==0 && browser->verticalScrollBar()->maximum()==0 &&
                    browser->horizontalScrollBar()->maximum()==0 && browser->document()->size().height()<=browser->viewport()->height();
            };
            auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);
            for(int floor=0;floor<3;++floor) {
                unit->setCurrentIndex(0);auto draft=MinimumWindowExample();draft["salaryFloor"]=floor;draft["_custom"]="2500";
                panel->Restore(draft);panel->Calculate();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
                const QString oracle=Plain(panel->LastResult());QTRY_VERIFY(fits());
                unit->setCurrentIndex(1);panel->Calculate();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
                QCOMPARE(Plain(panel->LastResult()),oracle);QTRY_VERIFY(fits());
            }
            panel->Invalidate();QTRY_VERIFY(fits());
            Input(*panel,"salary")->clear();panel->Calculate();
            QVERIFY(panel->findChild<QLabel*>("bonusError")->isVisible());QTRY_VERIFY(fits());
        }
    }
    void captureReferenceStates()
    {
        const QString output=QString::fromLocal8Bit(qgetenv("SYY_BONUS_CAPTURE_DIR"));
        if(output.isEmpty())QSKIP("Run explicitly with SYY_BONUS_CAPTURE_DIR for the batched visual round.");
        if(qgetenv("SYY_BONUS_MINIMUM_CAPTURE")=="1") {CaptureMinimumStates(output);return;}
        QVERIFY(QDir().mkpath(output));MainWindow window;window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
            window.resize(size);QVERIFY(workspace->OpenScenario("bonus-planning"));QTest::qWait(100);
            auto panel=static_cast<BonusPlanningPanel*>(workspace->findChild<QWidget*>("bonusPlanningPanel"));QVERIFY(panel);
            auto empty=Example();for(const char* id:{"salary","bonus","social","fund","special"})empty[QLatin1String(id)]=QString();
            panel->Restore(empty);QTest::qWait(30);
            QVERIFY(window.grab().save(output+QString("/bonus-empty-%1.png").arg(size.width())));
            panel->Restore(Example());panel->Calculate();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());QTest::qWait(50);
            const auto browser=panel->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(browser);
            QVERIFY(browser->document()->size().height()<=browser->viewport()->height());
            QVERIFY(window.grab().save(output+QString("/bonus-result-%1.png").arg(size.width())));
            QTimer::singleShot(0,[&output,size](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
                auto table=dialog->findChild<QTableWidget*>("minimumWageRegions");table->setCurrentCell(5,0);table->selectRow(5);
                if(size.width()==1248) {
                    QVERIFY(dialog->grab().save(output+"/minimum-wage-dialog.png"));
                    table->scrollToBottom();QApplication::processEvents();
                    QVERIFY(dialog->grab().save(output+"/minimum-wage-dialog-bottom.png"));
                }
                dialog->findChild<QPushButton*>("minimumWageConfirm")->click();});
            auto local=panel->findChild<QRadioButton*>("bonusSalaryFloor_1");const bool needsSelection=local->text().contains(QString::fromUtf8("待选择"));
            local->click();if(!needsSelection)panel->findChild<QToolButton*>("bonusMinimumWageEdit")->click();QTest::qWait(30);
            QVERIFY(window.grab().save(output+QString("/bonus-local-minimum-%1.png").arg(size.width())));
            panel->findChild<QRadioButton*>("bonusSalaryFloor_2")->click();QTest::qWait(30);
            QVERIFY(window.grab().save(output+QString("/bonus-custom-%1.png").arg(size.width())));
            if(size.width()==1248)for(const char* action:{"bonusSocialEdit","bonusDeductionEdit"}) {
                const QString name=QString::fromLatin1(action);
                QTimer::singleShot(0,[output,name](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
                    QVERIFY(dialog->grab().save(output+"/"+name+".png"));dialog->reject();});
                panel->findChild<QToolButton*>(action)->click();
            }
            QVERIFY(workspace->OpenScenario("salary"));
        }
    }
private:
    void CaptureMinimumStates(const QString& output)
    {
        QVERIFY(!QDir(output).exists());QVERIFY(QDir().mkpath(output));
        MainWindow window;window.setMinimumSize(0,0);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
        QJsonArray evidence;
        const QStringList contexts={"native-frame-1248x828","client-1232x789-guard39","client-1248x828","client-1360x860"};
        for(int index=0;index<contexts.size();++index) {
            outer->setMinimumHeight(0);outer->setMaximumHeight(QWIDGETSIZE_MAX);
            const QSize size=index<2?QSize(1232,789):index==2?QSize(1248,828):QSize(1360,860);
            window.resize(size);QTest::qWait(30);
#ifdef Q_OS_WIN
            if(index==0)QVERIFY(::SetWindowPos(reinterpret_cast<HWND>(window.winId()),nullptr,0,0,1248,828,
                SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE));
#endif
            QTest::qWait(50);QCOMPARE(window.size(),size);
            if(index==1)outer->setFixedHeight(outer->height()-39);
            QVERIFY(workspace->OpenScenario("bonus-planning"));QTest::qWait(50);
            auto panel=static_cast<BonusPlanningPanel*>(workspace->findChild<QWidget*>("bonusPlanningPanel"));QVERIFY(panel);
            auto local=panel->findChild<QRadioButton*>("bonusSalaryFloor_1");const bool needsSelection=local->text().contains(QString::fromUtf8("待选择"));
            QTimer::singleShot(0,[](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
                auto table=dialog->findChild<QTableWidget*>("minimumWageRegions");table->setCurrentCell(6,0);table->selectRow(6);
                dialog->findChild<QPushButton*>("minimumWageConfirm")->click();});
            local->click();if(!needsSelection)panel->findChild<QToolButton*>("bonusMinimumWageEdit")->click();
            auto empty=Example();for(const char* id:{"salary","bonus","social","fund","special"})empty[QLatin1String(id)]=QString();
            const QList<QPair<QString,QVariantMap>> states={{"empty",empty},{"original-result",Example()},
                {"user-regional-result",MinimumWindowExample()},{"custom-result",[&](){auto custom=MinimumWindowExample();custom["salaryFloor"]=2;custom["_custom"]="2500";return custom;}()}};
            for(const auto& state:states) {
                panel->Restore(state.second);
                if(state.first!="empty") {panel->Calculate();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());}
                QTest::qWait(60);
                auto browser=panel->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(browser);
                QVERIFY(browser->document()->size().height()<=browser->viewport()->height());
                QCOMPARE(outer->verticalScrollBar()->maximum(),0);
                int bottom=0;
                for(auto link:panel->findChildren<QPushButton*>("bonusArticleLink")) {
                    bottom=qMax(bottom,link->mapTo(outer->viewport(),QPoint(0,link->height())).y());
                    QVERIFY(bottom<=outer->viewport()->height());
                    QVERIFY(link->mapTo(panel->parentWidget(),QPoint(0,link->height())).y()<=panel->parentWidget()->height());
                    QVERIFY(VisibleThroughAncestors(link,&window));
                }
                const QString name=contexts[index]+"-"+state.first+".png";
                QVERIFY(window.grab().save(output+"/"+name));
                QJsonObject row;row["capture"]=name;row["clientWidth"]=window.width();row["clientHeight"]=window.height();
                row["frameWidth"]=window.frameGeometry().width();row["frameHeight"]=window.frameGeometry().height();
                row["moduleViewportHeight"]=outer->viewport()->height();row["footerBottom"]=bottom;
                row["footerClearance"]=outer->viewport()->height()-bottom;row["resultDocumentHeight"]=browser->document()->size().height();
                row["resultViewportHeight"]=browser->viewport()->height();evidence.append(row);
            }
            QVERIFY(workspace->OpenScenario("salary"));
        }
        QFile receipt(output+"/geometry.json");QVERIFY(receipt.open(QIODevice::WriteOnly));
        receipt.write(QJsonDocument(evidence).toJson());
    }
};
int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    BonusPlanningTest test;return QTest::qExec(&test,argc,argv);
}
#include "bonus-planning-test.moc"
