#include <QtTest>
#include <QScrollArea>
#include <QScrollBar>
#include <QListWidget>
#include <QTemporaryDir>
#include "affiliationpanel.h"
#include "mainwindow.h"
#include "smarttaxworkspace.h"

namespace {
SmartTaxRequest Example() {
    SmartTaxRequest request;request.scenarioId="affiliation";
    request.values={{"gross",1000000},{"outputRate",9},{"feeRate",3},{"burden",3},{"incomeBurden",1.5},{"other",0}};
    return request;
}
AffiliationPanel* Panel(MainWindow& window) {
    auto workspace=window.findChild<SmartTaxWorkspace*>();
    if(!workspace || !workspace->OpenScenario("affiliation"))return nullptr;
    return static_cast<AffiliationPanel*>(workspace->findChild<QWidget*>("affiliationPanel"));
}
void Fill(AffiliationPanel* panel,const SmartTaxRequest& request=Example()) {
    for(auto it=request.values.constBegin();it!=request.values.constEnd();++it) {
        auto field=panel->Fields().value(it.key());
        if(auto combo=qobject_cast<QComboBox*>(field))combo->setCurrentIndex(combo->findData(it.value()));
        else if(auto edit=qobject_cast<QLineEdit*>(field))edit->setText(QString::number(
            it.value()/(it.key()=="gross"||it.key()=="other"?10000.0:1.0),'g',16));
    }
}
QString Plain(const QString& html){QTextDocument doc;doc.setHtml(html);return doc.toPlainText();}
}

class AffiliationTest:public QObject {
    Q_OBJECT
private slots:
    void initTestCase() {
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile css(":/styles/styles.qss");QVERIFY(css.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(css.readAll()));
    }
    void originalOracle() {
        QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
        const auto cases=QJsonDocument::fromJson(file.readAll()).array();int count=0;
        for(const auto& value:cases) {
            const auto entry=value.toObject();if(entry.value("scenario").toString()!="affiliation")continue;
            auto request=Example();const auto inputs=entry.value("input").toObject();
            for(auto it=inputs.constBegin();it!=inputs.constEnd();++it)request.values[it.key()]=it.value().toDouble();
            const auto result=SmartTaxEngine::Calculate(request);QVERIFY2(result.ok,qPrintable(result.error));
            QMap<QString,double> actual;for(const auto& row:result.rows)actual[row.id]=row.value;
            const auto expected=entry.value("output").toObject();
            for(auto it=expected.constBegin();it!=expected.constEnd();++it) {
                QVERIFY(actual.contains(it.key()));QVERIFY2(std::abs(actual[it.key()]-it.value().toDouble())<0.000001,qPrintable(it.key()));
            }
            request.unit=SmartTaxRequest::TenThousandYuan;request.values["gross"]/=10000;request.values["other"]/=10000;
            const auto alternate=SmartTaxEngine::Calculate(request);QVERIFY(alternate.ok);QCOMPARE(alternate.rows.size(),result.rows.size());
            for(int i=0;i<result.rows.size();++i)QVERIFY(std::abs(alternate.rows[i].value-result.rows[i].value)<0.000001);
            ++count;
        }
        QCOMPARE(count,54);
    }
    void inputBoundaries() {
        for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id=="affiliation")for(const auto& field:scenario.fields) {
            auto request=Example();request.values.remove(field.id);QVERIFY(!SmartTaxEngine::Calculate(request).ok);
            request=Example();request.values[field.id]=std::numeric_limits<double>::infinity();QVERIFY(!SmartTaxEngine::Calculate(request).ok);
            request.values[field.id]=std::numeric_limits<double>::quiet_NaN();QVERIFY(!SmartTaxEngine::Calculate(request).ok);
            if(field.kind==SmartTaxField::Choice) {request.values[field.id]=99;QVERIFY(!SmartTaxEngine::Calculate(request).ok);continue;}
            const double step=field.kind==SmartTaxField::Money?0.01:0.0001;
            for(double value:{field.minimum,field.maximum}){request=Example();request.values[field.id]=value;QVERIFY(SmartTaxEngine::Calculate(request).ok);}
            for(double value:{field.minimum-step,field.maximum+step}){request=Example();request.values[field.id]=value;QVERIFY(!SmartTaxEngine::Calculate(request).ok);}
        }
    }
    void fullPageAndSave() {
        MainWindow window;window.resize(1248,828);window.show();auto panel=Panel(window);QVERIFY(panel);
        auto workspace=window.findChild<SmartTaxWorkspace*>();Fill(panel);QTest::qWait(30);
        QVERIFY(panel->isVisible());QVERIFY(!workspace->findChild<QPushButton*>("smartTaxBack")->isVisible());
        QVERIFY(!workspace->findChild<QComboBox*>("smartTaxUnit")->isVisible());
        QCOMPARE(workspace->findChild<QComboBox*>("smartTaxUnit")->currentIndex(),1);
        QCOMPARE(panel->findChild<QLineEdit*>("affiliationInput_gross")->text(),QString("100"));
        QCOMPARE(panel->findChild<QLabel*>("affiliationUnit_affiliationInput_gross")->text(),QStringLiteral("万"));
        for(auto button:panel->findChildren<QAbstractButton*>())QVERIFY(!button->text().contains('?')&&!button->text().contains(QChar(0xff1f)));
        QTest::mouseClick(panel->findChild<QPushButton*>("affiliationCalculate"),Qt::LeftButton);
        QTRY_VERIFY(!workspace->ResultHtml().isEmpty());QCOMPARE(panel->ResultHtml(),workspace->ResultHtml());
        const auto expected=SmartTaxEngine::Calculate(Example());QCOMPARE(panel->Result().rows.size(),expected.rows.size());
        for(int i=0;i<expected.rows.size();++i) {
            const auto row=expected.rows[i];QCOMPARE(panel->Result().rows[i].value,row.value);
            auto output=panel->findChild<QLineEdit*>("affiliationOutput_"+row.id);QVERIFY(output);
            QCOMPARE(output->text(),QString::number(row.value/(row.percent?1.0:10000.0),'f',2));QVERIFY(output->isReadOnly());
        }
        const QMap<QString,QString> reference={{"sales","91.74"},{"outputVat","8.26"},{"fee","3.00"},
            {"vat","2.75"},{"surcharge","0.33"},{"incomeTax","1.38"},{"stamp","0.06"},
            {"deduction","7.51"},{"credit","5.50"},{"profit","5.50"},{"costExcludingVat","85.85"},
            {"cost","91.36"},{"feeRatio","7.51"},{"creditRatio","5.50"},{"costRatio","91.36"},
            {"net","92.49"},{"difference","1.13"}};
        for(auto it=reference.constBegin();it!=reference.constEnd();++it)
            QCOMPARE(panel->findChild<QLineEdit*>("affiliationOutput_"+it.key())->text(),it.value());
        QCOMPARE(panel->Result().inputsInYuan.value("gross"),1000000.0);
        QCOMPARE(panel->Result().inputsInYuan.value("other"),0.0);
        QVERIFY(panel->ResultHtml().contains(QStringLiteral("金额单位：万元")));
        QVERIFY(panel->ResultHtml().contains(QStringLiteral("100.00 万元")));
        QCOMPARE(panel->findChild<QLineEdit*>("affiliationOutput_cost")->text(),panel->findChild<QLineEdit*>("affiliationOutput_providedCost")->text());
        QCOMPARE(panel->findChildren<QLineEdit*>(QRegularExpression("^affiliationOutput_")).size(),18);
        QTemporaryDir directory;QVERIFY(directory.isValid());QString error;
        QVERIFY2(workspace->SaveResult(directory.path()+"/result.html",&error),qPrintable(error));
        QFile saved(directory.path()+"/result.html");QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
        QTest::mouseClick(panel->findChild<QPushButton*>("affiliationCopy"),Qt::LeftButton);
        QCOMPARE(QApplication::clipboard()->text(),Plain(workspace->ResultHtml()));
        QTRY_VERIFY(panel->property("animationFinished").toBool());
        for(const auto& size:QList<QSize>{{1248,828},{1360,860}}) {
            window.resize(size);QTest::qWait(30);
            for(auto control:panel->findChildren<QWidget*>())if(control->isVisible()&&(qobject_cast<QLineEdit*>(control)||qobject_cast<QLabel*>(control))) {
                QVERIFY2(window.rect().contains(QRect(control->mapTo(&window,QPoint()),control->size())),qPrintable(control->objectName()));
                if(auto label=qobject_cast<QLabel*>(control))if(!label->wordWrap())
                    QVERIFY2(label->fontMetrics().width(label->text())<=label->contentsRect().width(),qPrintable(label->text()));
                if(auto edit=qobject_cast<QLineEdit*>(control))
                    QVERIFY2(edit->fontMetrics().width(edit->text())<=edit->width()-16,qPrintable(edit->objectName()));
            }
            for(auto scroll:window.findChildren<QScrollArea*>())if(scroll->isVisible()) {
                QCOMPARE(scroll->verticalScrollBar()->maximum(),0);QCOMPARE(scroll->horizontalScrollBar()->maximum(),0);
            }
        }
    }
    void editsErrorsResetAndStale() {
        MainWindow window;window.show();auto panel=Panel(window);QVERIFY(panel);Fill(panel);
        auto gross=panel->findChild<QLineEdit*>("affiliationInput_gross");auto calculate=panel->findChild<QPushButton*>("affiliationCalculate");
        panel->Calculate();gross->setText("2000000");QTRY_VERIFY(calculate->isEnabled());QVERIFY(panel->ResultHtml().isEmpty());
        for(const QString& value:QStringList{"","-1","0.0000009","nan","100001"}) {
            gross->setText(value);panel->Calculate();QTRY_VERIFY(calculate->isEnabled());
            QVERIFY(panel->ResultHtml().isEmpty());QVERIFY(gross->property("inputError").toBool());
        }
        Fill(panel);panel->Calculate();QTRY_VERIFY(!panel->ResultHtml().isEmpty());const QString html=panel->ResultHtml();
        QTimer::singleShot(0,[](){if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))box->button(QMessageBox::No)->click();});
        QTest::mouseClick(panel->findChild<QPushButton*>("affiliationReset"),Qt::LeftButton);QCOMPARE(panel->ResultHtml(),html);QCOMPARE(gross->text(),QString("100"));
        QTimer::singleShot(0,[](){if(auto box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))box->button(QMessageBox::Yes)->click();});
        QTest::mouseClick(panel->findChild<QPushButton*>("affiliationReset"),Qt::LeftButton);
        QVERIFY(panel->ResultHtml().isEmpty());QVERIFY(gross->text().isEmpty());
        QCOMPARE(panel->findChild<QLineEdit*>("affiliationInput_incomeBurden")->text(),QString("1"));
        gross->setText("0");panel->Calculate();QTRY_VERIFY(calculate->isEnabled());QVERIFY(!panel->ResultHtml().isEmpty());
        QCOMPARE(panel->findChild<QLineEdit*>("affiliationOutput_feeRatio")->text(),QStringLiteral("不适用"));
    }
    void helpOriginalAndAnimation() {
        MainWindow window;window.show();auto panel=Panel(window);QVERIFY(panel);
        QFile file(":/smart-tax/source-help.json");QVERIFY(file.open(QIODevice::ReadOnly));const auto original=QJsonDocument::fromJson(file.readAll()).object()["qgkdlg"].toArray();
        for(int index=0;index<3;++index) {
            QTest::mouseClick(panel->findChild<QPushButton*>("affiliationHelp_"+QString::number(index)),Qt::LeftButton);
            auto dialog=panel->findChild<QDialog*>("affiliationHelpDialog");QVERIFY(dialog);
            QStringList text;for(auto label:dialog->findChildren<QLabel*>("affiliationHelpParagraph"))text<<label->text();
            QCOMPARE(text.join("\n\n"),original[index].toString());
            auto play=dialog->findChild<QPushButton*>("affiliationHelpPlay");QTest::mouseClick(play,Qt::LeftButton);
            QTRY_VERIFY(dialog->property("currentStep").toInt()>=0);QTest::mouseClick(play,Qt::LeftButton);
            const auto step=dialog->property("currentStep");QTest::qWait(1100);QCOMPARE(dialog->property("currentStep"),step);
            QPointer<QDialog> guard=dialog;QTest::mouseClick(dialog->findChild<QPushButton*>("affiliationHelpClose"),Qt::LeftButton);QTRY_VERIFY(guard.isNull());
        }
    }
    void crossScenarioAndModule() {
        MainWindow window;window.show();auto panel=Panel(window);QVERIFY(panel);Fill(panel);auto workspace=window.findChild<SmartTaxWorkspace*>();
        auto calculate=panel->findChild<QPushButton*>("affiliationCalculate");panel->Calculate();
        QVERIFY(workspace->OpenScenario("annual-planning"));QTRY_VERIFY(calculate->isEnabled());QVERIFY(!panel->isVisible());
        QVERIFY(workspace->OpenScenario("affiliation"));QVERIFY(panel->isVisible());QVERIFY(workspace->ResultHtml().isEmpty());
        QCOMPARE(panel->findChild<QLineEdit*>("affiliationInput_gross")->text(),QString("100"));
        QVERIFY(workspace->OpenScenario("property-rental"));auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");unit->setCurrentIndex(1);
        QVERIFY(workspace->OpenScenario("affiliation"));QCOMPARE(unit->currentIndex(),1);
        QVERIFY(workspace->OpenScenario("property-rental"));QCOMPARE(unit->currentIndex(),1);
        QVERIFY(workspace->OpenScenario("invoice-uplift"));QVERIFY(!panel->isVisible());
        QVERIFY(workspace->OpenScenario("affiliation"));QCOMPARE(unit->currentIndex(),1);
        QVERIFY(workspace->OpenScenario("affiliation"));panel->Calculate();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
        auto menu=window.findChild<QListWidget*>("moduleList");QVERIFY(menu);const int originalRow=menu->currentRow();
        menu->setCurrentRow(1);QTest::qWait(20);menu->setCurrentRow(originalRow);QTest::qWait(20);
        QVERIFY(workspace->ResultHtml().isEmpty());QCOMPARE(panel->findChild<QLineEdit*>("affiliationInput_gross")->text(),QString("100"));
        workspace->ShowHome();QVERIFY(!panel->isVisible());QVERIFY(workspace->OpenScenario("affiliation"));QVERIFY(panel->isVisible());
    }
    void authorizationAndReducedMotion() {
        MainWindow window;window.show();auto panel=Panel(window);QVERIFY(panel);Fill(panel);
        bool allowed=false;panel->authorized=[&allowed](){return allowed;};
        panel->Calculate();QVERIFY(panel->ResultHtml().isEmpty());
        QVERIFY(panel->findChild<QLabel*>("affiliationStatus")->text().contains(QStringLiteral("授权")));
        allowed=true;panel->Calculate();allowed=false;
        QTRY_VERIFY(panel->findChild<QPushButton*>("affiliationCalculate")->isEnabled());QVERIFY(panel->ResultHtml().isEmpty());
        allowed=true;panel->findChild<QCheckBox*>("affiliationReduceMotion")->setChecked(true);
        panel->Calculate();QTRY_VERIFY(!panel->ResultHtml().isEmpty());QVERIFY(panel->property("animationFinished").toBool());
        for(auto edit:panel->findChildren<QLineEdit*>(QRegularExpression("^affiliationOutput_")))QVERIFY(!edit->property("reveal").toBool());
        panel->findChild<QPushButton*>("affiliationHelp_2")->click();
        QPointer<QDialog> help=panel->findChild<QDialog*>("affiliationHelpDialog");QVERIFY(help);
        QVERIFY(!help->findChild<QPushButton*>("affiliationHelpPlay")->isEnabled());
        QVERIFY(window.findChild<SmartTaxWorkspace*>()->OpenScenario("annual-planning"));QTRY_VERIFY(help.isNull());
        panel->authorized=std::function<bool()>();
    }
    void captureForReview() {
        const QString path=QString::fromLocal8Bit(qgetenv("SYY_AFFILIATION_CAPTURE_ROOT"));
        if(path.isEmpty())QSKIP("Visual captures require an explicitly allocated round and GUI slot.");
        QDir().mkpath(path);MainWindow window;window.show();auto panel=Panel(window);QVERIFY(panel);
        for(const auto size:QList<QSize>{{1248,828},{1360,860}}) {
            Fill(panel);panel->findChild<QLineEdit*>("affiliationInput_gross")->clear();panel->Invalidate();
            window.resize(size);QTest::qWait(100);
            QVERIFY(window.grab().save(path+QString("/empty-%1.png").arg(size.width())));
            Fill(panel);panel->Calculate();QTRY_VERIFY(panel->property("animationFinished").toBool());
            QVERIFY(window.grab().save(path+QString("/result-%1.png").arg(size.width())));
            panel->findChild<QLineEdit*>("affiliationInput_gross")->setText("100000");panel->Calculate();
            QTRY_VERIFY(panel->property("animationFinished").toBool());
            QVERIFY(window.grab().save(path+QString("/large-%1.png").arg(size.width())));
            panel->findChild<QLineEdit*>("affiliationInput_gross")->clear();panel->Calculate();
            QTRY_VERIFY(panel->findChild<QPushButton*>("affiliationCalculate")->isEnabled());
            QVERIFY(window.grab().save(path+QString("/error-%1.png").arg(size.width())));
        }
        panel->findChild<QPushButton*>("affiliationHelp_1")->click();auto dialog=panel->findChild<QDialog*>("affiliationHelpDialog");QVERIFY(dialog);QTest::qWait(100);
        QVERIFY(dialog->grab().save(path+"/help-affiliating.png"));dialog->close();
    }
};
QTEST_MAIN(AffiliationTest)
#include "affiliation-test.moc"
