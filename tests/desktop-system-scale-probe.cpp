#include "desktopdisplaypolicy.h"
#include "displaydiagnostics.h"
#include "windowreadability.h"
#include <QJsonDocument>
#include <QLineEdit>
#include <QTextEdit>
#include <QVBoxLayout>
#include <cstdio>
#include <cstdlib>
int main(int argc,char** argv)
{
    const int simulatedDpi=argc>1?std::atoi(argv[1]):0;
    auto native=NativeDisplayProbe::Read();const auto actual=native;
    if(simulatedDpi>0)for(auto& monitor:native.monitors)monitor.effectiveDpi=simulatedDpi;
    if(simulatedDpi<0){native.reliable=false;native.detail="synthetic API-unavailable fallback";}
    DesktopDisplayPolicy::Initialize(native);QApplication app(argc,argv);DesktopDisplayPolicy::AfterApplication();
    QWidget root;auto* layout=new QVBoxLayout(&root);auto* edit=new QLineEdit(&root);layout->addWidget(edit);
    const QString secret="anonymous-probe-leak-marker";edit->setObjectName(secret);edit->setText(secret);
    auto* text=new QTextEdit(&root);text->setHtml("<p>"+secret+"</p>");layout->addWidget(text);root.show();app.processEvents();
    const auto snapshot=DisplayDiagnostics::Snapshot(&root);const auto serialized=QJsonDocument(snapshot).toJson();
    const bool privateSafe=!serialized.contains(secret.toUtf8());
    const bool attributes=QCoreApplication::testAttribute(Qt::AA_EnableHighDpiScaling) &&
        !QCoreApplication::testAttribute(Qt::AA_DisableHighDpiScaling) && !QCoreApplication::testAttribute(Qt::AA_Use96Dpi);
    const bool matrix=WindowReadability::Factor(QSize(3840,2080),true)==1.5
        && WindowReadability::Factor(QSize(1920,1032),true)==1.2
        && WindowReadability::Factor(QSize(2560,1376),true)==1.5
        && WindowReadability::Factor(QSize(1280,688),true)==1
        && WindowReadability::Factor(QSize(3840,2080),false)==1
        && WindowReadability::Factor(QSize(320,240),true)==1;
    const QString baseline="QLabel {font-size: 13px; padding: 4px;}";
    const QString preserved="/* padding: 12px; */ QWidget#name13px:hover { color: #123456; image: url(:/icons/13px.png); qproperty-text: \"13px\"; border-image: url(:/12px.png); }";
    const bool stylesheet=WindowReadability::ScaleStyleSheet(baseline,1.5)=="QLabel {font-size: 20px; padding: 6px;}"
        && WindowReadability::ScaleStyleSheet(baseline,1)==baseline
        && WindowReadability::ScaleStyleSheet(preserved,1.5)==preserved;
    bool factors=true;
    if(simulatedDpi>=0)factors=DesktopDisplayPolicy::EffectiveMapMatches();
    else factors=!DesktopDisplayPolicy::Current().namedMap && qgetenv("QT_AUTO_SCREEN_SCALE_FACTOR")=="1";
    const bool passed=attributes && privateSafe && matrix && stylesheet && factors;
    bool mismatchNotice=false;
    {
        const auto saved=DesktopDisplayPolicy::Current();
        DesktopDisplayPolicy::Current().namedMap=true;DesktopDisplayPolicy::Current().effectiveMapVerified=false;
        DesktopDisplayPolicy::MonitorChanges observe(&app);QMainWindow mismatch;
        mismatch.show();app.processEvents();mismatchNotice=mismatch.statusBar()->currentMessage().contains(QString::fromUtf8("当前显示配置未能匹配"));
        mismatch.close();DesktopDisplayPolicy::Current()=saved;
    }
    const QJsonObject result{{"passed",passed && mismatchNotice},{"mismatchNoticePassed",mismatchNotice},{"simulatedNativeDpi",simulatedDpi},{"actualNativeObservation",NativeDisplayProbe::ToJson(actual)},
        {"effectiveDpr",app.primaryScreen()->devicePixelRatio()},{"effectiveMapMatched",DesktopDisplayPolicy::Current().effectiveMapVerified},
        {"privacyNegativePassed",privateSafe},{"readabilityBudgetMatrix",matrix},{"immutableStyleSheet",stylesheet},
        {"diagnostic",snapshot},{"captures",0},{"scope",simulatedDpi==0?"Actual native OS observation; settings untouched":"Synthetic native-DPI observation on unchanged host; NOT actual Windows150/300"}};
    const auto bytes=QJsonDocument(result).toJson();fwrite(bytes.constData(),1,bytes.size(),stdout);return passed && mismatchNotice?0:7;
}
