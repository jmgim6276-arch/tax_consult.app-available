#include "adaptivewindow.h"
#include "capitalassessmentpanel.h"
#include "desktopdisplaypolicy.h"
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "updateclient.h"

#include <QDir>
#include <QFile>
#include <QElapsedTimer>
#include <QFontInfo>
#include <QtMath>
#include <QJsonArray>
#include <QJsonDocument>
#include <QListWidget>
#include <QPainter>
#include <QScrollArea>
#include <QSettings>
#include <QSignalSpy>
#include <QStyleOptionButton>
#include <QTimer>
#include <QtTest>
#include <functional>
#include <windows.h>

namespace {
class TestWindow : public MainWindow
{
public:
    TestWindow(WorkAuthorization* auth,bool large) : MainWindow(nullptr,auth),virtualWorkArea(large) {}
protected:
    bool nativeEvent(const QByteArray& type,void* raw,long* result) override
    {
        const auto event=static_cast<MSG*>(raw);
        if(virtualWorkArea && event->message==WM_GETMINMAXINFO) {
            DefWindowProcW(event->hwnd,event->message,event->wParam,event->lParam);
            auto info=reinterpret_cast<MINMAXINFO*>(event->lParam);
            // Permit a real 4K client on the test desktop. A physical monitor's
            // default maximum track size can otherwise clip the backing HWND.
            info->ptMaxTrackSize=POINT{4096,2304};
            info->ptMaxSize=info->ptMaxTrackSize;
            *result=0;
            return true;
        }
        return MainWindow::nativeEvent(type,raw,result);
    }
private:
    bool virtualWorkArea;
};

bool fullyVisible(QPushButton* button, QWidget& window, int inset=3)
{
    const QRect box=button->rect().adjusted(inset,inset,-inset,-inset);
    if(box.isEmpty())return false;
    for(int x:{box.left(),box.center().x(),box.right()})
        for(int y:{box.top(),box.center().y(),box.bottom()})
            if(window.childAt(button->mapTo(&window,QPoint(x,y)))!=button)return false;
    return true;
}

void reveal(QPushButton* button)
{
    for(QWidget* w=button->parentWidget();w;w=w->parentWidget()) {
        auto scroll=qobject_cast<QScrollArea*>(w);
        if(!scroll)continue;
        const QPoint center=button->mapTo(scroll->viewport(),button->rect().center());
        if(scroll->horizontalScrollBar()->isVisible())
            scroll->horizontalScrollBar()->setValue(scroll->horizontalScrollBar()->value()+center.x()-scroll->viewport()->width()/2);
        if(scroll->verticalScrollBar()->isVisible())
            scroll->verticalScrollBar()->setValue(scroll->verticalScrollBar()->value()+center.y()-scroll->viewport()->height()/2);
    }
    QApplication::processEvents();
}

// Count actual glyph pixels by painting the same styled control with and
// without its label. An enlarged control is the unclipped reference.
int glyphPixels(QPushButton* button,QSize size)
{
    QImage blank(size,QImage::Format_ARGB32_Premultiplied);
    blank.fill(Qt::transparent);
    QImage labeled=blank.copy();
    QStyleOptionButton opt;
    opt.initFrom(button);opt.rect=QRect(QPoint(),size);opt.state|=QStyle::State_Raised;
    for(QImage* image:{&blank,&labeled}) {
        QPainter painter(image);painter.setFont(button->font());
        if(image==&labeled)opt.text=button->text();
        button->style()->drawControl(QStyle::CE_PushButton,&opt,&painter,button);
    }
    int count=0;
    for(int y=0;y<size.height();++y)
        for(int x=0;x<size.width();++x)
            if(blank.pixel(x,y)!=labeled.pixel(x,y))++count;
    return count;
}

// These two production buttons paint their own labels. Read the title or slot
// number from the rendered widget; QPushButton's default label is not displayed.
QPair<int,int> equityLabelInk(QPushButton* button,bool target) {
    const auto image=button->grab().toImage().convertToFormat(QImage::Format_RGB32);
    const qreal scale=image.devicePixelRatio();
    const QRect area=target?QRect(3,3,button->width()-6,27):QRect(5,4,button->width()-10,24);
    const QRect pixels(QPoint(qCeil(area.x()*scale),qCeil(area.y()*scale)),
                       QSize(qFloor(area.width()*scale),qFloor(area.height()*scale)));
    const auto region=pixels.intersected(image.rect());int count=0,top=image.height(),bottom=-1;
    for(int y=region.top();y<=region.bottom();++y)
        for(int x=region.left();x<=region.right();++x) {
            const QRgb color=image.pixel(x,y);
            const bool title=qRed(color)>180 && qGreen(color)>190 && qBlue(color)>210;
            const bool index=qRed(color)<160 && qGreen(color)<185 && qBlue(color)>qRed(color)+30;
            if(target?title:index){++count;top=qMin(top,y);bottom=qMax(bottom,y);}
        }
    return qMakePair(qRound(count/(scale*scale)),qRound(qMax(0,bottom-top+1)/scale));
}

// Use a 96-logical-DPI device as the independent point-to-pixel reference.
// Responsive CSS has already chosen the intended size for this actual window.
void recordActionFonts(const QString& page,const QString& state,SmartTaxWorkspace* space,
                       QJsonArray& samples)
{
    QImage reference(1,1,QImage::Format_RGB32);
    reference.setDotsPerMeterX(qRound(96.0/0.0254));
    reference.setDotsPerMeterY(qRound(96.0/0.0254));
    for(auto button:space->findChildren<QPushButton*>()) {
        if(!button->isVisible() || button->text().trimmed().isEmpty())continue;
        const QFont font=button->font();
        const QFontInfo intended(QFont(font,&reference));
        const int size=QFontInfo(font).pixelSize();
        const QRect label=button->fontMetrics().boundingRect(QRect(0,0,2000,800),
                                                              Qt::AlignCenter,button->text());
        const bool target=button->objectName()=="smartTaxEquityTargetChoice";
        const bool custom=target || button->objectName()=="smartTaxEquitySlot";
        const auto ink=custom?equityLabelInk(button,target):
                              qMakePair(glyphPixels(button,label.size()+QSize(64,44)),0);
        samples.append(QJsonObject{{"custom",custom},{"inkHeight",ink.second},{"scenario",page},{"state",state},{"action",button->objectName()},
            {"text",button->text()},{"enabled",button->isEnabled()},{"font",size},
            {"intended96",intended.pixelSize()},{"weight",font.weight()},
            {"glyphs",ink.first}});
    }
}

QStringList actions(const QString& id)
{
    if(id=="internet-labor")return {"internetLaborClearIncome","internetLaborCalculateMonthly","internetLaborClearMonthly",
        "internetLaborExport","internetLaborCalculateAnnual","internetLaborClearAnnual"};
    if(id.startsWith("vat-"))return {"primaryButton","smartTaxClearResult","smartTaxDualCalculate","smartTaxDualClear"};
    if(id=="capital-assessment")return {"capitalAssessmentCalculate","capitalAssessmentClear"};
    return {"primaryButton","smartTaxClearResult"};
}
}

// Observe the viewport's first actual paint, including the first navigation into
// a VAT scenario. Rows can lie below the vertical fold. Visible portions must
// be unobstructed and each entire button must fit the unpanned horizontal view.
class VatPaintObserver : public QObject {
public:
    VatPaintObserver(QWidget& window, SmartTaxWorkspace& space, QScrollArea& form, const QString& page)
        : window(window), space(space), form(form), page(page) {}
    QJsonObject first, next;
    QJsonArray paintFrames;

    QJsonObject dimensions() const {
        auto viewport=form.viewport();
        QJsonArray widths, controls;
        bool valid=true;
        for(const auto& name:actions(page)) {
            auto button=space.findChild<QPushButton*>(name);
            if(!button || !button->isVisibleTo(&window)) {valid=false; continue;}
            const QRect rect(button->mapTo(viewport,QPoint()),button->size());
            QRect exposed=viewport->rect();
            // The form can itself be below the fold of the application's outer
            // scroll area. Exclude only outer scroll folds, never sibling overlays.
            for(auto parent=viewport->parentWidget();parent;parent=parent->parentWidget()) {
                if(auto outer=qobject_cast<QAbstractScrollArea*>(parent)) {
                    if(outer->viewport()!=viewport)
                        exposed &= QRect(viewport->mapFromGlobal(outer->viewport()->mapToGlobal(QPoint())),outer->viewport()->size());
                }
                if(parent==&window)break;
            }
            const QRect visible=rect.intersected(exposed);
            bool hit=true;
            QJsonObject firstMiss;
            if(!visible.isEmpty()) {
                for(int x:{visible.left(),visible.center().x(),visible.right()})
                    for(int y:{visible.top(),visible.center().y(),visible.bottom()})
                    {
                        const auto point=viewport->mapTo(&window,QPoint(x,y));
                        auto target=window.childAt(point);
                        if(target!=button) {
                            hit=false;
                            if(firstMiss.isEmpty()) {
                                QStringList clip;
                                for(auto a=button->parentWidget();a;a=a->parentWidget()) {
                                    if(!a->rect().contains(a->mapFrom(&window,point)))
                                        clip.append(QString(a->metaObject()->className())+"/"+a->objectName());
                                    if(a==&window)break;
                                }
                                firstMiss={{"hit",target?QString(target->metaObject()->className())+"/"+target->objectName():"no window"},
                                           {"windowX",point.x()},{"windowY",point.y()},{"clippedAncestors",clip.join(";")}};
                            }
                        }
                    }
            }
            const auto ink=glyphPixels(button,button->size());
            const auto whole=glyphPixels(button,button->size()+QSize(300,100));
            const int origin=form.horizontalScrollBar()->value();
            const bool fits=rect.left()+origin>=0 && rect.right()+origin<viewport->width();
            const int fontPixels=QFontInfo(button->font()).pixelSize();
            valid &= fits && hit && ink>0 && ink==whole && fontPixels>=13 && button->fontMetrics().height()>=13;
            widths.append(rect.width());
            controls.append(QJsonObject{{"id",name},{"left",rect.left()},{"right",rect.right()},{"top",rect.top()},
                {"bottom",rect.bottom()},{"verticalFold",rect.bottom()<0 || rect.top()>=viewport->height()},
                {"firstMiss",firstMiss},{"testedVisibleArea",!visible.isEmpty()},{"visibleAreaHit",hit},{"glyphPixels",ink},
                {"referenceGlyphPixels",whole},{"fontHeight",button->fontMetrics().height()},{"resolvedFontPixels",fontPixels},{"originX",origin}});
        }
        return {{"viewportWidth",viewport->width()},{"viewportHeight",viewport->height()},
            {"buttonWidths",widths},{"controls",controls},{"passed",valid && controls.size()==4}};
    }
protected:
    bool eventFilter(QObject*,QEvent* event) override {
        if(event->type()==QEvent::Paint) {
            const auto frame=dimensions();
            paintFrames.append(frame);
            if(first.isEmpty()) {
                first=frame;
                QTimer::singleShot(0,this,[this] { next=dimensions(); });
            }
        }
        return false;
    }
private:
    QWidget& window;
    SmartTaxWorkspace& space;
    QScrollArea& form;
    QString page;
};

// Dispatch native events until the requested paint callback and its queued turn
// occur. Geometry, glyphs and hit results never participate in this wait.
static bool waitForEvent(const std::function<bool()>& received)
{
    QElapsedTimer timeout;
    timeout.start();
    while(!received() && timeout.elapsed()<3000)QTest::qWait(10);
    return received();
}

class ViewportPaintTurn : public QObject {
public:
    explicit ViewportPaintTurn(QWidget* viewport) : viewport(viewport) {
        viewport->installEventFilter(this);
    }
    ~ViewportPaintTurn() override {viewport->removeEventFilter(this);}
    bool complete() {
        viewport->update();
        return waitForEvent([this]{return dispatched;});
    }
protected:
    bool eventFilter(QObject*,QEvent* event) override {
        if(!painted && event->type()==QEvent::Paint) {
            painted=true;
            QTimer::singleShot(0,this,[this]{dispatched=true;});
        }
        return false;
    }
private:
    QWidget* viewport;
    bool painted=false,dispatched=false;
};

static QJsonObject revealedGeometry(QPushButton* button, MainWindow& window, QScrollArea& form)
{
    const auto topLeft=button->mapTo(form.viewport(),QPoint());
    const auto box=button->rect();
    QJsonArray misses;
    for(int x:{box.left(),box.center().x(),box.right()})
        for(int y:{box.top(),box.center().y(),box.bottom()}) {
            const QPoint where=button->mapTo(&window,QPoint(x,y));
            auto target=window.childAt(where);
            if(target!=button)
                misses.append(QJsonObject{{"x",where.x()},{"y",where.y()},
                    {"hit",target?QString(target->metaObject()->className())+"/"+target->objectName():"no window"}});
        }
    const int ink=glyphPixels(button,button->size());
    const int reference=glyphPixels(button,button->size()+QSize(300,100));
    return {{"id",button->objectName()},{"left",topLeft.x()},{"top",topLeft.y()},
        {"width",button->width()},{"height",button->height()},
        {"scrollX",form.horizontalScrollBar()->value()},{"scrollY",form.verticalScrollBar()->value()},
        {"misses",misses},{"glyphPixels",ink},{"referenceGlyphPixels",reference},
        {"passed",misses.isEmpty() && ink>0 && ink==reference}};
}

QJsonArray verifyVatResize(MainWindow& window, SmartTaxWorkspace& space, bool& passed)
{
    QJsonArray cases;
    auto form=space.findChild<QScrollArea*>("smartTaxFormScroll");
    const QSize before=window.size();
    for(const QString& page:{QString("vat-credit"),QString("vat-sales")}) {
        space.ShowHome();
        window.resize(565,360);
        QTest::qWait(100);
        const auto measure=[&](const QString& state,const std::function<void()>& change,int target=0,int font=0) {
            form->horizontalScrollBar()->setValue(0);
            form->verticalScrollBar()->setValue(0);
            VatPaintObserver observer(window,space,*form,page);
            form->viewport()->installEventFilter(&observer);
            change();
            form->viewport()->update();
            QElapsedTimer elapsed;
            elapsed.start();
            const bool received=waitForEvent([&]{return !observer.next.isEmpty();});
            const int firstAndNextMs=int(elapsed.elapsed());
            ViewportPaintTurn stable(form->viewport());
            const bool stableReceived=stable.complete();
            form->viewport()->removeEventFilter(&observer);
            const auto settled=observer.dimensions();
            bool ok=received && stableReceived && observer.first["passed"].toBool() && observer.next["passed"].toBool() && settled["passed"].toBool();
            for(const auto& frame:observer.paintFrames)ok &= frame.toObject()["passed"].toBool();
            if(target) ok &= settled["viewportWidth"].toInt()==target;
            if(font) for(const auto& control:settled["controls"].toArray())
                ok &= control.toObject()["fontHeight"].toInt()>=font;
            QJsonArray revealed;
            for(const auto& name:actions(page)) {
                auto button=space.findChild<QPushButton*>(name);
                if(!button){ok=false;continue;}
                ViewportPaintTurn afterScroll(form->viewport());
                reveal(button);
                const bool scrollPainted=afterScroll.complete();
                auto actual=revealedGeometry(button,window,*form);
                actual["scrollPainted"]=scrollPainted;
                revealed.append(actual);
                ok &= scrollPainted && actual["passed"].toBool();
            }
            cases.append(QJsonObject{{"scenario",page},{"state",state},{"first",observer.first},{"next",observer.next},
                {"settled",settled},{"paintFrames",observer.paintFrames},{"revealed",revealed},{"firstAndNextMs",firstAndNextMs},{"stablePainted",stableReceived},
                {"targetViewport",target},{"textSize",font},{"width",window.width()},
                {"height",window.height()},{"fullRectAndGlyph",ok}});
            passed &= ok;
        };
        measure("open",[&] { if(!space.OpenScenario(page))passed=false; });
        measure("wide",[&] { window.resize(1080,720); });
        measure("small",[&] { window.resize(565,360); });
        measure("back",[&] { window.resize(1080,720); });
        // A form-only constraint exercises exact thresholds even when Windows
        // caps the native top-level width on the physical 300% host.
        const auto minimum=form->minimumWidth(),maximum=form->maximumWidth();
        const int largestReachable=form->viewport()->width();
        QMap<QPushButton*,QString> original;
        for(const auto& name:actions(page)){
            auto button=space.findChild<QPushButton*>(name);
            if(button)original.insert(button,button->styleSheet());
        }
        for(int text:{0,26})for(int target:{260,282,302,320,360}) {
            if(target>largestReachable)continue;
            measure(QString("viewport-%1-font-%2").arg(target).arg(text),[&] {
                if(text && target==260)for(auto it=original.begin();it!=original.end();++it){
                    const auto css=it.value();
                    it.key()->setStyleSheet(css.contains('{')?css+"\nQPushButton{font-size:26px;}":css+";font-size:26px;");
                }
                form->setFixedWidth(target+form->width()-form->viewport()->width());
            },target,text);
        }
        for(auto it=original.begin();it!=original.end();++it)it.key()->setStyleSheet(it.value());
        form->setMinimumWidth(minimum);
        form->setMaximumWidth(maximum);
    }
    window.resize(before);
    return cases;
}

int main(int argc,char** argv)
{
    if(argc!=3 && argc!=4)return 2;
    const bool fourK=argc==4 && QByteArray(argv[3])=="--4k-workarea";
    // The process owns this non-input desktop until exit. It needs no UAC
    // and neither steals focus from the customer nor shares other apps' HWNDs.
    const std::wstring deskName=(QStringLiteral("SmartTaxActionQA_")+QString::number(GetCurrentProcessId())).toStdWString();
    HDESK desktop=CreateDesktopW(deskName.c_str(),nullptr,nullptr,0,GENERIC_ALL,nullptr);
    if(!desktop || !SetThreadDesktop(desktop))return 10;
    const int dpi=QByteArray(argv[1]).toInt();
    if(dpi!=96 && dpi!=144 && dpi!=288)return 2;
    auto monitor=NativeDisplayProbe::Read();
    const auto host=NativeDisplayProbe::ToJson(monitor);
    for(auto& screen:monitor.monitors)screen.effectiveDpi=dpi;
    DesktopDisplayPolicy::Initialize(monitor);
    QApplication app(argc,argv);
    DesktopDisplayPolicy::AfterApplication();
    if(!DesktopDisplayPolicy::Current().effectiveMapVerified ||
       qAbs(app.primaryScreen()->devicePixelRatio()-dpi/96.0)>0.02)return 3;
    QDir output(QString::fromLocal8Bit(argv[2]));
    app.setOrganizationName("SmartTaxTest");
    app.setApplicationName("ActionVisibility");
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,output.absoluteFilePath("settings"));
    const qreal scale=dpi/96.0;
    const QSize work(qRound(3840/scale),qRound(2080/scale));
    AdaptiveWindow::Policy policy(&app,[&](QWidget* w){
        return fourK?QRect(QPoint(),work):AdaptiveWindow::AvailableClient(w);
    });
    app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile sheet(":/styles/styles.qss");
    if(!sheet.open(QIODevice::ReadOnly))return 4;
    app.setStyleSheet(QString::fromUtf8(sheet.readAll()));

    if(!QFile::exists(QDir(app.applicationDirPath()).filePath("assets/original-help/catalog.json")))return 9;
    WorkAuthorization auth(false);
    TestWindow window(&auth,fourK);
    UpdateClient status(&window);

    window.show();
    auto menu=window.findChild<QListWidget*>("moduleList");
    for(int i=0;i<menu->count();++i)
        if(menu->item(i)->data(Qt::UserRole)=="smart-tax")menu->setCurrentRow(i);
    auto space=window.findChild<SmartTaxWorkspace*>();
    const QStringList scenarios={"capital-assessment","allocation","bonus","salary-bonus","business-income",
        "company-closure","corporate-income","equity-structure","internet-labor","vat-credit","vat-sales"};
    QJsonArray receipts,actionFonts,quickApply,closureImport;
    bool passed=true;
    QTest::qWait(100);
    QSize preferred;
    for(QString state:QStringList{"initial","maximized","restored","narrow","short"}) {
        if(state=="initial") {
            if(fourK)AdaptiveWindow::FitInto(&window,AdaptiveWindow::MainWindowPreferred(work),QRect(QPoint(),work));
            else AdaptiveWindow::FitMainWindow(&window);
        }
        if(state=="maximized") {
            preferred=window.size();
            if(!fourK)window.showMaximized();
            else {
                // Keep a real HWND for routing mouse messages. Native maximize
                // would clamp it to the physical display's smaller work area.
                window.resize(work);
                window.overrideWindowState(window.windowState()|Qt::WindowMaximized);
                QWindowStateChangeEvent change(Qt::WindowNoState);
                QApplication::sendEvent(&window,&change);
            }
        }
        if(state=="restored") {
            if(fourK)window.overrideWindowState(Qt::WindowNoState);
            window.showNormal();
            if(fourK)window.resize(preferred);
        }
        if(state=="narrow")window.resize(960,620);
        if(state=="short")window.resize(700,360);
        QTest::qWait(100);
        if((state=="maximized")!=window.isMaximized())return 5;
        if(fourK && state=="maximized" && window.size()!=work)return 11;
        for(const QString& id:scenarios) {
            space->ShowHome();
            if(!space->OpenScenario(id))return 6;
            QTest::qWait(90);
            const bool capital=id=="capital-assessment";
            if(capital) {
                space->findChild<QLineEdit*>("capitalAssessmentValue")->setText("100000");
                if(!window.grab().save(output.filePath("capital-"+state+".png")))return 12;
            }
            recordActionFonts(id,state,space,actionFonts);
            QStringList names=actions(id);
            if(id=="internet-labor")names.append("internetLaborQuickApply");
            if(id=="company-closure")names.append("closureImportBalances");
            for(const QString& name:names) {
                auto button=space->findChild<QPushButton*>(name);
                if(!button || !button->isVisible())return 7;
                const bool vat=id=="vat-credit" || id=="vat-sales";
                const bool importing=name=="closureImportBalances";
                if(vat || importing) {
                    auto form=space->findChild<QScrollArea*>("smartTaxFormScroll");
                    ViewportPaintTurn painted(form->viewport());
                    reveal(button);
                    if(!painted.complete())return 13;
                } else if(!capital)reveal(button);
                const bool visible=fullyVisible(button,window,vat?0:3);
                const int ink=glyphPixels(button,button->size());
                const int whole=glyphPixels(button,button->size()+QSize(64,32));
                const bool enabled=button->isEnabled();
                bool pressed=false;
                const QPoint point=button->mapTo(&window,button->rect().center());
                const HWND hwnd=reinterpret_cast<HWND>(window.winId());
                const qreal dpr=window.windowHandle()->devicePixelRatio();
                const POINT client={qRound(point.x()*dpr),qRound(point.y()*dpr)};
                POINT screen=client;
                ClientToScreen(hwnd,&screen);
                POINT pan={0,0};
                if(fourK) {
                    // A virtual 4K client can exceed the host monitor. Pan the
                    // intact HWND so the selected point is physically on-screen.
                    MONITORINFO monitorInfo={};
                    monitorInfo.cbSize=sizeof(monitorInfo);
                    if(!GetMonitorInfoW(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&monitorInfo))return 13;
                    const RECT workArea=monitorInfo.rcWork;
                    if(!PtInRect(&workArea,screen)) {
                        RECT frame;
                        if(!GetWindowRect(hwnd,&frame))return 13;
                        pan.x=(workArea.left+workArea.right)/2-screen.x;
                        pan.y=(workArea.top+workArea.bottom)/2-screen.y;
                        if(!SetWindowPos(hwnd,nullptr,frame.left+pan.x,frame.top+pan.y,0,0,
                                SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE))return 13;
                        screen=client;ClientToScreen(hwnd,&screen);
                    }
                }
                const HWND top=WindowFromPoint(screen);
                const bool onDesktop=top==hwnd || IsChild(hwnd,top);
                RECT physicalRect;
                GetClientRect(hwnd,&physicalRect);
                // On the ten other pages exercise the real button, not its export,
                // modal or calculation receivers. This disconnect is local to the
                // disposable test instance; its pressed/released handling stays intact.
                if(!capital && enabled)
                    QObject::disconnect(button,SIGNAL(clicked(bool)),nullptr,nullptr);
                QSignalSpy clicks(button,SIGNAL(clicked(bool)));
                if(!clicks.isValid())return 14;
                if(visible && enabled) {
                    // Send physical client coordinates to the test HWND. Windows Qt
                    // routes these to the widget. The desktop cursor never moves.
                    const LPARAM pos=MAKELPARAM(client.x,client.y);
                    SendMessageW(hwnd,WM_LBUTTONDOWN,MK_LBUTTON,pos);
                    QApplication::processEvents();
                    pressed=button->isDown();
                    SendMessageW(hwnd,WM_LBUTTONUP,0,pos);
                    QApplication::processEvents();
                }
                bool effect=true;
                if(capital) {
                    auto clear=space->findChild<QPushButton*>("capitalAssessmentClear");
                    auto result=space->findChild<QTextBrowser*>("capitalAssessmentResult");
                    if(name=="capitalAssessmentCalculate") {
                        for(int i=0;i<300 && !clear->isEnabled();++i)QTest::qWait(10);
                        effect=clear->isEnabled() && !result->toPlainText().isEmpty();
                    } else effect=!clear->isEnabled() && result->toPlainText().isEmpty();
                }
                const bool activated=clicks.count()==(enabled?1:0) && !button->isDown();
                int helpGap=-1;
                bool helpReachable=false;
                if(importing) {
                    auto slot=button->parentWidget();
                    auto mark=slot->findChild<QWidget*>("sourceHoverMark",Qt::FindDirectChildrenOnly);
                    if(mark && mark->isVisible() && !mark->toolTip().isEmpty()) {
                        helpGap=mark->geometry().left()-button->geometry().right()-1;
                        helpReachable=window.childAt(mark->mapTo(&window,mark->rect().center()))==mark;
                    }
                }
                const bool ok=(!importing || (helpGap>=0 && helpReachable)) && activated && visible && onDesktop && ink>0 && ink==whole && (!enabled || pressed) && effect && (!capital || button->height()>=36);
                passed &= ok;
                QJsonArray clip;
                if(!visible) {
                    for(QWidget* w=button;w;w=w->parentWidget()) {
                        auto pos=w->mapTo(&window,QPoint());
                        clip.append(QString("%1:%2,%3 %4x%5").arg(w->objectName()).arg(pos.x()).arg(pos.y()).arg(w->width()).arg(w->height()));
                        if(w==&window)break;
                    }
                    auto center=window.childAt(point);if(center)clip.append("hit:"+center->objectName());
                }
                auto& actionsReceipt=importing?closureImport:(name=="internetLaborQuickApply"?quickApply:receipts);
                actionsReceipt.append(QJsonObject{{"scenario",id},{"state",state},{"action",name},{"enabled",enabled},{"sourceHelpGap",helpGap},{"sourceHelpReachable",helpReachable},
                    {"windowWidth",window.width()},{"windowHeight",window.height()},{"width",button->width()},{"height",button->height()},
                    {"x",point.x()},{"y",point.y()},{"desktopWindowHit",onDesktop},{"panPhysicalX",int(pan.x)},{"panPhysicalY",int(pan.y)},{"screenX",int(screen.x)},{"screenY",int(screen.y)},{"nativeWidth",int(physicalRect.right)},{"nativeHeight",int(physicalRect.bottom)},{"physicalX",int(client.x)},{"physicalY",int(client.y)},{"visible",visible},{"glyphPixels",ink},{"referenceGlyphPixels",whole},
                    {"mousePressed",pressed},{"releaseX",visible && enabled?QJsonValue(int(client.x)):QJsonValue()},
                    {"releaseY",visible && enabled?QJsonValue(int(client.y)):QJsonValue()},
                    {"clickCount",clicks.count()},{"businessReceivers",capital?"connected":"intercepted-when-enabled"},{"effect",effect},{"clip",clip},{"passed",ok}});
            }
        }
    }
    const QJsonArray vatResize=verifyVatResize(window,*space,passed);
    QFile file(output.absoluteFilePath("action-visibility.json"));
    if(file.exists() || !file.open(QIODevice::WriteOnly))return 8;
    return file.write(QJsonDocument(QJsonObject{{"dpi",dpi},{"controlled4KWorkArea",fourK},{"host",host},{"passed",passed},{"observations",receipts},{"actionFonts",actionFonts},{"quickApply",quickApply},{"closureImport",closureImport},{"vatResize",vatResize}}).toJson())>0 && passed?0:1;
}
