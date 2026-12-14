#include "adaptivewindow.h"
#include "desktopdisplaypolicy.h"
#include "smarttaxworkspace.h"
#include <QtWidgets>
#include <QTest>
#include <cstdio>

namespace {
void settle() {
    for(int i=0;i<4;++i){
        QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
        qApp->processEvents();
    }
}
int rightEdge(QLabel *label) {
    QString text=label->text();
    if(Qt::mightBeRichText(text)){
        QTextDocument doc;doc.setHtml(text);text=doc.toPlainText();
    }
    int inset=label->margin()+qMax(0,label->indent());
    QRect area=label->contentsRect().adjusted(inset,0,-inset,0);
    int flags=QStyle::visualAlignment(label->layoutDirection(),label->alignment()) | (label->wordWrap()?Qt::TextWordWrap:0);
    QRect r=label->fontMetrics().boundingRect(area,flags,text);
    return r.right()+1;
}
}
int main(int argc,char **argv) {
    if(argc!=3)return 2;
    auto native=NativeDisplayProbe::Read();
    const int dpi=QByteArray(argv[1]).toInt();
    for(auto& m:native.monitors)m.effectiveDpi=dpi;
    DesktopDisplayPolicy::Initialize(native);
    QApplication app(argc,argv);
    DesktopDisplayPolicy::AfterApplication();
    if(!DesktopDisplayPolicy::Current().effectiveMapVerified ||
           qAbs(app.primaryScreen()->devicePixelRatio()-dpi/96.0)>.02) return 8;
    app.setApplicationName("NoticeGeometry");
    app.setOrganizationName("SmartTaxTest");
    QDir out(QString::fromLocal8Bit(argv[2]));
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,out.absoluteFilePath("settings"));
    app.setStyle("Fusion");
    app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss");
    if(!style.open(QIODevice::ReadOnly))return 3;
    app.setStyleSheet(QString::fromUtf8(style.readAll()));
    AdaptiveWindow::Policy policy(&app);
    QScrollArea viewport;
    viewport.setWidgetResizable(true);
    SmartTaxWorkspace& page=*new SmartTaxWorkspace(&viewport);
    viewport.setWidget(&page);
    viewport.resize(1290,800);viewport.show();settle();
    QJsonArray cases; QJsonObject result;
    int count=0;
    int overlaps=0,blocked=0,longNotes=0,wrongSize=0,wrongIcon=0;
    QSet<QString> captured;
    QSet<QString> tips;
    for(const auto &scenario:SmartTaxEngine::Scenarios()){
        if (!page.OpenScenario(scenario.id)) return 4;
        settle();
        for(int width:{1290,840,560}) {
            viewport.resize(width,width<1000?460:800);settle();QTest::qWait(40);
            if(width==560 && (scenario.id=="capital-reduction" || scenario.id=="loan-personal" || scenario.id=="procurement" || scenario.id=="labor" || scenario.id=="vehicle-rental")) {
                auto image=page.grab().toImage();
                image.save(out.filePath(scenario.id+".png"));
            }
            if(width==560 && scenario.id=="loan-personal"){
                for(auto* info:page.findChildren<QWidget*>()) {
                    if(!info->isVisible() || info->property("fullRemarkText").toString().isEmpty())continue;
                    QHelpEvent event(QEvent::ToolTip,info->rect().center(),info->mapToGlobal(info->rect().center()));
                    qApp->sendEvent(info,&event);settle();
                    auto *note=info->findChild<QPlainTextEdit *>("fullHoverRemark");
                    if(!note || !note->isVisible())return 7;
                    auto* bar=note->verticalScrollBar();
                    bar->setValue(bar->maximum());
                    if(note->fontInfo().pixelSize()!=13 || note->toPlainText()!=info->toolTip() ||
                       !QApplication::desktop()->availableGeometry(info).contains(note->geometry()) ||
                       bar->value()!=bar->maximum())return 9;
                    ++longNotes;
                    result[info->objectName()]=QJsonObject{{"fontPixels",note->fontInfo().pixelSize()},
                        {"height",note->height()},{"length",note->toPlainText().length()},
                        {"same",note->toPlainText()==info->toolTip()},{"max",bar->maximum()},
                        {"visible",QApplication::desktop()->availableGeometry(info).contains(note->geometry())}};
                    note->close();settle();
                }
            }
            for(auto *mark:page.findChildren<QWidget *>("sourceHoverMark")){
                if(!mark->isVisible()||mark->toolTip().isEmpty()) continue;
                if(!captured.contains(scenario.id)){
                    captured.insert(scenario.id);
                    const auto img=mark->grab().toImage().convertToFormat(QImage::Format_ARGB32);
                    int blue=0;
                    for(int y=0;y<img.height();++y) for(int x=0;x<img.width();++x){
                        QColor c=img.pixelColor(x,y);
                        if(c.alpha()>90 && c.blue()-c.red()>45 && c.green()>c.red())++blue;
                    }
                    if(blue<8)++wrongIcon;
                }
                QWidget* field=mark->parentWidget();
                int gap=99;
                QString id=field->objectName();
                QString text;
                const int x=mark->mapToGlobal({0,0}).x();
                auto l=qobject_cast<QLabel*>(field);
                if(l){
                    gap=mark->x()-rightEdge(l);text=l->text().left(42);
                }else if(field->toolTip()==mark->toolTip()){
                    if(auto option=qobject_cast<QAbstractButton*>(field)){
                        text=option->text().left(42);gap=mark->x()-option->sizeHint().width();
                    }
                }else{
                    for(auto *w:field->findChildren<QAbstractButton*>(QString(),Qt::FindDirectChildrenOnly)){
                        if(!w->isVisible()||w->toolTip()!=mark->toolTip()) continue;
                        auto pos=w->mapToGlobal({0,0});
                        if(qAbs(pos.y()-mark->mapToGlobal({0,0}).y())>w->height()||pos.x()>x)continue;
                        gap=qMin(gap,x-pos.x()-w->sizeHint().width());id=w->objectName();text=w->text().left(42);
                    }
                }
                QWidget *par=field->parentWidget();
                QWidget *hit=par?par->childAt(mark->mapTo(par,mark->rect().center())):nullptr;
                bool covered=par&&par->rect().contains(mark->mapTo(par,mark->rect().center()))&&par->childAt(mark->mapTo(par,mark->rect().center()))!=mark;
                if(gap<0)++overlaps;
                if(covered)++blocked;
                cases.append(QJsonObject{{"scenario",scenario.id},{"width",width},{"actual",page.width()},{"h",page.height()},{"id",id},{"caption",text},
                   {"hit",hit ? hit->objectName()+"/"+hit->metaObject()->className():QString()},{"gap",gap},{"covered",covered},{"kind",field->metaObject()->className()},{"w",field->width()},{"x",mark->x()}});
                if(width==1290 && !tips.contains(scenario.id) && mark->isVisible()){
                    QHelpEvent hover(QEvent::ToolTip,mark->rect().center(),mark->mapToGlobal(mark->rect().center()));
                    qApp->sendEvent(mark,&hover);settle();
                    for(auto *tip:app.topLevelWidgets())if(tip->isVisible() && tip->windowType()==Qt::ToolTip){
                       if(tip->fontInfo().pixelSize()!=13)++wrongSize;
                       tips.insert(scenario.id);
                       result[scenario.id]=QJsonObject{{"font",tip->fontInfo().family()},{"px",tip->fontInfo().pixelSize()},{"pt",tip->fontInfo().pointSizeF()}};
                    }
                    QToolTip::hideText();
                }
                ++count;
            }
        }
    }
    result["dpi"]=dpi;
    result["count"]=count;
    result["cases"]=cases;
    result["overlaps"]=overlaps;result["covered"]=blocked;
    result["badFont"]=wrongSize;result["badIcon"]=wrongIcon;
    result["hintScenarios"]=tips.size();result["longNotes"]=longNotes;
    bool passed=count>=1300 && !overlaps && !blocked && !wrongSize && !wrongIcon && longNotes==3 && tips.size()>=48;
    result["passed"]=passed;
    QFile file(out.filePath("geometry.json"));
    if(!file.open(QIODevice::WriteOnly))return 5;
    file.write(QJsonDocument(result).toJson());
    return passed?0:6;
}
