#include "individualcompanypanel.h"
#include "smarttaxengine.h"
#include "smarttaxworkspace.h"
#include "mainwindow.h"
#include "startupappearance.h"
#include <QtTest>
#include <QCheckBox>
#include <QCryptographicHash>
#include <QDesktopServices>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollBar>
#include <QScrollArea>
#include <QStyleOptionButton>
#include <QTemporaryDir>
#include <QTimer>

class IndividualCompanyUrlRecorder : public QObject {
    Q_OBJECT
public:
    QUrl opened;
public slots:
    void Capture(const QUrl& url) {opened=url;}
};

class IndividualCompanyTest : public QObject {
    Q_OBJECT
private slots:
    void originalOutputOracle();
    void originalErrorsAndUnits();
    void privateRadioMapping();
    void borrowedHostRestoration();
    void privateDialogTransactions();
    void yuanDraftMigration();
    void workspaceLifecycle();
    void fullResultsFit();
    void workspaceDialogs();
};

static QMap<QString,QWidget*> Fields(QWidget* parent) {
    QMap<QString,QWidget*> fields;
    for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id=="individual-company")
        for(const auto& field:scenario.fields) {
            if(field.kind==SmartTaxField::Choice) {
                auto combo=new QComboBox(parent);
                for(int i=0;i<field.options.size();++i)combo->addItem(field.options[i],field.optionValues[i]);
                combo->setCurrentIndex(combo->findData(field.defaultValue));fields[field.id]=combo;
            } else {auto edit=new QLineEdit(QString::number(field.defaultValue),parent);fields[field.id]=edit;}
        }
    return fields;
}

static IndividualCompanyPanel* Panel(SmartTaxWorkspace* workspace) {
    return static_cast<IndividualCompanyPanel*>(workspace->findChild<QWidget*>("individualCompanyPanel"));
}
static SmartTaxRequest Reference() {
    SmartTaxRequest request;request.scenarioId="individual-company";
    request.values={{"gross",456444},{"cost",0},{"payment",1},{"region",1},{"individualSocial",0},
        {"companySalary",0},{"salary",10000},{"bonus",30000},{"social",402.26},{"fund",168},{"special",5833.67}};
    return request;
}
static void Fill(SmartTaxWorkspace* workspace,const SmartTaxRequest& request) {
    for(auto it=request.values.constBegin();it!=request.values.constEnd();++it) {
        QWidget* field=Panel(workspace)->findChild<QWidget*>("smartTaxInput_"+it.key());
        if(auto edit=qobject_cast<QLineEdit*>(field))edit->setText(QString::number(it.value(),'f',2));
        else if(auto combo=qobject_cast<QComboBox*>(field))combo->setCurrentIndex(combo->findData(it.value()));
    }
}
static void Capture(QWidget* widget,const QString& name) {
    const QString directory=QString::fromLocal8Bit(qgetenv("SYY_INDIVIDUAL_COMPANY_CAPTURE_DIR"));
    if(directory.isEmpty())return;
    QDir().mkpath(directory);QVERIFY(widget->grab().save(directory+"/"+name+".png"));
}

static void ConfirmDeductions(QDialog* dialog,QMessageBox::StandardButton answer=QMessageBox::Yes) {
    // Exercise the existing qualification question explicitly with synthetic data.
    // A missing question must fail and close the test dialog instead of hanging.
    bool answered=false,timedOut=false;QTimer responder,deadline;
    responder.setInterval(10);deadline.setSingleShot(true);
    QObject::connect(&responder,&QTimer::timeout,[&](){
        if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))
            if(box->parentWidget()==dialog && box->windowTitle()==QStringLiteral("扣除资格复核") &&
                box->text()==QStringLiteral("请核对家庭与住房条件、医疗票据，以及年金和商业保险的产品资格、适用地区和工资比例。当前面板只有金额，无法自动判断这些条件。确认已核对并用于本次年度测算？") &&
                box->standardButtons()==(QMessageBox::Yes|QMessageBox::No) &&
                box->defaultButton()==box->button(QMessageBox::No) && box->button(answer) &&
                box->buttonRole(box->button(answer))==(answer==QMessageBox::Yes?QMessageBox::YesRole:QMessageBox::NoRole)) {
                answered=true;box->button(answer)->click();
            }
    });
    QObject::connect(&deadline,&QTimer::timeout,[&](){
        timedOut=true;
        if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))box->reject();
        dialog->reject();
    });
    responder.start();deadline.start(2000);
    dialog->findChild<QPushButton*>("deductionConfirm")->click();
    responder.stop();deadline.stop();
    if(!answered)dialog->reject();
    QVERIFY2(answered && !timedOut,"Expected deduction qualification confirmation was not answered");
}

void IndividualCompanyTest::originalOutputOracle() {
    QFile file(QFINDTESTDATA("smart-tax-restoration/worker-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
    int count=0;
    for(const auto item:QJsonDocument::fromJson(file.readAll()).array()) {
        const auto test=item.toObject();if(test["scenario"].toString()!="individual-company")continue;
        SmartTaxRequest request;request.scenarioId="individual-company";request.unit=SmartTaxRequest::Yuan;
        const auto input=test["input"].toObject();for(auto it=input.begin();it!=input.end();++it)request.values[it.key()]=it.value().toDouble();
        const auto result=SmartTaxEngine::Calculate(request);QVERIFY2(result.ok,qPrintable(result.error));
        const int start=result.detailHtml.indexOf("'>")+2;
        const QString output=result.detailHtml.mid(start,result.detailHtml.size()-start-6);
        QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(output.toUtf8(),QCryptographicHash::Sha256).toHex()),test["sha256"].toString());
        // Both preview sizes preserve every character, including figures and punctuation.
        for(int size:{13,14}) {
            QTextDocument original,preview;original.setHtml(result.detailHtml);
            preview.setHtml(IndividualCompanyPanel::PreviewHtml(result.detailHtml,size));
            const QString heading=QStringLiteral("原版计算过程与说明\n");
            QVERIFY(original.toPlainText().startsWith(heading));
            QCOMPARE(preview.toPlainText(),original.toPlainText().mid(heading.size()));
        }
        ++count;
    }
    QCOMPARE(count,216);
}

void IndividualCompanyTest::privateRadioMapping() {
    QWidget host;auto fields=Fields(&host);IndividualCompanyState state;
    IndividualCompanyPanel panel(fields,state,QIcon(),&host);
    QCOMPARE(fields.size(),11);
    for(const QString& id:QStringList{"individualSocial","companySalary"}) {
        auto combo=qobject_cast<QComboBox*>(fields.value(id));QVERIFY(combo);
        auto group=panel.findChild<QButtonGroup*>("individualCompanyOptions_"+id);QVERIFY(group);
        QCOMPARE(group->checkedId(),combo->currentData().toInt());QVERIFY(combo->isHidden());
        for(int index=0;index<3;++index) {
            group->button(index)->click();QCOMPARE(combo->currentData().toInt(),index);
            int checked=0;for(auto button:group->buttons())checked+=button->isChecked()?1:0;QCOMPARE(checked,1);
        }
        combo->setCurrentIndex(0);QCOMPARE(group->checkedId(),0);
    }
}

void IndividualCompanyTest::originalErrorsAndUnits() {
    SmartTaxRequest request;request.scenarioId="individual-company";
    request.values={{"gross",300000},{"cost",100000},{"region",0},{"payment",0},{"individualSocial",0},
        {"companySalary",0},{"salary",10000},{"bonus",36000},{"social",1000},{"fund",500},{"special",2000}};
    const auto valid=SmartTaxEngine::Calculate(request);QVERIFY(valid.ok);
    SmartTaxRequest wan=request;wan.unit=SmartTaxRequest::TenThousandYuan;
    for(const QString& id:QStringList{"gross","cost","salary","bonus","social","fund","special"})wan.values[id]/=10000;
    const auto same=SmartTaxEngine::Calculate(wan);QVERIFY(same.ok);QCOMPARE(same.detailHtml,valid.detailHtml);
    auto bad=request;bad.values["gross"]=0;
    QCOMPARE(SmartTaxEngine::Calculate(bad).error,QStringLiteral("请输入一年的总收入"));
    bad=request;bad.values["salary"]=1499;
    QCOMPARE(SmartTaxEngine::Calculate(bad).error,QStringLiteral("填写的月工资，不足以支付个人承担的社保、公积金"));
    bad.values["salary"]=1500;QVERIFY(SmartTaxEngine::Calculate(bad).ok);
    bad=request;bad.values["companySalary"]=2;bad.values["salary"]=0;bad.values["social"]=0;bad.values["fund"]=0;
    QCOMPARE(SmartTaxEngine::Calculate(bad).error,QStringLiteral("请填写在其他单位上班的月工资"));
    bad.values["companySalary"]=0;bad.values["bonus"]=0;
    QCOMPARE(SmartTaxEngine::Calculate(bad).error,QStringLiteral("在本单位领取固定工资，工资和年终奖请至少填写一项"));
    bad=request;bad.values["gross"]=155999;
    QCOMPARE(SmartTaxEngine::Calculate(bad).error,QStringLiteral("一年的总收入，不足以支付老板全年的工资和年终奖"));
    bad.values["gross"]=156000;QVERIFY(SmartTaxEngine::Calculate(bad).ok);
    bad=request;bad.values["gross"]=-1;QVERIFY(!SmartTaxEngine::Calculate(bad).ok);
    bad=request;bad.values["companySalary"]=999;QVERIFY(!SmartTaxEngine::Calculate(bad).ok);
    bad=request;bad.values["gross"]=5000001;QVERIFY(!SmartTaxEngine::Calculate(bad).ok);
}

void IndividualCompanyTest::borrowedHostRestoration() {
    QWidget host;auto originalLayout=new QVBoxLayout(&host);
    auto actions=new QWidget(&host);auto actionLayout=new QHBoxLayout(actions);
    auto calculate=new QPushButton("original",actions);actionLayout->addWidget(calculate,2);
    auto result=new QTextBrowser(&host);originalLayout->addWidget(actions);originalLayout->addWidget(result,3);
    result->setMinimumSize(123,99);result->setMaximumSize(700,600);
    result->setStyleSheet("QTextBrowser{color:#123456}");result->document()->setDocumentMargin(9);
    result->document()->setDefaultStyleSheet("p{margin-bottom:7px}");
    const auto originalPolicy=result->sizePolicy();
    auto fields=Fields(&host);IndividualCompanyState state;
    auto panel=new IndividualCompanyPanel(fields,state,QIcon(),&host);panel->Adopt(actions,result);
    calculate->setText("changed");actionLayout->setStretch(0,1);result->setText("stale result");
    result->setProperty("individualCompanyPreviewFits",true);panel->ClearResult();
    QVERIFY(result->toPlainText().isEmpty());QVERIFY(!result->property("individualCompanyPreviewFits").isValid());
    panel->Release();delete panel;
    QCOMPARE(result->parentWidget(),&host);QCOMPARE(actions->parentWidget(),&host);
    QCOMPARE(originalLayout->indexOf(actions),0);QCOMPARE(originalLayout->indexOf(result),1);
    QCOMPARE(originalLayout->stretch(1),3);QCOMPARE(actionLayout->stretch(0),2);
    QCOMPARE(result->minimumSize(),QSize(123,99));QCOMPARE(result->maximumSize(),QSize(700,600));
    QCOMPARE(result->sizePolicy(),originalPolicy);QCOMPARE(calculate->text(),QString("original"));
    QCOMPARE(result->styleSheet(),QString("QTextBrowser{color:#123456}"));
    QCOMPARE(result->document()->documentMargin(),qreal(9));
    QCOMPARE(result->document()->defaultStyleSheet(),QString("p{margin-bottom:7px}"));
    QCOMPARE(result->verticalScrollBarPolicy(),Qt::ScrollBarAsNeeded);
}

void IndividualCompanyTest::yuanDraftMigration() {
    const QVariantMap old={{"_unit",1},{"gross","45.6444"},{"social","0.040226"},{"fund","0.0168"},
        {"special","0.583367"},{"cost","bad input"},{"salary","1"},{"bonus","3"},{"region",1},{"companySalary",2}};
    const auto converted=IndividualCompanyPanel::YuanDraft(old);
    QCOMPARE(converted.value("_unit").toInt(),0);QCOMPARE(converted.value("gross").toString(),QString("456444.00"));
    QCOMPARE(converted.value("social").toString(),QString("402.26"));QCOMPARE(converted.value("special").toString(),QString("5833.67"));
    QCOMPARE(converted.value("cost"),old.value("cost"));QCOMPARE(converted.value("companySalary"),old.value("companySalary"));
    QCOMPARE(IndividualCompanyPanel::YuanDraft(converted),converted);QCOMPARE(old.value("_unit").toInt(),1);
}

void IndividualCompanyTest::workspaceLifecycle() {
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);QVERIFY(workspace->OpenScenario("individual-books"));
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");unit->setCurrentIndex(1);
    auto otherGross=workspace->findChild<QLineEdit*>("smartTaxInput_gross");otherGross->setText("32.1234");
    auto originalResult=workspace->findChild<QTextBrowser*>("smartTaxResult");const auto wrap=originalResult->wordWrapMode();
    const auto scroll=originalResult->verticalScrollBarPolicy();const auto style=originalResult->styleSheet();
    QVERIFY(workspace->OpenScenario("individual-company"));QTest::qWait(50);QVERIFY(Panel(workspace)->isVisible());
    QVERIFY(unit->isHidden());QCOMPARE(unit->currentIndex(),0);unit->setCurrentIndex(1);QCOMPARE(unit->currentIndex(),0);
    QVERIFY(workspace->findChild<QPushButton*>("smartTaxBack")->isHidden());
    QVERIFY(workspace->findChild<QPushButton*>("smartTaxOpenReport")->isHidden());
    auto sidebar=window.findChild<QWidget*>("sidebarResources");QVERIFY(sidebar && sidebar->isVisible());
    auto articleButtons=sidebar->findChildren<QPushButton*>("sidebarResourceLink");QCOMPARE(articleButtons.size(),7);
    const auto footer=Panel(workspace)->findChildren<QPushButton*>("individualCompanyMaterial");QCOMPARE(footer.size(),5);
    articleButtons.append(footer);IndividualCompanyUrlRecorder recorder;
    for(auto button:articleButtons) {
        const auto id=button->property("resourceId").toString();QVERIFY(workspace->HasLibraryArticle(id));QVERIFY(button->isEnabled());
        QStyleOptionButton option;option.initFrom(button);option.text=button->text();
        const QRect contents=button->style()->subElementRect(QStyle::SE_PushButtonContents,&option,button);
        const QRect textRect=button->style()->itemTextRect(option.fontMetrics,contents,Qt::AlignCenter|Qt::TextShowMnemonic,
            button->isEnabled(),button->text());
        qInfo().noquote()<<"MATERIAL_TEXT_GEOMETRY"<<id<<button->text()<<"button="<<button->size()
            <<"contents="<<contents<<"text="<<textRect;
        QVERIFY2(contents.contains(textRect),qPrintable(button->text()+" text exceeds styled content rectangle"));
        recorder.opened=QUrl();QDesktopServices::setUrlHandler("file",&recorder,"Capture");
        button->click();QDesktopServices::unsetUrlHandler("file");
        QVERIFY(QFileInfo::exists(recorder.opened.toLocalFile()));
        QVERIFY(recorder.opened.toLocalFile().replace('\\','/').endsWith("/articles/"+id.mid(8)+"/index.pdf"));
    }
    Fill(workspace,Reference());QVERIFY(QMetaObject::invokeMethod(workspace,"Calculate"));
    QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
    QTemporaryDir directory;QString error;const auto saved=directory.filePath("完整结果.html");
    QVERIFY(workspace->SaveResult(saved,&error));QFile file(saved);QVERIFY(file.open(QIODevice::ReadOnly));
    QCOMPARE(file.readAll(),workspace->ResultHtml().toUtf8());
    workspace->findChild<QPushButton*>("smartTaxClearResult")->click();QVERIFY(workspace->ResultHtml().isEmpty());
    QCOMPARE(Panel(workspace)->findChild<QLineEdit*>("smartTaxInput_gross")->text(),QString("456444.00"));
    QVERIFY(!workspace->SaveResult(directory.filePath("stale.html"),&error));
    // ABA also restores the other page's original amount, unit and result scroll contract.
    QVERIFY(workspace->OpenScenario("individual-books"));QCOMPARE(unit->currentIndex(),1);
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_gross")->text(),QString("32.1234"));
    QCOMPARE(originalResult->wordWrapMode(),wrap);QCOMPARE(originalResult->verticalScrollBarPolicy(),scroll);
    QCOMPARE(originalResult->styleSheet(),style);QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->OpenScenario("individual-company"));QCOMPARE(unit->currentIndex(),0);
    QCOMPARE(Panel(workspace)->findChild<QLineEdit*>("smartTaxInput_gross")->text(),QString("456444.00"));
    auto gross=Panel(workspace)->findChild<QLineEdit*>("smartTaxInput_gross");gross->setText("0");
    QVERIFY(QMetaObject::invokeMethod(workspace,"Calculate"));QTest::qWait(150);QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->findChild<QLabel*>("smartTaxStatus")->text().contains(QStringLiteral("请输入一年的总收入")));
    Fill(workspace,Reference());QVERIFY(QMetaObject::invokeMethod(workspace,"Calculate"));
    QVERIFY(workspace->OpenScenario("intermediary"));QTest::qWait(250);QVERIFY(workspace->ResultHtml().isEmpty());
    for(const QString& id:QStringList{"annual-planning","boss-income","individual-books","individual-company"}) {
        QVERIFY(workspace->OpenScenario(id));QTest::qWait(25);QVERIFY(workspace->ResultHtml().isEmpty());
    }
    WorkAuthorization authorization;workspace->SetAuthorization(&authorization);
    QVERIFY(!Panel(workspace)->OpenSocial());QVERIFY(!Panel(workspace)->OpenDeductions());
    QVERIFY(QMetaObject::invokeMethod(workspace,"Calculate"));QVERIFY(workspace->ResultHtml().isEmpty());
    workspace->SetAuthorization(nullptr);
}

void IndividualCompanyTest::fullResultsFit() {
    MainWindow window;window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("individual-company"));auto panel=Panel(workspace);QVERIFY(panel);
    auto result=panel->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result);
    QFile oracle(QFINDTESTDATA("smart-tax-restoration/worker-oracle.json"));QVERIFY(oracle.open(QIODevice::ReadOnly));
    const auto cases=QJsonDocument::fromJson(oracle.readAll()).array();
    const auto calculateButtons=panel->findChildren<QPushButton*>("primaryButton");
    QCOMPARE(calculateButtons.size(),1);auto calculate=calculateButtons.first();
    for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QTest::qWait(80);QCOMPARE(window.size(),size);
        QVERIFY(calculate->isVisible());
        QStyleOptionButton buttonOption;buttonOption.initFrom(calculate);buttonOption.text=calculate->text();
        const QRect buttonContents=calculate->style()->subElementRect(QStyle::SE_PushButtonContents,&buttonOption,calculate);
        const QRect buttonText=calculate->style()->itemTextRect(buttonOption.fontMetrics,buttonContents,
            Qt::AlignCenter|Qt::TextShowMnemonic,calculate->isEnabled(),calculate->text());
        QVERIFY2(buttonContents.contains(buttonText),"calculation button text is clipped by its contents rectangle");
        for(const auto state:{QStyle::State(QStyle::State_Enabled),QStyle::State_Enabled|QStyle::State_HasFocus,
            QStyle::State_Enabled|QStyle::State_MouseOver,QStyle::State_Enabled|QStyle::State_HasFocus|QStyle::State_Sunken}) {
            QStyleOptionButton stateOption(buttonOption);stateOption.state=state;
            const QRect contents=calculate->style()->subElementRect(QStyle::SE_PushButtonContents,&stateOption,calculate);
            const QRect text=calculate->style()->itemTextRect(stateOption.fontMetrics,contents,
                Qt::AlignCenter|Qt::TextShowMnemonic,calculate->isEnabled(),calculate->text());
            QVERIFY2(contents.contains(text),"calculation button state clips its text");
        }
        const QRect buttonBounds(calculate->mapTo(&window,QPoint()),calculate->size());
        QVERIFY(window.rect().contains(buttonBounds));
        for(QWidget* parent=calculate->parentWidget();parent && parent!=&window;parent=parent->parentWidget())
            QVERIFY2(parent->rect().contains(QRect(calculate->mapTo(parent,QPoint()),calculate->size())),
                qPrintable(QString("calculation button is clipped by %1").arg(parent->objectName())));
        for(const QString& id:QStringList{"individualSocial","companySalary"}) {
            auto hint=panel->findChild<QLabel*>("individualCompanyChoiceHint_"+id);
            auto title=panel->findChild<QLabel*>("individualCompanyGroupTitle_"+id);
            QVERIFY(hint && hint->isVisible());QVERIFY(title && title->isVisible());
            QCOMPARE(hint->text(),QStringLiteral("按实际情况选择一项"));
            QVERIFY(panel->rect().contains(QRect(hint->mapTo(panel,QPoint()),hint->size())));
            auto first=panel->findChild<QRadioButton*>("individualCompanyOption_"+id+"0");QVERIFY(first);
            QVERIFY(hint->mapTo(panel,QPoint(0,hint->height())).y()<=first->mapTo(panel,QPoint()).y());
            for(int index=0;index<3;++index)
                QVERIFY(panel->findChild<QRadioButton*>("individualCompanyOption_"+id+QString::number(index)));
        }
        panel->ClearResult();Capture(&window,QString("empty-%1").arg(size.width()));
        for(auto radio:panel->findChildren<QRadioButton*>())
            QVERIFY2(radio->fontMetrics().width(radio->text())+25<=radio->width(),qPrintable(radio->objectName()));
        for(auto input:panel->findChildren<QLineEdit*>()) {
            QVERIFY(input->isVisible());QVERIFY(input->width()>=70);
            QVERIFY(window.rect().contains(QRect(input->mapTo(&window,QPoint()),input->size())));
        }
        Fill(workspace,Reference());calculate->setFocus();QTest::keyClick(calculate,Qt::Key_Space);
        QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
        const auto expected=SmartTaxEngine::Calculate(Reference());QTextDocument original;original.setHtml(expected.detailHtml);
        const QString heading=QStringLiteral("原版计算过程与说明\n");QCOMPARE(result->toPlainText(),original.toPlainText().mid(heading.size()));
        QVERIFY2(result->property("individualCompanyPreviewFits").toBool(),qPrintable(QString("reference %1 document=%2 viewport=%3")
            .arg(size.width()).arg(result->document()->size().height()).arg(result->viewport()->height())));
        Capture(&window,QString("reference-%1").arg(size.width()));
        QString longest;int longestLength=0,count=0;
        for(const auto item:cases) {
            const auto test=item.toObject();if(test["scenario"].toString()!="individual-company")continue;
            SmartTaxRequest request;request.scenarioId="individual-company";const auto input=test["input"].toObject();
            for(auto it=input.begin();it!=input.end();++it)request.values[it.key()]=it.value().toDouble();
            const auto calculated=SmartTaxEngine::Calculate(request);QVERIFY(calculated.ok);panel->ShowResult(calculated.detailHtml);
            QVERIFY2(result->property("individualCompanyPreviewFits").toBool(),qPrintable(QString("oracle %1 at %2 document=%3 viewport=%4")
                .arg(count).arg(size.width()).arg(result->document()->size().height()).arg(result->viewport()->height())));
            QVERIFY(result->property("individualCompanyFontPixels").toInt()>=13);
            QCOMPARE(result->horizontalScrollBar()->maximum(),0);QCOMPARE(result->verticalScrollBar()->maximum(),0);
            if(result->toPlainText().size()>longestLength){longestLength=result->toPlainText().size();longest=calculated.detailHtml;}
            ++count;
        }
        QCOMPARE(count,216);panel->ShowResult(longest);Capture(&window,QString("longest-%1").arg(size.width()));
        for(auto area:window.findChildren<QScrollArea*>())if(area->isVisible() && area->isAncestorOf(panel)) {
            QCOMPARE(area->verticalScrollBar()->maximum(),0);QCOMPARE(area->horizontalScrollBar()->maximum(),0);
        }
        QVERIFY(window.rect().contains(QRect(result->mapTo(&window,QPoint()),result->size())));
    }
}

void IndividualCompanyTest::workspaceDialogs() {
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
    qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(QFINDTESTDATA("../app/deduction-items/rules.json")));
    MainWindow window;window.resize(1248,828);window.show();auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    QVERIFY(workspace->OpenScenario("annual-planning"));const auto annual=workspace->findChild<QLineEdit*>("smartTaxInput_special")->text();
    QVERIFY(workspace->OpenScenario("individual-company"));auto panel=Panel(workspace);
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        dialog->findChild<QPushButton*>("socialRegion_1")->click();Capture(dialog,"social-dialog");
        dialog->findChild<QPushButton*>("socialConfirm")->click();});
    QVERIFY(panel->OpenSocial());const auto social=panel->findChild<QLineEdit*>("smartTaxInput_social")->text();
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        dialog->findChild<QCheckBox*>("deduction_baby.selected")->setChecked(true);Capture(dialog,"deduction-dialog");
        ConfirmDeductions(dialog);});
    QVERIFY(panel->OpenDeductions());const auto special=panel->findChild<QLineEdit*>("smartTaxInput_special")->text();
    QVERIFY(workspace->OpenScenario("annual-planning"));QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_special")->text(),annual);
    QVERIFY(workspace->OpenScenario("individual-company"));panel=Panel(workspace);
    QCOMPARE(panel->findChild<QLineEdit*>("smartTaxInput_social")->text(),social);
    QCOMPARE(panel->findChild<QLineEdit*>("smartTaxInput_special")->text(),special);
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        QVERIFY(dialog->findChild<QPushButton*>("socialRegion_1")->isChecked());dialog->reject();});
    QVERIFY(!panel->OpenSocial());
    // Destruction of the active page while its popup is open must discard that popup's reply.
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        QVERIFY(workspace->OpenScenario("individual-books"));ConfirmDeductions(dialog);});
    QVERIFY(!panel->OpenDeductions());QVERIFY(workspace->OpenScenario("individual-company"));
    QCOMPARE(Panel(workspace)->findChild<QLineEdit*>("smartTaxInput_special")->text(),special);
}

void IndividualCompanyTest::privateDialogTransactions() {
    qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(QFINDTESTDATA("../app/assets/social-contribution/regions.json")));
    qputenv("SYY_DEDUCTION_RULES_DATA",QFile::encodeName(QFINDTESTDATA("../app/deduction-items/rules.json")));
    QWidget host;auto fields=Fields(&host);IndividualCompanyState state;
    IndividualCompanyPanel panel(fields,state,QIcon(),&host);host.resize(1000,760);host.show();
    quint64 revision=1;bool allowed=true;int changes=0;
    panel.changed=[&](){++changes;++revision;};panel.revision=[&](){return revision;};panel.canEdit=[&](){return allowed;};
    auto social=qobject_cast<QLineEdit*>(fields.value("social"));auto fund=qobject_cast<QLineEdit*>(fields.value("fund"));
    const QString oldSocial=social->text(),oldFund=fund->text();
    QVERIFY(state.social.regionId.isEmpty());
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        QVERIFY(dialog->findChild<QPushButton*>("socialConfirm")->isEnabled());dialog->reject();});
    QVERIFY(!panel.OpenSocial());QCOMPARE(social->text(),oldSocial);QCOMPARE(changes,0);
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        dialog->findChild<QPushButton*>("socialRegion_0")->click();dialog->findChild<QPushButton*>("socialConfirm")->click();});
    QVERIFY(panel.OpenSocial());QCOMPARE(changes,1);QVERIFY(state.social.IsValid());
    const auto selected=SocialContribution::Calculate(state.social,0);
    QCOMPARE(social->text(),QString::number(selected.employeeSocial/100.0,'f',2));
    QCOMPARE(fund->text(),QString::number(selected.employeeHousing/100.0,'f',2));
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        QVERIFY(dialog->findChild<QPushButton*>("socialConfirm")->isEnabled());
        dialog->findChild<QPushButton*>("socialRegion_1")->click();dialog->reject();});
    QVERIFY(!panel.OpenSocial());QCOMPARE(changes,1);QCOMPARE(social->text(),QString::number(selected.employeeSocial/100.0,'f',2));
    // A revision change while a modal is open invalidates its later confirmation.
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        ++revision;dialog->findChild<QPushButton*>("socialRegion_1")->click();dialog->findChild<QPushButton*>("socialConfirm")->click();});
    QVERIFY(!panel.OpenSocial());QCOMPARE(changes,1);
    auto special=qobject_cast<QLineEdit*>(fields.value("special"));const QString oldSpecial=special->text();
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);dialog->reject();});
    QVERIFY(!panel.OpenDeductions());QCOMPARE(special->text(),oldSpecial);
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        ConfirmDeductions(dialog,QMessageBox::No);
        QVERIFY(!static_cast<DeductionItemsDialog*>(dialog)->Selection().confirmed);dialog->reject();});
    QVERIFY(!panel.OpenDeductions());QCOMPARE(special->text(),oldSpecial);
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        ConfirmDeductions(dialog);});
    QVERIFY(panel.OpenDeductions());QCOMPARE(special->text(),QStringLiteral("8900.00"));
    QCOMPARE(state.deductions.result.monthlySpecialCents,qint64(890000));
    QCOMPARE(state.deductions.result.previewMonthlyCents,qint64(1050000));
    // The shared popup starts with its historical example selections. Explicitly
    // deselect all groups before testing the unselected/zero transaction.
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        for(auto check:dialog->findChildren<QCheckBox*>())if(check->objectName().endsWith(".selected"))check->setChecked(false);
        ConfirmDeductions(dialog);});
    QVERIFY(panel.OpenDeductions());QVERIFY(state.deductions.confirmed);QCOMPARE(special->text(),QStringLiteral("0.00"));
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        dialog->findChild<QCheckBox*>("deduction_baby.selected")->setChecked(true);
        ConfirmDeductions(dialog);});
    QVERIFY(panel.OpenDeductions());QCOMPARE(special->text(),QStringLiteral("2000.00"));
    const auto saved=state.deductions;
    QTimer::singleShot(0,[&](){auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        auto check=dialog->findChild<QCheckBox*>("deduction_baby.selected");QVERIFY(check->isChecked());
        check->setChecked(false);dialog->reject();});
    QVERIFY(!panel.OpenDeductions());QCOMPARE(state.deductions.state,saved.state);
    QString error,field;QVERIFY(panel.VerifySelections(&error,&field));
    state.deductions.rules.sourceFingerprint="outdated";QVERIFY(!panel.VerifySelections(&error,&field));QCOMPARE(field,QStringLiteral("special"));
    state.deductions=saved;
    allowed=false;QVERIFY(!panel.OpenSocial());QVERIFY(!panel.OpenDeductions());allowed=true;
    social->setText("123");QVERIFY(state.social.regionId.isEmpty());
    special->setText("456");QVERIFY(!state.deductions.confirmed);
    QCOMPARE(oldFund,QStringLiteral("500"));
}

int main(int argc,char** argv) {
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    app.setWindowIcon(StartupAppearance::WindowIcon());
    QFile stylesheet(":/styles/styles.qss");if(stylesheet.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(stylesheet.readAll()));
    IndividualCompanyTest test;return QTest::qExec(&test,argc,argv);
}
#include "individual-company-panel-test.moc"
