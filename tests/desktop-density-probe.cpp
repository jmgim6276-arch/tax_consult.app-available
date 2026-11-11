#include "mainwindow.h"
#include "adaptivewindow.h"
#include "desktopdisplaypolicy.h"
#include <QApplication>
#include <QFile>
#include <QFont>
#include <QFontInfo>
#include <QGridLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QListWidget>
#include <QPushButton>
#include <QScreen>
#include <QTimer>
#include <QEventLoop>
#include <cstdio>
#ifdef Q_OS_WIN
#include <windows.h>
#endif

int main(int argc, char** argv)
{
    DesktopDisplayPolicy::Initialize();
    QApplication app(argc, argv);
    if (argc != 5) return 2;
    app.setStyle("Fusion");
    app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
    QFile stylesheet(":/styles/styles.qss");
    if (!stylesheet.open(QIODevice::ReadOnly)) return 3;
    app.setStyleSheet(QString::fromUtf8(stylesheet.readAll()));
    const QSize available(QString::fromLocal8Bit(argv[1]).toInt(), QString::fromLocal8Bit(argv[2]).toInt());
    const int expectedColumns=QString::fromLocal8Bit(argv[3]).toInt();
    const int maximumPhysicalCardHeight=QString::fromLocal8Bit(argv[4]).toInt();
    AdaptiveWindow::Policy policy(&app,[&available](QWidget*){return QRect(QPoint(),available);});
    MainWindow window;
    auto* modules=window.findChild<QListWidget*>("moduleList");
    for(int row=0;row<modules->count();++row)
        if(modules->item(row)->data(Qt::UserRole).toString()=="smart-tax")modules->setCurrentRow(row);
    window.resize(available);window.show();
    QEventLoop loop;QTimer::singleShot(250,&loop,&QEventLoop::quit);loop.exec();
    auto* grid=window.findChild<QWidget*>("smartTaxCategoryGrid");
    auto* layout=qobject_cast<QGridLayout*>(grid->layout());
    int columns=0;
    QJsonArray cards;
    for(int index=0;index<layout->count();++index){
        auto* button=qobject_cast<QPushButton*>(layout->itemAt(index)->widget());
        if(!button || !button->isVisibleTo(&window))continue;
        int row,column,rowSpan,columnSpan;
        layout->getItemPosition(index,&row,&column,&rowSpan,&columnSpan);
        columns=qMax(columns,column+columnSpan);
        cards.append(QJsonObject{{"name",button->objectName()},{"row",row},{"column",column},
            {"width",button->width()},{"height",button->height()},
            {"physicalWidth",qRound(button->width()*button->devicePixelRatioF())},
            {"physicalHeight",qRound(button->height()*button->devicePixelRatioF())}});
    }
    const int physicalHeight=cards.isEmpty()?0:cards.first().toObject()["physicalHeight"].toInt();
    const bool passed=columns==expectedColumns && physicalHeight>0 && physicalHeight<=maximumPhysicalCardHeight;
    int nativeDpiAwareness=-1;
#ifdef Q_OS_WIN
    if(HMODULE library=LoadLibraryW(L"shcore.dll")) {
        typedef HRESULT (WINAPI *QueryAwareness)(HANDLE,int*);
        const auto query=reinterpret_cast<QueryAwareness>(GetProcAddress(library,"GetProcessDpiAwareness"));
        if(query)query(GetCurrentProcess(),&nativeDpiAwareness);
        FreeLibrary(library);
    }
#endif
    const QJsonObject result{{"passed",passed},{"columns",columns},{"expectedColumns",expectedColumns},
        {"maximumPhysicalCardHeight",maximumPhysicalCardHeight},{"dpr",window.devicePixelRatioF()},
        {"logicalDpi",app.primaryScreen()->logicalDotsPerInch()},
        {"applicationFontPixels",QFontInfo(app.font()).pixelSize()},
        {"nativeDpiAwareness",nativeDpiAwareness},
        {"screenWidth",app.primaryScreen()->geometry().width()},
        {"screenHeight",app.primaryScreen()->geometry().height()},
        {"availableWidth",available.width()},{"availableHeight",available.height()},
        {"windowWidth",window.width()},{"windowHeight",window.height()},
        {"gridWidth",grid->width()},{"cards",cards},
        {"scope","real MainWindow/SmartTaxWorkspace geometry; no screenshot, authentication or cross-machine claim"}};
    const auto bytes=QJsonDocument(result).toJson();
    std::fwrite(bytes.constData(),1,size_t(bytes.size()),stdout);
    return passed?0:7;
}
