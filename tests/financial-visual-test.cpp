// Native Qt visual evidence runner. Only synthetic Adapter captures are allowed.
// Does not call the analysis controller, account service, updater or exporters.
#include "mainwindow.h"
#include "analysisworkspace.h"
#include "analysisresultwidget.h"
#include "readingview.h"
#include <QApplication>
#include <QClipboard>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QScreen>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QTemporaryDir>
#include <QTextBrowser>
#include <QToolButton>
#include <QWindow>
#include <QtTest>

static QStringList Strings(const QJsonValue& value)
{
    QStringList result;
    for (const auto& item : value.toArray()) result.append(item.toString());
    return result;
}

static QVector<AnalysisDetailSection> Details(const QJsonValue& value)
{
    QVector<AnalysisDetailSection> result;
    for (const auto& item : value.toArray()) {
        const auto o=item.toObject(); AnalysisDetailSection section;
        section.id=o["id"].toString(); section.period=o["period"].toString(); section.unit=o["unit"].toString();
        section.previousColumn=o["previousColumn"].toString(); section.currentColumn=o["currentColumn"].toString();
        section.comparisonBasis=o["basis"].toString();
        section.title=o["title"].toString();
        for (const auto& element : o["rows"].toArray()) {
            const auto r=element.toObject(); AnalysisDetailRow row;
            row.id=r["id"].toString(); row.label=r["label"].toString(); row.originalItem=r["originalItem"].toString();
            row.group=r["group"].toString();
            row.previousValue=r["previous"].toString(); row.currentValue=r["current"].toString();
            row.previousSource=r["previousSource"].toString(); row.currentSource=r["currentSource"].toString();
            row.difference=r["difference"].toString(); row.changeRate=r["changeRate"].toString(); row.changeReason=r["changeReason"].toString();
            section.rows.append(row);
        }
        result.append(section);
    }
    return result;
}

static AnalysisSummary Summary(const QJsonObject& capture, const QString& name)
{
    AnalysisSummary result;
    result.analysisId="visual-synthetic-"+name;
    result.company=capture["company"].toString()+QStringLiteral("（合成数据）"); result.period=capture["period"].toString();
    result.context=capture["context"].toString();
    result.analyzedAt=QDateTime(QDate(2026,9,20),QTime(10,30));
    result.financialAdvantages=Strings(capture["advantages"]); result.financialRisks=Strings(capture["risks"]);
    result.financialActions=Strings(capture["actions"]); result.financialConclusion=capture["conclusion"].toString();
    result.taxScore=capture["score"].toInt(); result.taxTitle=capture["taxTitle"].toString();
    result.taxConclusion=capture["taxConclusion"].toString(); result.taxAdvantages=Strings(capture["taxAdvantages"]);
    result.taxRisks=Strings(capture["taxRisks"]);
    result.balanceDetails=Details(capture["balanceDetails"]); result.incomeDetails=Details(capture["incomeDetails"]);
    for (const auto& item : capture["metrics"].toArray()) {
        const auto o=item.toObject(); AnalysisDisplayMetric m;
        m.id=o["id"].toString(); m.label=o["label"].toString(); m.value=o["value"].toString(); m.unit=o["unit"].toString();
        m.source=o["source"].toString(); m.unavailableReason=o["reason"].toString();
        m.basis=o["basis"].toString(); result.metrics.append(m);
    }
    for (const auto& item : capture["findings"].toArray()) {
        const auto o=item.toObject(); AnalysisFinding f;
        f.id=o["id"].toString(); f.kind=o["kind"].toString(); f.ruleId=o["rule"].toString();
        f.title=o["title"].toString(); f.explanation=o["explanation"].toString(); f.period=o["period"].toString();
        f.context=o["context"].toString(); f.calculation=o["calculation"].toString(); f.behaviorSource=o["source"].toString();
        f.approvalStatus=o["status"].toString(); f.approvalGap=o["gap"].toString();
        for (const auto& item : o["evidence"].toArray()) {
            const auto e=item.toObject(); f.evidence.append({e["target"].toString(),e["label"].toString(),e["values"].toString()});
        }
        result.financialFindings.append(f);
    }
    return result;
}

int main(int argc, char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc,argv);
    if (app.arguments().size()==2 && app.arguments()[1]=="--probe") {
        for (auto* screen : app.screens()) qInfo()<<QGuiApplication::platformName()<<screen->geometry()
            <<screen->availableGeometry()<<screen->logicalDotsPerInch()<<screen->devicePixelRatio();
        return 0;
    }
    const bool checkOnly=app.arguments().size()==5 && app.arguments()[4]=="--check-only";
    if ((!checkOnly && app.arguments().size()!=4) || QGuiApplication::platformName()!="windows") return 2;
    const QString source=app.arguments()[1], output=app.arguments()[2], scale=app.arguments()[3];
    QTemporaryDir settings; app.setOrganizationName("CaishuiVisualTests"); app.setApplicationName("SyntheticFinancialReview");
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,settings.path());
    qputenv("SYY_LIBRARY_PATH",QFile::encodeName(settings.path()+"/no-private-library"));
    qputenv("SYY_LEGACY_PPT_CONFIG",QFile::encodeName(settings.path()+"/no-ppt-config.ini"));
    app.setStyle("Fusion"); app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss"); if (!style.open(QIODevice::ReadOnly)) return 3;
    app.setStyleSheet(QString::fromUtf8(style.readAll()));
    QJsonObject cases;
    QStringList sourceHashes;
    for (const auto& file : QDir(source).entryList({"*.json"},QDir::Files)) {
        QFile input(QDir(source).filePath(file)); if (!input.open(QIODevice::ReadOnly)) return 4;
        const QByteArray bytes=input.readAll();
        sourceHashes << file+":"+QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex());
        const auto data=QJsonDocument::fromJson(bytes).object();
        for (auto it=data.begin();it!=data.end();++it) cases.insert(it.key(),it.value());
    }
    struct Shot {
        QString name; QSize size; QString sample; QString anchor; bool zoom;
        Shot() : zoom(false) {}
        Shot(QString n,QSize s,QString c,QString a,bool z=false) : name(n),size(s),sample(c),anchor(a),zoom(z) {}
    };
    QVector<Shot> shots={
        {"minimum-top",{1120,720},"A.xlsx",QString()},
        {"default-top",{1360,860},"A.xlsx",QString()}};
    if (scale=="native") shots += QVector<Shot>{
        {"minimum-long-balance",{1120,720},"balance-long.xlsx","balance"},
        {"default-income-mixed",{1360,860},"B-mixed.xlsx","income"},
        {"minimum-basis",{1120,720},"A.xlsx","basis-net-margin"},
        {"minimum-search-zoom",{1120,720},"balance-long.xlsx","balance",true},
        {"default-income-missing",{1360,860},"missing.xlsx","fin.is.dcwfy"},
        {"default-cumulative",{1360,860},"income-cumulative.xlsx","income"}};
    if (scale=="1.5") shots.append({"minimum-search-zoom",{1120,720},"balance-long.xlsx","balance",true});
    QJsonArray manifest;
    QDir().mkpath(output);
    for (const auto& shot : shots) {
        if (!cases[shot.sample].toObject()["succeeded"].toBool()) { qCritical()<<"Missing synthetic capture"<<shot.sample; return 5; }
        MainWindow window;
        auto summary=Summary(cases[shot.sample].toObject(),shot.sample);
        if (shot.zoom) summary.company=QStringLiteral("用于验证换行的超长企业名称（合成数据）").repeated(4);
        AnalysisWorkspace* workspace=nullptr;
        for (auto* candidate : window.findChildren<AnalysisWorkspace*>())
            if (candidate->findChild<AnalysisResultWidget*>()) { workspace=candidate; break; }
        if (!workspace) return 6;
        quint64 request=0;
        QObject::connect(&window,&MainWindow::ReviewRequested,[&](const QString& module,quint64 id,const QStringList&,const AnalysisParameters&) {
            if (module=="financial-statements") request=id;
        });
        workspace->SetPreviewReadyState({"synthetic.xlsx"});
        workspace->findChild<QPushButton*>("primaryButton")->click();
        if (!request) return 7;
        window.SetAnalysisReady("financial-statements",request,summary);
        window.resize(shot.size); window.show(); window.activateWindow();
        QTest::qWait(150);
        auto* reader=workspace->findChild<ReadingView*>();
        auto* browser=workspace->findChild<QTextBrowser*>("analysisSummaryBrowser");
        reader->SetZoomPercent(100);
        if (!shot.anchor.isEmpty()) browser->anchorClicked(QUrl("#"+shot.anchor));
        if (shot.zoom) {
            reader->findChild<QToolButton*>("readingFind")->click();
            reader->findChild<QLineEdit*>("readingQuery")->setText(QStringLiteral("合成待核对长项目 099"));
            reader->SetZoomPercent(200);
        }
        QTest::qWait(100);
        const QString file=shot.name+"-"+scale+".png";
        auto* outer=qobject_cast<QScrollArea*>(workspace->parentWidget()->parentWidget());
        int matchTop=-1, matchBottom=-1;
        if (shot.zoom && browser->extraSelections().size()==1) {
            const auto match=browser->extraSelections().first().cursor;
            auto start=match; start.setPosition(match.selectionStart());
            matchTop=browser->cursorRect(start).top(); matchBottom=browser->cursorRect(match).bottom();
        }
        qInfo()<<"GEOMETRY"<<file<<"body"<<browser->viewport()->size()
            <<"outer"<<(outer ? outer->verticalScrollBar()->maximum() : -1)
            <<"horizontal"<<browser->horizontalScrollBar()->maximum()<<"match"<<matchTop<<matchBottom;
        if (window.size()!=shot.size || !outer || outer->verticalScrollBar()->maximum()!=0
            || browser->horizontalScrollBar()->maximum()!=0
            || (shot.zoom && (matchTop<0 || matchBottom>=browser->viewport()->height()))) return 10;
        if (checkOnly) { window.close(); continue; }
        const QPixmap pixels=window.grab();
        if (pixels.isNull() || !pixels.save(QDir(output).filePath(file))) return 8;
        auto* screen=window.windowHandle()->screen();
        manifest.append(QJsonObject{{"file",file},{"sample",shot.sample},{"anchor",shot.anchor},
            {"requestedWidth",shot.size.width()},{"requestedHeight",shot.size.height()},
            {"actualWidth",window.width()},{"actualHeight",window.height()},
            {"pixelWidth",pixels.width()},{"pixelHeight",pixels.height()},{"dpr",pixels.devicePixelRatio()},
            {"logicalDpi",screen->logicalDotsPerInch()},{"physicalDpi",screen->physicalDotsPerInch()},
            {"availableWidth",screen->availableGeometry().width()},{"availableHeight",screen->availableGeometry().height()},
            {"platform",QGuiApplication::platformName()},{"qtScaleFactor",QString::fromLatin1(qgetenv("QT_SCALE_FACTOR"))},
            {"fontScale",reader->ZoomPercent()},{"bodyWidth",browser->viewport()->width()},
            {"bodyHeight",browser->viewport()->height()},{"outerScroll",outer ? outer->verticalScrollBar()->maximum() : -1},
            {"bodyHorizontalScroll",browser->horizontalScrollBar()->maximum()},{"matchTop",matchTop},{"matchBottom",matchBottom},
            {"htmlSha256",QString::fromLatin1(QCryptographicHash::hash(browser->toHtml().toUtf8(),QCryptographicHash::Sha256).toHex())}});
        qInfo()<<"CAPTURED"<<file<<pixels.size()<<"DPR"<<pixels.devicePixelRatio();
        window.close();
    }
    if (checkOnly) return 0;
    QFile metadata(QDir(output).filePath("manifest-"+scale+".json"));
    if (!metadata.open(QIODevice::WriteOnly)) return 9;
    metadata.write(QJsonDocument(QJsonObject{{"sources",QJsonArray::fromStringList(sourceHashes)},{"captures",manifest}}).toJson());
    return 0;
}
