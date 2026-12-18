#include "mainwindow.h"
#include "desktopdisplaypolicy.h"
#include "windowreadability.h"
#include "adaptivewindow.h"
#include "displaydiagnostics.h"
#include "updateclient.h"
#include "caishui-version.h"
#include <QClipboard>
#include <QEventLoop>
#include <QFile>
#include <QComboBox>
#include <QDialog>
#include <QInputMethodEvent>
#include <QKeyEvent>
#include <QLineEdit>
#include <QFontInfo>
#include <QJsonDocument>
#include <QListWidget>
#include <QPushButton>
#include <QRawFont>
#include <QScrollArea>
#include <QSettings>
#include <QTabWidget>
#include <QTableWidget>
#include <QTemporaryDir>
#include <QTimer>
#include <QVBoxLayout>
#include <cstdio>
#include <cstdlib>
static void settle(){QEventLoop loop;QTimer::singleShot(70,&loop,&QEventLoop::quit);loop.exec();}
static QJsonObject fontEvidence(QWidget* w) {
    const auto font=QRawFont::fromFont(w->font());const auto glyphs=font.glyphIndexesForString(QString::fromUtf8("财"));
    return QJsonObject{{"pixelSize",QFontInfo(w->font()).pixelSize()},{"explicit",w->testAttribute(Qt::WA_SetFont)},
        {"glyphOutlineHeight",glyphs.isEmpty()?0:font.pathForGlyph(glyphs.first()).boundingRect().height()},
        {"visible",w->isVisible()},{"height",w->height()}};
}
int main(int argc,char** argv)
{
    const int dpi=argc>1?std::atoi(argv[1]):0;
    const bool offscreen=argc>2 && QByteArray(argv[2])=="--offscreen";
    auto observation=NativeDisplayProbe::Read();
    if(dpi)for(auto& m:observation.monitors)m.effectiveDpi=dpi;
    DesktopDisplayPolicy::Initialize(observation);
    if(offscreen){qputenv("QT_SCALE_FACTOR","1");qputenv("QT_AUTO_SCREEN_SCALE_FACTOR","0");qunsetenv("QT_SCREEN_SCALE_FACTORS");}
    QApplication app(argc,argv);DesktopDisplayPolicy::AfterApplication();app.setApplicationVersion(QString::fromLatin1(CAISHUI_VERSION));
    QTemporaryDir state;QCoreApplication::setOrganizationName("DisplayProbe");QCoreApplication::setApplicationName("DisplayProbe");
    QSettings::setDefaultFormat(QSettings::IniFormat);QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,state.path());
    app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss");if(!style.open(QIODevice::ReadOnly))return 2;app.setStyleSheet(QString::fromUtf8(style.readAll()));
    const QFont applicationFont=app.font();const QString applicationStyle=app.styleSheet();
    const qreal s=app.primaryScreen()->devicePixelRatio();bool tiny=false;
    QRect area(0,0,qFloor(3840/s),qFloor(2080/s));
    AdaptiveWindow::Policy policy(&app,[&](QWidget* w){return tiny?area:AdaptiveWindow::AvailableClient(w);});
    WorkAuthorization authorization(false);MainWindow window(nullptr,&authorization);UpdateClient updates(&window);
    window.show();settle();settle();
    auto* modules=window.findChild<QListWidget*>("moduleList");
    auto select=[&](const QString& id){for(int row=0;row<modules->count();++row)if(modules->item(row)->data(Qt::UserRole).toString()==id)modules->setCurrentRow(row);settle();};
    const QStringList controls={"payslipImport","payslipDisplayColumns","payslipTable","invoiceBatchFilesTable","invoiceBatchRemove"};
    QJsonObject normalBusinessFonts;for(const auto& name:controls)if(auto* w=window.findChild<QWidget*>(name))normalBusinessFonts[name]=fontEvidence(w);
    select("smart-tax");auto* grid=window.findChild<QWidget*>("smartTaxCategoryGrid");
    auto cards=grid->findChildren<QPushButton*>(QString(),Qt::FindDirectChildrenOnly);
    auto measure=[&]{QJsonArray result;for(auto* card:cards)result.append(QJsonObject{{"width",card->width()},{"height",card->height()},{"x",card->x()},{"y",card->y()}});return result;};
    const auto initialWindow=QJsonArray{window.width(),window.height()};const auto normal=measure();
    auto* search=window.findChild<QWidget*>("workspaceSearch");const int normalFont=QFontInfo(search->font()).pixelSize();
    auto maximize=[&]{window.showMaximized();settle();settle();};
    maximize();const qreal r=window.property("windowReadabilityFactor").toDouble();const auto maximum=measure();
    const int maxFont=QFontInfo(search->font()).pixelSize();const int maxSidebar=window.findChild<QWidget*>("sidebar")->width();
    QJsonArray nativeClient;
#ifdef Q_OS_WIN
    // The production cards are non-native widgets. Calling card.winId()
    // changes that topology and introduces fractional native-child rounding.
    // Query only the main HWND that the product already owns.
    if(!offscreen){RECT rect={};GetClientRect(reinterpret_cast<HWND>(window.winId()),&rect);nativeClient=QJsonArray{int(rect.right),int(rect.bottom)};}
#endif
    bool passed=cards.size()==24 && r>=1 && r<=1.5 && maxSidebar==qRound(190*r);
    if(!offscreen && (dpi==0 || dpi==48 || dpi==72))passed=passed && r>1;
    for(int i=0;i<cards.size();++i){const auto n=normal[i].toObject(),m=maximum[i].toObject();passed=passed && n["width"].toInt()==200 && n["height"].toInt()==76 && m["width"].toInt()==qRound(200*r) && m["height"].toInt()==qRound(76*r);}
    passed=passed && (r==1?maxFont==normalFont:maxFont>normalFont);
    passed=passed && app.font()==applicationFont && app.styleSheet()==applicationStyle;
    // New parented and independent dialogs retain their normal ownership.
    // This is Qt event injection, not a real Chinese IME candidate-window test.
    bool dialogsFit=true,dialogInput=false,dialogCombo=false,dialogClosed=false;
    for(bool parented:{false,true}) {
        QDialog dialog(parented?&window:nullptr);auto* layout=new QVBoxLayout(&dialog);
        auto* input=new QLineEdit(&dialog);layout->addWidget(input);auto* combo=new QComboBox(&dialog);combo->addItems({"one","two"});layout->addWidget(combo);
        auto* close=new QPushButton("close",&dialog);layout->addWidget(close);QObject::connect(close,&QPushButton::clicked,&dialog,&QDialog::accept);
        dialog.resize(900,700);dialog.show();settle();
        const QRect available=AdaptiveWindow::AvailableClient(&dialog);
        dialogsFit=dialogsFit && dialog.width()<=available.width() && dialog.height()<=available.height();
        QInputMethodEvent event;event.setCommitString(QString::fromUtf8("中文提交"));QApplication::sendEvent(input,&event);dialogInput=input->text()==QString::fromUtf8("中文提交");
        QKeyEvent key(QEvent::KeyPress,Qt::Key_Down,Qt::NoModifier);QApplication::sendEvent(combo,&key);dialogCombo=combo->currentIndex()==1;
        close->click();dialogClosed=!dialog.isVisible();
    }
    passed=passed && dialogsFit && dialogInput && dialogCombo && dialogClosed;
    // Actual page widgets, no file import, account login, send or export.
    QJsonObject pageFonts;select("purchase-sales-invoices");
    auto* payslip=window.findChild<QWidget*>("payslipPanel");
    if(payslip)for(auto* tabs:window.findChildren<QTabWidget*>())if(tabs->indexOf(payslip)>=0){tabs->setCurrentWidget(payslip);settle();}
    bool businessFonts=true;
    for(const auto& name:controls)if(auto* control=window.findChild<QWidget*>(name)) {
        const auto evidence=fontEvidence(control);pageFonts[name]=evidence;
        const auto original=normalBusinessFonts[name].toObject();
        businessFonts=businessFonts && (r==1?evidence["pixelSize"]==original["pixelSize"]:
            evidence["pixelSize"].toInt()>original["pixelSize"].toInt() && evidence["glyphOutlineHeight"].toDouble()>original["glyphOutlineHeight"].toDouble());
    }
    if(auto* table=window.findChild<QTableWidget*>("payslipTable")){
        table->setColumnCount(1);table->setRowCount(1);table->setItem(0,0,new QTableWidgetItem("anonymous row"));
        auto* cell=new QLineEdit(table);table->setCellWidget(0,0,cell);cell->show();settle();
        businessFonts=businessFonts && QFontInfo(cell->font()).pixelSize()>=QFontInfo(table->font()).pixelSize();
    }
    passed=passed && businessFonts;
    bool drift=false;QJsonArray cycleFailures;select("smart-tax");
    for(int cycle=0;cycle<8;++cycle){
        window.showNormal();settle();settle();
        if(measure()!=normal || window.property("windowReadabilityFactor").toDouble()!=1){drift=true;cycleFailures.append(QJsonObject{{"cycle",cycle},{"state","normal"},{"cards",measure()},{"R",window.property("windowReadabilityFactor").toDouble()}});}
        maximize();if(measure()!=maximum || window.property("windowReadabilityFactor").toDouble()!=r){drift=true;cycleFailures.append(QJsonObject{{"cycle",cycle},{"state","max"},{"cards",measure()},{"R",window.property("windowReadabilityFactor").toDouble()}});}
    }
    window.showNormal();settle();settle();const int restoredSearchFont=QFontInfo(search->font()).pixelSize();passed=passed && !drift && measure()==normal && restoredSearchFont==normalFont;
    QJsonObject restoredBusinessFonts;
    for(const auto& name:controls)if(auto* control=window.findChild<QWidget*>(name)) {
        const auto evidence=fontEvidence(control);restoredBusinessFonts[name]=evidence;
        passed=passed && evidence["pixelSize"]==normalBusinessFonts[name].toObject()["pixelSize"] && evidence["explicit"]==normalBusinessFonts[name].toObject()["explicit"];
    }
    passed=passed && app.font()==applicationFont && app.styleSheet()==applicationStyle;
    // An unrelated, legitimate window stylesheet update survives the cycle.
    const QString legitimateStyle="QWidget#anonymousStyleFixture { padding: 13px; }";
    window.setStyleSheet(legitimateStyle);settle();maximize();window.showNormal();settle();settle();
    const bool styleUpdatePreserved=window.styleSheet()==legitimateStyle;passed=passed && styleUpdatePreserved;
    tiny=true;area=QRect(0,0,qFloor(800/s),qFloor(540/s));AdaptiveWindow::FitInto(&window,area.size(),area);settle();
    bool reachable=true;
    for(auto* card:cards){
        for(QWidget* parent=card->parentWidget();parent;parent=parent->parentWidget())if(auto* scroll=qobject_cast<QScrollArea*>(parent))scroll->ensureWidgetVisible(card,4,4);
        settle();
        for(QWidget* parent=card->parentWidget();parent;parent=parent->parentWidget())if(auto* scroll=qobject_cast<QScrollArea*>(parent)){
            const QRect rect(card->mapTo(scroll->viewport(),QPoint()),card->size());const QRect visible=rect.intersected(scroll->viewport()->rect());
            reachable=reachable && visible.width()>=qMin(80,scroll->viewport()->width()-8) && visible.height()>=qMin(40,scroll->viewport()->height()-8);
        }
    }
    QJsonArray clipped;
    for(const char* name:{"copyVersionInformation","checkForUpdates"}){
        auto* action=window.findChild<QWidget*>(name);if(!action || !window.rect().contains(QRect(action->mapTo(&window,QPoint()),action->size())))clipped.append(name);
    }
    const bool manualAbsent=!window.findChild<QWidget*>("displayScaleSettings") && !window.findChild<QObject*>("resetDisplayScale");
    passed=passed && reachable && clipped.isEmpty() && manualAbsent && window.width()<=area.width() && window.height()<=area.height();
    bool copy=false;
    if(offscreen){
        app.clipboard()->setText("private probe");
        window.findChild<QPushButton*>("copyVersionInformation")->click();
        copy=!app.applicationVersion().isEmpty() && app.clipboard()->text()==app.applicationVersion();
        passed=passed && copy;
    }
    const QJsonObject result{{"passed",passed},{"S",s},{"Rmax",r},{"simulatedNativeDpi",dpi},{"initialWindow",initialWindow},
        {"normalCards",normal},{"maxCards",maximum},{"normalSearchFont",normalFont},{"maxSearchFont",maxFont},{"maxSidebarWidth",maxSidebar},
        {"restoredSearchFont",restoredSearchFont},
        {"restoreCycles",8},{"drift",drift},{"all24SmallReachable",reachable},{"clippedStatusActions",clipped},{"manualControlsAbsent",manualAbsent},
        {"nativeMaxMainClientPixels",nativeClient},{"cycleFailures",cycleFailures},{"applicationAppearanceUnchanged",app.font()==applicationFont && app.styleSheet()==applicationStyle},
        {"legitimateStyleUpdatePreserved",styleUpdatePreserved},
        {"parentedAndIndependentDialogFit",dialogsFit},{"dialogSyntheticIme",dialogInput},{"dialogKeyboardCombo",dialogCombo},{"dialogClose",dialogClosed},
        {"businessFontsPassed",businessFonts},{"normalBusinessFonts",normalBusinessFonts},{"maxBusinessFonts",pageFonts},{"restoredBusinessFonts",restoredBusinessFonts},
        {"offscreenCopyAction",copy},{"diagnostic",DisplayDiagnostics::Snapshot(&window)},{"captures",0},
        {"scope",offscreen?"Actual product widgets on the offscreen platform and private clipboard; NOT4K":"Actual product widgets on host; dpi>0 is injected observation. dpi48/72 exercise large LOGICAL client budgets, NOT actual4K. No Windows DPI setting change."}};
    const auto bytes=QJsonDocument(result).toJson();fwrite(bytes.constData(),1,bytes.size(),stdout);return passed?0:7;
}
