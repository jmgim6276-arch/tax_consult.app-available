#include "loaninterestpanel.h"
#include "smarttaxworkspace.h"
#include "mainwindow.h"
#include <QtTest>
#include <QCryptographicHash>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QTabBar>
#include <QScrollArea>
#include <QDialogButtonBox>
#include <QTextDocument>
#ifdef Q_OS_WIN
#include <qt_windows.h>
#endif

class LoanUrlRecorder : public QObject
{
    Q_OBJECT
public:
    QUrl lastUrl;int calls=0;
    LoanUrlRecorder(){QDesktopServices::setUrlHandler("https",this,"Record");}
    ~LoanUrlRecorder(){QDesktopServices::unsetUrlHandler("https");}
public slots:
    void Record(const QUrl& url){lastUrl=url;++calls;}
};

namespace {
SmartTaxRequest Example(const QString& id)
{
    SmartTaxRequest r;r.scenarioId=id;
    for(const auto& s:SmartTaxEngine::Scenarios())if(s.id==id)
        for(const auto& f:s.fields)r.values[f.id]=f.hasDefault?f.defaultValue:1000000;
    r.values["unpaidCapital"]=200000;return r;
}
QString Plain(const QString& html){QTextDocument doc;doc.setHtml(html);return doc.toPlainText();}
void ClipboardState(QWidget* window,int side,const char* phase)
{
    quintptr clipboardWindow=0;quint32 owner=0;
#ifdef Q_OS_WIN
    const HWND handle=GetOpenClipboardWindow();DWORD process=0;
    if(handle)GetWindowThreadProcessId(handle,&process);
    clipboardWindow=reinterpret_cast<quintptr>(handle);owner=process;
#endif
    qInfo()<<"clipboard-contract"<<side<<phase<<QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs)
           <<"visible"<<window->isVisible()<<"active"<<window->isActiveWindow()<<"openWindow"<<clipboardWindow<<"ownerPid"<<owner;
}
LoanInterestPanel* Panel(MainWindow& window)
{
    auto workspace=window.findChild<SmartTaxWorkspace*>();workspace->OpenScenario("loan-personal");
    return static_cast<LoanInterestPanel*>(workspace->findChild<QWidget*>("loanInterestPanel"));
}
void Input(LoanInterestPanel* p,const QString& key,const QString& value)
{auto edit=p->findChild<QLineEdit*>("loanInput_"+key);Q_ASSERT(edit);edit->setText(value);}
void Choice(LoanInterestPanel* p,const QString& key,int value)
{auto radio=p->findChild<QRadioButton*>("loanChoice_"+key+"_"+QString::number(value));Q_ASSERT(radio);radio->click();}
}
class LoanInterestTest : public QObject
{
    Q_OBJECT
private slots:
    void numericOracle();
    void completeTextOracle();
    void boundaries();
    void independentResultsAndSave();
    void conditionsAndDialogs();
    void staleAndAba();
    void nativeLayout();
    void animationLifecycle();
    void visualBatch();
    void visualAnimations();
};

void LoanInterestTest::numericOracle()
{
    QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));int count=0;
    for(const auto& item:QJsonDocument::fromJson(file.readAll()).array()) {
        const auto c=item.toObject();const auto id=c["scenario"].toString();if(id!="loan-personal" && id!="loan-corporate")continue;
        auto r=Example(id);const auto input=c["input"].toObject();for(auto it=input.begin();it!=input.end();++it)r.values[it.key()]=it.value().toDouble();
        const auto result=SmartTaxEngine::Calculate(r);QVERIFY2(result.ok,qPrintable(result.error));
        const auto expected=c["output"].toObject();for(auto it=expected.begin();it!=expected.end();++it) {
            bool found=false;for(const auto& row:result.rows)if(row.id==it.key()){found=true;QVERIFY2(std::abs(row.value-it.value().toDouble())<0.000001,qPrintable(id+":"+it.key()));}QVERIFY(found);
        }
        r.unit=SmartTaxRequest::TenThousandYuan;r.values["principal"]/=10000;r.values["unpaidCapital"]/=10000;
        const auto wan=SmartTaxEngine::Calculate(r);QVERIFY(wan.ok);QCOMPARE(wan.detailHtml,result.detailHtml);QCOMPARE(wan.rows.size(),result.rows.size());
        for(int i=0;i<wan.rows.size();++i)QVERIFY(std::abs(wan.rows[i].value-result.rows[i].value)<0.000001);
        ++count;
    }
    QCOMPARE(count,162);qInfo("162 original numeric cases and their yuan/wan equivalents matched.");
}
void LoanInterestTest::completeTextOracle()
{
    QFile file(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));int count=0;
    for(const auto& item:QJsonDocument::fromJson(file.readAll()).array()) {
        const auto c=item.toObject();const auto id=c["scenario"].toString();if(id!="loan-personal" && id!="loan-corporate")continue;
        auto r=Example(id);const auto input=c["input"].toObject();for(auto it=input.begin();it!=input.end();++it)r.values[it.key()]=it.value().toDouble();
        const auto result=SmartTaxEngine::Calculate(r);QVERIFY2(result.ok,qPrintable(result.error));
        const int start=result.detailHtml.indexOf("'>")+2;const auto original=result.detailHtml.mid(start,result.detailHtml.size()-start-6);
        QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(original.toUtf8(),QCryptographicHash::Sha256).toHex()),c["sha256"].toString());++count;
    }
    QCOMPARE(count,48);qInfo("48 independent complete original output hashes matched.");
}
void LoanInterestTest::boundaries()
{
    for(const auto& id:QStringList{"loan-personal","loan-corporate"}) {
        auto r=Example(id);r.values["principal"]=-1;QVERIFY(!SmartTaxEngine::Calculate(r).ok);
        r.values["principal"]=0;QVERIFY(!SmartTaxEngine::Calculate(r).ok);
        r.values["principal"]=1000000;r.values["months"]=0;QVERIFY(!SmartTaxEngine::Calculate(r).ok);
        r.values["months"]=13;QVERIFY(!SmartTaxEngine::Calculate(r).ok);
        for(double month:{1.,12.}){r.values["months"]=month;QVERIFY(SmartTaxEngine::Calculate(r).ok);}
        r.values["capitalPaid"]=0;r.values["unpaidCapital"]=0;QVERIFY(!SmartTaxEngine::Calculate(r).ok);
        for(double unpaid:{999999.99,1000000.,1000000.01}) {r.values["unpaidCapital"]=unpaid;QVERIFY(SmartTaxEngine::Calculate(r).ok);}
        r.values["chargeInterest"]=0;r.values["lpr"]=0;auto unknown=SmartTaxEngine::Calculate(r);QVERIFY(unknown.ok);
        if(id=="loan-corporate")for(const auto& row:unknown.rows)QVERIFY(row.id!="vat" && row.id!="deemedInterest");
        r=Example(id);r.unit=SmartTaxRequest::Yuan;r.values["principal"]=1000000;
        r.values["capitalPaid"]=1;r.values["chargeInterest"]=1;r.values["months"]=12;r.values["lpr"]=3.0;
        for(double rate:{0.,2.99,3.0,3.01}) {
            r.values["annualRate"]=rate;const auto result=SmartTaxEngine::Calculate(r);QVERIFY(result.ok);
            for(const auto& row:result.rows)if(row.id=="deductibleInterest")QVERIFY(std::abs(row.value-qMin(rate,3.0)*10000)<0.000001);
            auto wan=r;wan.unit=SmartTaxRequest::TenThousandYuan;wan.values["principal"]/=10000;wan.values["unpaidCapital"]/=10000;
            QCOMPARE(SmartTaxEngine::Calculate(wan).detailHtml,result.detailHtml);
        }
        r.values["annualRate"]=-1;QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    }
}
void LoanInterestTest::independentResultsAndSave()
{
    MainWindow w;w.resize(1248,828);w.show();auto p=Panel(w);QVERIFY(p);QTRY_VERIFY(p->isVisible());Input(p,"principal","1000000");
    p->Calculate(0);QTRY_VERIFY(!p->ResultHtml(0).isEmpty());const auto first=p->ResultHtml(0);
    QCOMPARE(p->Result(0).detailHtml,SmartTaxEngine::Calculate(p->Request(0)).detailHtml);
    p->Calculate(1);QTRY_VERIFY(!p->ResultHtml(1).isEmpty());QCOMPARE(p->ResultHtml(0),first);
    for(int side=0;side<2;++side) {
        const auto original=SmartTaxEngine::Calculate(p->Request(side));
        const QString heading=QStringLiteral("<h3>原版计算过程与说明</h3>");QVERIFY(original.detailHtml.startsWith(heading));
        const QString narrative=original.detailHtml.mid(heading.size());
        QCOMPARE(p->ResultHtml(side),QStringLiteral("<!DOCTYPE html><html><head><meta charset='utf-8'></head><body>")+narrative+QStringLiteral("</body></html>"));
        QCOMPARE(p->findChild<QTextBrowser*>("loanResult_"+QString::number(side))->toPlainText(),Plain(narrative));
        QVERIFY(!p->ResultHtml(side).contains(QStringLiteral("原版计算过程与说明")));
        auto copy=p->findChild<QPushButton*>("loanCopy_"+QString::number(side));QVERIFY(copy);QVERIFY(copy->isVisible());QVERIFY(copy->isEnabled());
        // Let the previous native clipboard read finish before the next user action.
        QTest::qWait(100);
        ClipboardState(&w,side,"before-copy");
        QTest::mouseClick(copy,Qt::LeftButton);
        ClipboardState(&w,side,"after-copy");
        QCOMPARE(QApplication::clipboard()->text(),Plain(narrative));
        QTemporaryDir dir;QVERIFY(dir.isValid());QString error;p->SelectSide(side);QVERIFY(p->SaveResult(dir.filePath("result.html"),&error));
        QFile saved(dir.filePath("result.html"));QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),p->ResultHtml(side).toUtf8());
        qInfo()<<"save-contract"<<side<<"exact bytes matched";
        QVERIFY(!p->SaveResult(dir.filePath("missing/result.html"),&error));QVERIFY(!error.isEmpty());
    }
    Input(p,"personalRate","5");QVERIFY(p->ResultHtml(0).isEmpty());QVERIFY(!p->ResultHtml(1).isEmpty());
    p->Calculate(0);QTRY_VERIFY(!p->ResultHtml(0).isEmpty());Choice(p,"vatRate",1);QVERIFY(!p->ResultHtml(0).isEmpty());QVERIFY(p->ResultHtml(1).isEmpty());
    Input(p,"principal","2000000");QVERIFY(p->ResultHtml(0).isEmpty());QVERIFY(p->ResultHtml(1).isEmpty());
    Input(p,"principal","invalid");p->Calculate(0);QVERIFY(p->ResultHtml(0).isEmpty());QVERIFY(p->findChild<QTextBrowser*>("loanResult_0")->toPlainText().contains(QStringLiteral("有效")));
}
void LoanInterestTest::conditionsAndDialogs()
{
    MainWindow w;w.resize(1248,828);w.show();auto p=Panel(w);QTRY_VERIFY(p->isVisible());
    QVERIFY(!p->findChild<QLineEdit*>("loanInput_unpaidCapital")->isVisible());
    Choice(p,"capitalPaid",0);QVERIFY(p->findChild<QLineEdit*>("loanInput_unpaidCapital")->isVisible());Input(p,"unpaidCapital","200000");
    Choice(p,"chargeInterest",0);QVERIFY(!p->findChild<QLineEdit*>("loanInput_months")->isVisible());QVERIFY(!p->findChild<QLineEdit*>("loanInput_personalRate")->isVisible());
    Input(p,"principal","1000000");p->Calculate(0);QTRY_VERIFY(!p->ResultHtml(0).isEmpty());
    const auto previous=p->ResultHtml(0);auto open=p->findChild<QPushButton*>("loanLprReference");QVERIFY(open);
    QVERIFY(open->text().contains("3.0%"));QVERIFY(open->text().contains("2026-08-20"));
    LoanUrlRecorder reference;open->click();QCOMPARE(reference.calls,1);
    QCOMPARE(reference.lastUrl,QUrl("https://www.pbc.gov.cn/zhengcehuobisi/125207/125213/125440/3876551/2026082008353223017/index.html"));
    QCOMPARE(p->ResultHtml(0),previous);QCOMPARE(p->Request(0).values["lpr"],3.0);QCOMPARE(p->Request(1).values["lpr"],3.0);
    QVERIFY(!p->findChild<QDialog*>("loanLprDialog"));QVERIFY(!p->findChild<QLineEdit*>("loanLprValue"));
    Choice(p,"chargeInterest",1);QVERIFY(p->findChild<QLineEdit*>("loanInput_months")->isVisible());QCOMPARE(p->findChild<QLineEdit*>("loanInput_unpaidCapital")->text(),QString("200000"));
}
void LoanInterestTest::animationLifecycle()
{
    MainWindow w;w.resize(1248,828);w.show();auto p=Panel(w);QTRY_VERIFY(p->isVisible());
    Input(p,"principal","1000000");p->Calculate(0);QTRY_VERIFY(!p->ResultHtml(0).isEmpty());const auto saved=p->ResultHtml(0);
    const QStringList entries={"loanRateHelp_0","loanRateHelp_1","loanFooter_1","loanFooter_2","loanFooter_3"};
    for(int topic=0;topic<entries.size();++topic)for(int reopen=0;reopen<2;++reopen) {
        QPointer<QDialog> destroyed;QPointer<QTimeLine> clock;
        QTimer::singleShot(30,p,[&,topic,reopen](){
            auto d=p->findChild<QDialog*>("loanAnimationDialog");destroyed=d;QVERIFY(d);clock=d->findChild<QTimeLine*>();QVERIFY(clock);
            QCOMPARE(d->property("animationStep").toInt(),0);QVERIFY(d->property("animationPlaying").toBool());
            QTest::qWait(100);QVERIFY(d->property("animationProgress").toDouble()>0);
            auto play=d->findChild<QPushButton*>("loanAnimationPlay");play->click();QVERIFY(!d->property("animationPlaying").toBool());
            const auto progress=d->property("animationProgress");QTest::qWait(70);QCOMPARE(d->property("animationProgress"),progress);
            for(int step=0;step<3;++step) {
                QCOMPARE(d->findChild<QLabel*>("loanAnimationText")->text(),LoanInterestAnimation::Content(topic).steps[step].text);
                auto label=d->findChild<QLabel*>("loanAnimationText");QVERIFY(label->height()>=label->heightForWidth(label->width()));
                QVERIFY(d->rect().contains(QRect(label->mapTo(d,QPoint()),label->size())));
                if(step<2)d->findChild<QPushButton*>("loanAnimationNext")->click();
            }
            QVERIFY(!d->findChild<QPushButton*>("loanAnimationNext")->isEnabled());
            d->findChild<QPushButton*>("loanAnimationPrevious")->click();QCOMPARE(d->property("animationStep").toInt(),1);
            d->findChild<QPushButton*>("loanAnimationReplay")->click();QCOMPARE(d->property("animationStep").toInt(),0);QVERIFY(d->property("animationPlaying").toBool());
            if(reopen)d->reject();else d->findChild<QPushButton*>("loanAnimationClose")->click();
        });
        p->findChild<QPushButton*>(entries[topic])->click();QVERIFY(destroyed.isNull());QVERIFY(clock.isNull());QCOMPARE(p->ResultHtml(0),saved);
    }
    auto workspace=w.findChild<SmartTaxWorkspace*>();
    QTimer::singleShot(30,p,[workspace](){QVERIFY(workspace->OpenScenario("salary"));});p->findChild<QPushButton*>("loanRateHelp_0")->click();
    QVERIFY(!p->findChild<QDialog*>("loanAnimationDialog"));QVERIFY(!p->IsActive());
    QVERIFY(workspace->OpenScenario("loan-personal"));QCOMPARE(p->ResultHtml(0),saved);
}
void LoanInterestTest::staleAndAba()
{
    MainWindow w;w.resize(1248,828);w.show();auto p=Panel(w);auto workspace=w.findChild<SmartTaxWorkspace*>();QTRY_VERIFY(p->isVisible());
    Input(p,"principal","1000000");p->Calculate(0);Input(p,"principal","2000000");QTest::qWait(100);QVERIFY(p->ResultHtml(0).isEmpty());
    p->Calculate(0);QTRY_VERIFY(!p->ResultHtml(0).isEmpty());const auto saved=p->ResultHtml(0);
    QVERIFY(workspace->OpenScenario("loan-corporate"));QCOMPARE(p->ResultHtml(0),saved);QCOMPARE(p->Request(1).values["principal"],2000000.);
    p->Calculate(1);QVERIFY(workspace->OpenScenario("salary"));QTest::qWait(100);QVERIFY(p->ResultHtml(1).isEmpty());QVERIFY(!p->isVisible());
    auto salary=w.findChild<QWidget*>("salaryMeasurementPanel");Q_UNUSED(salary);
    QVERIFY(workspace->OpenScenario("loan-personal"));QTRY_VERIFY(p->isVisible());QCOMPARE(p->Request(0).unit,SmartTaxRequest::Yuan);QCOMPARE(p->ResultHtml(0),saved);
    QVERIFY(workspace->OpenScenario("vat-sales"));QVERIFY(!p->isVisible());QVERIFY(workspace->OpenScenario("loan-corporate"));QTRY_VERIFY(p->isVisible());
    workspace->ShowHome();QVERIFY(!p->IsActive());QVERIFY(workspace->OpenScenario("loan-corporate"));QTRY_VERIFY(p->IsActive());
    for(auto scroll:w.findChildren<QScrollArea*>())if(scroll->isVisible()){QCOMPARE(scroll->verticalScrollBar()->maximum(),0);QCOMPARE(scroll->horizontalScrollBar()->maximum(),0);}
}
void LoanInterestTest::nativeLayout()
{
    MainWindow w;w.show();auto p=Panel(w);auto workspace=w.findChild<SmartTaxWorkspace*>();
    for(const auto& size:QList<QSize>{QSize(1248,828),QSize(1360,860)}) {
        w.resize(size);QTest::qWait(80);QVERIFY(p->isVisible());
        QVERIFY(!workspace->findChild<QPushButton*>("smartTaxBack")->isVisible());QVERIFY(!workspace->findChild<QComboBox*>("smartTaxUnit")->isVisible());QVERIFY(!workspace->findChild<QTabBar*>("smartTaxScenario")->isVisible());
        for(auto button:p->findChildren<QPushButton*>())QVERIFY(button->text()!=QStringLiteral("?"));
        const double lpr=3.0;
        for(int vat:{6,1})for(int charged:{0,1})for(int paid:{0,1}) {
            QCOMPARE(p->Request(0).values["lpr"],lpr);Choice(p,"vatRate",vat);
            Choice(p,"chargeInterest",charged);Choice(p,"capitalPaid",paid);Input(p,"principal","1000000");Input(p,"unpaidCapital","200000");
            p->Calculate(0);p->Calculate(1);QTRY_VERIFY(!p->ResultHtml(0).isEmpty() && !p->ResultHtml(1).isEmpty());QTest::qWait(60);
            for(int side=0;side<2;++side){auto b=p->findChild<QTextBrowser*>("loanResult_"+QString::number(side));qInfo()<<size<<lpr<<vat<<charged<<paid<<side<<"viewport"<<b->viewport()->size()<<"document"<<b->document()->size();QVERIFY(p->ContentFits(side));}
            for(auto scroll:w.findChildren<QScrollArea*>())if(scroll->isVisible()){QCOMPARE(scroll->verticalScrollBar()->maximum(),0);QCOMPARE(scroll->horizontalScrollBar()->maximum(),0);}
            for(auto edit:p->findChildren<QLineEdit*>())if(edit->isVisible()){const auto top=edit->mapTo(p,QPoint(0,0));QVERIFY(p->rect().contains(QRect(top,edit->size())));}
            for(auto label:p->findChildren<QLabel*>())if(label->isVisible()){QVERIFY(label->width()>=label->sizeHint().width());QVERIFY(p->rect().contains(QRect(label->mapTo(p,QPoint()),label->size())));}
            for(auto button:p->findChildren<QAbstractButton*>())if(button->isVisible()){QVERIFY(button->width()>=button->sizeHint().width());QVERIFY(p->rect().contains(QRect(button->mapTo(p,QPoint()),button->size())));}
        }
    }
}
void LoanInterestTest::visualBatch()
{
    const auto output=qgetenv("LOAN_CAPTURE_DIR");if(output.isEmpty())QSKIP("Explicit serial GUI/capture allocation required.");
    QDir dir(QString::fromLocal8Bit(output));QVERIFY(dir.mkpath("."));MainWindow w;w.show();auto p=Panel(w);
    for(const auto& size:QList<QSize>{QSize(1248,828),QSize(1360,860)})for(int state=0;state<4;++state) {
        w.resize(size);Choice(p,"capitalPaid",state==1 || state==3?0:1);Choice(p,"chargeInterest",state==1?0:1);
        p->Clear(0);p->Clear(1);Input(p,"principal",state==0?QString():QString("1000000"));Input(p,"unpaidCapital","200000");
        if(state){p->Calculate(0);p->Calculate(1);QTRY_VERIFY(!p->ResultHtml(0).isEmpty() && !p->ResultHtml(1).isEmpty());}
        QTest::qWait(100);QVERIFY(w.grab().save(dir.filePath(QString("loan-%1x%2-state%3.png").arg(size.width()).arg(size.height()).arg(state))));
    }
}
void LoanInterestTest::visualAnimations()
{
    const auto output=qgetenv("LOAN_CAPTURE_DIR");if(output.isEmpty())QSKIP("Explicit animation capture allocation required.");
    QDir dir(QString::fromLocal8Bit(output));QVERIFY(dir.mkpath("."));MainWindow w;w.resize(1248,828);w.show();auto p=Panel(w);
    const QStringList entries={"loanRateHelp_0","loanRateHelp_1","loanFooter_1","loanFooter_2","loanFooter_3"};
    for(int topic=0;topic<entries.size();++topic) {
        bool captured=false;
        QTimer::singleShot(40,p,[&,topic](){
            auto d=static_cast<LoanInterestAnimation::Dialog*>(p->findChild<QDialog*>("loanAnimationDialog"));QVERIFY(d);
            d->ShowStep(1,false);QTest::qWait(40);captured=d->grab().save(dir.filePath(QString("loan-animation-%1.png").arg(topic)));d->reject();
        });
        p->findChild<QPushButton*>(entries[topic])->click();QVERIFY(captured);
    }
}
int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    LoanInterestTest test;return QTest::qExec(&test,argc,argv);
}
#include "loan-interest-test.moc"
