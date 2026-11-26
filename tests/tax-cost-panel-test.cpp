#include <QtTest>
#include "taxcostpanel.h"
#include "smarttaxworkspace.h"
#include "mainwindow.h"

class TaxCostTest:public QObject {
    Q_OBJECT
private slots:
    void originalOracle();
    void originalText();
    void stateAndStaleReply();
    void references();
    void animations();
    void hostAndGeometry();
    void visualEvidence();
    void workspaceAnimations();
};
void TaxCostTest::originalOracle(){
    QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));int count=0;
    for(const auto value:QJsonDocument::fromJson(file.readAll()).array()){
        const auto c=value.toObject();const QString id=c["scenario"].toString();if(!TaxCost::Owns(id))continue;
        ++count;SmartTaxRequest request;request.scenarioId=id;const auto inputs=c["input"].toObject();
        for(auto it=inputs.begin();it!=inputs.end();++it)request.values[it.key()]=it.value().toDouble();
        for(int unit=0;unit<2;++unit){auto current=request;if(unit){current.unit=SmartTaxRequest::TenThousandYuan;current.values["gross"]/=10000;}
            const auto r=SmartTaxEngine::Calculate(current);QVERIFY2(r.ok,qPrintable(r.error));const auto expected=c["output"].toObject();
            for(auto it=expected.begin();it!=expected.end();++it)QVERIFY2(std::abs(TaxCost::Value(r,it.key())-it.value().toDouble())<0.000001,qPrintable(id+" "+it.key()));
            QCOMPARE(TaxCost::Lines(id,r).size(),id=="vat-cost"?5:4);
        }
    }QCOMPARE(count,432);
}
void TaxCostTest::originalText(){
    SmartTaxRequest request;request.scenarioId="vat-cost";request.values={{"gross",113000},{"outputRate",13},{"inputRate",13},{"burden",3}};
    auto r=SmartTaxEngine::Calculate(request);QVERIFY(r.ok);QTextDocument document;document.setHtml(TaxCost::Html(TaxCost::Lines(request.scenarioId,r)));
    QCOMPARE(document.toPlainText(),QStringLiteral("销项税额：13000.00 元 (“=113000.00÷(1+13%)×13%”)\n进项税额：10000.00 元 (“=(113000.00-13000.00)×(13%-3.00%)”)\n应缴增值税税额：3000.00 元 (“=13000.00-10000.00”)\n可抵扣进项成本含税金额：86923.08 元 (“=10000.00×(1+13%)÷13%”)\n成本率：76.92% (“86923.08÷113000.00×100%”)"));
    request.scenarioId="income-cost";request.values["incomeRate"]=25;request.values["burden"]=1;r=SmartTaxEngine::Calculate(request);
    document.setHtml(TaxCost::Html(TaxCost::Lines(request.scenarioId,r)));
    QCOMPARE(document.toPlainText(),QStringLiteral("不含税销售额：100000.00 元 (“=113000.00÷(1+13%)”)\n不含税成本费用：96000.00 元 (“=100000.00×(1-1.00%÷25%)”)\n成本费用含税金额：108480.00 元 (“=96000.00×(1+13%)”)\n成本率：96.00% (“108480.00÷113000.00×100%”)"));
    request.values["gross"]=0;r=SmartTaxEngine::Calculate(request);QVERIFY(r.ok);QVERIFY(TaxCost::Lines(request.scenarioId,r).last().contains(QStringLiteral("无法计算")));
    request.values["gross"]=-1;QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.values["gross"]=113000;request.values["burden"]=25;QVERIFY(SmartTaxEngine::Calculate(request).ok);
    request.values["burden"]=25.01;QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.scenarioId="vat-cost";request.values.remove("incomeRate");request.values["burden"]=13;QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.values["burden"]=12.99;QVERIFY(SmartTaxEngine::Calculate(request).ok);
}
void TaxCostTest::stateAndStaleReply(){
    TaxCost::Panel panel;panel.SetActive(true);auto gross=panel.findChild<QLineEdit*>("taxCostGross");auto vat=panel.findChild<QTextBrowser*>("taxCostResult_0");auto income=panel.findChild<QTextBrowser*>("taxCostResult_1");
    panel.Calculate(0);QVERIFY(panel.ResultHtml().isEmpty());QVERIFY(!vat->toPlainText().isEmpty());
    gross->setText("113000");panel.Calculate(0);gross->setText("226000");QTest::qWait(10);QVERIFY(panel.ResultHtml().isEmpty());
    panel.Calculate(0);QTRY_VERIFY(!panel.ResultHtml().isEmpty());panel.Finish(0);const QString first=vat->toPlainText();
    panel.Calculate(1);QTRY_VERIFY(!income->toPlainText().isEmpty());panel.Finish(1);QVERIFY(!income->toPlainText().isEmpty());QCOMPARE(vat->toPlainText(),first);
    panel.findChild<QLineEdit*>("taxCostIncomeBurden")->setText("2");QVERIFY(income->toPlainText().isEmpty());QCOMPARE(vat->toPlainText(),first);
    panel.Invalidate(0);QVERIFY(vat->toPlainText().isEmpty());QCOMPARE(gross->text(),QString("226000"));
    panel.Calculate(0);panel.SetActive(false);QTest::qWait(10);QVERIFY(panel.ResultHtml().isEmpty());
    panel.SetActive(true);panel.authorized=[](){return false;};panel.Calculate(0);QVERIFY(panel.ResultHtml().isEmpty());
    panel.authorized=[](){return true;};panel.Calculate(0);QTRY_VERIFY(!panel.ResultHtml().isEmpty());QTRY_VERIFY(!panel.findChild<QPushButton*>("taxCostFinish_0")->isEnabled());
    QTemporaryDir directory;QString error;QVERIFY(panel.SaveResult(directory.filePath("result.html"),&error));QFile saved(directory.filePath("result.html"));QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),panel.ResultHtml().toUtf8());
    gross->setText("nan");panel.Calculate(0);QVERIFY(panel.ResultHtml().isEmpty());
}
void TaxCostTest::references(){
    QCOMPARE(TaxCost::Industries(false).size(),20);QCOMPARE(TaxCost::Industries(true).size(),45);
    for(int kind=0;kind<2;++kind){
        TaxCost::Panel panel;panel.SetActive(true);panel.show();auto field=panel.findChild<QLineEdit*>(kind?"taxCostIncomeBurden":"taxCostVatBurden");field->setText("2");auto button=panel.findChild<QPushButton*>(QString("taxCostReference_%1").arg(kind));
        QVERIFY(button);
        QVERIFY(!button->icon().isNull());
        QVERIFY(!button->accessibleName().isEmpty());
        QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<QDialog*>("taxCostIndustryDialog");QVERIFY(dialog);auto buttons=dialog->findChild<QDialogButtonBox*>();QVERIFY(!buttons->button(QDialogButtonBox::Ok)->isEnabled());dialog->findChild<QPushButton*>("taxCostIndustry_17")->click();buttons->button(QDialogButtonBox::Cancel)->click();});button->click();QCOMPARE(field->text(),QString("2"));
        QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<QDialog*>("taxCostIndustryDialog");dialog->findChild<QPushButton*>("taxCostIndustry_17")->click();dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();});button->click();const QString selected=kind?"1":"0.9";QCOMPARE(field->text(),selected);
        QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<QDialog*>("taxCostIndustryDialog");QVERIFY(dialog->findChild<QPushButton*>("taxCostIndustry_17")->isChecked());dialog->reject();});button->click();QCOMPARE(field->text(),selected);
        QTimer::singleShot(0,&panel,[&](){panel.SetActive(false);});button->click();QCOMPARE(field->text(),selected);
        panel.SetActive(true);field->setText("4.25");QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<QDialog*>("taxCostIndustryDialog");QVERIFY(!dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->isEnabled());dialog->reject();});button->click();QCOMPARE(field->text(),QString("4.25"));
    }
}
void TaxCostTest::animations(){
    for(int s=0;s<2;++s){QMovie movie(s?":/tax-cost/sdssfl.gif":":/tax-cost/zzssfl.gif");QVERIFY(movie.isValid());QCOMPARE(movie.frameCount(),s?108:112);for(int i=0;i<movie.frameCount();++i)QVERIFY(movie.jumpToFrame(i));}
    TaxCost::Panel panel;panel.SetActive(true);
    OriginalHelp::Install(&panel,[](){return true;});
    for(int s=0;s<2;++s) {
        panel.findChild<QPushButton*>(QString("taxCostMovie_%1").arg(s))->click();
        auto dialog=panel.findChild<QDialog*>(s?"originalHelp_sdssfl":"originalHelp_zzssfl");
        QVERIFY(dialog && dialog->isVisible());dialog->close();
    }
}
void TaxCostTest::hostAndGeometry(){
    MainWindow window;auto nav=window.findChild<QListWidget*>("moduleList");QVERIFY(nav);int row=-1;for(int i=0;i<nav->count();++i)if(nav->item(i)->data(Qt::UserRole).toString()=="smart-tax")row=i;QVERIFY(row>=0);nav->setCurrentRow(row);
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);window.show();
    QVERIFY(workspace->OpenScenario("vat-cost"));auto panel=workspace->findChild<QWidget*>("taxCostPanel");QVERIFY(panel);auto gross=panel->findChild<QLineEdit*>("taxCostGross");gross->setText("1000000000");
    for(const QSize size:{QSize(1248,828),QSize(1360,860)}){
        window.resize(size);QTest::qWait(30);QCOMPARE(window.size(),size);
        for(int s=0;s<2;++s){panel->findChild<QPushButton*>(QString("taxCostCalculate_%1").arg(s))->click();QTRY_VERIFY(!panel->findChild<QTextBrowser*>(QString("taxCostResult_%1").arg(s))->toPlainText().isEmpty());panel->findChild<QPushButton*>(QString("taxCostFinish_%1").arg(s))->click();}
        for(auto browser:panel->findChildren<QTextBrowser*>()){QCOMPARE(browser->verticalScrollBar()->maximum(),0);QCOMPARE(browser->horizontalScrollBar()->maximum(),0);QVERIFY2(browser->document()->size().height()<=browser->viewport()->height(),qPrintable(QString::number(browser->document()->size().height())+" > "+QString::number(browser->viewport()->height())));}
        qInfo()<<"GEOMETRY"<<size<<panel->geometry()<<panel->minimumSizeHint();
        for(auto child:panel->findChildren<QWidget*>())if(child->isVisible())QVERIFY2(window.rect().contains(QRect(child->mapTo(&window,QPoint()),child->size())),qPrintable(child->objectName()+" y="+QString::number(child->mapTo(&window,QPoint()).y())+" h="+QString::number(child->height())));
        auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);QTest::qWait(30);qInfo()<<"OUTER"<<outer->viewport()->size()<<workspace->size()<<workspace->minimumSizeHint()<<workspace->sizeHint();QCOMPARE(outer->verticalScrollBar()->maximum(),0);QCOMPARE(outer->horizontalScrollBar()->maximum(),0);
    }
    QVERIFY(!workspace->findChild<QComboBox*>("smartTaxUnit")->isVisible());QVERIFY(!workspace->findChild<QPushButton*>("smartTaxBack")->isVisible());
    QVERIFY(workspace->OpenScenario("salary"));QVERIFY(!panel->isVisible());QVERIFY(workspace->findChild<QWidget*>("salaryMeasurementPanel")->isVisible());
    QVERIFY(workspace->OpenScenario("income-cost"));QVERIFY(panel->isVisible());QCOMPARE(gross->text(),QString("1000000000"));
    QVERIFY(workspace->OpenScenario("vat-sales"));QVERIFY(!panel->isVisible());QVERIFY(workspace->findChild<QComboBox*>("smartTaxUnit")->isVisible());QVERIFY(workspace->OpenScenario("vat-cost"));QCOMPARE(gross->text(),QString("1000000000"));
}
void TaxCostTest::visualEvidence(){
    const QString path=QString::fromLocal8Bit(qgetenv("TAX_COST_CAPTURE_DIR"));if(path.isEmpty())QSKIP("Only run with the registered screenshot budget and native GUI start ID.");
    QVERIFY(QDir().mkpath(path));MainWindow window;auto nav=window.findChild<QListWidget*>("moduleList");for(int i=0;i<nav->count();++i)if(nav->item(i)->data(Qt::UserRole).toString()=="smart-tax")nav->setCurrentRow(i);
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("vat-cost"));window.show();auto panel=workspace->findChild<QWidget*>("taxCostPanel");
    panel->findChild<QLineEdit*>("taxCostGross")->setText("1000000000");
    for(int s=0;s<2;++s){panel->findChild<QPushButton*>(QString("taxCostCalculate_%1").arg(s))->click();QTRY_VERIFY(!panel->findChild<QTextBrowser*>(QString("taxCostResult_%1").arg(s))->toPlainText().isEmpty());panel->findChild<QPushButton*>(QString("taxCostFinish_%1").arg(s))->click();}
    for(const QSize size:{QSize(1248,828),QSize(1360,860)}){window.resize(size);QTest::qWait(100);QVERIFY(window.grab().save(path+QString("/result-%1.png").arg(size.width())));}
    for(int s=0;s<2;++s){QTimer::singleShot(80,&window,[&,s](){auto dialog=panel->findChild<QDialog*>("taxCostIndustryDialog");QVERIFY(dialog);dialog->findChild<QPushButton*>("taxCostIndustry_0")->click();QVERIFY(dialog->grab().save(path+QString("/industry-%1.png").arg(s)));dialog->reject();});panel->findChild<QPushButton*>(QString("taxCostReference_%1").arg(s))->click();}
}
void TaxCostTest::workspaceAnimations()
{
    SmartTaxWorkspace workspace;
    workspace.resize(1100, 760);
    QVERIFY(workspace.OpenScenario("vat-cost"));
    for (const bool maximized : {false, true}) {
        if (maximized) workspace.showMaximized();
        else workspace.showNormal();
        QCoreApplication::processEvents();
        for (int kind = 0; kind < 2; ++kind) {
            const QString topic = kind ? QStringLiteral("sdssfl") : QStringLiteral("zzssfl");
            auto link = workspace.findChild<QPushButton*>(QString("taxCostMovie_%1").arg(kind));
            QVERIFY(link && link->isVisible() && link->isEnabled());
            QCOMPARE(link->property("originalHelpId").toString(), topic);
            QTest::mouseClick(link, Qt::LeftButton);
            QPointer<QDialog> dialog = workspace.findChild<QDialog*>("originalHelp_" + topic);
            QVERIFY(dialog && dialog->isVisible());
            auto movie = dialog->findChild<QMovie*>("originalHelpMovie");
            QVERIFY(movie && movie->isValid());
            QCOMPARE(movie->frameCount(), kind ? 108 : 112);
            const int initialFrame = movie->currentFrameNumber();
            QTRY_VERIFY(movie->currentFrameNumber() != initialFrame);
            dialog->close();
            QTRY_VERIFY(dialog.isNull());
        }
    }
}

int main(int argc,char** argv){QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));TaxCostTest test;return QTest::qExec(&test,argc,argv);}
#include "tax-cost-panel-test.moc"
