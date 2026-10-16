#include <QtTest>
#include <QTextDocument>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include "taxburdenpanel.h"
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include <QLineEdit>
#include <QComboBox>
#include <QScrollBar>
#include <QTextBrowser>
#include <QToolButton>
#include <QDir>
#include <QApplication>
#include <QTimer>
#include <QDialogButtonBox>
#include <QButtonGroup>
#include <QStyleOptionFrame>
#include <QStyleOptionComboBox>

class TaxBurdenPanelTest : public QObject {
    Q_OBJECT
private slots:
    void originalParagraphs();
    void originalOracle();
    void pageLifecycle();
    void helpResources();
    void industryReferenceInteraction();
};

void TaxBurdenPanelTest::industryReferenceInteraction()
{
    const QVector<TaxBurdenUi::IndustryRate> rates=TaxBurdenUi::IndustryRates();
    QCOMPARE(rates.size(),20);
    QCOMPARE(rates.at(7).industry,QStringLiteral("医药制造业"));
    QCOMPARE(rates.at(7).rate,8.5);
    QCOMPARE(rates.at(0).rate,3.5);
    QCOMPARE(rates.at(8).rate,12.5);

    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("vat-sales"));
    auto burden=workspace->findChild<QLineEdit*>("smartTaxInput_burden");QVERIFY(burden);
    auto reference=workspace->findChild<QToolButton*>("taxBurdenIndustryReference");QVERIFY(reference && reference->isEnabled());
    burden->setText("3");
    const QString captures=QString::fromLocal8Bit(qgetenv("SYY_TAX_BURDEN_CAPTURE"));
    if(!captures.isEmpty())QVERIFY(QDir().mkpath(captures));

    QTimer::singleShot(200,[captures](){
        auto dialog=qobject_cast<QDialog*>(qApp->activeModalWidget());QVERIFY(dialog);
        auto options=dialog->findChild<QButtonGroup*>("taxBurdenIndustryOptions");QVERIFY(options);options->button(7)->click();
        if(!captures.isEmpty()) {
            QTest::qWait(150);QVERIFY(dialog->isVisible());QVERIFY(dialog->width()>=520 && dialog->height()>300);
            const QPixmap shot=dialog->grab();QVERIFY(!shot.isNull());QVERIFY(shot.save(captures+"/industry-reference-selected.png"));
        }
        auto buttons=dialog->findChild<QDialogButtonBox*>();QVERIFY(buttons);buttons->button(QDialogButtonBox::Ok)->click();
    });
    reference->click();
    QCOMPARE(burden->text(),QStringLiteral("8.5"));
    QCOMPARE(burden->property("taxBurdenIndustryIndex").toInt(),7);
    if(!captures.isEmpty()) {
        QTest::qWait(100);QVERIFY(window.isVisible());
        const QPixmap shot=window.grab();QVERIFY(!shot.isNull());QVERIFY(shot.save(captures+"/industry-reference-applied.png"));
    }

    QTimer::singleShot(200,[captures](){
        auto dialog=qobject_cast<QDialog*>(qApp->activeModalWidget());QVERIFY(dialog);
        auto options=dialog->findChild<QButtonGroup*>("taxBurdenIndustryOptions");QVERIFY(options);QVERIFY(options->button(7)->isChecked());
        if(!captures.isEmpty()) {
            QTest::qWait(150);QVERIFY(dialog->isVisible());QVERIFY(dialog->width()>=520 && dialog->height()>300);
            const QPixmap shot=dialog->grab();QVERIFY(!shot.isNull());QVERIFY(shot.save(captures+"/industry-reference-cancel.png"));
        }
        auto buttons=dialog->findChild<QDialogButtonBox*>();QVERIFY(buttons);buttons->button(QDialogButtonBox::Cancel)->click();
    });
    reference->click();
    QCOMPARE(burden->text(),QStringLiteral("8.5"));
    QVERIFY(workspace->OpenScenario("vat-credit"));
    QVERIFY(workspace->OpenScenario("vat-sales"));
    burden=workspace->findChild<QLineEdit*>("smartTaxInput_burden");QVERIFY(burden);
    QCOMPARE(burden->text(),QStringLiteral("8.5"));
    QCOMPARE(burden->property("taxBurdenIndustryIndex").toInt(),7);
    burden->setText("4");
    QCOMPARE(burden->property("taxBurdenIndustryIndex").toInt(),-1);
}

void TaxBurdenPanelTest::originalParagraphs()
{
    SmartTaxRequest request;
    request.scenarioId="vat-sales";
    request.values={{"credit",100000},{"outputRate",13},{"burden",3}};
    QTextDocument document;
    document.setHtml(TaxBurdenUi::ResultHtml(SmartTaxEngine::Calculate(request),true));
    QCOMPARE(document.toPlainText(),QStringLiteral(
        "当月可开具的增值税发票不含税金额为：1000000.00 元\n"
        "= 100000.00 ÷ (13% - 3.00%)\n"
        "当月可开具的增值税发票价税合计为：1130000.00 元\n"
        "= 1000000.00 × (1 + 13%)"));
    request.scenarioId="vat-credit";request.values.insert("sales",1000000);
    document.setHtml(TaxBurdenUi::ResultHtml(SmartTaxEngine::Calculate(request),false));
    QCOMPARE(document.toPlainText(),QStringLiteral(
        "当月可抵扣的进项税额为：100000.00 元\n= 1000000.00 × (13% - 3.00%)"));
    request.values["burden"]=13;
    QVERIFY(TaxBurdenUi::ResultHtml(SmartTaxEngine::Calculate(request),false).isEmpty());
}

void TaxBurdenPanelTest::originalOracle()
{
    QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json"));
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QJsonArray cases=QJsonDocument::fromJson(file.readAll()).array();
    QMap<QString,int> counts;
    for (const QJsonValue& entry : cases) {
        const QJsonObject test=entry.toObject();
        const QString id=test.value("scenario").toString();
        if(id!="vat-sales" && id!="vat-credit")continue;
        SmartTaxRequest request;request.scenarioId=id;
        const QJsonObject inputs=test.value("input").toObject();
        for(auto it=inputs.begin();it!=inputs.end();++it)request.values.insert(it.key(),it.value().toDouble());
        const SmartTaxResult result=SmartTaxEngine::Calculate(request);
        QVERIFY2(result.ok,qPrintable(result.error));
        const QJsonObject expected=test.value("output").toObject();
        QMap<QString,double> actual;
        for(const SmartTaxRow& row:result.rows)actual.insert(row.id,row.value);
        for(auto it=expected.begin();it!=expected.end();++it) {
            QVERIFY(actual.contains(it.key()));
            const double oracle=it.value().toDouble();
            QVERIFY2(qAbs(actual.value(it.key())-oracle)<=qMax(1e-7,qAbs(oracle)*1e-10),qPrintable(it.key()));
        }
        QCOMPARE(actual.size(),expected.size()+1); // Engine also reports VAT, absent from the original dialog oracle.
        const double sales=id=="vat-sales"?expected.value("sales").toDouble():inputs.value("sales").toDouble();
        QCOMPARE(actual.value("vat"),sales*(inputs.value("burden").toDouble()/100.0));
        QTextDocument document;document.setHtml(TaxBurdenUi::ResultHtml(result,id=="vat-sales"));
        QCOMPARE(document.blockCount(),id=="vat-sales"?4:2);
        QVERIFY(!document.toPlainText().contains(QChar(0x2026)));
        ++counts[id];
    }
    QCOMPARE(counts.value("vat-sales"),108);
    QCOMPARE(counts.value("vat-credit"),108);
}

void TaxBurdenPanelTest::pageLifecycle()
{
    MainWindow window;window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    const QString captures=QString::fromLocal8Bit(qgetenv("SYY_TAX_BURDEN_CAPTURE"));
    if(!captures.isEmpty())QVERIFY(QDir().mkpath(captures));
    const auto verifyHelpLinks=[workspace](){
        const auto calculation=workspace->findChildren<QPushButton*>("taxBurdenCalculationHelp");
        const auto abnormal=workspace->findChildren<QPushButton*>("taxBurdenAbnormalHelp");
        QCOMPARE(calculation.size(),1);QCOMPARE(abnormal.size(),1);
        QVERIFY(calculation.first()->isVisible());QVERIFY(abnormal.first()->isVisible());
        QVERIFY(!calculation.first()->geometry().intersects(abnormal.first()->geometry()));
    };
    const auto verifyInputBounds=[workspace](){
        for(const char* name:{"burden","outputRate","creditBase","credit","sales"}) {
            auto input=workspace->findChild<QWidget*>(QString("smartTaxInput_")+name);
            QVERIFY(input && input->isVisible());
            const QRect visible=input->visibleRegion().boundingRect();
            const QString geometry=QString("%1: widget=%2x%3 visible=%4x%5 parent=%6x%7")
                .arg(name).arg(input->width()).arg(input->height())
                .arg(visible.width()).arg(visible.height())
                .arg(input->parentWidget()->width()).arg(input->parentWidget()->height());
            QVERIFY2(QRegion(input->rect()).subtracted(input->visibleRegion()).isEmpty(),qPrintable(geometry));
            QRect textRect;
            QSize styledSize;
            if(auto edit=qobject_cast<QLineEdit*>(input)) {
                QStyleOptionFrame option;option.initFrom(edit);
                textRect=edit->style()->subElementRect(QStyle::SE_LineEditContents,&option,edit);
                styledSize=edit->style()->sizeFromContents(QStyle::CT_LineEdit,&option,QSize(100,QFontMetrics(edit->font()).height()),edit);
            } else if(auto combo=qobject_cast<QComboBox*>(input)) {
                QStyleOptionComboBox option;option.initFrom(combo);option.editable=false;
                textRect=combo->style()->subControlRect(QStyle::CC_ComboBox,&option,QStyle::SC_ComboBoxEditField,combo);
                styledSize=combo->style()->sizeFromContents(QStyle::CT_ComboBox,&option,QSize(100,QFontMetrics(combo->font()).height()),combo);
            }
            QVERIFY2(styledSize.height()<=input->height(),qPrintable(geometry+QString(" styledHeight=%1").arg(styledSize.height())));
            QVERIFY2(textRect.height()>=QFontMetrics(input->font()).height(),qPrintable(geometry));
        }
    };
    for(const QSize size:{QSize(1248,828),QSize(1360,860)})for(const QString id:{QString("vat-sales"),QString("vat-credit")}) {
        window.resize(size);QVERIFY(workspace->OpenScenario(id));QTest::qWait(50);
        verifyHelpLinks();
        verifyInputBounds();
        for(const char* name:{"burden","outputRate","creditBase","credit","sales"}) {
            auto field=workspace->findChild<QWidget*>(QString("smartTaxInput_")+name);
            QVERIFY(field);field->setFocus();QCoreApplication::processEvents();verifyInputBounds();
        }
        auto input=[workspace](const char* name){return workspace->findChild<QLineEdit*>(QString("smartTaxInput_")+name);};
        QVERIFY(input("credit") && input("sales") && input("burden") && input("creditBase"));
        for(const char* name:{"credit","sales","creditBase"})input(name)->clear();
        if(!captures.isEmpty())QVERIFY(window.grab().save(captures+QString("/%1-empty-%2x%3.png").arg(id).arg(size.width()).arg(size.height())));
        input("credit")->setText("100000.00");input("sales")->setText("1000000.00");input("burden")->setText("3");
        input("creditBase")->setText("987654.32");
        auto rate=workspace->findChild<QComboBox*>("smartTaxInput_outputRate");QVERIFY(rate);
        rate->setCurrentIndex(rate->findData(13));
        auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit && !unit->isVisible());
        unit->setCurrentIndex(1);QCOMPARE(unit->currentIndex(),0);
        QVERIFY(!workspace->findChild<QPushButton*>("smartTaxBack")->isVisible());
        for(auto help:workspace->findChildren<QToolButton*>())if(help->isVisible())QVERIFY(help->text()!="?");
        auto primary=workspace->findChild<QTextBrowser*>("smartTaxResult");
        auto secondary=workspace->findChild<QTextBrowser*>("smartTaxDualResult");QVERIFY(primary && secondary);
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");
        auto other=workspace->findChild<QPushButton*>("smartTaxDualCalculate");QVERIFY(calculate && other);
        calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(!workspace->ResultHtml().isEmpty());const QString saved=workspace->ResultHtml();
        other->click();QTRY_COMPARE(primary->property("revealProgress").toInt(),100);
        QTRY_COMPARE(secondary->property("revealProgress").toInt(),100);
        QCOMPARE(workspace->ResultHtml(),saved);
        auto sales=id=="vat-sales"?primary:secondary;auto credit=id=="vat-credit"?primary:secondary;
        QVERIFY(sales->toPlainText().contains("1130000.00"));QVERIFY(sales->toPlainText().contains(QStringLiteral("× (1 + 13%)")));
        QVERIFY(credit->toPlainText().contains("100000.00"));
        verifyInputBounds();
        QCOMPARE(sales->document()->blockCount(),4);QCOMPARE(credit->document()->blockCount(),2);
        for(auto browser:{sales,credit}) {
            QVERIFY2(browser->document()->size().height()<=browser->viewport()->height(),qPrintable(QString("document %1 viewport %2").arg(browser->document()->size().height()).arg(browser->viewport()->height())));
            QVERIFY(window.rect().contains(QRect(browser->mapTo(&window,QPoint()),browser->size())));
        }
        for(auto area:workspace->findChildren<QAbstractScrollArea*>())if(area->isVisible()) {
            QCOMPARE(area->verticalScrollBar()->maximum(),0);QCOMPARE(area->horizontalScrollBar()->maximum(),0);
        }
        QVERIFY(!workspace->findChild<QPushButton*>("smartTaxOpenReport")->isVisible());
        QVERIFY(!workspace->findChild<QPushButton*>("smartTaxDualOpenReport")->isVisible());
        if(!captures.isEmpty())QVERIFY(window.grab().save(captures+QString("/%1-%2x%3.png").arg(id).arg(size.width()).arg(size.height())));
        workspace->findChild<QPushButton*>("smartTaxClearResult")->click();
        QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(!secondary->toPlainText().isEmpty());
        input("burden")->setText("13");other->click();
        QVERIFY(!secondary->toPlainText().contains("100000.00"));
        input("burden")->setText("3");calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(!workspace->ResultHtml().isEmpty());
        input("burden")->setText("13");calculate->click();
        QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(workspace->ResultHtml().isEmpty());
        for(auto area:workspace->findChildren<QAbstractScrollArea*>())if(area->isVisible())
            QCOMPARE(area->verticalScrollBar()->maximum(),0);
        verifyInputBounds();
        if(!captures.isEmpty() && id=="vat-sales")QVERIFY(window.grab().save(captures+QString("/error-%1x%2.png").arg(size.width()).arg(size.height())));
        input("burden")->setText("3");calculate->click();input("credit")->setText("100001.00");
        QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);QVERIFY(workspace->ResultHtml().isEmpty());
        input("credit")->setText("100000.00");
        QVERIFY(workspace->OpenScenario("salary"));
        QVERIFY(workspace->OpenScenario(id));QTest::qWait(30);
        verifyHelpLinks();
        verifyInputBounds();
        QCOMPARE(input("creditBase")->text(),QString("987654.32"));
        QCOMPARE(input("credit")->text(),QString("100000.00"));
        QCOMPARE(input("sales")->text(),QString("1000000.00"));
        QVERIFY(workspace->ResultHtml().isEmpty());
    }
}

void TaxBurdenPanelTest::helpResources()
{
    const QString directory=QString::fromLocal8Bit(qgetenv("SYY_TAX_BURDEN_HELP_PATH"));
    QVERIFY2(!directory.isEmpty(),"Set SYY_TAX_BURDEN_HELP_PATH to the restored original resources");
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace && workspace->OpenScenario("vat-sales"));
    const QString captures=QString::fromLocal8Bit(qgetenv("SYY_TAX_BURDEN_CAPTURE"));
    for(bool abnormal:{false,true}) {
        for(int reopen=0;reopen<2;++reopen) {
            bool ready=false,playing=false,closed=false,saved=true;
            bool observing=false;
            QTimer watcher;watcher.setInterval(10);
            QTimer deadline;deadline.setSingleShot(true);
            QObject::connect(&watcher,&QTimer::timeout,[&](){
                auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());
                if(!dialog)return;
                ready=dialog->property("animationReady").toBool();
                auto movie=dialog->findChild<QMovie*>("taxBurdenHelpMovie");
                if(!movie || movie->state()!=QMovie::Running)return;
                const auto finish=[&,movie,dialog](int frame){
                    const int target=captures.isEmpty()?1:movie->frameCount()-1;
                    if(closed || frame<target)return;
                    playing=true;
                    if(reopen==0 && !captures.isEmpty())
                        saved=ready && dialog->grab().save(captures+(abnormal?"/help-abnormal.png":"/help-calculation.png"));
                    closed=true;watcher.stop();deadline.stop();dialog->accept();
                };
                if(!observing && !captures.isEmpty()) {
                    observing=true;
                    QObject::connect(movie,&QMovie::frameChanged,dialog,[finish](int frame){finish(frame);});
                }
                finish(movie->currentFrameNumber());
            });
            QObject::connect(&deadline,&QTimer::timeout,[&](){
                if(auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget())) {closed=true;dialog->reject();}
            });
            watcher.start();deadline.start(10000);
            workspace->findChild<QPushButton*>(abnormal?"taxBurdenAbnormalHelp":"taxBurdenCalculationHelp")->click();
            watcher.stop();deadline.stop();
            QVERIFY(ready && playing && closed && saved);
            QVERIFY(!QApplication::activeModalWidget());
        }
    }
}

int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    TaxBurdenPanelTest test;return QTest::qExec(&test,argc,argv);
}
#include "tax-burden-panel-test.moc"
