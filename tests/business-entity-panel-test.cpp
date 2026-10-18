#include "businessentitypanel.h"
#include "historicalsmarttaxflows.h"
#include "workauthorization.h"
#include "smarttaxworkspace.h"
#include "mainwindow.h"
#include <QtTest>
#include <QFontDatabase>
#include <QCryptographicHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QScrollBar>
#include <QScrollArea>
#include <QScreen>
#include <QTemporaryDir>
#include <QTextBlock>
#include <QTextFragment>
#include <QAbstractTextDocumentLayout>

namespace {
QString Plain(const QString& html){QTextDocument document;document.setHtml(html);return document.toPlainText();}
SmartTaxRequest Example()
{
    SmartTaxRequest r;r.scenarioId="business-entity";
    r.values={{"industry",0},{"founders",1},{"futureChange",1},{"gross",6000000},{"cost",3500000}};return r;
}
void Input(BusinessEntityPanel& panel,const QString& key,const QString& value)
{panel.findChild<QLineEdit*>("entityInput_"+key)->setText(value);}
void Prepare(BusinessEntityPanel& panel)
{
    Input(panel,"gross","6000000");Input(panel,"cost","3500000");
    panel.findChild<QCheckBox*>("entityFutureChange")->setChecked(true);panel.SetActive(true);
}
}
class BusinessEntityTest : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase()
    {
        if(QApplication::platformName()=="offscreen") {
            QVERIFY(QFontDatabase::addApplicationFont("C:/Windows/Fonts/msyh.ttc")>=0);
            QVERIFY(QFontDatabase::addApplicationFont("C:/Windows/Fonts/msyhbd.ttc")>=0);
        }
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
        qInfo()<<"Platform"<<QApplication::platformName()<<"DPI"<<qApp->primaryScreen()->logicalDotsPerInch()<<"DPR"<<qApp->primaryScreen()->devicePixelRatio();
    }
    void originalOracle()
    {
        QFile file(QFINDTESTDATA("smart-tax-restoration/table-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
        int count=0;const auto cases=QJsonDocument::fromJson(file.readAll()).array();
        for(const auto& value:cases) {
            const auto item=value.toObject();if(item["scenario"].toString()!="business-entity")continue;
            QMap<QString,double> input;const auto object=item["input"].toObject();
            for(auto it=object.begin();it!=object.end();++it)input[it.key()]=it.value().toDouble();
            QStringList output;QString error;HistoricalSmartTaxFlows::BusinessEntity(input,output,error);
            QCOMPARE(error,item["error"].toString());
            if(error.isEmpty())QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(output.join("\n").toUtf8(),QCryptographicHash::Sha256).toHex()),item["sha256"].toString());
            ++count;
        }
        QCOMPARE(count,564);qInfo()<<"Original complete business-entity oracle cases:"<<count;
    }
    void fullTextAndExport()
    {
        BusinessEntityPanel panel;Prepare(panel);panel.Calculate();QTRY_VERIFY(!panel.ResultHtml().isEmpty());
        const auto expected=SmartTaxEngine::Calculate(Example());QVERIFY(expected.ok);
        QCOMPARE(panel.findChild<QTextBrowser*>("entityResult")->toPlainText(),Plain(expected.detailHtml).remove("<strong>"));
        QVERIFY(!panel.findChild<QTextBrowser*>("entityResult")->toPlainText().contains("<strong>"));
        QVERIFY(Plain(expected.detailHtml).contains(QStringLiteral("1人有限公司")));
        QTemporaryDir dir;QString error;const auto path=dir.filePath("result.html");
        QVERIFY(panel.SaveResult(path,&error));QFile saved(path);QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),panel.ResultHtml().toUtf8());
        QVERIFY(panel.SaveResult(dir.filePath("result.csv"),&error));QFile csv(dir.filePath("result.csv"));QVERIFY(csv.open(QIODevice::ReadOnly));
        QCOMPARE(csv.readAll(),SmartTaxTabularIo::ResultCsv(panel.ResultHtml()));
        QVERIFY(!panel.SaveResult(dir.filePath("missing/result.html"),&error));QVERIFY(!error.isEmpty());
        auto search=panel.findChild<QLineEdit*>("entitySearch");search->setText(QStringLiteral("1人有限公司"));
        panel.findChild<QPushButton*>("entityFind")->click();QCOMPARE(panel.findChild<QTextBrowser*>("entityResult")->textCursor().selectedText(),search->text());
    }
    void groupedIndustrySelection()
    {
        BusinessEntityPanel panel;Prepare(panel);panel.resize(1006,710);panel.show();
        auto combo=static_cast<BusinessEntityIndustryCombo*>(panel.findChild<QComboBox*>("entityInput_industry"));
        QCOMPARE(combo->count(),47);combo->showPopup();QTest::qWait(50);
        auto popup=combo->findChild<QFrame*>("entityIndustryPopup");QVERIFY(popup && popup->isVisible());
        QCOMPARE(popup->findChildren<QPushButton*>().size(),47);
        for(int i=0;i<combo->count();++i) {
            auto option=popup->findChild<QPushButton*>("entityIndustryOption_"+QString::number(i));QVERIFY(option);
            QCOMPARE(option->text(),combo->itemText(i));
            QVERIFY2(option->width()>=option->fontMetrics().width(option->text())+8,qPrintable(option->text()));
        }
        panel.Calculate();QTRY_VERIFY(!panel.ResultHtml().isEmpty());
        popup->findChild<QPushButton*>("entityIndustryOption_30")->click();
        QCOMPARE(combo->currentIndex(),30);QCOMPARE(combo->currentData().toInt(),30);QVERIFY(!popup->isVisible());QVERIFY(panel.ResultHtml().isEmpty());
        panel.Calculate();QTRY_VERIFY(!panel.ResultHtml().isEmpty());const QString html=panel.ResultHtml();
        QTest::keyClick(combo,Qt::Key_Space);popup=combo->findChild<QFrame*>("entityIndustryPopup");QVERIFY(popup->isVisible());
        QVERIFY(popup->findChild<QPushButton*>("entityIndustryOption_30")->isChecked());
        QTest::keyClick(popup,Qt::Key_Escape);QVERIFY(!popup->isVisible());QCOMPARE(panel.ResultHtml(),html);
        combo->showPopup();panel.SetActive(false);QVERIFY(!combo->findChild<QFrame*>("entityIndustryPopup")->isVisible());
    }
    void adaptiveResultPreview()
    {
        BusinessEntityPanel panel;Prepare(panel);panel.resize(1006,710);panel.show();panel.Calculate();QTRY_VERIFY(!panel.ResultHtml().isEmpty());
        auto browser=panel.findChild<QTextBrowser*>("entityResult");QCOMPARE(browser->font().pixelSize(),18);
        QVERIFY(panel.ResultHtml().contains("<img width='600'"));QVERIFY(!panel.ResultHtml().contains("<img width='1200'"));
        BusinessEntityResultBrowser reader(nullptr);reader.document()->setDocumentMargin(14);
        const auto result=SmartTaxEngine::Calculate(Example());reader.SetPreview(result.detailHtml);reader.show();
        for(const QSize size:{QSize(980,450),QSize(620,450),QSize(1100,500),QSize(620,450)}) {
            reader.resize(size);QTest::qWait(50);int images=0;
            for(auto block=reader.document()->begin();block.isValid();block=block.next())for(auto it=block.begin();!it.atEnd();++it) {
                const auto fragment=it.fragment();if(!fragment.charFormat().isImageFormat())continue;
                const auto format=fragment.charFormat().toImageFormat();const auto original=QImage::fromData(QByteArray::fromBase64(format.name().section(',',1).toLatin1()));
                QVERIFY(!original.isNull());const qreal dpr=reader.viewport()->devicePixelRatioF();
                QCOMPARE(format.width(),std::floor(qMin(qreal(reader.viewport()->width()-30),original.width()/dpr)));
                QVERIFY(format.width()*dpr<=original.width());
                QVERIFY(qAbs(format.height()/format.width()-qreal(original.height())/original.width())<0.001);++images;
            }
            QVERIFY(images>0);QCOMPARE(reader.horizontalScrollBar()->maximum(),0);QCOMPARE(reader.toPlainText(),Plain(result.detailHtml));
        }
        reader.SetPreview(result.detailHtml);QTest::qWait(50);QCOMPARE(reader.horizontalScrollBar()->maximum(),0);
    }
    void originalRendererProbe()
    {
        // Isolate the Qt image-resource warning with the unmodified renderer,
        // without a BusinessEntityPanel, animation or workspace instance.
        const auto result=SmartTaxEngine::Calculate(Example());QVERIFY(result.ok);
        QTextBrowser browser;browser.resize(1000,600);browser.setHtml(result.detailHtml);
        browser.show();QTest::qWait(50);
        QCOMPARE(browser.toPlainText(),Plain(result.detailHtml));
    }
    void clearChangeAndReopen()
    {
        BusinessEntityPanel panel;Prepare(panel);panel.Calculate();QTRY_VERIFY(!panel.ResultHtml().isEmpty());
        const auto saved=panel.ResultHtml();panel.SetActive(false);panel.SetActive(true);QCOMPARE(panel.ResultHtml(),saved);
        panel.findChild<QPushButton*>("entityClear")->click();QVERIFY(panel.ResultHtml().isEmpty());
        QCOMPARE(panel.findChild<QLineEdit*>("entityInput_gross")->text(),QString("6000000"));
        QVERIFY(!panel.findChild<QPushButton*>("entityCopy")->isEnabled());QVERIFY(!panel.findChild<QPushButton*>("entitySave")->isEnabled());
        QString error;QVERIFY(!panel.SaveResult("unused.html",&error));
        panel.Calculate();QTRY_VERIFY(!panel.ResultHtml().isEmpty());
        panel.findChild<QCheckBox*>("entityFutureChange")->setChecked(false);QVERIFY(panel.ResultHtml().isEmpty());
        panel.Calculate();QTRY_VERIFY(!panel.ResultHtml().isEmpty());
        panel.findChild<QComboBox*>("entityInput_founders")->setCurrentIndex(1);QVERIFY(panel.ResultHtml().isEmpty());
        panel.Calculate();QTRY_VERIFY(!panel.ResultHtml().isEmpty());
        Input(panel,"cost","123456");QVERIFY(panel.ResultHtml().isEmpty());
    }
    void staleReplyAndAuthorization()
    {
        BusinessEntityPanel panel;Prepare(panel);panel.Calculate();Input(panel,"gross","7000000");
        QTRY_VERIFY(panel.findChild<QPushButton*>("entityCalculate")->isEnabled());QVERIFY(panel.ResultHtml().isEmpty());
        panel.Calculate();panel.SetActive(false);QTRY_VERIFY(panel.findChild<QPushButton*>("entityCalculate")->isEnabled());QVERIFY(panel.ResultHtml().isEmpty());
        panel.SetActive(true);WorkAuthorization denied;panel.authorization=[&](){return &denied;};panel.Calculate();
        QVERIFY(panel.ResultHtml().isEmpty());QVERIFY(panel.findChild<QLabel*>("entityStatus")->text().contains(QStringLiteral("权限")));
    }
    void invalidAndBoundaryInputs()
    {
        BusinessEntityPanel panel;Prepare(panel);
        for(const QString& value:QStringList{"","abc","nan","-1","0","1.001"}) {
            Input(panel,"gross",value);panel.Calculate();QTRY_VERIFY(panel.findChild<QPushButton*>("entityCalculate")->isEnabled());
            QVERIFY(panel.ResultHtml().isEmpty());QVERIFY(!panel.findChild<QLabel*>("entityStatus")->text().isEmpty());
        }
        Input(panel,"gross","6000000");panel.findChild<QComboBox*>("entityInput_industry")->setCurrentIndex(-1);panel.Calculate();
        QTRY_VERIFY(panel.findChild<QPushButton*>("entityCalculate")->isEnabled());QVERIFY(panel.ResultHtml().isEmpty());
        for(double amount:{499999.99,500000.0,500000.01,4999999.99,5000000.0,5000000.01}) {
            auto request=Example();request.values["gross"]=amount;request.values["cost"]=amount/2;
            // Two-decimal monetary inputs: an odd-cent sales value needs a rounded cost.
            request.values["cost"]=std::round(request.values["cost"]*100)/100;
            QVERIFY(SmartTaxEngine::Calculate(request).ok);
        }
    }
    void layoutAndFeedback()
    {
        BusinessEntityPanel panel;Prepare(panel);panel.show();
        for(const QSize size:{QSize(1006,710),QSize(1118,742)}) {
            panel.resize(size);panel.Calculate();QTRY_VERIFY(!panel.ResultHtml().isEmpty());QTest::qWait(220);
            auto browser=panel.findChild<QTextBrowser*>("entityResult");
            QCOMPARE(panel.size(),size);QVERIFY(browser->height()>350);
            QCOMPARE(browser->horizontalScrollBar()->maximum(),0);
            auto gross=panel.findChild<QLineEdit*>("entityInput_gross");auto cost=panel.findChild<QLineEdit*>("entityInput_cost");
            QCOMPARE(gross->mapTo(&panel,QPoint()).y(),cost->mapTo(&panel,QPoint()).y());
            for(auto widget:panel.findChildren<QWidget*>())if(widget->isVisibleTo(&panel) && widget->parentWidget()==&panel) {
                QVERIFY2(panel.rect().contains(widget->geometry()),qPrintable(widget->objectName()));
            }
            auto animation=panel.findChild<QPropertyAnimation*>("entityResultFeedback");QCOMPARE(animation->state(),QAbstractAnimation::Stopped);
            QCOMPARE(static_cast<QGraphicsOpacityEffect*>(browser->graphicsEffect())->opacity(),1.0);
        }
        panel.hide();QVERIFY(!panel.findChild<QPropertyAnimation*>("entityResultFeedback")->state());
    }
    void workspaceLifecycle()
    {
        MainWindow window;window.resize(1248,828);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);QVERIFY(workspace->OpenScenario("business-entity"));
        auto panel=static_cast<BusinessEntityPanel*>(workspace->findChild<QWidget*>("businessEntityPanel"));QVERIFY(panel);
        Prepare(*panel);panel->Calculate();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
        QCOMPARE(workspace->ResultHtml(),panel->ResultHtml());
        const QString result=workspace->ResultHtml();
        QVERIFY(result.contains(SmartTaxEngine::Calculate(Example()).detailHtml));
        QTemporaryDir output;QString error;QVERIFY(workspace->SaveResult(output.filePath("host.html"),&error));
        QFile saved(output.filePath("host.html"));QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),result.toUtf8());
        const QStringList ids={"individual-fixed","invoice-general","intermediary","property-sale","retirement-age","pension",
            "capital-assessment","individual-company","procurement","vat-sales","invoice-uplift","property-rental","labor",
            "vehicle-rental","affiliation","loan-personal","vat-cost","vehicle-purchase","company-closure","internet-labor","capital-reduction"};
        for(const auto& id:ids) {
            QVERIFY(workspace->OpenScenario(id));QTest::qWait(10);QVERIFY(!panel->isVisible());
            auto detail=workspace->findChild<QWidget*>("smartTaxDetail");const QString style=detail->styleSheet();
            auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");const bool unitVisible=unit->isVisible();
            QVERIFY(workspace->OpenScenario("business-entity"));QTest::qWait(10);QVERIFY(panel->isVisible());QCOMPARE(workspace->ResultHtml(),result);
            QVERIFY(workspace->OpenScenario(id));QTest::qWait(10);QCOMPARE(detail->styleSheet(),style);QCOMPARE(unit->isVisible(),unitVisible);
        }
        QVERIFY(workspace->OpenScenario("business-entity"));workspace->ShowHome();QVERIFY(!panel->isVisible());
        QVERIFY(workspace->OpenScenario("business-entity"));QVERIFY(panel->isVisible());QCOMPARE(workspace->ResultHtml(),result);
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
            window.resize(size);QTest::qWait(100);QCOMPARE(window.size(),size);
            auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
            QCOMPARE(outer->horizontalScrollBar()->maximum(),0);QCOMPARE(outer->verticalScrollBar()->maximum(),0);
            QVERIFY(!workspace->findChild<QPushButton*>("smartTaxBack")->isVisible());
            QVERIFY(!workspace->findChild<QComboBox*>("smartTaxUnit")->isVisible());
            for(auto input:panel->findChildren<QLineEdit*>())QVERIFY(window.rect().contains(QRect(input->mapTo(&window,QPoint()),input->size())));
            const QString capture=QString::fromLocal8Bit(qgetenv("ENTITY_CAPTURE_DIR"));
            if(!capture.isEmpty()) {
                // The larger window records the enlarged original image itself.
                {
                    auto browser=panel->findChild<QTextBrowser*>("entityResult");
                    for(auto block=browser->document()->begin();block.isValid();block=block.next()) {
                        bool image=false;for(auto it=block.begin();!it.atEnd();++it)image|=it.fragment().charFormat().isImageFormat();
                        if(image){browser->verticalScrollBar()->setValue(qMax(0,int(browser->document()->documentLayout()->blockBoundingRect(block).top())-45));break;}
                    }
                    QTest::qWait(100);
                }
                QCOMPARE(QApplication::platformName(),QString("windows"));QVERIFY(QDir().mkpath(capture));
                const QString path=QDir(capture).filePath(QString::number(size.width())+".png");QVERIFY(!QFile::exists(path));
                QVERIFY(window.grab().save(path));qInfo()<<"Captured"<<path;
            }
        }
        panel->Clear();panel->Calculate();workspace->ShowHome();QTest::qWait(100);QVERIFY(panel->ResultHtml().isEmpty());
        QVERIFY(workspace->OpenScenario("business-entity"));QVERIFY(panel->ResultHtml().isEmpty());
    }
};
int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc,argv);BusinessEntityTest test;return QTest::qExec(&test,argc,argv);
}
#include "business-entity-panel-test.moc"
