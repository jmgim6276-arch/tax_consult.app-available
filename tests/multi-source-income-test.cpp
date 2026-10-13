#include <QtTest>
#include <QCryptographicHash>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextDocumentFragment>
#include <QMessageBox>
#include <QPushButton>
#include <QTimer>
#include <QListWidget>
#include <QScrollArea>
#include <QTemporaryDir>
#include <QTextBlock>
#include <QTextLayout>
#include <QStyleOptionButton>
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "multisourceincomepanel.h"

namespace {
QMap<QString,QWidget*> Inputs(QWidget* owner)
{
    QMap<QString,QWidget*> inputs;
    for(const SmartTaxScenario& scene:SmartTaxEngine::Scenarios()) {
        if(scene.id!="multi-source-income")continue;
        for(const SmartTaxField& field:scene.fields) {
            QWidget* input=nullptr;
            if(field.kind==SmartTaxField::Choice) {
                auto combo=new QComboBox(owner);
                for(int index=0;index<field.options.size();++index)
                    combo->addItem(field.options[index],field.optionValues[index]);
                combo->setCurrentIndex(combo->findData(field.defaultValue));input=combo;
            } else {
                auto edit=new QLineEdit(QString::number(field.defaultValue,'f',2),owner);input=edit;
            }
            input->setObjectName("smartTaxInput_"+field.id);inputs.insert(field.id,input);
        }
    }
    return inputs;
}
SmartTaxRequest Request(const QJsonObject& input)
{
    SmartTaxRequest request;request.scenarioId="multi-source-income";request.unit=SmartTaxRequest::Yuan;
    for(const SmartTaxScenario& scene:SmartTaxEngine::Scenarios())if(scene.id==request.scenarioId)
        for(const SmartTaxField& field:scene.fields)request.values.insert(field.id,field.defaultValue);
    for(auto item=input.begin();item!=input.end();++item)request.values.insert(item.key(),item.value().toDouble());
    return request;
}
QString ExpectedNarrative(const QString& original)
{
    QString plain=QTextDocumentFragment::fromHtml(original).toPlainText();
    const QString heading=QStringLiteral("原版计算过程与说明\n");
    if(plain.startsWith(heading))plain.remove(0,heading.size());
    return plain;
}
bool DoubleClickMinimum(int row,int column)
{
    auto dialog=dynamic_cast<MultiSourceMinimumWageDialog*>(QApplication::activeModalWidget());
    if(!dialog)return false;
    auto table=dialog->findChild<QTableWidget*>("multiSourceMinimumTable");
    if(!table || !table->item(row,column))return false;
    table->scrollToItem(table->item(row,column));QApplication::processEvents();
    const QPoint point=table->visualItemRect(table->item(row,column)).center();
    QTest::mouseClick(table->viewport(),Qt::LeftButton,Qt::NoModifier,point);
    QTest::mouseDClick(table->viewport(),Qt::LeftButton,Qt::NoModifier,point);
    // A broken mouse path must fail rather than leave the test in a modal loop.
    if(dialog->isVisible())QTimer::singleShot(100,dialog,&QDialog::reject);
    return true;
}
SmartTaxWorkspace* Workspace(MainWindow& window)
{
    auto menu=window.findChild<QListWidget*>("moduleList");
    if(!menu)return nullptr;
    for(int row=0;row<menu->count();++row)if(menu->item(row)->data(Qt::UserRole).toString()=="smart-tax")menu->setCurrentRow(row);
    return window.findChild<SmartTaxWorkspace*>();
}
void FillReference(SmartTaxWorkspace* workspace)
{
    const QMap<QString,QString> values={{"gross","700000"},{"social","2011.28"},{"fund","2112.48"},{"special","6583.67"}};
    for(auto it=values.begin();it!=values.end();++it)workspace->findChild<QLineEdit*>("smartTaxInput_"+it.key())->setText(it.value());
    auto region=workspace->findChild<QComboBox*>("smartTaxInput_region");region->setCurrentIndex(region->findData(1));
}
bool Inside(QWidget* widget,QWidget* viewport)
{
    const QRect bounds(widget->mapTo(viewport,QPoint()),widget->size());
    return widget->isVisible() && viewport->rect().contains(bounds);
}
}

class MultiSourceIncomeTest : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase();
    void originalCompleteOutput();
    void fieldAlignmentAndModes();
    void salaryFloorChoiceGrouping();
    void minimumChoiceEditAndCaption();
    void editActionsAndStateIsolation();
    void socialConfirmCancelAndUnits();
    void deductionMonthlyConfirmCancel();
    void stalePopupAndManualOverride();
    void minimumConfirmationAndUnitDraft();
    void minimumScreenshotSnapshot();
    void minimumPopupFirstTierCancelAndUnits();
    void minimumPopupStaleAndAuthorization();
    void minimumPopupSceneDestroyed();
    void fullResultFitsWithoutScrolling();
    void mainWindowFullTextAndVisibility();
    void mainWindowOriginalOracle();
    void mainWindowDraftsUnitsAndExitRestoration();
    void mainWindowPopupLifecycle();
    void mainWindowErrorsPermissionAndStaleReplies();
    void mainWindowMaterials();
    void nativeCapture();
};

void MultiSourceIncomeTest::initTestCase()
{
    // Match app/main.cpp rather than relying on the test runner's native theme.
    QApplication::setStyle("Fusion");
    QApplication::setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly|QIODevice::Text));
    qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
    const QString social=QFINDTESTDATA("../app/assets/social-contribution/regions.json");
    const QString deductions=QFINDTESTDATA("../app/deduction-items/rules.json");
    QVERIFY(!social.isEmpty());QVERIFY(!deductions.isEmpty());
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(social));
    qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(deductions));
}

void MultiSourceIncomeTest::originalCompleteOutput()
{
    QFile file(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
    const QJsonArray cases=QJsonDocument::fromJson(file.readAll()).array();
    QTextBrowser preview;preview.resize(950,282);preview.show();QTest::qWait(20);
    int compared=0;
    for(const QJsonValue& value:cases) {
        const QJsonObject sample=value.toObject();if(sample["scenario"]!="multi-source-income")continue;
        const SmartTaxResult result=SmartTaxEngine::Calculate(Request(sample["input"].toObject()));
        QVERIFY2(result.ok,qPrintable(result.error));
        const int start=result.detailHtml.indexOf("'>")+2;
        const QString original=result.detailHtml.mid(start,result.detailHtml.size()-start-6);
        const QString digest=QString::fromLatin1(QCryptographicHash::hash(original.toUtf8(),QCryptographicHash::Sha256).toHex());
        QCOMPARE(digest,sample["sha256"].toString());
        QCOMPARE(QTextDocumentFragment::fromHtml(MultiSourceIncomePanel::PreviewHtml(result.detailHtml)).toPlainText(),
                 ExpectedNarrative(result.detailHtml));
        QVERIFY(MultiSourceIncomePanel::FitResult(&preview,result.detailHtml));
        QCOMPARE(preview.toPlainText(),ExpectedNarrative(result.detailHtml));
        QVERIFY(!preview.toPlainText().contains(QStringLiteral("原版计算过程与说明")));
        QCOMPARE(preview.verticalScrollBar()->maximum(),0);
        ++compared;
    }
    QVERIFY(compared>0);qInfo("Compared %d complete original multi-source outputs and preview text",compared);
}

void MultiSourceIncomeTest::fieldAlignmentAndModes()
{
    QWidget owner;MultiSourceIncomeState state;const auto inputs=Inputs(&owner);
    MultiSourceIncomePanel panel(inputs,state,QIcon());panel.resize(950,226);panel.show();QTest::qWait(30);
    panel.localMinimumRequested=[](){return true;};
    int right=-1;
    for(const QString& id:{QStringLiteral("gross"),QStringLiteral("social"),QStringLiteral("fund"),
            QStringLiteral("special"),QStringLiteral("region"),QStringLiteral("laborPayment")}) {
        QWidget* input=inputs.value(id);QVERIFY(input->isVisible());
        const int edge=input->mapTo(&panel,QPoint(input->width(),0)).x();
        if(right<0)right=edge;QCOMPARE(edge,right);
    }
    QCOMPARE(panel.findChildren<QToolButton*>().size(),3);
    auto custom=panel.findChild<QLineEdit*>("multiSourceCustomMinimum");QVERIFY(custom);QVERIFY(!custom->isEnabled());
    for(int index=0;index<3;++index) {
        auto radio=panel.findChild<QRadioButton*>(QString("multiSourceSalaryFloor_%1").arg(index));QVERIFY(radio);
        radio->click();QVERIFY(radio->isChecked());
        QCOMPARE(qobject_cast<QComboBox*>(inputs.value("salaryFloor"))->currentData().toInt(),index);
        QCOMPARE(custom->isEnabled(),index==2);
    }
    panel.SetUnit(SmartTaxRequest::TenThousandYuan);
    QCOMPARE(panel.findChild<QLabel*>("multiSourceUnit_gross")->text(),QStringLiteral("万元"));
}

void MultiSourceIncomeTest::salaryFloorChoiceGrouping()
{
    MainWindow window;window.show();auto workspace=Workspace(window);QVERIFY(workspace);
    for(const QSize& size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QVERIFY(workspace->OpenScenario("multi-source-income"));QTest::qWait(50);
        auto custom=workspace->findChild<QLineEdit*>("multiSourceCustomMinimum");QVERIFY(custom);
        auto radio=workspace->findChild<QRadioButton*>("multiSourceSalaryFloor_2");QVERIFY(radio);
        const int gap=custom->mapTo(workspace,QPoint()).x()-radio->mapTo(workspace,QPoint(radio->width(),0)).x();
        qInfo()<<"CUSTOM_CHOICE_GAP"<<size<<gap<<"radio"<<radio->size()<<"hint"<<radio->sizeHint();
        QVERIFY2(gap>=0 && gap<=8,"Custom amount must sit immediately after its radio label");
        QVERIFY2(radio->width()<=radio->sizeHint().width()+2,"The radio itself must not expand into an invisible gap");
        for(int index=0;index<3;++index) {
            auto choice=workspace->findChild<QRadioButton*>(QString("multiSourceSalaryFloor_%1").arg(index));QVERIFY(choice);
            QStyleOptionButton option;option.initFrom(choice);option.text=choice->text();
            option.state|=choice->isChecked()?QStyle::State_On:QStyle::State_Off;
            const QRect indicator=choice->style()->subElementRect(QStyle::SE_RadioButtonIndicator,&option,choice);
            QVERIFY2(indicator.width()>=14 && indicator.height()>=14,"Every choice needs a visible full-size radio target");
            QVERIFY(Inside(choice,workspace->findChild<QScrollArea*>("smartTaxFormScroll")->viewport()));
        }
        QTest::mouseClick(radio,Qt::LeftButton,Qt::NoModifier,QPoint(8,radio->height()/2));
        QVERIFY(radio->isChecked());QVERIFY(custom->isEnabled());
        custom->setFocus();custom->selectAll();QTest::keyClicks(custom,"3200");
        QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_minimumSalary")->text(),QStringLiteral("3200"));
    }
}

void MultiSourceIncomeTest::minimumChoiceEditAndCaption()
{
    MainWindow window;window.resize(1248,828);window.show();auto workspace=Workspace(window);QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("multi-source-income"));QTest::qWait(50);
    auto local=workspace->findChild<QRadioButton*>("multiSourceSalaryFloor_1");QVERIFY(local);
    auto edit=workspace->findChild<QToolButton*>("multiSourceEditMinimum");QVERIFY(edit);QVERIFY(!edit->icon().isNull());
    auto custom=workspace->findChild<QLineEdit*>("multiSourceCustomMinimum");
    auto customChoice=workspace->findChild<QRadioButton*>("multiSourceSalaryFloor_2");
    customChoice->click();custom->setFocus();QTest::keyClicks(custom,"3200");
    QTimer::singleShot(0,&window,[](){if(auto dialog=QApplication::activeModalWidget())dialog->close();});
    edit->click();QVERIFY(customChoice->isChecked());QCOMPARE(custom->text(),QStringLiteral("3200"));
    bool clicked=false;
    QTimer::singleShot(0,&window,[&](){clicked=DoubleClickMinimum(6,2);});
    edit->click();QVERIFY(clicked);QVERIFY(local->isChecked());QVERIFY(!custom->isEnabled());QVERIFY(custom->text().isEmpty());
    QCOMPARE(local->text(),QStringLiteral("当地要求的最低工资(2120元)"));
    QVERIFY(edit->toolTip().contains(QStringLiteral("吉林")));
    for(const QSize& size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QTest::qWait(40);
        const int localGap=edit->mapTo(workspace,QPoint()).x()-local->mapTo(workspace,QPoint(local->width(),0)).x();
        QVERIFY(localGap>=0 && localGap<=8);
        const int customGap=custom->mapTo(workspace,QPoint()).x()-customChoice->mapTo(workspace,QPoint(customChoice->width(),0)).x();
        QVERIFY(customGap>=0 && customGap<=8);QVERIFY(customChoice->width()<=customChoice->sizeHint().width()+2);
        auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");
        for(auto choice:{local,customChoice})QVERIFY(Inside(choice,form->viewport()));
        QVERIFY(Inside(edit,form->viewport()));QVERIFY(Inside(custom,form->viewport()));
        QCOMPARE(form->horizontalScrollBar()->maximum(),0);QCOMPARE(form->verticalScrollBar()->maximum(),0);
        QCOMPARE(window.findChild<QScrollArea*>("smartTaxScrollArea")->verticalScrollBar()->maximum(),0);
    }
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");unit->setCurrentIndex(1);
    QCOMPARE(local->text(),QStringLiteral("当地要求的最低工资(2120元)"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_minimumSalary")->text(),QStringLiteral("0.212000"));
    customChoice->click();QCOMPARE(custom->text(),QStringLiteral("0.320000"));
    workspace->findChild<QRadioButton*>("multiSourceSalaryFloor_0")->click();QVERIFY(custom->text().isEmpty());
    QCOMPARE(local->text(),QStringLiteral("当地要求的最低工资(2120元)"));
}

void MultiSourceIncomeTest::editActionsAndStateIsolation()
{
    QWidget owner;MultiSourceIncomeState first,second;const auto inputs=Inputs(&owner);
    MultiSourceIncomePanel panel(inputs,first,QIcon());int social=0,special=0;
    panel.socialRequested=[&](){++social;};panel.deductionsRequested=[&](){++special;};
    panel.findChild<QToolButton*>("smartTaxFieldHelp_social")->click();
    panel.findChild<QToolButton*>("smartTaxFieldHelp_special")->click();
    QCOMPARE(social,1);QCOMPARE(special,1);QVERIFY(second.social.regionId.isEmpty());QVERIFY(!second.deductions.confirmed);
    panel.findChild<QRadioButton*>("multiSourceSalaryFloor_2")->click();
    auto custom=panel.findChild<QLineEdit*>("multiSourceCustomMinimum");custom->setFocus();
    QTest::keyClicks(custom,"3250");QCOMPARE(first.customMinimumText,QStringLiteral("3250"));
    QCOMPARE(qobject_cast<QLineEdit*>(inputs.value("minimumSalary"))->text(),QStringLiteral("3250"));
}

void MultiSourceIncomeTest::socialConfirmCancelAndUnits()
{
    QWidget owner;MultiSourceIncomeState state;const auto inputs=Inputs(&owner);
    MultiSourceIncomePanel panel(inputs,state,QIcon());int changed=0;panel.changed=[&](){++changed;};
    const QString before=qobject_cast<QLineEdit*>(inputs.value("social"))->text();
    QTimer::singleShot(0,&panel,[](){
        if(auto dialog=qobject_cast<SocialContributionDialog*>(QApplication::activeModalWidget()))dialog->reject();
    });
    QVERIFY(!panel.OpenSocial());QCOMPARE(changed,0);QCOMPARE(qobject_cast<QLineEdit*>(inputs.value("social"))->text(),before);
    QVERIFY(state.social.regionId.isEmpty());
    QTimer::singleShot(0,&panel,[](){
        if(auto dialog=qobject_cast<SocialContributionDialog*>(QApplication::activeModalWidget()))
            dialog->findChild<QPushButton*>("socialConfirm")->click();
    });
    QVERIFY(panel.OpenSocial());QCOMPARE(changed,1);QVERIFY(state.social.IsValid());
    const auto expected=SocialContribution::Calculate(state.social,0);
    QCOMPARE(qobject_cast<QLineEdit*>(inputs.value("social"))->text(),QString::number(expected.employeeSocial/100.0,'f',2));
    QCOMPARE(qobject_cast<QLineEdit*>(inputs.value("fund"))->text(),QString::number(expected.employeeHousing/100.0,'f',2));
    panel.SetUnit(SmartTaxRequest::TenThousandYuan);
    QTimer::singleShot(0,&panel,[](){
        if(auto dialog=qobject_cast<SocialContributionDialog*>(QApplication::activeModalWidget()))
            dialog->findChild<QPushButton*>("socialConfirm")->click();
    });
    QVERIFY(panel.OpenSocial());QCOMPARE(changed,2);
    QCOMPARE(qobject_cast<QLineEdit*>(inputs.value("social"))->text(),QString::number(expected.employeeSocial/1000000.0,'f',6));
}

void MultiSourceIncomeTest::deductionMonthlyConfirmCancel()
{
    QWidget owner;MultiSourceIncomeState state;const auto inputs=Inputs(&owner);
    MultiSourceIncomePanel panel(inputs,state,QIcon());int changed=0;panel.changed=[&](){++changed;};
    const QString before=qobject_cast<QLineEdit*>(inputs.value("special"))->text();
    QTimer::singleShot(0,&panel,[](){
        if(auto dialog=qobject_cast<DeductionItemsDialog*>(QApplication::activeModalWidget()))dialog->reject();
    });
    QVERIFY(!panel.OpenDeductions());QCOMPARE(changed,0);
    QCOMPARE(qobject_cast<QLineEdit*>(inputs.value("special"))->text(),before);
    QTimer::singleShot(0,&panel,[](){
        if(auto dialog=qobject_cast<DeductionItemsDialog*>(QApplication::activeModalWidget())) {
            QTimer::singleShot(20,dialog,[](){
                if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))box->button(QMessageBox::Yes)->click();
            });
            dialog->findChild<QPushButton*>("deductionConfirm")->click();
        }
    });
    QVERIFY(panel.OpenDeductions());QCOMPARE(changed,1);QVERIFY(state.deductions.confirmed);
    QVERIFY(state.deductions.result.monthlySpecialCents!=state.deductions.result.previewMonthlyCents);
    QCOMPARE(qobject_cast<QLineEdit*>(inputs.value("special"))->text(),QString::number(state.deductions.result.monthlySpecialCents/100.0,'f',2));
}

void MultiSourceIncomeTest::stalePopupAndManualOverride()
{
    QWidget owner;MultiSourceIncomeState state;const auto inputs=Inputs(&owner);
    MultiSourceIncomePanel panel(inputs,state,QIcon());quint64 revision=0;panel.revision=[&](){return revision;};
    const QString before=qobject_cast<QLineEdit*>(inputs.value("social"))->text();
    QTimer::singleShot(0,&panel,[&](){
        ++revision;
        if(auto dialog=qobject_cast<SocialContributionDialog*>(QApplication::activeModalWidget()))
            dialog->findChild<QPushButton*>("socialConfirm")->click();
    });
    QVERIFY(!panel.OpenSocial());QCOMPARE(qobject_cast<QLineEdit*>(inputs.value("social"))->text(),before);
    QVERIFY(state.social.regionId.isEmpty());
    QTimer::singleShot(0,&panel,[](){
        if(auto dialog=qobject_cast<SocialContributionDialog*>(QApplication::activeModalWidget()))
            dialog->findChild<QPushButton*>("socialConfirm")->click();
    });
    QVERIFY(panel.OpenSocial());QVERIFY(!state.social.regionId.isEmpty());
    auto edit=qobject_cast<QLineEdit*>(inputs.value("social"));panel.show();edit->setFocus();
    QTest::keyClicks(edit,"1");QVERIFY(state.social.regionId.isEmpty());
    panel.canEdit=[](){return false;};QVERIFY(!panel.OpenSocial());QVERIFY(!panel.OpenDeductions());
}

void MultiSourceIncomeTest::minimumConfirmationAndUnitDraft()
{
    QWidget owner;MultiSourceIncomeState state;const auto inputs=Inputs(&owner);
    MultiSourceIncomePanel panel(inputs,state,QIcon());QString field,error;
    panel.localMinimumRequested=[](){return true;};
    panel.findChild<QRadioButton*>("multiSourceSalaryFloor_1")->click();
    QVERIFY(!panel.Validate(&field,&error));QCOMPARE(field,QStringLiteral("minimumSalary"));
    QVERIFY(!panel.ConfirmLocalMinimum(0));QVERIFY(panel.ConfirmLocalMinimum(3500));
    QVERIFY(panel.Validate(&field,&error));
    QCOMPARE(qobject_cast<QLineEdit*>(inputs.value("minimumSalary"))->text(),QStringLiteral("3500.00"));
    panel.findChild<QRadioButton*>("multiSourceSalaryFloor_2")->click();
    QVERIFY(!panel.Validate(&field,&error));
    auto custom=panel.findChild<QLineEdit*>("multiSourceCustomMinimum");panel.show();custom->setFocus();QTest::keyClicks(custom,"3200");
    QVERIFY(panel.Validate(&field,&error));panel.SetUnit(SmartTaxRequest::TenThousandYuan);
    QCOMPARE(custom->text(),QStringLiteral("0.320000"));
    QCOMPARE(qobject_cast<QLineEdit*>(inputs.value("minimumSalary"))->text(),QStringLiteral("0.320000"));
    panel.SetUnit(SmartTaxRequest::Yuan);QCOMPARE(custom->text(),QStringLiteral("3200.00"));
    const QString preserved=custom->text();
    panel.localMinimumRequested=[](){return false;};
    panel.findChild<QRadioButton*>("multiSourceSalaryFloor_1")->click();
    QCOMPARE(qobject_cast<QComboBox*>(inputs.value("salaryFloor"))->currentData().toInt(),2);
    QCOMPARE(custom->text(),preserved);
    panel.localMinimumRequested=[](){return true;};
    panel.findChild<QRadioButton*>("multiSourceSalaryFloor_1")->click();panel.CancelLocalMinimum();
    QCOMPARE(qobject_cast<QComboBox*>(inputs.value("salaryFloor"))->currentData().toInt(),2);
}

void MultiSourceIncomeTest::minimumScreenshotSnapshot()
{
    // Independent transcription of the two customer screenshots. Blank tiers
    // are intentionally blank, including the displayed Inner Mongolia values.
    const QString snapshot=QStringLiteral(
        "北京,2540,,,;天津,2510,,,;河北,2200,2000,1800,;山西,2150,2050,1950,;"
        "内蒙古,2270,2200,2140,;辽宁,2100,1900,1700,;吉林,2120,1920,1780,;黑龙江,2080,1850,1750,;"
        "上海,2740,,,;江苏,2490,2260,2010,;浙江,2490,2260,2010,;安徽,2320,2170,2100,2000;"
        "福建,2265,2195,2045,1895;江西,2000,1870,1740,;山东,2400,2210,2020,;河南,2100,2000,1800,;"
        "湖北,2210,1950,1800,;湖南,2200,2000,1800,;广东,2500,2080,1850,1750;深圳,2520,,,;"
        "广西,2200,2040,1870,;海南,2010,1850,,;重庆,2330,2200,,;四川,2330,2200,,;"
        "贵州,2130,1980,1890,;云南,2170,2020,1870,;西藏,2100,,,;陕西,2160,2050,1950,;"
        "甘肃,2020,1960,1910,1850;青海,2080,,,;宁夏,2335,2080,,;新疆,2070,1890,1750,");
    MultiSourceMinimumWageDialog dialog(QStringLiteral("吉林"));
    auto table=dialog.findChild<QTableWidget*>("multiSourceMinimumTable");QVERIFY(table);
    const auto rows=snapshot.split(';');QCOMPARE(table->rowCount(),32);QCOMPARE(table->columnCount(),5);
    QCOMPARE(rows.size(),table->rowCount());
    for(int row=0;row<rows.size();++row) {
        const auto columns=rows[row].split(',');QCOMPARE(columns.size(),5);
        for(int column=0;column<5;++column)QCOMPARE(table->item(row,column)->text(),columns[column]);
    }
    QCOMPARE(table->currentRow(),6);
    QVERIFY(dialog.findChild<QLabel*>("multiSourceMinimumRegion")->text().endsWith(QStringLiteral("吉林")));
    QVERIFY(dialog.SelectedRegion().isEmpty());QCOMPARE(dialog.SelectedMinimumYuan(),0.0);
    QCOMPARE(table->editTriggers(),QAbstractItemView::EditTriggers(QAbstractItemView::NoEditTriggers));
}

void MultiSourceIncomeTest::minimumPopupFirstTierCancelAndUnits()
{
    QWidget owner;MultiSourceIncomeState state;const auto inputs=Inputs(&owner);
    MultiSourceIncomePanel panel(inputs,state,QIcon());panel.resize(950,226);panel.show();
    int changed=0;panel.changed=[&](){++changed;};bool mouse=false;
    auto floor=qobject_cast<QComboBox*>(inputs.value("salaryFloor"));
    auto minimum=qobject_cast<QLineEdit*>(inputs.value("minimumSalary"));
    auto local=panel.findChild<QRadioButton*>("multiSourceSalaryFloor_1");
    QTimer::singleShot(0,&panel,[&](){mouse=DoubleClickMinimum(6,2);});
    local->click();QVERIFY(mouse);QCOMPARE(floor->currentData().toInt(),1);
    QCOMPARE(state.localMinimumRegion,QStringLiteral("吉林"));QCOMPARE(state.localMinimumYuan,2120.0);
    QCOMPARE(minimum->text(),QStringLiteral("2120.00"));QCOMPARE(changed,1);
    auto custom=panel.findChild<QLineEdit*>("multiSourceCustomMinimum");QVERIFY(!custom->isEnabled());
    QVERIFY(local->toolTip().contains(QStringLiteral("吉林")));
    QCOMPARE(local->text(),QStringLiteral("当地要求的最低工资(2120元)"));
    QVERIFY(custom->text().isEmpty());
    int reopenedRow=-1;
    QTimer::singleShot(0,&panel,[&](){
        auto dialog=dynamic_cast<MultiSourceMinimumWageDialog*>(QApplication::activeModalWidget());
        if(dialog) {
            auto table=dialog->findChild<QTableWidget*>("multiSourceMinimumTable");reopenedRow=table->currentRow();
            table->setCurrentCell(8,0);dialog->reject();
        }
    });
    local->click();QCOMPARE(reopenedRow,6);QCOMPARE(changed,1);
    QCOMPARE(floor->currentData().toInt(),1);QCOMPARE(state.localMinimumRegion,QStringLiteral("吉林"));
    QCOMPARE(minimum->text(),QStringLiteral("2120.00"));
    panel.findChild<QRadioButton*>("multiSourceSalaryFloor_2")->click();custom->setFocus();QTest::keyClicks(custom,"3200");
    QTimer::singleShot(0,&panel,[](){if(auto dialog=QApplication::activeModalWidget())dialog->close();});
    local->click();QCOMPARE(floor->currentData().toInt(),2);QCOMPARE(custom->text(),QStringLiteral("3200"));
    panel.SetUnit(SmartTaxRequest::TenThousandYuan);
    QTimer::singleShot(0,&panel,[&](){mouse=DoubleClickMinimum(8,4);});
    local->click();QVERIFY(mouse);QCOMPARE(floor->currentData().toInt(),1);
    QCOMPARE(state.localMinimumRegion,QStringLiteral("上海"));QCOMPARE(state.localMinimumYuan,2740.0);
    QCOMPARE(minimum->text(),QStringLiteral("0.274000"));QCOMPARE(changed,2);
    panel.SetUnit(SmartTaxRequest::Yuan);QCOMPARE(minimum->text(),QStringLiteral("2740.00"));
    panel.findChild<QRadioButton*>("multiSourceSalaryFloor_2")->click();QCOMPARE(custom->text(),QStringLiteral("3200.00"));
}

void MultiSourceIncomeTest::minimumPopupStaleAndAuthorization()
{
    QWidget owner;MultiSourceIncomeState state;const auto inputs=Inputs(&owner);
    MultiSourceIncomePanel panel(inputs,state,QIcon());quint64 revision=0;int changed=0;
    panel.revision=[&](){return revision;};panel.changed=[&](){++changed;};
    auto local=panel.findChild<QRadioButton*>("multiSourceSalaryFloor_1");
    auto floor=qobject_cast<QComboBox*>(inputs.value("salaryFloor"));
    QTimer::singleShot(0,&panel,[&](){++revision;DoubleClickMinimum(6,0);});
    local->click();QCOMPARE(floor->currentData().toInt(),0);QVERIFY(!state.localMinimumConfirmed);QCOMPARE(changed,0);
    bool authorized=true;panel.canEdit=[&](){return authorized;};
    QTimer::singleShot(0,&panel,[&](){authorized=false;DoubleClickMinimum(6,0);});
    local->click();QCOMPARE(floor->currentData().toInt(),0);QVERIFY(!state.localMinimumConfirmed);
    QVERIFY(!panel.OpenMinimum());QCOMPARE(changed,0);
    authorized=true;
    QTimer::singleShot(0,&panel,[](){DoubleClickMinimum(31,3);});
    local->click();QCOMPARE(state.localMinimumRegion,QStringLiteral("新疆"));QCOMPARE(state.localMinimumYuan,2070.0);
    QCOMPARE(changed,1);QString field,error;QVERIFY(panel.Validate(&field,&error));
}

void MultiSourceIncomeTest::minimumPopupSceneDestroyed()
{
    QWidget owner;MultiSourceIncomeState state;const auto inputs=Inputs(&owner);
    auto panel=new MultiSourceIncomePanel(inputs,state,QIcon(),&owner);int changed=0;
    panel->changed=[&](){++changed;};QPointer<MultiSourceIncomePanel> guard(panel);
    auto local=panel->findChild<QRadioButton*>("multiSourceSalaryFloor_1");
    QTimer::singleShot(0,&owner,[&](){delete panel;DoubleClickMinimum(6,0);});
    local->click();QVERIFY(!guard);QVERIFY(!state.localMinimumConfirmed);QCOMPARE(changed,0);
}

void MultiSourceIncomeTest::fullResultFitsWithoutScrolling()
{
    const auto result=SmartTaxEngine::Calculate(Request(QJsonObject{{"gross",700000},{"social",2011.28},
        {"fund",2112.48},{"special",6583.67},{"region",1}}));QVERIFY(result.ok);
    const QString expected=ExpectedNarrative(result.detailHtml);
    QTextBrowser browser;browser.setStyleSheet("background:#103D6B;");browser.resize(950,282);browser.show();QTest::qWait(20);
    QVERIFY(MultiSourceIncomePanel::FitResult(&browser,result.detailHtml));
    QCOMPARE(browser.toPlainText(),expected);QCOMPARE(browser.verticalScrollBar()->maximum(),0);
    QCOMPARE(browser.horizontalScrollBar()->maximum(),0);
    QVERIFY(browser.toPlainText().contains(QStringLiteral("税后年收入")));
    const int normalSize=browser.property("multiSourcePreviewFontPixels").toInt();
    qInfo("Normal result: font=%d px, document=%0.0f, viewport=%d",normalSize,
          browser.document()->size().height(),browser.viewport()->height());
    browser.resize(650,220);QTest::qWait(20);QVERIFY(MultiSourceIncomePanel::FitResult(&browser,result.detailHtml));
    QVERIFY(browser.property("multiSourcePreviewFontPixels").toInt()<=normalSize);
    QCOMPARE(browser.toPlainText(),expected);QCOMPARE(browser.verticalScrollBar()->maximum(),0);
    qInfo("Compact result: font=%d px, document=%0.0f, viewport=%d",
          browser.property("multiSourcePreviewFontPixels").toInt(),browser.document()->size().height(),browser.viewport()->height());
}

void MultiSourceIncomeTest::mainWindowFullTextAndVisibility()
{
    MainWindow window;window.show();auto workspace=Workspace(window);QVERIFY(workspace);
    const auto expected=SmartTaxEngine::Calculate(Request(QJsonObject{{"gross",700000},{"social",2011.28},
        {"fund",2112.48},{"special",6583.67},{"region",1}}));QVERIFY(expected.ok);
    for(const QSize& size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QVERIFY(workspace->OpenScenario("multi-source-income"));QTest::qWait(80);
        workspace->findChild<QPushButton*>("smartTaxClearResult")->click();QVERIFY(workspace->ResultHtml().isEmpty());
        auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");
        auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(outer && form);
        auto browser=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(browser);
        auto report=workspace->findChild<QPushButton*>("smartTaxOpenReport");QVERIFY(report);QVERIFY(report->isHidden());
        auto footer=workspace->findChild<QWidget*>("multiSourceFooter");QVERIFY(footer);
        QCOMPARE(outer->verticalScrollBar()->maximum(),0);QCOMPARE(form->verticalScrollBar()->maximum(),0);
        QVERIFY(Inside(footer,form->viewport()));QVERIFY(Inside(browser,form->viewport()));
        FillReference(workspace);auto calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();
        QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);QVERIFY(!workspace->ResultHtml().isEmpty());
        QTest::qWait(30);
        QCOMPARE(browser->toPlainText(),ExpectedNarrative(expected.detailHtml));
        QVERIFY(!browser->toPlainText().contains(QStringLiteral("原版计算过程与说明")));
        QVERIFY(report->isHidden());QVERIFY(workspace->ResultHtml().contains(QStringLiteral("原版计算过程与说明")));
        QCOMPARE(browser->property("revealProgress").toInt(),100);QVERIFY(browser->property("multiSourcePreviewFits").toBool());
        QCOMPARE(browser->verticalScrollBar()->maximum(),0);QCOMPARE(browser->horizontalScrollBar()->maximum(),0);
        QCOMPARE(form->verticalScrollBar()->maximum(),0);QCOMPARE(outer->verticalScrollBar()->maximum(),0);
        QVERIFY(Inside(browser,form->viewport()));QVERIFY(Inside(footer,form->viewport()));
        for(auto link:footer->findChildren<QPushButton*>()) {
            QVERIFY(Inside(link,form->viewport()));QVERIFY(link->fontMetrics().width(link->text())<=link->width()-2);
        }
        QVERIFY(Inside(workspace->findChild<QWidget*>("smartTaxMultiSourceFields"),form->viewport()));
        QVERIFY(Inside(form,outer->viewport()));
        QVERIFY(std::ceil(browser->document()->size().height())<=browser->viewport()->height());
        qInfo()<<"MAIN_MULTI_SOURCE"<<size<<"form"<<form->viewport()->size()<<"result"<<browser->size()
            <<"font"<<browser->property("multiSourcePreviewFontPixels")<<"doc"<<browser->document()->size();
        QTemporaryDir output;QString error;QVERIFY(workspace->SaveResult(output.filePath("original.html"),&error));
        QFile file(output.filePath("original.html"));QVERIFY(file.open(QIODevice::ReadOnly));QCOMPARE(file.readAll(),workspace->ResultHtml().toUtf8());
    }
}

void MultiSourceIncomeTest::mainWindowOriginalOracle()
{
    QFile file(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
    MainWindow window;window.resize(1248,828);window.show();auto workspace=Workspace(window);QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("multi-source-income"));QTest::qWait(60);int compared=0;
    auto panel=dynamic_cast<MultiSourceIncomePanel*>(workspace->findChild<QWidget*>("smartTaxMultiSourceFields"));QVERIFY(panel);
    for(const auto& sampleValue:QJsonDocument::fromJson(file.readAll()).array()) {
        const auto sample=sampleValue.toObject();if(sample["scenario"]!="multi-source-income")continue;
        const auto request=Request(sample["input"].toObject());
        const auto expected=SmartTaxEngine::Calculate(request);QVERIFY(expected.ok);
        const int mode=int(request.values["salaryFloor"]);
        if(mode==1)QVERIFY(panel->ConfirmLocalMinimum(request.values["minimumSalary"]));
        auto floor=workspace->findChild<QComboBox*>("smartTaxInput_salaryFloor");floor->setCurrentIndex(floor->findData(mode));
        if(mode==2) {
            auto custom=workspace->findChild<QLineEdit*>("multiSourceCustomMinimum");custom->setFocus();custom->selectAll();
            QTest::keyClicks(custom,QString::number(request.values["minimumSalary"],'f',2));
        }
        for(auto it=request.values.begin();it!=request.values.end();++it) {
            if(it.key()=="minimumSalary" || it.key()=="salaryFloor")continue;
            if(auto edit=workspace->findChild<QLineEdit*>("smartTaxInput_"+it.key()))edit->setText(QString::number(it.value(),'f',2));
            if(auto choice=workspace->findChild<QComboBox*>("smartTaxInput_"+it.key()))choice->setCurrentIndex(choice->findData(it.value()));
        }
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();QTRY_VERIFY(calculate->isEnabled());
        QVERIFY(!workspace->ResultHtml().isEmpty());auto browser=workspace->findChild<QTextBrowser*>("smartTaxResult");
        QCOMPARE(browser->toPlainText(),ExpectedNarrative(expected.detailHtml));
        QVERIFY(workspace->findChild<QPushButton*>("smartTaxOpenReport")->isHidden());
        QVERIFY(browser->property("multiSourcePreviewFits").toBool());QCOMPARE(browser->verticalScrollBar()->maximum(),0);
        QCOMPARE(window.findChild<QScrollArea*>("smartTaxScrollArea")->verticalScrollBar()->maximum(),0);
        QCOMPARE(workspace->findChild<QScrollArea*>("smartTaxFormScroll")->verticalScrollBar()->maximum(),0);
        for(QTextBlock block=browser->document()->begin();block.isValid();block=block.next()) {
            auto layout=block.layout();for(int line=1;line<layout->lineCount();++line) {
                const auto previous=layout->lineAt(line-1),current=layout->lineAt(line);
                QVERIFY(current.y()+0.01>=previous.y()+previous.height());
            }
        }
        ++compared;
    }
    QCOMPARE(compared,18);qInfo("Compared %d complete original outputs in the actual 1248x828 main window",compared);
}

void MultiSourceIncomeTest::mainWindowDraftsUnitsAndExitRestoration()
{
    MainWindow window;window.resize(1248,828);window.show();auto workspace=Workspace(window);QVERIFY(workspace);
    auto browser=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(browser);
    const auto vertical=browser->verticalScrollBarPolicy(),horizontal=browser->horizontalScrollBarPolicy();
    QVERIFY(workspace->OpenScenario("multi-source-income"));FillReference(workspace);
    workspace->findChild<QRadioButton*>("multiSourceSalaryFloor_2")->click();
    auto custom=workspace->findChild<QLineEdit*>("multiSourceCustomMinimum");custom->setFocus();QTest::keyClicks(custom,"3200");
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");unit->setCurrentIndex(1);
    QCOMPARE(custom->text(),QStringLiteral("0.320000"));
    for(const QString& id:{QStringLiteral("salary"),QStringLiteral("annual-planning"),QStringLiteral("bonus-planning"),
            QStringLiteral("boss-income"),QStringLiteral("salary-raise"),QStringLiteral("batch-planning")}) {
        QVERIFY(workspace->OpenScenario(id));QTest::qWait(20);
        if(id=="salary-raise" || id=="bonus-planning")
            QVERIFY2(!workspace->findChild<QPushButton*>("smartTaxOpenReport")->isHidden(),qPrintable(id));
        if(id=="boss-income")
            QVERIFY(workspace->findChild<QPushButton*>("smartTaxOpenReport")->isHidden());
        if(id=="salary") {
            auto panel=workspace->findChild<QWidget*>("salaryMeasurementPanel");
            QVERIFY(panel && !panel->isHidden());
            QVERIFY(!workspace->findChild<QPushButton*>("smartTaxOpenReport")->isVisible());
        }
        if(id=="boss-income" || id=="salary-raise") {
            QCOMPARE(browser->verticalScrollBarPolicy(),Qt::ScrollBarAlwaysOff);
            QCOMPARE(browser->horizontalScrollBarPolicy(),Qt::ScrollBarAlwaysOff);
        } else {
            QVERIFY2(browser->verticalScrollBarPolicy()==vertical,qPrintable(id));
            QCOMPARE(browser->verticalScrollBarPolicy(),vertical);QCOMPARE(browser->horizontalScrollBarPolicy(),horizontal);
        }
        QVERIFY(!browser->property("multiSourceOriginalHtml").isValid());QVERIFY(!browser->property("multiSourcePreviewFits").isValid());
        QVERIFY(!workspace->findChild<QWidget*>("smartTaxMultiSourceFields"));
        QVERIFY(workspace->OpenScenario("multi-source-income"));QTest::qWait(20);
        QVERIFY(workspace->findChild<QPushButton*>("smartTaxOpenReport")->isHidden());
        custom=workspace->findChild<QLineEdit*>("multiSourceCustomMinimum");QCOMPARE(custom->text(),QStringLiteral("0.320000"));
        QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_gross")->text(),QStringLiteral("70.000000"));
        QCOMPARE(workspace->findChild<QComboBox*>("smartTaxInput_salaryFloor")->currentData().toInt(),2);
        QVERIFY(custom->isEnabled());
    }
    unit->setCurrentIndex(0);QCOMPARE(custom->text(),QStringLiteral("3200.00"));
}

void MultiSourceIncomeTest::mainWindowPopupLifecycle()
{
    MainWindow window;window.resize(1248,828);window.show();auto workspace=Workspace(window);QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("multi-source-income"));
    QTimer::singleShot(0,&window,[](){DoubleClickMinimum(6,2);});
    workspace->findChild<QRadioButton*>("multiSourceSalaryFloor_1")->click();
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_minimumSalary")->text(),QStringLiteral("2120.00"));
    QTimer::singleShot(0,&window,[](){
        if(auto dialog=qobject_cast<SocialContributionDialog*>(QApplication::activeModalWidget()))dialog->findChild<QPushButton*>("socialConfirm")->click();
    });
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_social")->click();
    const QString social=workspace->findChild<QLineEdit*>("smartTaxInput_social")->text();
    QTimer::singleShot(0,&window,[](){
        if(auto dialog=qobject_cast<DeductionItemsDialog*>(QApplication::activeModalWidget())) {
            QTimer::singleShot(20,dialog,[](){if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))box->button(QMessageBox::Yes)->click();});
            dialog->findChild<QPushButton*>("deductionConfirm")->click();
        }
    });
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_special")->click();
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_special")->text(),QStringLiteral("8900.00"));
    QVERIFY(workspace->OpenScenario("annual-planning"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_special")->text(),QStringLiteral("3000"));
    QVERIFY(workspace->OpenScenario("multi-source-income"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_social")->text(),social);
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_minimumSalary")->text(),QStringLiteral("2120.00"));
    QTimer::singleShot(0,&window,[&](){
        auto dialog=dynamic_cast<MultiSourceMinimumWageDialog*>(QApplication::activeModalWidget());
        if(dialog){workspace->OpenScenario("salary");DoubleClickMinimum(8,0);}
    });
    workspace->findChild<QRadioButton*>("multiSourceSalaryFloor_1")->click();
    QVERIFY(workspace->OpenScenario("multi-source-income"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_minimumSalary")->text(),QStringLiteral("2120.00"));
}

void MultiSourceIncomeTest::mainWindowErrorsPermissionAndStaleReplies()
{
    WorkAuthorization authorization;authorization.Grant({"smart-tax"},60000);
    MainWindow window(nullptr,&authorization);window.show();auto workspace=Workspace(window);QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("multi-source-income"));FillReference(workspace);
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");
    auto gross=workspace->findChild<QLineEdit*>("smartTaxInput_gross");
    gross->setText("bad");calculate->click();QVERIFY(workspace->ResultHtml().isEmpty());
    FillReference(workspace);calculate->click();gross->setText("700001");
    QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
    calculate->click();QVERIFY(workspace->OpenScenario("salary"));QTRY_VERIFY(calculate->isEnabled());
    QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(workspace->OpenScenario("multi-source-income"));
    FillReference(workspace);authorization.Deny();calculate->click();QVERIFY(workspace->ResultHtml().isEmpty());
    auto panel=dynamic_cast<MultiSourceIncomePanel*>(workspace->findChild<QWidget*>("smartTaxMultiSourceFields"));
    QVERIFY(panel);QVERIFY(!panel->OpenMinimum());
    authorization.Grant({"smart-tax"},60000);calculate->click();authorization.Deny();
    QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
    authorization.Grant({"smart-tax"},60000);calculate->click();QTRY_VERIFY(calculate->isEnabled());
    QVERIFY(!workspace->ResultHtml().isEmpty());
    auto clear=workspace->findChild<QPushButton*>("smartTaxClearResult");QVERIFY(clear);clear->click();
    QVERIFY(workspace->ResultHtml().isEmpty());QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_gross")->text(),QStringLiteral("700000"));
    QVERIFY(workspace->findChild<QPushButton*>("smartTaxOpenReport")->isHidden());
}

void MultiSourceIncomeTest::mainWindowMaterials()
{
    MainWindow window;window.show();auto workspace=Workspace(window);QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("multi-source-income"));
    auto footer=workspace->findChild<QWidget*>("multiSourceFooter");QVERIFY(footer);
    const auto links=footer->findChildren<QPushButton*>();QCOMPARE(links.size(),5);
    bool missing=false;
    for(auto link:links)if(link->text().contains(QStringLiteral("一家公司"))) {
        QVERIFY(!link->isEnabled());QVERIFY(!link->toolTip().isEmpty());missing=true;
    }
    QVERIFY(missing);
    for(const QString& id:{QStringLiteral("article-1-15-1"),QStringLiteral("article-1-16"),QStringLiteral("article-1-17"),
            QStringLiteral("article-1-5"),QStringLiteral("article-1-6"),QStringLiteral("article-1-38"),
            QStringLiteral("article-1-31"),QStringLiteral("article-1-36")})QVERIFY2(workspace->HasLibraryArticle(id),qPrintable(id));
}

void MultiSourceIncomeTest::nativeCapture()
{
    const QString directory=QString::fromLocal8Bit(qgetenv("SYY_MULTI_SOURCE_CAPTURE"));
    if(directory.isEmpty())QSKIP("Set SYY_MULTI_SOURCE_CAPTURE for the single batched native capture round.");
    QVERIFY(QDir().mkpath(directory));MainWindow window;window.show();auto workspace=Workspace(window);QVERIFY(workspace);
    for(const QSize& size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QVERIFY(workspace->OpenScenario("multi-source-income"));QTest::qWait(100);
        workspace->findChild<QRadioButton*>("multiSourceSalaryFloor_0")->click();
        workspace->findChild<QPushButton*>("smartTaxClearResult")->click();QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(window.grab().save(directory+QString("/empty-%1.png").arg(size.width())));
        FillReference(workspace);auto calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();
        QTRY_VERIFY(calculate->isEnabled());QTest::qWait(80);
        QVERIFY(window.grab().save(directory+QString("/result-%1.png").arg(size.width())));
        bool chosen=false;
        QTimer::singleShot(0,&window,[&](){chosen=DoubleClickMinimum(0,0);});
        workspace->findChild<QToolButton*>("multiSourceEditMinimum")->click();QVERIFY(chosen);QTest::qWait(40);
        QVERIFY(window.grab().save(directory+QString("/local-choice-%1.png").arg(size.width())));
        workspace->findChild<QRadioButton*>("multiSourceSalaryFloor_2")->click();
        auto custom=workspace->findChild<QLineEdit*>("multiSourceCustomMinimum");custom->setFocus();custom->selectAll();
        QTest::keyClicks(custom,"3200");QTest::qWait(40);
        QVERIFY(window.grab().save(directory+QString("/custom-choice-%1.png").arg(size.width())));
    }
    bool minimum=false,social=false,special=false;
    QTimer::singleShot(0,&window,[&](){if(auto dialog=QApplication::activeModalWidget()){
        if(auto table=dialog->findChild<QTableWidget*>("multiSourceMinimumTable"))table->setCurrentCell(6,0);
        minimum=dialog->grab().save(directory+"/minimum.png");dialog->close();
    }});
    workspace->findChild<QRadioButton*>("multiSourceSalaryFloor_1")->click();QVERIFY(minimum);
    QTimer::singleShot(0,&window,[&](){if(auto dialog=QApplication::activeModalWidget()){social=dialog->grab().save(directory+"/social.png");dialog->close();}});
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_social")->click();QVERIFY(social);
    QTimer::singleShot(0,&window,[&](){if(auto dialog=QApplication::activeModalWidget()){special=dialog->grab().save(directory+"/special.png");dialog->close();}});
    workspace->findChild<QToolButton*>("smartTaxFieldHelp_special")->click();QVERIFY(special);
}

QTEST_MAIN(MultiSourceIncomeTest)
#include "multi-source-income-test.moc"
