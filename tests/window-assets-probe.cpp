#include "mainwindow.h"
#include "desktopdisplaypolicy.h"
#include "adaptivewindow.h"
#include "caishui-version.h"
#include <QApplication>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QFont>
#include <QGridLayout>
#include <QImage>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QListWidget>
#include <QPainter>
#include <QPushButton>
#include <QScrollBar>
#include <QTemporaryDir>
#include <QTimer>
#include <cstdio>
#include <cstdlib>

static void settle() { QEventLoop loop;QTimer::singleShot(150,&loop,&QEventLoop::quit);loop.exec(); }

int main(int argc,char** argv)
{
    DesktopDisplayPolicy::Initialize();
    QApplication app(argc,argv);
    app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    app.setApplicationVersion(QString::fromLatin1(CAISHUI_VERSION));
    QFile style(":/styles/styles.qss");if(!style.open(QIODevice::ReadOnly))return 2;
    app.setStyleSheet(QString::fromUtf8(style.readAll()));
    const auto arguments=app.arguments();
    const int stateArg=arguments.indexOf("--capture-state"),outputArg=arguments.indexOf("--capture-output"),libraryArg=arguments.indexOf("--visual-library");
    const QString captureState=stateArg>=0?arguments.value(stateArg+1):QString();
    const QString captureOutput=outputArg>=0?arguments.value(outputArg+1):QString();
    const bool preflight=arguments.contains("--preflight");
    const QStringList states={"smart-normal","smart-maximized","contract-normal","contract-maximized"};
    if(!captureState.isEmpty() && (!states.contains(captureState) || captureOutput.isEmpty() || QFileInfo::exists(captureOutput)))return 5;
    QTemporaryDir library;if(!library.isValid())return 3;
    QImage cover(528,752,QImage::Format_RGB32);cover.fill(QColor("#E5EEF9"));
    {QPainter painter(&cover);painter.setPen(QColor("#1768B3"));painter.drawRect(10,10,507,731);painter.drawText(cover.rect(),Qt::AlignCenter,QStringLiteral("合成资料封面"));}
    if(!cover.save(library.path()+"/cover.png"))return 3;
    QImage square(512,512,QImage::Format_RGB32);square.fill(QColor("#EDF7EB"));square.save(library.path()+"/square.png");
    QImage landscape(752,528,QImage::Format_RGB32);landscape.fill(QColor("#FBF0DE"));landscape.save(library.path()+"/landscape.png");
    cover.scaled(132,188,Qt::KeepAspectRatio,Qt::SmoothTransformation).save(library.path()+"/small.png");
    QFile document(library.path()+"/sample.docx");if(!document.open(QIODevice::WriteOnly))return 3;document.write("synthetic fixture; do not open");document.close();
    QJsonArray entries;
    for(int n=0;n<20;++n)entries.append(QJsonObject{{"id",QString("fixture-%1").arg(n)},
        {"title",QStringLiteral("测试合同资料%1（用于检查名称和封面大小）").arg(n)},
        {"collection","contracts"},{"group","fixture"},{"category","fixture"},
        {"path","sample.docx"},{"preview",QStringList{"cover.png","square.png","landscape.png","small.png","missing.png"}.at(n%5)},{"format","DOCX"},{"status","ready"}});
    QFile index(library.path()+"/index.json");if(!index.open(QIODevice::WriteOnly))return 3;
    index.write(QJsonDocument(QJsonObject{{"schemaVersion",1},{"entries",entries}}).toJson());index.close();
    const QString visualLibrary=libraryArg>=0?arguments.value(libraryArg+1):QString();
    if(!visualLibrary.isEmpty() && (captureState.isEmpty() || !QFileInfo::exists(visualLibrary+"/index.json")))return 5;
    qputenv("SYY_LIBRARY_PATH",(visualLibrary.isEmpty()?library.path():visualLibrary).toLocal8Bit());
    AdaptiveWindow::Policy display(&app);
    MainWindow window;window.resize(1248,828);window.show();settle();
    QJsonObject capture;
    auto captureFrame=[&](const QString& state){
        if(state!=captureState)return;
        capture=QJsonObject{{"state",state},{"width",window.width()},{"height",window.height()},
            {"dpr",window.devicePixelRatioF()},{"captured",!preflight},{"output",captureOutput}};
        if(!preflight){QDir().mkpath(QFileInfo(captureOutput).absolutePath());
            const auto pixmap=window.grab();if(!pixmap.save(captureOutput,"PNG"))std::exit(6);
            capture["pixelWidth"]=pixmap.width();capture["pixelHeight"]=pixmap.height();}
    };
    auto* modules=window.findChild<QListWidget*>("moduleList");
    auto select=[&](const QString& id){for(int n=0;n<modules->count();++n)if(modules->item(n)->data(Qt::UserRole).toString()==id)modules->setCurrentRow(n);settle();};
    auto smart=[&](){
        auto* grid=window.findChild<QWidget*>("smartTaxCategoryGrid");
        QJsonArray cards;
        for(auto* button:grid->findChildren<QPushButton*>(QString(),Qt::FindDirectChildrenOnly))
            if(button->isVisibleTo(&window))cards.append(QJsonObject{{"name",button->objectName()},{"width",button->width()},{"height",button->height()}});
        return QJsonObject{{"windowWidth",window.width()},{"windowHeight",window.height()},{"gridWidth",grid->width()},{"cards",cards},
            {"paintWidth",cards.first().toObject()["width"].toInt()-2},{"paintHeight",cards.first().toObject()["height"].toInt()-2}};
    };
    select("smart-tax");const auto normal=smart();captureFrame("smart-normal");
    window.showMaximized();settle();const auto maximized=smart();captureFrame("smart-maximized");
    window.showNormal();window.resize(1248,828);settle();const auto restored=smart();
    const bool sameCards=normal["cards"]==maximized["cards"] && normal["cards"]==restored["cards"];
    select("contract-library");
    auto* grid=window.findChild<QListWidget*>("libraryContractGrid");
    if(!grid || grid->count()!=10)return 4;
    window.findChild<QPushButton*>("libraryNextPage")->click();grid->setCurrentRow(2);settle();
    auto contracts=[&](){
        const auto image=grid->item(0)->icon().pixmap(grid->iconSize());
        QJsonArray clipped,rectangles;bool aspect=true,titles=true;
        for(int n=0;n<grid->count();++n){const auto rect=grid->visualItemRect(grid->item(n));
            if(!grid->viewport()->rect().contains(rect))clipped.append(n);
            const auto original=grid->item(n)->data(Qt::UserRole+1).value<QPixmap>();
            const auto resized=grid->item(n)->icon().pixmap(grid->iconSize());
            aspect=aspect && !original.isNull() && !resized.isNull() &&
                qAbs(resized.width()*original.height()-resized.height()*original.width())<=qMax(original.width(),original.height());
            titles=titles && grid->item(n)->toolTip().contains(grid->item(n)->text());
            rectangles.append(QJsonObject{{"x",rect.x()},{"y",rect.y()},{"width",rect.width()},{"height",rect.height()},
                {"sourceWidth",original.width()},{"sourceHeight",original.height()},{"imageWidth",resized.width()},{"imageHeight",resized.height()}});}
        return QJsonObject{{"viewportWidth",grid->viewport()->width()},{"viewportHeight",grid->viewport()->height()},
            {"imageWidth",image.width()},{"imageHeight",image.height()},{"iconBoxWidth",grid->iconSize().width()},{"iconBoxHeight",grid->iconSize().height()},
            {"selected",grid->currentItem()->data(Qt::UserRole).toString()},
            {"page",window.findChild<QLabel*>("libraryPageInfo")->text()},{"clipped",clipped},{"rectangles",rectangles},
            {"gridWidth",grid->gridSize().width()},{"gridHeight",grid->gridSize().height()},
            {"verticalMaximum",grid->verticalScrollBar()->maximum()},{"aspectPreserved",aspect},{"fullTitleAvailable",titles},{"itemCount",grid->count()}};
    };
    const auto contractNormal=contracts();captureFrame("contract-normal");
    window.showMaximized();settle();const auto contractMax=contracts();captureFrame("contract-maximized");
    window.showNormal();window.resize(1248,828);settle();const auto contractRestored=contracts();
    const bool coverGrows=contractMax["imageHeight"].toInt()>contractNormal["imageHeight"].toInt() && contractMax["imageWidth"].toInt()>contractNormal["imageWidth"].toInt();
    const bool selectionStable=contractNormal["selected"]==contractMax["selected"] && contractNormal["selected"]==contractRestored["selected"] && contractNormal["page"]==contractMax["page"] && contractNormal["page"]==contractRestored["page"];
    window.resize(800,540);settle();
    const auto contractSmall=contracts();bool everyItemReachable=true;
    for(int n=0;n<grid->count();++n){grid->scrollToItem(grid->item(n),QAbstractItemView::PositionAtCenter);settle();
        const auto visible=grid->visualItemRect(grid->item(n)).intersected(grid->viewport()->rect());
        everyItemReachable=everyItemReachable && visible.width()>=qMin(80,grid->viewport()->width()) && visible.height()>=qMin(80,grid->viewport()->height());}
    select("smart-tax");const auto smartSmall=smart();
    const bool fourColumnReference=normal["cards"].toArray().size()==24 && normal["paintWidth"].toInt()==198 && normal["paintHeight"].toInt()==74 && normal["cards"]==smartSmall["cards"];
    const bool pictureFit=contractNormal["clipped"].toArray().isEmpty() && contractMax["clipped"].toArray().isEmpty() && contractRestored["clipped"].toArray().isEmpty();
    const bool aspect=contractNormal["aspectPreserved"].toBool() && contractMax["aspectPreserved"].toBool() && contractSmall["aspectPreserved"].toBool();
    const bool passed=sameCards && coverGrows && selectionStable && everyItemReachable && fourColumnReference && pictureFit && aspect && (captureState.isEmpty() || !capture.isEmpty());
    const QJsonObject result{{"passed",passed},{"smartCardSizeStable",sameCards},{"contractCoverGrows",coverGrows},{"contractSelectionPageStable",selectionStable},
        {"smartNormal",normal},{"smartMaximized",maximized},{"smartRestored",restored},
        {"contractNormal",contractNormal},{"contractMaximized",contractMax},{"contractRestored",contractRestored},
        {"contractSmall",contractSmall},{"smartSmall",smartSmall},{"everyContractItemReachable",everyItemReachable},
        {"nativeReferencePaintSize",fourColumnReference},{"normalMaxRestoreItemsFit",pictureFit},{"coverAspectPreserved",aspect},
        {"capture",capture},
        {"scope",QString("Actual MainWindow/SmartTaxWorkspace/LibraryWorkspace, native maximize/restore; %1; %2; no login/open/save")
            .arg(visualLibrary.isEmpty()?"synthetic covers and entries":"fixed runtime library")
            .arg(captureState.isEmpty()?"no UI captures":preflight?"capture preflight without image":"one explicit UI capture")}};
    const auto bytes=QJsonDocument(result).toJson();std::fwrite(bytes.constData(),1,size_t(bytes.size()),stdout);
    return passed?0:7;
}
