#include <QtTest>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonObject>
#include <QScrollArea>
#include <QTemporaryDir>
#include <QTabBar>
#include <QTextBlock>
#include <QTextFragment>
#include <QTimer>
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "retirementpensionpanel.h"
#include "startupappearance.h"

namespace {
RetirementUi::Panel* Panel(SmartTaxWorkspace* workspace)
{
    return static_cast<RetirementUi::Panel*>(workspace->findChild<QWidget*>("retirementPensionPanel"));
}
SmartTaxRequest Example(const QString& id)
{
    SmartTaxRequest request;request.scenarioId=id;
    for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id==id)
        for(const auto& field:scenario.fields)request.values.insert(field.id,field.hasDefault?field.defaultValue:6000);
    request.values["asOfDate"]=20260908;
    return request;
}
void Fill(RetirementUi::Panel* panel,const SmartTaxRequest& request)
{
    panel->SetMode(request.scenarioId);panel->SetUnit(0);panel->SetRegion(QStringLiteral("辽宁-沈阳"));
    const auto fields=panel->Fields();
    for(auto it=request.values.constBegin();it!=request.values.constEnd();++it) {
        QWidget* input=fields.value(it.key());
        if(auto combo=qobject_cast<QComboBox*>(input))combo->setCurrentIndex(combo->findData(int(it.value())));
        else if(auto spin=qobject_cast<QSpinBox*>(input))spin->setValue(int(it.value()));
        else if(auto date=qobject_cast<QDateEdit*>(input)){int value=int(it.value());date->setDate(QDate(value/10000,value/100%100,value%100));}
        else if(auto edit=qobject_cast<QLineEdit*>(input))edit->setText(QString::number(it.value(),'g',15));
    }
}
QString Plain(const QString& html) {QTextDocument document;document.setHtml(html);return document.toPlainText();}
double WhiteContrast(const QColor& color)
{
    const auto linear=[](double value){return value<=0.04045?value/12.92:std::pow((value+0.055)/1.055,2.4);};
    const double luminance=0.2126*linear(color.redF())+0.7152*linear(color.greenF())+0.0722*linear(color.blueF());
    return 1.05/(luminance+0.05);
}
QByteArray Envelope(QJsonObject data,int version)
{
    data["version"]=version;const auto payload=QJsonDocument(data).toJson(QJsonDocument::Compact);
    return QJsonDocument(QJsonObject{{"payload",QString::fromUtf8(payload)},
        {"sha256",QString::fromLatin1(QCryptographicHash::hash(payload,QCryptographicHash::Sha256).toHex())}}).toJson();
}
}

class RetirementPensionTest : public QObject {
    Q_OBJECT
private slots:
    void initTestCase();
    void originalOutputsAndUnits();
    void dataVersionsAndRecovery();
    void automaticRegionBase();
    void dataUpdateFromServer();
    void independentInputsAndErrors();
    void regionSelection();
    void socialConfirmCancelReopen();
    void workspaceResultSaveAndABA();
    void staleAndRevokedResults();
    void geometryAndOptionalCapture();
};

void RetirementPensionTest::initTestCase()
{
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
    qputenv("SYY_PENSION_INITIAL_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/retirement-pension/initial.json")));
    if(qgetenv("SYY_PENSION_CACHE_FILE").isEmpty())qputenv("SYY_PENSION_CACHE_FILE",QFile::encodeName(QDir::currentPath()+"/isolated-unused-cache.json"));
}

void RetirementPensionTest::dataVersionsAndRecovery()
{
    QFile seed(RetirementUi::BaseCatalog::InitialPath());QVERIFY(seed.open(QIODevice::ReadOnly));const auto initial=seed.readAll();
    RetirementUi::BaseSnapshot snapshot;QString error;QVERIFY2(RetirementUi::BaseCatalog::Parse(initial,&snapshot,&error),qPrintable(error));
    QCOMPARE(snapshot.version,0);
    for(const auto& entry:snapshot.entries){
        QCOMPARE(entry.year,2025);
        QVERIFY(entry.cents>0 && entry.cents!=202500);
        QVERIFY(QUrl(entry.sourceUrl).host().endsWith(".gov.cn"));
    }
    auto data=QJsonDocument::fromJson(QJsonDocument::fromJson(initial).object()["payload"].toString().toUtf8()).object();
    QTemporaryDir temporary;const QString cache=temporary.path()+"/cache.json";RetirementUi::BaseCatalog catalog;
    QVERIFY(catalog.Load(RetirementUi::BaseCatalog::InitialPath(),cache,&error));QVERIFY(!catalog.Find(QStringLiteral("辽宁-沈阳"),2024));
    QVERIFY(catalog.Apply(Envelope(data,1),cache,&error));QCOMPARE(catalog.Version(),1);const auto firstHash=catalog.Digest();
    {QFile damaged(cache);QVERIFY(damaged.open(QIODevice::WriteOnly));damaged.write("broken");}
    QVERIFY(catalog.Apply(Envelope(data,1),cache,&error)); // Same valid version repairs damaged persistence.
    {RetirementUi::BaseCatalog repaired;QVERIFY(repaired.Load(RetirementUi::BaseCatalog::InitialPath(),cache,&error));QCOMPARE(repaired.Version(),1);}
    auto entries=data["entries"].toArray();auto entry=entries[0].toObject();entry["amount"]="2468.50";entries[0]=entry;data["entries"]=entries;
    QVERIFY(!catalog.Apply(Envelope(data,1),cache,&error));QCOMPARE(catalog.Digest(),firstHash);
    QVERIFY(!catalog.Apply(initial,cache,&error));QCOMPARE(catalog.Digest(),firstHash);
    auto broken=Envelope(data,2);broken[broken.indexOf("2468.50")]='9';QVERIFY(!catalog.Apply(broken,cache,&error));QCOMPARE(catalog.Digest(),firstHash);
    auto duplicate=data;auto repeated=entries;repeated.append(entries[0]);duplicate["entries"]=repeated;QVERIFY(!catalog.Apply(Envelope(duplicate,2),cache,&error));
    auto wrongUnit=data;wrongUnit["unit"]="CNY/year";QVERIFY(!catalog.Apply(Envelope(wrongUnit,2),cache,&error));
    auto missingSource=data;auto missingEntries=entries;auto badEntry=entry;badEntry["source"]="";missingEntries[0]=badEntry;missingSource["entries"]=missingEntries;
    QVERIFY(!catalog.Apply(Envelope(missingSource,2),cache,&error));
    auto mismatched=data;auto mismatchedEntries=entries;auto wrongRegion=entry;wrongRegion["regionId"]="invented-region";
    mismatchedEntries[0]=wrongRegion;mismatched["entries"]=mismatchedEntries;QVERIFY(!catalog.Apply(Envelope(mismatched,2),cache,&error));
    QVERIFY(!catalog.Apply(Envelope(data,2),temporary.path(),&error));QCOMPARE(catalog.Digest(),firstHash); // Atomic save failure keeps prior snapshot.
#ifdef Q_OS_WIN
    // A reader that denies delete/write prevents replacement on Windows.
    HANDLE occupied=CreateFileW(reinterpret_cast<LPCWSTR>(cache.utf16()),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    QVERIFY(occupied!=INVALID_HANDLE_VALUE);
    const bool replacedWhileOccupied=catalog.Apply(Envelope(data,2),cache,&error);
    CloseHandle(occupied);
    QVERIFY(!replacedWhileOccupied);QCOMPARE(catalog.Digest(),firstHash);
    {RetirementUi::BaseCatalog retained;QVERIFY(retained.Load(RetirementUi::BaseCatalog::InitialPath(),cache,&error));QCOMPARE(retained.Digest(),firstHash);}
#endif
    QVERIFY(catalog.Apply(Envelope(data,2),cache,&error));QCOMPARE(catalog.Version(),2);
    RetirementUi::BaseCatalog reopened;QVERIFY(reopened.Load(RetirementUi::BaseCatalog::InitialPath(),cache,&error));QCOMPARE(reopened.Digest(),catalog.Digest());
    QFile corrupt(cache);QVERIFY(corrupt.open(QIODevice::WriteOnly));corrupt.write("broken");corrupt.close();
    QVERIFY(reopened.Load(RetirementUi::BaseCatalog::InitialPath(),cache,&error));QCOMPARE(reopened.Version(),0);QVERIFY(!error.isEmpty());
    QVERIFY(RetirementUi::DataTransport::ValidOrigin(QUrl("https://example.test")));
    QVERIFY(RetirementUi::DataTransport::ValidOrigin(QUrl("http://127.0.0.1:18772")));
    for(const QString& value:{QString("http://example.test"),QString("https://user:secret@example.test"),QString("https://example.test/path"),QString("https://example.test/?token=x")})
        QVERIFY(!RetirementUi::DataTransport::ValidOrigin(QUrl(value)));
}

void RetirementPensionTest::automaticRegionBase()
{
    RetirementUi::Panel panel;panel.findChild<QDateEdit*>("smartTaxInput_asOfDate")->setDate(QDate(2026,10,14));
    auto base=panel.findChild<QLineEdit*>("smartTaxInput_localBase");
    RetirementUi::BaseCatalog catalog;QString error,field;QTemporaryDir isolated;
    QVERIFY(catalog.Load(RetirementUi::BaseCatalog::InitialPath(),isolated.filePath("empty.json"),&error));
    panel.show();panel.SetMode("pension");
    int regionCount=0,manualCount=0,confirmationCount=0;
    for(const auto& row:RetirementUi::RegionRows())for(const auto& name:row.regions) {
        ++regionCount;panel.SetRegion(name);
        const auto entry=catalog.Find(name,2025);
        if(entry){
            auto confirm=panel.findChild<QPushButton*>("retirementAcceptBasis");
            auto scope=panel.findChild<QLabel*>("retirementBasisScope");
            QVERIFY(scope->isVisible());QVERIFY(scope->text().contains(entry->coverage));
            QCOMPARE(confirm->isVisible(),entry->confirmCoverage);
            if(entry->confirmCoverage) {
                ++confirmationCount;
                QVERIFY(base->text().isEmpty());SmartTaxRequest request;
                QVERIFY(!panel.Request(&request,&error,&field));QCOMPARE(field,QString("localBase"));
                if(entry->regionId=="shenzhen") {
                    QVERIFY(scope->text().contains("9493"));base->setText("9493");
                    QVERIFY(panel.Request(&request,&error,&field));QCOMPARE(request.values["localBase"],9493.0);
                }
                confirm->click();
            }
            QCOMPARE(base->text().toDouble(),entry->cents/100.0);
            QCOMPARE(base->isVisible(),entry->confirmCoverage);
            QVERIFY(panel.DataReference().contains(QStringLiteral("数据版本0")));
        }else{
            ++manualCount;QVERIFY(base->isVisible());QVERIFY(base->text().isEmpty());
            auto status=panel.findChild<QLabel*>("retirementDataStatus");
            QVERIFY(status->isVisible());QVERIFY(status->text().contains(QStringLiteral("待核实")));
            SmartTaxRequest request;
            QVERIFY(!panel.Request(&request,&error,&field));QCOMPARE(field,QString("localBase"));
            base->setText("0");QVERIFY(!panel.Request(&request,&error,&field));
            base->setText("6000");QVERIFY(panel.Request(&request,&error,&field));
        }
    }
    QCOMPARE(regionCount,37);QCOMPARE(manualCount,22);QCOMPARE(confirmationCount,5);
    panel.SetRegion(QStringLiteral("北京"));
    panel.findChild<QPushButton*>("retirementAcceptBasis")->click();
    panel.SetUnit(1);QCOMPARE(base->text().toDouble(),1.2049);panel.SetUnit(0);QCOMPARE(base->text().toDouble(),12049.0);
    base->setText("6000");QVERIFY(panel.DataReference().contains(QStringLiteral("手工填写")));
    panel.findChild<QDateEdit*>("smartTaxInput_asOfDate")->setDate(QDate(2025,10,14));QVERIFY(base->text().isEmpty());
}

void RetirementPensionTest::dataUpdateFromServer()
{
    const QString origin=QString::fromLatin1(qgetenv("SYY_PENSION_TEST_ORIGIN"));
    if(origin.isEmpty())QSKIP("Django LiveServer integration supplies an isolated API origin and cache.");
    QSettings preferences;preferences.setValue("pensionData/origin",origin);
    MainWindow window;window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);QVERIFY(workspace->OpenScenario("pension"));
    auto panel=Panel(workspace);panel->findChild<QDateEdit*>("smartTaxInput_asOfDate")->setDate(QDate(2026,10,14));panel->SetRegion(QStringLiteral("辽宁-沈阳"));
    auto base=panel->findChild<QLineEdit*>("smartTaxInput_localBase");
    auto confirm=panel->findChild<QPushButton*>("retirementAcceptBasis");
    QVERIFY(base->text().isEmpty());confirm->click();QCOMPARE(base->text().toDouble(),8390.0);
    auto update=panel->findChild<QPushButton*>("retirementUpdateData");const auto mode=qgetenv("SYY_PENSION_TEST_MODE");
    update->click();
    if(mode=="stale")base->setText("7777");
    if(mode=="leave")workspace->ShowHome();
    QTRY_VERIFY(update->isEnabled());
    if(mode=="stale" || mode=="leave") {
        QCOMPARE(base->text().toDouble(),mode=="stale"?7777.0:8390.0);QVERIFY(!QFileInfo::exists(RetirementUi::BaseCatalog::CachePath()));return;
    }
    QVERIFY(base->text().isEmpty());QVERIFY(confirm->isVisible());confirm->click();
    QCOMPARE(base->text().toDouble(),3456.78);QVERIFY(QFileInfo::exists(RetirementUi::BaseCatalog::CachePath()));
    QFile cache(RetirementUi::BaseCatalog::CachePath());QVERIFY(cache.open(QIODevice::ReadOnly));const auto before=cache.readAll();cache.close();
    QTimer::singleShot(0,panel,[panel](){auto dialog=panel->findChild<QInputDialog*>();QVERIFY(dialog);dialog->setTextValue("http://127.0.0.1:1");dialog->accept();});
    panel->findChild<QPushButton*>("retirementUpdateSettings")->click();update->click();QTRY_VERIFY(update->isEnabled());
    QCOMPARE(base->text().toDouble(),3456.78);QVERIFY(cache.open(QIODevice::ReadOnly));QCOMPARE(cache.readAll(),before);
    QVERIFY(panel->findChild<QLabel*>("retirementDataStatus")->text().contains(QStringLiteral("保留")));
}

void RetirementPensionTest::originalOutputsAndUnits()
{
    QFile file(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
    const auto cases=QJsonDocument::fromJson(file.readAll()).array();int count=0;
    RetirementUi::Panel panel;
    for(const auto& value:cases) {
        const auto item=value.toObject();const QString id=item["scenario"].toString();if(!RetirementUi::IsScenario(id))continue;
        SmartTaxRequest original=Example(id);const auto input=item["input"].toObject();
        for(auto it=input.begin();it!=input.end();++it)original.values[it.key()]=it.value().toDouble();
        const auto expected=SmartTaxEngine::Calculate(original);QVERIFY2(expected.ok,qPrintable(expected.error));
        const QString narrative=expected.detailHtml.mid(expected.detailHtml.indexOf(QStringLiteral("<h3>原版计算过程与说明</h3>")));
        const int start=narrative.indexOf("'>")+2;const QString text=narrative.mid(start,narrative.size()-start-6);
        QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(text.toUtf8(),QCryptographicHash::Sha256).toHex()),item["sha256"].toString());
        Fill(&panel,original);
        for(int unit=0;unit<2;++unit) {
            panel.SetUnit(unit);SmartTaxRequest actual;QString error,field;QVERIFY2(panel.Request(&actual,&error,&field),qPrintable(error));
            const auto result=SmartTaxEngine::Calculate(actual);QVERIFY2(result.ok,qPrintable(result.error));
            QCOMPARE(result.detailHtml,expected.detailHtml);QCOMPARE(result.inputsInYuan,expected.inputsInYuan);
            panel.ShowResult(result);QString expectedDisplay=expected.detailHtml;
            expectedDisplay.replace(QStringLiteral("所填地区"),QStringLiteral("辽宁-沈阳"));
            expectedDisplay.remove(QRegularExpression(QStringLiteral("^\\s*<h3\\b[^>]*>\\s*原版计算过程与说明\\s*</h3>\\s*"),QRegularExpression::CaseInsensitiveOption));
            QCOMPARE(panel.findChild<QTextBrowser*>("retirementResult")->toPlainText(),Plain(expectedDisplay));
            QVERIFY(!panel.findChild<QTextBrowser*>("retirementResult")->toPlainText().contains(QStringLiteral("原版计算过程与说明")));
            // Inspect the rendered document, including inherited original wrapper colors.
            // Plain-text equality alone did not detect pale text on the white surface.
            const auto document=panel.findChild<QTextBrowser*>("retirementResult")->document();
            for(QTextBlock block=document->begin();block.isValid();block=block.next()) {
                const auto background=block.blockFormat().background();
                QVERIFY(background.style()==Qt::NoBrush || background.color()==QColor(Qt::white));
                for(auto fragment=block.begin();!fragment.atEnd();++fragment) {
                    const auto span=fragment.fragment();if(!span.isValid() || span.text().trimmed().isEmpty())continue;
                    const auto brush=span.charFormat().foreground();
                    const auto color=brush.style()==Qt::NoBrush?QColor(Qt::black):brush.color();
                    QVERIFY2(WhiteContrast(color)>=4.5,qPrintable("Unreadable original narrative color: "+color.name()));
                }
            }
        }
        ++count;
    }
    QCOMPARE(count,324);qInfo("Compared 324 historical outputs through both UI amount units (648 requests).");
}

void RetirementPensionTest::independentInputsAndErrors()
{
    RetirementUi::Panel panel;SmartTaxRequest request;QString error,field;
    panel.SetMode("retirement-age");QVERIFY(panel.Request(&request,&error,&field));
    QVERIFY(SmartTaxEngine::Calculate(request).ok); // No pension-only inputs required.
    panel.SetMode("pension");QVERIFY(!panel.Request(&request,&error,&field));QCOMPARE(field,QString("_retirementRegion"));
    panel.ShowError(error,field);QVERIFY(panel.findChild<QPushButton*>("retirementRegion")->property("inputError").toBool());
    panel.findChild<QDateEdit*>("smartTaxInput_asOfDate")->setDate(QDate(2026,10,14));
    panel.SetRegion(QStringLiteral("辽宁-沈阳"));QVERIFY(!panel.Request(&request,&error,&field));
    panel.findChild<QPushButton*>("retirementAcceptBasis")->click();
    QVERIFY(panel.Request(&request,&error,&field));QCOMPARE(request.values.value("localBase"),8390.0);
    QVERIFY(!panel.findChild<QPushButton*>("retirementRegion")->property("inputError").toBool());
    auto base=panel.findChild<QLineEdit*>("smartTaxInput_localBase");base->setText("6000");QVERIFY(panel.Request(&request,&error,&field));
    for(double amount:{0.0,-1.0}) {request.values["localBase"]=amount;QVERIFY(!SmartTaxEngine::Calculate(request).ok);}
    base->setText("6000");panel.SetRegion(QStringLiteral("北京"));QVERIFY(base->text().isEmpty());
    panel.findChild<QPushButton*>("retirementAcceptBasis")->click();QCOMPARE(base->text().toDouble(),12049.0);
    base->setText("6000");auto date=panel.findChild<QDateEdit*>("smartTaxInput_asOfDate");date->setDate(date->date().addYears(1));QVERIFY(base->text().isEmpty());
    auto age=Example("retirement-age");age.values["birthYear"]=2026;age.values["birthMonth"]=9;QVERIFY(!SmartTaxEngine::Calculate(age).ok);
    age.values["asOfDate"]=20230229;QVERIFY(!SmartTaxEngine::Calculate(age).ok);
    auto pension=Example("pension");pension.values["insuredYears"]=80;QVERIFY(!SmartTaxEngine::Calculate(pension).ok);
}

void RetirementPensionTest::regionSelection()
{
    RetirementUi::RegionDialog dialog(QStringLiteral("辽宁-沈阳"));int matches=0;QPushButton* beijing=nullptr;
    QSet<QString> names;
    for(auto button:dialog.findChildren<QPushButton*>()) {
        names.insert(button->property("regionName").toString());if(button->isChecked())++matches;
        if(button->text()==QStringLiteral("北京"))beijing=button;
    }
    QCOMPARE(matches,1);QCOMPARE(names.size(),37);QVERIFY(beijing);beijing->click();
    QCOMPARE(dialog.result(),int(QDialog::Accepted));QCOMPARE(dialog.Selection(),QStringLiteral("北京"));
    RetirementUi::RegionDialog cancel(QStringLiteral("辽宁-沈阳"));cancel.reject();QCOMPARE(cancel.Selection(),QStringLiteral("辽宁-沈阳"));
}

void RetirementPensionTest::socialConfirmCancelReopen()
{
    RetirementUi::Panel panel;panel.SetActive(true);panel.show();auto edit=panel.findChild<QLineEdit*>("smartTaxInput_contributionBase");
    QTimer watchdog;bool timedOut=false;
    watchdog.setInterval(5000);
    connect(&watchdog,&QTimer::timeout,&panel,[&](){
        auto modal=qobject_cast<QDialog*>(QApplication::activeModalWidget());
        if(!modal)return;
        timedOut=true;
        modal->reject();
    });
    watchdog.start();
    auto button=panel.findChild<QToolButton*>("retirementSocialEdit");QVERIFY(button);edit->setText("7654.32");
    bool seen=false;
    QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<SocialContributionDialog*>();QVERIFY(dialog);seen=true;dialog->reject();});
    button->click();QVERIFY(seen);QCOMPARE(edit->text(),QString("7654.32"));
    SocialContributionRules selection;
    QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<SocialContributionDialog*>();QVERIFY(dialog);
        dialog->findChild<QPushButton*>("socialRegion_1")->click();
        dialog->findChild<QLineEdit*>("socialActualBase_0")->setText("9000");
        dialog->findChild<QLineEdit*>("socialActualBase_1")->setText("8000");
        dialog->findChild<QPushButton*>("socialConfirm")->click();selection=dialog->Selection();});
    button->click();QVERIFY(selection.IsValid());QCOMPARE(edit->text().toDouble(),9000.0);
    panel.SetUnit(1);QCOMPARE(edit->text().toDouble(),0.9);
    QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<SocialContributionDialog*>();QVERIFY(dialog);
        QCOMPARE(dialog->Selection().regionId,selection.regionId);dialog->findChild<QPushButton*>("socialConfirm")->click();});
    button->click();QCOMPARE(edit->text().toDouble(),0.9);
    const QString before=edit->text();
    QTimer::singleShot(0,&panel,[&](){auto dialog=panel.findChild<SocialContributionDialog*>();QVERIFY(dialog);panel.SetActive(false);dialog->accept();});
    button->click();QCOMPARE(edit->text(),before);
    QVERIFY2(!timedOut,"Social configuration did not accept or close within the test window");
}

void RetirementPensionTest::workspaceResultSaveAndABA()
{
    MainWindow window;window.resize(1248,828);window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("pension"));auto panel=Panel(workspace);QVERIFY(panel);Fill(panel,Example("pension"));
    for(const QString& name:QStringList{"retirementUpdateData","retirementUpdateSettings","retirementAmountUnitLabel","retirementUnit","retirementDataStatus"}) {
        auto rowControl=panel->findChild<QWidget*>(name);QVERIFY2(rowControl,qPrintable(name));QVERIFY2(rowControl->isHidden(),qPrintable(name+" remains visible"));
    }
    QVERIFY(panel->findChild<QPushButton*>("retirementRegion")->isVisible());
    QVERIFY(panel->findChild<QToolButton*>("retirementSocialEdit")->isVisible());
    panel->findChild<QPushButton*>("retirementCalculatePension")->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
    auto expected=SmartTaxEngine::Calculate(Example("pension"));expected.detailHtml.replace(QStringLiteral("所填地区"),QStringLiteral("辽宁-沈阳"));
    expected.detailHtml.remove(QRegularExpression(QStringLiteral("^\\s*<h3\\b[^>]*>\\s*原版计算过程与说明\\s*</h3>\\s*"),QRegularExpression::CaseInsensitiveOption));
    QVERIFY(!workspace->ResultHtml().contains(QStringLiteral("原版计算过程与说明")));
    QCOMPARE(panel->findChild<QTextBrowser*>("retirementResult")->toPlainText(),Plain(expected.detailHtml));
    QTemporaryDir directory;QString error;QVERIFY(workspace->SaveResult(directory.path()+"/result.html",&error));
    QFile saved(directory.path()+"/result.html");QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(QString::fromUtf8(saved.readAll()),workspace->ResultHtml());
    const auto before=panel->Draft();panel->findChild<QPushButton*>("retirementClearResult")->click();QVERIFY(workspace->ResultHtml().isEmpty());QCOMPARE(panel->Draft(),before);
    panel->findChild<QComboBox*>("retirementUnit")->setCurrentIndex(1);const auto wan=panel->Draft();
    QVERIFY(workspace->OpenScenario("salary"));QVERIFY(!panel->isVisible());
    QVERIFY(workspace->OpenScenario("retirement-age"));QCOMPARE(panel->Draft(),wan);QVERIFY(workspace->ResultHtml().isEmpty());
    panel->findChild<QPushButton*>("retirementCalculateAge")->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
    QVERIFY(!panel->findChild<QTextBrowser*>("retirementResult")->toPlainText().contains(QStringLiteral("基础养老金=")));
    workspace->ShowHome();QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(workspace->OpenScenario("retirement-age"));
    QVERIFY(workspace->findChild<QTabBar*>("smartTaxScenario")->isHidden());
    auto privateDate=panel->findChild<QDateEdit*>("smartTaxInput_asOfDate");privateDate->setDate(QDate(2024,2,29));
    panel->findChild<QPushButton*>("retirementCalculateAge")->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());QVERIFY(workspace->ResultHtml().contains("2024-02-29"));
}

void RetirementPensionTest::staleAndRevokedResults()
{
    MainWindow window;window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("pension"));auto panel=Panel(workspace);Fill(panel,Example("pension"));
    auto calculate=panel->findChild<QPushButton*>("retirementCalculatePension");calculate->click();
    panel->findChild<QLineEdit*>("smartTaxInput_contributionBase")->setText("7000");
    QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
    calculate->click();workspace->ShowHome();QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->OpenScenario("pension"));WorkAuthorization auth;auth.Grant({"smart-tax"},60000);workspace->SetAuthorization(&auth);
    calculate->click();auth.Deny();QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
    workspace->SetAuthorization(nullptr);
}

void RetirementPensionTest::geometryAndOptionalCapture()
{
    MainWindow window;window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);QVERIFY(workspace->OpenScenario("pension"));
    auto panel=Panel(workspace);Fill(panel,Example("pension"));
    // A region change must load the independently sourced amount for the selected year.
    panel->SetRegion(QStringLiteral("北京"));panel->SetRegion(QStringLiteral("辽宁-沈阳"));
    panel->findChild<QPushButton*>("retirementAcceptBasis")->click();
    QCOMPARE(panel->findChild<QLineEdit*>("smartTaxInput_localBase")->text().toDouble(),8390.0);
    const QString capture=QString::fromLocal8Bit(qgetenv("SYY_RETIREMENT_CAPTURE_DIR"));if(!capture.isEmpty())QVERIFY(QDir().mkpath(capture));
    for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QTest::qWait(50);
        QCOMPARE(window.size(),size);
        for(const QString& mode:QStringList{"retirement-age","pension"}) {
            panel->SetMode(mode);QVERIFY(QMetaObject::invokeMethod(workspace,"Calculate"));QTRY_VERIFY(!workspace->ResultHtml().isEmpty());QTest::qWait(40);panel->Refit();
            auto result=panel->findChild<QTextBrowser*>("retirementResult");
            QVERIFY2(result->property("completeContentFits").toBool(),qPrintable(QString("%1 at %2x%3: document %4, viewport %5").arg(mode).arg(size.width()).arg(size.height()).arg(result->document()->size().height()).arg(result->viewport()->height())));
            QCOMPARE(result->verticalScrollBarPolicy(),Qt::ScrollBarAlwaysOff);QVERIFY(result->document()->size().height()<=result->viewport()->height());
            for(QWidget* input:panel->Fields())if(input->isVisible())QVERIFY(panel->rect().contains(QRect(input->mapTo(panel,QPoint()),input->size())));
            for(auto button:panel->findChildren<QToolButton*>())QVERIFY(button->text()!="?");
            if(!capture.isEmpty())QVERIFY(window.grab().save(capture+QString("/%1-%2x%3.png").arg(mode).arg(size.width()).arg(size.height())));
        }
    }
    if(!capture.isEmpty()) {
        window.resize(1248,828);QTest::qWait(50);
        auto region=panel->findChild<QPushButton*>("retirementRegion");
        QTimer::singleShot(80,panel,[&](){
            auto popup=panel->findChild<QDialog*>("retirementRegionDialog");QVERIFY(popup);
            QVERIFY(popup->grab().save(capture+"/retirement-regions.png"));popup->reject();
        });
        QTest::mouseClick(region,Qt::LeftButton);
        QTimer::singleShot(80,panel,[&](){
            auto popup=panel->findChild<SocialContributionDialog*>();QVERIFY(popup);
            QVERIFY(popup->grab().save(capture+"/retirement-social.png"));popup->reject();
        });
        QTest::mouseClick(panel->findChild<QToolButton*>("retirementSocialEdit"),Qt::LeftButton);
    }
}

int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    app.setWindowIcon(StartupAppearance::WindowIcon());app.setOrganizationName("RetirementPensionTests");app.setApplicationName("RetirementPensionTests");
    QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly|QIODevice::Text))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    RetirementPensionTest tests;return QTest::qExec(&tests,argc,argv);
}
#include "retirement-pension-test.moc"
