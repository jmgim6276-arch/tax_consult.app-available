#include <QtTest>
#include <QProcess>
#include <QTemporaryDir>
#include <QFile>
#include <QTimer>
#include <QDialog>
#include <QUuid>
#include "desktopactivation.h"

class DesktopActivationTest:public QObject{
    Q_OBJECT
    QString identity;
    QProcess owner;
    QTemporaryDir dir;
    QByteArray read(const QString& name){QFile file(dir.filePath(name));if(!file.open(QIODevice::ReadOnly))return {};return file.readAll();}
    void start(const QString& mode){
        identity=QUuid::createUuid().toString();
        owner.start(QCoreApplication::applicationFilePath(),{"--owner",identity,dir.path(),mode});
        QVERIFY(owner.waitForStarted());QTRY_COMPARE_WITH_TIMEOUT(read("ready"),QByteArray("ready"),5000);
    }
    int repeat(){QProcess second;second.start(QCoreApplication::applicationFilePath(),{"--repeat",identity});if(!second.waitForStarted()||!second.waitForFinished(5000))return -1;return second.exitCode();}
private slots:
    void init(){for(const auto& name:{"ready","activated","stop","waiting","retry"})QFile::remove(dir.filePath(name));}
    void cleanup(){QFile stop(dir.filePath("stop"));stop.open(QIODevice::WriteOnly);stop.write("stop");stop.close();if(owner.state()!=QProcess::NotRunning)QVERIFY(owner.waitForFinished(7000));}
    void restoresMinimizedOwner(){start("minimized");QCOMPARE(repeat(),0);QTRY_COMPARE(read("activated"),QByteArray("root-restored"));}
    void hiddenWindowRestored(){start("hidden");QCOMPARE(repeat(),0);QTRY_COMPARE(read("activated"),QByteArray("root-restored"));}
    void responsiveWindowlessOwnerHandsOff(){
        start("windowless");DesktopActivation::Instance second(identity);
        QCOMPARE(second.Start(),DesktopActivation::Instance::NoWindow);
        QVERIFY(second.requestHandoff());QVERIFY(owner.waitForFinished(5000));
        QCOMPARE(second.Start(),DesktopActivation::Instance::Primary);
    }
    void explicitForceReplacesHungFixture(){
        start("hung");DesktopActivation::Instance second(identity);
        QCOMPARE(second.Start(),DesktopActivation::Instance::Unresponsive);
        QVERIFY(second.forceReopen());QVERIFY(owner.waitForFinished(3000)||owner.state()==QProcess::NotRunning);
        QCOMPARE(second.Start(),DesktopActivation::Instance::Primary);
    }
    void activeModalHasPriority(){start("modal");QCOMPARE(repeat(),0);QTRY_COMPARE(read("activated"),QByteArray("modal"));}
    void sameWaitingInstanceCanRecoverAfterOwnerExits(){
        start("hung");QProcess waiting;waiting.start(QCoreApplication::applicationFilePath(),{"--retry",identity,dir.path()});
        QVERIFY(waiting.waitForStarted());QTRY_COMPARE_WITH_TIMEOUT(read("waiting"),QByteArray("waiting"),5000);
        QFile stop(dir.filePath("stop"));QVERIFY(stop.open(QIODevice::WriteOnly));stop.write("stop");stop.close();QVERIFY(owner.waitForFinished(7000));
        QFile retry(dir.filePath("retry"));QVERIFY(retry.open(QIODevice::WriteOnly));retry.write("retry");retry.close();
        QVERIFY(waiting.waitForFinished(5000));QCOMPARE(waiting.exitCode(),0);
    }
    void hungOwnerCannotCreateSecondInstance(){start("hung");QCOMPARE(repeat(),28);QVERIFY(read("activated").isEmpty());QCOMPARE(owner.state(),QProcess::Running);}
};
int main(int argc,char** argv){
    QApplication app(argc,argv);const auto args=app.arguments();
    if(args.contains("--retry")){
        DesktopActivation::Instance broker(args[2]);if(broker.Start()!=DesktopActivation::Instance::Unresponsive)return 79;
        QFile phase(args[3]+"/waiting");phase.open(QIODevice::WriteOnly);phase.write("waiting");phase.close();
        QElapsedTimer elapsed;elapsed.start();while(!QFile::exists(args[3]+"/retry")&&elapsed.elapsed()<8000)QThread::msleep(25);
        return broker.Start()==DesktopActivation::Instance::Primary?0:80;
    }
    if(args.contains("--repeat")){DesktopActivation::Instance broker(args[2]);const auto state=broker.Start();return state==DesktopActivation::Instance::Notified?0:state==DesktopActivation::Instance::Primary?77:28;}
    if(args.contains("--owner")){
        DesktopActivation::Instance broker(args[2]);if(broker.Start()!=DesktopActivation::Instance::Primary)return 78;
        auto write=[&](const QString& name,const QByteArray& value){QFile file(args[3]+"/"+name);if(file.open(QIODevice::WriteOnly))file.write(value);};
        QWidget root;root.setProperty("desktopActivationRoot",true);root.resize(480,300);root.show();
        QDialog modal(&root);modal.setWindowModality(Qt::ApplicationModal);
        const QString mode=args[4];if(mode=="modal")modal.show();else if(mode=="minimized")root.showMinimized();
        if(mode=="hidden"||mode=="windowless")root.hide();
        if(mode=="windowless")root.setProperty("desktopActivationRoot",false);
        QTimer::singleShot(200,&root,[&]{
            write("ready","ready");
            if(mode=="hung")QThread::msleep(4500);
        });
        QTimer poll;QObject::connect(&poll,&QTimer::timeout,&root,[&]{
            if(app.property("desktopHandoffRequested").toBool()){app.quit();return;}
            if(QFile::exists(args[3]+"/stop")){app.quit();return;}
            if(mode=="modal"&&modal.property("desktopActivationAttention").isValid()&&DesktopActivation::Target()==&modal)write("activated","modal");
            if((mode=="minimized"||mode=="hidden")&&root.property("desktopActivationAttention").isValid()&&root.isVisible()&&!root.isMinimized())write("activated","root-restored");
        });poll.start(30);return app.exec();
    }
    DesktopActivationTest test;return QTest::qExec(&test,argc,argv);
}
#include "desktop-activation-test.moc"
