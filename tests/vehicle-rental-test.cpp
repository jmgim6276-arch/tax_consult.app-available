#include <QtTest>
#include <QApplication>
#include <QFile>
#include <QScrollArea>
#include <QScrollBar>
#include <QTextDocument>
#include <QTemporaryDir>
#include <QDir>
#include <QDesktopServices>
#include <QUrl>
#include <QScreen>
#include <QWindow>
#include <QStyleOptionButton>
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "vehiclerentalpanel.h"

class VehicleRentalUrlRecorder:public QObject {
    Q_OBJECT
public:
    QUrl opened;
public slots:
    void Capture(const QUrl& url){opened=url;}
};

class VehicleRentalTest:public QObject {
    Q_OBJECT
private slots:
    void buttonTextFits();
    void modalTransaction();
    void completeResultAndAba();
    void contractEntry();
    void capture();
    void captureWageDialog();
};

void VehicleRentalTest::buttonTextFits()
{
    // No show/grab: exercise the real scenario's stylesheet content rectangle.
    MainWindow window;
    auto workspace=window.findChild<SmartTaxWorkspace*>();
    QVERIFY(workspace->OpenScenario("property-rental"));
    auto button=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(button);
    const QString previousStyle=button->styleSheet();
    QVERIFY(workspace->OpenScenario("vehicle-rental"));button->ensurePolished();
    for(QStyle::State state:{QStyle::State(QStyle::State_Enabled),
        QStyle::State(QStyle::State_Enabled|QStyle::State_HasFocus),
        QStyle::State(QStyle::State_Enabled|QStyle::State_MouseOver),
        QStyle::State(QStyle::State_Enabled|QStyle::State_Sunken),QStyle::State(QStyle::State_None)}) {
        QStyleOptionButton option;option.initFrom(button);option.text=button->text();option.state=state;
        const QRect content=button->style()->subElementRect(QStyle::SE_PushButtonContents,&option,button);
        qInfo()<<"button content"<<content<<"font height"<<option.fontMetrics.height()<<"state"<<int(state);
        QVERIFY2(content.height()>=option.fontMetrics.height(),"Button content height clips its original font");
        QVERIFY(content.width()>=option.fontMetrics.boundingRect(button->text()).width());
    }
    QVERIFY(workspace->OpenScenario("property-rental"));
    QCOMPARE(button->styleSheet(),previousStyle);
}

void VehicleRentalTest::contractEntry()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("vehicle-rental"));
    const auto links=workspace->findChildren<QPushButton*>("vehicleRentalLink");QCOMPARE(links.size(),5);
    QPushButton* contract=nullptr;
    for(auto link:links)if(link->property("businessDocument").toString()=="zcht")contract=link;
    QVERIFY(contract);QVERIFY(!contract->isEnabled());
    workspace->findChild<QLineEdit*>("smartTaxInput_rent")->setText("600");
    workspace->findChild<QLineEdit*>("smartTaxInput_months")->setText("2");
    workspace->findChild<QPushButton*>("primaryButton")->click();QTRY_VERIFY(contract->isEnabled());
    bool opened=false;QTimer::singleShot(0,[&](){
        if(auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget())){
            opened=dialog->objectName()=="businessContract_zcht";dialog->reject();
        }
    });contract->click();QVERIFY(opened);

}

void VehicleRentalTest::modalTransaction()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("vehicle-rental"));
    auto panel=workspace->findChild<QWidget*>("vehicleRentalPanel");QVERIFY(panel);
    QTRY_VERIFY(panel->isVisible());
    auto agreement=panel->findChild<QCheckBox*>("vehicleRental_agreement");
    auto employee=panel->findChild<QCheckBox*>("vehicleRental_employee");
    auto wages=panel->findChild<QPushButton*>("vehicleRentalWages");
    QVERIFY(agreement->isChecked());QVERIFY(!employee->isChecked());QVERIFY(!wages->isVisible());
    employee->setChecked(true);QVERIFY(!wages->isVisible());agreement->setChecked(false);QVERIFY(wages->isVisible());
    auto salary=panel->findChild<QLineEdit*>("smartTaxInput_salary");QVERIFY(salary);const QString before=salary->text();
    for(bool accept:{false,true}) {
        QTimer::singleShot(0,[accept](){
            auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
            QVERIFY(!(dialog->windowFlags() & Qt::WindowContextHelpButtonHint));
            dialog->findChild<QLineEdit*>("vehicleRentalWage_salary")->setText("10000");
            auto buttons=dialog->findChild<QDialogButtonBox*>();buttons->button(accept?QDialogButtonBox::Ok:QDialogButtonBox::Cancel)->click();
        });
        wages->click();QCOMPARE(salary->text(),accept?QString("10000"):before);
    }
    QTimer::singleShot(0,[](){
        auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        auto edit=dialog->findChild<QLineEdit*>("vehicleRentalWage_salary");QCOMPARE(edit->text(),QString("10000"));
        edit->setText("-1");dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
        QVERIFY(dialog->isVisible());QVERIFY(!dialog->findChild<QLabel*>("vehicleRentalWageError")->text().isEmpty());dialog->close();
    });
    wages->click();QCOMPARE(salary->text(),QString("10000"));
    QTimer::singleShot(0,[workspace](){
        auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        dialog->findChild<QLineEdit*>("vehicleRentalWage_salary")->setText("99999");
        QVERIFY(workspace->OpenScenario("property-rental"));
    });
    wages->click();QVERIFY(workspace->OpenScenario("vehicle-rental"));
    QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_salary")->text(),QString("10000"));
}

void VehicleRentalTest::completeResultAndAba()
{
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("vehicle-rental"));
    auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(result);
    auto field=[workspace](const char* id){return workspace->findChild<QLineEdit*>(QString("smartTaxInput_")+id);};
    auto combo=[workspace](const char* id){return workspace->findChild<QComboBox*>(QString("smartTaxInput_")+id);};
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
    for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QTest::qWait(50);
        for(int agreement:{0,1})for(int employee:{0,1})for(int region:{0,1,2}) {
            field("rent")->setText("10000");field("months")->setText("12");field("salary")->setText("10000");
            for(const char* id:{"social","fund","special"})field(id)->setText("0");
            combo("agreement")->setCurrentIndex(combo("agreement")->findData(agreement));
            combo("employee")->setCurrentIndex(combo("employee")->findData(employee));
            combo("region")->setCurrentIndex(combo("region")->findData(region));
            SmartTaxRequest request;request.scenarioId="vehicle-rental";request.unit=SmartTaxRequest::Yuan;
            request.values={{"rent",10000},{"months",12},{"salary",10000},{"social",0},{"fund",0},{"special",0},
                {"agreement",agreement},{"employee",employee},{"region",region}};
            const auto expected=SmartTaxEngine::Calculate(request);QVERIFY(expected.ok);
            calculate->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
            QTextDocument original;original.setHtml(expected.detailHtml);
            QString originalText=original.toPlainText();
            const QString heading=QStringLiteral("原版计算过程与说明");
            QVERIFY(originalText.startsWith(heading));originalText.remove(0,heading.size());
            QCOMPARE(result->toPlainText().trimmed(),originalText.trimmed());
            QTemporaryDir output;QString error;QVERIFY(workspace->SaveResult(output.filePath("result.html"),&error));
            QFile saved(output.filePath("result.html"));QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
            QTest::qWait(20);
            qInfo()<<"geometry"<<size<<agreement<<employee<<region<<result->document()->size()<<result->viewport()->size();
            QVERIFY2(result->document()->size().height()<=result->viewport()->height(),"Complete original text exceeds viewport");
            QCOMPARE(result->verticalScrollBar()->maximum(),0);QCOMPARE(result->horizontalScrollBar()->maximum(),0);
            const QRect bounds(result->mapTo(&window,QPoint()),result->size());QVERIFY(window.rect().contains(bounds));
            auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
            QCOMPARE(outer->verticalScrollBar()->maximum(),0);
            QCOMPARE(outer->horizontalScrollBar()->maximum(),0);
        }
    }
    field("rent")->setText("800");QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->OpenScenario("property-rental"));
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);unit->setCurrentIndex(1);
    QCOMPARE(result->verticalScrollBarPolicy(),Qt::ScrollBarAsNeeded);
    QVERIFY(workspace->OpenScenario("vehicle-rental"));QCOMPARE(unit->currentIndex(),0);QVERIFY(!unit->isVisible());
    QCOMPARE(field("rent")->text(),QString("800"));QVERIFY(workspace->ResultHtml().isEmpty());
    calculate->click();field("rent")->setText("900");QTest::qWait(200);QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->OpenScenario("salary"));QVERIFY(workspace->OpenScenario("vehicle-rental"));
    QCOMPARE(field("rent")->text(),QString("900"));QVERIFY(workspace->ResultHtml().isEmpty());
    calculate->click();workspace->ShowHome();QTest::qWait(200);QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(workspace->OpenScenario("vehicle-rental"));QCOMPARE(field("rent")->text(),QString("900"));
    calculate->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
    workspace->findChild<QPushButton*>("smartTaxClearResult")->click();QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(!workspace->findChild<QPushButton*>("smartTaxBack")->isVisible());
    QVERIFY(!workspace->findChild<QPushButton*>("smartTaxOpenReport")->isVisible());
    field("rent")->setText("-1");calculate->click();QTest::qWait(200);QVERIFY(workspace->ResultHtml().isEmpty());
}

void VehicleRentalTest::capture()
{
    const QString directory=QString::fromLocal8Bit(qgetenv("SYY_VEHICLE_CAPTURE_DIR"));
    QVERIFY2(!directory.isEmpty(),"Explicit coordinator-authorized capture directory required");
    QVERIFY(QDir().mkpath(directory));
    MainWindow window;window.resize(1248,828);window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("vehicle-rental"));
    auto panel=workspace->findChild<QWidget*>("vehicleRentalPanel");QTRY_VERIFY(panel->isVisible());
    QTest::qWait(100);QVERIFY(window.grab().save(directory+"/01-empty-1248.png"));
    auto rent=panel->findChild<QLineEdit*>("smartTaxInput_rent");rent->setText("10000");
    panel->findChild<QLineEdit*>("smartTaxInput_months")->setText("12");
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");calculate->click();
    QTRY_VERIFY(!workspace->ResultHtml().isEmpty());QTest::qWait(100);
    QVERIFY(window.grab().save(directory+"/02-signed-1248.png"));
    panel->findChild<QCheckBox*>("vehicleRental_employee")->setChecked(true);
    panel->findChild<QCheckBox*>("vehicleRental_agreement")->setChecked(false);
    QTimer::singleShot(100,[directory](){
        auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        dialog->findChild<QLineEdit*>("vehicleRentalWage_salary")->setText("10000");
        const QRect frame=dialog->frameGeometry();auto screen=dialog->windowHandle()->screen();QVERIFY(screen);
        QVERIFY(screen->grabWindow(0,frame.x(),frame.y(),frame.width(),frame.height()).save(directory+"/03-wages.png"));
        dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
    });
    panel->findChild<QPushButton*>("vehicleRentalWages")->click();calculate->click();
    QTRY_VERIFY(!workspace->ResultHtml().isEmpty());QTest::qWait(100);
    QVERIFY(window.grab().save(directory+"/04-employee-1248.png"));
    window.resize(1360,860);QTest::qWait(100);QVERIFY(window.grab().save(directory+"/05-employee-1360.png"));
    rent->setText("-1");calculate->click();QTest::qWait(200);
    QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(window.grab().save(directory+"/06-error-1360.png"));
}

void VehicleRentalTest::captureWageDialog()
{
    const QString directory=QString::fromLocal8Bit(qgetenv("SYY_VEHICLE_CAPTURE_DIR"));
    QVERIFY(!directory.isEmpty());
    QVERIFY2(!QDir(directory).exists(),"Do not overwrite earlier visual evidence");
    QVERIFY(QDir().mkpath(directory));
    MainWindow window;window.resize(1248,828);window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    auto workspace=window.findChild<SmartTaxWorkspace*>();
    QVERIFY(workspace->OpenScenario("vehicle-rental"));
    auto panel=workspace->findChild<QWidget*>("vehicleRentalPanel");
    QTRY_VERIFY(panel->isVisible());
    panel->findChild<QCheckBox*>("vehicleRental_employee")->setChecked(true);
    panel->findChild<QCheckBox*>("vehicleRental_agreement")->setChecked(false);
    bool captured=false;
    QTimer::singleShot(100,[&](){
        auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());QVERIFY(dialog);
        QVERIFY(QTest::qWaitForWindowExposed(dialog));
        dialog->raise();dialog->activateWindow();
        QTRY_VERIFY(dialog->isActiveWindow());
        QVERIFY(!(dialog->windowFlags() & Qt::WindowContextHelpButtonHint));
        auto salary=dialog->findChild<QLineEdit*>("vehicleRentalWage_salary");QVERIFY(salary);
        salary->setText("10000");
        const auto fields=dialog->findChildren<QLineEdit*>();QVERIFY(!fields.isEmpty());
        for(auto field:fields){QVERIFY(field->isVisible());QVERIFY(dialog->rect().contains(QRect(field->mapTo(dialog,QPoint()),field->size())));}
        auto buttons=dialog->findChild<QDialogButtonBox*>();QVERIFY(buttons);
        QVERIFY(buttons->button(QDialogButtonBox::Ok)->isVisible());
        QVERIFY(buttons->button(QDialogButtonBox::Cancel)->isVisible());
        dialog->repaint();
        // Native screen capture needs the compositor to present the client paint.
        // Exposure and widget visibility alone did not establish that in round 2.
        QTest::qWait(750);
        const QRect frame=dialog->frameGeometry();auto screen=dialog->windowHandle()->screen();QVERIFY(screen);
        QVERIFY(screen->geometry().contains(frame));
        qInfo()<<"Wage dialog exposed/active; fields"<<fields.size()<<"frame"<<frame;
        captured=screen->grabWindow(0,frame.x(),frame.y(),frame.width(),frame.height()).save(directory+"/wage-dialog.png");
        buttons->button(QDialogButtonBox::Cancel)->click();
    });
    panel->findChild<QPushButton*>("vehicleRentalWages")->click();
    QVERIFY(captured);
    QCOMPARE(QDir(directory).entryList(QStringList()<<"*.png",QDir::Files).size(),1);
}

int main(int argc,char** argv)
{
    QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    VehicleRentalTest test;return QTest::qExec(&test,argc,argv);
}
#include "vehicle-rental-test.moc"
