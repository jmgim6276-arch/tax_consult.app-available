#include "capitalassessmentpanel.h"
#include "smarttaxworkspace.h"
#include "smarttaxengine.h"
#include "mainwindow.h"
#include "startupappearance.h"
#include <QtTest>
#include <QAbstractTextDocumentLayout>
#include <QCryptographicHash>
#include <QComboBox>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QListWidget>
#include <QScrollArea>
#include <QTemporaryDir>
#include <QTextDocumentFragment>

namespace {
SmartTaxRequest Request(int kind,double amount,SmartTaxRequest::Unit unit=SmartTaxRequest::Yuan)
{
    SmartTaxRequest r;r.scenarioId="capital-assessment";r.unit=unit;
    r.values={{"capitalKind",double(kind)},{"capitalValue",amount}};return r;
}
QString Original(const QString& detail)
{
    const int start=detail.indexOf("'>")+2;
    return detail.mid(start,detail.size()-start-6);
}
QString Plain(const QString& html)
{
    return QTextDocumentFragment::fromHtml(html).toPlainText().simplified();
}
CapitalAssessmentPanel* Panel(SmartTaxWorkspace* workspace)
{
    return static_cast<CapitalAssessmentPanel*>(workspace->findChild<QWidget*>("capitalAssessmentPanel"));
}
SmartTaxWorkspace* Open(MainWindow& window)
{
    auto menu=window.findChild<QListWidget*>("moduleList");int row=-1;
    for(int i=0;i<menu->count();++i)if(menu->item(i)->data(Qt::UserRole).toString()=="smart-tax")row=i;
    if(row<0)return nullptr;
    menu->setCurrentRow(row);
    auto workspace=window.findChild<SmartTaxWorkspace*>();
    if(!workspace || !workspace->OpenScenario("capital-assessment"))return nullptr;
    return workspace;
}
}

class CapitalAssessmentTest : public QObject
{
    Q_OBJECT
private slots:
    void originalOracleAndBoundaries();
    void completeResultAndGeometry();
    void errorsDraftsAndStaleReplies();
    void captureBatch();
};

void CapitalAssessmentTest::originalOracleAndBoundaries()
{
    QFile f(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json"));QVERIFY(f.open(QIODevice::ReadOnly));
    const auto cases=QJsonDocument::fromJson(f.readAll()).array();int compared=0;
    for(const auto value:cases) {
        const auto c=value.toObject();if(c["scenario"].toString()!="capital-assessment")continue;
        const auto v=c["input"].toObject();const int kind=v["capitalKind"].toInt();const double amount=v["capitalValue"].toDouble();
        for(auto unit:{SmartTaxRequest::Yuan,SmartTaxRequest::TenThousandYuan}) {
            const auto r=SmartTaxEngine::Calculate(Request(kind,unit==SmartTaxRequest::Yuan?amount:amount/10000,unit));
            QVERIFY2(r.ok,qPrintable(r.error));
            QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(Original(r.detailHtml).toUtf8(),QCryptographicHash::Sha256).toHex()),c["sha256"].toString());
            ++compared;
        }
    }
    QCOMPARE(compared,96);
    for(int kind=0;kind<16;++kind) {
        for(double amount:{0.01,1000000000.0})QVERIFY(SmartTaxEngine::Calculate(Request(kind,amount)).ok);
        const auto zero=SmartTaxEngine::Calculate(Request(kind,0));QCOMPARE(zero.ok,kind>=4);
        for(double amount:{-0.01,0.001,1000000000.01})QVERIFY(!SmartTaxEngine::Calculate(Request(kind,amount)).ok);
    }
    QVERIFY(!SmartTaxEngine::Calculate(Request(-1,100000)).ok);
    QVERIFY(!SmartTaxEngine::Calculate(Request(16,100000)).ok);
    qInfo("96 original complete-output hashes and all 16 type boundaries compared; original fixture unchanged");
}

void CapitalAssessmentTest::completeResultAndGeometry()
{
    MainWindow window;window.show();auto workspace=Open(window);QVERIFY(workspace);
    QTemporaryDir saved;QVERIFY(saved.isValid());int count=0;double tallest=0;int smallestViewport=10000;
    for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QTest::qWait(60);QCOMPARE(window.size(),size);
        auto panel=Panel(workspace);QVERIFY(panel && panel->isVisible());
        auto result=panel->findChild<QTextBrowser*>("capitalAssessmentResult");QVERIFY(result);
        auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
        qInfo()<<"CAPITAL_GEOMETRY"<<window.size()<<"panel"<<panel->geometry()<<"result"<<result->geometry()<<"outer"<<outer->viewport()->size();
        QCOMPARE(panel->Kinds()->buttons().size(),16);
        QVERIFY(!workspace->findChild<QComboBox*>("smartTaxUnit")->isVisible());
        QVERIFY(!workspace->findChild<QPushButton*>("smartTaxBack")->isVisible());
        for(auto button:workspace->findChildren<QAbstractButton*>())
            if(button->isVisible())QVERIFY(button->text()!=QStringLiteral("?"));
        for(auto radio:panel->findChildren<QRadioButton*>()) {
            QVERIFY(radio->isVisible());QVERIFY(radio->width()>=radio->minimumSizeHint().width());
            QVERIFY(panel->rect().contains(QRect(radio->mapTo(panel,QPoint()),radio->size())));
        }
        for(int kind=0;kind<16;++kind)for(double amount:{1000.0,100000.0,1000000.0,1000000000.0}) {
            auto radio=panel->Kinds()->button(kind);
            QTest::mouseClick(radio,Qt::LeftButton,Qt::NoModifier,QPoint(8,radio->height()/2));
            QCOMPARE(panel->Kinds()->checkedId(),kind);
            for(auto button:panel->Kinds()->buttons())QCOMPARE(button->isChecked(),panel->Kinds()->id(button)==kind);
            panel->Amount()->setText(QString::number(amount,'f',2));panel->CalculateButton()->click();
            QTRY_VERIFY_WITH_TIMEOUT(panel->CalculateButton()->isEnabled(),30000);
            QVERIFY2(!workspace->ResultHtml().isEmpty(),qPrintable(result->toPlainText()));
            const auto oracle=SmartTaxEngine::Calculate(Request(kind,amount));QVERIFY(oracle.ok);
            QCOMPARE(result->property("capitalOriginalHtml").toString(),oracle.detailHtml);
            QCOMPARE(result->toPlainText().simplified(),Plain(Original(oracle.detailHtml)));
            QVERIFY(workspace->ResultHtml().contains(oracle.detailHtml));
            QString error;const QString path=saved.path()+QString("/%1.html").arg(count++);
            QVERIFY2(workspace->SaveResult(path,&error),qPrintable(error));
            QFile file(path);QVERIFY(file.open(QIODevice::ReadOnly));QCOMPARE(file.readAll(),workspace->ResultHtml().toUtf8());
            const double height=result->document()->documentLayout()->documentSize().height();
            tallest=qMax(tallest,height);smallestViewport=qMin(smallestViewport,result->viewport()->height());
            QVERIFY2(height<=result->viewport()->height(),qPrintable(QString("kind %1 document %2 viewport %3").arg(kind).arg(height).arg(result->viewport()->height())));
            QCOMPARE(result->verticalScrollBar()->maximum(),0);QCOMPARE(result->horizontalScrollBar()->maximum(),0);
            QCOMPARE(outer->verticalScrollBar()->maximum(),0);QCOMPARE(outer->horizontalScrollBar()->maximum(),0);
            QVERIFY(result->mapTo(outer->viewport(),QPoint(0,result->height())).y()<=outer->viewport()->height());
            const auto link=panel->MaterialButton();QVERIFY(link->mapTo(outer->viewport(),QPoint(0,link->height())).y()<=outer->viewport()->height());
        }
    }
    QCOMPARE(count,128);qInfo()<<"128 complete output/save/geometry comparisons; tallest document"<<tallest<<"smallest viewport"<<smallestViewport;
}

void CapitalAssessmentTest::errorsDraftsAndStaleReplies()
{
    MainWindow window;window.resize(1248,828);window.show();auto workspace=Open(window);QVERIFY(workspace);
    auto panel=Panel(workspace);QVERIFY(panel);auto result=panel->findChild<QTextBrowser*>("capitalAssessmentResult");
    panel->SetKind(0);
    for(const QString input:{QString(),QString("0"),QString("-1"),QString("0.001"),QString("1000000000.01"),QString("invalid")}) {
        panel->Amount()->setText(input);panel->CalculateButton()->click();QTRY_VERIFY(panel->CalculateButton()->isEnabled());
        QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(!result->toPlainText().isEmpty());
    }
    panel->SetKind(8);panel->Amount()->setText("123456.78");panel->CalculateButton()->click();
    QVERIFY(!panel->CalculateButton()->isEnabled());panel->Amount()->setText("123456.79");
    QTRY_VERIFY(panel->CalculateButton()->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
    panel->CalculateButton()->click();QTRY_VERIFY(panel->CalculateButton()->isEnabled());QVERIFY(!workspace->ResultHtml().isEmpty());
    panel->ClearButton()->click();QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(result->toPlainText().isEmpty());
    QCOMPARE(panel->Amount()->text(),QString("123456.79"));QCOMPARE(panel->Kinds()->checkedId(),8);
    auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");unit->setCurrentIndex(1);QCOMPARE(unit->currentIndex(),0);
    panel->CalculateButton()->click();QVERIFY(workspace->OpenScenario("corporate-income"));
    auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
    QVERIFY(!Panel(workspace));QVERIFY(unit->isVisible());QVERIFY(workspace->findChild<QPushButton*>("smartTaxBack")->isVisible());
    unit->setCurrentIndex(1);QCOMPARE(unit->currentIndex(),1);
    QVERIFY(workspace->OpenScenario("capital-assessment"));panel=Panel(workspace);QVERIFY(panel);
    QCOMPARE(unit->currentIndex(),0);QCOMPARE(panel->Amount()->text(),QString("123456.79"));QCOMPARE(panel->Kinds()->checkedId(),8);
    QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(workspace->OpenScenario("corporate-income"));QCOMPARE(unit->currentIndex(),1);
    QVERIFY(workspace->OpenScenario("capital-assessment"));workspace->ShowHome();QVERIFY(workspace->OpenScenario("capital-assessment"));
    QCOMPARE(Panel(workspace)->Amount()->text(),QString("123456.79"));
    for(const QString other:{QString("equity-structure"),QString("annual-planning")}) {
        QVERIFY(workspace->OpenScenario(other));unit->setCurrentIndex(1);QCOMPARE(unit->currentIndex(),1);
        auto form=workspace->findChild<QScrollArea*>("smartTaxFormScroll");QVERIFY(form);
        const auto vertical=form->verticalScrollBarPolicy(),horizontal=form->horizontalScrollBarPolicy();
        QVERIFY(workspace->OpenScenario("capital-assessment"));
        QCOMPARE(Panel(workspace)->Amount()->text(),QString("123456.79"));QCOMPARE(unit->currentIndex(),0);
        QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(workspace->OpenScenario(other));QCOMPARE(unit->currentIndex(),1);
        QCOMPARE(form->verticalScrollBarPolicy(),vertical);QCOMPARE(form->horizontalScrollBarPolicy(),horizontal);
        QVERIFY(workspace->OpenScenario("capital-assessment"));
    }
    WorkAuthorization authorization;authorization.Grant({"smart-tax"},60000);workspace->SetAuthorization(&authorization);
    panel=Panel(workspace);result=panel->findChild<QTextBrowser*>("capitalAssessmentResult");
    panel->CalculateButton()->click();authorization.Deny();QTRY_VERIFY(panel->CalculateButton()->isEnabled());
    QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(result->toPlainText().contains(QStringLiteral("权限")));
    panel->CalculateButton()->click();QVERIFY(workspace->ResultHtml().isEmpty());
    authorization.Grant({"smart-tax"},60000);panel->CalculateButton()->click();QTRY_VERIFY(panel->CalculateButton()->isEnabled());
    QVERIFY(!workspace->ResultHtml().isEmpty());workspace->SetAuthorization(nullptr);
}

void CapitalAssessmentTest::captureBatch()
{
    if(!qEnvironmentVariableIsSet("SYY_CAPITAL_CAPTURE"))QSKIP("Capture requires an explicitly authorized batch and serial GUI slot");
    const QString directory=QString::fromLocal8Bit(qgetenv("SYY_CAPITAL_CAPTURE"));QVERIFY(QDir().mkpath(directory));
    MainWindow window;window.show();auto workspace=Open(window);QVERIFY(workspace);
    for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
        window.resize(size);QTest::qWait(80);auto panel=Panel(workspace);
        QVERIFY(window.grab().save(directory+QString("/empty-%1.png").arg(size.width())));
        for(int kind:{0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15}) {
            panel->SetKind(kind);panel->Amount()->setText("100000.00");panel->CalculateButton()->click();QTRY_VERIFY(panel->CalculateButton()->isEnabled());
            QVERIFY(window.grab().save(directory+QString("/kind-%1-%2.png").arg(kind).arg(size.width())));
        }
        panel->Amount()->clear();panel->CalculateButton()->click();
        QVERIFY(window.grab().save(directory+QString("/error-%1.png").arg(size.width())));
        panel->Amount()->setText("100000.00");
    }
}

int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    app.setWindowIcon(StartupAppearance::WindowIcon());
    QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    CapitalAssessmentTest test;return QTest::qExec(&test,argc,argv);
}
#include "capital-assessment-test.moc"
