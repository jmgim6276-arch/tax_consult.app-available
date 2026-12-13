#include "externalhelpassets.h"
#include <QMovie>
#include <QSlider>
#include "dialogs/originalhelp.h"
#include "personalinvoicepanel.h"
#include "historicaltaxcalculations.h"
#include <QElapsedTimer>
#include <QStyleOptionFrame>
#include <limits>
#include "smarttaxengine.h"
#include "smarttaxworkspace.h"
#include "dialogs/businesscontractdialog.h"
#include "desktopbuttontranslator.h"
#include "invoicetaxpanel.h"
#include "taxcostpanel.h"
#include "salarymeasurementpanel.h"
#include "individualtaxpanel.h"
#include "capitalassessmentpanel.h"
#include "loaninterestpanel.h"
#include "severancepanel.h"
#include "historicalsmarttaxdialogs.h"
#include "monthlypayrollpanel.h"
#include "capitalreductionpanel.h"
#include "mainwindow.h"
#include "adaptivewindow.h"
#include "analysisworkspace.h"
#include "analysisresultwidget.h"
#include "fileslotwidget.h"
#include "historicalequitysource.h"
#include <QCheckBox>
#include <QRadioButton>
#include "historicalclosuresource.h"
#include "historicalchartcompiler.h"
#include "historicalhtmlrenderer.h"
#include "historicalsmarttaxflows.h"
#include "historicalsmarttaxworkers.h"
#include "intermediaryrenderer.h"
#include "historicalsmarttaxdialogs.h"
#include "workauthorization.h"
#include "historicalsmarttaxpayroll.h"
#include "smarttaxtabulario.h"
#include "batchplanningtable.h"
#include "batchplanningworkbook.h"
#include <QtGui/private/qzipreader_p.h>
#include <QXmlStreamReader>
#include "libraryworkspace.h"
#include "librarycatalog.h"
#include "dialogs/sourceinfodialog.h"
#include "dialogs/taxparameterdialog.h"
#include "dialogs/socialcontributiondialog.h"
#include "dialogs/deductionitemsdialog.h"
#include "dialogs/qgzchdlg.h"
#include "dialogs/annualplanningcontroller.h"
#include <QTimer>
#include <QClipboard>
#include <QContextMenuEvent>
#include <QHelpEvent>
#include <QStyleOptionButton>
#include <QToolTip>

#include <QtTest>
#include "affiliationpanel.h"
#include "vehicletradepanel.h"
#include <QApplication>
#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QMenu>
#include <QTabBar>
#include <QTabWidget>
#include <QDir>
#include <QFile>
#include <QCryptographicHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QScreen>
#include <QLabel>
#include <QSet>
#include <QTextBrowser>
#include <QToolButton>
#include <QStackedWidget>
#include <QFrame>
#include <QSplitter>
#include <QMessageBox>
#include <QAbstractButton>
#include <QDesktopServices>
#include <QTreeWidget>
#include <QUrl>
#include <QTextBlock>
#include <QTextDocumentFragment>
#include <QAbstractTextDocumentLayout>
#include <QTemporaryDir>
#include <QFileDialog>
#include <QTableWidget>
#include <QHeaderView>
#include <QMimeData>
#include <QMouseEvent>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QCryptographicHash>
#include <QRegularExpression>
#include <QSettings>
#include <QPaintEngine>
#include <QPainter>
#include <algorithm>
#include <cmath>
#include <limits>

using namespace HistoricalTaxCalculations;

class MaterialOpenRecorder : public QObject
{
    Q_OBJECT
public:
    QUrl opened;
public slots:
    void Capture(const QUrl& value) { opened = value; }
};
namespace {
// Inspect the real drawTextItem clip, not the outer tab rectangle returned by
// SE_TabBarTabText. Qt 5.9 can measure a tab at one font and paint at another.
class TabTextPaintDevice : public QPaintDevice
{
public:
    struct Item { QString text; QRectF bounds, clip; bool clipped; int pixelSize; };
    class Engine : public QPaintEngine {
    public:
        QList<Item> items;
        Engine() : QPaintEngine(QPaintEngine::AllFeatures) {}
        bool begin(QPaintDevice*) override { return true; }
        bool end() override { return true; }
        Type type() const override { return QPaintEngine::User; }
        void updateState(const QPaintEngineState&) override {}
        void drawPixmap(const QRectF&,const QPixmap&,const QRectF&) override {}
        void drawRects(const QRect*,int) override {}
        void drawRects(const QRectF*,int) override {}
        void drawLines(const QLine*,int) override {}
        void drawLines(const QLineF*,int) override {}
        void drawPoints(const QPoint*,int) override {}
        void drawPoints(const QPointF*,int) override {}
        void drawPolygon(const QPoint*,int,PolygonDrawMode) override {}
        void drawPolygon(const QPointF*,int,PolygonDrawMode) override {}
        void drawPath(const QPainterPath&) override {}
        void drawTextItem(const QPointF& point,const QTextItem& text) override {
            if(text.text().isEmpty())return;
            const QRectF bounds(point.x(),point.y()-text.ascent(),text.width(),text.ascent()+text.descent());
            const QRectF clip=painter()->clipBoundingRect();
            items.append({text.text(),bounds,clip,painter()->hasClipping() && !clip.contains(bounds),text.font().pixelSize()});
        }
    };
    mutable Engine engine;
    QPaintEngine* paintEngine() const override { return &engine; }
protected:
    int metric(PaintDeviceMetric value) const override {
        if(value==PdmWidth || value==PdmHeight)return 4096;
        if(value==PdmDpiX || value==PdmDpiY || value==PdmPhysicalDpiX || value==PdmPhysicalDpiY)return 96;
        if(value==PdmDepth)return 32;
        if(value==PdmDevicePixelRatio)return 1;
        if(value==PdmDevicePixelRatioScaled)return 65536;
        return 0;
    }
};
QWidget* ActiveScenarioInput(SmartTaxWorkspace* workspace,const QString& id)
{
    const QString name="smartTaxInput_"+id;
    auto salary=workspace->findChild<SalaryMeasurementPanel*>("salaryMeasurementPanel");
    if(salary && !salary->isHidden())return salary->Inputs().value(id);
    if(auto form=workspace->findChild<QWidget*>("smartTaxInputForm"))
        if(auto current=form->findChild<QWidget*>(name))return current;
    QList<QWidget*> candidates;
    for(auto widget:workspace->findChildren<QWidget*>(name)) {
        if(salary && salary->isAncestorOf(widget))continue;
        if(widget->isVisible())return widget;
        candidates<<widget;
    }
    return candidates.size()==1?candidates.first():nullptr;
}
void ConfirmAnnualSocial(SmartTaxWorkspace* workspace,int mode)
{
    if(qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA").isEmpty())
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",
            QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
    QTimer::singleShot(0,workspace,[workspace](){
        if(auto popup=workspace->findChild<SocialContributionDialog*>())
            popup->findChild<QPushButton*>("socialConfirm")->click();
    });
    auto choice=workspace->findChild<QCheckBox*>(mode==1?"sampleLinkedSocial":"sampleLinkedBoth");
    if(choice && !choice->isChecked())choice->click();
    else workspace->findChild<QToolButton*>("smartTaxFieldHelp_social")->click();
}
SmartTaxRequest Example(QString id)
{
    SmartTaxRequest request; request.scenarioId=id;
    for(const SmartTaxScenario& s : SmartTaxEngine::Scenarios()) if(s.id==id)
        for(const SmartTaxField& f : s.fields) request.values[f.id]=f.hasDefault ? f.defaultValue : 100000;
    for(const SmartTaxScenario& s:SmartTaxEngine::Scenarios())if(s.id==id && !s.recordColumns.isEmpty()){
        QMap<QString,double> record;for(const auto& f:s.recordColumns)record[f.id]=f.defaultValue;
        request.records<<record<<record;
    }
    if(id=="monthly-payroll") { request.records[0]["month"]=1; request.records[1]["month"]=2; }
    if(id=="allocation") { request.values["gross"]=240000; request.values["deductions"]=72000; }
    if(id=="individual-fixed") request.values["assessedMonthly"]=30000;
    if(id=="equity-structure") {
        SmartTaxRequest::Shareholder a,b; a.share=60; b.share=40; request.shareholders<<a<<b;
    }
    return request;
}
double Value(const SmartTaxResult& r, QString id)
{
    for(const SmartTaxRow& row : r.rows) if(row.id==id) return row.value;
    return std::numeric_limits<double>::quiet_NaN();
}
int ModuleRow(QListWidget* menu, const QString& id)
{
    for (int row = 0; row < menu->count(); ++row)
        if (menu->item(row)->data(Qt::UserRole).toString() == id) return row;
    return -1;
}
QJsonObject FieldContract(const SmartTaxField& field)
{
    QJsonArray options, values;
    for (const QString& option : field.options) options.append(option);
    for (double value : field.optionValues) values.append(value);
    return {{"id",field.id},{"label",field.label},{"hint",field.hint},
        {"kind",int(field.kind)},{"minimum",field.minimum},{"maximum",field.maximum},
        {"hasDefault",field.hasDefault},{"defaultValue",field.defaultValue},
        {"integer",field.integer},{"options",options},{"optionValues",values}};
}
}

class SmartTaxTest : public QObject
{
    Q_OBJECT
private slots:
    void businessDocuments();
    void businessProfileIsolation();
    void businessSaveFlow();
    void businessFormEntrances();
    void businessProfileRestartProbe();
    void businessCalculationGates();
    void materialLinksAndLibraryNavigation();
    void bossIncomeWorkflow();
    void bossIncomeEmptyLifecycle();
    void sourceOracle();
    void dialogOracle();
    void restoredDialogOracle();
    void restoredWorkerOracle();
    void intermediaryReportContract();
    void intermediaryCompleteResults();
    void intermediaryDeductionDialog();
    void intermediarySocialDialog();
    void restoredTableOracle();
    void capitalReductionResultSnapshot();
    void restoredPayrollOracle();
    void tabularImportExport();
    void batchPlanningEngineAndWorkbook();
    void batchPlanningWorkflow();
    void capitalReductionWorkflowAndCapture();
    void batchPlanningLayoutCapture();
    void monthlyPayrollWorkflow();
    void parameterLookupUi();
    void excelRecordImport();
    void scenarioContracts();
    void retirementDateRegression();
    void calculationExamples();
    void boundaryAndValidation();
    void highIncomePlanning();
    void multiSourceLatticeOracle();
    void highIncomeInputGeometry();
    void presentationContracts();
    void catalogNavigationAndCapture();
    void shellNavigationAndHomeFeatures();
    void samplePagesAndCapture();
    void sessionDraftsAcrossTemplates();
    void uiLifecycleAndCapture();
    void reportSourceOracle();
    void reportValidation();
    void historicalIntegerTruncation();
    void sourceInfoDialog();
    void nativeWindowSizesAndDpi();
    void secondaryModuleViewport();
    void financialOverviewRecordingViewport();
    void libraryRecordingViewport();
    void recordingViewportAndResultReveal();
    void recordingComparisonGeometry();
    void recordingIncomeFormsSocialOption();
    void incomeFormsCompleteResults();
    void incomeFormsDialogWorkflow();
    void recordingIntermediaryOriginalDefaults();
    void recordingTaxBurdenDual();
    void annualRecordingLinks();
    void originalHelpEntrances();
    void originalHelpResources();
    void originalHelpScenarioLinks();
    void originalHelpFooters();
    void originalHelpTemplateColors();
    void closureTutorialAndImport();
    void annualInlineResult();
    void annualAdjustedDeductions();
    void socialContributionIntegration();
    void socialEntryActualBases_data();
    void socialEntryActualBases();
    void deductionRulesAndPeriods();
    void deductionDialogState();
    void deductionAnnualBridge();
    void deductionWorkspaceEntry();
    void socialDialogCompactControls();
    void socialDialogCanDrag();
    void annualFieldIcons();
    void annualRecordedSampleC();
    void annualTabLabels();
    void annualAutomaticPreview();
    void annualPreviewInvalidation();
    void annualPreviewRulesAndUnits();
    void annualPreviewVisibilityABA();
    void annualTabPaintBounds_data();
    void annualTabPaintBounds();
    void sidebarRecordingArticles();
    void recordingFooterLinks();
    void peopleSyncSourceBehavior();
    void peopleFullResultFitsViewport_data();
    void peopleFullResultFitsViewport();
    void peoplePageRestoresSharedHost();
    void peopleDeductionDialogs();
    void recordingEquityDrag();
    void equitySparseSlots();
    void salaryMeasurementIntegration();
    void annualOptionalFundAndAlignedInputs();
    void salaryMeasurementCapture();
    void severanceOriginalOutputAndLifecycle();
    void severanceViewportAndCapture();
    void severanceHelpPlayback();
    void severanceUserFeedback20261013();
    void severanceTabNavigation20261013();
};



void SmartTaxTest::businessFormEntrances()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto navigation=window.findChild<QListWidget*>("moduleList");QVERIFY(navigation);
    navigation->setCurrentRow(ModuleRow(navigation,"smart-tax"));
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    struct Entry {const char* scenario;const char* title;const char* kind;};
    for(const auto& e:QList<Entry>{{"annual-planning","签订劳动合同","ldht"},{"multi-source-income","签订劳务合同","lwht"},
        {"labor","签订劳务合同","lwht"},{"intermediary","签订居间合同","jjht"},{"invoice-general","签订销售合同","xsht"},
        {"loan-personal","签订借款合同","jkht-person"},{"loan-corporate","签订借款合同","jkht-company"},
        {"invoice-uplift","生成开票加点合同","kpjdht"},{"vehicle-rental","签订租车合同","zcht"},
        {"vehicle-rental","月租金1000以下写收据入账","vehicle-receipt"},{"property-rental","签订租房合同","zfht"},
        {"property-rental","查看完税证明","tax-proof"},{"property-rental","一键生成收据入账","house-receipt"}}){
        QVERIFY(workspace->OpenScenario(e.scenario));QTest::qWait(50);
        QPushButton* link=nullptr;
        for(auto button:workspace->findChildren<QPushButton*>())if(button->text()==QString::fromUtf8(e.title) && button->isVisible()){link=button;break;}
        QVERIFY2(link,e.scenario);
        if(QString(e.scenario).endsWith("-rental") || QString(e.scenario)=="invoice-uplift"){
            auto field=workspace->findChild<QLineEdit*>(QString(e.scenario)=="invoice-uplift"?"smartTaxInput_gross":"smartTaxInput_rent");
            QVERIFY(field);field->setText("666");
            if(auto receipt=workspace->findChild<QCheckBox*>("propertyRentalReceipt"))receipt->setChecked(true);
            workspace->findChild<QPushButton*>("primaryButton")->click();QTRY_VERIFY2(link->isEnabled(),e.scenario);
        }
        QVERIFY2(link->isEnabled(),e.scenario);
        for(QWidget* ancestor=link->parentWidget();ancestor;ancestor=ancestor->parentWidget())
            if(auto scroll=qobject_cast<QScrollArea*>(ancestor))scroll->ensureWidgetVisible(link,4,4);
        QCoreApplication::processEvents();
        const auto point=link->mapToGlobal(link->rect().center());
        if(!window.rect().contains(window.mapFromGlobal(point)) || !link->visibleRegion().contains(link->rect().center())){
            qInfo()<<"entry viewport"<<e.scenario<<window.size()<<window.mapFromGlobal(point);
            for(QWidget* a=link;a;a=a->parentWidget()){
                qInfo()<<a->objectName()<<a->size()<<a->mapTo(&window,QPoint());
                if(auto s=qobject_cast<QScrollArea*>(a))qInfo()<<"scroll offsets"<<s->horizontalScrollBar()->value()<<s->horizontalScrollBar()->maximum()<<s->verticalScrollBar()->value()<<s->verticalScrollBar()->maximum();
                if(a==&window)break;
            }
        }
        QVERIFY2(window.rect().contains(window.mapFromGlobal(point)),e.scenario);
        QVERIFY2(link->visibleRegion().contains(link->rect().center()),e.scenario);
        const auto inWindow=window.mapFromGlobal(point);
        auto at=window.childAt(inWindow);
        QVERIFY2(at==link || (at && link->isAncestorOf(at)),
            qPrintable(QString("%1: %2").arg(e.scenario,at?at->objectName():QString("outside"))));
        bool correct=false;
        QTimer::singleShot(0,[&](){if(auto d=qobject_cast<QDialog*>(QApplication::activeModalWidget())){
            correct=d->objectName()=="businessContract_"+QString::fromLatin1(e.kind);d->reject();
        }});
        QTest::mouseClick(window.windowHandle(),Qt::LeftButton,Qt::NoModifier,inWindow);QVERIFY2(correct,e.scenario);
    }
}

void SmartTaxTest::businessSaveFlow()
{
    QTemporaryDir tmp;QVERIFY(tmp.isValid());
    const auto oldFormat=QSettings::defaultFormat();const auto oldOrg=qApp->organizationName();
    QSettings::setDefaultFormat(QSettings::IniFormat);QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,tmp.path());
    qApp->setOrganizationName("ContractSaveFixture");
    DesktopButtonTranslator translator;qApp->installTranslator(&translator);
    QDialogButtonBox labels(QDialogButtonBox::Ok|QDialogButtonBox::Cancel|QDialogButtonBox::Close);
    QCOMPARE(labels.button(QDialogButtonBox::Ok)->text().remove('&'),QStringLiteral("确定"));
    QCOMPARE(labels.button(QDialogButtonBox::Cancel)->text().remove('&'),QStringLiteral("取消"));
    const bool previous=qApp->testAttribute(Qt::AA_DontUseNativeDialogs);qApp->setAttribute(Qt::AA_DontUseNativeDialogs,true);
    QWidget scope;BusinessContractDialog form("house-receipt",LibraryCatalog::DefaultDirectory(),{{"rent","666"}},&scope,[](){return true;});
    form.show();
    for(auto pair:QList<QPair<QString,QString>>{{"contractClientName","测试客户"},{"a_name","收款人样本"},{"b_name","付款方样本"}})form.findChild<QLineEdit*>(pair.first)->setText(pair.second);
    auto make=form.findChild<QPushButton*>("businessContractGenerate");QVERIFY(make);
    auto open=form.findChild<QPushButton*>("businessOpenDocument");QVERIFY(open && !open->isVisible());
    MaterialOpenRecorder recorder;QDesktopServices::setUrlHandler("file",&recorder,"Capture");
    for(int step=0;step<3;++step){
        const QString path=tmp.filePath(QString("receipt-%1.docx").arg(step));
        bool picker=false,prompt=false;
        QTimer timeout;timeout.setSingleShot(true);timeout.setInterval(3500);
        connect(&timeout,&QTimer::timeout,&form,[](){if(auto m=qobject_cast<QDialog*>(QApplication::activeModalWidget()))m->reject();});
        timeout.start();
        QTimer success;success.setInterval(25);
        connect(&success,&QTimer::timeout,&form,[&](){
            auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
            if(!box)return;
            prompt=true;box->reject();
        });
        success.start();
        QTimer::singleShot(50,[&](){
            auto f=qobject_cast<QFileDialog*>(QApplication::activeModalWidget());if(!f)return;picker=true;
            if(step==0){f->reject();return;}
            auto name=f->findChild<QLineEdit*>("fileNameEdit");
            if(!name){f->reject();return;}
            name->setText(QDir::toNativeSeparators(path));
            if(QFileInfo(f->selectedFiles().value(0))!=QFileInfo(path)){f->reject();return;}
            QMetaObject::invokeMethod(f,"accept");
        });
        make->click();QVERIFY(picker);QVERIFY2(QFileInfo::exists(path)==(step!=0),qPrintable(QString::number(step)+" "+form.findChild<QLabel*>("contractStatus")->text()));
        QVERIFY(!prompt);QCOMPARE(open->isVisible(),step!=0);
        QVERIFY(form.findChild<QLabel*>("contractStatus")->text().isEmpty());
        QVERIFY(recorder.opened.isEmpty());
        if(step==0)QVERIFY(scope.property("contractClientId").toString().isEmpty());
        if(step==2){open->click();QCOMPARE(recorder.opened.toLocalFile(),path);}
    }
    QString error;QVERIFY(!form.WriteDocument(tmp.filePath("missing-parent/receipt.docx"),error));QVERIFY(!error.isEmpty());
    QCOMPARE(form.findChild<QLineEdit*>("a_name")->text(),QStringLiteral("收款人样本"));
    QDesktopServices::unsetUrlHandler("file");qApp->setAttribute(Qt::AA_DontUseNativeDialogs,previous);qApp->removeTranslator(&translator);
    qApp->setOrganizationName(oldOrg);QSettings::setDefaultFormat(oldFormat);
}

void SmartTaxTest::businessProfileIsolation()
{
    QTemporaryDir tmp;QVERIFY(tmp.isValid());const auto org=qApp->organizationName();const auto format=QSettings::defaultFormat();
    qApp->setOrganizationName("SubjectFixture");QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,tmp.path());
    const auto library=LibraryCatalog::DefaultDirectory();QWidget first,second;
    BusinessContractDialog a("zcht",library,{},&first,[](){return true;});
    auto set=[](QDialog& d,const QString& k,const QString& value){
        auto edit=d.findChild<QLineEdit*>(k);edit->setText(value);edit->setModified(true);
    };
    auto save=[](QDialog& d){d.findChild<QPushButton*>("businessSaveSubjects")->click();};
    const QString synthetic=QString(6,'0')+"20000101";
    set(a,"contractClientName","客户样本");set(a,"a_name","同名样本");set(a,"a_id",synthetic+"0011");
    set(a,"a_account","1001");set(a,"a_bank","账户一");set(a,"b_name","承租方样本");save(a);
    const auto customer=first.property("contractClientId");QVERIFY(!customer.toString().isEmpty());second.setProperty("contractClientId",customer);
    BusinessContractDialog b("house-receipt",library,{},&second,[](){return true;});
    set(b,"a_phone","手填电话");set(a,"a_address","资料地址");save(a);
    QEvent activate(QEvent::WindowActivate);QApplication::sendEvent(&b,&activate);
    QCOMPARE(b.findChild<QLineEdit*>("a_phone")->text(),QStringLiteral("手填电话"));
    QCOMPARE(b.findChild<QLineEdit*>("a_address")->text(),QStringLiteral("资料地址"));save(b);
    auto accounts=a.findChild<QComboBox*>("accounts_a");QCOMPARE(accounts->count(),2);
    accounts->setCurrentIndex(0);set(a,"a_account","1002");set(a,"a_bank","账户二");save(a);
    auto subject=a.findChild<QComboBox*>("subject_a");subject->setCurrentIndex(0);
    set(a,"a_name","同名样本");set(a,"a_id",synthetic+"0022");save(a);
    BusinessContractDialog c("zcht",library,{},&first,[](){return true;});
    auto people=c.findChild<QComboBox*>("subject_a");QCOMPARE(people->count(),3);
    QVERIFY(c.findChild<QLineEdit*>("a_id")->text().isEmpty());
    people->setCurrentIndex(people->findText("0011",Qt::MatchEndsWith));
    QCOMPARE(c.findChild<QLineEdit*>("a_phone")->text(),QStringLiteral("手填电话"));
    auto banks=c.findChild<QComboBox*>("accounts_a");QCOMPARE(banks->count(),3);
    QVERIFY(c.findChild<QLineEdit*>("a_account")->text().isEmpty());
    banks->setCurrentIndex(banks->findText("1002",Qt::MatchEndsWith));QCOMPARE(c.findChild<QLineEdit*>("a_account")->text(),QString("1002"));
    people->setCurrentIndex(people->findText("0022",Qt::MatchEndsWith));QVERIFY(c.findChild<QLineEdit*>("a_phone")->text().isEmpty());QCOMPARE(banks->count(),1);
    qApp->setOrganizationName(org);QSettings::setDefaultFormat(format);
}
void SmartTaxTest::businessDocuments()
{
    const QString library=LibraryCatalog::DefaultDirectory();
    QTemporaryDir data;QVERIFY(data.isValid());
    const auto oldFormat=QSettings::defaultFormat();const auto oldOrg=qApp->organizationName();
    QSettings::setDefaultFormat(QSettings::IniFormat);QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,data.path());
    qApp->setOrganizationName("ContractFixture");
    QWidget scope;const auto folder=qEnvironmentVariableIsSet("SYY_CONTRACT_EVIDENCE")?
        QString::fromLocal8Bit(qgetenv("SYY_CONTRACT_EVIDENCE")):data.path();QVERIFY(QDir().mkpath(folder));
    QCOMPARE(BusinessContractDialog::UpperMoney(24808.64),QStringLiteral("贰万肆仟捌佰零捌圆陆角肆分"));
    const QStringList kinds={"lwht","ldht","jjht","house-receipt","zcht","vehicle-receipt","zfht","jkht-person","jkht-company","xsht","kpjdht"};
    for(const auto& kind:kinds){
        QVariantMap result={{"rent","666.00"},{"cycle","2"},{"leaseMonths","12"},{"gross","22222"},{"uplift","11.64"},{"invoice","普通发票"}};
        bool fresh=true;BusinessContractDialog form(kind,library,result,&scope,[&](){return fresh;});
        if(qEnvironmentVariableIsSet("SYY_CONTRACT_EVIDENCE")){
            form.show();QCoreApplication::processEvents();
            auto scroll=form.findChild<QScrollArea*>();QVERIFY(scroll);
            QVERIFY2(scroll->horizontalScrollBar()->maximum()==0,qPrintable(kind));
            QVERIFY(form.grab().save(QDir(folder).filePath(kind+".png")));
        }
        auto edit=[&](const QString& key){return form.findChild<QLineEdit*>(key);};
        if(kind=="lwht"){edit("contractClientName")->setText("验收客户");edit("a_name")->setText("甲方样本");edit("a_phone")->setText("02100000000");edit("b_name")->setText("个人样本");}
        if(kind=="ldht" || kind=="jjht")QCOMPARE(edit("a_phone")->text(),QString("02100000000"));
        if(kind=="house-receipt"){QCOMPARE(edit("a_name")->text(),QStringLiteral("个人样本"));QCOMPARE(edit("b_name")->text(),QStringLiteral("甲方样本"));edit("b_address")->setText("测试地址");edit("b_address")->setModified(true);}
        if(kind=="zcht" || kind=="vehicle-receipt"){QCOMPARE(edit("b_address")->text(),QStringLiteral("测试地址"));QCOMPARE(edit("term_rent")->text().toDouble(),666.0);}
        if(kind=="xsht" || kind=="kpjdht" || kind=="jkht-company"){
            for(const QString p:{"a","b"}) {
                auto profile=form.findChild<QComboBox*>("subject_"+p);
                if(p=="a" && profile->count()>1)profile->setCurrentIndex(1);
                else if(edit(p+"_name")->text().isEmpty())edit(p+"_name")->setText("对方样本");
            }
        }
        if(kind=="xsht"){edit("term_quantity")->setText("2");edit("term_price")->setText("10");form.findChild<QCheckBox*>("term_preEnabled")->setChecked(true);edit("term_preRate")->setText("30");}
        QString error;const QString path=QDir(folder).filePath(kind+".docx");
        fresh=false;QVERIFY(!form.WriteDocument(path,error));fresh=true;
        QVERIFY2(form.WriteDocument(path,error),qPrintable(kind+" "+error));
        QZipReader zip(path);const auto xml=zip.fileData("word/document.xml");QVERIFY(!xml.isEmpty());QVERIFY(!xml.contains("$VALUE"));
        if(kind=="kpjdht"){QVERIFY(xml.contains("24808.64"));QVERIFY(xml.contains(QStringLiteral("贰万肆仟捌佰零捌圆陆角肆分").toUtf8()));}
        if(kind.endsWith("receipt")){QVERIFY(xml.contains(QStringLiteral("陆佰陆拾陆圆整").toUtf8()));QVERIFY(xml.contains(kind=="house-receipt"?"租房租金":"租车租金"));}
        if(kind=="xsht"){QVERIFY(xml.contains("6.00"));QVERIFY(xml.contains("14.00"));form.findChild<QCheckBox*>("term_preEnabled")->setChecked(false);QVERIFY(form.WriteDocument(QDir(folder).filePath("xsht-no-prepayment.docx"),error));}
    }
    QWidget second;BusinessContractDialog other("lwht",library,{},&second,[](){return true;});
    auto clients=other.findChild<QComboBox*>("contractClient");QCOMPARE(clients->count(),2);
    clients->setCurrentIndex(1);auto subjects=other.findChild<QComboBox*>("subject_a");subjects->setCurrentIndex(subjects->findText("甲方样本",Qt::MatchStartsWith));
    QCOMPARE(other.findChild<QLineEdit*>("a_address")->text(),QStringLiteral("测试地址"));
    clients->setCurrentIndex(0);QVERIFY(other.findChild<QLineEdit*>("a_name")->text().isEmpty());QVERIFY(other.findChild<QLineEdit*>("term_fee")->text().isEmpty());
    QSettings check;for(const auto& key:check.allKeys()){QVERIFY(!key.contains("term_"));QVERIFY(!key.contains("leaseMonths"));QVERIFY(!key.contains("/rent"));}
    QProcess probe;
    auto env=QProcessEnvironment::systemEnvironment();env.insert("SYY_PROFILE_PROBE",data.path());probe.setProcessEnvironment(env);
    probe.start(QCoreApplication::applicationFilePath(),QStringList{"businessProfileRestartProbe"});
    QVERIFY(probe.waitForFinished(20000));QVERIFY2(probe.exitCode()==0,probe.readAllStandardOutput().constData());
    qApp->setOrganizationName(oldOrg);QSettings::setDefaultFormat(oldFormat);
}

void SmartTaxTest::businessProfileRestartProbe()
{
    const auto path=QString::fromLocal8Bit(qgetenv("SYY_PROFILE_PROBE"));if(path.isEmpty())QSKIP("Runs as an isolated child of businessDocuments.");
    QSettings::setDefaultFormat(QSettings::IniFormat);QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,path);qApp->setOrganizationName("ContractFixture");
    QWidget scope;BusinessContractDialog form("lwht",LibraryCatalog::DefaultDirectory(),{},&scope,[](){return true;});
    auto clients=form.findChild<QComboBox*>("contractClient");QCOMPARE(clients->count(),2);clients->setCurrentIndex(1);
    auto subjects=form.findChild<QComboBox*>("subject_a");subjects->setCurrentIndex(subjects->findText("甲方样本",Qt::MatchStartsWith));
    QCOMPARE(form.findChild<QLineEdit*>("a_address")->text(),QStringLiteral("测试地址"));
    QVERIFY(form.findChild<QLineEdit*>("term_fee")->text().isEmpty());
}

void SmartTaxTest::businessCalculationGates()
{
    SmartTaxWorkspace page;page.resize(1150,780);page.show();
    auto field=[&](const QString& id){return page.findChild<QLineEdit*>("smartTaxInput_"+id);};
    auto action=[&](const QString& kind)->QPushButton*{
        for(auto b:page.findChildren<QPushButton*>())if(b->isVisible() && b->property("businessDocument").toString()==kind)return b;
        return nullptr;
    };
    for(const QString scenario:{"property-rental","vehicle-rental","invoice-uplift"}){
        QVERIFY(page.OpenScenario(scenario));QCoreApplication::processEvents();
        const bool house=scenario=="property-rental",uplift=scenario=="invoice-uplift";
        const QString kind=uplift?"kpjdht":house?"zfht":"zcht";
        auto contract=action(kind);QVERIFY2(contract,qPrintable(kind));QVERIFY(!contract->isEnabled());
        auto calculate=page.findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
        auto amount=field(uplift?"gross":"rent");QVERIFY(amount);
        const QStringList amounts=uplift?QStringList{"22222","23000"}:QStringList{"600","999.99","1000.00","1000.01","1009.99","1010.00"};
        for(const auto& s:amounts){
            amount->setText(s);if(!uplift)field("months")->setText("2");
            if(house){auto receipt=page.findChild<QCheckBox*>("propertyRentalReceipt");if(receipt->isVisible())receipt->setChecked(true);}
            QVERIFY(!contract->isEnabled());calculate->click();QTRY_VERIFY2(contract->isEnabled(),qPrintable(page.ResultHtml().left(100)));
            if(uplift)continue;
            auto receipt=action(house?"house-receipt":"vehicle-receipt");QVERIFY(receipt);
            QCOMPARE(receipt->isEnabled(),!house || s.toDouble()<1010);
            if(!receipt->isEnabled())continue;
            bool correct=false;
            QTimer::singleShot(0,[&](){auto modal=qobject_cast<QDialog*>(QApplication::activeModalWidget());if(!modal)return;
                auto carried=modal->findChild<QLineEdit*>("term_rent");correct=carried && carried->text().toDouble()==s.toDouble();modal->reject();});
            receipt->click();QVERIFY(correct);
        }
        amount->setText("-1");calculate->click();QVERIFY(!contract->isEnabled());QTRY_VERIFY(calculate->isEnabled());
        if(house){amount->setText("666");page.findChild<QCheckBox*>("propertyRentalReceipt")->setChecked(false);calculate->click();
            QTRY_VERIFY(contract->isEnabled());QVERIFY(!action("house-receipt")->isEnabled());
            bool preview=false;QTimer::singleShot(0,[&](){auto d=qobject_cast<QDialog*>(QApplication::activeModalWidget());if(d){preview=d->windowTitle().contains("测算示例") && d->findChild<QTextBrowser*>()->toPlainText().contains("合计");d->reject();}});
            action("tax-proof")->click();QVERIFY(preview);
        }
    }
}
void SmartTaxTest::capitalReductionWorkflowAndCapture()
{
    const bool captureImages=!qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE");
    MainWindow window;window.resize(1248,828);window.show();QTest::qWait(80);
    auto navigation=window.findChild<QListWidget*>("moduleList");QVERIFY(navigation);
    navigation->setCurrentRow(ModuleRow(navigation,"smart-tax"));
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("capital-reduction"));QTest::qWait(40);
    auto panel=workspace->findChild<CapitalReductionPanel*>("capitalReductionPanel");QVERIFY(panel&&panel->isVisible());
    auto table=panel->findChild<QTableWidget*>("reductionTable");QVERIFY(table);QCOMPARE(table->columnCount(),10);
    QCOMPARE(table->rowCount(),1);QCOMPARE(table->item(0,0)->text(),QStringLiteral("合计"));
    QVERIFY(workspace->findChild<QPushButton*>("smartTaxBack")->isHidden());
    QVERIFY(workspace->findChild<QComboBox*>("smartTaxUnit")->isHidden());
    QCOMPARE(table->horizontalScrollBarPolicy(),Qt::ScrollBarAlwaysOff);
    QCOMPARE(table->verticalScrollBarPolicy(),Qt::ScrollBarAsNeeded);

    QTimer::singleShot(0,panel,[panel](){auto d=panel->findChild<QDialog*>("reductionShareholderDialog");QVERIFY(d);d->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Cancel)->click();});
    panel->findChild<QPushButton*>("reductionAdd")->click();QCOMPARE(panel->ShareholderCount(),0);
    QTimer::singleShot(0,panel,[panel](){auto d=panel->findChild<QDialog*>("reductionShareholderDialog");QVERIFY(d);
        d->findChild<QLineEdit*>("reductionOwnerName")->setText(QStringLiteral("匿名测试股东甲"));
        d->findChild<QLineEdit*>("reductionOwner_investment")->setText("600000.00");
        d->findChild<QLineEdit*>("reductionOwner_paid")->setText("500000.00");
        d->findChild<QLineEdit*>("reductionOwner_received")->setText("120000.00");
        d->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();});
    panel->findChild<QPushButton*>("reductionAdd")->click();QCOMPARE(panel->ShareholderCount(),1);
    QCOMPARE(panel->Request().unit,SmartTaxRequest::Yuan);
    QCOMPARE(panel->Request().records.first().value("reduction"),120000.0);
    QTimer::singleShot(0,panel,[panel](){auto d=panel->findChild<QDialog*>("reductionShareholderDialog");QVERIFY(d);
        d->findChild<QLineEdit*>("reductionOwnerName")->setText(QStringLiteral("双击修改后的股东"));
        d->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();});
    QVERIFY(QMetaObject::invokeMethod(table,"cellDoubleClicked",Qt::DirectConnection,Q_ARG(int,0),Q_ARG(int,2)));
    QCOMPARE(table->item(0,2)->text(),QStringLiteral("双击修改后的股东"));

    const QMap<QString,double> sample=panel->Request().records.first();QList<QMap<QString,double>> records;QStringList names;
    for(int i=0;i<40;++i){records<<sample;names<<QStringLiteral("匿名测试股东%1").arg(i+1);}
    panel->SetRecords(records,names);QCOMPARE(table->rowCount(),41);
    QScrollArea* scrollArea=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(scrollArea);
    const auto scrollDiagnostics=[table,panel,workspace,scrollArea](){
        return QStringLiteral("table=%1x%2 viewport=%3x%4 rowCount=%5 lastRowHeight=%6 vMax=%7 panel=%8x%9 workspace=%10x%11 outer=%12x%13 outerVMax=%14")
            .arg(table->width()).arg(table->height()).arg(table->viewport()->width()).arg(table->viewport()->height())
            .arg(table->rowCount()).arg(table->rowHeight(table->rowCount()-1)).arg(table->verticalScrollBar()->maximum())
            .arg(panel->width()).arg(panel->height()).arg(workspace->width()).arg(workspace->height())
            .arg(scrollArea->width()).arg(scrollArea->height()).arg(scrollArea->verticalScrollBar()->maximum());
    };
    QTRY_VERIFY2(table->verticalScrollBar()->maximum()>0,qPrintable(scrollDiagnostics()));
    auto rate=panel->findChild<QLineEdit*>("reductionRate");QVERIFY(rate);rate->setText("25");
    QVERIFY(panel->Calculate());QTRY_VERIFY(!panel->Busy());QVERIFY(!workspace->ResultHtml().isEmpty());
    QVERIFY(table->item(0,9)&&!table->item(0,9)->text().isEmpty());
    QVERIFY(table->item(40,9)&&table->item(40,0)->text()==QStringLiteral("合计"));
    const int actionY=panel->findChild<QPushButton*>("reductionCalculate")->mapTo(panel,QPoint()).y();
    const int conditionY=panel->findChild<QRadioButton*>("reductionEqual")->mapTo(panel,QPoint()).y();
    QVERIFY(table->rowHeight(0)>=table->item(0,9)->sizeHint().height());
    const int maxScroll=table->verticalScrollBar()->maximum();table->verticalScrollBar()->setValue(maxScroll);
    QCOMPARE(table->verticalScrollBar()->value(),maxScroll);table->verticalScrollBar()->setValue(0);
    QCOMPARE(panel->findChild<QPushButton*>("reductionCalculate")->mapTo(panel,QPoint()).y(),actionY);
    QCOMPARE(panel->findChild<QRadioButton*>("reductionEqual")->mapTo(panel,QPoint()).y(),conditionY);
    QTemporaryDir output(QDir::current().filePath("capital-reduction-export-XXXXXX"));QVERIFY(output.isValid());output.setAutoRemove(false);QString error;
    qInfo("Capital reduction export evidence: %s",qPrintable(output.path()));
    const QString htmlPath=output.filePath("capital-reduction.html");QVERIFY(workspace->SaveResult(htmlPath,&error));
    QFile html(htmlPath);QVERIFY(html.open(QIODevice::ReadOnly));QCOMPARE(html.readAll(),workspace->ResultHtml().toUtf8());
    const QString csvPath=output.filePath("capital-reduction.csv");QVERIFY(workspace->SaveResult(csvPath,&error));
    QFile csv(csvPath);QVERIFY(csv.open(QIODevice::ReadOnly));QVERIFY(csv.readAll().contains(table->item(0,9)->text().left(12).toUtf8()));

    QDir().mkpath("capture");
    if(captureImages)QVERIFY(window.grab().save("capture/capital-reduction-1248.png"));
    window.resize(1360,860);QTest::qWait(80);
    if(captureImages)QVERIFY(window.grab().save("capture/capital-reduction-1360.png"));
    QScrollArea* outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
    QCOMPARE(outer->verticalScrollBar()->maximum(),0);QCOMPARE(outer->horizontalScrollBar()->maximum(),0);

    auto unequal=panel->findChild<QRadioButton*>("reductionUnequal");QVERIFY(unequal);unequal->click();
    QCOMPARE(int(panel->Request().values.value("reductionMode")),1);QCOMPARE(panel->Request().values.value("reductionRate"),0.0);
    QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(!workspace->SaveResult(htmlPath,&error));
    // Identical per-owner ratios are invalid in the historical unequal-mode contract.
    QVERIFY(panel->Calculate());QTRY_VERIFY(!panel->Busy());
    QVERIFY(workspace->ResultHtml().isEmpty());
    QCOMPARE(panel->findChild<QLabel*>("reductionStatus")->text(),QStringLiteral("所有股东的减资比例相同，请使用“等比例减资”进行计算"));
    records[0]["reduction"]=90000;panel->SetRecords(records,names);
    QVERIFY(panel->Calculate());QTRY_VERIFY(!panel->Busy());QVERIFY(!workspace->ResultHtml().isEmpty());

    QVERIFY(workspace->OpenScenario("salary"));
    QVERIFY(workspace->OpenScenario("monthly-payroll"));
    QVERIFY(workspace->OpenScenario("capital-reduction"));
    QCOMPARE(panel->ShareholderCount(),40);QVERIFY(unequal->isChecked());
    QCOMPARE(panel->Request().unit,SmartTaxRequest::Yuan);QVERIFY(workspace->ResultHtml().isEmpty());
}

void SmartTaxTest::salaryMeasurementIntegration()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("salary"));
    auto panel=workspace->findChild<QWidget*>("salaryMeasurementPanel");QVERIFY(panel && panel->isVisible());
    auto bonus=panel->findChild<QLineEdit*>("smartTaxInput_bonus");QVERIFY(bonus);bonus->setText("4000000");
    panel->findChild<QPushButton*>("salaryCalculateBonus")->click();
    QVERIFY(workspace->ResultHtml().contains("1784840.00"));
    auto wage=panel->findChild<QLineEdit*>("smartTaxInput_salary");wage->setText("400000");
    panel->findChild<QLineEdit*>("smartTaxInput_social")->setText("2486.77");
    panel->findChild<QLineEdit*>("smartTaxInput_fund")->setText("2396.88");
    panel->findChild<QPushButton*>("salaryCalculateCombined")->click();
    QVERIFY(workspace->ResultHtml().contains("1744708.29"));
    QVERIFY(workspace->ResultHtml().contains("79490.95"));
    QTemporaryDir output;QString error;QVERIFY(workspace->SaveResult(output.filePath("salary.html"),&error));
    QFile report(output.filePath("salary.html"));QVERIFY(report.open(QIODevice::ReadOnly));
    QVERIFY(QString::fromUtf8(report.readAll()).contains("2215160.00"));
    const auto links=window.findChildren<QPushButton*>("sidebarResourceLink");
    int visible=0;for(auto link:links)if(link->isVisible())++visible;QCOMPARE(visible,6);
    for(const char* key:{"social","fund","special","bonus"}) {
        auto field=panel->findChild<QLineEdit*>(QStringLiteral("smartTaxInput_")+key);
        QCOMPARE(field->mapTo(panel,QPoint(field->width(),0)).x(),wage->mapTo(panel,QPoint(wage->width(),0)).x());
    }
    QVERIFY(workspace->OpenScenario("annual-planning"));QVERIFY(!panel->isVisible());QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->OpenScenario("bonus-planning"));QVERIFY(!panel->isVisible());
    QVERIFY(workspace->OpenScenario("salary"));QVERIFY(panel->isVisible());QCOMPARE(wage->text(),QString("400000"));
    QVERIFY(panel->findChild<QTextBrowser*>("salaryCombinedResult")->toPlainText().isEmpty());
    panel->findChild<QPushButton*>("salaryCalculateCombined")->click();QVERIFY(!workspace->ResultHtml().isEmpty());
    bonus->setText("36000");QVERIFY(panel->findChild<QTextBrowser*>("salaryCombinedResult")->toPlainText().isEmpty());
    QVERIFY(!panel->findChild<QTextBrowser*>("salaryWageResult")->toPlainText().isEmpty());
    // Results must stay in their allotted regions rather than pushing inputs or
    // each other when text appears, at both supported module viewports.
    for(const QSize& size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);static_cast<SalaryMeasurementPanel*>(panel)->ClearResults();QTest::qWait(30);
        const auto rectangle=[panel](QWidget* widget){return QRect(widget->mapTo(panel,QPoint()),widget->size());};
        auto wageResult=panel->findChild<QTextBrowser*>("salaryWageResult");
        auto bonusResult=panel->findChild<QTextBrowser*>("salaryBonusResult");
        auto combinedResult=panel->findChild<QTextBrowser*>("salaryCombinedResult");
        const QRect wageArea=rectangle(wageResult),bonusArea=rectangle(bonusResult),combinedArea=rectangle(combinedResult);
        QVERIFY(panel->rect().contains(wageArea));QVERIFY(panel->rect().contains(bonusArea));QVERIFY(panel->rect().contains(combinedArea));
        QCOMPARE(wageArea.left(),bonusArea.left());QCOMPARE(wageArea.right(),bonusArea.right());
        QVERIFY(wageArea.bottom()<rectangle(bonus).top());QVERIFY(bonusArea.bottom()<combinedArea.top());
        const QRect visiblePanel(panel->mapTo(&window,QPoint()),panel->size());QVERIFY(window.rect().contains(visiblePanel));
        panel->findChild<QPushButton*>("salaryCalculateCombined")->click();QTest::qWait(30);
        QCOMPARE(rectangle(wageResult),wageArea);QCOMPARE(rectangle(bonusResult),bonusArea);QCOMPARE(rectangle(combinedResult),combinedArea);
        panel->findChild<QRadioButton*>("salaryIncomeMonthly")->click();QTest::qWait(30);
        static_cast<SalaryMeasurementPanel*>(panel)->ResetInputs();QTest::qWait(30);
        QVERIFY(!panel->findChild<QComboBox*>("smartTaxInput_months")->isVisible());
        QCOMPARE(rectangle(wageResult),wageArea);QCOMPARE(rectangle(bonusResult),bonusArea);QCOMPARE(rectangle(combinedResult),combinedArea);
        wage->setText("400000");bonus->setText("4000000");
        panel->findChild<QLineEdit*>("smartTaxInput_social")->setText("2486.77");
        panel->findChild<QLineEdit*>("smartTaxInput_fund")->setText("2396.88");
    }
}

void SmartTaxTest::annualOptionalFundAndAlignedInputs()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("annual-planning"));
    ConfirmAnnualSocial(workspace,1);
    auto gross=qobject_cast<QLineEdit*>(ActiveScenarioInput(workspace,"gross"));QVERIFY(gross);gross->setText("500000");
    auto fund=qobject_cast<QLineEdit*>(ActiveScenarioInput(workspace,"fund"));QVERIFY(fund);fund->clear();
    auto special=qobject_cast<QLineEdit*>(ActiveScenarioInput(workspace,"special"));QVERIFY(special);special->setText("0");
    const QDateTime started=QDateTime::currentDateTime().addSecs(-1);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();
    QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);QVERIFY(!workspace->ResultHtml().isEmpty());
    const QString blank=workspace->ResultHtml();
    QTest::qWait(1100); // force separate report timestamps while testing identical financial inputs
    fund->setText("0");calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    const QString zero=workspace->ResultHtml();
    const QRegularExpression timestamp(QStringLiteral("测算时间：(\\d{4}-\\d{2}-\\d{2} \\d{2}:\\d{2}:\\d{2}) · 金额单位：元"));
    QCOMPARE(blank.count(timestamp),1);QCOMPARE(zero.count(timestamp),1);
    for(const QString& html:{blank,zero}) {
        const QDateTime generated=QDateTime::fromString(timestamp.match(html).captured(1),"yyyy-MM-dd HH:mm:ss");
        QVERIFY(generated.isValid());QVERIFY(generated>=started && generated<=QDateTime::currentDateTime().addSecs(1));
    }
    const QString sameClock=QStringLiteral("测算时间：<同一时钟> · 金额单位：元");
    QCOMPARE(QString(zero).replace(timestamp,sameClock),QString(blank).replace(timestamp,sameClock));
    for(const QString& invalid:QStringList{"-1","abc","1.001"}) {
        fund->setText(invalid);calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY2(workspace->ResultHtml().isEmpty(),qPrintable(invalid));
    }
    fund->setText("172.80");calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    QVERIFY(fund->placeholderText().isEmpty());
    auto social=qobject_cast<QLineEdit*>(ActiveScenarioInput(workspace,"social"));QVERIFY(social && social->placeholderText().isEmpty());
    const int right=gross->mapTo(workspace,QPoint(gross->width(),0)).x();
    for(const char* key:{"social","fund","special","months"}) {
        auto field=ActiveScenarioInput(workspace,key);QVERIFY(field);
        QCOMPARE(field->mapTo(workspace,QPoint(field->width(),0)).x(),right);
    }
    ConfirmAnnualSocial(workspace,2);calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());QVERIFY(fund->isReadOnly());QVERIFY(fund->text().toDouble()>0);
    QVERIFY(workspace->OpenScenario("salary"));QVERIFY(workspace->OpenScenario("annual-planning"));
    fund=qobject_cast<QLineEdit*>(ActiveScenarioInput(workspace,"fund"));QVERIFY(fund && fund->isReadOnly());QVERIFY(fund->placeholderText().isEmpty());
}

void SmartTaxTest::salaryMeasurementCapture()
{
    const QString capture=QString::fromLocal8Bit(qgetenv("SYY_SALARY_CAPTURE"));
    if(capture.isEmpty())QSKIP("Set SYY_SALARY_CAPTURE for this task's batched native visual round.");
    QVERIFY(QDir().mkpath(capture));MainWindow window;window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();
    for(const QSize& size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QVERIFY(workspace->OpenScenario("salary"));QTest::qWait(50);
        auto panel=workspace->findChild<QWidget*>("salaryMeasurementPanel");QVERIFY(panel);
        auto component=static_cast<SalaryMeasurementPanel*>(panel);component->ResetInputs();
        QTest::qWait(50); // Finish the layout after hiding the preceding viewport's monthly row.
        const QString suffix=QString("-%1x%2.png").arg(size.width()).arg(size.height());
        QVERIFY(window.grab().save(capture+"/salary-empty"+suffix));
        panel->findChild<QLineEdit*>("smartTaxInput_bonus")->setText("4000000");component->CalculateBonus();QTest::qWait(30);
        QVERIFY(window.grab().save(capture+"/salary-bonus"+suffix));
        panel->findChild<QLineEdit*>("smartTaxInput_salary")->setText("400000");
        panel->findChild<QLineEdit*>("smartTaxInput_social")->setText("2486.77");
        panel->findChild<QLineEdit*>("smartTaxInput_fund")->setText("2396.88");
        panel->findChild<QLineEdit*>("smartTaxInput_bonus")->setText("4000000");component->CalculateCombined();QTest::qWait(30);
        QVERIFY(window.grab().save(capture+"/salary-combined"+suffix));
        panel->findChild<QLineEdit*>("smartTaxInput_salary")->setText("4800000");component->CalculateCombined();QTest::qWait(30);
        QVERIFY(window.grab().save(capture+"/salary-separate-cheaper"+suffix));
        panel->findChild<QRadioButton*>("salaryIncomeMonthly")->click();
        panel->findChild<QLineEdit*>("smartTaxInput_salary")->setText("20000");
        auto months=panel->findChild<QComboBox*>("smartTaxInput_months");months->setCurrentIndex(5);component->CalculateWage();QTest::qWait(30);
        QVERIFY(window.grab().save(capture+"/salary-monthly"+suffix));
        QVERIFY(workspace->OpenScenario("annual-planning"));ConfirmAnnualSocial(workspace,1);
        workspace->findChild<QLineEdit*>("smartTaxInput_gross")->setText("500000");
        workspace->findChild<QLineEdit*>("smartTaxInput_fund")->clear();
        workspace->findChild<QLineEdit*>("smartTaxInput_special")->setText("3000");QTest::qWait(30);
        QVERIFY(window.grab().save(capture+"/annual-empty-fund"+suffix));
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();
        QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);QTest::qWait(300);
        QVERIFY(!workspace->ResultHtml().isEmpty());QVERIFY(window.grab().save(capture+"/annual-result"+suffix));
    }
}

void SmartTaxTest::deductionRulesAndPeriods()
{
    const QString data=QFINDTESTDATA("../app/deduction-items/rules.json");QVERIFY(!data.isEmpty());
    qputenv("SYY_DEDUCTION_RULES_DATA",data.toLocal8Bit());
    const DeductionRules rules=DeductionItems::Load();QVERIFY(rules.IsValid());
    QJsonObject state=DeductionItems::DefaultState();
    DeductionResult result=DeductionItems::Calculate(rules,state);QVERIFY(result.ok);
    QCOMPARE(result.previewMonthlyCents,qint64(1050000));
    QCOMPARE(result.monthlySpecialCents,qint64(890000));
    QCOMPARE(result.monthlyOtherCents,qint64(130000));
    QCOMPARE(result.annualCertificateCents,qint64(360000));
    QCOMPARE(result.AnnualCents(6),qint64(6480000));
    QCOMPARE(result.AnnualCents(12),qint64(12600000));
    QJsonObject baby=state["baby"].toObject();baby["selected"]=false;state["baby"]=baby;
    QCOMPARE(DeductionItems::Calculate(rules,state).previewMonthlyCents,qint64(850000));
    baby["selected"]=true;state["baby"]=baby;
    baby["count"]=2;baby["shared"]=true;state["baby"]=baby;
    QCOMPARE(DeductionItems::Calculate(rules,state).previewMonthlyCents,qint64(1050000));
    baby["count"]=0;state["baby"]=baby;QVERIFY(!DeductionItems::Calculate(rules,state).ok);
    baby["count"]=1;baby["shared"]=false;state["baby"]=baby;
    QJsonObject child=state["child"].toObject();child["count"]=3;child["shared"]=true;state["child"]=child;
    QJsonObject loan=state["housing_loan"].toObject();loan["selected"]=true;loan["shared"]=true;state["housing_loan"]=loan;
    QJsonObject rent=state["housing_rent"].toObject();rent["selected"]=false;state["housing_rent"]=rent;
    QJsonObject medical=state["medical"].toObject();medical["annual_amount"]=4004;state["medical"]=medical;
    QJsonObject other=state["supplements"].toObject();other["annuity_amount"]=50;
    other["deferred_annuity_amount"]=60;state["supplements"]=other;
    result=DeductionItems::Calculate(rules,state);QVERIFY(result.ok);
    QCOMPARE(result.previewMonthlyCents,qint64(984367));
    QCOMPARE(result.annualMedicalCents,qint64(400400));
    QCOMPARE(result.AnnualCents(6)-result.WithholdingCents(6),qint64(400400));
    QCOMPARE(result.AnnualCents(12)-result.WithholdingCents(12),qint64(400400));
    rent["selected"]=true;state["housing_rent"]=rent;
    QVERIFY(!DeductionItems::Calculate(rules,state).ok);
    rent["selected"]=false;state["housing_rent"]=rent;
    QJsonObject elderly=state["elderly"].toObject();elderly["only_child"]=false;elderly["amount"]=1500.01;state["elderly"]=elderly;
    QVERIFY(!DeductionItems::Calculate(rules,state).ok);
    elderly["amount"]=1500;state["elderly"]=elderly;
    QVERIFY(DeductionItems::Calculate(rules,state).ok);
    elderly["amount"]=-1;state["elderly"]=elderly;
    QVERIFY(!DeductionItems::Calculate(rules,state).ok);
    elderly["amount"]=1500;state["elderly"]=elderly;
    other["deferred_annuity_amount"]=1000.01;state["supplements"]=other;
    QVERIFY(!DeductionItems::Calculate(rules,state).ok);
    other["deferred_annuity_amount"]=1000;other["health_insurance_amount"]=200.01;
    state["supplements"]=other;QVERIFY(!DeductionItems::Calculate(rules,state).ok);
    other["health_insurance_amount"]=200;state["supplements"]=other;
    medical["annual_amount"]=80000;state["medical"]=medical;
    QVERIFY(DeductionItems::Calculate(rules,state).ok);
    medical["annual_amount"]=80000.01;state["medical"]=medical;
    QVERIFY(!DeductionItems::Calculate(rules,state).ok);
    state["unknown"]=true;QVERIFY(!DeductionItems::Calculate(rules,state).ok);
    QTemporaryDir directory;QVERIFY(directory.isValid());
    const QString updated=directory.filePath("rules.json");QVERIFY(QFile::copy(data,updated));
    qputenv("SYY_DEDUCTION_RULES_DATA",updated.toLocal8Bit());
    DeductionSnapshot old;old.confirmed=true;old.eligibilityReviewed=true;
    old.rules=DeductionItems::Load();old.state=DeductionItems::DefaultState();
    QFile source(updated);QVERIFY(source.open(QIODevice::ReadOnly));
    QJsonObject document=QJsonDocument::fromJson(source.readAll()).object();source.close();
    document["version"]=2;QVERIFY(source.open(QIODevice::WriteOnly|QIODevice::Truncate));
    source.write(QJsonDocument(document).toJson());source.close();
    QVERIFY(!DeductionItems::IsCurrent(old));
    QCOMPARE(DeductionItems::Load().version,2);
    DeductionItemsDialog reopened(old);
    QVERIFY(reopened.findChild<QLabel*>("deductionStatus")->text().contains(QStringLiteral("版本")));
    qunsetenv("SYY_DEDUCTION_RULES_DATA");
}

void SmartTaxTest::deductionDialogState()
{
    const QString data=QFINDTESTDATA("../app/deduction-items/rules.json");QVERIFY(!data.isEmpty());
    qputenv("SYY_DEDUCTION_RULES_DATA",data.toLocal8Bit());
    DeductionSnapshot empty;
    DeductionItemsDialog dialog(empty);dialog.show();QTest::qWait(80);
    QCOMPARE(dialog.size(),QSize(838,724));
    QVERIFY(!(dialog.windowFlags()&Qt::FramelessWindowHint));
    QCOMPARE(dialog.findChild<QLabel*>("deductionMonthlyTotal")->text(),QStringLiteral("10500.00"));
    QCOMPARE(dialog.findChildren<QWidget*>(QRegularExpression("deductionRow_.*")).size(),8);
    if(!qgetenv("SYY_DEDUCTION_SCREENSHOT_DIR").isEmpty()) {
        const QString dir=QString::fromLocal8Bit(qgetenv("SYY_DEDUCTION_SCREENSHOT_DIR"));
        const QString suffix=qgetenv("QT_SCALE_FACTOR").isEmpty()?QStringLiteral("838x724"):QStringLiteral("125pct");
        QVERIFY(dialog.grab().save(dir+"/deduction-qt-"+suffix+".png"));
    }
    auto loan=dialog.findChild<QCheckBox*>("deduction_housing_loan.selected");QVERIFY(loan);
    auto rent=dialog.findChild<QCheckBox*>("deduction_housing_rent.selected");QVERIFY(rent);
    loan->click();QVERIFY(loan->isChecked());QVERIFY(!rent->isChecked());
    rent->click();QVERIFY(rent->isChecked());QVERIFY(!loan->isChecked());
    auto baby=dialog.findChild<QCheckBox*>("deduction_baby.selected");QVERIFY(baby);
    baby->click();QVERIFY(!dialog.findChild<QSpinBox*>("deduction_baby_count")->isEnabled());
    QCOMPARE(dialog.findChild<QLabel*>("deductionMonthlyTotal")->text(),QStringLiteral("8500.00"));
    dialog.findChild<QPushButton*>("deductionCancel")->click();QCOMPARE(dialog.result(),int(QDialog::Rejected));
    QVERIFY(!dialog.Selection().confirmed);
    DeductionItemsDialog confirmed(empty);confirmed.show();QTest::qWait(20);
    QTimer::singleShot(20,&confirmed,[](){
        for(QWidget* widget:QApplication::topLevelWidgets())
            if(auto box=qobject_cast<QMessageBox*>(widget))if(box->isVisible())box->button(QMessageBox::Yes)->click();
    });
    confirmed.findChild<QPushButton*>("deductionConfirm")->click();
    QVERIFY2(confirmed.Selection().confirmed,qPrintable(confirmed.findChild<QLabel*>("deductionStatus")->text()));
    QVERIFY(confirmed.Selection().eligibilityReviewed);
    QVERIFY(DeductionItems::IsCurrent(confirmed.Selection()));
    DeductionItemsDialog reopened(confirmed.Selection());
    QCOMPARE(reopened.findChild<QLabel*>("deductionMonthlyTotal")->text(),QStringLiteral("10500.00"));
    qunsetenv("SYY_DEDUCTION_RULES_DATA");
}

void SmartTaxTest::deductionAnnualBridge()
{
    const QString data=QFINDTESTDATA("../app/deduction-items/rules.json");QVERIFY(!data.isEmpty());
    qputenv("SYY_DEDUCTION_RULES_DATA",data.toLocal8Bit());
    DeductionSnapshot snapshot;snapshot.confirmed=true;snapshot.eligibilityReviewed=true;
    snapshot.rules=DeductionItems::Load();
    snapshot.state=DeductionItems::DefaultState();
    QJsonObject medical=snapshot.state["medical"].toObject();medical["annual_amount"]=4004;
    snapshot.state["medical"]=medical;snapshot.result=DeductionItems::Calculate(snapshot.rules,snapshot.state);
    SmartTaxRequest request=Example("annual-planning");request.values["gross"]=300000;
    request.values["special"]=snapshot.result.monthlySpecialCents/100.0;request.deductions=snapshot;
    request.values["months"]=6;
    SmartTaxResult six=SmartTaxEngine::Calculate(request);QVERIFY2(six.ok,qPrintable(six.error));
    QCOMPARE(Value(six,"deductionAnnualMedical"),4004.0);
    QCOMPARE(Value(six,"deductionAnnualTotal"),68804.0);
    request.values["months"]=12;
    SmartTaxResult twelve=SmartTaxEngine::Calculate(request);QVERIFY2(twelve.ok,qPrintable(twelve.error));
    QCOMPARE(Value(twelve,"deductionAnnualMedical"),4004.0);
    QCOMPARE(Value(twelve,"deductionAnnualTotal"),130004.0);
    QVERIFY(twelve.detailHtml.contains(QStringLiteral("大病医疗仅计年度汇算")));
    request.unit=SmartTaxRequest::TenThousandYuan;
    for(auto it=request.values.begin();it!=request.values.end();++it)
        for(const auto& f:SmartTaxEngine::Scenarios())if(f.id=="annual-planning")
            for(const SmartTaxField& field:f.fields)if(field.id==it.key() && field.kind==SmartTaxField::Money)it.value()/=10000.0;
    SmartTaxResult wan=SmartTaxEngine::Calculate(request);QVERIFY2(wan.ok,qPrintable(wan.error));
    QCOMPARE(Value(wan,"deductionAnnualTotal"),130004.0);
    snapshot.rules.version+=1;request.deductions=snapshot;
    QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    snapshot.rules.version-=1;request.deductions=snapshot;
    AnnualPlanningController controller;
    int completed=0;
    connect(&controller,&AnnualPlanningController::Completed,this,[&completed](const SmartTaxResult&){++completed;});
    SmartTaxRequest queued=Example("annual-planning");queued.values["gross"]=300000;
    queued.values["special"]=snapshot.result.monthlySpecialCents/100.0;
    QVERIFY(controller.Start(queued.values,nullptr,&snapshot));
    controller.Invalidate();
    QTRY_VERIFY_WITH_TIMEOUT(!controller.IsBusy(),30000);
    QCOMPARE(completed,0);
    const QString socialData=QFINDTESTDATA("../app/assets/social-contribution/regions.json");
    QVERIFY(!socialData.isEmpty());qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",socialData.toLocal8Bit());
    QList<SocialContributionRules> regions;QString socialError;
    QVERIFY2(SocialContribution::Load(&regions,&socialError),qPrintable(socialError));
    SmartTaxRequest combined=Example("annual-planning");combined.values["gross"]=300000;
    combined.values["special"]=snapshot.result.monthlySpecialCents/100.0;
    combined.values["linked"]=2;combined.deductions=snapshot;
    combined.hasSocialRules=true;combined.socialRules=regions.first();
    const SmartTaxResult linked=SmartTaxEngine::Calculate(combined);QVERIFY2(linked.ok,qPrintable(linked.error));
    QCOMPARE(Value(linked,"deductionAnnualMedical"),4004.0);
    QVERIFY(Value(linked,"adjustedSocial")>0);
    qunsetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
    qunsetenv("SYY_DEDUCTION_RULES_DATA");
}

void SmartTaxTest::deductionWorkspaceEntry()
{
    const QString data=QFINDTESTDATA("../app/deduction-items/rules.json");QVERIFY(!data.isEmpty());
    qputenv("SYY_DEDUCTION_RULES_DATA",data.toLocal8Bit());
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("annual-planning"));
    auto edit=workspace->findChild<QToolButton*>("smartTaxFieldHelp_special");QVERIFY(edit);
    QVERIFY(edit->isEnabled());
    QTimer::singleShot(0,&window,[&window](){
        auto dialog=window.findChild<DeductionItemsDialog*>();
        if(dialog) {
            QTimer::singleShot(20,&window,[](){
                for(QWidget* widget:QApplication::topLevelWidgets())
                    if(auto box=qobject_cast<QMessageBox*>(widget))if(box->isVisible())box->button(QMessageBox::Yes)->click();
            });
            dialog->findChild<QPushButton*>("deductionConfirm")->click();
        }
    });
    edit->click();
    auto special=workspace->findChild<QLineEdit*>("smartTaxInput_special");QVERIFY(special);
    QCOMPARE(special->text(),QStringLiteral("8900.00"));
    QVERIFY(workspace->OpenScenario("salary"));
    QVERIFY(workspace->OpenScenario("annual-planning"));
    special=workspace->findChild<QLineEdit*>("smartTaxInput_special");QVERIFY(special);
    QCOMPARE(special->text(),QStringLiteral("8900.00"));
    QTimer::singleShot(0,&window,[&window](){
        auto dialog=window.findChild<DeductionItemsDialog*>();
        if(dialog)dialog->findChild<QPushButton*>("deductionCancel")->click();
    });
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_special")->click();
    QCOMPARE(special->text(),QStringLiteral("8900.00"));
    special->setText(QStringLiteral("1234.00"));
    QCOMPARE(special->text(),QStringLiteral("1234.00"));
    qunsetenv("SYY_DEDUCTION_RULES_DATA");
}

void SmartTaxTest::secondaryModuleViewport()
{
    MainWindow window;
    window.show();
    window.resize(1248, 828);
    auto modules = window.findChild<QListWidget*>("moduleList");
    QVERIFY(modules);
    for (const QString& moduleId : {QStringLiteral("financial-statements"),
                                     QStringLiteral("purchase-sales-invoices")})
    {
        int row = -1;
        for (int index = 0; index < modules->count(); ++index)
            if (modules->item(index)->data(Qt::UserRole).toString() == moduleId) row = index;
        QVERIFY(row >= 0);
        modules->setCurrentRow(row);
        QTest::qWait(50);
        AnalysisWorkspace* workspace = nullptr;
        for (AnalysisWorkspace* candidate : window.findChildren<AnalysisWorkspace*>())
            if (candidate->ModuleId() == moduleId) workspace = candidate;
        QVERIFY(workspace && workspace->isVisible());
        QScrollArea* area = nullptr;
        for (QWidget* parent = workspace->parentWidget(); parent; parent = parent->parentWidget())
            if ((area = qobject_cast<QScrollArea*>(parent))) break;
        QVERIFY(area);
        qInfo() << "SECONDARY_MODULE_SCROLL" << moduleId
                << area->verticalScrollBar()->maximum() << area->horizontalScrollBar()->maximum();
        QCOMPARE(area->verticalScrollBar()->maximum(), 0);
        QCOMPARE(area->horizontalScrollBar()->maximum(), 0);
        for (FileSlotWidget* slot : workspace->findChildren<FileSlotWidget*>())
        {
            if (moduleId == QStringLiteral("financial-statements"))
            {
                QVERIFY(!slot->isVisible());
                continue;
            }
            QVERIFY(slot->isVisible());
            QVERIFY(slot->height() <= 96);
            auto browse = slot->findChild<QPushButton*>("secondaryButton");
            QVERIFY(browse && browse->isVisible());
            QVERIFY(browse->mapTo(slot, QPoint(browse->width(), browse->height())).x() <= slot->width());
        }
        if (moduleId == QStringLiteral("financial-statements"))
        {
            auto importButton = workspace->findChild<QPushButton*>("financialImportButton");
            QVERIFY(importButton && importButton->isVisible());
            auto dashboard = workspace->findChild<QFrame*>("financialOverview");
            QVERIFY(dashboard && dashboard->isVisible());
            QCOMPARE(dashboard->findChildren<QLabel*>("financialOverviewValue").size(), 8);
        }
        else
        {
            auto tabs = workspace->findChild<QTabWidget*>("invoiceWorkflowTabs");
            QVERIFY(tabs && tabs->count() == 4);
            auto batchTable = tabs->widget(0)->findChild<QTableWidget*>("invoiceBatchUnavailableTable");
            QVERIFY(batchTable && batchTable->columnCount() == 6);
            QCOMPARE(tabs->widget(0)->findChildren<QFrame*>("invoiceUnavailableCapability").count(), 4);
            for (int tab = 0; tab < tabs->count(); ++tab)
            {
                tabs->setCurrentIndex(tab);
                QTest::qWait(20);
                qInfo() << "SECONDARY_INVOICE_TAB_SCROLL" << tab << area->verticalScrollBar()->maximum();
                QCOMPARE(area->verticalScrollBar()->maximum(), 0);
                if (tab != 1) QCOMPARE(tabs->widget(tab)->findChildren<QPushButton*>().count(), 0);
            }
        }
    }
}

void SmartTaxTest::libraryRecordingViewport()
{
    if (qgetenv("SYY_LIBRARY_PATH").isEmpty()) QSKIP("Set SYY_LIBRARY_PATH to exercise local materials.");
    MainWindow window;
    window.show(); window.resize(1248, 828);
    QListWidget* modules = window.findChild<QListWidget*>("moduleList"); QVERIFY(modules);
    for (const QString& id : {QStringLiteral("contract-library"), QStringLiteral("tax-library")}) {
        modules->setCurrentRow(ModuleRow(modules, id));
        QTest::qWait(120);
        LibraryWorkspace* workspace = nullptr;
        for (LibraryWorkspace* page : window.findChildren<LibraryWorkspace*>())
            if (page->isVisible()) workspace = page;
        QVERIFY(workspace);
        QScrollArea* outer = nullptr;
        for (QWidget* parent = workspace->parentWidget(); parent; parent = parent->parentWidget())
            if ((outer = qobject_cast<QScrollArea*>(parent))) break;
        if (outer) {
            QCOMPARE(outer->verticalScrollBar()->maximum(), 0);
            QCOMPARE(outer->horizontalScrollBar()->maximum(), 0);
        }
        if (id == QStringLiteral("contract-library")) {
            QListWidget* grid = workspace->findChild<QListWidget*>("libraryContractGrid");
            QVERIFY(grid && grid->isVisible());
            QCOMPARE(grid->count(), 10);
            QCOMPARE(grid->verticalScrollBar()->maximum(), 0);
        } else {
            QTreeWidget* files = workspace->findChild<QTreeWidget*>("libraryFiles");
            QVERIFY(files && files->isHidden());
            QCOMPARE(files->topLevelItemCount(), 149);
            QLabel* pdf = workspace->findChild<QLabel*>("libraryPdfPage");
            QVERIFY(pdf && pdf->isVisible() && pdf->pixmap() && !pdf->pixmap()->isNull());
        }
        if (qEnvironmentVariableIntValue("SYY_CAPTURE")) {
            QDir().mkpath("capture");
            const QString file = id == QStringLiteral("contract-library")
                ? QStringLiteral("capture/u5-contract-recording-1248.png")
                : QStringLiteral("capture/u5-library-recording-1248.png");
            QVERIFY(window.grab().save(file));
        }
    }
}

void SmartTaxTest::recordingComparisonGeometry()
{
    MainWindow window;window.show();window.resize(1248,828);
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    const bool capture=qEnvironmentVariableIntValue("SYY_CAPTURE");
    if(capture)QDir().mkpath("capture");
    for(const QString& id:{QStringLiteral("income-forms"),QStringLiteral("intermediary")}) {
        QVERIFY(workspace->OpenScenario(id));QTest::qWait(70);
        auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
        auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(form);
        qInfo()<<"COMPARISON_SCROLL"<<id<<"outer"<<outer->verticalScrollBar()->maximum()
            <<"form"<<form->verticalScrollBar()->maximum()<<"viewport"<<form->viewport()->size()
            <<"contents"<<form->widget()->size();
        QCOMPARE(outer->verticalScrollBar()->maximum(),0);
        QCOMPARE(form->verticalScrollBar()->maximum(),0);
        auto cards=workspace->findChild<QWidget*>("smartTaxModeCards");QVERIFY(cards);
        if(id=="income-forms") {
            auto check=workspace->findChild<QCheckBox*>("smartTaxExtraSocialCheckbox");QVERIFY(check);
            QVERIFY(check->isVisible() && check->height()<=26);
            auto description=workspace->findChild<QLabel*>("pageDescription");QVERIFY(description);
            QCOMPARE(description->text(),QStringLiteral("四类缴纳个税方式对比测算；这里只考虑全年只取得其中某一项收入，不考虑同时取得多种收入的组合情况"));
            QVERIFY(description->fontMetrics().width(description->text())<=description->width());
            const QMap<QString,QString> labels={{"gross",QStringLiteral("税前年收入总额")},
                {"social",QStringLiteral("每月社保个人承担")},
                {"fund",QStringLiteral("每月公积金个人承担")},
                {"special",QStringLiteral("每月专项附加扣除金额")},
                {"assessedRate",QStringLiteral("个税税率")},
                {"exemptAmount",QStringLiteral("个税免税额度")},
                {"cost",QStringLiteral("一年能取得的有效成本费用")}};
            for(auto it=labels.constBegin();it!=labels.constEnd();++it) {
                auto cell=workspace->findChild<QWidget*>("smartTaxField_"+it.key());QVERIFY(cell);
                auto label=cell->findChild<QLabel*>("smartTaxFieldLabel");QVERIFY(label);
                QCOMPARE(label->text(),it.value());
                QVERIFY(label->fontMetrics().width(label->text())<=label->width());
                auto unit=cell->findChild<QLabel*>("smartTaxOriginalUnit_"+it.key());QVERIFY(unit);
                const QString expected=it.key()=="assessedRate"?QStringLiteral("%"):
                    it.key()=="exemptAmount"?QStringLiteral("元/月"):QStringLiteral("元");
                QCOMPARE(unit->text(),expected);
                QVERIFY(unit->isVisible());
                QVERIFY(unit->fontMetrics().width(unit->text())<=unit->width());
                auto input=workspace->findChild<QWidget*>("smartTaxInput_"+it.key());QVERIFY(input);
                QVERIFY(unit->mapTo(&window,QPoint()).x()>=input->mapTo(&window,QPoint()).x()+input->width());
            }
            auto exempt=qobject_cast<QLineEdit*>(workspace->findChild<QWidget*>("smartTaxInput_exemptAmount"));
            QVERIFY(exempt);
            QCOMPARE(exempt->text(),QStringLiteral("20000.00"));
            QVERIFY(exempt->fontMetrics().width(exempt->text())+10<=exempt->width());
            auto exemptHelp=workspace->findChild<QToolButton*>("smartTaxFieldHelp_exemptAmount");
            QVERIFY(!exemptHelp);
            for(auto button:workspace->findChildren<QToolButton*>())QVERIFY(button->text()!=QStringLiteral("?"));
        }
        if(id=="intermediary") {
            auto gross=workspace->findChild<QLineEdit*>("smartTaxInput_gross");QVERIFY(gross);
            QVERIFY(gross->text().isEmpty());
            auto socialMode=workspace->findChild<QComboBox*>("smartTaxInput_socialMode");QVERIFY(socialMode);
            QCOMPARE(socialMode->currentData().toInt(),0);
            auto exempt=workspace->findChild<QLineEdit*>("smartTaxInput_exemptAmount");QVERIFY(exempt);
            QCOMPARE(exempt->text(),QStringLiteral("20000.00"));
            QCOMPARE(workspace->findChild<QLabel*>("pageTitle")->text(),
                QStringLiteral("6种模式接收居间费税负水平对比（单位：元）"));
            const QMap<QString,QString> labels={{"assessedRate",QStringLiteral("个税税率")},
                {"exemptAmount",QStringLiteral("个税免税额度")},{"cost",QStringLiteral("一年能取得的有效成本费用")},
                {"partnershipCost",QStringLiteral("一年能取得的有效成本费用")},{"companyCost",QStringLiteral("年成本费用")},
                {"bossSalary",QStringLiteral("年老板工资")}};
            for(auto it=labels.constBegin();it!=labels.constEnd();++it) {
                auto cell=workspace->findChild<QWidget*>("smartTaxField_"+it.key());QVERIFY(cell);
                auto label=cell->findChild<QLabel*>("smartTaxFieldLabel");QVERIFY(label);
                QCOMPARE(label->text(),it.value());
                QVERIFY(label->fontMetrics().width(label->text())<=label->width());
                auto unit=cell->findChild<QLabel*>("smartTaxOriginalUnit_"+it.key());QVERIFY(unit);
                QCOMPARE(unit->text(),it.key()=="assessedRate"?QStringLiteral("%"):
                    it.key()=="exemptAmount"?QStringLiteral("元/月"):QStringLiteral("元"));
                QVERIFY(unit->isVisible());
                auto input=cell->findChild<QLineEdit*>("smartTaxInput_"+it.key());QVERIFY(input);
                QVERIFY(input->fontMetrics().width(input->text())+10<=input->width());
                QVERIFY(unit->mapTo(cell,QPoint(unit->width(),0)).x()<=cell->width());
                QVERIFY(cell->mapTo(cell->parentWidget(),QPoint(cell->width(),0)).x()<=
                    cell->parentWidget()->width());
            }
            auto boss=workspace->findChild<QLineEdit*>("smartTaxInput_bossSalary");QVERIFY(boss);
            QVERIFY(boss->accessibleName().contains(QStringLiteral("全年工资及年终奖")));
            QVERIFY(boss->toolTip().contains(QStringLiteral("一整年")));
        }
        qInfo()<<"COMPARISON_GEOMETRY"<<id<<"cards"<<cards->mapTo(&window,QPoint())<<cards->size();
        const int count=id=="income-forms"?4:6;
        const QList<int> recordingTop=id=="income-forms"?QList<int>{321,321,559,559}:
            QList<int>{241,241,433,433,625,625};
        const QList<int> recordingLeft=id=="income-forms"?QList<int>{236,720,236,720}:
            QList<int>{200,703,200,703,200,703};
        for(int index=0;index<count;++index) {
            auto browser=workspace->findChild<QTextBrowser*>("smartTaxModeResult"+QString::number(index));
            QVERIFY(browser && browser->isVisible());
            QCOMPARE(browser->accessibleDescription(),QStringLiteral("尚未测算"));
            qInfo()<<"COMPARISON_BROWSER"<<id<<index<<browser->mapTo(&window,QPoint())<<browser->size()
                <<"card"<<browser->parentWidget()->mapTo(&window,QPoint())<<browser->parentWidget()->size();
            const QPoint topLeft=browser->mapTo(&window,QPoint());
            if(id=="income-forms") QVERIFY(qAbs(topLeft.y()-recordingTop[index])<=5);
            else {
                // The compact input rows change the old absolute Y positions.
                // Preserve the six equal panes, alignment, and non-overlap contract.
                auto previous=workspace->findChild<QTextBrowser*>("smartTaxModeResult"+QString::number(qMax(0,index-2)));
                if(index>=2) QVERIFY(topLeft.y()>=previous->mapTo(&window,QPoint(0,previous->height())).y());
                if(index%2) {
                    auto left=workspace->findChild<QTextBrowser*>("smartTaxModeResult"+QString::number(index-1));
                    QCOMPARE(topLeft.y(),left->mapTo(&window,QPoint()).y());
                    QCOMPARE(browser->height(),left->height());
                }
                QVERIFY(topLeft.y()+browser->height()<=cards->mapTo(&window,QPoint(0,cards->height())).y());
                QVERIFY(browser->document()->size().height()<=browser->viewport()->height());
                QCOMPARE(browser->horizontalScrollBar()->maximum(),0);
            }
            QVERIFY(qAbs(topLeft.x()-recordingLeft[index])<=4);
            QCOMPARE(browser->verticalScrollBar()->maximum(),0);
        }
        for(const QString& field:id=="income-forms"?QStringList{"laborPayment","assessedRate","exemptAmount","cost"}:
                QStringList{"assessedRate","exemptAmount","cost","partnershipCost","companyCost","bossSalary"}) {
            auto input=workspace->findChild<QWidget*>("smartTaxInput_"+field);QVERIFY(input);
            qInfo()<<"COMPARISON_INPUT"<<id<<field<<input->mapTo(&window,QPoint())<<input->size()
                <<"cell"<<input->parentWidget()->size();
            QVERIFY(input->height()<=26);
        }
        if(capture)QVERIFY(window.grab().save(QStringLiteral("capture/u7-8-%1-empty-1248.png").arg(id)));
        if(id=="intermediary")
            workspace->findChild<QLineEdit*>("smartTaxInput_gross")->setText(QStringLiteral("100000.00"));
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
        calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(!workspace->ResultHtml().isEmpty());
        auto openReport=workspace->findChild<QPushButton*>("smartTaxOpenReport");QVERIFY(openReport);
        QVERIFY(openReport->isEnabled());
        QCOMPARE(openReport->isVisible(),id=="intermediary");
        if(id=="income-forms") {
            auto firstResult=workspace->findChild<QTextBrowser*>("smartTaxModeResult0");QVERIFY(firstResult);
            QCOMPARE(firstResult->contextMenuPolicy(),Qt::CustomContextMenu);
            QVERIFY(firstResult->toolTip().contains(QStringLiteral("打开完整报告")));
        }
        for(int index=0;index<count;++index) {
            auto browser=workspace->findChild<QTextBrowser*>("smartTaxModeResult"+QString::number(index));
            QTRY_COMPARE(browser->property("revealProgress").toInt(),100);
            QVERIFY(!browser->toPlainText().isEmpty());
            QCOMPARE(browser->verticalScrollBar()->maximum(),0);
        }
        if(capture)QVERIFY(window.grab().save(QStringLiteral("capture/u7-8-%1-result-1248.png").arg(id)));
        QCOMPARE(outer->verticalScrollBar()->maximum(),0);
        QCOMPARE(form->verticalScrollBar()->maximum(),0);
        auto gross=workspace->findChild<QLineEdit*>("smartTaxInput_gross");QVERIFY(gross);
        gross->setText(QString::number(gross->text().toDouble()+1));
        for(int index=0;index<count;++index) {
            auto browser=workspace->findChild<QTextBrowser*>("smartTaxModeResult"+QString::number(index));
            QCOMPARE(browser->accessibleDescription(),QStringLiteral("参数已变更，请重新计算"));
        }
    }
}

void SmartTaxTest::recordingIncomeFormsSocialOption()
{
    MainWindow window;window.show();window.resize(1248,828);
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("income-forms"));QTest::qWait(50);
    auto check=workspace->findChild<QCheckBox*>("smartTaxExtraSocialCheckbox");QVERIFY(check);
    auto option=workspace->findChild<QComboBox*>("smartTaxInput_extraSocial");QVERIFY(option);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    QVERIFY(check->isVisible());QVERIFY(!option->isVisible());
    QVERIFY(check->fontMetrics().width(check->text())+20<=check->width());
    QVERIFY(!check->isChecked());QCOMPARE(option->currentData().toInt(),0);
    calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    const QString included=workspace->ResultHtml();QVERIFY(!included.isEmpty());
    check->click();QVERIFY(check->isChecked());QCOMPARE(option->currentData().toInt(),1);
    QVERIFY(workspace->ResultHtml().isEmpty());
    calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->ResultHtml()!=included);
    QVERIFY(workspace->OpenScenario("salary"));
    QVERIFY(workspace->OpenScenario("income-forms"));
    check=workspace->findChild<QCheckBox*>("smartTaxExtraSocialCheckbox");QVERIFY(check);
    option=workspace->findChild<QComboBox*>("smartTaxInput_extraSocial");QVERIFY(option);
    QVERIFY(check->isChecked());QCOMPARE(option->currentData().toInt(),1);
    check->click();QVERIFY(!check->isChecked());QCOMPARE(option->currentData().toInt(),0);
    QVERIFY(workspace->OpenScenario("salary"));
    QVERIFY(workspace->OpenScenario("income-forms"));
    check=workspace->findChild<QCheckBox*>("smartTaxExtraSocialCheckbox");QVERIFY(check);
    option=workspace->findChild<QComboBox*>("smartTaxInput_extraSocial");QVERIFY(option);
    QVERIFY(!check->isChecked());QCOMPARE(option->currentData().toInt(),0);
}

void SmartTaxTest::incomeFormsCompleteResults()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("income-forms"));
    QTest::qWait(80);
    const QString captureDir=QString::fromLocal8Bit(qgetenv("SYY_INCOME_FORMS_CAPTURE_DIR"));
    if(!captureDir.isEmpty()) {QDir().mkpath(captureDir);QVERIFY(window.grab().save(captureDir+"/empty-1248.png"));}
    SmartTaxRequest sample=Example("income-forms");
    sample.values["region"]=1;sample.values["social"]=2011.28;
    sample.values["fund"]=2112.48;sample.values["special"]=5833.67;
    sample.values["extraSocial"]=1;sample.values["laborPayment"]=1;sample.values["cost"]=20000;
    QList<SmartTaxRequest> cases{sample,Example("income-forms")};
    for(int mode=1;mode<=2;++mode) {auto request=sample;request.values["socialMode"]=mode;cases<<request;}
    auto once=sample;once.values["laborPayment"]=0;cases<<once;
    auto longNotes=sample;longNotes.values["gross"]=1600000;longNotes.values["extraSocial"]=0;cases<<longNotes;
    auto upper=sample;upper.values["gross"]=5000000;cases<<upper;
    typedef void (*Form)(const QMap<QString,double>&,QStringList&,QString&);
    const Form forms[]={HistoricalSmartTaxDialogs::FormsSalary,HistoricalSmartTaxDialogs::FormsLabor,
        HistoricalSmartTaxDialogs::FormsFixed,HistoricalSmartTaxDialogs::FormsBooks};
    for(int caseIndex=0;caseIndex<cases.size();++caseIndex) {
        const auto request=cases[caseIndex];const auto result=SmartTaxEngine::Calculate(request);
        QVERIFY2(result.ok,qPrintable(result.error));
        for(auto it=request.values.constBegin();it!=request.values.constEnd();++it) {
            auto widget=workspace->findChild<QWidget*>("smartTaxInput_"+it.key());QVERIFY(widget);
            if(auto edit=qobject_cast<QLineEdit*>(widget))edit->setText(QString::number(it.value(),'f',2));
            else if(auto choice=qobject_cast<QComboBox*>(widget))choice->setCurrentIndex(choice->findData(it.value()));
        }
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
        calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(!workspace->ResultHtml().isEmpty());
        for(int index=0;index<4;++index) {
            QStringList paragraphs;QString error;forms[index](request.values,paragraphs,error);
            QVERIFY2(error.isEmpty(),qPrintable(error));
            QTextDocument expected;expected.setHtml(paragraphs.join('\n'));
            auto browser=workspace->findChild<QTextBrowser*>("smartTaxModeResult"+QString::number(index));QVERIFY(browser);
            QTRY_COMPARE(browser->property("revealProgress").toInt(),100);
            QCOMPARE(browser->toPlainText().simplified(),expected.toPlainText().simplified());
            QVERIFY(!browser->toPlainText().contains(QStringLiteral("原版计算过程与说明")));
            QCOMPARE(browser->verticalScrollBar()->maximum(),0);
            QCOMPARE(browser->horizontalScrollBar()->maximum(),0);
            QVERIFY2(browser->document()->documentLayout()->documentSize().height()<=browser->viewport()->height()+1,
                qPrintable(QStringLiteral("case %1 card %2: full document must fit viewport").arg(caseIndex).arg(index)));
            QWidget* child=browser;
            while(child!=&window && child->parentWidget()) {
                QWidget* parent=child->parentWidget();
                QVERIFY2(parent->rect().contains(QRect(child->mapTo(parent,QPoint()),child->size())),
                    qPrintable(child->objectName()+" exceeds "+parent->objectName()));
                child=parent;
            }
            const int scroll=browser->verticalScrollBar()->value();
            QWheelEvent wheel(QPointF(10,10),QPointF(browser->mapToGlobal(QPoint(10,10))),
                -120,Qt::NoButton,Qt::NoModifier,Qt::Vertical);
            QApplication::sendEvent(browser->viewport(),&wheel);
            QCOMPARE(browser->verticalScrollBar()->value(),scroll);
        }
        if(caseIndex==0) {
            QVERIFY(workspace->ResultHtml().contains(QStringLiteral("7011.08")));
            QVERIFY(workspace->ResultHtml().contains(QStringLiteral("11279.10")));
            QVERIFY(workspace->ResultHtml().contains(QStringLiteral("9749.60")));
            if(!captureDir.isEmpty())QVERIFY(window.grab().save(captureDir+"/reference-1248.png"));
            window.resize(1360,860);QTest::qWait(80);
            for(int index=0;index<4;++index) {
                auto browser=workspace->findChild<QTextBrowser*>("smartTaxModeResult"+QString::number(index));QVERIFY(browser);
                QCOMPARE(browser->verticalScrollBar()->maximum(),0);
                QVERIFY(browser->document()->documentLayout()->documentSize().height()<=browser->viewport()->height()+1);
            }
            if(!captureDir.isEmpty())QVERIFY(window.grab().save(captureDir+"/reference-1360.png"));
            window.resize(1248,828);QTest::qWait(80);
        }
        if(caseIndex==5 && !captureDir.isEmpty())QVERIFY(window.grab().save(captureDir+"/conditional-notes-1248.png"));
    }
    for(const QString& id:{QStringLiteral("gross"),QStringLiteral("social"),QStringLiteral("fund"),
            QStringLiteral("special"),QStringLiteral("assessedRate"),QStringLiteral("exemptAmount"),QStringLiteral("cost")}) {
        auto edit=workspace->findChild<QLineEdit*>("smartTaxInput_"+id);QVERIFY(edit);
        QVERIFY(edit->alignment()&Qt::AlignLeft);
        QVERIFY(edit->fontMetrics().width(edit->text())+10<=edit->width());
    }
    const auto moneyRect=[workspace,&window](const QString& id){
        auto input=workspace->findChild<QLineEdit*>("smartTaxInput_"+id);
        return QRect(input->mapTo(&window,QPoint()),input->size());
    };
    QCOMPARE(moneyRect("gross").left(),moneyRect("social").left());
    QCOMPARE(moneyRect("gross").right(),moneyRect("fund").right());
    for(const QString& id:{QStringLiteral("fund"),QStringLiteral("special")}) {
        const QRect rect=moneyRect(id);
        QCOMPARE(rect.top(),moneyRect("social").top());
        QVERIFY(qAbs(rect.width()-moneyRect("social").width())<=1);
        QCOMPARE(rect.height(),moneyRect("social").height());
    }
    for(auto button:workspace->findChildren<QToolButton*>())QVERIFY(button->text()!=QStringLiteral("?"));
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);
    unit->setCurrentIndex(1);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();
    QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);QVERIFY(!workspace->ResultHtml().isEmpty());
    for(int index=0;index<4;++index) {
        auto browser=workspace->findChild<QTextBrowser*>("smartTaxModeResult"+QString::number(index));QVERIFY(browser);
        QCOMPARE(browser->verticalScrollBar()->maximum(),0);
    }
    auto invalid=sample;invalid.values["gross"]=0;QVERIFY(!SmartTaxEngine::Calculate(invalid).ok);
    invalid.values["gross"]=-1;QVERIFY(!SmartTaxEngine::Calculate(invalid).ok);
    invalid.values["gross"]=5000000.01;QVERIFY(SmartTaxEngine::Calculate(invalid).ok);
    invalid.values["gross"]=1000000000.01;QVERIFY(!SmartTaxEngine::Calculate(invalid).ok);
    invalid=sample;invalid.values["gross"]=(sample.values["social"]+sample.values["fund"])*12;
    QVERIFY(SmartTaxEngine::Calculate(invalid).ok);
    invalid.values["gross"]-=0.01;QVERIFY(!SmartTaxEngine::Calculate(invalid).ok);
    QVERIFY(workspace->OpenScenario("salary"));QVERIFY(workspace->OpenScenario("income-forms"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_gross")->text(),QStringLiteral("500.000000"));
}

void SmartTaxTest::incomeFormsDialogWorkflow()
{
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
    qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(QFINDTESTDATA("../app/deduction-items/rules.json")));
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("annual-planning"));
    const QString annualSpecial=workspace->findChild<QLineEdit*>("smartTaxInput_special")->text();
    QVERIFY(workspace->OpenScenario("income-forms"));
    auto social=workspace->findChild<QLineEdit*>("smartTaxInput_social");QVERIFY(social);
    auto fund=workspace->findChild<QLineEdit*>("smartTaxInput_fund");QVERIFY(fund);
    const QString oldSocial=social->text(),oldFund=fund->text();bool socialSeen=false;
    auto edit=workspace->findChild<QToolButton*>("smartTaxFieldHelp_social");QVERIFY(edit);
    QTimer::singleShot(0,&window,[&](){
        if(auto dialog=window.findChild<SocialContributionDialog*>()) {socialSeen=true;dialog->reject();}
        else if(auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget()))dialog->reject();
    });
    edit->click();QVERIFY(socialSeen);QCOMPARE(social->text(),oldSocial);QCOMPARE(fund->text(),oldFund);
    SocialContributionRules selection;
    QTimer::singleShot(0,&window,[&](){
        auto dialog=window.findChild<SocialContributionDialog*>();QVERIFY(dialog);
        const QString captureDir=QString::fromLocal8Bit(qgetenv("SYY_INCOME_FORMS_CAPTURE_DIR"));
        if(!captureDir.isEmpty())QVERIFY(dialog->grab().save(captureDir+"/social-dialog.png"));
        dialog->findChild<QPushButton*>("socialConfirm")->click();selection=dialog->Selection();
    });
    edit->click();QVERIFY(selection.IsValid());
    const auto amounts=SocialContribution::Calculate(selection,0);
    QCOMPARE(social->text().toDouble(),amounts.employeeSocial/100.0);
    QCOMPARE(fund->text().toDouble(),amounts.employeeHousing/100.0);
    auto special=workspace->findChild<QLineEdit*>("smartTaxInput_special");QVERIFY(special);
    const QString oldSpecial=special->text();edit=workspace->findChild<QToolButton*>("smartTaxFieldHelp_special");QVERIFY(edit);
    QTimer::singleShot(0,&window,[&](){
        auto dialog=window.findChild<DeductionItemsDialog*>();QVERIFY(dialog);dialog->reject();
    });
    edit->click();QCOMPARE(special->text(),oldSpecial);
    DeductionSnapshot deductions;
    QTimer::singleShot(0,&window,[&](){
        auto dialog=window.findChild<DeductionItemsDialog*>();QVERIFY(dialog);
        const QString captureDir=QString::fromLocal8Bit(qgetenv("SYY_INCOME_FORMS_CAPTURE_DIR"));
        if(!captureDir.isEmpty())QVERIFY(dialog->grab().save(captureDir+"/deduction-dialog.png"));
        QTimer::singleShot(20,&window,[](){
            if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))box->button(QMessageBox::Yes)->click();
        });
        dialog->findChild<QPushButton*>("deductionConfirm")->click();deductions=dialog->Selection();
    });
    edit->click();QVERIFY(deductions.confirmed);
    QCOMPARE(special->text().toDouble(),deductions.result.monthlySpecialCents/100.0);
    QVERIFY(deductions.result.previewMonthlyCents>deductions.result.monthlySpecialCents);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();
    QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);QVERIFY(!workspace->ResultHtml().isEmpty());
    QTemporaryDir staleFiles;QVERIFY(staleFiles.isValid());
    const QByteArray socialData=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
    QFile source(QString::fromLocal8Bit(socialData));QVERIFY(source.open(QIODevice::ReadOnly));
    QJsonObject root=QJsonDocument::fromJson(source.readAll()).object();source.close();
    QJsonArray regions=root.value("regions").toArray();
    for(int index=0;index<regions.size();++index) {
        auto region=regions[index].toObject();region["version"]=region.value("version").toInt()+1;regions[index]=region;
    }
    root["regions"]=regions;QFile updatedSocial(staleFiles.path()+"/regions.json");
    QVERIFY(updatedSocial.open(QIODevice::WriteOnly));updatedSocial.write(QJsonDocument(root).toJson());updatedSocial.close();
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(updatedSocial.fileName()));
    calculate->click();QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->findChild<QLabel*>("smartTaxStatus")->text().contains(QStringLiteral("已更新")));
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",socialData);
    calculate->click();
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(updatedSocial.fileName()));
    QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(workspace->ResultHtml().isEmpty());
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",socialData);
    const QByteArray deductionData=qgetenv("SYY_DEDUCTION_RULES_DATA");
    source.setFileName(QString::fromLocal8Bit(deductionData));QVERIFY(source.open(QIODevice::ReadOnly));
    root=QJsonDocument::fromJson(source.readAll()).object();source.close();
    root["version"]=root.value("version").toInt()+1;QFile updatedDeductions(staleFiles.path()+"/deductions.json");
    QVERIFY(updatedDeductions.open(QIODevice::WriteOnly));updatedDeductions.write(QJsonDocument(root).toJson());updatedDeductions.close();
    qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(updatedDeductions.fileName()));
    calculate->click();QVERIFY(workspace->ResultHtml().isEmpty());
    qputenv("SYY_DEDUCTION_RULES_DATA",deductionData);
    calculate->click();
    qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(updatedDeductions.fileName()));
    QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(workspace->ResultHtml().isEmpty());
    qputenv("SYY_DEDUCTION_RULES_DATA",deductionData);
    const QString confirmedSpecial=special->text();
    QVERIFY(workspace->OpenScenario("annual-planning"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_special")->text(),annualSpecial);
    QVERIFY(workspace->OpenScenario("income-forms"));
    special=workspace->findChild<QLineEdit*>("smartTaxInput_special");QCOMPARE(special->text(),confirmedSpecial);
    special->setText("100.00");QVERIFY(workspace->ResultHtml().isEmpty());
    calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();
    QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);QVERIFY(!workspace->ResultHtml().isEmpty());
    WorkAuthorization denied;workspace->SetAuthorization(&denied);
    const QString beforeDenied=special->text();
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_special")->click();
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_social")->click();
    QVERIFY(!QApplication::activeModalWidget());QCOMPARE(special->text(),beforeDenied);
    calculate->click();QVERIFY(workspace->ResultHtml().isEmpty());
    workspace->SetAuthorization(nullptr);
    qunsetenv("SYY_SOCIAL_CONTRIBUTION_DATA");qunsetenv("SYY_DEDUCTION_RULES_DATA");
}

void SmartTaxTest::intermediaryReportContract()
{
    const auto normalized=[](QString text){return text.remove(QRegularExpression(QStringLiteral("[\\s\\x{fffc}]")));};
    auto request=Example("intermediary");
    request.values["gross"]=45646556;request.values["region"]=1;request.values["socialMode"]=2;
    request.values["payment"]=0;request.values["special"]=5833.67;request.values["assessedRate"]=1.5;
    request.values["exemptAmount"]=20000;request.values["cost"]=20000;
    request.values["companyCost"]=0;request.values["partnershipCost"]=0;request.values["bossSalary"]=0;
    request.values["salary"]=0;request.values["bonus"]=0;request.values["social"]=0;request.values["fund"]=0;
    // The original PDF sample exceeds the existing public engine's search cap.
    // Exercise the historical worker directly without relaxing that public cap.
    QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    QStringList original,withReport,parts;QString error;
    HistoricalSmartTaxWorkers::Intermediary(request.values,withReport,error,&parts);
    QVERIFY2(error.isEmpty(),qPrintable(error));QVERIFY(!parts.isEmpty());
    QString reportError;const QString html=IntermediaryReport::Render(parts,reportError);
    QVERIFY2(reportError.isEmpty(),qPrintable(reportError));
    QTextDocument document;document.setHtml(html);
    const QString actual=normalized(document.toPlainText());
    QFile evidence("intermediary-actual-report.txt");QVERIFY(evidence.open(QIODevice::WriteOnly));evidence.write(actual.toUtf8());evidence.close();
    // Exact normalized text oracle from the user-provided original PDF; keep its contents local.
    QCOMPARE(actual.size(),4324);
    QCOMPARE(QCryptographicHash::hash(actual.toUtf8(),QCryptographicHash::Sha256).toHex(),
        QByteArray("73daddb7e104262afb62fad7ef3f744beceaf40e283d50537a2c7495ef7685d8"));
    request=Example("intermediary");
    HistoricalSmartTaxWorkers::Intermediary(request.values,original,error);
    HistoricalSmartTaxWorkers::Intermediary(request.values,withReport=QStringList(),error,&parts);
    QCOMPARE(withReport,original);
    request.values["gross"]=0;parts<<"stale report";
    HistoricalSmartTaxWorkers::Intermediary(request.values,withReport,error,&parts);
    QVERIFY(!error.isEmpty());QVERIFY(parts.isEmpty());
    QString missingError;
    QVERIFY(IntermediaryReport::Render({"<img>:/report/rep/missing-intermediary-fixture.png"},missingError).isEmpty());
    QVERIFY(!missingError.isEmpty());
}

void SmartTaxTest::intermediaryCompleteResults()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("intermediary"));QTest::qWait(80);
    QVERIFY(!workspace->findChild<QDialog*>("smartTaxIntermediaryExtrasDialog"));
    auto extra=workspace->findChild<QPushButton*>("smartTaxExtraFields");QVERIFY(extra && extra->isHidden());
    auto compact=workspace->findChild<QWidget*>("smartTaxIntermediaryCompactFields");QVERIFY(compact);
    auto mode=workspace->findChild<QComboBox*>("smartTaxInput_socialMode");QVERIFY(mode);
    auto payment=workspace->findChild<QComboBox*>("smartTaxInput_payment");QVERIFY(payment);
    auto fieldInput=[workspace](const char* id){return workspace->findChild<QWidget*>(QStringLiteral("smartTaxInput_")+id);};
    for(const char* id:{"gross","region","socialMode","salary","bonus","social","fund","special"}) {
        QWidget* input=fieldInput(id);QVERIFY(input);
        input->setFocus();QApplication::processEvents();
        for(QWidget* parent=input->parentWidget();parent && parent!=compact;parent=parent->parentWidget())
            QVERIFY2(parent->rect().contains(QRect(input->mapTo(parent,QPoint()),input->size())),id);
    }
    QVERIFY(!workspace->findChild<QToolButton*>("smartTaxFieldHelp_gross"));
    QVERIFY(!workspace->findChild<QToolButton*>("smartTaxFieldHelp_region"));
    QVERIFY(!workspace->findChild<QToolButton*>("smartTaxFieldHelp_socialMode"));
    auto specialEdit=workspace->findChild<QToolButton*>("smartTaxFieldHelp_special");
    QVERIFY(specialEdit && !specialEdit->icon().isNull());
    auto elapsed=workspace->findChild<QLabel*>("bossIncomeElapsed");QVERIFY(elapsed && elapsed->isVisible());
    for(QAbstractButton* button:workspace->findChildren<QAbstractButton*>())
        QVERIFY2(!button->isVisible() || button->text()!=QStringLiteral("?"),qPrintable(button->objectName()));
    QVERIFY(!fieldInput("salary")->isHidden());QVERIFY(!fieldInput("bonus")->isHidden());
    QVERIFY(!fieldInput("social")->isHidden());QVERIFY(!fieldInput("fund")->isHidden());
    QVERIFY(fieldInput("months")->isHidden());QVERIFY(fieldInput("extraSocial")->isHidden());
    qobject_cast<QLineEdit*>(fieldInput("salary"))->setText("1234.56");
    mode->setCurrentIndex(mode->findData(1));
    QVERIFY(fieldInput("salary")->isHidden());QVERIFY(fieldInput("bonus")->isHidden());
    QVERIFY(!fieldInput("social")->isHidden());QVERIFY(!fieldInput("fund")->isHidden());
    QVERIFY(!fieldInput("months")->isHidden());QVERIFY(!fieldInput("extraSocial")->isHidden());
    QCOMPARE(qobject_cast<QLineEdit*>(fieldInput("salary"))->text(),QStringLiteral("1234.56"));
    mode->setCurrentIndex(mode->findData(2));
    QVERIFY(fieldInput("salary")->isHidden());QVERIFY(fieldInput("bonus")->isHidden());
    QVERIFY(fieldInput("social")->isHidden());QVERIFY(fieldInput("fund")->isHidden());
    QVERIFY(fieldInput("extraSocial")->isHidden());QVERIFY(fieldInput("months")->isHidden());
    payment->setCurrentIndex(payment->findData(1));QVERIFY(!fieldInput("months")->isHidden());
    mode->setCurrentIndex(mode->findData(0));
    QVERIFY(!fieldInput("salary")->isHidden());QVERIFY(fieldInput("extraSocial")->isHidden());
    mode->setCurrentIndex(mode->findData(2));payment->setCurrentIndex(payment->findData(0));
    auto request=Example("intermediary");request.values["gross"]=100000;request.values["socialMode"]=2;
    request.values["special"]=2000;request.values["cost"]=20000;
    for(auto it=request.values.begin();it!=request.values.end();++it) {
        auto input=workspace->findChild<QWidget*>("smartTaxInput_"+it.key());
        if(auto combo=qobject_cast<QComboBox*>(input))combo->setCurrentIndex(combo->findData(it.value()));
        else if(auto edit=qobject_cast<QLineEdit*>(input))edit->setText(QString::number(it.value(),'g',12));
    }
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);QTest::qWait(100);
    QVERIFY(elapsed->text().startsWith(QStringLiteral("计算耗时：")));
    const auto expected=SmartTaxEngine::Calculate(request);QVERIFY(expected.ok);QVERIFY(!expected.reportHtml.isEmpty());
    QVERIFY(workspace->ResultHtml()==expected.reportHtml);
    QStringList original;QString error;HistoricalSmartTaxWorkers::Intermediary(request.values,original,error);QVERIFY(error.isEmpty());
    QStringList fragments;QString current;
    for(const QString& part:original) {
        if(part.startsWith("<h3>")){if(!current.isEmpty())fragments<<current;current.clear();}
        else current+=part;
    }
    if(!current.isEmpty())fragments<<current;QCOMPARE(fragments.size(),6);
    for(int index=0;index<6;++index) {
        auto browser=workspace->findChild<QTextBrowser*>("smartTaxModeResult"+QString::number(index));QVERIFY(browser);
        QTextDocument oracle;oracle.setHtml(fragments[index]);
        QCOMPARE(browser->toPlainText().simplified(),oracle.toPlainText().simplified());
        qInfo()<<"INTERMEDIARY_FIT"<<index<<browser->viewport()->size()<<browser->document()->size()<<browser->property("intermediaryFontPixels");
        QVERIFY(browser->property("intermediaryResultFits").toBool());
        QCOMPARE(browser->verticalScrollBar()->maximum(),0);QCOMPARE(browser->horizontalScrollBar()->maximum(),0);
    }
    auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);QCOMPARE(outer->verticalScrollBar()->maximum(),0);
    auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(form);QCOMPARE(form->verticalScrollBar()->maximum(),0);
    auto report=workspace->findChild<QPushButton*>("smartTaxOpenReport");QVERIFY(report && report->isVisible() && report->isEnabled());
    QCOMPARE(report->text(),QStringLiteral("生成详细算税报告"));
    report->click();QTest::qWait(25);
    auto reportDialog=workspace->findChild<QDialog*>("intermediaryReportDialog");
    QVERIFY(reportDialog && reportDialog->isVisible());
    auto reportBody=reportDialog->findChild<QTextBrowser*>("intermediaryReportBody");QVERIFY(reportBody);
    QVERIFY(reportBody->toPlainText().contains(QStringLiteral("个人原先情况分析")));
    QVERIFY(reportBody->toPlainText().contains(QStringLiteral("注册有限公司接收居间费")));
    QRegularExpression imagePattern(QStringLiteral("src='(data:image/png;base64,[^']+)'"));
    auto images=imagePattern.globalMatch(expected.reportHtml);int imageCount=0;
    while(images.hasNext()) {
        const QUrl source(images.next().captured(1));
        const QImage bitmap=reportBody->document()->resource(QTextDocument::ImageResource,source).value<QImage>();
        QVERIFY(!bitmap.isNull());++imageCount;
    }
    QVERIFY(imageCount>=7);
    auto search=reportDialog->findChild<QLineEdit*>("intermediaryReportSearch");QVERIFY(search);
    search->setText(QStringLiteral("个人原先情况分析"));
    reportDialog->findChild<QPushButton*>("intermediaryReportFindNext")->click();
    QCOMPARE(reportBody->textCursor().selectedText(),search->text());
    const qreal originalHeight=reportBody->document()->size().height();
    reportDialog->findChild<QPushButton*>("intermediaryReportLarger")->click();
    QVERIFY(reportBody->document()->size().height()>originalHeight);
    reportDialog->findChild<QPushButton*>("intermediaryReportContrast")->click();
    QVERIFY(reportBody->toPlainText().contains(QStringLiteral("个人原先情况分析")));
    QVERIFY(reportBody->verticalScrollBar()->maximum()>0);
    reportDialog->findChild<QPushButton*>("intermediaryReportClose")->click();
    QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
    QVERIFY(!workspace->findChild<QDialog*>("intermediaryReportDialog"));
    QTemporaryDir directory;const QString saved=directory.filePath("intermediary.html");QVERIFY(workspace->SaveResult(saved,&error));
    QFile file(saved);QVERIFY(file.open(QIODevice::ReadOnly));QVERIFY(file.readAll()==expected.reportHtml.toUtf8());
    auto clear=workspace->findChild<QPushButton*>("smartTaxClearResult");QVERIFY(clear);clear->click();
    QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(!report->isEnabled());QVERIFY(report->isVisible());
    const QString input=workspace->findChild<QLineEdit*>("smartTaxInput_gross")->text();
    QVERIFY(workspace->OpenScenario("individual-fixed"));
    QVERIFY(workspace->OpenScenario("intermediary"));QTest::qWait(40);
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_gross")->text(),input);
    QVERIFY(workspace->ResultHtml().isEmpty());
    auto help=workspace->findChild<QPushButton*>("intermediaryCompliance");QVERIFY(help);help->click();QTest::qWait(30);
    auto popup=workspace->findChild<QDialog*>("originalHelp_jjfhg");QVERIFY(popup && popup->isVisible());
    auto movie=popup->findChild<QMovie*>("originalHelpMovie");QVERIFY(movie && movie->isValid());
    QTRY_VERIFY(movie->currentFrameNumber()>0);
    QVERIFY(!popup->findChild<QPushButton*>("intermediaryHelpPlay"));
    QVERIFY(workspace->OpenScenario("individual-fixed"));QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
    QVERIFY(!workspace->findChild<QDialog*>("originalHelp_jjfhg"));
}

void SmartTaxTest::intermediarySocialDialog()
{
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("intermediary"));
    auto social=workspace->findChild<QLineEdit*>("smartTaxInput_social");QVERIFY(social);
    auto fund=workspace->findChild<QLineEdit*>("smartTaxInput_fund");QVERIFY(fund);
    auto button=workspace->findChild<QToolButton*>("smartTaxFieldHelp_social");QVERIFY(button);
    QVERIFY(button->text().isEmpty());QVERIFY(!button->icon().isNull());
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);calculate->click();
    auto report=workspace->findChild<QPushButton*>("smartTaxOpenReport");QVERIFY(report);
    QTRY_VERIFY_WITH_TIMEOUT(report->isEnabled(),20000);
    const QString oldSocial=social->text(),oldFund=fund->text();
    QTimer::singleShot(0,&window,[&](){
        auto dialog=window.findChild<SocialContributionDialog*>();QVERIFY(dialog);dialog->reject();
    });
    button->click();QCOMPARE(social->text(),oldSocial);QCOMPARE(fund->text(),oldFund);
    QVERIFY(report->isEnabled());
    SocialContributionRules selection;
    QTimer::singleShot(0,&window,[&](){
        auto dialog=window.findChild<SocialContributionDialog*>();QVERIFY(dialog);
        dialog->findChild<QPushButton*>("socialRegion_1")->click();
        dialog->findChild<QPushButton*>("socialConfirm")->click();selection=dialog->Selection();
    });
    button->click();QVERIFY(selection.IsValid());
    QVERIFY(!report->isEnabled());
    const auto amounts=SocialContribution::Calculate(selection,0);
    QCOMPARE(social->text().toDouble(),amounts.employeeSocial/100.0);
    QCOMPARE(fund->text().toDouble(),amounts.employeeHousing/100.0);
    QVERIFY(workspace->OpenScenario("individual-fixed"));
    QVERIFY(workspace->OpenScenario("intermediary"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_social")->text().toDouble(),amounts.employeeSocial/100.0);
    QTimer::singleShot(0,&window,[&](){
        auto dialog=window.findChild<SocialContributionDialog*>();QVERIFY(dialog);
        dialog->findChild<QPushButton*>("socialConfirm")->click();
        QCOMPARE(dialog->Selection().regionId,selection.regionId);
    });
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_social")->click();
    qunsetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
}

void SmartTaxTest::intermediaryDeductionDialog()
{
    const QString rules=QFINDTESTDATA("../app/deduction-items/rules.json");QVERIFY(!rules.isEmpty());
    qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(rules));
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("intermediary"));
    auto special=workspace->findChild<QLineEdit*>("smartTaxInput_special");QVERIFY(special);
    auto button=workspace->findChild<QToolButton*>("smartTaxFieldHelp_special");QVERIFY(button);
    const QString initial=special->text();
    QTimer::singleShot(0,&window,[&](){
        auto dialog=window.findChild<DeductionItemsDialog*>();QVERIFY(dialog);
        dialog->findChild<QPushButton*>("deductionCancel")->click();
    });
    button->click();QCOMPARE(special->text(),initial);
    qint64 selectedCents=0;
    QTimer::singleShot(0,&window,[&](){
        auto dialog=window.findChild<DeductionItemsDialog*>();QVERIFY(dialog);
        dialog->findChild<QSpinBox*>("deduction_baby_count")->setValue(2);
        QTimer::singleShot(20,&window,[](){
            if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))
                box->button(QMessageBox::Yes)->click();
        });
        dialog->findChild<QPushButton*>("deductionConfirm")->click();
        selectedCents=dialog->Selection().result.monthlySpecialCents;
    });
    button->click();QVERIFY(selectedCents>0);
    QCOMPARE(special->text().toDouble(),selectedCents/100.0);
    QVERIFY(workspace->OpenScenario("individual-fixed"));
    QVERIFY(workspace->OpenScenario("intermediary"));
    special=workspace->findChild<QLineEdit*>("smartTaxInput_special");QVERIFY(special);
    QCOMPARE(special->text().toDouble(),selectedCents/100.0);
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);
    unit->setCurrentIndex(1);
    special=workspace->findChild<QLineEdit*>("smartTaxInput_special");QVERIFY(special);
    QCOMPARE(special->text().toDouble(),selectedCents/1000000.0);
    unit->setCurrentIndex(0);
    special=workspace->findChild<QLineEdit*>("smartTaxInput_special");QVERIFY(special);
    QCOMPARE(special->text().toDouble(),selectedCents/100.0);
    int reopenedBabyCount=0;
    QTimer::singleShot(0,&window,[&](){
        auto dialog=window.findChild<DeductionItemsDialog*>();QVERIFY(dialog);
        reopenedBabyCount=dialog->findChild<QSpinBox*>("deduction_baby_count")->value();
        dialog->findChild<QPushButton*>("deductionCancel")->click();
    });
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_special")->click();
    QCOMPARE(reopenedBabyCount,2);
    special->setFocus();special->selectAll();QTest::keyClicks(special,"1234");
    QCOMPARE(special->text(),QStringLiteral("1234"));
    int clearedBabyCount=0;
    QTimer::singleShot(0,&window,[&](){
        auto dialog=window.findChild<DeductionItemsDialog*>();QVERIFY(dialog);
        clearedBabyCount=dialog->findChild<QSpinBox*>("deduction_baby_count")->value();
        dialog->findChild<QPushButton*>("deductionCancel")->click();
    });
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_special")->click();
    QCOMPARE(clearedBabyCount,1);
    qunsetenv("SYY_DEDUCTION_RULES_DATA");
}

void SmartTaxTest::recordingIntermediaryOriginalDefaults()
{
    MainWindow window;window.show();window.resize(1248,828);
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("intermediary"));
    auto gross=workspace->findChild<QLineEdit*>("smartTaxInput_gross");QVERIFY(gross);
    auto socialMode=workspace->findChild<QComboBox*>("smartTaxInput_socialMode");QVERIFY(socialMode);
    auto exempt=workspace->findChild<QLineEdit*>("smartTaxInput_exemptAmount");QVERIFY(exempt);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    QVERIFY(gross->text().isEmpty());QCOMPARE(socialMode->currentData().toInt(),0);
    QCOMPARE(exempt->text(),QStringLiteral("20000.00"));
    QVERIFY(exempt->fontMetrics().width(exempt->text())+10<=exempt->width());
    calculate->click();QVERIFY(workspace->ResultHtml().isEmpty());
    gross->setText(QStringLiteral("100000.00"));
    calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    const QString originalDefault=workspace->ResultHtml();QVERIFY(!originalDefault.isEmpty());
    exempt->setText(QStringLiteral("0.00"));QVERIFY(workspace->ResultHtml().isEmpty());
    calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->ResultHtml()!=originalDefault);
    QVERIFY(workspace->OpenScenario("salary"));
    QVERIFY(workspace->OpenScenario("intermediary"));
    gross=workspace->findChild<QLineEdit*>("smartTaxInput_gross");QVERIFY(gross);
    socialMode=workspace->findChild<QComboBox*>("smartTaxInput_socialMode");QVERIFY(socialMode);
    exempt=workspace->findChild<QLineEdit*>("smartTaxInput_exemptAmount");QVERIFY(exempt);
    QCOMPARE(gross->text(),QStringLiteral("100000.00"));
    QCOMPARE(socialMode->currentData().toInt(),0);
    QCOMPARE(exempt->text(),QStringLiteral("0.00"));
}

void SmartTaxTest::closureTutorialAndImport()
{
    SmartTaxWorkspace workspace;
    workspace.resize(1248,828);
    workspace.show();
    QVERIFY(workspace.OpenScenario("company-closure"));
    auto tutorial=workspace.findChild<QPushButton*>("closureDownloadTutorial");
    auto import=workspace.findChild<QPushButton*>("closureImportBalances");
    auto instruction=workspace.findChild<QLabel*>("companyClosureInstruction");
    QVERIFY(instruction && tutorial && import);
    QVERIFY(tutorial->isFlat());
    QTRY_VERIFY(tutorial->isVisible());
    QTRY_VERIFY(import->isVisible());
    QCOMPARE(tutorial->text(),QStringLiteral("如何在电子税局下载财务报表"));
    QVERIFY(tutorial->mapTo(&workspace,QPoint()).y() >=
            instruction->mapTo(&workspace,QPoint(0,instruction->height())).y());
    QTest::mouseClick(tutorial,Qt::LeftButton);
    auto dialog=workspace.findChild<QDialog*>("originalHelp_xzbb");
    QVERIFY(dialog && dialog->isVisible());
    auto movie=dialog->findChild<QMovie*>("originalHelpMovie");
    QVERIFY(movie && movie->isValid()); QCOMPARE(movie->frameCount(),197);
    QTRY_VERIFY(movie->currentFrameNumber()>0);
    QTest::keyClick(dialog,Qt::Key_Escape);
    QTRY_VERIFY(!workspace.findChild<QDialog*>("originalHelp_xzbb"));

    bool opened=false;
    const bool alreadyDisabled=QApplication::testAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs,true);
    QTimer::singleShot(100,&workspace,[&opened] {
        auto modal=qobject_cast<QDialog*>(QApplication::activeModalWidget());
        if (auto picker=qobject_cast<QFileDialog*>(modal))
            opened=picker->acceptMode()==QFileDialog::AcceptOpen &&
                   picker->windowTitle()==QStringLiteral("选择注销时点的财报");
        if (modal) modal->reject();
    });
    QTest::mouseClick(import,Qt::LeftButton);
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs,alreadyDisabled);
    QVERIFY(opened);
    QVERIFY(import->isEnabled() && tutorial->isVisible());
    QVERIFY(!workspace.findChild<QDialog*>("originalHelp_xzbb"));
}

static bool RendersLinkBlue(QWidget* widget, const QRect& area = QRect())
{
    if (qobject_cast<QPushButton*>(widget) &&
        widget->palette().color(QPalette::Active, QPalette::ButtonText) != QColor("#1768B3")) return false;
    const QRect textArea = area.isValid() ? area : widget->rect().adjusted(3, 2, -3, -2);
    const auto image = widget->grab(textArea).toImage().convertToFormat(QImage::Format_RGB32);
    for (int y = 0; y < image.height(); ++y) {
        const auto row = reinterpret_cast<const QRgb*>(image.constScanLine(y));
        for (int x = 0; x < image.width(); ++x)
            if (row[x] == qRgb(23, 104, 179)) return true;
    }
    return false;
}

void SmartTaxTest::originalHelpTemplateColors()
{
    QWidget scope;
    OriginalHelp::Install(&scope, [] { return true; });
    QFile file(ExternalHelpAssets::path(":/original-help/catalog.json"));
    QVERIFY(file.open(QIODevice::ReadOnly));
    int documents = 0;
    for (const auto& item : QJsonDocument::fromJson(file.readAll()).array()) {
        const auto row = item.toObject();
        bool hasDocuments = false;
        for (const auto& spot : row.value("spots").toArray())
            if (spot.toObject().contains("document")) hasDocuments = true;
        if (!hasDocuments) continue;
        const auto id = row.value("id").toString();
        OriginalHelp::Open(id, &scope);
        auto dialog = scope.findChild<QDialog*>("originalHelp_" + id);
        QVERIFY(dialog);
        if (auto movie = dialog->findChild<QMovie*>("originalHelpMovie")) {
            movie->setPaused(true);
            while (movie->currentFrameNumber() < movie->frameCount() - 1) QVERIFY(movie->jumpToNextFrame());
        }
        QCoreApplication::processEvents();
        for (auto button : dialog->findChildren<QPushButton*>()) {
            if (button->property("documentId").toString().isEmpty()) continue;
            QVERIFY2(button->isVisible() && RendersLinkBlue(button), qPrintable(id + "/" + button->text()));
            ++documents;
        }
        dialog->close();
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    }
    QCOMPARE(documents, 22);
}

static void ScrollToPoint(QWidget* target, const QPoint& point)
{
    for (auto ancestor = target->parentWidget(); ancestor; ancestor = ancestor->parentWidget()) {
        if (auto area = qobject_cast<QScrollArea*>(ancestor)) {
            const auto relative = target->mapTo(area->widget(), point);
            area->ensureVisible(relative.x(), relative.y(), 8, 8);
        }
    }
}

void SmartTaxTest::originalHelpFooters()
{
    const QMap<QString, QString> expected = {
        {"equity-income", "0yzg fhzysx gqzrjs scjy5dsl sds3dsl zrzysx"},
        {"retirement-age", "bfgzzjsb gjjqzjn jdsbjs sbbl sbdj sbjs sbjshave sbjsnothave sbqzjn zfgzbjsb zgsbvslhjysb"},
        {"capital-assessment", "bsjhg nxgssj sjsj zczbje"},
        {"individual-company", "cygthorgs gthgsjs gthjscgs"},
        {"internet-labor", "lwbchlw lwbchlwss lwbcyjqt2"}
    };
    AdaptiveWindow::Policy displayPolicy(qApp);
    MainWindow window;
    window.resize(1248, 828);
    window.show();
    auto menu = window.findChild<QListWidget*>("moduleList");
    menu->setCurrentRow(ModuleRow(menu,"smart-tax"));
    auto workspace = window.findChild<SmartTaxWorkspace*>();
    auto scroll = qobject_cast<QScrollArea*>(workspace->parentWidget()->parentWidget());
    QVERIFY(scroll);
    const QString capture = QString::fromLocal8Bit(qgetenv("SYY_ORIGINAL_FOOTER_CAPTURE"));
    QSet<QString> opened;
    const QStringList routes = {"retirement-age","pension","capital-assessment","individual-company",
                                "internet-labor","equity-income","equity-card","dividend"};
    for (const auto& route : routes) {
        QWidget* page = workspace;
        QString group = route;
        if (route == "equity-card" || route == "dividend") {
            if (route == "dividend") QVERIFY(workspace->OpenScenario("dividend"));
            workspace->ShowHome();
            auto grid = workspace->findChild<QWidget*>("smartTaxCategoryGrid");
            QPushButton* card = nullptr;
            for (auto item : grid->findChildren<QPushButton*>())
                if (item->property("scenarioIds").toStringList().contains("equity-income")) card = item;
            QVERIFY(card);
            scroll->ensureWidgetVisible(card);
            QTest::mouseClick(card, Qt::LeftButton);
            page = window.findChild<QDialog*>("qgqDialog");
            QVERIFY(page && page->isVisible());
            group = "equity-income";
        } else {
            QVERIFY(workspace->OpenScenario(route));
            if (route == "pension") group = "retirement-age";
        }
        QTest::qWait(120);
        auto footer = page->findChild<QTextBrowser*>("originalHelpFooter");
        QVERIFY(footer && footer->isVisible());
        if (page == workspace)
            QVERIFY(workspace->findChild<QWidget*>("smartTaxDetail")->geometry().bottom() < footer->y());
        else
            QVERIFY(page->findChild<QTabWidget*>()->geometry().bottom() < footer->y());
        const auto doc = footer->document();
        const auto ids = expected.value(group).split(' ');
        QStringList clicked;
        for (QTextBlock block = doc->begin(); block.isValid(); block = block.next()) {
            for (auto it = block.begin(); !it.atEnd(); ++it) {
                const auto fragment = it.fragment();
                const auto id = fragment.charFormat().anchorHref();
                if (id.isEmpty()) continue;
                QCOMPARE(fragment.charFormat().foreground().color(), QColor("#1768B3"));
                QVERIFY(fragment.charFormat().fontUnderline());
                QTextCursor cursor(doc);
                cursor.setPosition(fragment.position());
                const QRect start = footer->cursorRect(cursor);
                QPoint point = start.center() + QPoint(2,0);
                cursor.setPosition(fragment.position() + fragment.length() - 1);
                const auto end = footer->cursorRect(cursor).center() + QPoint(2,0);
                QVERIFY2(footer->viewport()->rect().contains(end), qPrintable(route + "/" + id));
                if (QFontMetricsF(doc->defaultFont()).width(fragment.text()) + 2 * doc->documentMargin()
                    <= footer->viewport()->width())
                    QCOMPARE(start.center().y(), end.y());
                QCOMPARE(footer->anchorAt(end), id);
                QTRY_VERIFY_WITH_TIMEOUT(([&] {
                    ScrollToPoint(footer->viewport(), point);
                    return window.childAt(window.mapFromGlobal(footer->viewport()->mapToGlobal(point))) == footer->viewport();
                })(), 2000);
                for (auto ancestor = footer->parentWidget(); ancestor; ancestor = ancestor->parentWidget())
                    if (auto area = qobject_cast<QScrollArea*>(ancestor))
                        QVERIFY(footer->width() <= area->viewport()->width());
                QCOMPARE(footer->anchorAt(point), id);
                QVERIFY2(RendersLinkBlue(footer->viewport(), QRect(start.topLeft(), QSize(18,start.height()))),
                         qPrintable(route + "/" + id));
                if (clicked.isEmpty() && !capture.isEmpty()) {
                    ScrollToPoint(footer->viewport(), footer->viewport()->rect().bottomLeft());
                    ScrollToPoint(footer->viewport(), point);
                    QVERIFY(window.grab().save(capture + "/" + route + ".png"));
                    QVERIFY(footer->grab().save(capture + "/" + route + "-links.png"));
                }
                QTest::mouseClick(footer->viewport(), Qt::LeftButton, Qt::NoModifier, point);
                auto dialog = page->findChild<QDialog*>("originalHelp_" + id);
                QVERIFY2(dialog && dialog->isVisible(), qPrintable(route + "/" + id));
                QCOMPARE(dialog->windowTitle(), fragment.text());
                auto movie = dialog->findChild<QMovie*>("originalHelpMovie");
                QVERIFY(movie && movie->isValid());
                QCOMPARE(QFileInfo(movie->fileName()).baseName(), id);
                QCOMPARE(movie->speed(), 100);
                QTRY_VERIFY(movie->currentFrameNumber() > 0);
                if (clicked.isEmpty() && !capture.isEmpty())
                    QVERIFY(dialog->grab().save(capture + "/" + route + "-playing.png"));
                dialog->close();
                QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
                clicked.append(id);
                opened.insert(id);
            }
        }
        QCOMPARE(clicked, ids);
        const QMap<QString,QString> actions = {
            {"retirement-age","retirementCalculateAge"},{"pension","retirementCalculatePension"},
            {"capital-assessment","capitalAssessmentCalculate"},{"individual-company","primaryButton"},
            {"internet-labor","internetLaborCalculateMonthly"},{"equity-income","primaryButton"},
            {"equity-card","calculatorCalculate_equity-income"},{"dividend","calculatorCalculate_equity-income"}};
        QPushButton* action = nullptr;
        for (auto button : page->findChildren<QPushButton*>(actions.value(route)))
            if (button->isVisible() && button->isEnabled()) { action = button; break; }
        QVERIFY2(action, qPrintable(route));
        const auto center = action->rect().center();
        ScrollToPoint(action, center);
        QCOMPARE(window.childAt(window.mapFromGlobal(action->mapToGlobal(center))), action);
        QSignalSpy pressed(action, &QPushButton::pressed);
        QTest::mousePress(action, Qt::LeftButton, Qt::NoModifier, center);
        QTest::mouseRelease(action, Qt::LeftButton, Qt::NoModifier, QPoint(-5,-5));
        QCOMPARE(pressed.count(), 1);
        qInfo() << "Footer links played" << route << clicked << "viewport" << footer->viewport()->size()
                << "DPR" << footer->devicePixelRatioF();
        if (route == "equity-card" || route == "dividend") static_cast<QDialog*>(page)->reject();
        if (route == "retirement-age") window.resize(980, 700);
    }
    QCOMPARE(opened.size(), 27);
    workspace->ShowHome();
    QVERIFY(workspace->findChild<QTextBrowser*>("originalHelpFooter")->isHidden());
    QVERIFY(workspace->OpenScenario("salary"));
    QVERIFY(workspace->findChild<QTextBrowser*>("originalHelpFooter")->isHidden());
}

void SmartTaxTest::originalHelpScenarioLinks()
{
    SmartTaxWorkspace workspace;
    workspace.resize(1220,800);
    workspace.show();
    QFile catalog(ExternalHelpAssets::path(":/original-help/catalog.json"));
    QVERIFY(catalog.open(QIODevice::ReadOnly));
    QSet<QString> pages;
    for (auto row:QJsonDocument::fromJson(catalog.readAll()).array())
        for (auto page:row.toObject().value("pages").toArray()) pages.insert(page.toString());
    QJsonObject audit;
    int links=0;
    QStringList unexpectedColors;
    for (const auto& page:pages) {
        if (!workspace.OpenScenario(page)) continue;
        QCoreApplication::processEvents();
        QJsonArray controls;
        for (auto button:workspace.findChildren<QPushButton*>()) {
            if (!button->isVisible() || button->text().isEmpty()) continue;
            const QString id=button->property("originalHelpId").toString();
            controls.append(QJsonObject{{"name",button->objectName()},{"text",button->text()},{"id",id}});
            if (id.isEmpty()) continue;
            QVERIFY2(button->isEnabled(),qPrintable(page+"/"+id));
            if (!RendersLinkBlue(button)) unexpectedColors << page+"/"+id+"/"+button->objectName();
            button->click();
            auto dialog=workspace.findChild<QDialog*>("originalHelp_"+id);
            QVERIFY2(dialog && dialog->isVisible(),qPrintable(page+"/"+id));
            dialog->close();
            QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
            ++links;
        }
        audit.insert(page,controls);
    }
    const auto output=qgetenv("SYY_ORIGINAL_LINK_AUDIT");
    if (!output.isEmpty()) {
        QFile file(QString::fromLocal8Bit(output));
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write(QJsonDocument(audit).toJson());
    }
    qInfo()<<"Original help links exercised"<<links<<"across"<<audit.size()<<"pages";
    QVERIFY2(unexpectedColors.isEmpty(),qPrintable(unexpectedColors.join(", ")));
    QVERIFY(links>=60);
}

void SmartTaxTest::originalHelpResources()
{
    QFile catalog(ExternalHelpAssets::path(":/original-help/catalog.json"));
    QVERIFY(catalog.open(QIODevice::ReadOnly));
    int gifs=0, staticGifs=0, illustrations=0, notes=0, documents=0;
    const auto rows=QJsonDocument::fromJson(catalog.readAll()).array();
    for (const auto item : rows) {
        const auto row=item.toObject();
        const QString id=row.value("id").toString();
        if (row.value("omitted").toBool()) { QCOMPARE(id,QString("hbdy")); QVERIFY(!OriginalHelp::Available(id)); continue; }
        QVERIFY2(OriginalHelp::Available(id),qPrintable(id));
        const QString path=ExternalHelpAssets::path(row.value("resource").toString(":/original-help/"+id+".gif"));
        QFile data(path);
        QVERIFY2(data.open(QIODevice::ReadOnly),qPrintable(id));
        if (path.endsWith(".gif")) {
            QMovie movie(path,"gif");
            QVERIFY2(movie.isValid(),qPrintable(path));
            QCOMPARE(movie.frameCount(),row.value("frames").toInt());
            QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(data.readAll(),QCryptographicHash::Sha256).toHex()),row.value("sha256").toString());
            ++gifs;
            if (movie.frameCount()==1) ++staticGifs;
        } else { QVERIFY(!QImage(path).isNull()); ++illustrations; }
        for (const auto spot:row.value("spots").toArray()) {
            if (spot.toObject().contains("document")) ++documents;
            else { QVERIFY(!spot.toObject().value("tip").toString().isEmpty()); ++notes; }
        }
    }
    QCOMPARE(gifs,128); QCOMPARE(staticGifs,4); QCOMPARE(illustrations,3);
    QVERIFY(notes>40); QVERIFY(documents>=20);
}

void SmartTaxTest::originalHelpEntrances()
{
    SmartTaxWorkspace workspace;
    workspace.resize(1220,800);
    workspace.show();
    const QList<QPair<QString,QString>> scenarios={
        {"annual-planning","rzlc gzff gzss nzjss gzhg"},
        {"salary","gzss nzjss nzjlq nzjdlhbjs nzjhbjs ddjs hsqjtgs hsqjbgs"},
        {"bonus-planning","nzjzysx nzjdlhbjs nzjhbjs gzbdd"},
        {"boss-income","gslrfp xwqyzqfp ybqyzqfp lblgz"},
        {"multi-source-income","lwbczjl gzvslwbc gzandlwbc lwbckp"},
        {"people-planning","gzzjl"},{"income-forms","gzlwbclower gzlwbcjsdb gzvslwbc gzandgth"},
        {"severance","bsrgz kgbh"}};
    int opened=0;
    for (const auto& scenario:scenarios) {
        QVERIFY(workspace.OpenScenario(scenario.first));
        QCoreApplication::processEvents();
        for (const QString& id:scenario.second.split(' ')) {
            QPushButton* entry=nullptr;
            for (auto button:workspace.findChildren<QPushButton*>()) {
                if (button->isVisible() && button->property("originalHelpId").toString()==id) { entry=button; break; }
            }
            QVERIFY2(entry && entry->isEnabled(),qPrintable(scenario.first+"/"+id));
            entry->click();
            auto dialog=workspace.findChild<QDialog*>("originalHelp_"+id);
            QVERIFY2(dialog && dialog->isVisible(),qPrintable(id));
            auto movie=dialog->findChild<QMovie*>("originalHelpMovie");
            if (movie) {
                QVERIFY(movie->isValid()); QCOMPARE(movie->speed(),100);
                if (id=="gzff") QTRY_VERIFY(movie->currentFrameNumber()>0);
                if (id=="gzvslwbc") {
                    movie->setPaused(true);
                    const int last=movie->frameCount()-1;
                    while (movie->currentFrameNumber()<last) QVERIFY(movie->jumpToNextFrame());
                    auto replay=dialog->findChild<QPushButton*>("originalHelpReplay");
                    QVERIFY(replay && replay->isVisible() && !replay->icon().isNull());
                    replay->click();
                    QCOMPARE(movie->state(),QMovie::Running);
                    QCOMPARE(movie->currentFrameNumber(),0);
                    QVERIFY(!replay->isVisible());
                }
                if (id=="lwbckp") {
                    auto pause=dialog->findChild<QPushButton*>("originalHelpPause"); QVERIFY(pause);
                    pause->click(); QCOMPARE(movie->state(),QMovie::Paused);
                    auto seek=dialog->findChild<QSlider*>("originalHelpSeek"); QVERIFY(seek);
                    seek->setSliderPosition(12); seek->triggerAction(QAbstractSlider::SliderMove);
                    QCOMPARE(movie->currentFrameNumber(),12);
                }
            } else {
                QVERIFY(id=="ddjs" || id=="bsrgz" || id=="kgbh");
                if (id!="ddjs") {
                    auto spot=dialog->findChild<QPushButton*>("originalSpot_0"); QVERIFY(spot);
                    QVERIFY(spot->isVisible());
                }
            }
            dialog->close(); QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
            ++opened;
        }
    }
    QCOMPARE(opened,32);
    QWidget isolated;
    bool allowed=false; QString saved;
    OriginalHelp::Install(&isolated,[&]{return allowed;},[&](const QString& id,QWidget*){saved=id;});
    OriginalHelp::Open("bsrgz",&isolated);
    QVERIFY(!isolated.findChild<QDialog*>());
    allowed=true;
    OriginalHelp::Open("bsrgz",&isolated);
    auto dialog=isolated.findChild<QDialog*>(); QVERIFY(dialog);
    for (auto button:dialog->findChildren<QPushButton*>()) {
        if (button->property("documentId").toString()=="doc-8477a2b047f7627d") button->click();
    }
    QCOMPARE(saved,QString("doc-8477a2b047f7627d"));
    dialog->close();
    if (!qgetenv("SYY_LIBRARY_PATH").isEmpty()) {
        QTemporaryDir temporary;
        QVERIFY(temporary.isValid());
        const QString target=temporary.filePath("transfer.docx");
        const bool nativeWasDisabled=QApplication::testAttribute(Qt::AA_DontUseNativeDialogs);
        QApplication::setAttribute(Qt::AA_DontUseNativeDialogs,true);
        OriginalHelp::Open("bsrgz",&workspace);
        auto workflow=workspace.findChild<QDialog*>("originalHelp_bsrgz"); QVERIFY(workflow);
        bool chosen=false, clicked=false;
        for (auto button:workflow->findChildren<QPushButton*>()) {
            if (button->property("documentId").toString()!=saved) continue;
            clicked=true;
            QTimer::singleShot(100,workflow,[target,&chosen] {
                if (auto picker=qobject_cast<QFileDialog*>(QApplication::activeModalWidget())) {
                    picker->setDirectory(QFileInfo(target).absolutePath());
                    if (auto field=picker->findChild<QLineEdit*>("fileNameEdit"))
                        field->setText(QFileInfo(target).fileName());
                    chosen=picker->selectedFiles().value(0)==target;
                    QMetaObject::invokeMethod(picker,"accept",Qt::DirectConnection);
                }
            });
            button->click();
        }
        QApplication::setAttribute(Qt::AA_DontUseNativeDialogs,nativeWasDisabled);
        QVERIFY(clicked); QVERIFY(chosen);
        LibraryCatalog library; QVERIFY(library.Load());
        auto entry=library.Find(saved); QVERIFY(entry);
        QFile original(library.FilePath(entry->path)), copy(target);
        QVERIFY(original.open(QIODevice::ReadOnly)); QVERIFY(copy.open(QIODevice::ReadOnly));
        QCOMPARE(copy.readAll(),original.readAll());
    }
}

void SmartTaxTest::annualRecordingLinks()
{
    MainWindow window;window.show();window.resize(1248,828);
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("annual-planning"));QTest::qWait(50);
    auto strip=workspace->findChild<QWidget*>("smartTaxAnnualLinks");
    QVERIFY(strip && strip->isVisible());
    const QStringList names={QStringLiteral("签订劳动合同"),QStringLiteral("入职流程指引"),
        QStringLiteral("工资只能通过对公发放吗?"),QStringLiteral("工资个税如何计算"),
        QStringLiteral("年终奖个税如何计算"),QStringLiteral("如何合规发放工资")};
    const auto links=strip->findChildren<QPushButton*>("smartTaxAnnualLink",Qt::FindDirectChildrenOnly);
    QCOMPARE(links.size(),names.size());
    for(int i=0;i<links.size();++i) {
        QCOMPARE(links[i]->text(),names[i]);
        QVERIFY(links[i]->isEnabled());
        QVERIFY(links[i]->isVisible());
    }
    const int stripTop=strip->mapTo(&window,QPoint()).y();
    qInfo().noquote()<<"ANNUAL_LINKS top="<<stripTop<<"bottom="<<stripTop+strip->height();
    QVERIFY(stripTop>=640 && stripTop+strip->height()<=window.height());
    links[3]->click();
    auto diagram=workspace->findChild<QDialog*>("originalHelp_gzss");
    QVERIFY(diagram);
    QVERIFY(diagram->findChild<QMovie*>("originalHelpMovie")->isValid());
    diagram->close();
    QVERIFY(workspace->OpenScenario("salary"));
    QVERIFY(!strip->isVisible());
    QVERIFY(workspace->OpenScenario("annual-planning"));
    bool opened=false;
    QTimer::singleShot(0,[&](){
        if(auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget())){
            opened=dialog->objectName()=="businessContract_ldht";dialog->reject();
        }
    });
    links[0]->click();QVERIFY(opened);
}

void SmartTaxTest::annualInlineResult()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("annual-planning"));
    auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result);
    auto report=workspace->findChild<QPushButton*>("smartTaxOpenReport");QVERIFY(report);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    QVERIFY(!report->isVisible());
    QCOMPARE(result->contextMenuPolicy(),Qt::NoContextMenu);
    QCOMPARE(QColor::fromRgb(result->viewport()->grab().toImage().pixel(20,20)),QColor("#FFFFFF"));
    calculate->click();
    QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->findChild<QLabel*>("smartTaxStatus")->text().contains(QStringLiteral("社保")));
    const QMap<QString,QString> values={{"gross","300000.00"},
        {"fund","500.00"},{"special","2000.00"}};
    ConfirmAnnualSocial(workspace,1);
    for(auto it=values.constBegin();it!=values.constEnd();++it) {
        auto input=workspace->findChild<QLineEdit*>("smartTaxInput_"+it.key());QVERIFY(input);
        input->setText(it.value());
    }
    calculate->click();
    QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled() && !workspace->ResultHtml().isEmpty(),30000);
    QTRY_VERIFY(result->height()>130);
    const QString visible=result->toPlainText();
    QVERIFY(visible.contains(QStringLiteral("月工资")));
    QVERIFY(visible.contains(QStringLiteral("税后")));
    QVERIFY(visible.contains(QStringLiteral("提取利润金额")));
    QVERIFY(visible.contains(QStringLiteral("小微企业")));
    QVERIFY(!visible.contains(QStringLiteral("原版计算过程与说明")));
    QVERIFY(workspace->ResultHtml().contains(QStringLiteral("提取的税前利润")));
    QVERIFY(result->document()->size().height()<=result->height());
    QVERIFY(!report->isVisible());
    window.resize(1120,720);
    QTRY_VERIFY(result->document()->size().height()<=result->height());
    window.resize(1360,860);
    QTRY_VERIFY(result->document()->size().height()<=result->height());
    workspace->findChild<QLineEdit*>("smartTaxInput_gross")->setText("310000.00");
    QVERIFY(workspace->ResultHtml().isEmpty());
    QCOMPARE(result->height(),130);
    QVERIFY(!result->toPlainText().contains(QStringLiteral("小微企业")));
    QVERIFY(result->accessibleDescription().contains(QStringLiteral("已失效")));
    QCOMPARE(QColor::fromRgb(result->viewport()->grab().toImage().pixel(20,20)),QColor("#FFFFFF"));
}

void SmartTaxTest::annualAdjustedDeductions()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("annual-planning"));
    auto input=[workspace](const char* id){return workspace->findChild<QLineEdit*>("smartTaxInput_"+QString::fromLatin1(id));};
    const QMap<QString,double> values={{"gross",300000},{"special",2000}};
    for(auto it=values.constBegin();it!=values.constEnd();++it) {
        QLineEdit* edit=workspace->findChild<QLineEdit*>("smartTaxInput_"+it.key());QVERIFY(edit);
        edit->setText(QString::number(it.value(),'f',2));
    }
    auto linked=workspace->findChild<QComboBox*>("smartTaxInput_linked");QVERIFY(linked);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    auto social=input("social"), fund=input("fund");QVERIFY(social && fund);
    for(int mode:{1,2}) {
        ConfirmAnnualSocial(workspace,mode);
        if(mode==1)fund->setText("500.00");
        QVERIFY(social->isReadOnly());QCOMPARE(fund->isReadOnly(),mode==2);
        SmartTaxRequest request;request.scenarioId="annual-planning";request.unit=SmartTaxRequest::Yuan;
        request.values=values;request.values["months"]=12;request.values["social"]=0;
        request.values["fund"]=mode==1?500:0;request.values["linked"]=mode;
        for(const char* id:{"socialMin","socialMax","pensionRate","medicalRate","unemploymentRate",
                            "fundMin","fundMax","fundRate","extraFundRate"})
            request.values[id]=input(id)->text().toDouble();
        QList<SocialContributionRules> regions;QString loadError;
        QVERIFY2(SocialContribution::Load(&regions,&loadError),qPrintable(loadError));
        request.hasSocialRules=true;request.socialRules=regions.first();
        const SmartTaxResult expected=SmartTaxEngine::Calculate(request);QVERIFY(expected.ok);
        double adjustedSocial=-1,adjustedFund=-1;
        for(const SmartTaxRow& row:expected.rows) {
            if(row.id=="adjustedSocial")adjustedSocial=row.value;
            if(row.id=="adjustedFund")adjustedFund=row.value;
        }
        QVERIFY(adjustedSocial>=0);
        QCOMPARE(adjustedFund>=0,mode==2);
        calculate->click();
        QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled() && !workspace->ResultHtml().isEmpty(),30000);
        QCOMPARE(social->text(),QString::number(adjustedSocial,'f',2));
        QCOMPARE(fund->text(),mode==2?QString::number(adjustedFund,'f',2):QStringLiteral("500.00"));
        QVERIFY(workspace->ResultHtml().contains(expected.detailHtml));
    }
    QCOMPARE(linked->currentData().toInt(),2);
    const QString acceptedResult=workspace->ResultHtml();
    auto socialChoice=workspace->findChild<QCheckBox*>("sampleLinkedSocial");QVERIFY(socialChoice);
    auto bothChoice=workspace->findChild<QCheckBox*>("sampleLinkedBoth");QVERIFY(bothChoice);
    QTimer::singleShot(0,workspace,[workspace](){
        if(auto popup=workspace->findChild<SocialContributionDialog*>())popup->reject();
    });
    socialChoice->click();
    QCOMPARE(linked->currentData().toInt(),2);
    QVERIFY(!socialChoice->isChecked() && bothChoice->isChecked());
    QCOMPARE(workspace->ResultHtml(),acceptedResult);
}

void SmartTaxTest::socialEntryActualBases_data()
{
    QTest::addColumn<QString>("scenario");
    for(const char* id:{"people-planning","income-forms","intermediary","internet-labor","bonus-planning","individual-company","multi-source-income","salary-raise","labor-settlement","individual-books","salary","pension","annual-planning","legacy-annual"})
        QTest::newRow(id)<<QString::fromLatin1(id);
}

void SmartTaxTest::socialEntryActualBases()
{
    QFETCH(QString,scenario);
    QTemporaryDir temporary;QVERIFY(temporary.isValid());
    QFile source(QFINDTESTDATA("../app/assets/social-contribution/regions.json"));QVERIFY(source.open(QIODevice::ReadOnly));
    auto root=QJsonDocument::fromJson(source.readAll()).object();auto regions=root["regions"].toArray();
    for(int i=0;i<regions.size();++i){auto r=regions[i].toObject();r["review_status"]=QStringLiteral("已复核");r["scope"]="Synthetic entry test, not official policy";regions[i]=r;}
    root["regions"]=regions;QFile fixture(temporary.filePath("regions.json"));QVERIFY(fixture.open(QIODevice::WriteOnly));fixture.write(QJsonDocument(root).toJson());fixture.close();
    const auto old=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
    struct Restore{QByteArray value;~Restore(){if(value.isEmpty())qunsetenv("SYY_SOCIAL_CONTRIBUTION_DATA");else qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",value);}} restore{old};
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(fixture.fileName()));
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);QVERIFY(workspace->OpenScenario(scenario=="legacy-annual"?"annual-planning":scenario));
    QGZCHDlg legacy(&window);QWidget* owner=workspace;if(scenario=="legacy-annual"){legacy.show();owner=&legacy;}
    const QString prefix=scenario=="labor-settlement"?"personalInvoiceInput_3_":scenario=="individual-books"?"individualInput_individual-books_":"smartTaxInput_";
    if(scenario=="individual-books"){auto deduct=workspace->findChild<QCheckBox*>("individualDeduct");QVERIFY(deduct);deduct->setChecked(true);}
        const QString socialName=scenario=="legacy-annual"?"lineEdit_sb":scenario=="pension"?"smartTaxInput_contributionBase":prefix+"social";
    const QString fundName=scenario=="legacy-annual"?"lineEdit_gjj":scenario=="pension"?"smartTaxInput_contributionBase":prefix+"fund";
    auto social=owner->findChild<QLineEdit*>(socialName);auto fund=owner->findChild<QLineEdit*>(fundName);
    const QString buttonName=scenario=="bonus-planning"?"bonusSocialEdit":scenario=="individual-company"?"individualCompanyEdit_social":scenario=="labor-settlement"?"personalInvoiceSocialAction":scenario=="individual-books"?"individualSocialEdit":scenario=="salary"?"salaryFieldHelp_social":scenario=="pension"?"retirementSocialEdit":scenario=="legacy-annual"?"socialContributionEdit":"smartTaxFieldHelp_social";
    auto button=owner->findChild<QAbstractButton*>(buttonName);QVERIFY(social);QVERIFY(fund);QVERIFY(button);
    bool timedOut=false;QTimer guard;guard.setSingleShot(true);guard.setInterval(8000);
    connect(&guard,&QTimer::timeout,&window,[&](){timedOut=true;for(auto d:window.findChildren<SocialContributionDialog*>())d->reject();});
    const auto beforeSocial=social->text(),beforeFund=fund->text();bool seen=false;
    QTimer::singleShot(0,&window,[&](){auto d=window.findChild<SocialContributionDialog*>();if(!d)return;seen=true;d->findChild<QLineEdit*>("socialActualBase_0")->setText("9000.00");d->reject();});
    guard.start();button->click();QTRY_VERIFY(seen);guard.stop();QVERIFY(!timedOut);QCOMPARE(social->text(),beforeSocial);QCOMPARE(fund->text(),beforeFund);
    SocialContributionRules selected;bool accepted=false;
    QTimer::singleShot(0,&window,[&](){
        auto d=window.findChild<SocialContributionDialog*>();if(!d)return;
        d->findChild<QPushButton*>("socialRegion_1")->click();
        d->findChild<QLineEdit*>("socialActualBase_0")->setText("9000.00");d->findChild<QLineEdit*>("socialActualBase_1")->setText("3000.00");
        d->findChild<QDoubleSpinBox*>("socialRate_0_0")->setValue(9);
        d->findChild<QPushButton*>("socialConfirm")->click();selected=d->Selection();accepted=d->result()==QDialog::Accepted;
        if(!accepted)d->reject();
    });
    guard.start();button->click();QTRY_VERIFY(accepted);guard.stop();QVERIFY(!timedOut);QCOMPARE(selected.regionId,QStringLiteral("region-002"));QVERIFY(selected.useActualBases);QCOMPARE(selected.actualSocialBase,9000.0);QCOMPARE(selected.actualHousingBase,3000.0);QCOMPARE(selected.rates[0].employee,9.0);
    const auto amounts=SocialContribution::Calculate(selected,50000);QVERIFY(amounts.valid);QCOMPARE(amounts.socialBaseCents,qint64(900000));QCOMPARE(amounts.housingBaseCents,qint64(300000));
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");const double divisor=unit&&unit->currentIndex()==1?10000.0:1.0;
    auto verifyReturnedValues=[&](){
        if(scenario=="pension")return social->text().toDouble()==9000.0;
        if(scenario=="annual-planning"||scenario=="legacy-annual"){
            const QString p=scenario=="legacy-annual"?"lineEdit_":"smartTaxInput_";
            const QPair<QString,double> expected[]={{"socialMin",9000},{"socialMax",9000},{"fundMin",3000},{"fundMax",3000},{"pensionRate",9}};
            for(const auto& pair:expected){auto e=owner->findChild<QLineEdit*>(p+pair.first);if(!e||e->text().toDouble()!=pair.second)return false;}return true;
        }
        return social->text().toDouble()==amounts.employeeSocial/100.0/divisor&&fund->text().toDouble()==amounts.employeeHousing/100.0/divisor;
    };
    QVERIFY(verifyReturnedValues());
    bool retained=false;QTimer::singleShot(0,&window,[&](){auto d=window.findChild<SocialContributionDialog*>();if(!d)return;retained=d->Selection().regionId==QStringLiteral("region-002")&&d->Selection().useActualBases&&d->Selection().actualSocialBase==9000&&d->Selection().actualHousingBase==3000&&d->Selection().rates[0].employee==9;d->reject();});
    guard.start();button->click();QTRY_VERIFY(retained);guard.stop();QVERIFY(!timedOut);QVERIFY(verifyReturnedValues());
}

void SmartTaxTest::socialContributionIntegration()
{
    QTemporaryDir temporary;QVERIFY(temporary.isValid());
    const QString source=QFINDTESTDATA("../app/assets/social-contribution/regions.json");
    QVERIFY2(!source.isEmpty(),"Missing versioned region fixture");
    const QString data=temporary.filePath("regions.json");
    QVERIFY(QFile::copy(source,data));
    const QByteArray previous=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(data));
    const auto previousSettingsFormat=QSettings::defaultFormat();
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temporary.path());
    QList<SocialContributionRules> regions;QString error;
    QVERIFY2(SocialContribution::Load(&regions,&error),qPrintable(error));
    QCOMPARE(regions.size(),38);
    // Explicit user-confirmed planning defaults are usable without certifying policy.
    QVERIFY(regions.first().ReadyToCalculate());
    QCOMPARE(regions.first().actualHousingBase,2740.0);
    QVERIFY(!regions.first().housingReferenceKnown);
    // Preserve the old numeric characterization using an explicitly synthetic
    // reviewed fixture. This does not certify any regional policy values.
    QFile syntheticFile(data);QVERIFY(syntheticFile.open(QIODevice::ReadOnly));
    QJsonObject syntheticRoot=QJsonDocument::fromJson(syntheticFile.readAll()).object();syntheticFile.close();
    QJsonArray syntheticRegions=syntheticRoot.value("regions").toArray();
    for(int i=0;i<syntheticRegions.size();++i){
        auto item=syntheticRegions[i].toObject();item.remove("planning_defaults");item["review_status"]=QStringLiteral("已复核");
        item["scope"]="Synthetic test only; not verified policy";
        item["source_title"]="Historical numeric characterization fixture";syntheticRegions[i]=item;
    }
    syntheticRoot["regions"]=syntheticRegions;QVERIFY(syntheticFile.open(QIODevice::WriteOnly|QIODevice::Truncate));
    syntheticFile.write(QJsonDocument(syntheticRoot).toJson());syntheticFile.close();
    QVERIFY2(SocialContribution::Load(&regions,&error),qPrintable(error));
    SocialContributionRules shanghai=regions.first();
    QCOMPARE(shanghai.regionName,QStringLiteral("上海"));
    const auto minimum=SocialContribution::Calculate(shanghai,0);
    QCOMPARE(minimum.employeeSocial,qint64(79233));
    QCOMPARE(minimum.employeeHousing,qint64(18830));
    QCOMPARE(minimum.employerTotal,qint64(227552));
    QCOMPARE(SocialContribution::Calculate(shanghai,7546).socialBaseCents,qint64(754600));
    QCOMPARE(SocialContribution::Calculate(shanghai,-1).employeeSocial,minimum.employeeSocial);
    QCOMPARE(SocialContribution::Calculate(shanghai,7547).employeeSocial,qint64(79244));
    QCOMPARE(SocialContribution::Calculate(shanghai,37731).socialBaseCents,qint64(3773100));
    QCOMPARE(SocialContribution::Calculate(shanghai,50000).socialBaseCents,qint64(3773100));
    QCOMPARE(SocialContribution::Calculate(shanghai,50000).housingBaseCents,qint64(3692100));
    SocialContributionRules changed=shanghai;changed.rates[0].employee=9;
    QCOMPARE(SocialContribution::Calculate(changed,0).employeeSocial,qint64(86779));
    changed.rates[0].employee=0;
    QVERIFY(SocialContribution::Calculate(changed,0).employeeSocial<minimum.employeeSocial);
    changed.rates[0].employee=8.125;
    QVERIFY(!changed.IsValid());

    SocialContributionDialog direct{SocialContributionRules()};direct.show();
    QCOMPARE(direct.Selection().regionName,QStringLiteral("上海"));
    QCOMPARE(direct.Selection().rates[0].employee,8.0);
    QCOMPARE(direct.Selection().rates[1].employee,2.0);
    const QString capture=QString::fromLocal8Bit(qgetenv("SYY_SOCIAL_DIALOG_CAPTURE"));
    if(!capture.isEmpty())QVERIFY(direct.grab().save(capture));
    QCOMPARE(direct.findChild<QLineEdit*>("socialTotal_0")->text(),QStringLiteral("792.33"));
    QCOMPARE(direct.findChild<QLineEdit*>("socialTotal_1")->text(),QStringLiteral("188.30"));
    QCOMPARE(direct.findChild<QLineEdit*>("socialTotal_2")->text(),QStringLiteral("2275.52"));
    QCOMPARE(direct.findChildren<QPushButton*>(QRegularExpression("^socialRegion_.*")).size(),38);
    direct.findChild<QDoubleSpinBox*>("socialRate_0_0")->setValue(9);
    QCOMPARE(direct.findChild<QLineEdit*>("socialTotal_0")->text(),QStringLiteral("867.79"));
    direct.findChild<QPushButton*>("socialSaveDefault")->click();
    QTimer::singleShot(0,[](){if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))box->button(QMessageBox::Yes)->click();});
    direct.findChild<QPushButton*>("socialRegion_1")->click();
    QCOMPARE(direct.Selection().regionName,QStringLiteral("北京"));
    direct.findChild<QPushButton*>("socialLoadDefault")->click();
    QCOMPARE(direct.Selection().regionName,QStringLiteral("上海"));
    QCOMPARE(direct.findChild<QDoubleSpinBox*>("socialRate_0_0")->value(),9.0);
    direct.findChild<QPushButton*>("socialCancel")->click();
    QCOMPARE(direct.result(),int(QDialog::Rejected));

    SmartTaxRequest request;request.scenarioId="annual-planning";request.hasSocialRules=true;
    request.socialRules=shanghai;
    request.values={{"gross",300000},{"months",12},{"linked",2},{"social",792.33},
        {"fund",188.30},{"special",2000},{"socialMin",shanghai.socialMin},{"socialMax",shanghai.socialMax},
        {"pensionRate",8},{"medicalRate",2},{"unemploymentRate",0.5},
        {"fundMin",shanghai.housingMin},{"fundMax",shanghai.housingMax},
        {"fundRate",7},{"extraFundRate",0}};
    const SmartTaxResult planned=SmartTaxEngine::Calculate(request);
    QVERIFY2(planned.ok,qPrintable(planned.error));
    QCOMPARE(planned.contributionRegion,QStringLiteral("上海"));
    QCOMPARE(planned.contributionVersion,shanghai.version);
    const QRegularExpression salaryPattern(QStringLiteral("月工资：<strong[^>]*>([0-9.]+)</strong>"));
    const auto salaryMatch=salaryPattern.match(planned.detailHtml);
    QVERIFY(salaryMatch.hasMatch());
    const auto actual=SocialContribution::Calculate(shanghai,salaryMatch.captured(1).toDouble());
    QVERIFY(actual.socialBaseCents>minimum.socialBaseCents);
    for(const SmartTaxRow& row:planned.rows) {
        if(row.id=="adjustedSocial")QCOMPARE(row.value,actual.employeeSocial/100.0);
        if(row.id=="adjustedFund")QCOMPARE(row.value,actual.employeeHousing/100.0);
    }
    request.values["linked"]=1;request.values["fund"]=500;
    const SmartTaxResult socialOnly=SmartTaxEngine::Calculate(request);
    QVERIFY2(socialOnly.ok,qPrintable(socialOnly.error));
    QVERIFY(std::none_of(socialOnly.rows.begin(),socialOnly.rows.end(),[](const SmartTaxRow& row){return row.id=="adjustedFund";}));
    QCOMPARE(socialOnly.inputsInYuan.value("fund"),500.0);

    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("annual-planning"));
    auto input=[workspace](const char* id){return workspace->findChild<QLineEdit*>("smartTaxInput_"+QString::fromLatin1(id));};
    auto linked=workspace->findChild<QComboBox*>("smartTaxInput_linked");QVERIFY(linked);
    auto onlySocialChoice=workspace->findChild<QCheckBox*>("sampleLinkedSocial");QVERIFY(onlySocialChoice);
    auto edit=workspace->findChild<QToolButton*>("smartTaxFieldHelp_social");QVERIFY(edit);
    const QString before=input("social")->text();
    QTimer::singleShot(0,[workspace](){
        auto dialog=workspace->findChild<SocialContributionDialog*>();
        if(dialog)dialog->findChild<QPushButton*>("socialCancel")->click();
    });
    onlySocialChoice->click();
    QCOMPARE(linked->currentData().toInt(),0);
    QCOMPARE(input("social")->text(),before);
    QTimer::singleShot(0,[workspace](){
        auto dialog=workspace->findChild<SocialContributionDialog*>();
        if(dialog)dialog->findChild<QPushButton*>("socialConfirm")->click();
    });
    onlySocialChoice->click();
    QCOMPARE(linked->currentData().toInt(),1);
    QVERIFY(input("social")->isReadOnly());
    QVERIFY(input("social")->text().isEmpty());
    QVERIFY(!input("fund")->isReadOnly());
    input("fund")->setText("500.00");
    QCOMPARE(input("fund")->text(),QStringLiteral("500.00"));
    input("gross")->setText("300000.00");
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);
    unit->setCurrentIndex(1);
    QVERIFY(input("social")->text().isEmpty());
    QCOMPARE(input("fund")->text(),QStringLiteral("0.050000"));
    unit->setCurrentIndex(0);
    QVERIFY(input("social")->text().isEmpty());
    QCOMPARE(input("fund")->text(),QStringLiteral("500.00"));
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    calculate->click();
    QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled() && !workspace->ResultHtml().isEmpty(),30000);
    QVERIFY(!input("social")->text().isEmpty());

    QGZCHDlg legacy;legacy.show();
    auto legacySocial=legacy.findChild<QLineEdit*>("lineEdit_sb");QVERIFY(legacySocial);
    auto legacyFund=legacy.findChild<QLineEdit*>("lineEdit_gjj");QVERIFY(legacyFund);
    auto onlySocial=legacy.findChild<QCheckBox*>("checkBox_sb_change");QVERIFY(onlySocial);
    QTimer::singleShot(0,[&legacy](){
        auto dialog=legacy.findChild<SocialContributionDialog*>();
        if(dialog)dialog->findChild<QPushButton*>("socialCancel")->click();
    });
    onlySocial->click();
    QVERIFY(!onlySocial->isChecked());
    QTimer::singleShot(0,[&legacy](){
        auto dialog=legacy.findChild<SocialContributionDialog*>();
        if(dialog)dialog->findChild<QPushButton*>("socialConfirm")->click();
    });
    onlySocial->click();
    QVERIFY(onlySocial->isChecked());
    QVERIFY(legacySocial->isReadOnly());
    QVERIFY(legacySocial->text().isEmpty());
    legacyFund->setText("500.00");
    QCOMPARE(legacyFund->text(),QStringLiteral("500.00"));

    SocialContributionDialog staleDialog(shanghai);staleDialog.show();
    QFile file(data);QVERIFY(file.open(QIODevice::ReadOnly));
    QJsonObject root=QJsonDocument::fromJson(file.readAll()).object();file.close();
    QJsonArray items=root.value("regions").toArray();
    QJsonObject first=items.first().toObject();first.insert("version",2);
    QJsonObject bases=first.value("bases").toObject();
    QJsonObject socialBase=bases.value("social").toObject();socialBase.insert("min",8000);
    bases.insert("social",socialBase);first.insert("bases",bases);
    QJsonObject rates=first.value("rates_percent").toObject();
    QJsonObject medical=rates.value("medical").toObject();medical.insert("employee",2.5);
    rates.insert("medical",medical);first.insert("rates_percent",rates);
    items.replace(0,first);
    root.insert("regions",items);
    QVERIFY(file.open(QIODevice::WriteOnly|QIODevice::Truncate));
    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));file.close();
    staleDialog.findChild<QPushButton*>("socialConfirm")->click();
    QCOMPARE(staleDialog.result(),int(QDialog::Rejected));
    QVERIFY(staleDialog.findChild<QLabel*>("socialStatus")->text().contains(QStringLiteral("已更新")));
    staleDialog.findChild<QPushButton*>("socialCancel")->click();
    SocialContributionDialog updated{SocialContributionRules()};updated.show();
    auto updatedBase=updated.findChild<QLineEdit*>("socialActualBase_0");QVERIFY(updatedBase);
    QCOMPARE(updatedBase->text(),QStringLiteral("8000.00"));
    QCOMPARE(updated.findChild<QLineEdit*>("socialTotal_0")->text(),QStringLiteral("880.00"));
    updated.findChild<QPushButton*>("socialLoadDefault")->click();
    QVERIFY(updated.findChild<QLabel*>("socialStatus")->text().contains(QStringLiteral("地区参数已更新或停用，未替换当前配置")));
    QCOMPARE(updated.findChild<QDoubleSpinBox*>("socialRate_0_0")->value(),8.0);
    updated.findChild<QPushButton*>("socialCancel")->click();
    input("gross")->setText("310000.00");
    calculate->click();
    QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->findChild<QLabel*>("smartTaxStatus")->text().contains(QStringLiteral("已更新")));
    QVERIFY(!SocialContribution::IsCurrent(shanghai,&error));
    const SmartTaxResult stale=SmartTaxEngine::Calculate(request);
    QVERIFY(!stale.ok);
    QTimer::singleShot(0,[workspace](){
        auto dialog=workspace->findChild<SocialContributionDialog*>();
        if(dialog) {
            dialog->findChild<QPushButton*>("socialRegion_1")->click();
            dialog->findChild<QPushButton*>("socialConfirm")->click();
        }
    });
    edit->click();
    QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(input("social")->text().isEmpty());
    QCOMPARE(input("fund")->text(),QStringLiteral("500.00"));
    if(previous.isEmpty())qunsetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
    else qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",previous);
    QSettings::setDefaultFormat(previousSettingsFormat);
}

void SmartTaxTest::socialDialogCompactControls()
{
    const QByteArray previous=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
    const QString data=QFINDTESTDATA("../app/assets/social-contribution/regions.json");
    QVERIFY(!data.isEmpty());
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(data));
    QFile style(QFINDTESTDATA("../app/styles.qss"));
    QVERIFY(style.open(QIODevice::ReadOnly));
    const QString previousStyle=qApp->styleSheet();
    qApp->setStyleSheet(QString::fromUtf8(style.readAll()));

    SmartTaxWorkspace workspace;workspace.show();
    SocialContributionDialog dialog(SocialContributionRules(),&workspace);dialog.show();
    QCoreApplication::processEvents();
    const QString capture=QString::fromLocal8Bit(qgetenv("SYY_SOCIAL_DIALOG_APP_CAPTURE"));
    if(!capture.isEmpty())QVERIFY(dialog.grab().save(capture));
    auto base=dialog.findChild<QLineEdit*>("socialActualBase_0");QVERIFY(base);
    auto amount=dialog.findChild<QLineEdit*>("socialAmount_0_0");QVERIFY(amount);
    auto total=dialog.findChild<QLineEdit*>("socialTotal_0");QVERIFY(total);
    QCOMPARE(base->height(),25);
    QCOMPARE(amount->height(),23);
    QCOMPARE(total->height(),23);
    for(int i=0;i<38;++i) {
        auto region=dialog.findChild<QPushButton*>("socialRegion_"+QString::number(i));QVERIFY(region);
        QVERIFY(region->isVisible());
        QCOMPARE(region->height(),23);
        QVERIFY(region->parentWidget()->rect().contains(region->geometry()));
    }
    for(int i=0;i<2;++i) {
        auto field=dialog.findChild<QLineEdit*>("socialActualBase_"+QString::number(i));QVERIFY(field);
        QCOMPARE(field->height(),25);
        QVERIFY(dialog.rect().contains(field->geometry()));
    }
    for(int i=0;i<7;++i)for(int side=0;side<2;++side) {
        const QString suffix=QStringLiteral("%1_%2").arg(i).arg(side);
        auto field=dialog.findChild<QLineEdit*>("socialAmount_"+suffix);QVERIFY(field);
        auto rate=dialog.findChild<QDoubleSpinBox*>("socialRate_"+suffix);QVERIFY(rate);
        if(!field->isVisible())continue;
        QCOMPARE(field->height(),23);
        QCOMPARE(rate->height(),23);
        QVERIFY(field->parentWidget()->rect().contains(field->geometry()));
        QVERIFY(rate->parentWidget()->rect().contains(rate->geometry()));
    }
    for(const char* name:{"socialConfirm","socialCancel","socialSaveDefault","socialLoadDefault","socialClose"}) {
        auto button=dialog.findChild<QPushButton*>(name);QVERIFY(button);
        QVERIFY(button->parentWidget()->rect().contains(button->geometry()));
    }
    dialog.close();

    QGZCHDlg legacy;legacy.show();
    SocialContributionDialog legacyDialog(SocialContributionRules(),&legacy);legacyDialog.show();
    QCoreApplication::processEvents();
    QCOMPARE(legacyDialog.findChild<QLineEdit*>("socialActualBase_0")->height(),25);
    QCOMPARE(legacyDialog.findChild<QPushButton*>("socialConfirm")->height(),31);
    QCOMPARE(legacyDialog.findChild<QPushButton*>("socialRegion_0")->height(),23);
    legacyDialog.close();
    qApp->setStyleSheet(previousStyle);
    if(previous.isEmpty())qunsetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
    else qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",previous);
}

void SmartTaxTest::socialDialogCanDrag()
{
    const QByteArray previous=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
    const QString data=QFINDTESTDATA("../app/assets/social-contribution/regions.json");
    QVERIFY(!data.isEmpty());
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(data));
    SocialContributionDialog dialog{SocialContributionRules()};dialog.show();
    QCoreApplication::processEvents();
    auto header=dialog.findChild<QFrame*>("socialHeader");QVERIFY(header);
    const QPoint origin=dialog.pos();
    QTest::mousePress(header,Qt::LeftButton,Qt::NoModifier,QPoint(25,13));
    const QPoint target(65,23);
    QMouseEvent movement(QEvent::MouseMove,target,header->mapToGlobal(target),Qt::NoButton,Qt::LeftButton,Qt::NoModifier);
    QCoreApplication::sendEvent(header,&movement);
    QTest::mouseRelease(header,Qt::LeftButton,Qt::NoModifier,QPoint(65,23));
    QCOMPARE(dialog.pos(),origin+QPoint(40,10));
    if(previous.isEmpty())qunsetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
    else qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",previous);
}

void SmartTaxTest::annualFieldIcons()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("annual-planning"));
    auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(form);
    const QStringList ids={QStringLiteral("gross"),QStringLiteral("social"),QStringLiteral("special")};
    for(const QString& id:ids) {
        auto button=workspace->findChild<QToolButton*>("smartTaxFieldHelp_"+id);QVERIFY(button);
        QVERIFY(!button->icon().isNull());
        QVERIFY(button->isEnabled());
        QVERIFY(button->accessibleDescription().contains(id==QStringLiteral("social")?
            QStringLiteral("社保公积金配置"):id==QStringLiteral("special")?
            QStringLiteral("扣除项配置"):QStringLiteral("工资收入的6个部分")));
        QVERIFY(button->accessibleName().startsWith(id=="gross"?QStringLiteral("查看"):QStringLiteral("编辑")));
        QVERIFY(button->mapTo(form->viewport(),QPoint(button->width(),0)).x()<=form->viewport()->width());
    }
    for(const QString& id:{QStringLiteral("fund"),QStringLiteral("months"),QStringLiteral("linked")})
        QVERIFY(!workspace->findChild<QToolButton*>("smartTaxFieldHelp_"+id));
    const QString capture=QString::fromLocal8Bit(qgetenv("SYY_ANNUAL_CAPTURE_PATH"));
    if(!capture.isEmpty())QVERIFY(window.grab().save(capture));
    QVERIFY(workspace->OpenScenario("invoice-uplift"));
    QVERIFY(!workspace->findChild<QToolButton*>("smartTaxFieldHelp_gross"));
    QVERIFY(workspace->findChild<QToolButton*>("invoiceUpliftMarginEdit"));
    QCOMPARE(workspace->findChild<QTextBrowser*>("smartTaxResult")->contextMenuPolicy(),Qt::NoContextMenu);
}

void SmartTaxTest::annualRecordedSampleC()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("annual-planning"));
    const QMap<QString,QString> values={{"gross","500000.00"},
        {"fund","172.80"},{"special","3000.00"}};
    ConfirmAnnualSocial(workspace,1);
    for(auto it=values.constBegin();it!=values.constEnd();++it) {
        auto input=workspace->findChild<QLineEdit*>("smartTaxInput_"+it.key());QVERIFY(input);
        input->setText(it.value());
    }
    auto linked=workspace->findChild<QComboBox*>("smartTaxInput_linked");QVERIFY(linked);
    QCOMPARE(linked->currentData().toInt(),1);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    calculate->click();
    QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled() && !workspace->ResultHtml().isEmpty(),30000);
    auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result);
    const QString visible=result->toPlainText();
    for(const QString& expected:{QStringLiteral("月工资"),QStringLiteral("税后年收入"),
        QStringLiteral("单位实际总支出"),QStringLiteral("小微企业"),QStringLiteral("税负率")})
        QVERIFY2(visible.contains(expected),qPrintable(QStringLiteral("主页面缺少结果明细：")+expected));
    auto strip=workspace->findChild<QWidget*>("smartTaxAnnualLinks");QVERIFY(strip);
    QVERIFY(strip->mapTo(workspace,QPoint()).y()>result->mapTo(workspace,QPoint(0,result->height())).y());
    auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
    QTRY_COMPARE(outer->verticalScrollBar()->maximum(),0);
    QTRY_VERIFY(strip->mapTo(outer->viewport(),QPoint(0,strip->height())).y()<=outer->viewport()->height());
    workspace->ShowHome();
    QVERIFY(workspace->OpenScenario("annual-planning"));
    QVERIFY(!workspace->ResultHtml().isEmpty());
    QTRY_COMPARE(outer->verticalScrollBar()->maximum(),0);
    QTRY_VERIFY(strip->mapTo(outer->viewport(),QPoint(0,strip->height())).y()<=outer->viewport()->height());
}

void SmartTaxTest::annualTabLabels()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("annual-planning"));
    auto tabs=workspace->findChild<QTabBar*>("smartTaxScenario");QVERIFY(tabs);
    const QStringList titles={QStringLiteral("年薪规划"),QStringLiteral("批量规划"),
        QStringLiteral("个税测算"),QStringLiteral("年终奖规划"),QStringLiteral("涨薪规划"),
        QStringLiteral("老板领收入"),QStringLiteral("多地领收入"),QStringLiteral("多人领收入"),
        QStringLiteral("多形式领收入"),QStringLiteral("补偿金测算"),QStringLiteral("逐月测算")};
    QCOMPARE(tabs->count(),titles.size());
    for(int index=0;index<titles.size();++index) {
        const QRect rect=tabs->tabRect(index);
        QCOMPARE(tabs->tabText(index),titles[index]);
        QVERIFY(rect.left()>=0 && rect.right()<tabs->width());
        const auto size=QRegularExpression("font-size:(\\d+)px").match(tabs->styleSheet());QVERIFY(size.hasMatch());
        QFont captionFont=tabs->font();captionFont.setPixelSize(size.captured(1).toInt());
        QStyleOptionTab option;option.initFrom(tabs);option.rect=rect;option.text=titles[index];option.shape=tabs->shape();
        option.fontMetrics=QFontMetrics(captionFont);if(index==tabs->currentIndex())option.state|=QStyle::State_Selected;
        const QRect contents=tabs->style()->subElementRect(QStyle::SE_TabBarTabText,&option,tabs);
        QVERIFY(rect.contains(contents));
        QVERIFY2(contents.width()>=option.fontMetrics.width(titles[index]),qPrintable(titles[index]+" text clipped"));
        QVERIFY(contents.height()>=option.fontMetrics.height());
        QTest::mouseClick(tabs,Qt::LeftButton,Qt::NoModifier,rect.center());
        QCOMPARE(tabs->currentIndex(),index);
        QCOMPARE(tabs->tabData(index).toString(),tabs->tabData(tabs->currentIndex()).toString());
    }
}

void SmartTaxTest::annualAutomaticPreview()
{
    MainWindow window;window.setAttribute(Qt::WA_DontShowOnScreen);window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("annual-planning"));
    auto input=[&](const char* id){return qobject_cast<QLineEdit*>(ActiveScenarioInput(workspace,id));};
    auto gross=input("gross"),social=input("social"),fund=input("fund");QVERIFY(gross && social && fund);
    gross->setText("777777");QTest::qWait(350);QVERIFY(social->text().isEmpty());
    ConfirmAnnualSocial(workspace,2);
    QTRY_VERIFY_WITH_TIMEOUT(!social->text().isEmpty() && !fund->text().isEmpty(),3000);
    QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(social->isReadOnly() && fund->isReadOnly());
    auto button=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(button->isEnabled());
    const QString previewSocial=social->text(),previewFund=fund->text();
    button->click();QTRY_VERIFY_WITH_TIMEOUT(button->isEnabled() && !workspace->ResultHtml().isEmpty(),30000);
    QCOMPARE(social->text(),previewSocial);QCOMPARE(fund->text(),previewFund);
    const QString official=workspace->ResultHtml();QTest::qWait(450);QCOMPARE(workspace->ResultHtml(),official);

    gross->setText("300000");gross->setText("500000");gross->setText("650000");
    QVERIFY(social->text().isEmpty());QVERIFY(fund->text().isEmpty());QVERIFY(workspace->ResultHtml().isEmpty());
    QTRY_VERIFY_WITH_TIMEOUT(!social->text().isEmpty() && !fund->text().isEmpty(),3000);
    const QString latestSocial=social->text(),latestFund=fund->text();
    button->click();QTRY_VERIFY_WITH_TIMEOUT(button->isEnabled() && !workspace->ResultHtml().isEmpty(),30000);
    QCOMPARE(social->text(),latestSocial);QCOMPARE(fund->text(),latestFund);

    ConfirmAnnualSocial(workspace,1);fund->setText("500.00");
    QTRY_VERIFY_WITH_TIMEOUT(!social->text().isEmpty(),3000);
    QCOMPARE(fund->text(),QStringLiteral("500.00"));QVERIFY(!fund->isReadOnly());
    fund->setText("-1");QTest::qWait(450);QVERIFY(social->text().isEmpty());
    fund->setText("500.00");gross->setText("777777");
    // Clicking immediately must not wait for, or share state with, the preview.
    button->click();QTRY_VERIFY_WITH_TIMEOUT(button->isEnabled() && !workspace->ResultHtml().isEmpty(),30000);
    QCOMPARE(fund->text(),QStringLiteral("500.00"));
    const QString immediate=workspace->ResultHtml();QTest::qWait(450);QCOMPARE(workspace->ResultHtml(),immediate);
    gross->setText("450000");
    QVERIFY(QMetaObject::invokeMethod(workspace,"StartAnnualPreview",Qt::DirectConnection));
    button->click();QTRY_VERIFY_WITH_TIMEOUT(button->isEnabled() && !workspace->ResultHtml().isEmpty(),30000);
    const QString whilePreview=workspace->ResultHtml();QTest::qWait(450);
    QCOMPARE(workspace->ResultHtml(),whilePreview);QCOMPARE(fund->text(),QStringLiteral("500.00"));
}

void SmartTaxTest::annualPreviewInvalidation()
{
    MainWindow window;window.setAttribute(Qt::WA_DontShowOnScreen);window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("annual-planning"));
    ConfirmAnnualSocial(workspace,2);
    auto input=[&](const char* id){return qobject_cast<QLineEdit*>(ActiveScenarioInput(workspace,id));};
    auto gross=input("gross"),social=input("social"),fund=input("fund");
    gross->setText("777777");QTRY_VERIFY_WITH_TIMEOUT(!social->text().isEmpty(),3000);
    gross->setText("100000");
    QVERIFY(QMetaObject::invokeMethod(workspace,"StartAnnualPreview",Qt::DirectConnection));
    gross->clear();QTest::qWait(450);
    QVERIFY(social->text().isEmpty());QVERIFY(fund->text().isEmpty());QVERIFY(workspace->ResultHtml().isEmpty());
    gross->setText("invalid");QTest::qWait(450);QVERIFY(social->text().isEmpty());
    gross->setText("777777");
    QVERIFY(QMetaObject::invokeMethod(workspace,"StartAnnualPreview",Qt::DirectConnection));
    QVERIFY(workspace->OpenScenario("monthly-payroll"));QTest::qWait(450);
    QVERIFY(workspace->OpenScenario("annual-planning"));
    gross=input("gross");social=input("social");fund=input("fund");
    QTRY_VERIFY_WITH_TIMEOUT(!social->text().isEmpty(),3000);
    const QString previous=social->text();
    QTimer::singleShot(0,workspace,[&](){auto dialog=workspace->findChild<SocialContributionDialog*>();QVERIFY(dialog);dialog->reject();});
    workspace->findChild<QCheckBox*>("sampleLinkedSocial")->click();
    QCOMPARE(social->text(),previous);QVERIFY(workspace->findChild<QCheckBox*>("sampleLinkedBoth")->isChecked());

    WorkAuthorization authorization;authorization.Grant({"smart-tax"},60000);workspace->SetAuthorization(&authorization);
    gross->setText("350000");
    // Start the actual UI worker, then revoke and re-grant before its queued reply.
    QVERIFY(QMetaObject::invokeMethod(workspace,"StartAnnualPreview",Qt::DirectConnection));
    authorization.Deny();authorization.Grant({"smart-tax"},60000);
    QTest::qWait(500);QVERIFY(social->text().isEmpty());QVERIFY(fund->text().isEmpty());
    workspace->SetAuthorization(nullptr);gross->setText("350001");
    QTRY_VERIFY_WITH_TIMEOUT(!social->text().isEmpty(),3000);
    gross->setText("350002");
    QVERIFY(QMetaObject::invokeMethod(workspace,"StartAnnualPreview",Qt::DirectConnection));
    gross->setText("350003");
    QVERIFY(QMetaObject::invokeMethod(workspace,"StartAnnualPreview",Qt::DirectConnection));
    QTRY_VERIFY_WITH_TIMEOUT(!social->text().isEmpty(),3000);
    auto button=workspace->findChild<QPushButton*>("primaryButton");button->click();
    QTRY_VERIFY_WITH_TIMEOUT(button->isEnabled() && !workspace->ResultHtml().isEmpty(),30000);
    QVERIFY(workspace->ResultHtml().contains("350003") || workspace->ResultHtml().contains("350,003"));

    gross->setText("350004");QVERIFY(QMetaObject::invokeMethod(workspace,"StartAnnualPreview",Qt::DirectConnection));
    auto workers=workspace->findChildren<QThread*>(QString(),Qt::FindDirectChildrenOnly);QVERIFY(!workers.isEmpty());
    QSignalSpy destroyed(workers.first(),&QObject::destroyed);
    window.close(); // Hiding prevents publication; destruction waits for the bounded worker.
    QTest::qWait(450);QVERIFY(social->text().isEmpty());QCOMPARE(destroyed.count(),1);
}

void SmartTaxTest::annualPreviewRulesAndUnits()
{
    QTemporaryDir temporary;QVERIFY(temporary.isValid());
    const QByteArray previous=qgetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
    struct Restore {QByteArray value;~Restore(){if(value.isEmpty())qunsetenv("SYY_SOCIAL_CONTRIBUTION_DATA");
        else qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",value);}} restore{previous};
    const QString path=temporary.filePath("regions.json");
    QVERIFY(QFile::copy(QFINDTESTDATA("../app/assets/social-contribution/regions.json"),path));
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(path));
    MainWindow window;window.setAttribute(Qt::WA_DontShowOnScreen);window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("annual-planning"));
    ConfirmAnnualSocial(workspace,2);
    auto input=[&](const char* id){return qobject_cast<QLineEdit*>(ActiveScenarioInput(workspace,id));};
    auto gross=input("gross"),social=input("social"),fund=input("fund");
    gross->setText("777777");QTRY_VERIFY_WITH_TIMEOUT(!social->text().isEmpty(),3000);
    const double socialYuan=social->text().toDouble(),fundYuan=fund->text().toDouble();
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");unit->setCurrentIndex(1);
    QTRY_VERIFY_WITH_TIMEOUT(!social->text().isEmpty(),3000);
    QCOMPARE(gross->text().toDouble(),77.7777);
    QVERIFY(std::abs(social->text().toDouble()*10000-socialYuan)<0.001);
    QVERIFY(std::abs(fund->text().toDouble()*10000-fundYuan)<0.001);
    const QString wanSocial=social->text(),wanFund=fund->text();
    auto button=workspace->findChild<QPushButton*>("primaryButton");button->click();
    QTRY_VERIFY_WITH_TIMEOUT(button->isEnabled() && !workspace->ResultHtml().isEmpty(),30000);
    QCOMPARE(social->text(),wanSocial);QCOMPARE(fund->text(),wanFund);
    gross->setText("77.7777001");QTest::qWait(450);QVERIFY(social->text().isEmpty());
    gross->setText("-1");QTest::qWait(450);QVERIFY(social->text().isEmpty());
    gross->setText("0");QTest::qWait(450);QVERIFY(social->text().isEmpty());
    gross->setText("77.7777");
    QVERIFY(QMetaObject::invokeMethod(workspace,"StartAnnualPreview",Qt::DirectConnection));
    QFile file(path);QVERIFY(file.open(QIODevice::ReadOnly));const QByteArray original=file.readAll();file.close();
    QJsonObject changed=QJsonDocument::fromJson(original).object();
    QJsonArray regions=changed.value("regions").toArray();QJsonObject first=regions[0].toObject();
    first["version"]=first.value("version").toInt()+1;regions[0]=first;changed["regions"]=regions;
    QVERIFY(file.open(QIODevice::WriteOnly|QIODevice::Truncate));file.write(QJsonDocument(changed).toJson());file.close();
    QTest::qWait(500);QVERIFY(social->text().isEmpty());QVERIFY(fund->text().isEmpty());
    QVERIFY(workspace->ResultHtml().isEmpty());
}

void SmartTaxTest::annualPreviewVisibilityABA()
{
    MainWindow window;window.setAttribute(Qt::WA_DontShowOnScreen);window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("annual-planning"));
    ConfirmAnnualSocial(workspace,2);
    auto input=[&](const char* id){return qobject_cast<QLineEdit*>(ActiveScenarioInput(workspace,id));};
    auto gross=input("gross"),social=input("social"),fund=input("fund");
    auto modules=window.findChild<QListWidget*>("moduleList");QVERIFY(modules);
    const int financial=ModuleRow(modules,"financial-statements"),smart=ModuleRow(modules,"smart-tax");
    QVERIFY(financial>=0 && smart>=0);
    gross->setText("400000");
    QTimer* previewTimer=nullptr;
    for(auto timer:workspace->findChildren<QTimer*>(QString(),Qt::FindDirectChildrenOnly))
        if(timer->isSingleShot() && timer->interval()==300)previewTimer=timer;
    QVERIFY(previewTimer && previewTimer->isActive());
    modules->setCurrentRow(financial);QVERIFY(!previewTimer->isActive());
    modules->setCurrentRow(smart);QVERIFY(previewTimer->isActive());
    auto finishWithoutDelivery=[&](){
        const auto workers=workspace->findChildren<QThread*>(QString(),Qt::FindDirectChildrenOnly);
        if(workers.isEmpty())return false;
        // The real thread completes, but its GUI reply remains queued until
        // after the actual navigation ABA. This avoids a timing-dependent test.
        workers.first()->wait();return true;
    };
    gross->setText("777777");QVERIFY(QMetaObject::invokeMethod(workspace,"StartAnnualPreview",Qt::DirectConnection));
    QVERIFY(finishWithoutDelivery());
    modules->setCurrentRow(financial);QVERIFY(!workspace->isVisible());
    modules->setCurrentRow(smart);QVERIFY(workspace->isVisible());
    QCOMPARE(window.findChild<SmartTaxWorkspace*>(),workspace);
    QCoreApplication::sendPostedEvents(workspace,QEvent::MetaCall);
    QVERIFY2(social->text().isEmpty() && fund->text().isEmpty(),"navigation accepted a reply from before Hide");
    QTRY_VERIFY_WITH_TIMEOUT(!social->text().isEmpty(),3000);

    gross->setText("450000");QVERIFY(QMetaObject::invokeMethod(workspace,"StartAnnualPreview",Qt::DirectConnection));
    QVERIFY(finishWithoutDelivery());window.close();window.show();
    QCoreApplication::sendPostedEvents(workspace,QEvent::MetaCall);
    QVERIFY2(social->text().isEmpty() && fund->text().isEmpty(),"close/show accepted a reply from before Hide");
    QTRY_VERIFY_WITH_TIMEOUT(!social->text().isEmpty(),3000);
    auto button=workspace->findChild<QPushButton*>("primaryButton");button->click();
    QTRY_VERIFY_WITH_TIMEOUT(button->isEnabled() && !workspace->ResultHtml().isEmpty(),30000);
    const QString official=workspace->ResultHtml(),amount=social->text();
    modules->setCurrentRow(financial);modules->setCurrentRow(smart);
    QCOMPARE(workspace->ResultHtml(),official);QCOMPARE(social->text(),amount);
    QTest::qWait(350);QCOMPARE(workspace->ResultHtml(),official);QCOMPARE(social->text(),amount);
    ConfirmAnnualSocial(workspace,1);fund->setText("500.00");
    modules->setCurrentRow(financial);modules->setCurrentRow(smart);
    QCOMPARE(fund->text(),QStringLiteral("500.00"));
    QTRY_VERIFY_WITH_TIMEOUT(!social->text().isEmpty(),3000);
    QCOMPARE(fund->text(),QStringLiteral("500.00"));
}

void SmartTaxTest::annualTabPaintBounds_data()
{
    QTest::addColumn<QSize>("size");
    QTest::newRow("1248")<<QSize(1248,828);QTest::newRow("1360")<<QSize(1360,860);
}

void SmartTaxTest::annualTabPaintBounds()
{
    QFETCH(QSize,size);
    MainWindow window;window.setAttribute(Qt::WA_DontShowOnScreen);window.resize(size);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("annual-planning"));
    auto tabs=workspace->findChild<QTabBar*>("smartTaxScenario");QCOMPARE(tabs->count(),11);
    for(int page=0;page<11;++page) {
        QTest::mouseClick(tabs,Qt::LeftButton,Qt::NoModifier,tabs->tabRect(page).center());QTest::qWait(25);
        QCOMPARE(tabs->currentIndex(),page);QCOMPARE(window.size(),size);
        for(int focus=0;focus<3;++focus) {
            if(focus){QApplication::setActiveWindow(&window);tabs->setFocus(Qt::TabFocusReason);}
            else tabs->clearFocus();
            if(focus==2) {
                QMouseEvent hover(QEvent::MouseMove,tabs->tabRect((page+1)%11).center(),
                    Qt::NoButton,Qt::NoButton,Qt::NoModifier);
                QApplication::sendEvent(tabs,&hover);
            }
            TabTextPaintDevice device;QPainter painter(&device);tabs->render(&painter);painter.end();
            QCOMPARE(device.engine.items.size(),11);
            for(const auto& item:device.engine.items) {
                QCOMPARE(item.pixelSize,14);
                QVERIFY2(!item.clipped,qPrintable(QStringLiteral("%1: %2 needs %3 px, clip %4 px")
                    .arg(tabs->tabData(page).toString(),item.text).arg(item.bounds.width()).arg(item.clip.width())));
                QVERIFY2(QRectF(tabs->rect()).contains(item.bounds),qPrintable(item.text+" outside bar"));
            }
            for(int tab=0;tab<11;++tab)QVERIFY(tabs->rect().contains(tabs->tabRect(tab)));
        }
    }
}

void SmartTaxTest::peopleSyncSourceBehavior()
{
    MainWindow window;window.show();window.resize(1248,828);
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("people-planning"));
    auto table=workspace->findChild<QTableWidget*>("smartTaxRecords");QVERIFY(table);
    auto sync=workspace->findChild<QCheckBox*>("smartTaxPeopleSync");QVERIFY(sync);
    auto count=workspace->findChild<QLabel*>("smartTaxPeopleCount");QVERIFY(count);
    auto action=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(action);
    auto add=workspace->findChild<QPushButton*>("smartTaxAddRecord");QVERIFY(add);
    auto clear=workspace->findChild<QPushButton*>("smartTaxRemoveRecord");QVERIFY(clear);
    auto social=workspace->findChild<QLineEdit*>("smartTaxInput_social");QVERIFY(social);
    QCOMPARE(table->rowCount(),1);
    QCOMPARE(count->text(),QStringLiteral("当前人数：1 人"));
    QVERIFY(sync->isChecked());
    QCOMPARE(table->item(0,0)->text(),social->text());
    QVERIFY(!(table->item(0,0)->flags()&Qt::ItemIsEditable));
    action->click();QTRY_VERIFY_WITH_TIMEOUT(action->isEnabled(),30000);
    QVERIFY(workspace->ResultHtml().isEmpty());
    social->setText("1200.00");
    QCOMPARE(table->item(0,0)->text(),QStringLiteral("1200.00"));
    add->click();QCOMPARE(table->rowCount(),2);
    action->click();QTRY_VERIFY_WITH_TIMEOUT(action->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    sync->setChecked(false);
    QCOMPARE(table->rowCount(),1);
    QCOMPARE(count->text(),QStringLiteral("当前人数：1 人"));
    QVERIFY(table->item(0,0)->flags()&Qt::ItemIsEditable);
    QVERIFY(workspace->ResultHtml().isEmpty());
    sync->setChecked(true);
    QCOMPARE(table->rowCount(),2);
    QCOMPARE(table->item(0,0)->text(),social->text());
    QCOMPARE(table->item(1,0)->text(),QStringLiteral("1000.00"));
    clear->click();QCOMPARE(table->rowCount(),1);
    QCOMPARE(table->item(0,0)->text(),social->text());
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);
    unit->setCurrentIndex(1);
    QCOMPARE(table->item(0,0)->text(),social->text());
    QVERIFY(workspace->OpenScenario("salary"));
    QVERIFY(workspace->OpenScenario("people-planning"));
    table=workspace->findChild<QTableWidget*>("smartTaxRecords");QVERIFY(table);
    sync=workspace->findChild<QCheckBox*>("smartTaxPeopleSync");QVERIFY(sync);
    social=workspace->findChild<QLineEdit*>("smartTaxInput_social");QVERIFY(social);
    QVERIFY(sync->isChecked());QCOMPARE(table->rowCount(),1);
    QCOMPARE(table->item(0,0)->text(),social->text());
    sync->setChecked(false);QCOMPARE(table->rowCount(),0);
    QVERIFY(workspace->OpenScenario("salary"));
    QVERIFY(workspace->OpenScenario("people-planning"));
    table=workspace->findChild<QTableWidget*>("smartTaxRecords");QVERIFY(table);
    sync=workspace->findChild<QCheckBox*>("smartTaxPeopleSync");QVERIFY(sync);
    QVERIFY(!sync->isChecked());QCOMPARE(table->rowCount(),0);
    add=workspace->findChild<QPushButton*>("smartTaxAddRecord");QVERIFY(add);
    for(int i=0;i<5;++i)add->click();
    QCOMPARE(table->rowCount(),5);
    sync->setChecked(true);
    QVERIFY(!sync->isChecked());QCOMPARE(table->rowCount(),5);
}

void SmartTaxTest::peopleFullResultFitsViewport_data()
{
    QTest::addColumn<QSize>("windowSize");
    QTest::addColumn<int>("people");
    QTest::addColumn<double>("gross");
    for(const QSize& size:{QSize(1248,828),QSize(1360,860)})
        for(int count:{2,5})for(double income:{300000.0,5000000.0,1000000000.0})
            QTest::newRow(qPrintable(QString("%1x%2-%3-people-%4").arg(size.width())
                .arg(size.height()).arg(count).arg(income)))<<size<<count<<income;
}

void SmartTaxTest::peopleFullResultFitsViewport()
{
    QFETCH(QSize,windowSize);QFETCH(int,people);QFETCH(double,gross);
    MainWindow window;window.resize(windowSize);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("people-planning"));
    QVERIFY(!workspace->findChild<QPushButton*>("smartTaxRecordResultMenu"));
    QVERIFY(!workspace->findChild<QPushButton*>("smartTaxRecordHelp"));
    for(QAbstractButton* button:workspace->findChildren<QAbstractButton*>())
        QVERIFY2(!button->isVisible() || button->text()!=QStringLiteral("?"),qPrintable(button->objectName()));
    auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result);
    auto table=workspace->findChild<QTableWidget*>("smartTaxRecords");QVERIFY(table);
    auto action=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(action);
    auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
    auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(form);
    auto add=workspace->findChild<QPushButton*>("smartTaxAddRecord");QVERIFY(add);
    auto input=[workspace](const char* id){return workspace->findChild<QLineEdit*>(QString("smartTaxInput_")+id);};
    for(const char* id:{"gross","months","fund"})
        QVERIFY(!workspace->findChild<QToolButton*>(QString("smartTaxFieldHelp_")+id));
    auto months=workspace->findChild<QComboBox*>("smartTaxInput_months");QVERIFY(months);
    QCOMPARE(months->count(),12);QVERIFY(months->lineEdit() && months->lineEdit()->isReadOnly());
    QCOMPARE(months->lineEdit()->alignment(),Qt::Alignment(Qt::AlignRight));
    input("gross")->setText(QString::number(gross,'f',2));
    input("social")->setText("2011.28");input("fund")->setText("2112.48");input("special")->setText("5833.67");
    for(int row=1;row<people;++row) {
        add->click();table->item(row,0)->setText("400.00");
        table->item(row,1)->setText("52.00");table->item(row,2)->setText("887.00");
    }
    QCOMPARE(table->rowCount(),people);
    QTest::qWait(80);
    const auto fullyVisible=[&window](QWidget* widget) {
        for(QWidget* ancestor=widget->parentWidget();ancestor;ancestor=ancestor->parentWidget()) {
            if(!ancestor->rect().contains(QRect(widget->mapTo(ancestor,QPoint()),widget->size())))return false;
            if(ancestor==&window)break;
        }
        return true;
    };
    QVERIFY(fullyVisible(result));QVERIFY(fullyVisible(table));QVERIFY(fullyVisible(action));
    auto hint=workspace->findChild<QLabel*>("smartTaxPeopleHint");QVERIFY(hint);
    QVERIFY(fullyVisible(hint));QVERIFY(!hint->wordWrap());
    QVERIFY(hint->fontMetrics().width(hint->text())<=hint->width());
    QCOMPARE(outer->verticalScrollBar()->maximum(),0);QCOMPARE(form->verticalScrollBar()->maximum(),0);
    if(qgetenv("SYY_PEOPLE_CAPTURE")=="1" && gross==300000.0 && people==2) {
        QDir().mkpath("capture");
        QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save(QString("capture/people-planning-%1x%2-empty.png")
            .arg(windowSize.width()).arg(windowSize.height())));
    }
    action->click();QTRY_VERIFY_WITH_TIMEOUT(action->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    SmartTaxRequest request=Example("people-planning");request.values["gross"]=gross;
    request.values["social"]=2011.28;request.values["fund"]=2112.48;request.values["special"]=5833.67;
    request.records.clear();
    request.records<<QMap<QString,double>{{"social",2011.28},{"fund",2112.48},{"special",5833.67}};
    for(int row=1;row<people;++row)request.records<<QMap<QString,double>{{"social",400},{"fund",52},{"special",887}};
    const SmartTaxResult oracle=SmartTaxEngine::Calculate(request);QVERIFY2(oracle.ok,qPrintable(oracle.error));
    QVERIFY(workspace->ResultHtml().contains(oracle.detailHtml));
    QString narrative=oracle.detailHtml;
    narrative.remove(QRegularExpression("<table[^>]*>.*?</table>",QRegularExpression::DotMatchesEverythingOption));
    QTextDocument document;document.setHtml(narrative);
    QString expected=document.toPlainText();expected.remove(QStringLiteral("原版计算过程与说明"));
    QCOMPARE(result->toPlainText().simplified(),expected.simplified());
    QVERIFY(!result->toPlainText().contains(QStringLiteral("原版计算过程与说明")));
    QVERIFY(result->toPlainText().contains(QStringLiteral("单位承担的社保是个人的2.5倍，公积金与个人承担的相同")));
    QVERIFY(!result->toPlainText().contains(QChar(0x2026)));
    QTRY_VERIFY_WITH_TIMEOUT(table->item(people-1,9) && !table->item(people-1,9)->text().isEmpty(),2000);
    QVERIFY(fullyVisible(result));QVERIFY(fullyVisible(table));QVERIFY(fullyVisible(action));
    QVERIFY2(result->document()->size().height()<=result->viewport()->height(),
        qPrintable(QString("document %1 > viewport %2").arg(result->document()->size().height()).arg(result->viewport()->height())));
    QVERIFY(table->viewport()->height()>=6*table->verticalHeader()->defaultSectionSize());
    for(int row=0;row<table->rowCount();++row)for(int col=0;col<3;++col)
        QCOMPARE(table->item(row,col)->textAlignment(),int(Qt::AlignRight|Qt::AlignVCenter));
    for(int row=0;row<table->rowCount();++row)for(int col=4;col<10;++col) {
        const QTableWidgetItem* item=table->item(row,col);QVERIFY(item && !item->text().isEmpty());
        const QFont font=item->data(Qt::FontRole).isValid()?item->font():table->font();
        QVERIFY2(QFontMetrics(font).width(item->text())<=table->columnWidth(col)-6,
            qPrintable(QString("Row %1 col %2 clips %3").arg(row).arg(col).arg(item->text())));
    }
    for(QAbstractScrollArea* area:QList<QAbstractScrollArea*>{outer,form,result,table}) {
        QCOMPARE(area->verticalScrollBar()->maximum(),0);QCOMPARE(area->horizontalScrollBar()->maximum(),0);
        const QPoint position=area->viewport()->rect().center();
        QWheelEvent wheel(QPointF(position),QPointF(area->viewport()->mapToGlobal(position)),
            -120,Qt::NoButton,Qt::NoModifier,Qt::Vertical);
        QApplication::sendEvent(area->viewport(),&wheel);
        QCOMPARE(area->verticalScrollBar()->value(),0);QCOMPARE(area->horizontalScrollBar()->value(),0);
    }
    for(const char* id:{"gross","social","fund","special"}) {
        QCOMPARE(input(id)->alignment(),Qt::Alignment(Qt::AlignRight));QVERIFY(fullyVisible(input(id)));
    }
    for(const char* id:{"social","special"}) {
        auto icon=workspace->findChild<QToolButton*>(QString("smartTaxFieldHelp_")+id);QVERIFY(icon);
        auto unit=workspace->findChild<QLabel*>(QString("smartTaxPeopleUnit_")+id);QVERIFY(unit);
        QVERIFY(icon->isVisible() && icon->isEnabled() && icon->text().isEmpty() && !icon->icon().isNull());
        QVERIFY(fullyVisible(icon));
        const int gap=icon->mapTo(workspace,QPoint()).x()-
            input(id)->mapTo(workspace,QPoint(input(id)->width(),0)).x();
        QVERIFY2(gap>=0 && gap<=unit->fontMetrics().width(unit->text())+12,
            qPrintable(QString("%1 editor gap %2").arg(id).arg(gap)));
        QVERIFY(unit->width()<=unit->fontMetrics().width(unit->text())+2);
    }
    if(qgetenv("SYY_PEOPLE_CAPTURE")=="1" && (gross==300000.0 || people==5)) {
        QDir().mkpath("capture");
        QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save(QString("capture/people-planning-%1x%2-%3-result%4.png")
            .arg(windowSize.width()).arg(windowSize.height()).arg(people)
            .arg(gross==300000.0?QString():QStringLiteral("-high"))));
    }
    workspace->findChild<QPushButton*>("smartTaxClearResult")->click();
    QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(result->toPlainText().isEmpty());
    QCOMPARE(table->rowCount(),people);QVERIFY(table->item(0,4)->text().isEmpty());
}

void SmartTaxTest::peoplePageRestoresSharedHost()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("salary"));
    workspace->findChild<QRadioButton*>("salaryIncomeMonthly")->click();
    workspace->findChild<QLineEdit*>("smartTaxInput_salary")->setText("10000.00");
    workspace->findChild<QLineEdit*>("smartTaxInput_social")->setText("1234.56");
    auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result);
    auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(form);
    const QFont originalFont=result->font();const int originalMargin=result->document()->documentMargin();
    const auto originalPolicy=result->verticalScrollBarPolicy();const auto originalFormPolicy=form->verticalScrollBarPolicy();
    const QString originalFormStyle=workspace->findChild<QWidget*>("smartTaxInputForm")->styleSheet();
    QVERIFY(workspace->OpenScenario("people-planning"));
    workspace->findChild<QPushButton*>("smartTaxAddRecord")->click();
    auto action=workspace->findChild<QPushButton*>("primaryButton");action->click();
    QTRY_VERIFY_WITH_TIMEOUT(action->isEnabled(),30000);QVERIFY(!workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->OpenScenario("salary"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_salary")->text(),QStringLiteral("10000.00"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_social")->text(),QStringLiteral("1234.56"));
    QCOMPARE(result->font(),originalFont);QCOMPARE(result->document()->documentMargin(),qreal(originalMargin));
    QCOMPARE(result->verticalScrollBarPolicy(),originalPolicy);QCOMPARE(form->verticalScrollBarPolicy(),originalFormPolicy);
    QCOMPARE(result->maximumHeight(),QWIDGETSIZE_MAX);
    QCOMPARE(workspace->findChild<QWidget*>("smartTaxInputForm")->styleSheet(),originalFormStyle);
    action->click();QTRY_VERIFY_WITH_TIMEOUT(action->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());QVERIFY(result->toPlainText().contains(QStringLiteral("个税")));
    QVERIFY(workspace->OpenScenario("people-planning"));
    QCOMPARE(workspace->findChild<QTableWidget*>("smartTaxRecords")->rowCount(),2);
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_social")->text(),QStringLiteral("1000.00"));
}

void SmartTaxTest::peopleDeductionDialogs()
{
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
    qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(QFINDTESTDATA("../app/deduction-items/rules.json")));
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("annual-planning"));
    const QString annualSpecial=workspace->findChild<QLineEdit*>("smartTaxInput_special")->text();
    QVERIFY(workspace->OpenScenario("salary"));
    workspace->findChild<QLineEdit*>("smartTaxInput_social")->setText("567.89");
    QVERIFY(workspace->OpenScenario("people-planning"));
    auto social=workspace->findChild<QLineEdit*>("smartTaxInput_social");QVERIFY(social);
    auto fund=workspace->findChild<QLineEdit*>("smartTaxInput_fund");QVERIFY(fund);
    auto special=workspace->findChild<QLineEdit*>("smartTaxInput_special");QVERIFY(special);
    auto socialButton=workspace->findChild<QToolButton*>("smartTaxFieldHelp_social");QVERIFY(socialButton);
    auto specialButton=workspace->findChild<QToolButton*>("smartTaxFieldHelp_special");QVERIFY(specialButton);
    auto table=workspace->findChild<QTableWidget*>("smartTaxRecords");QVERIFY(table);
    const QString initialSocial=social->text(),initialFund=fund->text(),initialSpecial=special->text();
    bool socialOpened=false,specialOpened=false;
    QTimer::singleShot(0,&window,[&](){
        if(auto dialog=window.findChild<SocialContributionDialog*>()) {socialOpened=true;dialog->reject();}
    });
    socialButton->click();QVERIFY(socialOpened);
    QCOMPARE(social->text(),initialSocial);QCOMPARE(fund->text(),initialFund);
    QTimer::singleShot(0,&window,[&](){
        if(auto dialog=window.findChild<DeductionItemsDialog*>()) {specialOpened=true;dialog->reject();}
    });
    specialButton->click();QVERIFY(specialOpened);QCOMPARE(special->text(),initialSpecial);
    SocialContributionResult expectedSocial;
    QTimer::singleShot(0,&window,[&](){
        if(auto dialog=window.findChild<SocialContributionDialog*>()) {
            expectedSocial=SocialContribution::Calculate(dialog->Selection(),0);
            if(qgetenv("SYY_PEOPLE_CAPTURE")=="1") {
                QDir().mkpath("capture");dialog->grab().save("capture/people-planning-social-dialog.png");
            }
            dialog->findChild<QPushButton*>("socialConfirm")->click();
        }
    });
    socialButton->click();QVERIFY(expectedSocial.employeeSocial>0);
    QCOMPARE(social->text(),QString::number(expectedSocial.employeeSocial/100.0,'f',2));
    QCOMPARE(fund->text(),QString::number(expectedSocial.employeeHousing/100.0,'f',2));
    QCOMPARE(table->item(0,0)->text(),social->text());QCOMPARE(table->item(0,1)->text(),fund->text());
    qint64 expectedSpecial=0;
    const auto confirmSpecial=[&](){
        if(auto dialog=window.findChild<DeductionItemsDialog*>()) {
            dialog->findChild<QSpinBox*>("deduction_baby_count")->setValue(2);
            if(qgetenv("SYY_PEOPLE_CAPTURE")=="1" && expectedSpecial==0) {
                QDir().mkpath("capture");dialog->grab().save("capture/people-planning-special-dialog.png");
            }
            QTimer::singleShot(20,&window,[](){
                for(QWidget* widget:QApplication::topLevelWidgets())
                    if(auto box=qobject_cast<QMessageBox*>(widget))if(box->isVisible())box->button(QMessageBox::Yes)->click();
            });
            dialog->findChild<QPushButton*>("deductionConfirm")->click();
            expectedSpecial=dialog->Selection().result.monthlySpecialCents;
        }
    };
    QTimer::singleShot(0,&window,confirmSpecial);specialButton->click();QVERIFY(expectedSpecial>0);
    QCOMPARE(special->text(),QString::number(expectedSpecial/100.0,'f',2));
    QCOMPARE(table->item(0,2)->text(),special->text());
    QTimer::singleShot(0,&window,[](){
        for(QWidget* widget:QApplication::topLevelWidgets())
            if(auto box=qobject_cast<QMessageBox*>(widget))if(box->isVisible())box->button(QMessageBox::No)->click();
    });
    QVERIFY(QMetaObject::invokeMethod(workspace,"Reset",Qt::DirectConnection));
    QCOMPARE(special->text(),QString::number(expectedSpecial/100.0,'f',2));
    bool retainedConfiguration=false;
    QTimer::singleShot(0,&window,[&](){
        if(auto dialog=window.findChild<DeductionItemsDialog*>()) {
            retainedConfiguration=dialog->findChild<QSpinBox*>("deduction_baby_count")->value()==2;
            dialog->reject();
        }
    });
    specialButton->click();QVERIFY(retainedConfiguration);
    workspace->findChild<QPushButton*>("smartTaxAddRecord")->click();
    auto action=workspace->findChild<QPushButton*>("primaryButton");action->click();
    QTRY_VERIFY_WITH_TIMEOUT(action->isEnabled(),30000);QVERIFY(!workspace->ResultHtml().isEmpty());
    QVERIFY(!workspace->ResultHtml().contains(QStringLiteral("扣除项规则：")));
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);unit->setCurrentIndex(1);
    QTimer::singleShot(0,&window,confirmSpecial);specialButton->click();
    QCOMPARE(special->text(),QString::number(expectedSpecial/1000000.0,'f',6));
    QCOMPARE(table->item(0,2)->text(),special->text());
    QVERIFY(workspace->ResultHtml().isEmpty());
    QTimer::singleShot(0,&window,[&](){
        if(auto dialog=window.findChild<SocialContributionDialog*>()) {
            QVERIFY(workspace->OpenScenario("salary"));dialog->findChild<QPushButton*>("socialConfirm")->click();
        }
    });
    socialButton->click();
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_social")->text(),QStringLiteral("567.89"));
    QVERIFY(workspace->OpenScenario("annual-planning"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_special")->text(),annualSpecial);
    QVERIFY(workspace->OpenScenario("people-planning"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_special")->text(),QString::number(expectedSpecial/1000000.0,'f',6));
    qunsetenv("SYY_SOCIAL_CONTRIBUTION_DATA");qunsetenv("SYY_DEDUCTION_RULES_DATA");
}

void SmartTaxTest::sidebarRecordingArticles()
{
    MainWindow window;window.show();window.resize(1248,828);
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("annual-planning"));
    auto sidebar=window.findChild<QWidget*>("sidebarResources");QVERIFY(sidebar && sidebar->isVisible());
    const QStringList annualTitles={QStringLiteral("工资发多少可以免个税?"),
        QStringLiteral("工资个税如何计算?"),QStringLiteral("年终奖个税如何计算?"),
        QStringLiteral("专项附加扣除如何扣?"),QStringLiteral("年中更新专项附加扣除如何处理"),
        QStringLiteral("发工资的证据链有哪些?"),QStringLiteral("工资发放的风险有哪些?"),
        QStringLiteral("老板要给自己发工资吗?")};
    const QStringList annualIds={"article-1-1","article-1-5","article-1-6","article-1-14",
        "article-1-40-1","article-1-9","article-1-13","article-1-32"};
    auto links=sidebar->findChildren<QPushButton*>("sidebarResourceLink",Qt::FindDirectChildrenOnly);
    QCOMPARE(links.size(),annualTitles.size());
    for(int i=0;i<links.size();++i) {
        QCOMPARE(links[i]->text(),annualTitles[i]);
        QCOMPARE(links[i]->property("resourceId").toString(),annualIds[i]);
        QVERIFY(links[i]->isEnabled() && links[i]->isVisible());
        qInfo()<<"SIDEBAR_ARTICLE_WIDTH"<<links[i]->text()<<links[i]->fontMetrics().width(links[i]->text())<<links[i]->width();
        QVERIFY2(links[i]->fontMetrics().width(links[i]->text())<=links[i]->width()-6,
            qPrintable(QStringLiteral("左栏文章标题被截断：")+links[i]->text()));
    }
    qInfo()<<"SIDEBAR_ARTICLES top="<<sidebar->mapTo(&window,QPoint()).y()
        <<"bottom="<<sidebar->mapTo(&window,QPoint()).y()+sidebar->height();
    QVERIFY(sidebar->mapTo(&window,QPoint()).y()>=480);
    QVERIFY(sidebar->mapTo(&window,QPoint()).y()+sidebar->height()<=window.height());
    MaterialOpenRecorder recorder;
    QDesktopServices::setUrlHandler("file",&recorder,"Capture");
    links[0]->click();
    QDesktopServices::unsetUrlHandler("file");
    QVERIFY(recorder.opened.toLocalFile().replace('\\','/').endsWith("/articles/1-1/index.pdf"));
    QVERIFY(workspace->OpenScenario("people-planning"));
    links=sidebar->findChildren<QPushButton*>("sidebarResourceLink",Qt::FindDirectChildrenOnly);
    QCOMPARE(links.size(),6);
    QCOMPARE(links[0]->text(),QStringLiteral("老板要给自己发工资吗?"));
    QCOMPARE(links[1]->property("resourceId").toString(),QStringLiteral("article-1-37"));
    auto peopleFooter=workspace->findChildren<QPushButton*>("smartTaxFooterLink");
    QCOMPARE(peopleFooter.size(),1);
    QCOMPARE(peopleFooter[0]->text(),QStringLiteral("发工资的8个证据链"));
    QCOMPARE(peopleFooter[0]->property("originalHelpId").toString(),QStringLiteral("gzzjl"));
    QCoreApplication::processEvents();
    qInfo()<<"PEOPLE_FOOTER"<<peopleFooter[0]->isEnabled()<<peopleFooter[0]->isVisible()
        <<peopleFooter[0]->geometry()<<peopleFooter[0]->parentWidget()->isVisible()
        <<peopleFooter[0]->mapTo(&window,QPoint())
        <<peopleFooter[0]->parentWidget()->mapTo(&window,QPoint());
    QVERIFY(peopleFooter[0]->isEnabled() && peopleFooter[0]->isVisible());
    auto clearResult=workspace->findChild<QPushButton*>("smartTaxClearResult");QVERIFY(clearResult);
    QVERIFY(peopleFooter[0]->mapTo(&window,QPoint()).x()>
        clearResult->mapTo(&window,QPoint(clearResult->width(),0)).x());
    QVERIFY(qAbs(peopleFooter[0]->mapTo(&window,QPoint()).x()-1052)<=30);
    QVERIFY(qAbs(peopleFooter[0]->mapTo(&window,QPoint()).y()-753)<=20);
    QVERIFY(peopleFooter[0]->fontMetrics().width(peopleFooter[0]->text())<=peopleFooter[0]->width()-2);
    QVERIFY(workspace->OpenScenario("income-forms"));
    links=sidebar->findChildren<QPushButton*>("sidebarResourceLink",Qt::FindDirectChildrenOnly);
    QCOMPARE(links.size(),8);
    QCOMPARE(links[2]->property("resourceId").toString(),QStringLiteral("article-1-15-1"));
    QVERIFY(links[2]->isEnabled());
    for(int i=0;i<3;++i) {
        QCOMPARE(links[4+i]->property("resourceId").toString(),QStringLiteral("article-2-%1").arg(12+i));
        auto link=links[4+i];
        QTRY_VERIFY(link->isEnabled() && link->isVisible());
        QVERIFY(link->fontMetrics().width(link->text())<=link->width()-6);
        QDesktopServices::setUrlHandler("file",&recorder,"Capture");
        link->click();
        QDesktopServices::unsetUrlHandler("file");
        const QString expected=QStringLiteral("/articles/2-%1/index.pdf").arg(12+i);
        QVERIFY(recorder.opened.toLocalFile().replace('\\','/').endsWith(expected));
    }
    QVERIFY(workspace->OpenScenario("equity-structure"));
    links=sidebar->findChildren<QPushButton*>("sidebarResourceLink",Qt::FindDirectChildrenOnly);
    QCOMPARE(links.size(),2);
    QCOMPARE(links[0]->property("resourceId").toString(),QStringLiteral("article-5-1"));
    QCOMPARE(links[1]->property("resourceId").toString(),QStringLiteral("article-5-2"));
    QVERIFY(links[0]->isEnabled() && links[1]->isEnabled());
    workspace->ShowHome();
    QVERIFY(!sidebar->isVisible());
    QVERIFY(workspace->OpenScenario("annual-planning"));
    QVERIFY(sidebar->isVisible());
    auto modules=window.findChild<QListWidget*>("moduleList");QVERIFY(modules);
    modules->setCurrentRow(3);
    QVERIFY(!sidebar->isVisible());
}

void SmartTaxTest::recordingFooterLinks()
{
    MainWindow window;window.show();window.resize(1248,828);
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    auto report=workspace->findChild<QPushButton*>("smartTaxOpenReport");QVERIFY(report);
    QVERIFY(workspace->OpenScenario("income-forms"));
    QCoreApplication::processEvents();
    auto links=workspace->findChildren<QPushButton*>("smartTaxFooterLink");
    QCOMPARE(links.size(),4);
    const QStringList titles={QStringLiteral("工资和劳务报酬哪个更省税?"),
        QStringLiteral("工资劳务报酬缴税对比"),QStringLiteral("工资和劳务报酬6大差异"),
        QStringLiteral("个体户老板又在其他公司上班，个税如何缴?")};
    for(int i=0;i<links.size();++i) {
        QCOMPARE(links[i]->text(),titles[i]);
        QVERIFY(links[i]->isEnabled());
        QVERIFY(links[i]->isVisible());
        QVERIFY2(links[i]->fontMetrics().width(links[i]->text())<=links[i]->width()-2,
            qPrintable(QStringLiteral("底部文章标题被截断：")+links[i]->text()));
        QVERIFY(links[i]->mapTo(&window,QPoint(0,links[i]->height())).y()<=window.height());
    }
    QVERIFY(!report->isVisible());
    links[0]->click();
    auto gzlwbclower=workspace->findChild<QDialog*>("originalHelp_gzlwbclower");
    QVERIFY(gzlwbclower && gzlwbclower->isVisible()); gzlwbclower->close();

    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(!report->isVisible() && report->isEnabled());
    for(auto* link:links)
        QVERIFY2(link->fontMetrics().width(link->text())<=link->width()-2,
            qPrintable(QStringLiteral("测算后资料标题被截断：")+link->text()));
    QVERIFY(links.last()->mapTo(&window,QPoint()).x()>=730);
    QVERIFY(workspace->OpenScenario("equity-structure"));
    QCoreApplication::processEvents();
    auto footer=workspace->findChild<QWidget*>("smartTaxEquityFooter");
    QVERIFY(footer && footer->isVisible());
    links=footer->findChildren<QPushButton*>("smartTaxFooterLink",Qt::FindDirectChildrenOnly);
    QCOMPARE(links.size(),3);
    QCOMPARE(links[2]->text(),QStringLiteral("股权9条生命线"));
    QVERIFY(links[0]->isEnabled() && links[1]->isEnabled() && links[2]->isEnabled());
    for(auto* link:links) {
        QVERIFY(link->isVisible());
        QVERIFY2(link->fontMetrics().width(link->text())<=link->width()-2,
            qPrintable(QStringLiteral("底部文章标题被截断：")+link->text()));
    }
    QVERIFY(footer->mapTo(&window,QPoint(0,footer->height())).y()<=window.height());
    links[2]->click();
    auto gqsmx=workspace->findChild<QDialog*>("originalHelp_gqsmx");
    QVERIFY(gqsmx && gqsmx->isVisible()); gqsmx->close();

    auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
    QCOMPARE(outer->verticalScrollBar()->maximum(),0);
    auto formScroll=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(formScroll);
    QCOMPARE(formScroll->verticalScrollBar()->maximum(),0);
    QCOMPARE(formScroll->horizontalScrollBar()->maximum(),0);
    auto targetType=workspace->findChild<QComboBox*>("smartTaxInput_targetType");QVERIFY(targetType);
    auto targetCell=workspace->findChild<QWidget*>("smartTaxField_targetType");QVERIFY(targetCell);
    for(int choice=0;choice<targetType->count();++choice) {
        targetType->setCurrentIndex(choice);
        QCoreApplication::processEvents();
        QCOMPARE(formScroll->verticalScrollBar()->maximum(),0);
        QVERIFY(targetCell->mapTo(workspace,QPoint(0,targetCell->height())).y()<=
            calculate->mapTo(workspace,QPoint()).y());
    }
    targetType->setCurrentIndex(0);
    auto owners=workspace->findChild<QTableWidget*>("smartTaxShareholders");QVERIFY(owners);
    auto addOwner=workspace->findChild<QPushButton*>("smartTaxAddShareholder");QVERIFY(addOwner);
    addOwner->click();addOwner->click();
    qobject_cast<QLineEdit*>(owners->cellWidget(0,1))->setText("60");
    qobject_cast<QLineEdit*>(owners->cellWidget(1,1))->setText("40");
    calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    auto equityResult=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(equityResult);
    QTRY_COMPARE(equityResult->property("revealProgress").toInt(),100);
    for(QAbstractScrollArea* area:workspace->findChildren<QAbstractScrollArea*>())if(area->isVisible()) {
        QCOMPARE(area->verticalScrollBar()->maximum(),0);
        QCOMPARE(area->horizontalScrollBar()->maximum(),0);
    }
    QVERIFY(workspace->OpenScenario("intermediary"));
    QCoreApplication::processEvents();
    links=workspace->findChildren<QPushButton*>("smartTaxFooterLink");
    QCOMPARE(links.size(),5);
    QCOMPARE(links[0]->text(),QStringLiteral("签订居间合同"));
    QVERIFY(links[0]->isEnabled());
    for(int i=0;i<links.size();++i) {
        QVERIFY(links[i]->isVisible());
        QVERIFY2(links[i]->fontMetrics().width(links[i]->text())<=links[i]->width()-2,
            qPrintable(QStringLiteral("底部文章标题被截断：")+links[i]->text()));
        QVERIFY(links[i]->mapTo(&window,QPoint(0,links[i]->height())).y()<=window.height());
        if(i>0) {
            QVERIFY(links[i]->isEnabled());
            links[i]->click();
            const QStringList topics={QString(),"jjfhf","jjfbl","dejjf","jjfgsjs"};
            auto help=workspace->findChild<QDialog*>("originalHelp_"+topics[i]);QVERIFY(help && help->isVisible());
            auto movie=help->findChild<QMovie*>("originalHelpMovie");QVERIFY(movie && movie->isValid());
            QVERIFY(movie->fileName().replace('\\','/').endsWith("/"+topics[i]+".gif"));
            help->close();QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
        }
    }
    workspace->findChild<QLineEdit*>("smartTaxInput_gross")->setText(QStringLiteral("100000.00"));
    calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(report->isVisible() && report->isEnabled());
    for(auto* link:links)
        QVERIFY2(link->fontMetrics().width(link->text())<=link->width()-2,
            qPrintable(QStringLiteral("测算后资料标题被截断：")+link->text()));
    QVERIFY(links.last()->mapTo(&window,QPoint()).x()>=900);
    for(int i=0;i<6;++i) {
        auto card=workspace->findChild<QTextBrowser*>("smartTaxModeResult"+QString::number(i));
        QVERIFY(card);
        QTRY_COMPARE(card->property("revealProgress").toInt(),100);
        QVERIFY2(!card->toPlainText().contains(QChar(0x2026)),
            qPrintable(QStringLiteral("结果框仍省略原引擎文字：%1").arg(i)));
        QCOMPARE(card->verticalScrollBar()->maximum(),0);
        QCOMPARE(card->horizontalScrollBar()->maximum(),0);
    }
    QVERIFY(workspace->OpenScenario("income-forms"));
    QCoreApplication::processEvents();
    QCOMPARE(workspace->findChildren<QPushButton*>("smartTaxFooterLink").size(),4);
    QVERIFY(workspace->OpenScenario("intermediary"));
    QCoreApplication::processEvents();
    links=workspace->findChildren<QPushButton*>("smartTaxFooterLink");
    QCOMPARE(links.size(),5);
    bool opened=false;
    QTimer::singleShot(0,[&](){
        if(auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget())){
            opened=dialog->objectName()=="businessContract_jjht";dialog->reject();
        }
    });
    links[0]->click();QVERIFY(opened);
}

void SmartTaxTest::recordingTaxBurdenDual()
{
    const bool captureImages=!qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE");
    MainWindow window;window.show();window.resize(1248,828);
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QDir().mkpath("capture");
    for(const QString& current:QStringList{"vat-sales","vat-credit"}) {
        QVERIFY(workspace->OpenScenario(current));QTest::qWait(50);
        auto tabs=workspace->findChild<QTabBar*>("smartTaxScenario");QVERIFY(tabs && !tabs->isVisible());
        auto credit=workspace->findChild<QLineEdit*>("smartTaxInput_credit");QVERIFY(credit);
        auto sales=workspace->findChild<QLineEdit*>("smartTaxInput_sales");QVERIFY(sales);
        auto burden=workspace->findChild<QLineEdit*>("smartTaxInput_burden");QVERIFY(burden);
        auto outputRate=workspace->findChild<QComboBox*>("smartTaxInput_outputRate");QVERIFY(outputRate);
        credit->setText("100000.00");sales->setText("1000000.00");burden->setText("3");
        outputRate->setCurrentIndex(outputRate->findData(13));
        auto primary=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(primary);
        auto secondary=workspace->findChild<QTextBrowser*>("smartTaxDualResult");QVERIFY(secondary);
        QVERIFY(!credit->isReadOnly() && !sales->isReadOnly() && !burden->isReadOnly());
        QVERIFY(primary->isReadOnly() && secondary->isReadOnly());
        QTextBrowser* salesResult=current=="vat-sales"?primary:secondary;
        QTextBrowser* creditResult=current=="vat-credit"?primary:secondary;
        QCOMPARE(salesResult->mapTo(&window,QPoint()).x(),321);
        QCOMPARE(creditResult->mapTo(&window,QPoint()).x(),321);
        QVERIFY(salesResult->mapTo(&window,QPoint(0,salesResult->height())).y()<creditResult->mapTo(&window,QPoint()).y());
        QVERIFY(window.rect().contains(QRect(creditResult->mapTo(&window,QPoint()),creditResult->size())));
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
        auto calculateOther=workspace->findChild<QPushButton*>("smartTaxDualCalculate");QVERIFY(calculateOther);
        if(captureImages)QVERIFY(window.grab().save(QString("capture/recording-%1-dual-empty-1248.png").arg(current)));
        QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save(QString("capture/recording-%1-dual-empty-1248.png").arg(current)));
        calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(!workspace->ResultHtml().isEmpty());
        const QString primaryHtml=workspace->ResultHtml();
        calculateOther->click();
        QVERIFY(!secondary->toPlainText().isEmpty());
        QCOMPARE(workspace->ResultHtml(),primaryHtml);
        QVERIFY(salesResult->toPlainText().contains(QStringLiteral("价税合计为：1130000.00 元")));
        QVERIFY(salesResult->toPlainText().contains(QStringLiteral("1000000.00 × (1 + 13%)")));
        QVERIFY(creditResult->toPlainText().contains(QStringLiteral("进项税额为：100000.00 元")));
        QVERIFY(salesResult->document()->size().height()<=salesResult->viewport()->height());
        QVERIFY(creditResult->document()->size().height()<=creditResult->viewport()->height());
        QTRY_COMPARE(primary->property("revealProgress").toInt(),100);
        QTRY_COMPARE(secondary->property("revealProgress").toInt(),100);
        auto alternateReport=workspace->findChild<QPushButton*>("smartTaxDualOpenReport");
        QVERIFY(alternateReport && alternateReport->isEnabled());
        QVERIFY(!alternateReport->isVisible());
        QCOMPARE(workspace->findChildren<QPushButton*>("smartTaxDualOpenReport").size(),1);
        MaterialOpenRecorder reportRecorder;
        QDesktopServices::setUrlHandler("file",&reportRecorder,"Capture");
        alternateReport->click();
        QDesktopServices::unsetUrlHandler("file");
        QVERIFY(reportRecorder.opened.isLocalFile());
        QFile preview(reportRecorder.opened.toLocalFile());QVERIFY(preview.open(QIODevice::ReadOnly));
        const QString otherHtml=QString::fromUtf8(preview.readAll());
        QVERIFY(otherHtml.contains(current=="vat-sales"?QStringLiteral("由销售额倒算进项"):
            QStringLiteral("由进项倒算销售额")));
        QVERIFY(otherHtml!=primaryHtml);
        auto primaryReport=workspace->findChild<QPushButton*>("smartTaxOpenReport");
        QVERIFY(primaryReport && primaryReport->isEnabled());
        QVERIFY(!primaryReport->isVisible());
        QDesktopServices::setUrlHandler("file",&reportRecorder,"Capture");
        primaryReport->click();
        QDesktopServices::unsetUrlHandler("file");
        QFile primaryPreview(reportRecorder.opened.toLocalFile());
        QVERIFY(primaryPreview.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromUtf8(primaryPreview.readAll()),primaryHtml);
        auto primaryClear=workspace->findChild<QPushButton*>("smartTaxClearResult");
        auto otherClear=workspace->findChild<QPushButton*>("smartTaxDualClear");
        QVERIFY(primaryClear && otherClear);
        primaryClear->click();
        QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(alternateReport->isEnabled());
        QVERIFY(!secondary->toPlainText().isEmpty());
        calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(!workspace->ResultHtml().isEmpty());
        otherClear->click();
        QVERIFY(!alternateReport->isEnabled());
        QVERIFY(!workspace->ResultHtml().isEmpty());
        QVERIFY(primaryReport->isEnabled());
        calculateOther->click();
        QVERIFY(alternateReport->isEnabled());
        QTRY_COMPARE(primary->property("revealProgress").toInt(),100);
        QTRY_COMPARE(secondary->property("revealProgress").toInt(),100);
        auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
        auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(form);
        for(QAbstractScrollArea* area:workspace->findChildren<QAbstractScrollArea*>())if(area->isVisible()) {
            QCOMPARE(area->verticalScrollBar()->maximum(),0);
            QCOMPARE(area->horizontalScrollBar()->maximum(),0);
        }
        QCOMPARE(outer->verticalScrollBar()->maximum(),0);
        QCOMPARE(form->verticalScrollBar()->maximum(),0);
        if(captureImages)QVERIFY(window.grab().save(QString("capture/recording-%1-dual-result-1248.png").arg(current)));
        QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save(QString("capture/recording-%1-dual-result-1248.png").arg(current)));
    }
}

void SmartTaxTest::recordingEquityDrag()
{
    MainWindow window;window.show();window.resize(1248,828);
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("equity-structure"));QTest::qWait(60);
    auto table=workspace->findChild<QTableWidget*>("smartTaxShareholders");QVERIFY(table);
    QCOMPARE(table->rowCount(),0);
    const auto sources=workspace->findChildren<QPushButton*>("smartTaxEquityKind");
    const auto ownerSlots=workspace->findChildren<QPushButton*>("smartTaxEquitySlot");
    QCOMPARE(sources.size(),4);QCOMPARE(ownerSlots.size(),10);
    auto targetChoice=workspace->findChild<QPushButton*>("smartTaxEquityTargetChoice");
    QVERIFY(targetChoice && targetChoice->isVisible());
    auto targetType=workspace->findChild<QComboBox*>("smartTaxInput_targetType");
    QVERIFY(targetType);
    QCOMPARE(targetType->currentIndex(),0);
    QTest::mouseDClick(targetChoice,Qt::LeftButton);
    QCOMPARE(targetType->currentIndex(),1);
    QTest::mouseDClick(targetChoice,Qt::LeftButton);
    QCOMPARE(targetType->currentIndex(),0);
    QVERIFY(!QPixmap(":/smart-tax/equity-natural").isNull());
    QVERIFY(!QPixmap(":/smart-tax/equity-partnership").isNull());
    auto report=workspace->findChild<QPushButton*>("smartTaxOpenReport");QVERIFY(report);
    QVERIFY(!report->isVisible());
    QDir().mkpath("capture");
    QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save("capture/recording-equity-drag-empty-1248.png"));
    for(int index=0;index<2;++index) {
        QMimeData data;data.setData("application/x-smart-tax-equity-kind",QByteArray::number(index));
        QDragEnterEvent enter(ownerSlots[index]->rect().center(),Qt::CopyAction,&data,
            Qt::LeftButton,Qt::NoModifier);
        QApplication::sendEvent(ownerSlots[index],&enter);QVERIFY(enter.isAccepted());
        QDropEvent drop(ownerSlots[index]->rect().center(),Qt::CopyAction,&data,
            Qt::LeftButton,Qt::NoModifier);
        QApplication::sendEvent(ownerSlots[index],&drop);QVERIFY(drop.isAccepted());
    }
    QCOMPARE(table->rowCount(),2);
    QCOMPARE(qobject_cast<QComboBox*>(table->cellWidget(0,0))->currentIndex(),0);
    QCOMPARE(qobject_cast<QComboBox*>(table->cellWidget(1,0))->currentIndex(),1);
    qobject_cast<QLineEdit*>(table->cellWidget(0,1))->setText("60");
    qobject_cast<QLineEdit*>(table->cellWidget(1,1))->setText("40");
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result->isReadOnly());
    QTRY_COMPARE(result->property("revealProgress").toInt(),100);
    QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save("capture/recording-equity-drag-result-1248.png"));
    for(QAbstractScrollArea* area:workspace->findChildren<QAbstractScrollArea*>())if(area->isVisible()) {
        QCOMPARE(area->verticalScrollBar()->maximum(),0);
        QCOMPARE(area->horizontalScrollBar()->maximum(),0);
    }
    QVERIFY(report->isVisible() && report->isEnabled());
    QVERIFY(result->isAncestorOf(report));
    MaterialOpenRecorder recorder;
    QDesktopServices::setUrlHandler("file",&recorder,"Capture");
    report->click();
    QDesktopServices::unsetUrlHandler("file");
    QVERIFY(recorder.opened.isLocalFile());
    QFile opened(recorder.opened.toLocalFile());QVERIFY(opened.open(QIODevice::ReadOnly));
    QCOMPARE(QString::fromUtf8(opened.readAll()),workspace->ResultHtml());
    auto reset=workspace->findChild<QPushButton*>("smartTaxClearResult");QVERIFY(reset && reset->isEnabled());
    QCOMPARE(reset->text(),QStringLiteral("重置"));
    QTimer::singleShot(0,[](){
        if(QMessageBox* dialog=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))
            dialog->button(QMessageBox::Yes)->click();
    });
    reset->click();
    QCOMPARE(workspace->findChild<QTableWidget*>("smartTaxShareholders")->rowCount(),0);
    QVERIFY(workspace->ResultHtml().isEmpty());
}

void SmartTaxTest::equitySparseSlots()
{
    MainWindow window;window.show();window.resize(1248,828);
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("equity-structure"));
    auto table=workspace->findChild<QTableWidget*>("smartTaxShareholders");QVERIFY(table);
    const auto ownerSlots=workspace->findChildren<QPushButton*>("smartTaxEquitySlot");
    QCOMPARE(ownerSlots.size(),10);
    for(const int slotIndex:{5,1}) {
        QMimeData data;data.setData("application/x-smart-tax-equity-kind",
            QByteArray::number(slotIndex==5?0:1));
        QDragEnterEvent enter(ownerSlots[slotIndex]->rect().center(),Qt::CopyAction,&data,
            Qt::LeftButton,Qt::NoModifier);
        QApplication::sendEvent(ownerSlots[slotIndex],&enter);
        QVERIFY(enter.isAccepted());
        QDropEvent drop(ownerSlots[slotIndex]->rect().center(),Qt::CopyAction,&data,
            Qt::LeftButton,Qt::NoModifier);
        QApplication::sendEvent(ownerSlots[slotIndex],&drop);
        QVERIFY(drop.isAccepted());
        QVERIFY(ownerSlots[slotIndex]->property("occupied").toBool());
    }
    QCOMPARE(table->rowCount(),2);
    QVERIFY(!ownerSlots[0]->property("occupied").toBool());
    for(const QPair<int,int>& move:{QPair<int,int>(5,8),QPair<int,int>(8,5)}) {
        QMimeData data;data.setData("application/x-smart-tax-equity-slot",QByteArray::number(move.first));
        QDragEnterEvent enter(ownerSlots[move.second]->rect().center(),Qt::MoveAction,&data,
            Qt::LeftButton,Qt::NoModifier);
        QApplication::sendEvent(ownerSlots[move.second],&enter);
        QVERIFY(enter.isAccepted());
        QDropEvent drop(ownerSlots[move.second]->rect().center(),Qt::MoveAction,&data,
            Qt::LeftButton,Qt::NoModifier);
        QApplication::sendEvent(ownerSlots[move.second],&drop);
        QVERIFY(drop.isAccepted());
        QVERIFY(!ownerSlots[move.first]->property("occupied").toBool());
        QVERIFY(ownerSlots[move.second]->property("occupied").toBool());
        QCOMPARE(table->rowCount(),2);
    }
    QMimeData collision;collision.setData("application/x-smart-tax-equity-slot","5");
    QDragEnterEvent collisionEnter(ownerSlots[1]->rect().center(),Qt::MoveAction,&collision,
        Qt::LeftButton,Qt::NoModifier);
    QApplication::sendEvent(ownerSlots[1],&collisionEnter);
    QDropEvent collisionDrop(ownerSlots[1]->rect().center(),Qt::MoveAction,&collision,
        Qt::LeftButton,Qt::NoModifier);
    QApplication::sendEvent(ownerSlots[1],&collisionDrop);
    QVERIFY(!collisionDrop.isAccepted());
    QVERIFY(ownerSlots[5]->property("occupied").toBool());
    QVERIFY(ownerSlots[1]->property("occupied").toBool());
    qobject_cast<QLineEdit*>(table->cellWidget(0,1))->setText("60");
    qobject_cast<QLineEdit*>(table->cellWidget(1,1))->setText("40");
    QVERIFY(workspace->OpenScenario("salary"));
    QVERIFY(workspace->OpenScenario("equity-structure"));
    table=workspace->findChild<QTableWidget*>("smartTaxShareholders");QVERIFY(table);
    QCOMPARE(table->rowCount(),2);
    const auto restored=workspace->findChildren<QPushButton*>("smartTaxEquitySlot");
    QCOMPARE(restored.size(),10);
    QVERIFY(restored[5]->property("occupied").toBool());
    QVERIFY(restored[1]->property("occupied").toBool());
    QVERIFY(!restored[0]->property("occupied").toBool());
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->ResultHtml().contains(QStringLiteral("第 6 号股东")));
    QVERIFY(workspace->ResultHtml().contains(QStringLiteral("第 2 号股东")));
    QVERIFY(!workspace->ResultHtml().contains(QStringLiteral("第 1 号股东")));
}

void SmartTaxTest::nativeWindowSizesAndDpi()
{
    QScreen* screen = QGuiApplication::primaryScreen(); QVERIFY(screen);
    qInfo().noquote() << "NATIVE_SCREEN geometry=" << screen->geometry()
                      << "available=" << screen->availableGeometry()
                      << "logicalDpi=" << screen->logicalDotsPerInch()
                      << "devicePixelRatio=" << screen->devicePixelRatio();
    MainWindow window; window.show();
    QDir().mkpath("capture");
    QCOMPARE(window.minimumSize(),QSize(1248,828));
    const QList<QSize> sizes = {QSize(1248, 828), QSize(1366, 828), QSize(1920, 1080)};
    for (const QSize& requested : sizes) {
        window.resize(requested); QTest::qWait(90);
        const QPixmap shot = window.grab(); QVERIFY(!shot.isNull());
        const QString path = QString("capture/u6-native-%1x%2.png").arg(requested.width()).arg(requested.height());
        QVERIFY2(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || shot.save(path), qPrintable(path));
        qInfo().noquote() << "NATIVE_WINDOW requested=" << requested
                          << "actual=" << window.size() << "grab=" << shot.size();
    }
}

void SmartTaxTest::recordingViewportAndResultReveal()
{
    const bool captureImages=!qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE");
    MainWindow window; window.show();
    window.resize(1120,720);
    QCOMPARE(window.size(),QSize(1248,828));
    auto workspace=window.findChild<SmartTaxWorkspace*>(); QVERIFY(workspace);
    auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea"); QVERIFY(outer);
    auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll"); QVERIFY(form);
    auto result=workspace->findChild<QTextBrowser*>("smartTaxResult"); QVERIFY(result);
    const int scaledRounding=QGuiApplication::primaryScreen()->devicePixelRatio()>1.0?2:0;
    if(captureImages)QDir().mkpath("capture");
    for(const QString& id:{"invoice-uplift","annual-planning","salary","multi-source-income",
        "people-planning","intermediary","property-sale","monthly-payroll","equity-structure","income-forms"}) {
        QVERIFY2(workspace->OpenScenario(id),qPrintable(id));
        QTest::qWait(70);
        if(id=="salary") {
            auto panel=workspace->findChild<SalaryMeasurementPanel*>("salaryMeasurementPanel");
            QVERIFY(panel && panel->isVisible());
            for(const char* name:{"salaryWageResult","salaryBonusResult","salaryCombinedResult",
                "salaryCalculateWage","salaryCalculateBonus","salaryCalculateCombined","salaryClearResults"}) {
                auto control=panel->findChild<QWidget*>(name);QVERIFY(control && control->isVisible());
                QVERIFY(window.rect().contains(QRect(control->mapTo(&window,QPoint()),control->size())));
            }
            QCOMPARE(outer->verticalScrollBar()->maximum(),0);QCOMPARE(outer->horizontalScrollBar()->maximum(),0);
            continue;
        }
        if(id=="monthly-payroll") {
            auto panel=workspace->findChild<MonthlyPayrollPanel*>();QVERIFY(panel && panel->isVisible());
            auto table=panel->findChild<QTableWidget*>("monthlyEmployeeTable");QVERIFY(table);QCOMPARE(table->columnCount(),12);
            QCOMPARE(table->verticalScrollBar()->maximum(),0);QCOMPARE(table->horizontalScrollBar()->maximum(),0);
            QCOMPARE(outer->verticalScrollBar()->maximum(),0);QCOMPARE(outer->horizontalScrollBar()->maximum(),0);
            for(const char* name:{"monthlyImport","monthlyClearGross","monthlyClearNet","monthlyCalculate","monthlyExport","monthlyClearAll"}) {
                auto button=panel->findChild<QPushButton*>(name);QVERIFY(button && button->isVisible());
                QVERIFY(window.rect().contains(QRect(button->mapTo(&window,QPoint()),button->size())));
            }
            if(captureImages)QVERIFY(window.grab().save("capture/recording-monthly-empty-1248.png"));
            continue;
        }
        QWidget* visibleResult=(id=="intermediary" || id=="income-forms") ?
            workspace->findChild<QWidget*>("smartTaxModeCards") : static_cast<QWidget*>(result);
        QVERIFY(visibleResult && visibleResult->isVisible());
        qInfo().noquote() << "RECORDING_PAGE" << id
                          << "outerScroll=" << outer->verticalScrollBar()->maximum()
                          << "formScroll=" << form->verticalScrollBar()->maximum()
                          << "resultTop=" << visibleResult->mapTo(&window,QPoint()).y()
                          << "resultBottom=" << visibleResult->mapTo(&window,QPoint(0,visibleResult->height())).y();
        QCOMPARE(outer->verticalScrollBar()->maximum(),0);
        QCOMPARE(outer->horizontalScrollBar()->maximum(),0);
        QCOMPARE(form->verticalScrollBar()->maximum(),0);
        QCOMPARE(form->horizontalScrollBar()->maximum(),0);
        auto action=workspace->findChild<QPushButton*>("primaryButton");
        auto clear=workspace->findChild<QPushButton*>("smartTaxClearResult");
        qInfo().noquote() << "ACTION_GEOMETRY" << id
                          << "calculate=" << action->mapTo(&window,QPoint())
                          << "clear=" << clear->mapTo(&window,QPoint());
        if(id=="multi-source-income") {
            auto fields=workspace->findChild<QWidget*>("smartTaxMultiSourceFields");QVERIFY(fields);
            qInfo().noquote() << "MULTI_SOURCE_FIELDS top=" << fields->mapTo(&window,QPoint()).y()
                              << "height=" << fields->height()
                              << "actionHeight=" << action->height();
            QVERIFY(std::abs(action->mapTo(&window,QPoint()).x()-467)<=4);
            QVERIFY(std::abs(clear->mapTo(&window,QPoint()).x()-830)<=4);
            QVERIFY(std::abs(action->mapTo(&window,QPoint()).y()-439)<=10);
            QVERIFY(std::abs(visibleResult->mapTo(&window,QPoint()).y()-476)<=10);
            // Issue #58's accepted revision hides this page's full-report link.
            QVERIFY(!workspace->findChild<QPushButton*>("smartTaxOpenReport")->isVisible());
        }
        if(id=="property-sale") {
            const QPoint actionPos=action->mapTo(&window,QPoint());
            const QPoint clearPos=clear->mapTo(&window,QPoint());
            QCOMPARE(actionPos.x(),521);
            QCOMPARE(clearPos.x(),758);
            // Issue 69: the reference header leaves 24px instead of 50px above
            // this form, making room for the complete original result below it.
            QVERIFY(qAbs(actionPos.y()-352)<=scaledRounding);
            QVERIFY(qAbs(clearPos.y()-352)<=scaledRounding);
            QVERIFY(qAbs(visibleResult->mapTo(&window,QPoint()).y()-404)<=scaledRounding);
            QVERIFY(workspace->findChild<QRadioButton*>("propertySaleResidential")->isVisible());
            QVERIFY(workspace->findChild<QCheckBox*>("propertySaleOnlyHome")->isVisible());
            QVERIFY(!workspace->findChild<QPushButton*>("smartTaxOpenReport")->isVisible());
        }
        QVERIFY(action->mapTo(&window,QPoint(0,action->height())).y()<=window.height());
        QVERIFY(clear->mapTo(&window,QPoint(0,clear->height())).y()<=window.height());
        QVERIFY(visibleResult->mapTo(&window,QPoint(0,visibleResult->height())).y()<=window.height());
        if(captureImages)QVERIFY(window.grab().save(QString("capture/recording-%1-1248.png").arg(id)));
    }
    QVERIFY(workspace->OpenScenario("multi-source-income"));
    auto multiCalculate=workspace->findChild<QPushButton*>("primaryButton");
    multiCalculate->click();QTRY_VERIFY_WITH_TIMEOUT(multiCalculate->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    QTRY_COMPARE(result->property("revealProgress").toInt(),100);
    QVERIFY(result->toPlainText().contains(QStringLiteral("劳务报酬")));
    QCOMPARE(result->verticalScrollBar()->maximum(),0);
    auto multiReport=workspace->findChild<QPushButton*>("smartTaxOpenReport"); QVERIFY(multiReport);
    QVERIFY(!multiReport->isVisible() && multiReport->isEnabled());
    const QString savedMulti=QDir::current().filePath("multi-source-full-contract.html");QString multiError;
    QVERIFY(workspace->SaveResult(savedMulti,&multiError));
    QFile multiFile(savedMulti);QVERIFY(multiFile.open(QIODevice::ReadOnly));
    QCOMPARE(multiFile.readAll(),workspace->ResultHtml().toUtf8());
    if(captureImages)QVERIFY(window.grab().save("capture/recording-multi-source-result-1248.png"));
    QVERIFY(workspace->OpenScenario("people-planning"));
    auto peopleTable=workspace->findChild<QTableWidget*>("smartTaxRecords"); QVERIFY(peopleTable);
    auto peopleCount=workspace->findChild<QLabel*>("smartTaxPeopleCount"); QVERIFY(peopleCount);
    QCOMPARE(peopleCount->text(),QStringLiteral("当前人数：1 人"));
    QCOMPARE(peopleTable->columnCount(),11);
    QCOMPARE(peopleTable->horizontalHeader()->logicalIndex(0),10);
    QVERIFY(peopleTable->isColumnHidden(3));
    QCOMPARE(peopleTable->horizontalHeaderItem(4)->text(),QStringLiteral("发月工资"));
    auto peopleCalculate=workspace->findChild<QPushButton*>("primaryButton");
    workspace->findChild<QPushButton*>("smartTaxAddRecord")->click();
    peopleCalculate->click(); QTRY_VERIFY_WITH_TIMEOUT(peopleCalculate->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    QTRY_VERIFY(!peopleTable->item(0,4)->text().isEmpty());
    QVERIFY(workspace->ResultHtml().contains(peopleTable->item(0,4)->text()));
    QVERIFY(!(peopleTable->item(0,4)->flags()&Qt::ItemIsEditable));
    QTRY_COMPARE(result->property("revealProgress").toInt(),100);
    QVERIFY(result->toPlainText().contains(QStringLiteral("发月工资")));
    QCOMPARE(result->verticalScrollBar()->maximum(),0);
    QCOMPARE(peopleTable->verticalScrollBar()->maximum(),0);
    if(captureImages)QVERIFY(window.grab().save("capture/recording-people-result-1248.png"));
    workspace->findChild<QLineEdit*>("smartTaxInput_social")->setText("1200.00");
    QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(peopleTable->item(0,4)->text().isEmpty());
    QCOMPARE(peopleTable->rowCount(),2); // Blank visual rows must not enter the calculation request.
    const int placeholderY=peopleTable->visualRect(peopleTable->model()->index(1,10)).bottom()+10;
    QTest::mouseDClick(peopleTable->viewport(),Qt::LeftButton,Qt::NoModifier,
        QPoint(peopleTable->horizontalHeader()->sectionViewportPosition(0)+10,placeholderY));
    QCOMPARE(peopleTable->rowCount(),3);
    QCOMPARE(peopleCount->text(),QStringLiteral("当前人数：3 人"));
    workspace->findChild<QPushButton*>("smartTaxRemoveRecord")->click();
    QCOMPARE(peopleTable->rowCount(),1);
    QCOMPARE(peopleCount->text(),QStringLiteral("当前人数：1 人"));
    QVERIFY(workspace->OpenScenario("intermediary"));
    QVERIFY(!workspace->findChild<QDialog*>("smartTaxIntermediaryExtrasDialog"));
    auto extrasButton=workspace->findChild<QPushButton*>("smartTaxExtraFields");
    QVERIFY(extrasButton && extrasButton->isHidden());
    auto socialMode=workspace->findChild<QComboBox*>("smartTaxInput_socialMode");QVERIFY(socialMode);
    for(const QString& id:{"salary","bonus","social","fund"})
        QVERIFY2(!workspace->findChild<QWidget*>("smartTaxInput_"+id)->isHidden(),qPrintable(id));
    for(const QString& id:{"months","extraSocial"})
        QVERIFY2(workspace->findChild<QWidget*>("smartTaxInput_"+id)->isHidden(),qPrintable(id));
    socialMode->setCurrentIndex(socialMode->findData(1));
    for(const QString& id:{"social","fund","months","extraSocial"})
        QVERIFY2(!workspace->findChild<QWidget*>("smartTaxInput_"+id)->isHidden(),qPrintable(id));
    for(const QString& id:{"salary","bonus"})
        QVERIFY2(workspace->findChild<QWidget*>("smartTaxInput_"+id)->isHidden(),qPrintable(id));
    socialMode->setCurrentIndex(socialMode->findData(0));
    QVERIFY(workspace->OpenScenario("property-sale"));
    auto saleExtras=workspace->findChild<QDialog*>("smartTaxPropertySaleExtrasDialog"); QVERIFY(saleExtras);
    saleExtras->show(); QTest::qWait(30);
    for(const QString& id:{"asOfDate","deedTax","assessedRate"})
        QVERIFY2(workspace->findChild<QWidget*>("smartTaxInput_"+id)->isVisible(),qPrintable(id));
    if(captureImages)QVERIFY(saleExtras->grab().save("capture/recording-property-sale-extras-850.png"));
    saleExtras->hide();
    auto saleCalculate=workspace->findChild<QPushButton*>("primaryButton");
    saleCalculate->click();QTRY_VERIFY_WITH_TIMEOUT(saleCalculate->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    QTRY_COMPARE(result->property("revealProgress").toInt(),100);
    QVERIFY(result->toPlainText().contains(QStringLiteral("合计缴税")));
    QVERIFY(result->toPlainText().contains(QStringLiteral("年城镇土地使用税")));
    QVERIFY(result->document()->size().height()<=result->viewport()->height());
    if(captureImages)QVERIFY(window.grab().save("capture/recording-property-sale-result-1248.png"));
    auto calculate=workspace->findChild<QPushButton*>("primaryButton"); QVERIFY(calculate);
    QVERIFY(workspace->OpenScenario("equity-structure"));
    const auto ownerSlots=workspace->findChildren<QPushButton*>("smartTaxEquitySlot");
    QCOMPARE(ownerSlots.size(),10);
    auto ownerShare=workspace->findChild<QLineEdit*>("smartTaxEquityShare"); QVERIFY(ownerShare);
    auto owners=workspace->findChild<QTableWidget*>("smartTaxShareholders"); QVERIFY(owners);
    QCOMPARE(owners->rowCount(),0);
    ownerSlots[0]->click();ownerSlots[1]->click();ownerSlots[2]->click();
    QCOMPARE(owners->rowCount(),3);
    ownerShare->setText("10");
    QCOMPARE(qobject_cast<QLineEdit*>(owners->cellWidget(2,1))->text(),QString("10"));
    workspace->findChild<QPushButton*>("smartTaxRemoveShareholder")->click();
    QCOMPARE(owners->rowCount(),2);
    ownerSlots[0]->click(); ownerShare->setText("60");
    ownerSlots[1]->click(); ownerShare->setText("40");
    QCOMPARE(qobject_cast<QLineEdit*>(owners->cellWidget(0,1))->text(),QString("60"));
    QCOMPARE(qobject_cast<QLineEdit*>(owners->cellWidget(1,1))->text(),QString("40"));
    auto confirmed=workspace->findChild<QCheckBox*>("smartTaxOwnershipConfirmed"); QVERIFY(confirmed);
    QVERIFY(confirmed->isEnabled()); confirmed->setChecked(true);
    calculate->click(); QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QTRY_COMPARE(result->property("revealProgress").toInt(),100);
    QTest::qWait(80);
    QCOMPARE(form->verticalScrollBar()->maximum(),0);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    if(captureImages)QVERIFY(window.grab().save("capture/recording-equity-result-1248.png"));
    QVERIFY(workspace->OpenScenario("monthly-payroll"));
    auto monthly=workspace->findChild<MonthlyPayrollPanel*>();QVERIFY(monthly);
    MonthlyEmployeePayroll::Input monthlyInput;monthlyInput.name=QStringLiteral("匿名员工甲");monthlyInput.amount=1000000;
    monthly->SetInputs({monthlyInput});QVERIFY(monthly->Calculate());
    QVERIFY(!workspace->ResultHtml().isEmpty());
    QCOMPARE(monthly->findChild<QTableWidget*>("monthlyEmployeeTable")->item(0,11)->text(),QString("150.00"));
    if(captureImages)QVERIFY(window.grab().save("capture/recording-monthly-result-1248.png"));
    QVERIFY(workspace->OpenScenario("income-forms"));
    auto formCards=workspace->findChild<QWidget*>("smartTaxModeCards"); QVERIFY(formCards && formCards->isVisible());
    QList<QTextBrowser*> formResults;
    for(int index=0;index<4;++index) {
        auto browser=formCards->findChild<QTextBrowser*>("smartTaxModeResult"+QString::number(index));
        QVERIFY(browser);formResults<<browser;
    }
    calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    for(QTextBrowser* browser:formResults) QVERIFY(!browser->toPlainText().trimmed().isEmpty());
    QTRY_COMPARE(formResults.first()->property("revealProgress").toInt(),100);
    QCOMPARE(form->verticalScrollBar()->maximum(),0);
    if(captureImages)QVERIFY(window.grab().save("capture/recording-income-forms-result-1248.png"));
    QVERIFY(workspace->OpenScenario("intermediary"));
    auto modeCards=workspace->findChild<QWidget*>("smartTaxModeCards"); QVERIFY(modeCards && modeCards->isVisible());
    QList<QTextBrowser*> modeResults;
    for(int index=0;index<6;++index) {
        auto browser=modeCards->findChild<QTextBrowser*>("smartTaxModeResult"+QString::number(index));
        QVERIFY(browser); modeResults<<browser;
    }
    workspace->findChild<QLineEdit*>("smartTaxInput_gross")->setText(QStringLiteral("100000.00"));
    calculate->click(); QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    for(QTextBrowser* browser:modeResults) QVERIFY(!browser->toPlainText().trimmed().isEmpty());
    QTRY_COMPARE(modeResults.first()->property("revealProgress").toInt(),100);
    if(captureImages)QVERIFY(window.grab().save("capture/recording-intermediary-result-1248.png"));
    workspace->findChild<QPushButton*>("smartTaxOpenReport")->click();
    auto intermediaryReport=workspace->findChild<QDialog*>("intermediaryReportDialog");
    QVERIFY(intermediaryReport && intermediaryReport->isVisible());
    auto intermediaryBody=intermediaryReport->findChild<QTextBrowser*>("intermediaryReportBody");
    QVERIFY(intermediaryBody);
    QTextDocument expectedIntermediary;expectedIntermediary.setHtml(workspace->ResultHtml());
    QCOMPARE(intermediaryBody->toPlainText(),expectedIntermediary.toPlainText());
    intermediaryReport->close();
    QVERIFY(workspace->OpenScenario("annual-planning"));
    auto gross=workspace->findChild<QLineEdit*>("smartTaxInput_gross"); QVERIFY(gross);
    gross->setText("300000.00");
    ConfirmAnnualSocial(workspace,1);
    workspace->findChild<QLineEdit*>("smartTaxInput_fund")->setText("500.00");
    calculate->click(); QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(!workspace->ResultHtml().isEmpty());
    QVERIFY(result->property("revealProgress").toInt()<100);
    QTest::qWait(240);
    QVERIFY(result->property("revealProgress").toInt()>0);
    QVERIFY(result->property("revealProgress").toInt()<100);
    if(captureImages)QVERIFY(window.grab().save("capture/recording-result-reveal-1248.png"));
    QTRY_COMPARE(result->property("revealProgress").toInt(),100);
    QVERIFY(result->toPlainText().contains(QStringLiteral("月工资")));
    QCOMPARE(result->verticalScrollBar()->maximum(),0);
    if(captureImages)QVERIFY(window.grab().save("capture/recording-result-complete-1248.png"));
    gross->setText("310000.00");
    QVERIFY(workspace->ResultHtml().isEmpty());
    QCOMPARE(result->property("revealProgress").toInt(),100);
}

void SmartTaxTest::sourceInfoDialog()
{
    const QString cost = SourceInfoDialog::Html("qgthcbdlg");
    QVERIFY(cost.contains(QStringLiteral("原版历史说明")));
    QVERIFY(cost.contains(QStringLiteral("<h3>原材料成本 ")));
    QVERIFY(cost.contains(QStringLiteral("从事生产加工或贸易的个体户")));
    const QString dividend = SourceInfoDialog::Html("qgqfhzrjsdlg");
    QVERIFY(dividend.contains(QStringLiteral("<h3>个人股东取得有限公司分红 ")));
    SourceInfoDialog dialog("qgthcbdlg"); dialog.show(); QTest::qWait(80);
    auto search = dialog.findChild<QLineEdit*>("sourceInfoSearch"); QVERIFY(search);
    auto body = dialog.findChild<QTextBrowser*>("sourceInfoText"); QVERIFY(body);
    QDir().mkpath("capture"); QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || dialog.grab().save("capture/source-info-cost-760.png"));
    search->setText(QStringLiteral("原材料")); QTest::keyClick(search, Qt::Key_Return);
    QVERIFY(body->textCursor().hasSelection());
    QTest::keyClick(&dialog, Qt::Key_Escape); QVERIFY(!dialog.isVisible());
    SmartTaxWorkspace workspace; workspace.show();
    for (const QString& page:QStringList{"salary","labor","labor-settlement","individual-company",
                                         "business-income","capital-reduction","equity-structure"}) {
        QVERIFY(workspace.OpenScenario(page));
        QCoreApplication::processEvents();
        QVERIFY2(!workspace.findChild<QWidget*>("smartTaxSourceInfoRow"),qPrintable(page));
        for (auto button:workspace.findChildren<QPushButton*>())
            QVERIFY2(!button->objectName().startsWith("sourceInfo_"),qPrintable(page+"/"+button->text()));
    }
    QVERIFY(workspace.OpenScenario("individual-fixed"));
    auto costs=workspace.findChild<QPushButton*>("individualCostHelp");
    QVERIFY(costs && costs->isVisible() && costs->isEnabled());
    bool advanced=false;
    QTimer::singleShot(0,&workspace,[&advanced] {
        auto popup=qobject_cast<SourceInfoDialog*>(QApplication::activeModalWidget());
        if (popup) {
            auto view=popup->findChild<QLabel*>("sourceInfoAnimation");
            if (view && view->movie()) {
                QSignalSpy frames(view->movie(),SIGNAL(frameChanged(int)));
                advanced=frames.wait(3500);
            }
            popup->reject();
        } else if (auto modal=QApplication::activeModalWidget()) {
            modal->close();
        }
    });
    costs->click();
    QVERIFY(advanced);
}

void SmartTaxTest::materialLinksAndLibraryNavigation()
{
    if (qgetenv("SYY_LIBRARY_PATH").isEmpty()) QSKIP("Set SYY_LIBRARY_PATH to exercise the migrated original materials.");
    const bool captureImages=!qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE");
    LibraryCatalog catalog; QVERIFY(catalog.Load());
    int articles=0,contracts=0;
    for(const LibraryEntry& entry:catalog.Entries()) {
        if(entry.collection=="articles")++articles;
        else if(entry.collection=="contracts")++contracts;
    }
    QCOMPARE(articles,149);QCOMPARE(contracts,1506);
    MainWindow window; window.resize(1360, 860); window.show(); QTest::qWait(100);
    SmartTaxWorkspace* smart = window.findChild<SmartTaxWorkspace*>(); QVERIFY(smart);
    QListWidget* menu = window.findChild<QListWidget*>("moduleList"); QVERIFY(menu);
    QCOMPARE(menu->count(), 5); menu->setCurrentRow(ModuleRow(menu,"smart-tax"));
    QVERIFY(smart->OpenScenario("loan-personal")); QTest::qWait(100);
    auto loan=static_cast<LoanInterestPanel*>(smart->findChild<QWidget*>("loanInterestPanel"));QVERIFY(loan && loan->isVisible());
    auto principal=loan->findChild<QLineEdit*>("loanInput_principal");QVERIFY(principal);principal->setText("12345");
    bool contractOpened=false;
    QTimer::singleShot(100,smart,[&](){
        auto dialog=smart->findChild<QDialog*>("contractTemplateDialog");
        contractOpened=dialog && dialog->isVisible();
        if(dialog)dialog->reject();else if(auto modal=qobject_cast<QDialog*>(QApplication::activeModalWidget()))modal->reject();
    });
    loan->findChild<QPushButton*>("loanFooter_0")->click();QVERIFY(contractOpened);QCOMPARE(principal->text(),QString("12345"));
    if(captureImages) {QDir().mkpath("capture");QVERIFY(window.grab().save("capture/materials-loan-1360.png"));}
    QVERIFY(smart->OpenScenario("capital-reduction"));QTest::qWait(100);
    auto reductionPanel=smart->findChild<CapitalReductionPanel*>("capitalReductionPanel");QVERIFY(reductionPanel);
    const auto reductionLinks=reductionPanel->findChildren<QPushButton*>("reductionFooter");QCOMPARE(reductionLinks.size(),4);
    for(int i=0;i<3;++i)QVERIFY(reductionLinks[i]->isEnabled());
    QVERIFY(reductionLinks[3]->isVisible() && reductionLinks[3]->isEnabled());
    reductionLinks[3]->click();
    auto flow=smart->findChild<QDialog*>("originalHelp_jzlc"); QVERIFY(flow && flow->isVisible());
    QVERIFY(!flow->findChild<QPushButton*>("originalHelpReplay")); flow->close();
    MaterialOpenRecorder recorder;
    auto edited = reductionPanel->findChild<QLineEdit*>("reductionRetainedProfit");
    QVERIFY(edited && edited->isVisible()); edited->setText("12345");
    menu->setCurrentRow(ModuleRow(menu,"contract-library"));
    LibraryWorkspace* downloads=nullptr;
    for (auto part : window.findChildren<LibraryWorkspace*>()) if(part->isVisible()) downloads=part;
    QVERIFY(downloads); QCOMPARE(downloads->VisibleEntryCount(),1358);
    QTest::qWait(100); if(captureImages)QVERIFY(window.grab().save("capture/library-main-1360.png"));
    window.resize(1120, 720); QTest::qWait(100); if(captureImages)QVERIFY(window.grab().save("capture/library-main-1120.png"));
    menu->setCurrentRow(ModuleRow(menu,"smart-tax")); QCOMPARE(edited->text(), QString("12345"));
    QVERIFY(smart->OpenScenario("loan-personal"));QCOMPARE(principal->text(),QString("12345"));
    if(captureImages)QVERIFY(window.grab().save("capture/materials-loan-1120.png"));
    QVERIFY(smart->OpenScenario("capital-reduction")); QTest::qWait(100);
    if(captureImages)QVERIFY(window.grab().save("capture/materials-reduction-1120.png"));
    menu->setCurrentRow(ModuleRow(menu,"tax-library"));QTest::qWait(100);
    LibraryWorkspace* articlesPage=0;
    for(LibraryWorkspace* page:window.findChildren<LibraryWorkspace*>())
        if(page->findChild<QLabel*>("pageTitle")->text()==QStringLiteral("财税文库"))articlesPage=page;
    QVERIFY(articlesPage);
    auto articleList=articlesPage->findChild<QTreeWidget*>("libraryFiles");QVERIFY(articleList);
    QCOMPARE(articleList->topLevelItemCount(),149);
    auto articleCount=articlesPage->findChild<QLabel*>("libraryCount");QVERIFY(articleCount);
    QVERIFY(articleCount->text().contains("149"));
}

void SmartTaxTest::sourceOracle()
{
    QFile file(QFINDTESTDATA("smart-tax/oracle.json")); QVERIFY(file.open(QIODevice::ReadOnly));
    QJsonArray cases=QJsonDocument::fromJson(file.readAll()).object()["cases"].toArray();
    QVERIFY(cases.size()>3000);
    int count=0;
    for(const QJsonValue& value : cases) {
        QJsonObject c=value.toObject(); QJsonArray a=c["input"].toArray(), expected=c["output"].toArray(), actual;
        QString kind=c["kind"].toString(); double x=a[0].toDouble();
        if(kind=="salary") actual={GetGZGS(x)};
        else if(kind=="bonus") actual={GetNZJGS(x)};
        else if(kind=="business") actual={GetCZGTH_GS(x)};
        else if(kind=="labor") {
            double taxable,expense,vat,surcharge,tax;
            int rate=GetLWBC_yjse(x,a[1].toInt(),taxable,expense,vat,surcharge,tax,a[2].toDouble());
            actual={taxable,expense,vat,surcharge,tax,rate};
        } else if(kind=="comparison") {
            double salaryTax,bonusTax,mergedTax,tax;
            bool merged=GetGZOptgs(x,a[1].toDouble(),salaryTax,bonusTax,mergedTax,tax);
            actual={salaryTax,bonusTax,mergedTax,tax,merged};
        } else if(kind=="allocation") {
            double salary,bonus,tax,salaryTax;
            bool merged=GetMingsGZNZJ(x,a[1].toDouble(),a[2].toInt(),salary,bonus,tax,salaryTax);
            actual={salary,bonus,tax,salaryTax,merged};
        } else QFAIL("Unrecognized oracle case");
        QCOMPARE(actual.size(),expected.size());
        for(int i=0;i<actual.size();++i) {
            if(expected[i].isBool()) QCOMPARE(actual[i].toBool(),expected[i].toBool());
            else QVERIFY2(std::abs(actual[i].toDouble()-expected[i].toDouble())<0.000001,qPrintable(kind+" case "+QString::number(count)));
        }
        ++count;
    }
    qInfo("Compared %d independently generated original-function cases",count);
}

void SmartTaxTest::retirementDateRegression()
{
    SmartTaxRequest request=Example("retirement-age");
    const QDate today=QDate::currentDate();
    QCOMPARE(request.values["asOfDate"],double(today.year()*10000+today.month()*100+today.day()));
    const auto result=SmartTaxEngine::Calculate(request);
    QVERIFY2(result.ok,qPrintable(result.errorField));
    for (int date:{20240228,20240229,20240301,20260922}) {
        request.values["asOfDate"]=date;
        QVERIFY(SmartTaxEngine::Calculate(request).ok);
    }
    for (int date:{0,-1,20230229,20261301}) {
        request.values["asOfDate"]=date;
        const auto invalid=SmartTaxEngine::Calculate(request);
        QVERIFY(!invalid.ok); QCOMPARE(invalid.errorField,QString("asOfDate"));
    }
    MainWindow window; window.show();
    auto menu=window.findChild<QListWidget*>("moduleList"); menu->setCurrentRow(ModuleRow(menu,"smart-tax"));
    auto workspace=window.findChild<SmartTaxWorkspace*>();
    QVERIFY(workspace->OpenScenario("retirement-age"));
    auto date=workspace->findChild<QDateEdit*>("smartTaxInput_asOfDate"); QVERIFY(date);
    date->setDate(QDate(2024,2,29));
    QCOMPARE(date->text(),QString("2024-02-29"));
    auto calculate=workspace->findChild<QPushButton*>("retirementCalculateAge"); QVERIFY(calculate);
    calculate->click(); QTRY_VERIFY(calculate->isEnabled());
    QVERIFY(!workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->ResultHtml().contains("2024-02-29"));
    QDir().mkpath("capture");
    QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save("capture/retirement-date-fixed.png"));
}

void SmartTaxTest::scenarioContracts()
{
    QSet<QString> ids;
    QMap<QString,bool> structuredResults, historicalReports;
    for(const SmartTaxScenario& s : SmartTaxEngine::Scenarios()) {
        QVERIFY(!ids.contains(s.id)); ids.insert(s.id); QVERIFY(!s.source.isEmpty()); QVERIFY(!s.basis.isEmpty());
        SmartTaxRequest request=Example(s.id); SmartTaxResult yuan=SmartTaxEngine::Calculate(request);
        QVERIFY2(yuan.ok,qPrintable(s.id+": "+yuan.error)); QVERIFY(!yuan.rows.isEmpty() || !yuan.detailHtml.isEmpty());
        structuredResults.insert(s.id,!yuan.rows.isEmpty());
        historicalReports.insert(s.id,!yuan.reportHtml.isEmpty());
        request.unit=SmartTaxRequest::TenThousandYuan;
        for(const SmartTaxField& f : s.fields) if(f.kind==SmartTaxField::Money) request.values[f.id]/=10000;
        for(auto& record:request.records)for(const auto& f:s.recordColumns)if(f.kind==SmartTaxField::Money)record[f.id]/=10000;
        SmartTaxResult wan=SmartTaxEngine::Calculate(request); QVERIFY2(wan.ok,qPrintable(s.id+": "+wan.error));
        QCOMPARE(wan.rows.size(),yuan.rows.size());
        for(int i=0;i<yuan.rows.size();++i) QVERIFY(std::abs(wan.rows[i].value-yuan.rows[i].value)<0.000001);
        // Unknown/missing values cannot silently become a zero calculation.
        request.values.remove(s.fields.first().id); QVERIFY(!SmartTaxEngine::Calculate(request).ok);
        for(const SmartTaxField& f : s.fields) {
            request=Example(s.id); request.values[f.id]=std::numeric_limits<double>::quiet_NaN(); QVERIFY(!SmartTaxEngine::Calculate(request).ok);
            request.values[f.id]=std::numeric_limits<double>::infinity(); QVERIFY(!SmartTaxEngine::Calculate(request).ok);
            if(f.kind==SmartTaxField::Choice) { request.values[f.id]=999; QVERIFY(!SmartTaxEngine::Calculate(request).ok); }
        }
    }
    qInfo("Exercised %d scenario contracts, amount units and invalid inputs",ids.size());
    QJsonArray registry;
    for(const auto& s:SmartTaxEngine::Scenarios()) {
        QJsonArray fields, columns;
        for(const auto& field:s.fields) fields.append(FieldContract(field));
        for(const auto& field:s.recordColumns) columns.append(FieldContract(field));
        registry.append(QJsonObject{{"id",s.id},{"category",s.category},{"title",s.title},
            {"description",s.description},{"basis",s.basis},{"source",s.source},
            {"fields",fields},{"recordColumns",columns},
            {"hasStructuredRows",structuredResults.value(s.id)},
            {"hasHistoricalReport",historicalReports.value(s.id)}});
    }
    QFile manifest("scenario-registry.json");QVERIFY(manifest.open(QIODevice::WriteOnly));manifest.write(QJsonDocument(registry).toJson());
    QJsonArray samples;
    for (const QString& id : {QStringLiteral("invoice-uplift"),QStringLiteral("annual-planning")}) {
        const SmartTaxRequest request=Example(id);
        const SmartTaxResult result=SmartTaxEngine::Calculate(request);
        QVERIFY2(result.ok,qPrintable(id+": "+result.error));
        QJsonObject values;
        for(auto it=request.values.constBegin();it!=request.values.constEnd();++it) values.insert(it.key(),it.value());
        QJsonArray rows;
        for(const SmartTaxRow& row:result.rows)
            rows.append(QJsonObject{{"id",row.id},{"label",row.label},{"value",row.value},
                {"percent",row.percent},{"explanation",row.explanation}});
        const QString detailHash=QString::fromLatin1(QCryptographicHash::hash(
            result.detailHtml.toUtf8(),QCryptographicHash::Sha256).toHex());
        const QString reportHash=QString::fromLatin1(QCryptographicHash::hash(
            result.reportHtml.toUtf8(),QCryptographicHash::Sha256).toHex());
        samples.append(QJsonObject{{"scenarioId",id},{"unit",int(request.unit)},{"values",values},
            {"result",QJsonObject{{"ok",result.ok},{"error",result.error},
                {"errorField",result.errorField},{"title",result.title},
                {"conclusion",result.conclusion},{"basis",result.basis},
                {"source",result.source},{"rows",rows},
                {"detailSha256",detailHash},{"reportSha256",reportHash}}}});
    }
    QFile sampleFile("sample-contracts.json");QVERIFY(sampleFile.open(QIODevice::WriteOnly));
    sampleFile.write(QJsonDocument(samples).toJson());
}

void SmartTaxTest::dialogOracle()
{
    QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json")); QVERIFY(file.open(QIODevice::ReadOnly));
    QJsonArray cases=QJsonDocument::fromJson(file.readAll()).array(); QVERIFY(cases.size()>2000);
    for(int i=0;i<cases.size();++i) {
        const QJsonObject c=cases[i].toObject(), input=c["input"].toObject(), expected=c["output"].toObject();
        SmartTaxRequest request=Example(c["scenario"].toString());
        for(auto it=input.begin();it!=input.end();++it) request.values[it.key()]=it.value().toDouble();
        SmartTaxResult r=SmartTaxEngine::Calculate(request); QVERIFY2(r.ok,qPrintable(request.scenarioId+": "+r.error));
        for(auto it=expected.begin();it!=expected.end();++it)
            QVERIFY2(std::abs(Value(r,it.key())-it.value().toDouble())<0.000001,
                qPrintable(request.scenarioId+" case "+QString::number(i)+" field "+it.key()+" actual "+QString::number(Value(r,it.key()),'g',17)+" expected "+QString::number(it.value().toDouble(),'g',17)));
    }
    qInfo("Compared %d original dialog cases",cases.size());
}

void SmartTaxTest::restoredDialogOracle()
{
    QFile file(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json")); QVERIFY(file.open(QIODevice::ReadOnly));
    const QJsonArray cases=QJsonDocument::fromJson(file.readAll()).array(); QVERIFY(cases.size()>=495);
    for(int i=0;i<cases.size();++i) {
        const QJsonObject c=cases[i].toObject(), input=c["input"].toObject();
        SmartTaxRequest request=Example(c["scenario"].toString());
        for(auto it=input.begin();it!=input.end();++it) request.values[it.key()]=it.value().toDouble();
        const SmartTaxResult r=SmartTaxEngine::Calculate(request);
        QVERIFY2(r.ok,qPrintable(request.scenarioId+": "+r.error));
        const QString narrative=r.detailHtml.mid(r.detailHtml.indexOf(QStringLiteral("<h3>原版计算过程与说明</h3>")));
        const int start=narrative.indexOf("'>")+2;
        const QString originalText=narrative.mid(start,narrative.size()-start-6);
        const QString digest=QString::fromLatin1(QCryptographicHash::hash(originalText.toUtf8(),QCryptographicHash::Sha256).toHex());
        if(digest!=c["sha256"].toString()) { QFile debug("restored-mismatch.html"); debug.open(QIODevice::WriteOnly); debug.write(originalText.toUtf8()); }
        QVERIFY2(digest==c["sha256"].toString(),qPrintable(request.scenarioId+" complete output case "+QString::number(i)));
    }
    qInfo("Compared %d complete original dialog outputs",cases.size());
}

void SmartTaxTest::restoredWorkerOracle()
{
    QFile file(QFINDTESTDATA("smart-tax-restoration/worker-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
    const QJsonArray cases=QJsonDocument::fromJson(file.readAll()).array();QVERIFY(cases.size()>400);
    for(int i=0;i<cases.size();++i){const auto c=cases[i].toObject();const auto input=c["input"].toObject();SmartTaxRequest request=Example(c["scenario"].toString());
        for(auto it=input.begin();it!=input.end();++it)request.values[it.key()]=it.value().toDouble();
        const auto r=SmartTaxEngine::Calculate(request);
        if(!c["error"].toString().isEmpty()){QVERIFY(!r.ok);QCOMPARE(r.error,c["error"].toString());continue;}
        QVERIFY2(r.ok,qPrintable(request.scenarioId+": "+r.error));
        const int start=r.detailHtml.indexOf("'>")+2;const QString output=r.detailHtml.mid(start,r.detailHtml.size()-start-6);
        const QString digest=QString::fromLatin1(QCryptographicHash::hash(output.toUtf8(),QCryptographicHash::Sha256).toHex());
        QVERIFY2(digest==c["sha256"].toString(),qPrintable(request.scenarioId+" complete optimizer output "+QString::number(i)));
    }
    qInfo("Compared %d original optimizer/dialog outputs",cases.size());
}

void SmartTaxTest::restoredTableOracle()
{
    QFile file(QFINDTESTDATA("smart-tax-restoration/table-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
    const auto cases=QJsonDocument::fromJson(file.readAll()).array();QVERIFY(cases.size()>800);
    for(int i=0;i<cases.size();++i){const auto c=cases[i].toObject(),input=c["input"].toObject();const QString id=c["scenario"].toString();
        QMap<QString,double> v;for(auto it=input.begin();it!=input.end();++it)v[it.key()]=it.value().toDouble();
        QString error;QList<QStringList> table;
        if(id=="business-entity"){
            QStringList output;HistoricalSmartTaxFlows::BusinessEntity(v,output,error);
            QCOMPARE(error,c["error"].toString());if(!error.isEmpty())continue;
            const QString hash=QString::fromLatin1(QCryptographicHash::hash(output.join("\n").toUtf8(),QCryptographicHash::Sha256).toHex());
            QVERIFY2(hash==c["sha256"].toString(),qPrintable(id+" original industry output "+QString::number(i)));continue;
        }
        if(id=="procurement"){int best=0;HistoricalSmartTaxFlows::Procurement(v,table,best);}
        else {QList<QMap<QString,double>> records;for(auto record:c["records"].toArray()){QMap<QString,double> r;const auto obj=record.toObject();for(auto it=obj.begin();it!=obj.end();++it)r[it.key()]=it.value().toDouble();records<<r;}HistoricalSmartTaxFlows::CapitalReduction(v,records,table,error);}
        QCOMPARE(error,c["error"].toString());if(!error.isEmpty())continue;
        const auto expected=c["table"].toArray();QCOMPARE(table.size(),expected.size());
        for(int row=0;row<table.size();++row)for(int col=0;col<table[row].size();++col)
            QVERIFY2(table[row][col]==expected[row].toArray()[col].toString(),qPrintable(id+" original table case "+QString::number(i)+" cell "+QString::number(row)+","+QString::number(col)+" actual="+table[row][col]+" expected="+expected[row].toArray()[col].toString()));
    }
    qInfo("Compared %d original industry/table outputs",cases.size());
}

void SmartTaxTest::capitalReductionResultSnapshot()
{
    QFile file(QFINDTESTDATA("smart-tax-restoration/table-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
    const auto cases=QJsonDocument::fromJson(file.readAll()).array();int compared=0;
    for(const auto& value:cases) {
        const auto c=value.toObject();if(c["scenario"].toString()!="capital-reduction")continue;
        SmartTaxRequest request=Example("capital-reduction");
        const auto input=c["input"].toObject();for(auto it=input.begin();it!=input.end();++it)request.values[it.key()]=it.value().toDouble();
        request.records.clear();request.recordNames.clear();
        for(const auto& row:c["records"].toArray()) {
            QMap<QString,double> record;const auto object=row.toObject();
            for(auto it=object.begin();it!=object.end();++it)record[it.key()]=it.value().toDouble();
            request.records<<record;request.recordNames<<QStringLiteral("快照股东%1").arg(request.recordNames.size()+1);
        }
        const SmartTaxResult result=SmartTaxEngine::Calculate(request);
        if(!c["error"].toString().isEmpty()) {QVERIFY(!result.ok);QVERIFY(result.capitalReductionTable.isEmpty());continue;}
        QVERIFY2(result.ok,qPrintable(result.error));
        const auto expected=c["table"].toArray();QCOMPARE(result.capitalReductionTable.size(),expected.size());
        for(int row=0;row<expected.size();++row) {
            const auto expectedRow=expected[row].toArray();QCOMPARE(result.capitalReductionTable[row].size(),expectedRow.size());
            for(int col=0;col<expectedRow.size();++col) {
                const QString cell=row<request.records.size()&&col==2?request.recordNames[row]:expectedRow[col].toString();
                QCOMPARE(result.capitalReductionTable[row][col],cell);
            }
        }
        SmartTaxResult copied=result;QCOMPARE(copied.capitalReductionTable,result.capitalReductionTable);++compared;
    }
    QVERIFY(compared>0);
    QVERIFY(SmartTaxEngine::Calculate(Example("salary")).capitalReductionTable.isEmpty());
    SmartTaxRequest invalid=Example("capital-reduction");invalid.records.clear();invalid.recordNames.clear();
    const SmartTaxResult failed=SmartTaxEngine::Calculate(invalid);QVERIFY(!failed.ok);QVERIFY(failed.capitalReductionTable.isEmpty());
    qInfo("Verified %d successful original capital-reduction result snapshots",compared);
}

void SmartTaxTest::restoredPayrollOracle()
{
    QFile file(QFINDTESTDATA("smart-tax-restoration/payroll-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
    const auto cases=QJsonDocument::fromJson(file.readAll()).array();QVERIFY(cases.size()>=88);
    for(int index=0;index<cases.size();++index){const auto c=cases[index].toObject(),input=c["input"].toObject();QMap<QString,double> v;
        for(auto it=input.begin();it!=input.end();++it)v[it.key()]=it.value().toDouble();
        if(c["scenario"]=="batch-planning"){
            double salary=0,bonus=0,tax=0,burden=0,net=0;const bool ok=HistoricalSmartTaxPayroll::Batch(v["gross"],v["social"],v["fund"],v["special"],salary,bonus,tax,burden,net);QCOMPARE(ok,c["ok"].toBool());
            const double values[]={salary,bonus,tax,burden,net};const auto expected=c["values"].toArray();for(int i=0;i<5;++i)QVERIFY(std::abs(values[i]-expected[i].toDouble())<0.000001);continue;
        }
        QList<QMap<QString,double>> records;for(const auto value:c["records"].toArray()){QMap<QString,double> record;const auto object=value.toObject();for(auto it=object.begin();it!=object.end();++it)record[it.key()]=it.value().toDouble();records<<record;}
        QList<QStringList> table;QStringList text;QMap<QString,double> adjusted;QString error;
        if(c["scenario"]=="annual-planning")HistoricalSmartTaxPayroll::Annual(v,records,table,text,adjusted,error);
        else HistoricalSmartTaxPayroll::People(v,records,table,text,adjusted,error);
        QCOMPARE(error,c["error"].toString());if(!error.isEmpty())continue;
        const QString digest=QString::fromLatin1(QCryptographicHash::hash(text.join("\n").toUtf8(),QCryptographicHash::Sha256).toHex());
        QVERIFY2(digest==c["sha256"].toString(),qPrintable(c["scenario"].toString()+" narrative "+QString::number(index)));
        const auto expected=c["table"].toArray();QCOMPARE(table.size(),expected.size());
        for(int row=0;row<table.size();++row){const auto cells=expected[row].toArray();QCOMPARE(table[row].size(),cells.size());for(int col=0;col<cells.size();++col)QVERIFY2(table[row][col]==cells[col].toString(),qPrintable(c["scenario"].toString()+QString(" case %1 row %2 col %3").arg(index).arg(row).arg(col)));}
    }
    qInfo("Compared %d complete original payroll/table cases",cases.size());
}

void SmartTaxTest::tabularImportExport()
{
    SmartTaxScenario scenario;for(const auto& s:SmartTaxEngine::Scenarios())if(s.id=="batch-planning")scenario=s;
    QTemporaryDir directory;QVERIFY(directory.isValid());const QString path=directory.filePath("input.csv");
    auto write=[&](QByteArray bytes){QFile file(path);if(!file.open(QIODevice::WriteOnly))return false;return file.write(bytes)==bytes.size();};
    QList<QMap<QString,double>> records;QStringList names;QString error;
    QVERIFY(write(SmartTaxTabularIo::Template(scenario)));QVERIFY2(SmartTaxTabularIo::Read(path,scenario,records,names,error),qPrintable(error));QCOMPARE(records.size(),1);QCOMPARE(records[0]["gross"],300000.0);
    QVERIFY(write(QStringLiteral("姓名,每月专项附加扣除总额(选填),税前年总收入(必填),每月公积金个人承担金额(选填),每月社保个人承担金额(选填)\r\n\"示例,甲\",2000,300000,500,1000\r\n示例乙,,102000,,\r\n").toUtf8()));
    QVERIFY2(SmartTaxTabularIo::Read(path,scenario,records,names,error),qPrintable(error));QCOMPARE(records.size(),2);QCOMPARE(names[0],QStringLiteral("示例,甲"));QCOMPARE(records[1]["social"],0.0);
    const auto previous=records;QVERIFY(write("gross,social,fund,special\n300000,invalid,500,2000\n"));QVERIFY(!SmartTaxTabularIo::Read(path,scenario,records,names,error));QCOMPARE(records,previous);
    QVERIFY(write("gross,social,fund,special\n300000.001,1000,500,2000\n"));QVERIFY(!SmartTaxTabularIo::Read(path,scenario,records,names,error));
    QVERIFY(write("gross,gross,social,fund,special\n1,1,0,0,0\n"));QVERIFY(!SmartTaxTabularIo::Read(path,scenario,records,names,error));
    QVERIFY(write(QStringLiteral("金额单位：万元\ngross,social,fund,special\n30,1,1,1\n").toUtf8()));QVERIFY(!SmartTaxTabularIo::Read(path,scenario,records,names,error));
    QVERIFY(write("gross,social,fund,special\n\"300000,1000,500,2000\n"));QVERIFY(!SmartTaxTabularIo::Read(path,scenario,records,names,error));
    const auto csv=SmartTaxTabularIo::ResultCsv("<table><tr><th>Name</th><th>Value</th></tr><tr><td>=1+1</td><td>-100.25</td></tr><tr><td>A,B</td><td>100.01</td></tr></table>");
    QVERIFY(csv.startsWith(QByteArray::fromHex("efbbbf")));QVERIFY(csv.contains("\"'=1+1\""));QVERIFY(csv.contains("\"-100.25\""));QVERIFY(csv.contains("\"A,B\""));
    QVERIFY(write(SmartTaxTabularIo::Template(scenario)));MainWindow window;auto menu=window.findChild<QListWidget*>("moduleList");menu->setCurrentRow(ModuleRow(menu,"smart-tax"));auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("batch-planning"));
    QVERIFY(workspace->StartRecordImport(path));QVERIFY(!workspace->StartRecordImport(path));auto button=workspace->findChild<QPushButton*>("smartTaxImport");QTRY_VERIFY(button->isEnabled());auto table=workspace->findChild<QTableWidget*>("smartTaxRecords");QCOMPARE(table->rowCount(),1);QCOMPARE(table->item(0,0)->text().toDouble(),300000.0);
    QVERIFY(workspace->StartRecordImport(path));table->item(0,0)->setText("400000");QTRY_VERIFY(button->isEnabled());QCOMPARE(table->item(0,0)->text(),QString("400000"));
}

void SmartTaxTest::batchPlanningEngineAndWorkbook()
{
    SmartTaxRequest request=Example("batch-planning");
    request.recordNames=QStringList{QStringLiteral("=Synthetic Alpha"),QStringLiteral("Synthetic Alpha")};
    const SmartTaxResult result=SmartTaxEngine::Calculate(request);QVERIFY2(result.ok,qPrintable(result.error));
    QCOMPARE(result.batchRows.size(),2);QCOMPARE(result.recordsInYuan,request.records);
    QFile oracle(QFINDTESTDATA("smart-tax-restoration/payroll-oracle.json"));QVERIFY(oracle.open(QIODevice::ReadOnly));
    const auto cases=QJsonDocument::fromJson(oracle.readAll()).array();int compared=0;
    for(const auto value:cases) {
        const auto item=value.toObject();if(item.value("scenario").toString()!="batch-planning")continue;
        SmartTaxRequest original=Example("batch-planning");QMap<QString,double> input;
        const auto v=item.value("input").toObject();
        for(auto it=v.begin();it!=v.end();++it)input[it.key()]=it.value().toDouble();
        original.records={input};const auto actual=SmartTaxEngine::Calculate(original);
        QCOMPARE(actual.ok,item.value("ok").toBool());if(!actual.ok)continue;
        const auto expected=item.value("values").toArray();const auto row=actual.batchRows.first();
        const double numbers[]={row.monthlySalary,row.annualBonus,row.tax,row.burdenPercent,row.net};
        for(int i=0;i<5;++i)QVERIFY(std::abs(numbers[i]-expected[i].toDouble())<0.000001);
        ++compared;
    }
    QVERIFY(compared>0);
    qInfo()<<"Compared"<<compared<<"batch engine rows with the archived payroll oracle";
    QTemporaryDir directory;QString error;const QString path=directory.filePath("result.xlsx");
    const QByteArray bytes=BatchPlanningWorkbook::Result(result,&error);QVERIFY2(bytes.startsWith("PK"),qPrintable(error));
    QFile file(path);QVERIFY(file.open(QIODevice::WriteOnly));QCOMPARE(file.write(bytes),qint64(bytes.size()));file.close();
    QZipReader zip(path);QVERIFY(zip.exists());const QByteArray sheet=zip.fileData("xl/worksheets/sheet1.xml");
    QXmlStreamReader xml(sheet);QMap<QString,QString> types,texts;QString address,type;
    while(!xml.atEnd()) {
        xml.readNext();if(!xml.isStartElement())continue;
        if(xml.name()=="c"){address=xml.attributes().value("r").toString();type=xml.attributes().value("t").toString();types[address]=type;}
        if(xml.name()=="v" || xml.name()=="t")texts[address]=xml.readElementText();
    }
    QVERIFY(!xml.hasError());QCOMPARE(types["A4"],QString("inlineStr"));QCOMPARE(texts["A4"],request.recordNames.first());
    QCOMPARE(types["B4"],QString());QCOMPARE(texts["B4"].toDouble(),300000.0);
    QVERIFY(std::abs(texts["I4"].toDouble()-result.batchRows.first().burdenPercent/100)<0.00000001);
    QVERIFY(zip.fileData("xl/styles.xml").contains("0.00%"));QVERIFY(!sheet.contains("<f>"));
    const QByteArray inputTemplate=BatchPlanningWorkbook::Template(&error);QVERIFY(inputTemplate.startsWith("PK"));
    if(!qgetenv("SYY_EXCEL_PARSER_PATH").isEmpty()) {
        SmartTaxScenario scenario;for(const auto& s:SmartTaxEngine::Scenarios())if(s.id==request.scenarioId)scenario=s;
        QList<QMap<QString,double>> inputs;QStringList names;
        QVERIFY2(SmartTaxTabularIo::Read(path,scenario,inputs,names,error),qPrintable(error));
        QCOMPARE(inputs,request.records);QCOMPARE(names,request.recordNames);
    }
    request.records.clear();request.recordNames.clear();
    for(int i=0;i<200;++i)request.records<<result.recordsInYuan.first();
    const auto full=SmartTaxEngine::Calculate(request);QVERIFY2(full.ok,qPrintable(full.error));QCOMPARE(full.batchRows.size(),200);
    request.records<<result.recordsInYuan.first();QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.records={result.recordsInYuan.first()};request.records[0]["gross"]=0;QVERIFY(!SmartTaxEngine::Calculate(request).ok);
}

void SmartTaxTest::batchPlanningWorkflow()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto menu=window.findChild<QListWidget*>("moduleList");menu->setCurrentRow(ModuleRow(menu,"smart-tax"));
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("batch-planning"));
    auto table=workspace->findChild<QTableWidget*>("smartTaxRecords");QVERIFY(table);QCOMPARE(table->columnCount(),10);QCOMPARE(table->rowCount(),0);
    QCOMPARE(table->horizontalHeader()->logicalIndex(0),4);QVERIFY(!workspace->findChild<QPushButton*>("smartTaxRecordPrevious"));
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");auto save=workspace->findChild<QPushButton*>("smartTaxExport");
    auto import=workspace->findChild<QPushButton*>("smartTaxImport");QVERIFY(!calculate->isEnabled());QVERIFY(!save->isEnabled());
    QTemporaryDir directory;const QString path=directory.filePath("input.csv");
    const auto write=[&](const QByteArray& bytes){QFile file(path);return file.open(QIODevice::WriteOnly) && file.write(bytes)==bytes.size();};
    SmartTaxScenario scenario;for(const auto& s:SmartTaxEngine::Scenarios())if(s.id=="batch-planning")scenario=s;
    const auto csv=[&](int count){QByteArray bytes=SmartTaxTabularIo::Template(scenario).split('\n').first()+"\n";
        for(int i=0;i<count;++i)bytes+="Synthetic,300000,1000,500,2000\n";return bytes;};
    QVERIFY(write(csv(2)));QVERIFY(workspace->StartRecordImport(path));QTRY_VERIFY(import->isEnabled());QCOMPARE(table->rowCount(),2);
    for(int c=0;c<10;++c){QCOMPARE(table->item(0,c)->background().color(),QColor("#EDF5FE"));QCOMPARE(bool(table->item(0,c)->flags()&Qt::ItemIsEditable),c<5);}
    QVERIFY(table->item(0,5)->text().isEmpty());calculate->click();QTRY_VERIFY(save->isEnabled());
    const QString previous=workspace->ResultHtml();const QString salary=table->item(0,5)->text();QVERIFY(!salary.isEmpty());
    QTRY_COMPARE(table->property("batchRevealProgress").toDouble(),1.0);
    QString error;const QString exported=directory.filePath("result.xlsx");QVERIFY2(workspace->SaveResult(exported,&error),qPrintable(error));
    QVERIFY(write("bad headers\n"));QVERIFY(workspace->StartRecordImport(path));QTRY_VERIFY(import->isEnabled());
    QCOMPARE(workspace->ResultHtml(),previous);QCOMPARE(table->item(0,5)->text(),salary);QVERIFY(save->isEnabled());
    table->item(0,1)->setText("");QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(table->item(0,5)->text().isEmpty());QVERIFY(!save->isEnabled());
    calculate->click();QTRY_VERIFY(save->isEnabled());
    QVERIFY(write(csv(2)));QVERIFY(workspace->StartRecordImport(path));table->item(0,0)->setText("400000");
    QTRY_VERIFY(import->isEnabled());QCOMPARE(table->item(0,0)->text(),QString("400000"));QVERIFY(workspace->ResultHtml().isEmpty());
    // Delete uses the selected row, even when employee names repeat.
    table->setCurrentCell(0,0);workspace->findChild<QPushButton*>("smartTaxRemoveRecord")->click();QCOMPARE(table->rowCount(),1);
    QCOMPARE(table->item(0,0)->text(),QString("300000.00"));
    QVERIFY(write(csv(200)));QVERIFY(workspace->StartRecordImport(path));QTRY_VERIFY(import->isEnabled());QCOMPARE(table->rowCount(),200);
    QVERIFY(!workspace->findChild<QPushButton*>("smartTaxAddRecord")->isEnabled());QVERIFY(!table->isRowHidden(0));QVERIFY(!table->isRowHidden(199));
    bool responsive=false;QTimer::singleShot(0,&window,[&](){responsive=true;});calculate->click();QTRY_VERIFY(save->isEnabled());QVERIFY(responsive);
    QVERIFY(!table->item(199,9)->text().isEmpty());const QString complete=workspace->ResultHtml();
    QVERIFY(write(csv(201)));QVERIFY(workspace->StartRecordImport(path));QTRY_VERIFY(import->isEnabled());QCOMPARE(table->rowCount(),200);QCOMPARE(workspace->ResultHtml(),complete);
    QVERIFY(workspace->OpenScenario("salary"));QVERIFY(calculate->isEnabled());QVERIFY(workspace->OpenScenario("batch-planning"));
    table=workspace->findChild<QTableWidget*>("smartTaxRecords");QCOMPARE(table->rowCount(),200);QVERIFY(table->item(199,5)->text().isEmpty());
    QTimer::singleShot(0,&window,[](){if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))box->button(QMessageBox::Yes)->click();});
    workspace->findChild<QPushButton*>("smartTaxClearResult")->click();QCOMPARE(table->rowCount(),0);QVERIFY(!calculate->isEnabled());
}

void SmartTaxTest::batchPlanningLayoutCapture()
{
    const QString capture=QString::fromLocal8Bit(qgetenv("SYY_BATCH_CAPTURE"));
    if(capture.isEmpty())QSKIP("Set SYY_BATCH_CAPTURE for the batched native visual capture.");
    QDir().mkpath(capture);MainWindow window;window.resize(1248,828);window.show();
    auto menu=window.findChild<QListWidget*>("moduleList");menu->setCurrentRow(ModuleRow(menu,"smart-tax"));
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("batch-planning"));
    const auto shot=[&](const QString& name){QTest::qWait(80);return window.grab().save(capture+"/"+name+".png");};
    QVERIFY(shot("batch-empty-1248"));
    QTemporaryDir directory;const QString path=directory.filePath("input.csv");SmartTaxScenario scenario;
    for(const auto& s:SmartTaxEngine::Scenarios())if(s.id=="batch-planning")scenario=s;
    const auto load=[&](int count){QByteArray bytes=SmartTaxTabularIo::Template(scenario).split('\n').first()+"\n";
        for(int row=0;row<count;++row)bytes+="Synthetic,300000,1000,500,2000\n";
        QFile file(path);if(!file.open(QIODevice::WriteOnly))return false;file.write(bytes);file.close();return workspace->StartRecordImport(path);};
    auto import=workspace->findChild<QPushButton*>("smartTaxImport");auto calculate=workspace->findChild<QPushButton*>("primaryButton");
    auto save=workspace->findChild<QPushButton*>("smartTaxExport");
    QVERIFY(load(2));QTRY_VERIFY(import->isEnabled());QVERIFY(shot("batch-input-1248"));
    calculate->click();QTRY_VERIFY(save->isEnabled());QTest::qWait(60);
    QVERIFY(window.grab().save(capture+"/batch-reveal-early-1248.png"));
    QTest::qWait(330);QVERIFY(shot("batch-result-1248"));
    QVERIFY(load(200));QTRY_VERIFY(import->isEnabled());calculate->click();QTRY_VERIFY(save->isEnabled());QTest::qWait(330);
    QVERIFY(shot("batch-200-1248"));window.resize(1120,720);QVERIFY(shot("batch-200-minimum-window"));
    auto table=workspace->findChild<QTableWidget*>("smartTaxRecords");auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");
    auto page=qobject_cast<QScrollArea*>(workspace->parentWidget()->parentWidget());QVERIFY(page);
    qInfo()<<"BATCH_GEOMETRY"<<"window"<<window.size()<<"tableSize"<<table->size()<<"outer"<<page->verticalScrollBar()->maximum()
        <<"form"<<form->verticalScrollBar()->maximum()<<"table"<<table->verticalScrollBar()->maximum();
    QCOMPARE(page->verticalScrollBar()->maximum(),0);QCOMPARE(form->verticalScrollBar()->maximum(),0);
    QVERIFY(table->verticalScrollBar()->maximum()>0);QVERIFY(page->viewport()->rect().contains(QRect(save->mapTo(page->viewport(),QPoint()),save->size())));
    QCOMPARE(table->horizontalScrollBar()->maximum(),0);
}

void SmartTaxTest::parameterLookupUi()
{
    TaxParameterDialog dialog;dialog.show();
    auto parameter=dialog.findChild<QComboBox*>("parameterId");auto region=dialog.findChild<QComboBox*>("parameterRegion");
    auto date=dialog.findChild<QDateEdit*>("parameterDate");auto result=dialog.findChild<QTextBrowser*>("parameterResult");
    QVERIFY(parameter && region && date && result);
    parameter->setCurrentIndex(parameter->findData("childEducation"));date->setDate(QDate(2023,1,1));
    QVERIFY(result->toPlainText().contains("2000.00"));QVERIFY(result->toPlainText().contains("https://"));
    QVERIFY(!result->toPlainText().contains("%10"));
    dialog.findChild<QPushButton*>("parameterCopy")->click();
    if(qEnvironmentVariableIsSet("SYY_NO_CLIPBOARD"))
        qWarning("Clipboard assertion skipped: Windows clipboard is unavailable in this desktop session.");
    else QCOMPARE(QApplication::clipboard()->text(),result->toPlainText());
    QDir().mkpath("capture");
    for(const QSize size:{QSize(780,640),QSize(640,480)}){dialog.resize(size);QTest::qWait(50);QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || dialog.grab().save(QString("capture/parameters-%1.png").arg(size.width())));}
    region->setEditText(QStringLiteral("北京"));QVERIFY(result->toPlainText().contains(QStringLiteral("未收录")));QVERIFY(!result->toPlainText().contains("2000.00"));
    region->setEditText(QStringLiteral("上海"));parameter->setCurrentIndex(parameter->findData("socialMin"));date->setDate(QDate(2025,7,1));
    QVERIFY(result->toPlainText().contains("7460.00"));date->setDate(QDate(2026,1,1));QVERIFY(result->toPlainText().contains(QStringLiteral("未收录")));
    dialog.close();
    MainWindow window;window.show();auto menu=window.findChild<QListWidget*>("moduleList");menu->setCurrentRow(ModuleRow(menu,"smart-tax"));
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("salary"));
    auto input=workspace->findChild<QLineEdit*>("smartTaxInput_salary");input->setText("12345.67");
    bool opened=false;QTimer::singleShot(50,&window,[&](){
        auto lookup=window.findChild<TaxParameterDialog*>();opened=lookup && lookup->isVisible();if(lookup)lookup->reject();
    });
    workspace->findChild<QPushButton*>("smartTaxParameters")->click();QVERIFY(opened);QCOMPARE(input->text(),QString("12345.67"));
}

void SmartTaxTest::monthlyPayrollWorkflow()
{
    SmartTaxScenario scenario;
    for(const auto& item:SmartTaxEngine::Scenarios())if(item.id=="monthly-payroll")scenario=item;
    QVERIFY(!scenario.id.isEmpty());
    SmartTaxRequest request=Example(scenario.id);
    const auto yuan=SmartTaxEngine::Calculate(request);QVERIFY(yuan.ok);QCOMPARE(Value(yuan,"tax"),300.0);
    request.unit=SmartTaxRequest::TenThousandYuan;
    for(const auto& field:scenario.fields)if(field.kind==SmartTaxField::Money)request.values[field.id]/=10000;
    for(auto& row:request.records)for(const auto& field:scenario.recordColumns)if(field.kind==SmartTaxField::Money)row[field.id]/=10000;
    const auto wan=SmartTaxEngine::Calculate(request);QVERIFY(wan.ok);QCOMPARE(wan.detailHtml,yuan.detailHtml);
    request.records[0]["month"]=1.5;QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    QTemporaryDir directory;QVERIFY(directory.isValid());const QString path=directory.filePath("monthly.csv");
    auto write=[&](const QByteArray& bytes){QFile file(path);return file.open(QIODevice::WriteOnly) && file.write(bytes)==bytes.size();};
    QList<QMap<QString,double>> rows;QStringList names;QString error;
    QVERIFY(write(SmartTaxTabularIo::Template(scenario)));
    QVERIFY2(SmartTaxTabularIo::Read(path,scenario,rows,names,error),qPrintable(error));QCOMPARE(rows.size(),1);
    const QByteArray header="amount,month,direction,exempt,social,special,other,relief\n";
    QVERIFY(write(header+"10000,1,0,0,1000,2000,0,0\n10000,2,0,0,1000,2000,0,0\n"));
    QVERIFY2(SmartTaxTabularIo::Read(path,scenario,rows,names,error),qPrintable(error));QCOMPARE(rows.size(),2);
    const auto previous=rows;
    for(const QByteArray& invalid:{header+"10000,1,0,0,,2000,0,0\n",header+"10000,1.5,0,0,0,0,0,0\n",header+QByteArray("10000,1,0,0,0,0,0,0\n").repeated(13)}){
        QVERIFY(write(invalid));QVERIFY(!SmartTaxTabularIo::Read(path,scenario,rows,names,error));QCOMPARE(rows,previous);
    }
    MainWindow window;auto menu=window.findChild<QListWidget*>("moduleList");menu->setCurrentRow(ModuleRow(menu,"smart-tax"));window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario(scenario.id));
    auto panel=workspace->findChild<MonthlyPayrollPanel*>();QVERIFY(panel && panel->isVisible());
    auto table=panel->findChild<QTableWidget*>("monthlyEmployeeTable");QVERIFY(table);QCOMPARE(table->rowCount(),0);
    MonthlyEmployeePayroll::Input employee;employee.name=QStringLiteral("匿名员工甲");employee.amount=1000000;
    panel->SetInputs({employee,employee});QVERIFY(panel->Calculate());QCOMPARE(table->columnCount(),12);
    QVERIFY(!workspace->ResultHtml().isEmpty());QVERIFY(workspace->SaveResult(directory.filePath("monthly.html"),&error));
    const auto csv=SmartTaxTabularIo::ResultCsv(workspace->ResultHtml());QVERIFY(csv.contains("150.00"));
    QVERIFY(workspace->SaveResult(directory.filePath("monthly.xlsx"),&error));
    const bool captureMonthly=!qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE");
    if(captureMonthly)QDir().mkpath("capture");
    for(const QSize size:{QSize(1360,860),QSize(1248,828)}){window.resize(size);QTest::qWait(100);
        QCOMPARE(table->horizontalScrollBar()->maximum(),0);QCOMPARE(table->verticalScrollBar()->maximum(),0);
        auto page=window.findChild<QScrollArea*>("smartTaxScrollArea");QCOMPARE(page->horizontalScrollBar()->maximum(),0);QCOMPARE(page->verticalScrollBar()->maximum(),0);
        if(captureMonthly)QVERIFY(window.grab().save(QString("capture/monthly-%1.png").arg(size.width())));
    }
    table->item(0,6)->setText("20000.00");QVERIFY(workspace->ResultHtml().isEmpty());
    const QString before=table->item(0,6)->text();QVERIFY(workspace->StartRecordImport(path));
    QTRY_VERIFY(!panel->ImportRunning());QCOMPARE(table->item(0,6)->text(),before);
}

void SmartTaxTest::excelRecordImport()
{
    if(qgetenv("SYY_EXCEL_PARSER_PATH").isEmpty())QSKIP("Set SYY_EXCEL_PARSER_PATH to exercise the installed Excel worker.");
    SmartTaxScenario scenario;for(const auto& s:SmartTaxEngine::Scenarios())if(s.id=="batch-planning")scenario=s;
    for(const char* file:{"smart-tax-restoration/fixtures/payroll-reordered.xlsx","smart-tax-restoration/fixtures/payroll-reordered.xls","smart-tax-restoration/fixtures/payroll-extra-empty.xlsx"}){
        QList<QMap<QString,double>> records;QStringList names;QString error;
        QVERIFY2(SmartTaxTabularIo::Read(QFINDTESTDATA(file),scenario,records,names,error),qPrintable(error));QCOMPARE(records.size(),2);QCOMPARE(records[0]["gross"],300000.0);QCOMPARE(records[0]["social"],1000.0);QCOMPARE(names[1],QString("Synthetic B"));
    }
    QList<QMap<QString,double>> records;QStringList names;QString error;
    QVERIFY(!SmartTaxTabularIo::Read(QFINDTESTDATA("smart-tax-restoration/fixtures/payroll-ambiguous.xlsx"),scenario,records,names,error));
}

void SmartTaxTest::calculationExamples()
{
    SmartTaxRequest request=Example("salary-bonus");
    request.values["salary"]=20000; request.values["social"]=2000; request.values["fund"]=1000;
    request.values["special"]=2000; request.values["bonus"]=36000;
    SmartTaxResult r=SmartTaxEngine::Calculate(request); QVERIFY(r.ok);
    QCOMPARE(Value(r,"salaryTax"),9480.0); QCOMPARE(Value(r,"separate"),10560.0); QCOMPARE(Value(r,"merged"),14280.0);
    request.values["salary"]=1000; request.values["social"]=0; request.values["fund"]=0; request.values["special"]=0;
    r=SmartTaxEngine::Calculate(request); QVERIFY(r.ok); QCOMPARE(Value(r,"merged"),0.0); QCOMPARE(Value(r,"tax"),0.0);
    request=Example("invoice-general"); request.values["gross"]=113000; request.values["cost"]=56500;
    r=SmartTaxEngine::Calculate(request); QVERIFY(r.ok);
    QCOMPARE(Value(r,"outputVat"),13000.0); QCOMPARE(Value(r,"credit"),6500.0);
    QCOMPARE(Value(r,"surcharge"),780.0); QVERIFY(std::abs(Value(r,"stamp")-50.85)<0.000001);
    QVERIFY(std::abs(Value(r,"taxable")-49169.15)<0.000001);
    request=Example("vat-cost"); request.values["gross"]=113000;
    r=SmartTaxEngine::Calculate(request); QCOMPARE(Value(r,"sales"),100000.0); QCOMPARE(Value(r,"credit"),10000.0);
    request=Example("business-income"); request.values["taxable"]=2000000;
    r=SmartTaxEngine::Calculate(request); QCOMPARE(Value(r,"tax"),317250.0);
    request.values["taxable"]=3000000; r=SmartTaxEngine::Calculate(request); QCOMPARE(Value(r,"tax"),667250.0);
}

void SmartTaxTest::boundaryAndValidation()
{
    SmartTaxRequest request=Example("salary"); request.values["salary"]=0;
    QVERIFY(SmartTaxEngine::Calculate(request).ok); QCOMPARE(Value(SmartTaxEngine::Calculate(request),"tax"),0.0);
    request.values["salary"]=-1; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.values["salary"]=1.001; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request=Example("salary"); request.values["months"]=0; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.values["months"]=1.5; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.values["months"]=13; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request=Example("labor"); request.values["gross"]=1009.99; QCOMPARE(Value(SmartTaxEngine::Calculate(request),"vat"),0.0);
    request.values["gross"]=1010; QCOMPARE(Value(SmartTaxEngine::Calculate(request),"vat"),10.0);
    request=Example("invoice-small"); request.values["gross"]=302999.99; QCOMPARE(Value(SmartTaxEngine::Calculate(request),"vat"),0.0);
    request.values["gross"]=303000; QCOMPARE(Value(SmartTaxEngine::Calculate(request),"vat"),0.0); // original double division is just below 300000
    request.values["gross"]=303000.01; QVERIFY(Value(SmartTaxEngine::Calculate(request),"vat")>3000);
    request=Example("invoice-general"); request.values["cost"]=200000;
    SmartTaxResult r=SmartTaxEngine::Calculate(request); QVERIFY(r.ok); QVERIFY(Value(r,"vat")<0); QVERIFY(!r.notes.isEmpty());
    request=Example("allocation"); request.values["gross"]=10000; request.values["deductions"]=60000;
    QVERIFY(!SmartTaxEngine::Calculate(request).ok); // original rounding does not conserve this budget
    request=Example("allocation"); request.values["gross"]=10000001; QVERIFY(SmartTaxEngine::Calculate(request).ok);
    request.values["gross"]=1000000000.01; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request=Example("corporate-income"); request.values["taxable"]=-10;
    QCOMPARE(Value(SmartTaxEngine::Calculate(request),"tax"),0.0);
    request.values["incomeRate"]=5; request.values["taxable"]=3000000; QVERIFY(SmartTaxEngine::Calculate(request).ok);
    request.values["taxable"]=3000000.01; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request=Example("vat-sales"); request.values["burden"]=13; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.unit=static_cast<SmartTaxRequest::Unit>(55); QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.scenarioId="missing"; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request=Example("loan-corporate");request.values["chargeInterest"]=0;request.values["lpr"]=0;
    const auto unknownLpr=SmartTaxEngine::Calculate(request);QVERIFY(unknownLpr.ok);QVERIFY(!unknownLpr.notes.isEmpty());
    for(const auto& row:unknownLpr.rows)QVERIFY(row.id!="vat" && row.id!="deemedInterest");
}

void SmartTaxTest::highIncomePlanning()
{
    using namespace HistoricalTaxCalculations;
    for (const int months : {1, 7, 12}) {
        for (double deduction : {0.,60000.,60001.11,110000.99}) {
            for (double gross : {144001.23,300000.,715149.99,4999999.99,5000000.0}) {
                double salary=0, bonus=0, tax=0, wageTax=0;
                GetMingsGZNZJ(gross,deduction,months,salary,bonus,tax,wageTax);
                double low=deduction/months;
                qint64 whole=static_cast<qint64>(low);
                if (whole%50) low=whole+50-whole%50;
                if (!low) low=50;
                double best=std::numeric_limits<double>::infinity();
                for (double y=low; y*months<=gross; y+=50) {
                    double w,b,merged,total;
                    GetGZOptgs(y*months-deduction,gross-y*months,w,b,merged,total);
                    best=std::min(total,best);
                }
                QVERIFY2(std::abs(tax-best)<0.000001,"50-yuan exhaustive wage and bonus oracle");
                QVERIFY(std::abs(salary*months+bonus-gross)<0.000001);
            }
        }
    }
    for (const QString id : {"allocation","annual-planning","people-planning","batch-planning","salary-raise",
                             "bonus-planning","multi-source-income","income-forms","intermediary","boss-income"}) {
        QElapsedTimer timer;
        timer.start();
        for (double amount : {5000000.01,10000000.,100000000.,300000000.,1000000000.}) {
            SmartTaxRequest request=Example(id);
            if (id=="salary-raise" || id=="bonus-planning") request.values["bonus"]=amount;
            else if (id=="boss-income") request.values["profit"]=amount;
            else if (id=="batch-planning") {
                for (auto &record : request.records) record["gross"]=amount;
            } else request.values["gross"]=amount;
            auto actual=SmartTaxEngine::Calculate(request);
            QVERIFY2(actual.ok,qPrintable(id+": "+actual.error));
            if (id=="multi-source-income" || id=="boss-income" || id=="intermediary")
                QVERIFY2(!actual.detailHtml.contains(QRegExp("\\b(?:inf|nan)\\b",Qt::CaseInsensitive)),qPrintable(id));
        }
        qInfo().noquote()<<id<<"five high-income evaluations in"<<timer.nsecsElapsed()/1e6<<"ms";
    }
    for (const QString id : {"invoice-small","individual-company"}) {
        auto request=Example(id);
        request.values["gross"]=5000000.;
        QVERIFY2(SmartTaxEngine::Calculate(request).ok,qPrintable(id));
        request.values["gross"]=5000000.01;
        QVERIFY2(!SmartTaxEngine::Calculate(request).ok,qPrintable(id));
    }
    SmartTaxRequest batch=Example("batch-planning");
    auto row=batch.records.first();
    batch.records.clear();
    const double amounts[]={4990000.,5000000.,5010000.,50000000.,100000000.,1000000000.};
    for (int i=0;i<200;++i) {
        row["gross"]=amounts[i%6];
        batch.records.append(row);
    }
    QElapsedTimer timer;timer.start();
    const auto largeBatch=SmartTaxEngine::Calculate(batch);
    const double elapsed=timer.nsecsElapsed()/1e6;
    QVERIFY2(largeBatch.ok,qPrintable(largeBatch.error));
    QCOMPARE(largeBatch.batchRows.size(),200);
    for (int i=0;i<200;++i) {
        const auto& result=largeBatch.batchRows[i];
        QVERIFY(result.monthlySalary>0);
        if (amounts[i%6]>=300000000.) QVERIFY(result.tax>100000000.);
    }
    QString workbookError;
    QVERIFY2(!BatchPlanningWorkbook::Result(largeBatch,&workbookError).isEmpty(),qPrintable(workbookError));
    qInfo()<<"200-row mixed high-income batch calculation ms"<<elapsed;
    const QRegularExpression personalTax(QStringLiteral("个税：<strong[^>]*>([0-9.]+)</strong>"));
    for (int linked : {0,1,2}) {
        auto request=Example("annual-planning");
        request.values["gross"]=1000000000.;
        request.values["linked"]=linked;
        request.values["social"]=800;request.values["fund"]=400;
        request.values["socialMin"]=4000;request.values["socialMax"]=20000;
        request.values["fundMin"]=2000;request.values["fundMax"]=25000;
        request.values["pensionRate"]=8;request.values["medicalRate"]=2;
        request.values["unemploymentRate"]=0.51;request.values["fundRate"]=7;
        const auto actual=SmartTaxEngine::Calculate(request);
        QVERIFY2(actual.ok,qPrintable(actual.error));
        const auto match=personalTax.match(actual.detailHtml);
        QVERIFY(match.hasMatch() && match.captured(1).toDouble()>100000000.);
    }
}

void SmartTaxTest::multiSourceLatticeOracle()
{
    using namespace HistoricalTaxCalculations;
    const QRegularExpression totalText(QStringLiteral("合计缴税：<strong[^>]*>([0-9.]+)</strong>"));
    for (int region=0;region<3;++region) for (int payment : {0,1}) for (int fixedFloor : {0,1}) {
        auto v=Example("multi-source-income").values;
        v["gross"]=240115.83+35000*region+25001*payment;
        v["social"]=502.19;v["fund"]=250.39;v["special"]=811.55;
        v["region"]=region;v["laborPayment"]=payment;v["salaryFloor"]=fixedFloor?2:0;
        v["minimumSalary"]=3200.48;
        const double fixed=fixedFloor?v["minimumSalary"]:v["social"]+v["fund"];
        const qint64 whole=static_cast<qint64>(fixed);
        const double first=whole%50?whole+(50-whole%50):fixed;
        const double deduct=(5000+v["social"]+v["fund"]+v["special"])*12;
        double best=std::numeric_limits<double>::infinity();
        for (double labor=0; (v["gross"]-labor)/12>=v["social"]+v["fund"]; labor+=50) {
            const int count=payment?12:1;
            double taxable,cost,vat,surcharge,paid;
            GetLWBC_yjse(labor/count,region,taxable,cost,vat,surcharge,paid);
            const double levies=(vat+surcharge)*count;
            if (first*12+labor>v["gross"])
                best=std::min(best,GetGZGS(fixed*12+taxable*count-deduct)+levies);
            for (double salary=first;salary*12+labor<=v["gross"];salary+=50)
                best=std::min(best,GetGZGS(salary*12+taxable*count-deduct)+GetNZJGS(v["gross"]-salary*12-labor)+levies);
        }
        QStringList result;QString error;
        HistoricalSmartTaxDialogs::MultiSourceIncome(v,result,error);
        QVERIFY2(error.isEmpty(),qPrintable(error));
        const auto match=totalText.match(result.join(""));
        QVERIFY(match.hasMatch());
        QCOMPARE(match.captured(1),QString::number(best,'f',2));
    }
    auto high=Example("multi-source-income").values;
    for (double amount : {5000000.,100000000.,1000000000.}) {
        high["gross"]=amount;
        QElapsedTimer timer;timer.start();
        for (int i=0;i<30;++i) {
            QStringList result;QString error;
            HistoricalSmartTaxDialogs::MultiSourceIncome(high,result,error);
            QVERIFY(error.isEmpty() && !result.isEmpty());
        }
        qInfo()<<"32-bit multi-source calculation including HTML formatting, gross"<<amount
               <<"mean ms"<<timer.nsecsElapsed()/30e6;
    }
}

void SmartTaxTest::highIncomeInputGeometry()
{
    MainWindow window;
    auto workspace=window.findChild<SmartTaxWorkspace*>();
    QVERIFY(workspace);
    for (const QSize& size : {QSize(1248,828), QSize(1360,860)}) {
        window.resize(size);window.show();
        QStringList issues;
        auto verify=[&](QLineEdit* edit,const QString& name) {
            if (!edit || !edit->isVisible()) {issues<<name+" missing";return;}
            QStyleOptionFrame option;option.initFrom(edit);
            option.lineWidth=edit->style()->pixelMetric(QStyle::PM_DefaultFrameWidth,&option,edit);
            const auto inner=edit->style()->subElementRect(QStyle::SE_LineEditContents,&option,edit);
            const int available=inner.width()-edit->textMargins().left()-edit->textMargins().right()-4;
            for (const QString& value : {QStringLiteral("1000000000.00"),QStringLiteral("100000.00")}) {
                edit->setText(value);
                const int needed=edit->fontMetrics().width(value);
                if (edit->text()!=value || needed>available)
                    issues<<QString("%1 %2 needed=%3 available=%4").arg(name,value).arg(needed).arg(available);
            }
        };
        for (const QString& id : {"annual-planning","people-planning","batch-planning","salary-raise","bonus-planning",
                                  "allocation","intermediary","boss-income","multi-source-income","income-forms"}) {
            QVERIFY(workspace->OpenScenario(id));
            QTest::qWait(25);
            if (id=="batch-planning") {
                auto table=workspace->findChild<QTableWidget*>("smartTaxRecords");
                QVERIFY(table && table->isVisible());
                if (table->columnWidth(0)-6<table->fontMetrics().width("1000000000.00"))
                    issues<<QString("%1 gross column width %2").arg(id).arg(table->columnWidth(0));
            } else {
                const QString field=id=="boss-income"?"profit":(id=="bonus-planning" || id=="salary-raise"?"bonus":"gross");
                QLineEdit* target=nullptr;
                for (auto edit : workspace->findChildren<QLineEdit*>("smartTaxInput_"+field))
                    if (edit->isVisible()) {target=edit;break;}
                verify(target,id);
            }
        }
        QGZCHDlg legacy(&window);legacy.show();QTest::qWait(25);
        verify(legacy.findChild<QLineEdit*>("lineEdit_zsr"),"annual dialog");
        QVERIFY2(issues.isEmpty(),qPrintable(issues.join(", ")));
    }
}

void SmartTaxTest::presentationContracts()
{
    QFile file(":/smart-tax/presentation.json"); QVERIFY(file.open(QIODevice::ReadOnly));
    const auto plans=QJsonDocument::fromJson(file.readAll()).object(); QCOMPARE(plans.size(),SmartTaxEngine::Scenarios().size());
    for(const auto& scenario:SmartTaxEngine::Scenarios()) {
        const auto plan=plans.value(scenario.id).toObject(); QVERIFY2(!plan.isEmpty(),qPrintable(scenario.id));
        QVERIFY(!plan.value("tabTitle").toString().isEmpty());
        QSet<QString> expected,actual;
        for(const auto& field:scenario.fields) expected.insert(field.id);
        for(const auto section:plan.value("sections").toArray()) for(const auto field:section.toObject().value("fields").toArray()) {
            const auto id=field.toString(); QVERIFY2(!actual.contains(id),qPrintable(scenario.id+" duplicate "+id)); actual.insert(id);
        }
        QVERIFY2(actual==expected,qPrintable(scenario.id+" missing="+QStringList((expected-actual).values()).join(',')+" extra="+QStringList((actual-expected).values()).join(',')));
        if(!scenario.recordColumns.isEmpty()) {
            QStringList expectedColumns,actualColumns;
            for(const auto& field:scenario.recordColumns) expectedColumns<<field.id;
            for(const auto field:plan.value("recordColumns").toObject().value("fields").toArray()) actualColumns<<field.toString();
            QCOMPARE(actualColumns,expectedColumns); QCOMPARE(plan.value("layout").toString(),QString("ledger"));
        }
    }
}

void SmartTaxTest::catalogNavigationAndCapture()
{
    MainWindow window; window.resize(1360,860);
    auto menu=window.findChild<QListWidget*>("moduleList");menu->setCurrentRow(ModuleRow(menu,"smart-tax"));
    window.show(); window.activateWindow(); QTest::qWait(100);
    auto workspace=window.findChild<SmartTaxWorkspace*>(); QVERIFY(workspace);
    auto home=workspace->findChild<QWidget*>("smartTaxHome");
    auto detail=workspace->findChild<QWidget*>("smartTaxDetail");
    auto grid=workspace->findChild<QWidget*>("smartTaxCategoryGrid");
    auto cards=grid->findChildren<QPushButton*>(QString(),Qt::FindDirectChildrenOnly);
    auto search=workspace->findChild<QLineEdit*>("smartTaxSearch");
    auto back=workspace->findChild<QPushButton*>("smartTaxBack");
    auto scenario=workspace->findChild<QTabBar*>("smartTaxScenario");
    auto scroll=qobject_cast<QScrollArea*>(workspace->parentWidget()->parentWidget());
    QVERIFY(home->isVisible()); QVERIFY(detail->isHidden()); QCOMPARE(cards.size(),24);
    QSet<QString> reached, expected;
    for(const auto& item:SmartTaxEngine::Scenarios()) expected.insert(item.id);
    for(auto card:cards) {
        QVERIFY(card->property("iconAvailable").toBool());
        const auto ids=card->property("scenarioIds").toStringList();
        card->click();
        if (ids.contains("equity-income")) {
            QVERIFY(home->isVisible());
            bool dialogVisible=false;
            for (QDialog* dialog:window.findChildren<QDialog*>()) {
                dialogVisible|=dialog->isVisible();
                dialog->hide();
            }
            QVERIFY(dialogVisible);
            QVERIFY(workspace->OpenScenario(ids.first()));
        }
        QVERIFY(detail->isVisible()); QVERIFY(home->isHidden());
        QList<QString> visibleIds=ids;
        if(ids.contains("annual-planning")) visibleIds=ids.mid(0,11);
        QCOMPARE(scenario->count(),visibleIds.size());
        QCOMPARE(scenario->isVisible(),ids.size()>1 && !ids.contains("vat-sales") && !ids.contains("vehicle-purchase") && !ids.contains("individual-fixed"));
        QVERIFY(!workspace->findChild<QComboBox*>("smartTaxScenario"));
        for(int i=0;i<visibleIds.size();++i) {
            QVERIFY(!reached.contains(visibleIds[i])); reached.insert(visibleIds[i]);
            QCOMPARE(scenario->tabData(i).toString(),visibleIds[i]);
            scenario->setCurrentIndex(i); // Every visible tab keeps its original scenario identity.
            QCOMPARE(scenario->tabData(scenario->currentIndex()).toString(),visibleIds[i]);
        }
        if(ids.contains("annual-planning")) {
            const QStringList recordingTitles={QStringLiteral("年薪规划"),QStringLiteral("批量规划"),
                QStringLiteral("个税测算"),QStringLiteral("年终奖规划"),QStringLiteral("涨薪规划"),
                QStringLiteral("老板领收入"),QStringLiteral("多地领收入"),QStringLiteral("多人领收入"),
                QStringLiteral("多形式领收入"),QStringLiteral("补偿金测算"),QStringLiteral("逐月测算")};
            for(int i=0;i<recordingTitles.size();++i) QCOMPARE(scenario->tabText(i),recordingTitles[i]);
            auto more=workspace->findChild<QToolButton*>("smartTaxMoreScenarios");
            QVERIFY(more && !more->isVisible());
            QCOMPARE(scenario->contextMenuPolicy(),Qt::CustomContextMenu);
            for(const QString& extra:ids.mid(11)) {
                QVERIFY(workspace->OpenScenario(extra));
                QCOMPARE(scenario->count(),11);
                for(int i=0;i<recordingTitles.size();++i)QCOMPARE(scenario->tabText(i),recordingTitles[i]);
                reached.insert(extra);
            }
            QTest::mouseClick(scenario,Qt::LeftButton,Qt::NoModifier,scenario->tabRect(10).center());
            QCOMPARE(scenario->tabData(scenario->currentIndex()).toString(),QString("monthly-payroll"));
            QTRY_VERIFY(workspace->findChild<MonthlyPayrollPanel*>() && workspace->findChild<MonthlyPayrollPanel*>()->isVisible());
            auto monthly=workspace->findChild<MonthlyPayrollPanel*>();QVERIFY(monthly && monthly->isVisible());
            auto monthlyTable=monthly->findChild<QTableWidget*>("monthlyEmployeeTable");QVERIFY(monthlyTable && monthlyTable->isVisible());
            QCOMPARE(monthlyTable->columnCount(),12);QCOMPARE(monthlyTable->rowCount(),0);
            for(int col=0;col<12;++col){QString title=monthlyTable->horizontalHeaderItem(col)->text();title.remove('\n');QCOMPARE(title,MonthlyEmployeeIo::Headers()[col]);}
            for(const char* name:{"monthlyImport","monthlyClearGross","monthlyClearNet","monthlyCalculate","monthlyExport","monthlyClearAll"}){
                auto button=monthly->findChild<QPushButton*>(name);QVERIFY(button && button->isVisible());
                QVERIFY(window.rect().contains(QRect(button->mapTo(&window,QPoint()),button->size())));
            }
        }
        back->click(); QCoreApplication::processEvents();
    }
    QCOMPARE(reached,expected); QCOMPARE(reached.size(),SmartTaxEngine::Scenarios().size());
    QVERIFY(!workspace->OpenScenario("unknown")); QVERIFY(home->isVisible());
    const QString capture=QString::fromLocal8Bit(qgetenv("SYY_CAPTURE_CATALOG"));
    if(!capture.isEmpty())QVERIFY(QDir().mkpath(capture));
    search->setFocus(); scroll->verticalScrollBar()->setValue(0); QTest::qWait(100);
    QCOMPARE(cards[0]->y(),cards[3]->y()); QVERIFY(cards[4]->y()>cards[0]->y());
    QVERIFY(workspace->width()<=scroll->viewport()->width());
    if(!capture.isEmpty())QVERIFY(window.grab().save(capture+"/catalog-1360.png"));
    window.resize(1120,720); QTest::qWait(100);
    QCOMPARE(window.size(),QSize(1248,828));
    QTRY_COMPARE(cards[0]->y(),cards[3]->y()); QTRY_VERIFY(cards[4]->y()>cards[0]->y());
    QVERIFY(workspace->width()<=scroll->viewport()->width());
    if(!capture.isEmpty())QVERIFY(window.grab().save(capture+"/catalog-clamped-1248.png"));
    cards[0]->click(); scenario->setFocus(); scenario->setCurrentIndex(0);
    for(int i=1;i<scenario->count();++i) {QTest::keyClick(scenario,Qt::Key_Right); QCOMPARE(scenario->currentIndex(),i);}
    QTest::qWait(100); QVERIFY(scenario->tabRect(scenario->count()-1).right()<scenario->width());
    if(!capture.isEmpty())QVERIFY(window.grab().save(capture+"/adaptive-salary-last-tab-1248.png"));
    QCOMPARE(scenario->tabData(scenario->currentIndex()).toString(),QString("monthly-payroll"));
    auto monthly=workspace->findChild<MonthlyPayrollPanel*>();QVERIFY(monthly && monthly->isVisible());
    auto monthlyTable=monthly->findChild<QTableWidget*>("monthlyEmployeeTable");QVERIFY(monthlyTable && monthlyTable->isVisible());
    auto monthlyCalculate=monthly->findChild<QPushButton*>("monthlyCalculate");QVERIFY(monthlyCalculate && monthlyCalculate->isVisible());
    QVERIFY(monthlyTable->mapTo(workspace,QPoint(0,monthlyTable->height())).y()<=monthlyCalculate->mapTo(workspace,QPoint()).y());
    QCOMPARE(monthlyTable->rowCount(),0);QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(!monthly->findChild<QPushButton*>("monthlyExport")->isEnabled());
    QCOMPARE(monthlyTable->verticalScrollBar()->maximum(),0);QCOMPARE(monthlyTable->horizontalScrollBar()->maximum(),0);
    back->click(); window.activateWindow(); QTest::qWait(50);
    cards[0]->setFocus(); QTest::keyClick(cards[0],Qt::Key_Right);
    QTRY_COMPARE(QApplication::focusWidget(),static_cast<QWidget*>(cards[1]));
    QTest::keyClick(cards[1],Qt::Key_Down);
    auto keyboardTarget=qobject_cast<QPushButton*>(QApplication::focusWidget());
    QVERIFY(keyboardTarget && cards.contains(keyboardTarget) && keyboardTarget!=cards[1]);
    const QString expectedScenario=keyboardTarget->property("scenarioIds").toStringList().value(0);
    QTest::keyClick(keyboardTarget,Qt::Key_Return); QVERIFY(detail->isVisible());
    QCOMPARE(scenario->tabData(scenario->currentIndex()).toString(),expectedScenario);
    back->click(); QTest::qWait(50); QTRY_COMPARE(QApplication::focusWidget(),static_cast<QWidget*>(keyboardTarget));
    scroll->ensureWidgetVisible(cards.last(),0,20); QTest::qWait(50);
    const QRect lastRect(cards.last()->mapTo(scroll->viewport(),QPoint(0,0)),cards.last()->size());
    QVERIFY(scroll->viewport()->rect().contains(lastRect));
    if(!capture.isEmpty())QVERIFY(window.grab().save(capture+"/catalog-1120-bottom.png"));
    scroll->verticalScrollBar()->setValue(0);
    search->setFocus(); search->setText(QStringLiteral("补偿")); QTest::qWait(100);
    scroll->verticalScrollBar()->setValue(0); QTest::qWait(30);
    int visible=0; for(auto card:cards) if(!card->isHidden()) ++visible;
    QCOMPARE(visible,1); QVERIFY(!cards[0]->isHidden());
    if(!capture.isEmpty())QVERIFY(window.grab().save(capture+"/catalog-search-1120.png"));
    QTest::keyClick(search,Qt::Key_Return); QVERIFY(detail->isVisible());
    QCOMPARE(scenario->tabData(scenario->currentIndex()).toString(),QString("severance"));
    back->click(); search->setText("no-such-scenario"); QTest::qWait(50);
    QVERIFY(grid->isHidden()); QVERIFY(workspace->findChild<QLabel*>("smartTaxCatalogStatus")->text().contains(QStringLiteral("没有找到")));
    QTest::keyClick(search,Qt::Key_Return); QVERIFY(home->isVisible());
    if(!capture.isEmpty())QVERIFY(window.grab().save(capture+"/catalog-empty-1120.png"));
    search->clear(); cards[0]->click();
    QVERIFY(workspace->OpenScenario("salary"));
    auto salary=workspace->findChild<QLineEdit*>("smartTaxInput_salary"); salary->setText("10000");
    auto calculate=workspace->findChild<QPushButton*>("primaryButton"); calculate->click();
    QTRY_VERIFY(calculate->isEnabled()); const QString result=workspace->ResultHtml(); QVERIFY(!result.isEmpty());
    back->click(); cards[0]->click(); QCOMPARE(salary->text(),QString("10000")); QCOMPARE(workspace->ResultHtml(),result);
    back->click(); cards[1]->click(); QVERIFY(workspace->ResultHtml().isEmpty());
}

void SmartTaxTest::shellNavigationAndHomeFeatures()
{
    MainWindow window; window.resize(1360,860); window.show(); QTest::qWait(50);
    auto menu=window.findChild<QListWidget*>("moduleList"); QVERIFY(menu);
    QCOMPARE(menu->count(),5);
    const QStringList moduleIds={"smart-tax","financial-statements","purchase-sales-invoices","tax-library","contract-library"};
    for(const QString& id:moduleIds) QVERIFY(ModuleRow(menu,id)>=0);
    auto stack=window.findChild<QStackedWidget*>("workspaceStack"); QVERIFY(stack);
    QDir().mkpath("capture");
    window.resize(1120,720);
    menu->setCurrentRow(ModuleRow(menu,"financial-statements")); QTest::qWait(60);
    QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save("capture/u4-main-financial-import-1120.png"));
    menu->setCurrentRow(ModuleRow(menu,"purchase-sales-invoices")); QTest::qWait(60);
    auto invoiceTabs=window.findChild<QTabWidget*>("invoiceWorkflowTabs"); QVERIFY(invoiceTabs);
    QCOMPARE(invoiceTabs->count(),4);
    QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save("capture/u4-main-invoice-analysis-1120.png"));
    invoiceTabs->setCurrentIndex(0); QTest::qWait(40);
    QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save("capture/u4-main-invoice-unavailable-1120.png"));
    window.resize(1360,860);
    auto secondary=window.findChildren<QPushButton*>("secondaryNavigation"); QCOMPARE(secondary.size(),2);
    QPushButton* reports=nullptr;QPushButton* account=nullptr;
    for(QPushButton* button:secondary) {
        if(button->text()==QStringLiteral("报告中心")) reports=button;
        if(button->text()==QStringLiteral("我的")) account=button;
    }
    QVERIFY(reports && account);
    reports->click(); QCOMPARE(stack->currentWidget()->objectName(),QString("reportCenterPage"));
    QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save("capture/u5-report-center-1360.png"));
    account->click(); QCOMPARE(stack->currentWidget()->objectName(),QString("accountUnavailablePage"));
    QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save("capture/u5-account-shell-1360.png"));
    QTest::mouseClick(menu->viewport(),Qt::LeftButton,Qt::NoModifier,
        menu->visualItemRect(menu->item(ModuleRow(menu,"smart-tax"))).center());
    auto workspace=window.findChild<SmartTaxWorkspace*>(); QVERIFY(workspace);
    auto card=workspace->findChild<QPushButton*>("smartTaxCategory_invoice-uplift"); QVERIFY(card);
    QDir().mkpath("capture");
    window.resize(1248,828); QTest::qWait(80);
    auto retirement=workspace->findChild<QPushButton*>("smartTaxCategory_retirement"); QVERIFY(retirement);
    QTest::mouseMove(retirement,retirement->rect().center()); QTest::qWait(30);
    QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save("capture/catalog-1248.png"));
    QTest::mouseMove(&window,QPoint(1,1));
    window.resize(1360,860); QTest::qWait(80);
    auto favorite=card->findChild<QToolButton*>("smartTaxFavorite"); QVERIFY(favorite && favorite->isHidden());
    QVERIFY(workspace->findChild<QWidget*>("smartTaxHome")->isVisible());
    auto filters=workspace->findChildren<QPushButton*>("smartTaxGroupFilter"); QCOMPARE(filters.size(),7);
    for(QPushButton* filter:filters) QVERIFY(filter->isHidden());
    int visible=0;
    for(auto item:workspace->findChild<QWidget*>("smartTaxCategoryGrid")->findChildren<QPushButton*>(QString(),Qt::FindDirectChildrenOnly))
        if(!item->isHidden()) ++visible;
    QCOMPARE(visible,24);
    auto headerSearch=window.findChild<QLineEdit*>("workspaceSearch"); QVERIFY(headerSearch);
    headerSearch->setText(QStringLiteral("开票加点")); QTRY_VERIFY(!card->isHidden());
    headerSearch->clear(); QTRY_COMPARE(workspace->findChild<QWidget*>("smartTaxCategoryGrid")->findChildren<QPushButton*>(QString(),Qt::FindDirectChildrenOnly).size(),24);
    card->click(); QVERIFY(workspace->findChild<QWidget*>("smartTaxDetail")->isVisible());
    workspace->findChild<QPushButton*>("smartTaxBack")->click();
    QVERIFY(workspace->findChild<QWidget*>("smartTaxHome")->isVisible());
    auto sidebar=window.findChild<QFrame*>("sidebar"); QVERIFY(sidebar);
    auto toggle=window.findChild<QPushButton*>("sidebarToggle"); QVERIFY(toggle);
    toggle->click(); QTest::qWait(50); QCOMPARE(sidebar->width(),64);
    for(int i=0;i<menu->count();++i) QVERIFY(menu->item(i)->text().isEmpty());
    QDir().mkpath("capture"); QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save("capture/shell-collapsed-1360.png"));
    toggle->click(); QCOMPARE(sidebar->width(),190);
    for(int i=0;i<menu->count();++i) QVERIFY(!menu->item(i)->text().isEmpty());
}

void SmartTaxTest::sessionDraftsAcrossTemplates()
{
    SmartTaxWorkspace workspace;
    workspace.resize(1120, 720);
    QVERIFY(workspace.OpenScenario("salary"));
    auto salary=workspace.findChild<QLineEdit*>("smartTaxInput_salary");
    QVERIFY(salary);
    salary->setText("12000.50");
    auto unit=workspace.findChild<QComboBox*>("smartTaxUnit");
    QVERIFY(unit);
    unit->setCurrentIndex(1);
    QCOMPARE(salary->text(),QString("1.200050"));

    QVERIFY(workspace.OpenScenario("capital-reduction"));
    auto panel=workspace.findChild<CapitalReductionPanel*>("capitalReductionPanel");QVERIFY(panel);
    QList<QMap<QString,double>> records;
    QMap<QString,double> shareholder;shareholder["ownerType"]=0;shareholder["investment"]=600000.25;shareholder["paid"]=500000;shareholder["reduction"]=150000.25;shareholder["received"]=150000.25;records<<shareholder<<shareholder;
    panel->SetRecords(records,{QStringLiteral("合成股东甲"),QStringLiteral("合成股东乙")});
    panel->findChild<QRadioButton*>("reductionUnequal")->click();
    auto table=panel->findChild<QTableWidget*>("reductionTable");QVERIFY(table);QCOMPARE(table->rowCount(),3);
    QVERIFY(workspace.OpenScenario("salary"));
    QCOMPARE(unit->currentIndex(),1);
    QCOMPARE(workspace.findChild<QLineEdit*>("smartTaxInput_salary")->text(),QString("1.200050"));
    QVERIFY(workspace.OpenScenario("capital-reduction"));
    table=panel->findChild<QTableWidget*>("reductionTable");
    QCOMPARE(unit->currentIndex(),0);
    QVERIFY(panel->findChild<QRadioButton*>("reductionUnequal")->isChecked());
    QCOMPARE(table->rowCount(),3);
    QCOMPARE(table->item(0,2)->text(),QStringLiteral("合成股东甲"));
    QCOMPARE(table->item(0,3)->text(),QString("600000.25"));

    QVERIFY(workspace.OpenScenario("equity-structure"));
    auto owners=workspace.findChild<QTableWidget*>("smartTaxShareholders");
    QVERIFY(owners);
    auto addOwner=workspace.findChild<QPushButton*>("smartTaxAddShareholder");QVERIFY(addOwner);
    addOwner->click();addOwner->click();
    qobject_cast<QLineEdit*>(owners->cellWidget(0,1))->setText("60");
    qobject_cast<QLineEdit*>(owners->cellWidget(1,1))->setText("40");
    QCOMPARE(workspace.findChild<QLabel*>("smartTaxShareTotal")->text().contains("100.00%"),true);
    auto preview=workspace.findChild<QWidget*>("smartTaxOwnershipPreview");
    QVERIFY(preview && preview->accessibleDescription().contains("60%"));
    QVERIFY(workspace.OpenScenario("salary"));
    QVERIFY(workspace.OpenScenario("equity-structure"));
    owners=workspace.findChild<QTableWidget*>("smartTaxShareholders");
    QCOMPARE(qobject_cast<QLineEdit*>(owners->cellWidget(0,1))->text(),QString("60"));
    QCOMPARE(qobject_cast<QLineEdit*>(owners->cellWidget(1,1))->text(),QString("40"));
    QVERIFY(workspace.findChild<QWidget*>("smartTaxOwnershipPreview")->accessibleDescription().contains("40%"));
}

void SmartTaxTest::financialOverviewRecordingViewport()
{
    MainWindow window;
    window.resize(1248, 828);
    window.show();
    QListWidget* navigation = window.findChild<QListWidget*>("moduleList");
    QVERIFY(navigation);
    navigation->setCurrentRow(ModuleRow(navigation, QStringLiteral("financial-statements")));
    QTest::qWait(60);
    AnalysisWorkspace* finance = nullptr;
    for (AnalysisWorkspace* workspace : window.findChildren<AnalysisWorkspace*>())
        if (workspace->ModuleId() == QStringLiteral("financial-statements")) finance = workspace;
    QVERIFY(finance);
    QScrollArea* area = nullptr;
    for (QWidget* parent = finance->parentWidget(); parent; parent = parent->parentWidget())
        if ((area = qobject_cast<QScrollArea*>(parent))) break;
    QVERIFY(area);
    QCOMPARE(area->verticalScrollBar()->maximum(), 0);
    QCOMPARE(area->horizontalScrollBar()->maximum(), 0);
    const bool capture = qEnvironmentVariableIntValue("SYY_CAPTURE_FINANCIAL");
    if (capture)
    {
        QDir().mkpath(QStringLiteral("capture"));
        QVERIFY(window.grab().save(QStringLiteral("capture/financial-overview-empty-1248.png")));
    }

    quint64 reviewId = 0, exportId = 0;
    connect(finance, &AnalysisWorkspace::ValidationRequested, finance,
            [finance](const QString&, quint64 id, const QStringList&, const AnalysisParameters&) {
        finance->SetValidationResult(id, true, QStringLiteral("匿名工作簿校验通过"));
    });
    connect(finance, &AnalysisWorkspace::ReviewRequested, finance,
            [&reviewId](const QString&, quint64 id, const QStringList&, const AnalysisParameters&) {
        reviewId = id;
    });
    connect(finance, &AnalysisWorkspace::ExportRequested, finance,
            [&exportId](const QString&, quint64 id, const AnalysisExportRequest&) { exportId = id; });
    finance->SetPreviewReadyState(QStringList() << QStringLiteral("C:/anonymous/financial-fixture.xlsx"));
    QPushButton* report = finance->findChild<QPushButton*>("primaryButton");
    QVERIFY(report && report->isEnabled());
    QTest::qWait(20);
    const int reportCenter = report->mapTo(&window, QPoint(report->width() / 2, 0)).x();
    const int workAreaCenter = area->mapTo(&window, QPoint(area->width() / 2, 0)).x();
    QVERIFY2(qAbs(reportCenter - workAreaCenter) <= 15,
             "financial report button must stay centered as in the recording");
    report->click();
    QVERIFY(reviewId != 0);
    AnalysisSummary summary;
    summary.analysisId = QStringLiteral("anonymous-financial-fixture");
    summary.company = QStringLiteral("匿名测试企业");
    summary.period = QStringLiteral("2025年12月");
    summary.dashboardAmountUnit = QStringLiteral("万元");
    summary.dashboardValues = {
        {QStringLiteral("收入金额"), 9.0, false},
        {QStringLiteral("成本金额"), 5.0, false},
        {QStringLiteral("税金金额"), 0.18, false},
        {QStringLiteral("费用金额（期间费用）"), 1.98, false},
        {QStringLiteral("利润金额（利润总额）"), 1.84, false},
        {QStringLiteral("营业利润率"), 0.2044, true},
        {QStringLiteral("毛利率"), 0.4444, true},
        {QStringLiteral("净利率"), 0.1533, true}
    };
    finance->SetAnalysisReady(reviewId, summary);
    QCOMPARE(exportId, quint64(0));
    QTest::qWait(1500);
    AnalysisResultWidget* result = finance->findChild<AnalysisResultWidget*>();
    QVERIFY(result && result->isVisible());
    const QList<QLabel*> values = finance->findChild<QFrame*>("financialOverview")
        ->findChildren<QLabel*>("financialOverviewValue");
    QCOMPARE(values.size(), 8);
    QCOMPARE(values.at(0)->text(), QStringLiteral("9.00"));
    QCOMPARE(values.at(6)->text(), QStringLiteral("44.44"));
    QCOMPARE(area->verticalScrollBar()->maximum(), 0);
    QCOMPARE(area->horizontalScrollBar()->maximum(), 0);
    if (capture) QVERIFY(window.grab().save(QStringLiteral("capture/financial-overview-result-1248.png")));
}

void SmartTaxTest::samplePagesAndCapture()
{
    QFile fixture("../../docs/ui-redesign/baseline/sample-contracts.json");
    QVERIFY(fixture.open(QIODevice::ReadOnly));
    const QJsonArray cases=QJsonDocument::fromJson(fixture.readAll()).array(); QCOMPARE(cases.size(),2);
    MainWindow window; window.resize(1360,860); window.show(); QTest::qWait(80);
    auto workspace=window.findChild<SmartTaxWorkspace*>(); QVERIFY(workspace);
    auto splitter=workspace->findChild<QSplitter*>("smartTaxBodySplitter"); QVERIFY(splitter);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton"); QVERIFY(calculate);
    auto copy=workspace->findChild<QPushButton*>("smartTaxCopy"); QVERIFY(copy);
    auto clear=workspace->findChild<QPushButton*>("smartTaxClearResult"); QVERIFY(clear);
    auto result=workspace->findChild<QTextBrowser*>("smartTaxResult"); QVERIFY(result);
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit"); QVERIFY(unit);
    const QString capture=QDir::current().filePath("capture"); QDir().mkpath(capture);
    const auto saveCapture=[&window,&capture](const QString& name){
        return qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save(capture+"/"+name);
    };
    for(const QJsonValue& caseValue:cases) {
        const QJsonObject sample=caseValue.toObject();
        const QString id=sample.value("scenarioId").toString();
        QVERIFY(workspace->OpenScenario(id));
        QTRY_COMPARE(splitter->orientation(),Qt::Vertical);
        QTest::qWait(80);
        QCOMPARE(unit->currentIndex(),0);
        QVERIFY(workspace->ResultHtml().isEmpty()); QVERIFY(!copy->isEnabled());
        QVERIFY(result->accessibleDescription().contains(QStringLiteral("尚未测算")));
        QVERIFY(!result->toHtml().contains(QStringLiteral("#103d6b"),Qt::CaseInsensitive));
        QVERIFY2(result->mapTo(&window,QPoint()).y()<window.height()-100,
            "sample empty result notice must be visible without scrolling");
        QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_gross")->text(),QString());
        if(id=="invoice-uplift") {
            QCOMPARE(workspace->findChild<QComboBox*>("smartTaxInput_incomeRate")->currentData().toInt(),5);
            QCOMPARE(workspace->findChild<QComboBox*>("smartTaxInput_general")->currentData().toInt(),0);
            QVERIFY(workspace->findChild<QRadioButton*>("sampleChoice_incomeRate_5")->isChecked());
            QVERIFY(workspace->findChild<QRadioButton*>("sampleChoice_general_0")->isChecked());
            QCOMPARE(workspace->findChild<QComboBox*>("smartTaxInput_region")->currentData().toInt(),1);
            QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_burden")->text(),QString("15"));
            QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_supplierUplift")->text(),QString("5"));
        } else {
            QVERIFY(workspace->findChild<QLineEdit*>("smartTaxInput_social")->text().isEmpty());
            QVERIFY(workspace->findChild<QLineEdit*>("smartTaxInput_fund")->text().isEmpty());
            QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_special")->text(),QString("3000"));
        }
        QVERIFY(saveCapture("u2-"+id+"-empty-1360.png"));
        window.resize(1248,828); QTest::qWait(80);
        QVERIFY(saveCapture("u2-"+id+"-empty-1248.png"));
        window.resize(1360,860); QTest::qWait(80);
        const QJsonObject values=sample.value("values").toObject();
        SmartTaxRequest request; request.scenarioId=id;
        SmartTaxScenario scenario;
        for(const SmartTaxScenario& candidate:SmartTaxEngine::Scenarios()) if(candidate.id==id) scenario=candidate;
        for(const SmartTaxField& field:scenario.fields) {
            const double value=values.value(field.id).toDouble();
            request.values[field.id]=value;
            QWidget* input=workspace->findChild<QWidget*>("smartTaxInput_"+field.id); QVERIFY(input);
            if(QComboBox* combo=qobject_cast<QComboBox*>(input)) {
                const int index=combo->findData(value); QVERIFY(index>=0); combo->setCurrentIndex(index);
            } else if(QLineEdit* edit=qobject_cast<QLineEdit*>(input))
                edit->setText(QString::number(value,'f',field.kind==SmartTaxField::Money?2:0));
        }
        if(id=="annual-planning") {
            ConfirmAnnualSocial(workspace,1);
            workspace->findChild<QLineEdit*>("smartTaxInput_fund")->setText(
                QString::number(values.value("fund").toDouble(),'f',2));
            request.values["linked"]=1;
            request.values["social"]=0;
            QList<SocialContributionRules> regions;QString error;
            QVERIFY2(SocialContribution::Load(&regions,&error),qPrintable(error));
            request.hasSocialRules=true;request.socialRules=regions.first();
        }
        if(id=="invoice-uplift") {
            auto gross=workspace->findChild<QLineEdit*>("smartTaxInput_gross");
            gross->clear(); calculate->click();
            QVERIFY(workspace->ResultHtml().isEmpty());
            QVERIFY(!result->toHtml().contains(QStringLiteral("#103d6b"),Qt::CaseInsensitive));
            auto inlineError=workspace->findChild<QWidget*>("smartTaxField_gross")->findChild<QLabel*>("smartTaxInlineError");
            QVERIFY(inlineError && inlineError->isVisible());
            QVERIFY(saveCapture("u2-"+id+"-error-1360.png"));
            gross->setText("-1"); calculate->click(); QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
            QVERIFY(workspace->ResultHtml().isEmpty());
            QVERIFY(inlineError->isVisible());
            QVERIFY(inlineError->text().contains(QStringLiteral("允许")));
            QVERIFY(saveCapture("u2-"+id+"-engine-error-1360.png"));
            gross->setText("100000.00");
        }
        const SmartTaxResult expected=SmartTaxEngine::Calculate(request);
        QVERIFY(expected.ok);
        if(id!="annual-planning")
            QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(expected.detailHtml.toUtf8(),QCryptographicHash::Sha256).toHex()),
                sample.value("result").toObject().value("detailSha256").toString());
        calculate->click(); QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(!workspace->ResultHtml().isEmpty());
        QVERIFY(workspace->ResultHtml().contains(expected.detailHtml));
        const QString previewHtml=result->toHtml();
        if(id=="invoice-uplift") {
            QVERIFY(previewHtml.contains(QStringLiteral("#ffffff"),Qt::CaseInsensitive));
            QVERIFY(previewHtml.contains(QStringLiteral("#163a5f"),Qt::CaseInsensitive));
            QVERIFY(!previewHtml.contains(QStringLiteral("#103d6b"),Qt::CaseInsensitive));
        } else QVERIFY(previewHtml.contains(QStringLiteral("#103d6b"),Qt::CaseInsensitive));
        QVERIFY(!previewHtml.contains(QStringLiteral("#050f28"),Qt::CaseInsensitive));
        QVERIFY(!previewHtml.contains(QStringLiteral("#e8e810"),Qt::CaseInsensitive));
        QVERIFY2(result->parentWidget()->height()>=result->height(),
            "calculated sample result must fit inside its panel");
        if(id=="annual-planning") {
            auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
            QTRY_VERIFY(result->height()>130);
            auto strip=workspace->findChild<QWidget*>("smartTaxAnnualLinks");QVERIFY(strip);
            QTRY_COMPARE(outer->verticalScrollBar()->maximum(),0);
            qInfo()<<"ANNUAL_SAMPLE_SCROLL"<<result->height()<<outer->verticalScrollBar()->maximum()
                   <<strip->mapTo(outer->viewport(),QPoint(0,strip->height())).y()
                   <<outer->viewport()->height();
            auto detail=workspace->findChild<QWidget*>("smartTaxDetail");
            qInfo()<<"ANNUAL_SAMPLE_LAYOUT"<<detail->minimumHeight()<<detail->height()<<detail->sizeHint().height()
                   <<strip->mapTo(detail,QPoint(0,strip->height())).y();
            QTRY_VERIFY(strip->mapTo(outer->viewport(),QPoint(0,strip->height())).y()<=outer->viewport()->height());
        } else QVERIFY2(result->mapTo(&window,QPoint(0,result->height())).y()<=window.height(),
            "calculated sample result must be visible in the 1360-pixel window");
        QVERIFY(workspace->ResultHtml().contains(QStringLiteral("#050f28"),Qt::CaseInsensitive));
        QVERIFY(copy->isEnabled()); QVERIFY(clear->isEnabled());
        copy->click();
        if(qEnvironmentVariableIsSet("SYY_NO_CLIPBOARD"))
            qWarning("Clipboard assertion skipped: Windows clipboard is unavailable in this desktop session.");
        else QCOMPARE(QApplication::clipboard()->text(),result->toPlainText());
        QString error;
        const QString exportPath=capture+"/u2-"+id+"-result.html";
        QVERIFY(workspace->SaveResult(exportPath,&error));
        QFile exported(exportPath); QVERIFY(exported.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromUtf8(exported.readAll()),workspace->ResultHtml());
        QVERIFY(saveCapture("u2-"+id+"-success-1360.png"));
        window.resize(1248,828); QTest::qWait(80);
        QVERIFY(saveCapture("u2-"+id+"-success-1248.png"));
        if(id=="annual-planning") {
            auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
            auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(form);
            qInfo()<<"ANNUAL_1248_GEOMETRY"<<result->height()<<result->document()->size().height()
                   <<outer->verticalScrollBar()->maximum()<<form->verticalScrollBar()->maximum()
                   <<result->verticalScrollBar()->maximum();
            QCOMPARE(outer->verticalScrollBar()->maximum(),0);
            QCOMPARE(form->verticalScrollBar()->maximum(),0);
            QCOMPARE(result->verticalScrollBar()->maximum(),0);
            auto links=workspace->findChild<QWidget*>("smartTaxAnnualLinks");QVERIFY(links);
            QVERIFY(links->mapTo(outer->viewport(),QPoint(0,links->height())).y()<=outer->viewport()->height());
        }
        window.resize(1360,860); QTest::qWait(80);
        auto gross=workspace->findChild<QLineEdit*>("smartTaxInput_gross"); QVERIFY(gross);
        clear->click(); QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(result->accessibleDescription().contains(QStringLiteral("结果已清空")));
        QVERIFY(!result->toHtml().contains(QStringLiteral("#103d6b"),Qt::CaseInsensitive));
        QCOMPARE(gross->text(),QString::number(values.value("gross").toDouble(),'f',2));
        calculate->click(); QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(!workspace->ResultHtml().isEmpty());
        gross->setText("123456.00");
        QVERIFY(workspace->ResultHtml().isEmpty()); QVERIFY(!copy->isEnabled());
        QVERIFY(result->accessibleDescription().contains(QStringLiteral("已失效")));
        QVERIFY(!result->toHtml().contains(QStringLiteral("#103d6b"),Qt::CaseInsensitive));
        QVERIFY(saveCapture("u2-"+id+"-stale-1360.png"));
        unit->setCurrentIndex(1);
        if(id=="invoice-uplift") {QCOMPARE(unit->currentIndex(),0);QCOMPARE(gross->text(),QString("123456.00"));}
        else QCOMPARE(gross->text(),QString("12.345600"));
        unit->setCurrentIndex(0); QCOMPARE(gross->text(),QString("123456.00"));
        QVERIFY(workspace->OpenScenario(id=="invoice-uplift"?"annual-planning":"invoice-uplift"));
        QVERIFY(workspace->OpenScenario(id));
        QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_gross")->text(),QString("123456.00"));
        window.resize(1120,720); QTRY_COMPARE(splitter->orientation(),Qt::Vertical); QTest::qWait(80);
        QVERIFY(saveCapture("u2-"+id+"-empty-1120.png"));
        QVERIFY(qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE") || window.grab().save(capture+"/u2-"+id+"-empty-1120.png"));
        window.resize(1360,860); QTRY_COMPARE(splitter->orientation(),Qt::Vertical); QTest::qWait(80);
    }
}

void SmartTaxTest::uiLifecycleAndCapture()
{
    const bool captureImages=!qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE");
    MainWindow window;
    QScreen* screen=QGuiApplication::primaryScreen(); QVERIFY(screen);
    qInfo().noquote() << "LIFECYCLE_DPI logical=" << screen->logicalDotsPerInch()
                      << "ratio=" << screen->devicePixelRatio()
                      << "fontHeight=" << window.fontMetrics().height()
                      << "available=" << screen->availableGeometry();
    QListWidget* nav=window.findChild<QListWidget*>("moduleList"); QVERIFY(nav); QCOMPARE(nav->count(),5);
    nav->setCurrentRow(ModuleRow(nav,"smart-tax")); window.show(); QTest::qWait(50);
    SmartTaxWorkspace* workspace=window.findChild<SmartTaxWorkspace*>(); QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("salary"));
    auto input=[&](QString id) -> QLineEdit* {
        auto salary=workspace->findChild<SalaryMeasurementPanel*>("salaryMeasurementPanel");
        if(salary && salary->isVisible())return qobject_cast<QLineEdit*>(salary->Inputs().value(id));
        if(auto activeForm=workspace->findChild<QWidget*>("smartTaxInputForm"))
            if(auto current=activeForm->findChild<QLineEdit*>("smartTaxInput_"+id))return current;
        for(auto edit:workspace->findChildren<QLineEdit*>("smartTaxInput_"+id))if(edit->isVisible())return edit;
        const auto hidden=workspace->findChildren<QLineEdit*>("smartTaxInput_"+id);
        if(hidden.size()==1)return hidden.first(); // unique optional field in the current extras dialog
        return nullptr;
    };
    workspace->findChild<QRadioButton*>("salaryIncomeMonthly")->click();
    QPushButton* calculate=workspace->findChild<QPushButton*>("primaryButton"); QVERIFY(calculate);
    QPushButton* save=workspace->findChild<QPushButton*>("smartTaxExport"); QVERIFY(save); QVERIFY(!save->isEnabled());
    QTemporaryDir exportDirectory; QVERIFY(exportDirectory.isValid());
    const QString exportPath=exportDirectory.filePath(QStringLiteral("智能算税.html"));
    QString exportError;
    QVERIFY(!workspace->SaveResult(exportPath,&exportError)); QVERIFY(!QFile::exists(exportPath));
    calculate->click(); QVERIFY(workspace->ResultHtml().isEmpty()); // blank is not zero
    input("salary")->setText("10000"); calculate->click(); QTRY_VERIFY(calculate->isEnabled());
    QVERIFY(save->isEnabled()); QVERIFY(workspace->ResultHtml().contains("3480.00"));
    QVERIFY(workspace->SaveResult(exportPath,&exportError));
    QFile exported(exportPath); QVERIFY(exported.open(QIODevice::ReadOnly));
    QCOMPARE(exported.readAll(),workspace->ResultHtml().toUtf8()); exported.close();
    QVERIFY(!workspace->SaveResult(exportDirectory.filePath("missing/fail.html"),&exportError));
    input("salary")->setText("12000"); QVERIFY(workspace->ResultHtml().isEmpty()); QVERIFY(!save->isEnabled());
    QVERIFY(!workspace->SaveResult(exportPath,&exportError));
    // Editing invalidates the new synchronous salary page's prior result.
    calculate->click(); input("salary")->setText("20000"); QTRY_VERIFY(calculate->isEnabled());
    QVERIFY(workspace->ResultHtml().isEmpty()); QVERIFY(!save->isEnabled());
    QComboBox* unit=workspace->findChild<QComboBox*>("smartTaxUnit"); unit->setCurrentIndex(1);
    QCOMPARE(input("salary")->text().toDouble(),2.0);
    calculate->click(); QTRY_VERIFY(calculate->isEnabled()); QVERIFY(save->isEnabled());
    QString wan=workspace->ResultHtml(); unit->setCurrentIndex(0); QCOMPARE(input("salary")->text().toDouble(),20000.0);
    calculate->click(); QTRY_VERIFY(calculate->isEnabled()); QVERIFY(save->isEnabled());
    QVERIFY(wan.contains("19080.00")); QVERIFY(workspace->ResultHtml().contains("19080.00"));
    input("salary")->setText("0.001"); unit->setCurrentIndex(1);
    QCOMPARE(unit->currentIndex(),0); QCOMPARE(input("salary")->text(),QString("0.001"));
    input("salary")->setText("<script>bad</script>"); calculate->click(); QVERIFY(workspace->ResultHtml().isEmpty());
    QTabBar* scenario=workspace->findChild<QTabBar*>("smartTaxScenario"); QVERIFY(scenario);
    QVERIFY(workspace->OpenScenario("salary-bonus"));
    input("salary")->setText("20000"); input("social")->setText("2000"); input("fund")->setText("1000");
    input("special")->setText("2000"); input("bonus")->setText("36000");
    calculate->click();input("salary")->setText("21000");QTRY_VERIFY(calculate->isEnabled());
    QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(!save->isEnabled());
    input("salary")->setText("20000");
    calculate->click(); QTRY_VERIFY(calculate->isEnabled()); QVERIFY(save->isEnabled());
    nav->setCurrentRow(ModuleRow(nav,"financial-statements")); nav->setCurrentRow(ModuleRow(nav,"smart-tax")); QVERIFY(save->isEnabled());
    const QString capture=QDir::current().filePath("capture"); QDir().mkpath(capture);
    window.resize(1360,860); QTest::qWait(50);
    if(captureImages)QVERIFY(window.grab().save(capture+"/smart-tax-1360.png"));
    window.resize(1120,720); QTest::qWait(50);
    if(captureImages)QVERIFY(window.grab().save(capture+"/smart-tax-1120.png"));
    QVERIFY(workspace->SaveResult(capture+"/smart-tax-example.html",&exportError));
    // Every registered scenario must have its inputs and produce a result from the visible form.
    for(const SmartTaxScenario& s : SmartTaxEngine::Scenarios()) {
        QVERIFY(workspace->OpenScenario(s.id)); SmartTaxRequest example=Example(s.id);
        if(PersonalInvoicePanel::Handles(s.id)) {
            auto panel=static_cast<PersonalInvoicePanel*>(workspace->findChild<QWidget*>("personalInvoicePanel"));QVERIFY(panel && panel->isVisible());
            const auto area=s.id.startsWith("personal-business")?PersonalInvoicePanel::Business:s.id=="labor-net"?PersonalInvoicePanel::Net:s.id=="labor-settlement"?PersonalInvoicePanel::Settlement:PersonalInvoicePanel::Payments;
            if(area==PersonalInvoicePanel::Business) {
                panel->findChild<QRadioButton*>(example.values.value("assessed")>0?"personalInvoiceAssessed":"personalInvoiceActual")->setChecked(true);
                panel->findChild<QLineEdit*>(QString("personalInvoiceInput_%1_amount").arg(int(area)))->setText(QString::number(example.values.value(s.id.endsWith("-net")?"net":"gross"),'f',2));
            }
            if(example.values.contains("region"))panel->findChild<QComboBox*>("personalInvoiceRegion")->setCurrentIndex(int(example.values["region"]));
            if(example.values.contains("surchargeFactor")) {auto combo=panel->findChild<QComboBox*>("personalInvoiceSurcharge");combo->setCurrentIndex(combo->findData(example.values["surchargeFactor"]));}
            for(auto it=example.values.begin();it!=example.values.end();++it)if(auto edit=panel->findChild<QLineEdit*>(QString("personalInvoiceInput_%1_%2").arg(int(area)).arg(it.key())))edit->setText(QString::number(it.value(),'f',2));
            panel->Calculate(area);QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
            const auto expected=SmartTaxEngine::Calculate(panel->Request(area));QVERIFY(expected.ok);
            const auto fullText=QTextDocumentFragment::fromHtml(workspace->ResultHtml()).toPlainText();
            QVERIFY(fullText.contains(QTextDocumentFragment::fromHtml(expected.detailHtml).toPlainText()));
            const QString path=capture+"/"+s.id+".html";QVERIFY(workspace->SaveResult(path,&exportError));
            QFile saved(path);QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
            for(auto edit:panel->findChildren<QLineEdit*>())if(edit->isVisible())QVERIFY(window.rect().contains(QRect(edit->mapTo(&window,QPoint()),edit->size())));
            continue;
        }
        if(IndividualTaxPanel::Handles(s.id)) {
            auto panel=static_cast<IndividualTaxPanel*>(workspace->findChild<QWidget*>("individualTaxPanel"));QVERIFY(panel && panel->isVisible());
            QVERIFY(!workspace->findChild<QPushButton*>("smartTaxBack")->isVisible());
            auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit && !unit->isVisible());QCOMPARE(unit->currentIndex(),0);
            int mode=0;while(mode<3 && IndividualTaxPanel::Id(mode)!=s.id)++mode;
            for(const auto& field:s.fields){QWidget* control=panel->Inputs(mode).value(field.id);
                if(field.id=="individual"){auto radio=panel->findChild<QRadioButton*>(example.values[field.id]==1?"individualBooksIndividual":"individualBooksOrdinary");QVERIFY(radio);radio->setChecked(true);control=radio;}
                else if(field.id=="deduct"){auto box=panel->findChild<QCheckBox*>("individualDeduct");QVERIFY(box);box->setChecked(example.values[field.id]==1);control=box;}
                else if(auto edit=qobject_cast<QLineEdit*>(control))edit->setText(QString::number(example.values[field.id],'f',2));
                else {auto combo=qobject_cast<QComboBox*>(control);QVERIFY(combo);const int value=combo->findData(example.values[field.id]);QVERIFY(value>=0);combo->setCurrentIndex(value);}
                QVERIFY(control && control->isVisible());QVERIFY(window.rect().contains(QRect(control->mapTo(&window,QPoint()),control->size())));
            }
            panel->Calculate(mode);QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
            const auto expected=SmartTaxEngine::Calculate(example);QVERIFY(expected.ok);
            for(const auto& row:expected.rows)QVERIFY(workspace->ResultHtml().contains(QString::number(row.value,'f',2)));
            QTest::qWait(30);auto output=panel->findChild<QTextBrowser*>("individualResult_"+s.id);QVERIFY(output && output->isVisible());
            QVERIFY(output->document()->size().height()<=output->viewport()->height());
            for(auto area:workspace->findChildren<QAbstractScrollArea*>())if(area->isVisible()){
                QCOMPARE(area->verticalScrollBar()->maximum(),0);QCOMPARE(area->horizontalScrollBar()->maximum(),0);}
            auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);QCOMPARE(outer->verticalScrollBar()->maximum(),0);QCOMPARE(outer->horizontalScrollBar()->maximum(),0);
            const QString savedPath=capture+"/"+s.id+".html";QVERIFY(workspace->SaveResult(savedPath,&exportError));
            QFile saved(savedPath);QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
            if(captureImages)QVERIFY(window.grab().save(capture+"/adaptive-"+s.id+"-1120.png"));
            qobject_cast<QLineEdit*>(panel->Inputs(mode).value("gross"))->setText("123456.00");QVERIFY(workspace->ResultHtml().isEmpty());
            QVERIFY(!workspace->SaveResult(capture+"/individual-stale.html",&exportError));
            continue;
        }
        if(s.id=="affiliation") {
            auto panel=static_cast<AffiliationPanel*>(workspace->findChild<QWidget*>("affiliationPanel"));
            QVERIFY(panel && panel->isVisible());
            window.resize(1248,828);QTest::qWait(80);
            QCOMPARE(workspace->findChild<QComboBox*>("smartTaxUnit")->currentIndex(),1);
            for(const auto& field:s.fields) {
                auto input=panel->Fields().value(field.id);QVERIFY(input && input->isVisible());
                if(auto edit=qobject_cast<QLineEdit*>(input))edit->setText(QString::number(
                    example.values[field.id]/(field.kind==SmartTaxField::Money?10000.0:1.0),'f',field.kind==SmartTaxField::Money?6:2));
                else if(auto combo=qobject_cast<QComboBox*>(input))combo->setCurrentIndex(combo->findData(example.values[field.id]));
                QVERIFY(window.rect().contains(QRect(input->mapTo(&window,QPoint()),input->size())));
            }
            panel->findChild<QPushButton*>("affiliationCalculate")->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
            const auto expected=SmartTaxEngine::Calculate(example);QVERIFY(expected.ok);
            QVERIFY(workspace->ResultHtml().contains(QStringLiteral("金额单位：万元")));
            QCOMPARE(panel->Result().rows.size(),expected.rows.size());
            for(int i=0;i<expected.rows.size();++i)QCOMPARE(panel->Result().rows[i].value,expected.rows[i].value);
            QVERIFY(workspace->SaveResult(capture+"/affiliation.html",&exportError));
            QFile saved(capture+"/affiliation.html");QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
            auto page=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(page);
            QCOMPARE(page->verticalScrollBar()->maximum(),0);QCOMPARE(page->horizontalScrollBar()->maximum(),0);
            panel->findChild<QLineEdit*>("affiliationInput_gross")->setText("-1");panel->Calculate();
            QTRY_VERIFY(panel->findChild<QPushButton*>("affiliationCalculate")->isEnabled());
            QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(!workspace->SaveResult(capture+"/affiliation-stale.html",&exportError));
            continue;
        }
        if(s.id=="loan-personal" || s.id=="loan-corporate") {
            auto panel=static_cast<LoanInterestPanel*>(workspace->findChild<QWidget*>("loanInterestPanel"));QVERIFY(panel && panel->isVisible());
            const int side=s.id=="loan-personal"?0:1;
            for(const auto& key:QStringList{"principal","unpaidCapital","months"}) {
                auto edit=panel->findChild<QLineEdit*>("loanInput_"+key);QVERIFY(edit);edit->setText(QString::number(example.values[key],'f',2));
            }
            auto rate=panel->findChild<QLineEdit*>(side==0?"loanInput_personalRate":"loanInput_corporateRate");QVERIFY(rate);rate->setText(QString::number(example.values["annualRate"]));
            panel->Calculate(side);QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
            QCOMPARE(panel->Request(side).unit,SmartTaxRequest::Yuan);
            QCOMPARE(panel->Result(side).detailHtml,SmartTaxEngine::Calculate(panel->Request(side)).detailHtml);
            QVERIFY(workspace->SaveResult(capture+"/"+s.id+".html",&exportError));
            QFile saved(capture+"/"+s.id+".html");QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
            for(auto edit:panel->findChildren<QLineEdit*>())if(edit->isVisible())QVERIFY(window.rect().contains(QRect(edit->mapTo(&window,QPoint()),edit->size())));
            QTRY_VERIFY(panel->ContentFits(side));
            for(QAbstractScrollArea* area:workspace->findChildren<QAbstractScrollArea*>())if(area->isVisible()) {
                QCOMPARE(area->verticalScrollBar()->maximum(),0);QCOMPARE(area->horizontalScrollBar()->maximum(),0);
            }
            continue;
        }
        if(TaxCost::Owns(s.id)) {
            auto panel=workspace->findChild<QWidget*>("taxCostPanel");QVERIFY(panel && panel->isVisible());
            const int index=s.id=="income-cost"?1:0;
            panel->findChild<QLineEdit*>("taxCostGross")->setText(QString::number(example.values["gross"],'f',2));
            for(const auto& pair:QList<QPair<QString,QString>>{{"outputRate","taxCostOutputRate"},{"inputRate","taxCostInputRate"}}) {
                auto combo=panel->findChild<QComboBox*>(pair.second);QVERIFY(combo && combo->isVisible());
                combo->setCurrentIndex(combo->findData(int(example.values[pair.first])));
            }
            panel->findChild<QLineEdit*>(index?"taxCostIncomeBurden":"taxCostVatBurden")->setText(QString::number(example.values["burden"]));
            if(index){const int type=example.values["incomeRate"]==25?0:example.values["incomeRate"]==15?1:2;panel->findChild<QRadioButton*>(QString("taxCostCompany_%1").arg(type))->click();}
            panel->findChild<QPushButton*>(QString("taxCostCalculate_%1").arg(index))->click();
            auto result=panel->findChild<QTextBrowser*>(QString("taxCostResult_%1").arg(index));QTRY_VERIFY(!result->toPlainText().isEmpty());
            panel->findChild<QPushButton*>(QString("taxCostFinish_%1").arg(index))->click();
            const auto expected=SmartTaxEngine::Calculate(example);QVERIFY(expected.ok);
            QCOMPARE(workspace->ResultHtml(),TaxCost::Html(TaxCost::Lines(s.id,expected)));
            QVERIFY(workspace->SaveResult(capture+"/"+s.id+".html",&exportError));QFile saved(capture+"/"+s.id+".html");QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
            for(auto area:panel->findChildren<QAbstractScrollArea*>()){QCOMPARE(area->verticalScrollBar()->maximum(),0);QCOMPARE(area->horizontalScrollBar()->maximum(),0);}
            auto page=window.findChild<QScrollArea*>("smartTaxScrollArea");QCOMPARE(page->verticalScrollBar()->maximum(),0);QCOMPARE(page->horizontalScrollBar()->maximum(),0);
            continue;
        }
        if(s.id=="salary") {
            auto panel=workspace->findChild<SalaryMeasurementPanel*>("salaryMeasurementPanel");QVERIFY(panel && panel->isVisible());
            panel->findChild<QRadioButton*>("salaryIncomeMonthly")->click();
            for(const auto& field:s.fields) {
                auto control=panel->Inputs().value(field.id);QVERIFY(control && control->isVisible());
                if(auto edit=qobject_cast<QLineEdit*>(control))edit->setText(QString::number(example.values[field.id],'f',2));
                else {
                    auto combo=qobject_cast<QComboBox*>(control);QVERIFY(combo);
                    const int value=combo->findData(int(example.values[field.id]));QVERIFY(value>=0);combo->setCurrentIndex(value);
                }
                QVERIFY(window.rect().contains(QRect(control->mapTo(&window,QPoint()),control->size())));
            }
            panel->findChild<QPushButton*>("salaryCalculateWage")->click();QVERIFY(!workspace->ResultHtml().isEmpty());
            QVERIFY(workspace->SaveResult(capture+"/salary.html",&exportError));
            QFile saved(capture+"/salary.html");QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
            auto page=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(page);
            QCOMPARE(page->verticalScrollBar()->maximum(),0);QCOMPARE(page->horizontalScrollBar()->maximum(),0);
            continue;
        }
        if(s.id=="invoice-general" || s.id=="invoice-small") {
            // Issue68 replaces the generic field grid with a shared invoice page.
            auto panel=static_cast<InvoiceTaxPanel*>(workspace->findChild<QWidget*>("invoiceTaxPanel"));
            QVERIFY(panel && panel->isVisible());const auto controls=panel->Inputs();
            for(const auto& field:s.fields) {
                auto control=controls.value(field.id);QVERIFY2(control,qPrintable(s.id+" input "+field.id));
                if(auto combo=qobject_cast<QComboBox*>(control)) {
                    for(int index=0;index<combo->count();++index){combo->setCurrentIndex(index);QTest::qWait(5);}
                    combo->setCurrentIndex(combo->findData(example.values[field.id]));
                } else qobject_cast<QLineEdit*>(control)->setText(QString::number(example.values[field.id],'f',2));
                if(control->isVisible())QVERIFY(panel->rect().contains(QRect(control->mapTo(panel,QPoint()),control->size())));
            }
            calculate->click();QTRY_VERIFY(calculate->isEnabled());QVERIFY(save->isEnabled());
            QTRY_VERIFY(!workspace->ResultHtml().isEmpty());panel->FitResult();
            auto result=panel->findChild<QTextBrowser*>("invoiceTaxResult");QVERIFY(result);
            QVERIFY(result->property("invoiceContentFits").toBool());QVERIFY(result->property("invoiceFontPixels").toInt()>=12);
            QCOMPARE(result->verticalScrollBar()->maximum(),0);QCOMPARE(result->horizontalScrollBar()->maximum(),0);
            auto page=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(page);
            QCOMPARE(page->verticalScrollBar()->maximum(),0);QCOMPARE(page->horizontalScrollBar()->maximum(),0);
            QVERIFY(workspace->ResultHtml().contains(QStringLiteral("缴分红个税")));
            const QString path=capture+"/"+s.id+".html";QVERIFY(workspace->SaveResult(path,&exportError));
            QFile file(path);QVERIFY(file.open(QIODevice::ReadOnly));QCOMPARE(file.readAll(),workspace->ResultHtml().toUtf8());
            auto gross=qobject_cast<QLineEdit*>(controls.value("gross"));gross->setText(QString::number(example.values["gross"]+0.01,'f',2));
            QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(!save->isEnabled());QVERIFY(!workspace->SaveResult(capture+"/"+s.id+"-stale.html",&exportError));
            if(captureImages)QVERIFY(window.grab().save(capture+"/adaptive-"+s.id+"-1120.png"));
            continue;
        }
        if(s.id=="procurement") {
            auto panel=workspace->findChild<QWidget*>("procurementPanel");QVERIFY(panel && panel->isVisible());
            QVERIFY(QMetaObject::invokeMethod(workspace,"Calculate",Qt::DirectConnection));
            QVERIFY(!workspace->ResultHtml().isEmpty());
            for(const char* name:{"procurementNoSaleTable","procurementSaleTable"}) {
                auto table=panel->findChild<QTableWidget*>(name);QVERIFY(table);
                QCOMPARE(table->columnCount(),9);QVERIFY(!table->item(table->rowCount()-1,2)->text().isEmpty());
                QTRY_COMPARE(table->verticalScrollBar()->maximum(),0);QTRY_COMPARE(table->horizontalScrollBar()->maximum(),0);
            }
            QVERIFY(workspace->SaveResult(capture+"/procurement.html",&exportError));
            QFile saved(capture+"/procurement.html");QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
            continue;
        }
        if(s.id=="vehicle-purchase" || s.id=="vehicle-sale") {
            auto panel=static_cast<VehicleTradePanel*>(workspace->findChild<QWidget*>("vehicleTradePanel"));
            QVERIFY(panel && panel->isVisible());
            const int side=s.id=="vehicle-sale"?1:0;
            for(const auto& field:s.fields)QVERIFY2(panel->Input(side,field.id),qPrintable(s.id+" input "+field.id));
            panel->SetRequest(side,example);
            QCOMPARE(panel->Request(side).unit,SmartTaxRequest::Yuan);
            panel->findChild<QPushButton*>("vehicleCalculate"+QString::number(side))->click();
            QTRY_VERIFY(panel->LastResult(side).ok);
            QVERIFY(!workspace->ResultHtml().isEmpty());
            QVERIFY(workspace->SaveResult(capture+"/"+s.id+".html",&exportError));
            QFile saved(capture+"/"+s.id+".html");QVERIFY(saved.open(QIODevice::ReadOnly));
            QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
            QTRY_VERIFY(panel->ResultsFit());
            auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
            QCOMPARE(outer->verticalScrollBar()->maximum(),0);QCOMPARE(outer->horizontalScrollBar()->maximum(),0);
            qobject_cast<QLineEdit*>(panel->Input(side,"gross"))->setText("345678.90");
            QVERIFY(!panel->LastResult(side).ok);
            QVERIFY(panel->Browser(side)->toPlainText().isEmpty());
            continue;
        }
        if(s.id=="monthly-payroll") {
            auto panel=workspace->findChild<MonthlyPayrollPanel*>();QVERIFY(panel && panel->isVisible());
            MonthlyEmployeePayroll::Input employee;employee.name=QStringLiteral("匿名员工甲");employee.amount=1000000;
            panel->SetInputs({employee});QVERIFY(panel->Calculate());QVERIFY(!workspace->ResultHtml().isEmpty());
            auto table=panel->findChild<QTableWidget*>("monthlyEmployeeTable");QCOMPARE(table->columnCount(),12);
            for(QAbstractScrollArea* area:workspace->findChildren<QAbstractScrollArea*>())if(area->isVisible()){
                QCOMPARE(area->verticalScrollBar()->maximum(),0);QCOMPARE(area->horizontalScrollBar()->maximum(),0);
            }
            auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QCOMPARE(outer->verticalScrollBar()->maximum(),0);QCOMPARE(outer->horizontalScrollBar()->maximum(),0);
            QVERIFY(workspace->SaveResult(capture+"/monthly-payroll.xlsx",&exportError));
            table->item(0,6)->setText("20000.00");QVERIFY(workspace->ResultHtml().isEmpty());
            QVERIFY(!workspace->SaveResult(capture+"/monthly-stale.xlsx",&exportError));
            if(captureImages)QVERIFY(window.grab().save(capture+"/adaptive-monthly-payroll-1120.png"));
            continue;
        }
        if(s.id=="capital-assessment") {
            auto host=workspace->findChild<QWidget*>("capitalAssessmentPanel");QVERIFY(host && host->isVisible());
            auto panel=static_cast<CapitalAssessmentPanel*>(host);
            QCOMPARE(panel->Kinds()->buttons().size(),16);
            for(int id=0;id<16;++id) {
                auto radio=panel->Kinds()->button(id);QVERIFY(radio && radio->isVisible());radio->click();
                QCOMPARE(panel->Kinds()->checkedId(),id);
                QVERIFY(panel->rect().contains(QRect(radio->mapTo(panel,QPoint()),radio->size())));
            }
            panel->SetKind(int(example.values["capitalKind"]));
            panel->Amount()->setText(QString::number(example.values["capitalValue"],'f',2));
            QVERIFY(panel->Amount()->isVisible());QVERIFY(panel->CalculateButton()->isVisible());
            panel->CalculateButton()->click();QTRY_VERIFY(panel->CalculateButton()->isEnabled());
            const auto expected=SmartTaxEngine::Calculate(example);QVERIFY(expected.ok);
            QVERIFY(workspace->ResultHtml().contains(expected.detailHtml));QVERIFY(save->isEnabled());
            auto result=panel->findChild<QTextBrowser*>("capitalAssessmentResult");QVERIFY(result && result->isVisible());
            QCOMPARE(result->property("capitalOriginalHtml").toString(),expected.detailHtml);
            const int start=expected.detailHtml.indexOf("'>")+2;
            const QString original=expected.detailHtml.mid(start,expected.detailHtml.size()-start-6);
            QCOMPARE(result->toPlainText().simplified(),QTextDocumentFragment::fromHtml(original).toPlainText().simplified());
            QVERIFY(result->document()->size().height()<=result->viewport()->height());
            QVERIFY(result->width()>workspace->width()*0.8);
            for(auto control:{static_cast<QWidget*>(panel->Amount()),static_cast<QWidget*>(panel->CalculateButton()),
                static_cast<QWidget*>(panel->ClearButton()),static_cast<QWidget*>(result),static_cast<QWidget*>(panel->MaterialButton())})
                QVERIFY(window.rect().contains(QRect(control->mapTo(&window,QPoint()),control->size())));
            auto page=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(page);
            for(auto area:{static_cast<QAbstractScrollArea*>(page),static_cast<QAbstractScrollArea*>(result)}) {
                QCOMPARE(area->verticalScrollBar()->maximum(),0);QCOMPARE(area->horizontalScrollBar()->maximum(),0);
            }
            QCOMPARE(unit->currentIndex(),0);QVERIFY(!unit->isVisible());
            QVERIFY(!workspace->findChild<QPushButton*>("smartTaxBack")->isVisible());
            QVERIFY(workspace->SaveResult(capture+"/capital-assessment.html",&exportError));
            QFile saved(capture+"/capital-assessment.html");QVERIFY(saved.open(QIODevice::ReadOnly));
            QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
            if(captureImages)QVERIFY(window.grab().save(capture+"/adaptive-capital-assessment-1120.png"));
            continue;
        }
        if(s.id=="capital-reduction") {
            auto panel=workspace->findChild<CapitalReductionPanel*>("capitalReductionPanel");QVERIFY(panel && panel->isVisible());
            auto recordsTable=panel->findChild<QTableWidget*>("reductionTable");QVERIFY(recordsTable);QCOMPARE(recordsTable->columnCount(),10);
            QCOMPARE(recordsTable->verticalScrollBarPolicy(),Qt::ScrollBarAsNeeded);
            QVERIFY(workspace->findChild<QPushButton*>("smartTaxBack")->isHidden());
            QVERIFY(workspace->findChild<QComboBox*>("smartTaxUnit")->isHidden());
            panel->SetRecords(example.records,{QStringLiteral("匿名股东甲"),QStringLiteral("匿名股东乙")});
            panel->findChild<QRadioButton*>("reductionUnequal")->click();
            QVERIFY(panel->findChild<QRadioButton*>("reductionUnequal")->isChecked());
            QCOMPARE(int(panel->Request().unit),int(SmartTaxRequest::Yuan));
            QVERIFY(panel->Calculate());QTRY_VERIFY(!panel->Busy());
            QVERIFY(workspace->ResultHtml().contains(QStringLiteral("匿名股东甲")));
            QVERIFY(!workspace->ResultHtml().isEmpty());
            QVERIFY(workspace->SaveResult(capture+"/capital-reduction.html",&exportError));
            QFile saved(capture+"/capital-reduction.html");QVERIFY(saved.open(QIODevice::ReadOnly));
            QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
            auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
            QCOMPARE(outer->verticalScrollBar()->maximum(),0);QCOMPARE(outer->horizontalScrollBar()->maximum(),0);
            continue;
        }
        // Exercise each conditional branch before calculation, including expansion and collapse.
        auto fieldsFit=[&](){
            auto formScroll=workspace->findChild<QScrollArea*>("smartTaxFormScroll");
            const int top=calculate->mapTo(workspace,QPoint()).y();
            if(s.id=="individual-company") {
                auto panel=workspace->findChild<QWidget*>("individualCompanyPanel");
                if(!panel || !panel->isVisible() || !formScroll || !formScroll->isHidden())return false;
                for(auto control:panel->findChildren<QWidget*>())
                    if(control->isVisible() && (qobject_cast<QLineEdit*>(control) ||
                        qobject_cast<QComboBox*>(control) || qobject_cast<QRadioButton*>(control)))
                        if(control->mapTo(workspace,QPoint(0,control->height())).y()>top)return false;
                return true;
            }
            if(s.id=="vat-sales" || s.id=="vat-credit" || s.id=="equity-structure") {
                auto fieldCell=workspace->findChild<QWidget*>("smartTaxField_targetType");
                return formScroll && formScroll->verticalScrollBar()->maximum()==0 &&
                    (s.id!="equity-structure" || (fieldCell &&
                        fieldCell->mapTo(workspace,QPoint(0,fieldCell->height())).y()<=top));
            }
            if(s.id=="multi-source-income") {
                auto fields=workspace->findChild<QWidget*>("smartTaxMultiSourceFields");
                return formScroll && fields &&
                    fields->mapTo(workspace,QPoint(0,fields->height())).y()<=top &&
                    formScroll->verticalScrollBar()->maximum()==0;
            }
            return formScroll && formScroll->viewport()->mapTo(workspace,
                QPoint(0,formScroll->viewport()->height())).y()<=top;
        };
        for(const auto& field:s.fields) if(auto combo=qobject_cast<QComboBox*>(ActiveScenarioInput(workspace,field.id))) {
            const double original=combo->currentData().toDouble();
            for(int index=0;index<combo->count();++index) {
                combo->setCurrentIndex(index); QTest::qWait(5);
                QTRY_VERIFY2(fieldsFit(),qPrintable(s.id+" conditional fields overlap actions: "+field.id));
            }
            combo->setCurrentIndex(combo->findData(original));
        }
        for(const SmartTaxField& f : s.fields) {
            QWidget* field=ActiveScenarioInput(workspace,f.id); QVERIFY2(field,qPrintable(s.id+" input "+f.id));
            if(QLineEdit* edit=qobject_cast<QLineEdit*>(field)) edit->setText(QString::number(example.values[f.id],f.kind==SmartTaxField::Money?'f':'g',f.kind==SmartTaxField::Money?2:12));
        }
        if(s.id=="people-planning")workspace->findChild<QPushButton*>("smartTaxAddRecord")->click();
        if(s.id=="batch-planning") {
            workspace->findChild<QPushButton*>("smartTaxAddRecord")->click();
            auto table=workspace->findChild<QTableWidget*>("smartTaxRecords");
            for(int col=0;col<s.recordColumns.size();++col)table->item(0,col)->setText(QString::number(example.records.first().value(s.recordColumns[col].id),'f',2));
        }
        if(s.id=="equity-structure") {
            QTableWidget* table=workspace->findChild<QTableWidget*>("smartTaxShareholders"); QVERIFY(table);
            auto addOwner=workspace->findChild<QPushButton*>("smartTaxAddShareholder");QVERIFY(addOwner);
            addOwner->click();addOwner->click();
            qobject_cast<QLineEdit*>(table->cellWidget(0,1))->setText("60");
            qobject_cast<QLineEdit*>(table->cellWidget(1,1))->setText("40");
            auto confirmed=workspace->findChild<QCheckBox*>("smartTaxOwnershipConfirmed");QVERIFY(confirmed);confirmed->setChecked(true);
        }
        if(s.id=="annual-planning") {
            ConfirmAnnualSocial(workspace,1);
            workspace->findChild<QLineEdit*>("smartTaxInput_fund")->setText("500.00");
        }
        calculate->click(); QTRY_VERIFY(calculate->isEnabled()); QVERIFY2(save->isEnabled(),qPrintable(s.id));
        QScrollArea* page=qobject_cast<QScrollArea*>(workspace->parentWidget()->parentWidget());
        QVERIFY(page);
        qInfo().noquote()<<"WIDTH_GEOMETRY"<<s.id<<"workspace="<<workspace->width()
            <<"viewport="<<page->viewport()->width()<<"minimum="<<workspace->minimumWidth()
            <<"window="<<window.width();
        QTRY_VERIFY2(workspace->width()<=page->viewport()->width(),qPrintable(s.id+" horizontal clipping"));
        QTest::qWait(100);
        auto inputForm=workspace->findChild<QWidget*>("smartTaxInputForm"); QVERIFY(inputForm);
        auto modeCards=workspace->findChild<QWidget*>("smartTaxModeCards"); QVERIFY(modeCards);
        auto paymentHost=workspace->findChild<QWidget*>("smartTaxIntermediaryPayment"); QVERIFY(paymentHost);
        auto individualPanel=s.id=="individual-company"?workspace->findChild<QWidget*>("individualCompanyPanel"):nullptr;
        auto contained=[&](QWidget* child){
            QWidget* parent=individualPanel && individualPanel->isAncestorOf(child)?individualPanel:
                inputForm->isAncestorOf(child)?inputForm:
                modeCards->isAncestorOf(child)?modeCards:
                paymentHost->isAncestorOf(child)?paymentHost:nullptr;
            return parent && parent->rect().contains(QRect(child->mapTo(parent,QPoint()),child->size()));
        };
        for(const auto& field:s.fields) {
            if(s.id=="individual-company") {
                QVERIFY(individualPanel && individualPanel->isVisible());
                auto control=individualPanel->findChild<QWidget*>("smartTaxInput_"+field.id);QVERIFY(control);
                if(field.id=="individualSocial" || field.id=="companySalary") {
                    auto combo=qobject_cast<QComboBox*>(control);QVERIFY(combo && combo->isHidden());
                    for(int choice=0;choice<3;++choice) {
                        auto radio=individualPanel->findChild<QRadioButton*>("individualCompanyOption_"+field.id+QString::number(choice));
                        QVERIFY(radio && radio->isVisible());QVERIFY(contained(radio));
                        QCOMPARE(radio->isChecked(),combo->currentData().toInt()==choice);
                    }
                } else {QVERIFY(control->isVisible());QVERIFY(contained(control));}
                continue;
            }
            if(s.id=="multi-source-income") {
                auto fields=workspace->findChild<QWidget*>("smartTaxMultiSourceFields");QVERIFY(fields && fields->isVisible());
                auto control=fields->findChild<QWidget*>("smartTaxInput_"+field.id);QVERIFY2(control,qPrintable(field.id));
                if(control->isVisible())QTRY_VERIFY2(contained(control),qPrintable(s.id+" clipped input "+field.id));
                continue;
            }
            auto cell=workspace->findChild<QWidget*>("smartTaxField_"+field.id); QVERIFY(cell);
            if(cell->isVisible()) QTRY_VERIFY2(contained(cell),qPrintable(s.id+" clipped field "+field.id));
        }
        for(const char* name:{"smartTaxShareholders","smartTaxRecords","smartTaxAddShareholder","smartTaxRemoveShareholder","smartTaxAddRecord","smartTaxImport"})
            if(auto widget=workspace->findChild<QWidget*>(name)) if(widget->isVisible()) QTRY_VERIFY2(contained(widget),qPrintable(s.id+" clipped control "+name));
        QVERIFY2(!inputForm->findChild<QScrollArea*>(),qPrintable(s.id+" nested parameter scrolling"));
        auto formScroll=workspace->findChild<QScrollArea*>("smartTaxFormScroll"); QVERIFY(formScroll);
        if(s.id=="individual-company") {
            QVERIFY(formScroll->isHidden());QVERIFY2(fieldsFit(),"individual-company inputs overlap actions");
            QVERIFY(unit->isHidden());QCOMPARE(unit->currentIndex(),0);
            QVERIFY(!workspace->findChild<QPushButton*>("smartTaxOpenReport")->isVisible());
        } else if(s.id=="vat-sales" || s.id=="vat-credit") {
            QVERIFY2(formScroll->verticalScrollBar()->maximum()==0,qPrintable(s.id+" dual panel scrolls"));
        } else if(s.id=="multi-source-income" || s.id=="equity-structure") {
            auto fields=workspace->findChild<QWidget*>(s.id=="equity-structure"?
                "smartTaxEquityFrame":"smartTaxMultiSourceFields"); QVERIFY(fields);
            QVERIFY2(fields->mapTo(workspace,QPoint(0,fields->height())).y()<=calculate->mapTo(workspace,QPoint()).y(),
                qPrintable(s.id+" fields overlap actions"));
        } else QVERIFY2(formScroll->mapTo(workspace,QPoint(0,formScroll->height())).y()<calculate->mapTo(workspace,QPoint()).y(),qPrintable(s.id+" form viewport overlaps actions"));
        qInfo().noquote() << "SCENARIO_VIEWPORT" << s.id
                          << "outer=" << page->verticalScrollBar()->maximum()
                          << "fields=" << formScroll->verticalScrollBar()->maximum();
        for(QAbstractScrollArea* area:workspace->findChildren<QAbstractScrollArea*>()) if(area->isVisible()) {
            const QString overflow=QStringLiteral("%1 %2 vertical=%3 horizontal=%4")
                .arg(s.id,area->objectName())
                .arg(area->verticalScrollBar()->maximum())
                .arg(area->horizontalScrollBar()->maximum());
            QVERIFY2(area->verticalScrollBar()->maximum()==0,qPrintable(overflow));
            QVERIFY2(area->horizontalScrollBar()->maximum()==0,qPrintable(overflow));
        }
        if(s.id=="boss-income") {
            auto full=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(full);
            QCOMPARE(full->verticalScrollBar()->maximum(),0);
            QVERIFY(full->document()->size().height()<=full->viewport()->height());
            QVERIFY(full->toPlainText().contains(QStringLiteral("最后整体缴税")));
        }
        QCOMPARE(page->verticalScrollBar()->maximum(),0);
        QCOMPARE(formScroll->verticalScrollBar()->maximum(),0);
        if(s.id=="equity-structure") qInfo().noquote() << "EQUITY_GEOMETRY"
            << "viewport=" << formScroll->viewport()->size()
            << "contents=" << formScroll->widget()->size()
            << "form=" << inputForm->size()
            << "result=" << workspace->findChild<QTextBrowser*>("smartTaxResult")->size();
        auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");
        if(s.id=="invoice-uplift" || s.id=="annual-planning")
            QVERIFY2(result->width()>=inputForm->width()-2,qPrintable(s.id+" result narrower than form"));
        else if(s.id=="intermediary" || s.id=="income-forms")
            QVERIFY2(modeCards->width()>workspace->width()*0.8,qPrintable(s.id+" result cards not full width"));
        else if(s.id=="vat-sales" || s.id=="vat-credit")
            QVERIFY2(result->width()>=780 && result->width()<=810,
                qPrintable(s.id+" result does not match the recording's two blue output frames"));
        else QVERIFY2(result->width()>workspace->width()*0.8,qPrintable(s.id+" result not full width"));
        page->verticalScrollBar()->setValue(0); QTest::qWait(30);
        if(captureImages)QVERIFY(window.grab().save(capture+"/adaptive-"+s.id+"-1120.png"));
        QVERIFY(workspace->SaveResult(capture+"/"+s.id+".html",&exportError));
        if(s.id=="equity-structure" || s.id=="company-closure" || s.id=="procurement" || s.id=="income-forms" || s.id=="internet-labor" || s.id=="business-entity") {
            QTest::qWait(30);
            if(captureImages)QVERIFY(window.grab().save(capture+"/"+s.id+"-1120.png"));
            QVERIFY(workspace->SaveResult(capture+"/"+s.id+".html",&exportError));
            QPushButton* open=workspace->findChild<QPushButton*>("smartTaxOpenReport"); QVERIFY(open && open->isEnabled());
        }
        if(s.id=="property-rental") {
            QTest::qWait(20);
            if(captureImages)QVERIFY(window.grab().save(capture+"/property-rental-1120-top.png"));
            QScrollArea* scroll=qobject_cast<QScrollArea*>(workspace->parentWidget()->parentWidget());
            QVERIFY(scroll); scroll->ensureWidgetVisible(save,0,20); QTest::qWait(20);
            if(captureImages)QVERIFY(window.grab().save(capture+"/property-rental-1120-bottom.png"));
        }
    }
    QVERIFY(workspace->OpenScenario("monthly-payroll"));
    auto monthlyPage=workspace->findChild<MonthlyPayrollPanel*>();QVERIFY(monthlyPage);
    QList<MonthlyEmployeePayroll::Input> employees;
    for(int row=0;row<100;++row){MonthlyEmployeePayroll::Input employee;employee.name=QString("Anonymous %1").arg(row+1);employee.amount=1000000;employees<<employee;}
    monthlyPage->SetInputs(employees);QCOMPARE(monthlyPage->EmployeeCount(),100);
    auto paged=monthlyPage->findChild<QTableWidget*>("monthlyEmployeeTable");QVERIFY(paged);
    QCOMPARE(paged->verticalScrollBar()->maximum(),0);
    QCOMPARE(paged->horizontalScrollBar()->maximum(),0);
    auto nextPage=monthlyPage->findChild<QPushButton*>("monthlyNext");QVERIFY(nextPage && nextPage->isVisible());nextPage->click();
    auto previousPage=monthlyPage->findChild<QPushButton*>("monthlyPrevious");QVERIFY(previousPage && previousPage->isVisible());previousPage->click();
    QCOMPARE(paged->item(0,0)->text(),QString("Anonymous 1"));QCOMPARE(monthlyPage->EmployeeCount(),100);
    QVERIFY(workspace->OpenScenario("capital-reduction"));
    auto reduction=workspace->findChild<CapitalReductionPanel*>("capitalReductionPanel");QVERIFY(reduction);
    QTableWidget* records=reduction->findChild<QTableWidget*>("reductionTable");QVERIFY(records);
    QList<QMap<QString,double>> capitalRecords;QMap<QString,double> capitalRecord;
    capitalRecord["ownerType"]=0;capitalRecord["investment"]=600000;capitalRecord["paid"]=500000;
    capitalRecord["reduction"]=150000.01;capitalRecord["received"]=150000.01;capitalRecords<<capitalRecord<<capitalRecord;
    reduction->SetRecords(capitalRecords,{QStringLiteral("匿名甲"),QStringLiteral("匿名乙")});
    reduction->findChild<QRadioButton*>("reductionUnequal")->click();
    QCOMPARE(int(reduction->Request().unit),int(SmartTaxRequest::Yuan));
    QVERIFY(reduction->Calculate());QTRY_VERIFY(!reduction->Busy());
    QVERIFY(workspace->ResultHtml().contains("150000.01"));
    QString staleError;QVERIFY(workspace->SaveResult(exportPath,&staleError));
    reduction->findChild<QLineEdit*>("reductionRetainedProfit")->setText("100001.00");
    QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(!workspace->SaveResult(exportPath,&staleError));
    QVERIFY(workspace->OpenScenario("invoice-uplift"));
    // The sample restores its own in-session unit and draft from the earlier visit.
    QCOMPARE(unit->currentIndex(),0);QVERIFY(input("gross"));QCOMPARE(input("gross")->text().toDouble(),100000.0);
    QVERIFY(workspace->OpenScenario("intermediary"));QVERIFY(input("assessedRate"));QCOMPARE(input("assessedRate")->text().toDouble(),1.5);
    QVERIFY(workspace->OpenScenario("allocation")); input("gross")->setText("10000000"); input("deductions")->setText("60000");
    calculate->click(); QVERIFY(workspace->OpenScenario("bonus")); QTRY_VERIFY(calculate->isEnabled());
    QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->OpenScenario("monthly-payroll"));
    QVERIFY(workspace->OpenScenario("capital-reduction"));
    QCOMPARE(reduction->ShareholderCount(),2);QVERIFY(reduction->findChild<QRadioButton*>("reductionUnequal")->isChecked());
    QCOMPARE(int(reduction->Request().unit),int(SmartTaxRequest::Yuan));QVERIFY(workspace->ResultHtml().isEmpty());
}

void SmartTaxTest::reportSourceOracle()
{
    const QByteArray oraclePath=qgetenv("SYY_REPORT_ORACLE_PATH");
    QFile input(QFINDTESTDATA("smart-tax-reports/cases.json"));
    QFile baseline(oraclePath.isEmpty()?QFINDTESTDATA("smart-tax-reports/oracle.json"):QString::fromLocal8Bit(oraclePath));
    QVERIFY(input.open(QIODevice::ReadOnly)); QVERIFY(baseline.open(QIODevice::ReadOnly));
    const QJsonArray cases=QJsonDocument::fromJson(input.readAll()).array(), oracle=QJsonDocument::fromJson(baseline.readAll()).array();
    QCOMPARE(cases.size(),oracle.size()); QCOMPARE(cases.size(),269);
    const QString output=QDir::current().filePath("report-oracle-output"); QVERIFY(QDir().mkpath(output));
    auto hash=[](QString text) { return QString::fromLatin1(QCryptographicHash::hash(text.trimmed().toUtf8(),QCryptographicHash::Sha256).toHex()); };
    const char* keys[]={"cash","receivables","inventory","fixedAssets","intangibles","otherReceivables","shortLoans","longLoans",
        "payables","payroll","taxPayable","otherPayables","capital","capitalReserve","surplusReserve","retainedProfit","totalAssets","totalLiabilities"};
    for(int n=0;n<cases.size();++n) {
        const QJsonObject c=cases[n].toObject(), expected=oracle[n].toObject(); const QString id=c["id"].toString();
        QString charts,body,error; bool ok=false; SmartTaxRequest request;
        if(c["kind"]=="equity") {
            request=Example("equity-structure"); request.shareholders.clear(); request.values["targetType"]=c["companyRules"].toBool()?0:1;
            vector<COLLIDES_IMAGE_INFO> owners; vector<int> indices;
            for(const QJsonValue& value:c["owners"].toArray()) {
                const QJsonObject o=value.toObject(); COLLIDES_IMAGE_INFO item;
                item.eGDType=static_cast<ENUM_GD_TYPE>(o["type"].toInt()); item.dbl=o["share"].toDouble(); item.bGP=o["gp"].toBool();
                item.nIndex=owners.size(); indices.push_back(owners.size()); owners.push_back(item);
                SmartTaxRequest::Shareholder owner; owner.type=item.eGDType; owner.share=item.dbl; owner.generalPartner=item.bGP; request.shareholders<<owner;
            }
            HistoricalEquitySource source; ok=source.GenerateReport(owners,indices,c["companyRules"].toBool(),charts,body,error);
        } else {
            request=Example("company-closure"); QJsonArray values=c["balances"].toArray(); double b[18];
            for(int i=0;i<18;++i) { b[i]=values[i].toDouble(); request.values[keys[i]]=b[i]; }
            request.values["taxpayer"]=c["taxpayer"].toInt(); request.values["enterprise"]=c["enterprise"].toInt(); request.values["region"]=c["region"].toInt();
            HistoricalClosureSource source;
            ok=source.GenerateReport(b[0],b[1],b[2],b[3],b[4],b[5],b[6],b[7],b[8],b[9],b[10],b[11],b[12],b[13],b[14],b[15],b[16],b[17],
                static_cast<ENUM_CWBB_QYLX>(c["taxpayer"].toInt()),static_cast<ENUM_CWBB_QYSX>(c["enterprise"].toInt()),
                static_cast<ENUM_CWBB_DQ>(c["region"].toInt()),charts,body,error);
        }
        QVERIFY2(ok,qPrintable(id+": "+error));
        QString normalized=charts; normalized.replace(QRegularExpression("#[0-9a-fA-F]{6}"),"#RANDOM");
        QVERIFY2(hash(normalized)==expected["chartsSha256"].toString(),qPrintable(id+" chart notation differs"));
        if(hash(body)!=expected["templateSha256"].toString()) {
            QFile mismatch(output+"/"+id+"-actual-template.html");
            QVERIFY(mismatch.open(QIODevice::WriteOnly));mismatch.write(body.toUtf8());
        }
        QVERIFY2(hash(body)==expected["templateSha256"].toString(),qPrintable(id+" template differs"));
        QFile schema(":/historical/historical-chart-schema.json"); QVERIFY(schema.open(QIODevice::ReadOnly));
        QList<HistoricalChart> compiled; QMap<QString,QString> fragments; QString expanded;
        QVERIFY2(HistoricalChartCompiler::Compile(charts,schema.readAll(),compiled,fragments,error),qPrintable(id+": "+error));
        QVERIFY2(HistoricalHtmlRenderer::ExpandTemplate(body,fragments,expanded,error),qPrintable(id+": "+error));
        QJsonArray options; for(const HistoricalChart& chart:compiled) options<<QJsonObject::fromVariantMap(chart.option);
        QFile evidence(output+"/"+id+".json"); QVERIFY(evidence.open(QIODevice::WriteOnly));
        evidence.write(QJsonDocument(QJsonObject{{"id",id},{"options",options},{"expandedTemplate",expanded}}).toJson(QJsonDocument::Compact));
        if(c["kind"]=="equity" || (request.values["totalAssets"]>0 && request.values["totalLiabilities"]>0)) {
            const SmartTaxResult result=SmartTaxEngine::Calculate(request); QVERIFY2(result.ok,qPrintable(id+": "+result.error));
            QVERIFY(!result.reportHtml.isEmpty());
            QFile report(output+"/"+id+".html"); QVERIFY(report.open(QIODevice::WriteOnly)); report.write(result.reportHtml.toUtf8());
        }
    }
    qInfo("Compared 269 independently generated equity/closure report templates and chart programs");
}

void SmartTaxTest::historicalIntegerTruncation()
{
    // Independently captured original output: 10 * binary64(0.6) truncates to 5
    // before the leading-digit helper. Do not replace this with decimal rounding.
    using HistoricalSmartTaxSupport::transformNumber1dot1;
    QCOMPARE(transformNumber1dot1(9,0.6),5);
    QCOMPARE(transformNumber1dot1(10,0.6),5);
    QCOMPARE(transformNumber1dot1(11,0.6),6);
    QCOMPARE(transformNumber1dot1(0,0.6),0);
    QCOMPARE(transformNumber1dot1(-1,0.6),0);
    SmartTaxRequest request=Example("company-closure");request.values["taxPayable"]=9000;
    const auto result=SmartTaxEngine::Calculate(request);QVERIFY(result.ok);
    QVERIFY(result.reportHtml.contains(QStringLiteral("企业所得税2,600.00元、附加税费1,400.00元")));
}

void SmartTaxTest::reportValidation()
{
    SmartTaxRequest r=Example("equity-structure");
    r.shareholders[0].share=33.33; r.shareholders[1].share=66.67; QVERIFY(SmartTaxEngine::Calculate(r).ok);
    r.shareholders[0].share=33.331; QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r.shareholders[0].share=0; QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r.shareholders[0].share=std::numeric_limits<double>::quiet_NaN(); QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r=Example("equity-structure"); r.shareholders[0].type=4; QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r=Example("equity-structure"); r.shareholders.clear(); QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r=Example("equity-structure"); r.values["targetType"]=1;
    QVERIFY(!SmartTaxEngine::Calculate(r).notes.isEmpty());
    r.shareholders[0].generalPartner=true; QVERIFY(SmartTaxEngine::Calculate(r).ok);
    r=Example("company-closure"); r.values["totalLiabilities"]=0; QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r=Example("company-closure"); r.values["cash"]=-0.01; QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r=Example("company-closure"); r.values["cash"]=10000000.01; QVERIFY(SmartTaxEngine::Calculate(r).ok);
    r=Example("company-closure"); r.values["cash"]=1000000000; QVERIFY(SmartTaxEngine::Calculate(r).ok);
    r=Example("company-closure"); r.values["cash"]=1000000000.01; QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r=Example("company-closure"); r.values["receivables"]=-10; QVERIFY(SmartTaxEngine::Calculate(r).ok);
}

void SmartTaxTest::bossIncomeEmptyLifecycle()
{
    for(const QSize& size:{QSize(1248,828),QSize(1360,860)}) {
        MainWindow window;window.resize(size);
        auto navigation=window.findChild<QListWidget*>("moduleList");QVERIFY(navigation);
        navigation->setCurrentRow(ModuleRow(navigation,"smart-tax"));
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        auto page=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(page);
        auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(form);
        const auto verifyFields=[&]() {
            for(const char* id:{"profit","people","social","fund","special"}) {
                auto edit=workspace->findChild<QLineEdit*>("smartTaxInput_"+QString::fromLatin1(id));QVERIFY(edit && edit->isVisible());
                const QRect field(edit->mapTo(form->viewport(),QPoint()),edit->size());
                QVERIFY2(form->viewport()->rect().contains(field),qPrintable(QString::fromLatin1(id)+
                    QString(" clipped: field=%1,%2 %3x%4 viewport=%5x%6")
                    .arg(field.x()).arg(field.y()).arg(field.width()).arg(field.height())
                    .arg(form->viewport()->width()).arg(form->viewport()->height())));
            }
            QCOMPARE(page->verticalScrollBar()->maximum(),0);
            QCOMPARE(page->horizontalScrollBar()->maximum(),0);
            QCOMPARE(form->verticalScrollBar()->maximum(),0);
            QCOMPARE(form->horizontalScrollBar()->maximum(),0);
            for(int index=0;index<4;++index) {
                auto link=workspace->findChild<QPushButton*>("bossIncomeArticle_"+QString::number(index));
                QVERIFY(link && link->isVisible());
                QVERIFY(page->viewport()->rect().contains(QRect(link->mapTo(page->viewport(),QPoint()),link->size())));
            }
        };
        QVERIFY(workspace->OpenScenario("boss-income"));window.show();QTest::qWait(80);verifyFields();
        for(const char* previous:{"salary","annual-planning","bonus-planning","batch-planning"}) {
            QVERIFY(workspace->OpenScenario(previous));QTest::qWait(20);
            auto tabs=workspace->findChild<QTabBar*>("smartTaxScenario");QVERIFY(tabs);
            int boss=-1;for(int index=0;index<tabs->count();++index)if(tabs->tabData(index).toString()=="boss-income")boss=index;
            QVERIFY(boss>=0);QTest::mouseClick(tabs,Qt::LeftButton,Qt::NoModifier,tabs->tabRect(boss).center());
            QTest::qWait(80);verifyFields();
        }
        workspace->ShowHome();QTest::qWait(20);
        auto category=workspace->findChild<QPushButton*>("smartTaxCategory_salary");QVERIFY(category && category->isVisible());
        category->click();QTest::qWait(80);verifyFields();
        auto input=[&](const char* id){return workspace->findChild<QLineEdit*>("smartTaxInput_"+QString::fromLatin1(id));};
        input("profit")->setText("3004000");input("people")->setText("9");
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
        auto clear=workspace->findChild<QPushButton*>("smartTaxClearResult");QVERIFY(clear);
        calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled() && !workspace->ResultHtml().isEmpty(),60000);
        auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result);
        QVERIFY(!result->toPlainText().contains(QStringLiteral("原版计算过程与说明")));
        QVERIFY(result->toPlainText().contains("2735970.00"));
        verifyFields();clear->click();QTest::qWait(80);verifyFields();
        QVERIFY(workspace->ResultHtml().isEmpty());QCOMPARE(input("fund")->text(),QString("500.00"));
        QCOMPARE(input("special")->text(),QString("2000.00"));
        // A queued boss geometry update must not apply to the next scenario.
        QVERIFY(workspace->OpenScenario("salary"));QVERIFY(workspace->OpenScenario("boss-income"));
        QVERIFY(workspace->OpenScenario("salary"));QTest::qWait(80);
        QVERIFY(workspace->findChild<QLabel*>("bossIncomeElapsed")->isHidden());
        QCOMPARE(form->verticalScrollBarPolicy(),Qt::ScrollBarAsNeeded);
        QCOMPARE(workspace->minimumHeight(),0);
        QVERIFY(workspace->OpenScenario("boss-income"));QTest::qWait(80);verifyFields();
    }
}

void SmartTaxTest::bossIncomeWorkflow()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("boss-income"));
    auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    auto clear=workspace->findChild<QPushButton*>("smartTaxClearResult");QVERIFY(clear);
    auto elapsed=workspace->findChild<QLabel*>("bossIncomeElapsed");QVERIFY(elapsed);
    auto input=[workspace](const char* id){return workspace->findChild<QLineEdit*>("smartTaxInput_"+QString::fromLatin1(id));};
    QScrollArea* page=qobject_cast<QScrollArea*>(workspace->parentWidget()->parentWidget());QVERIFY(page);
    const bool capture=qEnvironmentVariableIntValue("SYY_BOSS_CAPTURE");
    if(capture)QDir().mkpath("capture");
    const QList<QSize> sizes={QSize(1248,828),QSize(1360,860)};
    for(const QSize& size:sizes) {
        window.resize(size);QTest::qWait(40);
        const int x=input("profit")->mapTo(workspace,QPoint()).x();
        int previous=-1;
        for(const char* id:{"people","social","fund","special"}) {
            QLineEdit* edit=input(id);QVERIFY(edit);
            auto help=workspace->findChild<QToolButton*>("smartTaxFieldHelp_"+QString::fromLatin1(id));
            QVERIFY(!help);
            QCOMPARE(edit->mapTo(workspace,QPoint()).x(),x);
            QVERIFY(edit->width()>400);
            const int top=edit->mapTo(workspace,QPoint()).y();QVERIFY(top>previous);previous=top;
        }
        auto formScroll=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(formScroll);
        QCOMPARE(formScroll->verticalScrollBar()->maximum(),0);
        QVERIFY(result->toPlainText().isEmpty());
        QTRY_COMPARE(page->verticalScrollBar()->maximum(),0);
        if(capture)QVERIFY(window.grab().save(QString("capture/boss-single-screen-empty-%1.png").arg(size.width())));
    }
    const QStringList ids={"article-1-32","article-1-37","article-1-9","article-1-5","article-1-6"};
    auto sidebar=window.findChild<QWidget*>("sidebarResources");QVERIFY(sidebar);
    auto links=sidebar->findChildren<QPushButton*>("sidebarResourceLink",Qt::FindDirectChildrenOnly);
    QCOMPARE(links.size(),5);
    MaterialOpenRecorder recorder;QDesktopServices::setUrlHandler("file",&recorder,"Capture");
    for(int index=0;index<links.size();++index) {
        QCOMPARE(links[index]->property("resourceId").toString(),ids[index]);
        QVERIFY(workspace->HasLibraryArticle(ids[index]));QVERIFY(links[index]->isEnabled());
        recorder.opened=QUrl();links[index]->click();QVERIFY(recorder.opened.isLocalFile());
        QVERIFY(QFile::exists(recorder.opened.toLocalFile()));
    }
    for(int index=0;index<4;++index) {
        auto link=workspace->findChild<QPushButton*>("bossIncomeArticle_"+QString::number(index));
        QVERIFY(link && link->isVisible() && link->isEnabled());QVERIFY(!link->property("originalHelpId").toString().isEmpty());
    }
    auto type=workspace->findChild<QComboBox*>("smartTaxInput_incomeRate");QVERIFY(type && type->isHidden());
    for(int rate:{25,15,5}) {
        auto radio=workspace->findChild<QRadioButton*>("bossIncomeType_"+QString::number(rate));QVERIFY(radio && radio->isVisible());
        radio->click();QCOMPARE(type->currentData().toInt(),rate);
        int checked=0;
        for(int otherRate:{25,15,5}) {
            auto option=workspace->findChild<QRadioButton*>("bossIncomeType_"+QString::number(otherRate));
            QVERIFY(option && option->isVisible());
            QCOMPARE(option->isChecked(),otherRate==rate);
            if(option->isChecked())++checked;
        }
        QCOMPARE(checked,1);
    }
    SmartTaxRequest request=Example("boss-income");request.values["profit"]=2000000;request.values["incomeRate"]=5;
    request.values["social"]=2000;request.values["fund"]=2000;request.values["special"]=2000;
    for(const char* id:{"profit","people","social","fund","special"})input(id)->setText(QString::number(request.values[id],'f',0));
    const auto expected=SmartTaxEngine::Calculate(request);QVERIFY(expected.ok);
    QTextDocument original;original.setHtml(expected.detailHtml);
    const QString expectedNarrative=QString(original.toPlainText()).remove(QStringLiteral("原版计算过程与说明"));
    const auto normalize=[](const QString& value){return value.simplified();};
    calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled() && !workspace->ResultHtml().isEmpty(),60000);
    QCOMPARE(normalize(result->toPlainText()),normalize(expectedNarrative));
    QVERIFY(!result->toPlainText().contains(QStringLiteral("原版计算过程与说明")));
    QVERIFY(result->toPlainText().contains(QStringLiteral("最后整体缴税")));
    QVERIFY(workspace->ResultHtml().contains(expected.detailHtml));
    QVERIFY(elapsed->text().startsWith(QStringLiteral("计算耗时：")));
    QCOMPARE(result->property("revealProgress").toInt(),100);
    QTemporaryDir directory;QString error;
    QVERIFY(workspace->SaveResult(directory.filePath("boss.html"),&error));
    QFile saved(directory.filePath("boss.html"));QVERIFY(saved.open(QIODevice::ReadOnly));
    QVERIFY(QString::fromUtf8(saved.readAll()).contains(expected.detailHtml));
    for(const QSize& size:sizes) {
        window.resize(size);QTest::qWait(80);
        QTRY_VERIFY(result->document()->size().height()<=result->viewport()->height());
        QCOMPARE(result->verticalScrollBarPolicy(),Qt::ScrollBarAlwaysOff);
        QCOMPARE(result->horizontalScrollBarPolicy(),Qt::ScrollBarAlwaysOff);
        QCOMPARE(result->verticalScrollBar()->maximum(),0);QCOMPARE(result->horizontalScrollBar()->maximum(),0);
        QCOMPARE(page->horizontalScrollBar()->maximum(),0);
        QCOMPARE(normalize(result->toPlainText()),normalize(expectedNarrative));
        QTRY_COMPARE(page->verticalScrollBar()->maximum(),0);
        QVERIFY(result->mapTo(page->viewport(),QPoint(0,result->height())).y()<=page->viewport()->height());
        for(int index=0;index<4;++index) {
            auto link=workspace->findChild<QPushButton*>("bossIncomeArticle_"+QString::number(index));
            QVERIFY(link->mapTo(page->viewport(),QPoint(0,link->height())).y()<=page->viewport()->height());
        }
        if(capture)QVERIFY(window.grab().save(QString("capture/boss-single-screen-filled-%1.png").arg(size.width())));
    }
    clear->click();QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(result->toPlainText().isEmpty());
    QCOMPARE(input("profit")->text(),QString("2000000"));QVERIFY(elapsed->text().isEmpty());
    input("profit")->setText("0");calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
    QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(result->toPlainText().isEmpty());
    QTRY_COMPARE(page->verticalScrollBar()->maximum(),0);
    input("profit")->setText("300000");calculate->click();input("profit")->setText("400000");
    QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),60000);QVERIFY(workspace->ResultHtml().isEmpty());
    calculate->click();QVERIFY(workspace->OpenScenario("salary"));
    QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),60000);QVERIFY(workspace->ResultHtml().isEmpty());
    for(const char* id:{"annual-planning","bonus-planning","batch-planning","salary","boss-income"}) {
        QVERIFY(workspace->OpenScenario(id));QTest::qWait(30);
        QVERIFY(window.size()==sizes.last());
        if(QString::fromLatin1(id)!="boss-income") {
            QVERIFY(elapsed->isHidden());
            QVERIFY(workspace->minimumHeight()==0);
        }
    }
    QCOMPARE(input("profit")->text(),QString("400000"));
    QVERIFY(result->toPlainText().isEmpty());
    WorkAuthorization authorization;workspace->SetAuthorization(&authorization);
    calculate->click();QVERIFY(workspace->ResultHtml().isEmpty());
    recorder.opened=QUrl();workspace->OpenLibraryArticle(ids.first());QVERIFY(recorder.opened.isEmpty());
    authorization.Grant(QSet<QString>{"smart-tax"},60000);
    workspace->OpenLibraryArticle(ids.first());QVERIFY(recorder.opened.isEmpty());
    authorization.Grant(QSet<QString>{"smart-tax","tax-library"},60000);
    workspace->OpenLibraryArticle(ids.first());QVERIFY(recorder.opened.isLocalFile());
    workspace->SetAuthorization(nullptr);QDesktopServices::unsetUrlHandler("file");
    for(int rate:{5,15,25}) {
        SmartTaxRequest yuan=Example("boss-income");yuan.values["incomeRate"]=rate;yuan.values["people"]=20;
        const auto inYuan=SmartTaxEngine::Calculate(yuan);
        SmartTaxRequest wan=yuan;wan.unit=SmartTaxRequest::TenThousandYuan;
        for(const auto& scenario:SmartTaxEngine::Scenarios()) if(scenario.id=="boss-income") for(const auto& field:scenario.fields)
            if(field.kind==SmartTaxField::Money)wan.values[field.id]/=10000;
        const auto inWan=SmartTaxEngine::Calculate(wan);
        QCOMPARE(inWan.ok,inYuan.ok);QCOMPARE(inWan.error,inYuan.error);QCOMPARE(inWan.detailHtml,inYuan.detailHtml);
    }
    // Scenario changes recreate the fields; use the restored page's controls.
    type=workspace->findChild<QComboBox*>("smartTaxInput_incomeRate");QVERIFY(type);
    // Reproduce the user's screenshot, then exercise positive-profit narratives and multiple people.
    const QList<int> sampleRates={25,25,15,5,25};
    for(int sampleIndex=0;sampleIndex<sampleRates.size();++sampleIndex) {
        const int rate=sampleRates[sampleIndex];
        SmartTaxRequest sample=Example("boss-income");sample.values["incomeRate"]=rate;
        sample.values["profit"]=sampleIndex==0?486512:sampleIndex==4?5000000:2000000;
        sample.values["people"]=sampleIndex==0?5:sampleIndex==4?20:1;
        sample.values["social"]=1000;sample.values["fund"]=5004;sample.values["special"]=2000;
        type->setCurrentIndex(type->findData(rate));
        for(const char* id:{"profit","people","social","fund","special"})input(id)->setText(QString::number(sample.values[id],'f',0));
        const auto expectedSample=SmartTaxEngine::Calculate(sample);QVERIFY2(expectedSample.ok,qPrintable(expectedSample.error));
        QTextDocument sampleOriginal;sampleOriginal.setHtml(expectedSample.detailHtml);
        calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled() && !workspace->ResultHtml().isEmpty(),60000);
        QCOMPARE(normalize(result->toPlainText()),normalize(QString(sampleOriginal.toPlainText()).remove(QStringLiteral("原版计算过程与说明"))));
        if(sampleIndex==0)QVERIFY(result->toPlainText().contains("324403.52"));
        for(const QSize& size:sizes) {
            window.resize(size);QTest::qWait(80);
            QTRY_COMPARE(page->verticalScrollBar()->maximum(),0);
            QCOMPARE(page->horizontalScrollBar()->maximum(),0);
            QTRY_VERIFY(result->document()->size().height()<=result->viewport()->height());
            QCOMPARE(result->verticalScrollBar()->maximum(),0);QCOMPARE(result->horizontalScrollBar()->maximum(),0);
            QCOMPARE(result->property("revealProgress").toInt(),100);
            for(int index=0;index<4;++index) {
                auto link=workspace->findChild<QPushButton*>("bossIncomeArticle_"+QString::number(index));
                QVERIFY(page->viewport()->rect().contains(QRect(link->mapTo(page->viewport(),QPoint()),link->size())));
            }
            qInfo().noquote()<<"BOSS_SINGLE_SCREEN"<<size<<"rate="<<rate<<"people="<<sample.values["people"]<<"page="<<page->viewport()->size()
                <<"workspace="<<workspace->size()<<"document="<<result->document()->size()<<"result="<<result->viewport()->size()
                <<"dpr="<<window.devicePixelRatioF()<<"font="<<result->font().pixelSize();
            if(capture && sampleIndex==0)QVERIFY(window.grab().save(QString("capture/boss-single-screen-user-%1.png").arg(size.width())));
        }
    }
    qInfo("Boss-income full original narrative, no page scrolling, two widths, stale results, authorization and units verified");
}

void SmartTaxTest::severanceOriginalOutputAndLifecycle()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("severance"));
    auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result);
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);
    for(int unitIndex=0;unitIndex<2;++unitIndex) {
        unit->setCurrentIndex(unitIndex);QTest::qWait(20);
        auto region=workspace->findChild<QComboBox*>("severanceRegion");QVERIFY(region);
        region->setCurrentIndex(1); // Tianjin: 8540 yuan/month, selected automatically.
        auto average=workspace->findChild<QLineEdit*>("smartTaxInput_averageSalary");QVERIFY(average);
        average->setText(unitIndex?"1":"10000");
        auto last=workspace->findChild<QLineEdit*>("smartTaxInput_lastSalary");QVERIFY(last);
        auto start=workspace->findChild<QDateEdit*>("smartTaxInput_employmentDate");QVERIFY(start);start->setDate(QDate(2020,1,1));
        auto asOf=workspace->findChild<QDateEdit*>("smartTaxInput_asOfDate");QVERIFY(asOf);asOf->setDate(QDate(2026,10,12));
        auto annual=workspace->findChild<QLineEdit*>("smartTaxInput_localAverage");QVERIFY(annual);
        QCOMPARE(annual->text().toDouble(),unitIndex?10.248:102480.0);
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
        for(int mode=0;mode<7;++mode) {
            auto radio=workspace->findChild<QRadioButton*>("severanceDeparture_"+QString::number(mode));QVERIFY(radio);radio->click();
            QCOMPARE(last->isVisible(),mode==5);
            last->setText(mode==5?(unitIndex?"0.9":"9000"):QString());
            calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
            QVERIFY2(!workspace->ResultHtml().isEmpty(),qPrintable(result->accessibleDescription()));
            QMap<QString,double> original={{"departure",double(mode)},{"employmentDate",20200101},{"asOfDate",20261012},
                {"averageSalary",10000},{"lastSalary",mode==5?9000.0:0.0},{"localAverage",102480}};
            QStringList parts;QString error;HistoricalSmartTaxDialogs::Severance(original,parts,error);QVERIFY(error.isEmpty());
            QString expected=parts.join('\n');expected.replace(QStringLiteral("所填地区"),workspace->findChild<QComboBox*>("severanceRegion")->currentText());
            QCOMPARE(result->toPlainText().simplified(),QTextDocumentFragment::fromHtml(expected).toPlainText().simplified());
            QVERIFY(!result->toPlainText().contains(QStringLiteral("原版计算过程与说明")));
            auto clear=workspace->findChild<QPushButton*>("smartTaxClearResult");QVERIFY(clear);clear->click();
            QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(result->toPlainText().isEmpty());
            QCOMPARE(region->currentIndex(),1);QCOMPARE(annual->text().toDouble(),unitIndex?10.248:102480.0);
        }
        workspace->findChild<QRadioButton*>("severanceDeparture_5")->click();last->clear();calculate->click();
        QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(!result->accessibleDescription().isEmpty());
        last->setText(unitIndex?"0.9":"9000");calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(!workspace->ResultHtml().isEmpty());average->setText(unitIndex?"1.1":"11000");QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(workspace->OpenScenario("salary"));
        QCOMPARE(result->document()->documentMargin(),0.0);
        QVERIFY(workspace->OpenScenario("severance"));
        QCOMPARE(workspace->findChild<QComboBox*>("smartTaxInput_departure")->currentData().toInt(),5);
        QVERIFY(workspace->findChild<QRadioButton*>("severanceDeparture_5")->isChecked());
        QCOMPARE(workspace->findChild<QComboBox*>("severanceRegion")->currentIndex(),1);
        QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_localAverage")->text().toDouble(),unitIndex?10.248:102480.0);
        QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_lastSalary")->text().toDouble(),unitIndex?0.9:9000.0);
    }
    // Preserve the raw annual-value API and original boundary branches.
    for(int mode=0;mode<7;++mode)for(double salary:{0.0,23999.99,24000.0,24000.01})
        for(int date:{20200101,20200630,20200701,20320101,20320102}) {
            SmartTaxRequest request=Example("severance");request.values["departure"]=mode;
            request.values["employmentDate"]=20200101;request.values["asOfDate"]=date;
            request.values["localAverage"]=96000;request.values["averageSalary"]=salary;request.values["lastSalary"]=9000;
            QStringList expected;QString error;HistoricalSmartTaxDialogs::Severance(request.values,expected,error);
            const auto actual=SmartTaxEngine::Calculate(request);QCOMPARE(actual.ok,error.isEmpty());
            if(actual.ok)QVERIFY(actual.detailHtml.contains(expected.join('\n')));
        }
    SmartTaxRequest negative=Example("severance");negative.values["localAverage"]=-1;QVERIFY(!SmartTaxEngine::Calculate(negative).ok);
    workspace->findChild<QComboBox*>("smartTaxUnit")->setCurrentIndex(0);
    SmartTaxRequest fractional=Example("severance");fractional.values["localAverage"]=96000.012;
    QVERIFY(!SmartTaxEngine::Calculate(fractional).ok); // Raw API validation is unchanged.
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();
    QVERIFY(workspace->OpenScenario("salary"));QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);QVERIFY(workspace->ResultHtml().isEmpty());
}

void SmartTaxTest::severanceViewportAndCapture()
{
    MainWindow window;window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("severance"));
    auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result);
    auto region=workspace->findChild<QComboBox*>("severanceRegion");QVERIFY(region);region->setCurrentIndex(0);
    auto average=workspace->findChild<QLineEdit*>("smartTaxInput_averageSalary");QVERIFY(average);average->setText("35000");
    workspace->findChild<QLineEdit*>("smartTaxInput_lastSalary")->setText("32000");
    workspace->findChild<QDateEdit*>("smartTaxInput_employmentDate")->setDate(QDate(2000,1,1));
    workspace->findChild<QDateEdit*>("smartTaxInput_asOfDate")->setDate(QDate(2026,10,12));
    const QString captures=QString::fromLocal8Bit(qgetenv("SYY_CAPTURE_SEVERANCE"));
    if(!captures.isEmpty())QVERIFY(QDir().mkpath(captures));
    for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QTest::qWait(80);
        workspace->findChild<QPushButton*>("smartTaxClearResult")->click();
        if(!captures.isEmpty())QVERIFY(window.grab().save(captures+QString("/severance-%1-empty.png").arg(size.width())));
        for(int mode=0;mode<7;++mode) {
            workspace->findChild<QRadioButton*>("severanceDeparture_"+QString::number(mode))->click();
            auto calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();
            QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);QTest::qWait(35);
            QVERIFY(!workspace->ResultHtml().isEmpty());
            for(const QString& name:{QStringLiteral("smartTaxResult"),QStringLiteral("severanceExplanation"),QStringLiteral("smartTaxFormScroll"),QStringLiteral("smartTaxScrollArea")}) {
                auto area=window.findChild<QAbstractScrollArea*>(name);QVERIFY2(area,qPrintable(name));
                if(area->verticalScrollBar()->maximum()!=0){
                    qInfo()<<name<<"viewport"<<area->viewport()->size()<<"area"<<area->size()<<"maximum"<<area->verticalScrollBar()->maximum();
                    auto panel=window.findChild<QWidget*>("severancePanel");qInfo()<<"panel"<<panel->size()<<panel->minimumSizeHint()<<panel->sizeHint();
                }
                QCOMPARE(area->horizontalScrollBar()->maximum(),0);QCOMPARE(area->verticalScrollBar()->maximum(),0);
                QVERIFY(!area->horizontalScrollBar()->isVisible());QVERIFY(!area->verticalScrollBar()->isVisible());
            }
            for(const QString& name:{QStringLiteral("severanceExplanation"),QStringLiteral("severanceWageLookup"),QStringLiteral("severanceRegion"),QStringLiteral("smartTaxResult"),QStringLiteral("primaryButton"),QStringLiteral("smartTaxClearResult")}) {
                auto widget=workspace->findChild<QWidget*>(name);QVERIFY(widget);QVERIFY2(widget->isVisible(),qPrintable(name));
                for(QWidget* ancestor=widget->parentWidget();ancestor;ancestor=ancestor->parentWidget())
                    QVERIFY2(ancestor->rect().contains(QRect(widget->mapTo(ancestor,QPoint()),widget->size())),qPrintable(name+" outside "+ancestor->objectName()));
            }
            QVERIFY(result->property("completeContentFits").toBool());
            QVERIFY(window.findChild<QTextBrowser*>("severanceExplanation")->property("completeContentFits").toBool());
            if(!captures.isEmpty())QVERIFY(window.grab().save(captures+QString("/severance-%1-mode-%2.png").arg(size.width()).arg(mode)));
        }
        auto date=workspace->findChild<QDateEdit*>("smartTaxInput_asOfDate");date->setDate(QDate(2000,1,1));
        workspace->findChild<QPushButton*>("primaryButton")->click();QTRY_VERIFY_WITH_TIMEOUT(workspace->findChild<QPushButton*>("primaryButton")->isEnabled(),30000);
        QVERIFY(workspace->ResultHtml().isEmpty());
        if(!captures.isEmpty())QVERIFY(window.grab().save(captures+QString("/severance-%1-error.png").arg(size.width())));
        date->setDate(QDate(2026,10,12));
    }
    workspace->findChild<QPushButton*>("severanceWageLookup")->click();QTest::qWait(40);
    auto table=workspace->findChild<QTableWidget*>("severanceWageTable");QVERIFY(table);QCOMPARE(table->rowCount(),32);
    QCOMPARE(table->item(0,0)->text(),QStringLiteral("北京"));QCOMPARE(table->item(0,1)->text(),QStringLiteral("11937.00"));
    QCOMPARE(table->item(19,1)->text(),QStringLiteral("14553.33"));QCOMPARE(table->item(31,0)->text(),QStringLiteral("新疆"));
    QCOMPARE(table->verticalScrollBar()->maximum(),0);QCOMPARE(table->horizontalScrollBar()->maximum(),0);
    if(!captures.isEmpty())QVERIFY(workspace->findChild<QDialog*>("severanceWageDialog")->grab().save(captures+"/severance-wages.png"));
    workspace->findChild<QPushButton*>("severanceWageClose")->click();QTest::qWait(10);
}

void SmartTaxTest::severanceHelpPlayback()
{
    SmartTaxWorkspace workspace; workspace.show();
    QVERIFY(workspace.OpenScenario("severance"));
    const QStringList assets={"bcjmgs","norn1","ldhtdq","nobc","bsrgz","kgbh"};
    for(int i=0;i<assets.size();++i) {
        auto entry=workspace.findChild<QPushButton*>("severanceHelp_"+QString::number(i));
        QVERIFY(entry && entry->isEnabled());entry->click();
        auto dialog=workspace.findChild<QDialog*>("originalHelp_"+assets[i]);QVERIFY(dialog && dialog->isVisible());
        auto movie=dialog->findChild<QMovie*>("originalHelpMovie");
        if(i<4) {
            QVERIFY(movie && movie->isValid());
            QTRY_VERIFY(movie->currentFrameNumber()>0);
        } else {
            QVERIFY(!movie);
            QVERIFY(dialog->findChild<QWidget*>("originalHelpCanvas")->isVisible());
        }
        QVERIFY(!dialog->findChild<QPushButton*>("severanceHelpNext"));
        dialog->close();QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
    }
}

void SmartTaxTest::severanceUserFeedback20261013()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("annual-planning"));
    auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result);
    const auto previousPolicy=result->contextMenuPolicy();const auto previousTip=result->toolTip();
    auto tabs=workspace->findChild<QTabBar*>("smartTaxScenario");QVERIFY(tabs);
    QTest::mouseClick(tabs,Qt::LeftButton,Qt::NoModifier,tabs->tabRect(9).center());QTest::qWait(30);
    QCOMPARE(tabs->tabData(tabs->currentIndex()).toString(),QStringLiteral("severance"));
    QVERIFY(workspace->findChild<QWidget*>("severancePanel"));
    QVERIFY(!workspace->findChild<QWidget*>("severanceMonthlyAverage"));
    QVERIFY(!workspace->findChild<QWidget*>("severanceWageOrigin"));
    auto region=workspace->findChild<QComboBox*>("severanceRegion");QVERIFY(region);QCOMPARE(region->count(),32);
    auto annual=workspace->findChild<QLineEdit*>("smartTaxInput_localAverage");QVERIFY(annual);QVERIFY(!annual->isVisible());
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);
    for(int unitIndex=0;unitIndex<2;++unitIndex) {
        unit->setCurrentIndex(unitIndex);
        for(int index=0;index<32;++index) {
            region->setCurrentIndex(index);
            QVERIFY(qAbs(annual->text().toDouble()*(unitIndex?10000.0:1.0)-SeveranceUi::Wages()[index].monthly*12.0)<0.00001);
        }
    }
    unit->setCurrentIndex(0);region->setCurrentIndex(0);
    workspace->findChild<QLineEdit*>("smartTaxInput_averageSalary")->setText("35000");
    workspace->findChild<QLineEdit*>("smartTaxInput_lastSalary")->setText("32000");
    workspace->findChild<QDateEdit*>("smartTaxInput_employmentDate")->setDate(QDate(2000,1,1));
    workspace->findChild<QDateEdit*>("smartTaxInput_asOfDate")->setDate(QDate(2026,10,13));
    const QString captures=QString::fromLocal8Bit(qgetenv("SYY_CAPTURE_SEVERANCE_20261013"));
    if(!captures.isEmpty())QVERIFY(QDir().mkpath(captures));
    for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QTest::qWait(60);
        workspace->findChild<QPushButton*>("smartTaxClearResult")->click();
        if(!captures.isEmpty())QVERIFY(window.grab().save(captures+QString("/severance-%1-empty.png").arg(size.width())));
        for(int mode=0;mode<7;++mode) {
            workspace->findChild<QRadioButton*>("severanceDeparture_"+QString::number(mode))->click();
            auto calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();
            QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);QTest::qWait(20);
            QVERIFY(!workspace->ResultHtml().isEmpty());
            for(QPushButton* button:{calculate,workspace->findChild<QPushButton*>("smartTaxClearResult")}) {
                QStyleOptionButton option;option.initFrom(button);option.text=button->text();
                const QRect content=button->style()->subElementRect(QStyle::SE_PushButtonContents,&option,button);
                QVERIFY2(content.height()>=button->fontMetrics().height(),qPrintable(button->text()+" vertically clipped"));
                QVERIFY(content.width()>=button->fontMetrics().width(button->text()));
                for(QWidget* ancestor=button->parentWidget();ancestor;ancestor=ancestor->parentWidget())
                    QVERIFY(ancestor->rect().contains(QRect(button->mapTo(ancestor,QPoint()),button->size())));
            }
            QCOMPARE(result->contextMenuPolicy(),Qt::PreventContextMenu);QVERIFY(result->toolTip().isEmpty());
            QSignalSpy menu(result,SIGNAL(customContextMenuRequested(QPoint)));
            QContextMenuEvent context(QContextMenuEvent::Mouse,QPoint(12,12),result->mapToGlobal(QPoint(12,12)));
            QApplication::sendEvent(result,&context);QCOMPARE(menu.count(),0);QVERIFY(!QApplication::activePopupWidget());
            QToolTip::hideText();QHelpEvent help(QEvent::ToolTip,QPoint(12,12),result->mapToGlobal(QPoint(12,12)));
            QApplication::sendEvent(result,&help);QVERIFY(!QToolTip::isVisible());
            auto sidebar=window.findChild<QWidget*>("sidebarResources");QVERIFY(sidebar && sidebar->isVisible());
            const auto links=sidebar->findChildren<QPushButton*>("sidebarResourceLink",Qt::FindDirectChildrenOnly);
            QCOMPARE(links.size(),2);
            const QStringList ids={"article-1-10","article-1-39"};
            QPushButton* account=nullptr;
            for(auto navigation:window.findChildren<QPushButton*>("secondaryNavigation"))
                if(navigation->text()==QStringLiteral("我的"))account=navigation;
            QVERIFY(account);
            for(int index=0;index<2;++index) {
                QVERIFY(links[index]->isVisible() && links[index]->isEnabled());
                QCOMPARE(links[index]->property("resourceId").toString(),ids[index]);
                const auto lines=links[index]->text().split('\n');
                for(const auto& line:lines)QVERIFY(links[index]->fontMetrics().width(line)<=links[index]->width()-6);
                QStyleOptionButton option;option.initFrom(links[index]);option.text=links[index]->text();
                const QRect content=links[index]->style()->subElementRect(QStyle::SE_PushButtonContents,&option,links[index]);
                QVERIFY(links[index]->fontMetrics().height()*lines.size()<=content.height());
                QVERIFY(links[index]->mapTo(&window,QPoint()).y()>account->mapTo(&window,QPoint(0,account->height())).y());
            }
            QVERIFY(result->property("completeContentFits").toBool());
            QVERIFY(window.findChild<QTextBrowser*>("severanceExplanation")->property("completeContentFits").toBool());
            if(!captures.isEmpty())QVERIFY(window.grab().save(captures+QString("/severance-%1-mode-%2.png").arg(size.width()).arg(mode)));
        }
    }
    if(!captures.isEmpty()) {
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
            window.resize(size);QTest::qWait(60);
            auto date=workspace->findChild<QDateEdit*>("smartTaxInput_asOfDate");date->setDate(QDate(2000,1,1));
            workspace->findChild<QPushButton*>("primaryButton")->click();
            QTRY_VERIFY_WITH_TIMEOUT(workspace->findChild<QPushButton*>("primaryButton")->isEnabled(),30000);
            QVERIFY(workspace->ResultHtml().isEmpty());QTest::qWait(20);
            QVERIFY(window.grab().save(captures+QString("/severance-%1-error.png").arg(size.width())));
            date->setDate(QDate(2026,10,13));
        }
    }
    MaterialOpenRecorder recorder;QDesktopServices::setUrlHandler("file",&recorder,"Capture");
    auto sidebar=window.findChild<QWidget*>("sidebarResources");
    const auto links=sidebar->findChildren<QPushButton*>("sidebarResourceLink",Qt::FindDirectChildrenOnly);
    links[0]->click();const auto first=recorder.opened.toLocalFile().replace('\\','/');
    links[1]->click();const auto second=recorder.opened.toLocalFile().replace('\\','/');QDesktopServices::unsetUrlHandler("file");
    QVERIFY(first.endsWith("/articles/1-10/index.pdf") && QFileInfo::exists(first));
    QVERIFY(second.endsWith("/articles/1-39/index.pdf") && QFileInfo::exists(second));
    workspace->findChild<QPushButton*>("severanceWageLookup")->click();QTest::qWait(20);
    if(!captures.isEmpty())QVERIFY(workspace->findChild<QDialog*>("severanceWageDialog")->grab().save(captures+"/severance-wages.png"));
    workspace->findChild<QPushButton*>("severanceWageClose")->click();QTest::qWait(10);
    QVERIFY(workspace->OpenScenario("annual-planning"));QCOMPARE(result->contextMenuPolicy(),previousPolicy);QCOMPARE(result->toolTip(),previousTip);
    QCOMPARE(sidebar->findChildren<QPushButton*>("sidebarResourceLink",Qt::FindDirectChildrenOnly).size(),8);
}

void SmartTaxTest::severanceTabNavigation20261013()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    auto salary=workspace->findChild<QPushButton*>("smartTaxCategory_salary");QVERIFY(salary && salary->isVisible());
    QTest::mouseClick(salary,Qt::LeftButton);QTest::qWait(30);
    auto tabs=workspace->findChild<QTabBar*>("smartTaxScenario");QVERIFY(tabs);
    auto sidebar=window.findChild<QWidget*>("sidebarResources");QVERIFY(sidebar);
    QSignalSpy changed(workspace,SIGNAL(ScenarioChanged(QString)));
    QSignalSpy clicked(tabs,SIGNAL(tabBarClicked(int)));
    QSignalSpy selected(tabs,SIGNAL(currentChanged(int)));
    const QStringList ids={"annual-planning","batch-planning","salary","bonus-planning","salary-raise",
        "boss-income","multi-source-income","people-planning","income-forms","severance","monthly-payroll"};
    const QStringList titles={QStringLiteral("年薪规划"),QStringLiteral("批量规划"),QStringLiteral("个税测算"),
        QStringLiteral("年终奖规划"),QStringLiteral("涨薪规划"),QStringLiteral("老板领收入"),QStringLiteral("多地领收入"),
        QStringLiteral("多人领收入"),QStringLiteral("多形式领收入"),QStringLiteral("补偿金测算"),QStringLiteral("逐月测算")};
    QCOMPARE(tabs->count(),11);
    for(int index=0;index<11;++index) {
        QCOMPARE(tabs->tabText(index),titles[index]);QCOMPARE(tabs->tabData(index).toString(),ids[index]);
        if(index==0)continue;
        changed.clear();QTest::mouseClick(tabs,Qt::LeftButton,Qt::NoModifier,tabs->tabRect(index).center());QTest::qWait(30);
        QCOMPARE(tabs->currentIndex(),index);QCOMPARE(changed.count(),1);QCOMPARE(changed.last().first().toString(),ids[index]);
        QCOMPARE(bool(workspace->findChild<QWidget*>("severancePanel")),index==9);
    }
    QVERIFY(!sidebar->isVisible());
    int severance=-1;
    for(int index=0;index<tabs->count();++index)
        if(tabs->tabText(index)==QStringLiteral("补偿金测算"))severance=index;
    QVERIFY(severance>=0);QCOMPARE(tabs->tabData(severance).toString(),QStringLiteral("severance"));
    const QPoint target=tabs->tabRect(severance).center();QCOMPARE(tabs->tabAt(target),severance);
    changed.clear();clicked.clear();selected.clear();
    QTest::mouseClick(tabs,Qt::LeftButton,Qt::NoModifier,target);QTest::qWait(30);
    if(tabs->currentIndex()!=severance || !workspace->findChild<QWidget*>("severancePanel")) {
        qInfo()<<"USER_TAB_REPRO"<<"target"<<target<<"tabWidth"<<tabs->width()<<"selected"<<selected
            <<"clicked"<<clicked<<"scenarioNotifications"<<changed<<"currentId"<<tabs->tabData(tabs->currentIndex())
            <<"severancePanel"<<bool(workspace->findChild<QWidget*>("severancePanel"))<<"sidebarVisible"<<sidebar->isVisible();
    }
    QCOMPARE(tabs->currentIndex(),severance);
    QVERIFY(workspace->findChild<QWidget*>("severancePanel"));
    QStringList stale;
    for(auto link:sidebar->findChildren<QPushButton*>("sidebarResourceLink",Qt::FindDirectChildrenOnly))
        stale<<link->property("resourceId").toString();
    QVERIFY2(sidebar->isVisible(),qPrintable("severance page lacks sidebar ids: "+stale.join(',')));
    QCOMPARE(stale,QStringList({"article-1-10","article-1-39"}));
    QCOMPARE(changed.count(),1);QCOMPARE(changed.last().first().toString(),QStringLiteral("severance"));

    // Both directions through real mouse/keyboard input; preserve the module draft.
    workspace->findChild<QLineEdit*>("smartTaxInput_averageSalary")->setText("35000");
    for(int cycle=0;cycle<4;++cycle) {
        for(int index:{10,9}) {
            changed.clear();
            if(cycle%2)QTest::keyClick(tabs,index==10?Qt::Key_Right:Qt::Key_Left);
            else QTest::mouseClick(tabs,Qt::LeftButton,Qt::NoModifier,tabs->tabRect(index).center());
            QTest::qWait(30);QCOMPARE(tabs->currentIndex(),index);QCOMPARE(changed.count(),1);
            QCOMPARE(changed.last().first().toString(),ids[index]);QCOMPARE(sidebar->isVisible(),index==9);
            QCOMPARE(bool(workspace->findChild<QWidget*>("severancePanel")),index==9);
            if(index==9)QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_averageSalary")->text(),QStringLiteral("35000"));
        }
    }
    const QString captures=QString::fromLocal8Bit(qgetenv("SYY_CAPTURE_SEVERANCE_TAB_20261013"));
    if(!captures.isEmpty()) {
        QVERIFY(QDir().mkpath(captures));
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
            window.resize(size);QTest::qWait(60);
            QTest::mouseClick(tabs,Qt::LeftButton,Qt::NoModifier,tabs->tabRect(10).center());QTest::qWait(30);
            QCOMPARE(tabs->currentIndex(),10);QVERIFY(!sidebar->isVisible());QVERIFY(!workspace->findChild<QWidget*>("severancePanel"));
            QVERIFY(window.grab().save(captures+QString("/monthly-%1-navigation.png").arg(size.width())));
            QTest::mouseClick(tabs,Qt::LeftButton,Qt::NoModifier,tabs->tabRect(9).center());QTest::qWait(30);
            QCOMPARE(tabs->currentIndex(),9);QVERIFY(sidebar->isVisible());
            QVERIFY(window.grab().save(captures+QString("/severance-%1-navigation-focus.png").arg(size.width())));
        }
    }

    // The additional scenario shares tab index 0; no currentChanged fires on return.
    QVERIFY(workspace->OpenScenario("annual-planning"));QVERIFY(workspace->OpenScenario("bonus"));
    QCOMPARE(tabs->currentIndex(),0);changed.clear();
    QTest::mouseClick(tabs,Qt::LeftButton,Qt::NoModifier,tabs->tabRect(0).center());QTest::qWait(30);
    QCOMPARE(changed.count(),1);QCOMPARE(changed.last().first().toString(),QStringLiteral("annual-planning"));
    QVERIFY(workspace->findChild<QWidget*>("smartTaxAnnualLinks")->isVisible());

    // Queue only the fallback signal, then supersede it before event dispatch.
    // Normal mouse handling above verifies hit-testing; these isolate stale work.
    auto queueReturn=[&](){return QMetaObject::invokeMethod(tabs,"tabBarClicked",Qt::DirectConnection,Q_ARG(int,0));};
    QVERIFY(workspace->OpenScenario("bonus"));changed.clear();QVERIFY(queueReturn());
    QVERIFY(workspace->OpenScenario("salary-bonus"));QTest::qWait(30);
    QCOMPARE(changed.count(),1);QCOMPARE(changed.last().first().toString(),QStringLiteral("salary-bonus"));
    QVERIFY(workspace->OpenScenario("bonus"));changed.clear();QVERIFY(queueReturn());
    workspace->ShowHome();QTest::qWait(30);QVERIFY(workspace->findChild<QWidget*>("smartTaxHome")->isVisible());
    QCOMPARE(changed.count(),1);QVERIFY(changed.last().first().toString().isEmpty());
    QVERIFY(workspace->OpenScenario("bonus"));changed.clear();QVERIFY(queueReturn());
    QVERIFY(workspace->OpenScenario("invoice-uplift"));QTest::qWait(30);
    QCOMPARE(changed.count(),1);QCOMPARE(changed.last().first().toString(),QStringLiteral("invoice-uplift"));
    QVERIFY(workspace->OpenScenario("bonus"));changed.clear();QVERIFY(queueReturn());
    auto modules=window.findChild<QListWidget*>("moduleList");QVERIFY(modules);
    auto financial=modules->item(ModuleRow(modules,"financial-statements"));QVERIFY(financial);
    QTest::mouseClick(modules->viewport(),Qt::LeftButton,Qt::NoModifier,modules->visualItemRect(financial).center());QTest::qWait(30);
    QVERIFY(!workspace->isVisible());QCOMPARE(changed.count(),0);
    auto smart=modules->item(ModuleRow(modules,"smart-tax"));QVERIFY(smart);
    QTest::mouseClick(modules->viewport(),Qt::LeftButton,Qt::NoModifier,modules->visualItemRect(smart).center());QTest::qWait(30);
    QVERIFY(workspace->isVisible());
    QTest::mouseClick(tabs,Qt::LeftButton,Qt::NoModifier,tabs->tabRect(9).center());
    QTest::mouseClick(tabs,Qt::LeftButton,Qt::NoModifier,tabs->tabRect(10).center());QTest::qWait(30);
    QCOMPARE(tabs->currentIndex(),10);QVERIFY(!sidebar->isVisible());QVERIFY(!workspace->findChild<QWidget*>("severancePanel"));

    // Other category consumers also use the shared currentChanged connection.
    workspace->ShowHome();
    auto grid=workspace->findChild<QWidget*>("smartTaxCategoryGrid");QVERIFY(grid);
    const auto cards=grid->findChildren<QPushButton*>(QString(),Qt::FindDirectChildrenOnly);
    QSet<QString> visited,expectedVisible;
    for(auto card:cards) {
        const auto categoryIds=card->property("scenarioIds").toStringList();
        if(categoryIds.contains("equity-income"))continue; // opens its own external calculator
        changed.clear();QTest::mouseClick(card,Qt::LeftButton);QTest::qWait(10);
        QCOMPARE(changed.count(),1);QVERIFY(categoryIds.contains(changed.last().first().toString()));
        if(tabs->isVisible()) {
            const QList<QString> visible=categoryIds.contains("annual-planning")?categoryIds.mid(0,11):QList<QString>(categoryIds);
            QCOMPARE(tabs->count(),visible.size());for(const auto& id:visible)expectedVisible.insert(id);
        }
        if(tabs->isVisible())for(int index=0;index<tabs->count();++index) {
            const QString id=tabs->tabData(index).toString();visited.insert(id);
            if(index==tabs->currentIndex())continue;
            changed.clear();QTest::mouseClick(tabs,Qt::LeftButton,Qt::NoModifier,tabs->tabRect(index).center());QTest::qWait(10);
            QCOMPARE(tabs->currentIndex(),index);QCOMPARE(changed.count(),1);QCOMPARE(changed.last().first().toString(),id);
            QCOMPARE(bool(workspace->findChild<QWidget*>("severancePanel")),id=="severance");
        }
        workspace->ShowHome();
    }
    QCOMPARE(visited,expectedVisible);QVERIFY(visited.contains("severance") && visited.contains("monthly-payroll"));
}

int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication app(argc,argv); app.setStyle("Fusion"); app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss"); if(style.open(QIODevice::ReadOnly)) app.setStyleSheet(QString::fromUtf8(style.readAll()));
    SmartTaxTest test; return QTest::qExec(&test,argc,argv);
}
#include "smart-tax-test.moc"
