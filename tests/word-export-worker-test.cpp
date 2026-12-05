#include <QtTest>
#include <QCoreApplication>
#include <QTemporaryDir>
#include <QThread>
#include <QtGui/private/qzipreader_p.h>
#include "integratedwordrenderer.h"
#include "wordexporthandoff.h"
#ifdef Q_OS_WIN
#include <windows.h>
#endif

class WordExportWorkerTest : public QObject {
    Q_OBJECT
    QTemporaryDir privateRoot;
    QString destination;

    QString html() const {
        QFile outline(":/report-center/outline.js");
        if(!outline.open(QIODevice::ReadOnly))return {};
        return "<html><head></head><body><header class='cover'><h1>Test</h1>"
               "<p class='company'>PRIVATE-COMPANY</p><p class='cover-foot'>Test</p></header>"
               "<main><section class='chapter' data-report-key='health' data-status='ready'>"
               "<div class='chapter-head'><h2>Test</h2></div><p class='context'>Test</p>"
               "<iframe srcdoc=\"&lt;html&gt;&lt;body&gt;&lt;p&gt;PRIVATE-AMOUNT&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;\"></iframe>"
               "</section></main><script>"+QString::fromUtf8(outline.readAll())+"</script></body></html>";
    }
    QJsonObject lastLog() const {
        QFile log(QDir(privateRoot.path()).filePath(QStringLiteral("税参谋2.0/日志/Word导出/")
                        +QDate::currentDate().toString("yyyy-MM-dd")+".log"));
        if(!log.open(QIODevice::ReadOnly))return {};
        QJsonObject last;
        for(const auto& line:log.readAll().trimmed().split('\n')){
            last=QJsonDocument::fromJson(line).object();
            if(last.keys()!=QStringList({"elapsed_ms","error_code","stage"})||
                    !last["elapsed_ms"].isDouble()||line.contains("PRIVATE"))return {};
        }
        return last;
    }
private slots:
    void initTestCase(){
        QVERIFY(privateRoot.isValid());
        qputenv("LOCALAPPDATA",privateRoot.path().toLocal8Bit());
        QCOMPARE(WordExportDiagnostics::RetryMessage(),QStringLiteral("请重新尝试"));
    }
    void init(){destination=QDir(privateRoot.path()).filePath(QStringLiteral("重复 中文 PRIVATE.docx"));}
    void cleanup(){QFile::remove(destination);qunsetenv("CASE_WORKER_FAULT");}
    void streamHandoffPreservesUnicodeRowsAndEmptyArrays(){
        QTemporaryDir job;QVERIFY(job.isValid());
        const QString value=QString(65535,'A')+QString::fromUtf8("🌳")+QStringLiteral("项目");
        const QJsonArray appendix{QJsonObject{{"kind","paragraph"},{"text",value}},
                QJsonObject{{"kind","table"},{"rows",QJsonArray{QJsonArray{QJsonObject{{"text",value}}}}}},
                QJsonObject{{"kind","table"},{"rows",QJsonArray()}}};
        QVERIFY(WordExportHandoff::Save(QDir(job.path()),value,&appendix,[]{return true;}));
        QString restored;QJsonArray rows;bool included=false;
        QVERIFY(WordExportHandoff::Load(QDir(job.path()),restored,rows,included));
        QVERIFY(included);QCOMPARE(restored,value);QCOMPARE(rows,appendix);
        QFile trunc(job.filePath("appendix.dat"));QVERIFY(trunc.open(QIODevice::ReadWrite));QVERIFY(trunc.resize(7));trunc.close();
        QVERIFY(!WordExportHandoff::Load(QDir(job.path()),restored,rows,included));
    }
    void generatedPackageIsReadable(){
        QVERIFY2(IntegratedWordRenderer::Publish(html(),nullptr,destination,[]{return true;},[]{return true;}),QJsonDocument(lastLog()).toJson().constData());
        QZipReader zip(destination);
        QVERIFY(zip.fileData("word/document.xml").contains("PRIVATE-AMOUNT"));
        QCOMPARE(lastLog()["stage"].toString(),QString("publish"));
        QCOMPARE(lastLog()["error_code"].toString(),QString("ok"));
    }
    void olderEdgeBase64PreservesUnicodeAcrossChunks(){
        QString source=html();
        source.replace("<head>","<head><script>Object.defineProperty(Uint8Array.prototype,'toBase64',{value:undefined});</script>");
        const QString payload=QStringLiteral("财务数据🌳").repeated(7000)+QStringLiteral("分段结束");
        source.replace("PRIVATE-AMOUNT",payload);
        QVERIFY(IntegratedWordRenderer::Publish(source,nullptr,destination,[]{return true;},[]{return true;}));
        QZipReader zip(destination);
        QVERIFY(zip.fileData("word/document.xml").contains(payload.toUtf8()));
    }
    void twoExportsRemainIndependent(){
        struct Export : QThread {
            QString input,path;bool ok=false;
            void run() override { ok=IntegratedWordRenderer::Publish(input,nullptr,path,[]{return true;},[]{return true;}); }
        } first,second;
        first.input=html();second.input=html();second.input.replace("PRIVATE-AMOUNT","OTHER-CONTENT");
        first.path=destination;second.path=privateRoot.filePath("second.docx");
        first.start();second.start();first.wait();second.wait();
        QVERIFY(first.ok);QVERIFY(second.ok);
        QZipReader one(first.path),two(second.path);
        QVERIFY(one.fileData("word/document.xml").contains("PRIVATE-AMOUNT"));
        const auto contents=two.fileData("word/document.xml");
        QVERIFY(contents.contains("OTHER-CONTENT"));QVERIFY(!contents.contains("PRIVATE-AMOUNT"));
    }
    void workerCrashLeavesMainAliveAndDirectoryUnpublished(){
        qputenv("CASE_WORKER_FAULT","crash");
        QVERIFY(!IntegratedWordRenderer::Publish(html(),nullptr,destination,[]{return true;},[]{return true;}));
        QVERIFY(!QFileInfo::exists(destination));
        QCOMPARE(lastLog()["error_code"].toString(),QString("worker_exit"));
    }
    void cancelledWorkerStopsAndCannotPublish(){
        qputenv("CASE_WORKER_FAULT","stall");
        QElapsedTimer timer;timer.start();
        QVERIFY(!IntegratedWordRenderer::Publish(html(),nullptr,destination,[&]{return timer.elapsed()<750;},[]{return true;}));
        QVERIFY(timer.elapsed()<10000);
        QVERIFY(!QFileInfo::exists(destination));
        QCOMPARE(lastLog()["error_code"].toString(),QString("cancelled"));
    }
    void changedAuthorizationPreventsFinalRename(){
        QVERIFY(!IntegratedWordRenderer::Publish(html(),nullptr,destination,[]{return true;},[]{return false;}));
        QVERIFY(!QFileInfo::exists(destination));
        QCOMPARE(lastLog()["error_code"].toString(),QString("cancelled"));
    }
    void existingDestinationIsPreserved(){
        QFile original(destination);QVERIFY(original.open(QIODevice::WriteOnly));original.write("existing");original.close();
        QVERIFY(!IntegratedWordRenderer::Publish(html(),nullptr,destination,[]{return true;},[]{return true;}));
        QVERIFY(original.open(QIODevice::ReadOnly));QCOMPARE(original.readAll(),QByteArray("existing"));
        QCOMPARE(lastLog()["error_code"].toString(),QString("storage"));
    }
};

int main(int argc,char** argv){
    QCoreApplication app(argc,argv);
    if(IntegratedWordRenderer::IsWorker(argc,argv)){
#ifdef Q_OS_WIN
        if(qgetenv("CASE_WORKER_FAULT")=="crash")TerminateProcess(GetCurrentProcess(),0xc0000005);
#endif
        if(qgetenv("CASE_WORKER_FAULT")=="stall")QThread::sleep(30);
        return IntegratedWordRenderer::RunWorker();
    }
    WordExportWorkerTest test;return QTest::qExec(&test,argc,argv);
}
#include "word-export-worker-test.moc"
