#if defined(_WIN32) && (!defined(_WIN32_WINNT) || _WIN32_WINNT < 0x0600)
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#include <QtTest>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QTemporaryDir>
#include <QThread>
#include <QThreadPool>
#include <QtGui/private/qzipreader_p.h>
#include "integratedwordrenderer.h"
#include "reportinvoicedetails.h"
#include "wordexporthandoff.h"
#include "wordexportworkspace.h"
#include "wordrenderlocation.h"
#include <QProcess>
#include <cstdio>
#ifdef Q_OS_WIN
#include <windows.h>
#include "wordpackagepublish.h"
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
public:
    bool publishFixture(const QString& path,const std::function<bool()>& active=[] {return true;}) const {
        return IntegratedWordRenderer::Publish(html(),nullptr,path,active,[]{return true;});
    }
    bool pauseWithDetails(const QString& path)const{
        const QDir dir=QFileInfo(path).absoluteDir();
        return IntegratedWordRenderer::Publish(html(),nullptr,path,[]{return true;},[]{return true;},
            [&](ReportInvoiceOutput& files,const QDir* job){
                if(!job)return false;
                ReportInvoiceFile detail;
                detail.name=QStringLiteral("发票明细_0123456789012345_1.xlsx");
                detail.rows=1;detail.path=dir.filePath("input.xlsx");
                detail.sha=QCryptographicHash::hash(QByteArray("original"),QCryptographicHash::Sha256).toHex();
                const bool interruptCopy=qgetenv("CASE_STOP_DETAIL_COPY")=="1";
                auto monitor=[&]{
                    if(interruptCopy&&!dir.entryList({".invoice-*"},QDir::Files|QDir::Hidden).isEmpty()){
                        std::puts("copying");std::fflush(stdout);QThread::sleep(60);
                        return false;
                    }
                    return true;
                };
                if(!files.prepare({detail},path,monitor,job))return false;
                std::puts("ready");std::fflush(stdout);QThread::sleep(60);return false;
            });
    }
private:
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
#ifdef Q_OS_WIN
    void desktopExportUsesOneShotRenderer_data(){
        QTest::addColumn<bool>("sidecarPresent");
        QTest::newRow("without-native-helper")<<false;
        QTest::newRow("with-native-helper")<<true;
    }
    void desktopExportUsesOneShotRenderer(){
        QFETCH(bool,sidecarPresent);
        QTemporaryDir layout;
        QVERIFY(layout.isValid());
        const QDir dir(layout.path());
        const QString shell=dir.filePath("caishui-ui-shell.exe");
        const QString marker=dir.filePath("session-started");
        QVERIFY(QFile::copy(QCoreApplication::applicationFilePath(),shell));
        if(sidecarPresent){
            QVERIFY(dir.mkpath("runtime/native64"));
            QVERIFY(QFile::copy(shell,dir.filePath("runtime/native64/word-export-worker.exe")));
        }
        QProcess child;
        auto env=QProcessEnvironment::systemEnvironment();
        env.insert("PATH",QCoreApplication::applicationDirPath()+";"+env.value("PATH"));
        env.insert("CASE_WORD_SESSION_MARKER",marker);
        child.setProcessEnvironment(env);
        child.start(shell,{"--test-publish-fixture",destination});
        QVERIFY(child.waitForFinished(180000));
        QVERIFY2(!QFileInfo::exists(marker),"Desktop tried the persistent renderer");
        QCOMPARE(child.exitStatus(),QProcess::NormalExit);
        QCOMPARE(child.exitCode(),0);
        QZipReader zip(destination);
        QVERIFY(zip.fileData("word/document.xml").contains("PRIVATE-AMOUNT"));
    }
#endif
    void transientWindowsHandleIsRetriedAfterTheWorkerStops(){
#ifndef Q_OS_WIN
        QSKIP("Windows sharing modes");
#else
        QTemporaryDir root;QVERIFY(root.isValid());QString directory;
        class Unlock : public QThread {
        public: HANDLE handle=INVALID_HANDLE_VALUE;
            void run() override { QThread::msleep(350);CloseHandle(handle); }
        } unlock;
        {
            WordExportWorkspace job(root.path());QVERIFY(job.isValid());directory=job.path();
            const QString file=QDir(directory).filePath("held.dat");
            unlock.handle=CreateFileW(reinterpret_cast<LPCWSTR>(file.utf16()),GENERIC_WRITE,0,nullptr,CREATE_NEW,0,nullptr);
            QVERIFY(unlock.handle!=INVALID_HANDLE_VALUE);unlock.start();
        }
        unlock.wait();QVERIFY(!QFileInfo::exists(directory));
#endif
    }
    void nextExportRetriesOnlyMarkedCompletedDirectories(){
#ifndef Q_OS_WIN
        QSKIP("Windows sharing modes");
#else
        QTemporaryDir root;QVERIFY(root.isValid());WordExportWorkspace active(root.path());QVERIFY(active.isValid());
        QString retired;HANDLE handle=INVALID_HANDLE_VALUE;
        {
            WordExportWorkspace job(root.path());QVERIFY(job.isValid());retired=job.path();
            const QString file=QDir(retired).filePath("held.dat");
            handle=CreateFileW(reinterpret_cast<LPCWSTR>(file.utf16()),GENERIC_WRITE,0,nullptr,CREATE_NEW,0,nullptr);
            QVERIFY(handle!=INVALID_HANDLE_VALUE);
        }
        const QDir temp(root.path());
        const QDir ledger(temp.filePath(".scm-word-finished-v1"));
          QVERIFY(ledger.exists(QDir(retired).dirName()+".job"));
        WordExportWorkspace::Reap(temp);QVERIFY(QFileInfo::exists(retired));QVERIFY(QFileInfo::exists(active.path()));
        const QString fakeName="caishui-export-00000000000000000000000000000000-foobar";
        QVERIFY(temp.mkdir(fakeName));
        QFile misleading(ledger.filePath(fakeName+".job"));QVERIFY(misleading.open(QIODevice::WriteOnly));
        misleading.write(fakeName.toLatin1());misleading.close();
        CloseHandle(handle);
        { WordExportWorkspace next(root.path());QVERIFY(next.isValid());QVERIFY(!QFileInfo::exists(retired)); }
        QVERIFY(temp.exists(fakeName));QVERIFY(QFileInfo::exists(active.path()));
#endif
    }
    void emptyLedgerSurvivesAnOverlappingRegistration() {
        QTemporaryDir temp;
        const QDir root(temp.path());
        const QString reserved = WordExportWorkspace::safeLedger(root, true);
        QVERIFY(!reserved.isEmpty());
        WordExportWorkspace::Reap(root);
        WordExportLease registration;
        QVERIFY(registration.acquire(QDir(reserved).filePath("late-registration.job"), true));
        registration.retire();
    }
    void deepWindowsTempUsesPrivateLocationAndKeepsOtherWindowsIndependent() {
#ifndef Q_OS_WIN
        QSKIP("Windows Edge profile path limit");
#else
        QTemporaryDir sandbox;
        QVERIFY(sandbox.isValid());
        QDir base(sandbox.path());
        QVERIFY(base.mkdir("home"));
        const QString local=base.filePath("home");
        for (int length : {152,165,175,200,236}) {
            const QString segment(length-base.absolutePath().size()-1, 's');
            QVERIFY(!segment.isEmpty() && base.mkdir(segment));
            const QString deep=base.filePath(segment);
            auto env=QProcessEnvironment::systemEnvironment();
            env.insert("TEMP",deep);env.insert("TMP",deep);
            env.insert("LOCALAPPDATA",local);env.insert("USERPROFILE",base.filePath("absent"));
            QProcess one,two;
            const QString output=base.filePath(QString("report-%1.docx").arg(length));
            one.setProcessEnvironment(env);
            one.start(QCoreApplication::applicationFilePath(),{"--test-publish-fixture",output});
            const QString second=base.filePath("concurrent.docx");
            if (length==200) {
                two.setProcessEnvironment(env);
                two.start(QCoreApplication::applicationFilePath(),{"--test-publish-fixture",second});
            }
            QVERIFY(one.waitForFinished(60000));
            QCOMPARE(one.exitCode(),0);
            QZipReader result(output);
            QVERIFY(result.fileData("word/document.xml").contains("PRIVATE-AMOUNT"));
            if (length==200) {
                QVERIFY(two.state()==QProcess::NotRunning || two.waitForFinished(60000));
                QCOMPARE(two.exitCode(),0);
                QZipReader parallel(second);
                QVERIFY(parallel.fileData("word/document.xml").contains("PRIVATE-AMOUNT"));
            }
            QVERIFY(QDir(deep).entryList({"caishui-export-*"},QDir::Dirs).isEmpty());
        }
        const QDir privateRoot(QDir(local).filePath(QStringLiteral("税参谋2.0-WordTemp")));
        QVERIFY(privateRoot.exists());
        QVERIFY(privateRoot.entryList({"caishui-export-*"},QDir::Dirs).isEmpty());
        QVERIFY(QDir(privateRoot.filePath(".scm-word-finished-v1")).entryList({"*.job"},QDir::Files).isEmpty());
#endif
    }
    void insecureFallbackIsPreservedAndReturnsOnlyStorageFailure() {
#ifndef Q_OS_WIN
        QSKIP("Windows ACLs");
#else
        QTemporaryDir sandbox;
        QVERIFY(sandbox.isValid());
        const QDir base(sandbox.path());
        const QString deep=base.filePath(QString(200-base.absolutePath().size()-1,'s'));
        QVERIFY(QDir().mkdir(deep));
        const QString existing=base.filePath(QStringLiteral("税参谋2.0-WordTemp"));
        QVERIFY(QDir().mkdir(existing)); // Inherited ACL, unrelated content.
        QFile keep(QDir(existing).filePath("preserve.txt"));
        QVERIFY(keep.open(QIODevice::WriteOnly));keep.write("intact");keep.close();
        auto env=QProcessEnvironment::systemEnvironment();
        env.insert("TEMP",deep);env.insert("TMP",deep);
        env.insert("LOCALAPPDATA",base.absolutePath());env.insert("USERPROFILE",base.filePath("absent"));
        const QString output=base.filePath("fail.docx");
        QProcess child;child.setProcessEnvironment(env);
        child.start(QCoreApplication::applicationFilePath(),{"--test-publish-fixture",output});
        QVERIFY(child.waitForFinished(10000));
        QCOMPARE(child.exitCode(),1);
        QVERIFY(!QFileInfo::exists(output));
        QVERIFY(keep.open(QIODevice::ReadOnly));QCOMPARE(keep.readAll(),QByteArray("intact"));
        QDir folder(base.filePath(QStringLiteral("税参谋2.0/日志/Word导出")));
        const auto files=folder.entryList({"*.log"},QDir::Files);
        QCOMPARE(files.size(),1);
        QFile log(folder.filePath(files.first()));QVERIFY(log.open(QIODevice::ReadOnly));
        auto row=QJsonDocument::fromJson(log.readAll()).object();
        QCOMPARE(row.keys(),QStringList({"elapsed_ms","error_code","stage"}));
        QCOMPARE(row.value("error_code").toString(),QString("storage"));
#endif
    }
    void windowsLongPathsSupportJobLeasesAndDiagnostics() {
#ifndef Q_OS_WIN
        QSKIP("Windows extended-length paths");
#else
        QTemporaryDir sandbox;
        QVERIFY(sandbox.isValid());
        const QDir parent(sandbox.path());
        const QString padding(qMax(1, 237 - parent.absolutePath().size()), 'p');
        QVERIFY(parent.mkdir(padding));
        const QString root = parent.filePath(padding);
        QString work;
        {
            WordExportWorkspace owner(root);
            QVERIFY(owner.isValid());
            work = owner.path();
            QVERIFY(work.size() > MAX_PATH);
            QFile scratch(QDir(work).filePath("anonymous.tmp"));
            QVERIFY(scratch.open(QIODevice::WriteOnly));
        }
        QVERIFY(!QFileInfo::exists(work));
        QProcess writer;
        auto environment = QProcessEnvironment::systemEnvironment();
        environment.insert("LOCALAPPDATA", root);
        writer.setProcessEnvironment(environment);
        writer.start(QCoreApplication::applicationFilePath(), {"--test-write-word-log", "0"});
        QVERIFY(writer.waitForFinished(15000));
        QCOMPARE(writer.exitCode(), 0);
        QDir folder(QDir(root).filePath(QStringLiteral("税参谋2.0/日志/Word导出")));
        const auto logs = folder.entryList({"*.log"}, QDir::Files);
        QCOMPARE(logs.size(), 1);
        QFile log(folder.filePath(logs.first()));
        QVERIFY(log.fileName().size() > MAX_PATH);
        QVERIFY(log.open(QIODevice::ReadOnly));
        QCOMPARE(log.readAll().trimmed().split('\n').size(), 1200);
#endif
    }
    void failedRemovalRestoresOnlyTheOriginalDirectory() {
        QTemporaryDir root;
        const QString name = "caishui-export-00000000000000000000000000000000-foobar";
        QDir temp(root.path());
        QVERIFY(temp.mkdir(name));
        QDir directory(temp.filePath(name));
        const QString marker = directory.filePath(".scm-word-owner");
        WordExportWorkspace::DirectoryIdentity original(directory.path(), true);
        QVERIFY(original.valid);
        // The first rmdir lost a race to a late file after removing the old marker.
        QFile late(directory.filePath("late.tmp"));
        QVERIFY(late.open(QIODevice::WriteOnly));
        late.close();
        QVERIFY(WordExportWorkspace::restoreOwner(directory, name, original));
        QVERIFY(WordExportWorkspace::IsManaged(directory));
        QVERIFY(temp.rename(name, "first-incarnation"));
        QVERIFY(temp.mkdir(name));
        QVERIFY(!WordExportWorkspace::restoreOwner(directory, name, original));
        QVERIFY(!QFileInfo::exists(marker));
    }
    void killedOwnerIsReclaimedAndAnotherLiveProcessIsPreserved() {
        QTemporaryDir root;
        QVERIFY(root.isValid());
        const QDir temp(root.path());
        QProcess killed, alive;
        auto start = [&](QProcess& process) {
            process.start(QCoreApplication::applicationFilePath(), {"--test-own-word-dir", root.path()});
            if (!process.waitForStarted() || !process.waitForReadyRead()) return QString();
            return QString::fromLatin1(process.readLine().trimmed());
        };
        const QString firstName = start(killed);
        const QString secondName = start(alive);
        QVERIFY(!firstName.isEmpty() && !secondName.isEmpty() && firstName != secondName);
        const QString first = temp.filePath(firstName);
        const QString second = temp.filePath(secondName);
        const auto holdsInput = [](const QString& path) { return QFileInfo::exists(QDir(path).filePath("input.u16")); };
        QVERIFY(holdsInput(first) && holdsInput(second));
        WordExportWorkspace::Reap(temp);
        QVERIFY(holdsInput(first) && holdsInput(second));
        killed.kill();
        QVERIFY(killed.waitForFinished(5000));
        QVERIFY(holdsInput(first));
        { WordExportWorkspace next(root.path()); QVERIFY(next.isValid()); }
        QVERIFY(!QFileInfo::exists(first));
        QVERIFY(holdsInput(second));
        QCOMPARE(alive.state(), QProcess::Running);
        alive.write("\n");
        alive.closeWriteChannel();
        QVERIFY(alive.waitForFinished(5000));
        QCOMPARE(alive.exitCode(), 0);
        QVERIFY(!QFileInfo::exists(second));
    }
    void cleanupDoesNotTraverseWindowsJunctions(){
#ifndef Q_OS_WIN
        QSKIP("Windows NTFS junction");
#else
        QTemporaryDir root,outside;QVERIFY(root.isValid()&&outside.isValid());
        QFile sentinel(outside.filePath("preserve.txt"));QVERIFY(sentinel.open(QIODevice::WriteOnly));sentinel.write("outside");sentinel.close();
        QString jobPath;
        {
            WordExportWorkspace job(root.path());QVERIFY(job.isValid());jobPath=job.path();
            const QString link=QDir(jobPath).filePath("junction");
            QCOMPARE(QProcess::execute(QStringLiteral("cmd.exe"),{"/D","/C","mklink","/J",QDir::toNativeSeparators(link),QDir::toNativeSeparators(outside.path())}),0);
        }
        QVERIFY(!QFileInfo::exists(jobPath));QVERIFY(sentinel.exists());
#endif
    }
    void cleanupPreservesReadOnlyFilesOutsideItsOwnWorkspace() {
#ifndef Q_OS_WIN
        QSKIP("Windows NTFS read-only hard links");
#else
        QTemporaryDir root, outside;
        QVERIFY(root.isValid() && outside.isValid());
        QFile shared(outside.filePath("read-only.txt"));
        QVERIFY(shared.open(QIODevice::WriteOnly));
        shared.write("outside");
        shared.close();
        const QString external = shared.fileName();
        const auto nativeExternal = reinterpret_cast<LPCWSTR>(external.utf16());
        QString retired;
        {
            WordExportWorkspace job(root.path());
            QVERIFY(job.isValid());
            retired = job.path();
            QFile privateFile(QDir(retired).filePath("private-readonly.dat"));
            QVERIFY(privateFile.open(QIODevice::WriteOnly));
            privateFile.close();
            const QString privatePath = privateFile.fileName();
            QVERIFY(SetFileAttributesW(reinterpret_cast<LPCWSTR>(privatePath.utf16()), FILE_ATTRIBUTE_READONLY));
            const QString alias = QDir(retired).filePath("linked.txt");
            QVERIFY(CreateHardLinkW(reinterpret_cast<LPCWSTR>(alias.utf16()), nativeExternal, nullptr));
            QVERIFY(SetFileAttributesW(nativeExternal, FILE_ATTRIBUTE_READONLY));
        }
        const DWORD attributes = GetFileAttributesW(nativeExternal);
        QVERIFY(attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_READONLY));
        QVERIFY(!QFileInfo::exists(QDir(retired).filePath("private-readonly.dat")));
        QVERIFY(SetFileAttributesW(nativeExternal, FILE_ATTRIBUTE_NORMAL));
        WordExportWorkspace::Reap(QDir(root.path()));
        QVERIFY(!QFileInfo::exists(retired));
        QVERIFY(shared.open(QIODevice::ReadOnly));
        QCOMPARE(shared.readAll(), QByteArray("outside"));
#endif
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
    void simultaneousWindowsKeepEveryDiagnosticLine(){
        QTemporaryDir output;QVERIFY(output.isValid());
        auto env=QProcessEnvironment::systemEnvironment();env.insert("LOCALAPPDATA",output.path());
        QProcess processes[4];
        for(int i=0;i<4;++i){
            processes[i].setProcessEnvironment(env);
            processes[i].start(QCoreApplication::applicationFilePath(),{"--test-write-word-log",QString::number(i)});
            QVERIFY(processes[i].waitForStarted());
        }
        for(auto& p:processes){QVERIFY(p.waitForFinished());QCOMPARE(p.exitCode(),0);}
        const QString folder=output.filePath(QStringLiteral("税参谋2.0/日志/Word导出"));
        QFile f(QDir(folder).filePath(QDate::currentDate().toString("yyyy-MM-dd")+".log"));
        QVERIFY(f.open(QIODevice::ReadOnly));QSet<int> ids;QSet<QString> codes;int count=0;
        while(!f.atEnd()){
            const auto row=QJsonDocument::fromJson(f.readLine()).object();
            QCOMPARE(row.keys(),QStringList({"elapsed_ms","error_code","stage"}));
            const auto code=row["error_code"].toString();
            QVERIFY(QRegularExpression("^[a-z0-9_]+$").match(code).hasMatch());
            codes.insert(code);ids.insert(row["elapsed_ms"].toInt(-1));++count;
        }
        QCOMPARE(count,4800);QCOMPARE(ids.size(),4800);
        QCOMPARE(codes.size(),int(WordExportDiagnostics::Count));
    }
    void workerCrashLeavesMainAliveAndDirectoryUnpublished(){
        qputenv("CASE_WORKER_FAULT","crash");
        QVERIFY(!IntegratedWordRenderer::Publish(html(),nullptr,destination,[]{return true;},[]{return true;}));
        QVERIFY(!QFileInfo::exists(destination));
        QCOMPARE(lastLog()["error_code"].toString(),QString("worker_exit"));
    }
    void malformedTemplateStopsBeforePackaging(){
        auto input=html();input.replace("class='cover-foot'","class='missing'");
        QVERIFY(!IntegratedWordRenderer::Publish(input,nullptr,destination,[]{return true;},[]{return true;}));
        QCOMPARE(lastLog()["stage"].toString(),QString("render"));
        QCOMPARE(lastLog()["error_code"].toString(),QString("template_missing"));
        QVERIFY(!QFileInfo::exists(destination));
        input=html();
        input.replace("</main>",QString("<section class='chapter'></section>").repeated(9)+"</main>");
        QVERIFY(!IntegratedWordRenderer::Publish(input,nullptr,destination,[]{return true;},[]{return true;}));
        QCOMPARE(lastLog()["stage"].toString(),QString("render"));
        QCOMPARE(lastLog()["error_code"].toString(),QString("section_limit"));
        QVERIFY(!QFileInfo::exists(destination));
    }
    void packageErrorsAreBoundToTheWorkerStage_data(){
        using namespace WordExportDiagnostics;
        QTest::addColumn<QByteArray>("tag");
        QTest::addColumn<int>("status");
        QTest::addColumn<QString>("expected");
        QTest::newRow("text")<<QByteArray("RP")<<int(TextInvalid)<<QString("text_invalid");
        QTest::newRow("xml create")<<QByteArray("RP")<<int(XmlCreate)<<QString("xml_create");
        QTest::newRow("zip check")<<QByteArray("RP")<<int(ZipVerify)<<QString("zip_verify");
        QTest::newRow("access")<<QByteArray("RP")<<int(PackageDenied)<<QString("package_access_denied");
        QTest::newRow("cover text")<<QByteArray("RP")<<int(CoverTextInvalid)<<QString("cover_text_invalid");
        QTest::newRow("context text")<<QByteArray("RP")<<int(ContextTextInvalid)<<QString("context_text_invalid");
        QTest::newRow("missing package marker")<<QByteArray("R")<<int(TextInvalid)<<QString("worker_exit");
        QTest::newRow("invalid code")<<QByteArray("RP")<<99<<QString("worker_exit");
    }
    void packageErrorsAreBoundToTheWorkerStage(){
        QFETCH(QByteArray,tag);QFETCH(int,status);QFETCH(QString,expected);
        qputenv("CASE_WORKER_FAULT","package-error-"+tag+'E'+QByteArray::number(status));
        int commits=0,rechecks=0;
        QVERIFY(!IntegratedWordRenderer::Publish(html(),nullptr,destination,[]{return true;},
                 [&]{++rechecks;return true;},[&](ReportInvoiceOutput&,const QDir*){++commits;return true;}));
        QCOMPARE(commits,0);QCOMPARE(rechecks,0);
        QCOMPARE(lastLog()["error_code"].toString(),expected);
        QVERIFY(!QFileInfo::exists(destination));
    }
    void retryDifferentPrivateRootOnlyBeforeSavingDetails(){
#ifdef Q_OS_WIN
        qputenv("CASE_WORKER_FAULT","retry-root");
        int preparations=0,checks=0;
        const bool ok=IntegratedWordRenderer::Publish(html(),nullptr,destination,[]{return true;},
            [&]{++checks;return true;},[&](ReportInvoiceOutput&,const QDir*){++preparations;return true;});
        QVERIFY2(ok,qPrintable(QString::fromUtf8(QJsonDocument(lastLog()).toJson())));
        QVERIFY(checks>=2);
        QCOMPARE(preparations,1);
        QZipReader zip(destination);QVERIFY(zip.fileData("word/document.xml").contains("PRIVATE-AMOUNT"));
        zip.close();QVERIFY(QFile::remove(destination));
        checks=0;preparations=0;
        QVERIFY(!IntegratedWordRenderer::Publish(html(),nullptr,destination,[]{return true;},
            [&]{++checks;return false;},[&](ReportInvoiceOutput&,const QDir*){++preparations;return true;}));
        QCOMPARE(checks,1);QCOMPARE(preparations,0);
        QVERIFY(!QFileInfo::exists(destination));
        QCOMPARE(lastLog()["error_code"].toString(),QString("cancelled"));
#else
        QSKIP("Windows private root fallback");
#endif
    }
    void failureRequiresMatchingWorkerReceipt_data(){
        QTest::addColumn<QByteArray>("returned");
        QTest::addColumn<QString>("expected");
        QTest::newRow("native abort overlaps browser code") << QByteArray("R") << QString("worker_exit");
        QTest::newRow("missing early browser receipt") << QByteArray("") << QString("worker_exit");
        QTest::newRow("confirmed unavailable browser") << QByteArray("E3\n") << QString("browser");
        QTest::newRow("browser already rendering") << QByteArray("RE3\n") << QString("worker_exit");
        QTest::newRow("mismatched error and exit") << QByteArray("RE10\n") << QString("worker_exit");
        QTest::newRow("invalid error") << QByteArray("RE99\n") << QString("worker_exit");
    }
    void failureRequiresMatchingWorkerReceipt(){
        QFETCH(QByteArray,returned);QFETCH(QString,expected);
        qputenv("CASE_WORKER_FAULT","exit-receipt-"+returned.toHex());
        QVERIFY(!IntegratedWordRenderer::Publish(html(),nullptr,destination,[]{return true;},[]{return true;}));
        QCOMPARE(lastLog()["error_code"].toString(),expected);
        QVERIFY(!QFileInfo::exists(destination));
    }
    void oversizedControlStopsWorkerAndItsChild(){
#ifdef Q_OS_WIN
        const auto marker=QDir(privateRoot.path()).filePath("noisy-child-ids");
        qputenv("CASE_WORKER_FAULT","noisy-tree");
        qputenv("CASE_WORD_CHILD_IDS",marker.toLocal8Bit());
        const QDir temporary=QDir::temp();
        const auto previous=temporary.entryList({"caishui-export-*"},QDir::Dirs);
        QVERIFY(!IntegratedWordRenderer::Publish(html(),nullptr,destination,[]{return true;},[]{return true;}));
        QCOMPARE(lastLog()["error_code"].toString(),QString("receipt_invalid"));
        QFile ids(marker);QVERIFY(ids.open(QIODevice::ReadOnly));
        const auto processes=ids.readAll().trimmed().split(' ');QCOMPARE(processes.size(),2);
        for(const auto& id:processes){
            const DWORD pid=id.toUInt();QVERIFY(pid>0);
            HANDLE child=OpenProcess(SYNCHRONIZE,FALSE,pid);
            if(child){const DWORD ended=WaitForSingleObject(child,2000);CloseHandle(child);QCOMPARE(ended,DWORD(WAIT_OBJECT_0));}
            else QCOMPARE(GetLastError(),DWORD(ERROR_INVALID_PARAMETER));
        }
        QVERIFY(!QFileInfo::exists(destination));
        QCOMPARE(temporary.entryList({"caishui-export-*"},QDir::Dirs),previous);
        qunsetenv("CASE_WORD_CHILD_IDS");
#else
        QSKIP("Windows job-object lifetime");
#endif
    }
    void shortReadLockBetweenWorkerAndPublisher_data(){
        QTest::addColumn<int>("holdMs");
        QTest::newRow("brief scan") << 600;
        QTest::newRow("several seconds") << 2600;
    }
    void shortReadLockBetweenWorkerAndPublisher(){
#ifdef Q_OS_WIN
        QFETCH(int,holdMs);
        const QString marker=QDir(privateRoot.path()).filePath("ready-path-"+QString::number(holdMs));
        qputenv("CASE_WORD_READY_PATH",QFile::encodeName(marker));
        qputenv("CASE_WORKER_FAULT","receipt-held");
        HANDLE peer=INVALID_HANDLE_VALUE;
        bool acquired=false;
        QElapsedTimer held;
        const bool saved=publishFixture(destination,[&]{
            if(acquired){
                if(peer!=INVALID_HANDLE_VALUE && held.elapsed()>=holdMs){
                    CloseHandle(peer);peer=INVALID_HANDLE_VALUE;
                }
            }else{
                QFile notification(marker);
                if(notification.open(QIODevice::ReadOnly)){
                    const QString path=WordExportWindowsPath(QString::fromUtf8(notification.readAll()));
                    peer=CreateFileW(reinterpret_cast<LPCWSTR>(path.utf16()),GENERIC_READ,0,
                                     nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
                    if(peer!=INVALID_HANDLE_VALUE){
                        acquired=true;held.start();
                        QFile ack(marker+".locked");if(!ack.open(QIODevice::WriteOnly))return false;
                    }
                }
            }
            return true;
        });
        if(peer!=INVALID_HANDLE_VALUE)CloseHandle(peer);
        qunsetenv("CASE_WORD_READY_PATH");
        QVERIFY(acquired);QVERIFY(saved);
        QFile doc(destination);QVERIFY(doc.open(QIODevice::ReadOnly));
        QCOMPARE(doc.readAll(),QByteArray(800000,'a'));
#else
        QSKIP("Windows sharing modes");
#endif
    }
    void persistentPrivateHandoffRetriesOnce_data(){
        QTest::addColumn<bool>("lockSecond");
        QTest::addColumn<bool>("stillAuthorized");
        QTest::newRow("fresh job can save") << false << true;
        QTest::newRow("second job also locked") << true << true;
        QTest::newRow("authorization changed") << false << false;
    }
    void persistentPrivateHandoffRetriesOnce(){
#ifdef Q_OS_WIN
        QFETCH(bool,lockSecond);
        QFETCH(bool,stillAuthorized);
        QTemporaryDir testCase(privateRoot.filePath("locks-XXXXXX"));QVERIFY(testCase.isValid());
        const QString marker=testCase.filePath("ready");
        qputenv("CASE_WORD_READY_PATH",QFile::encodeName(marker));
        qputenv("CASE_WORKER_FAULT","receipt-held-separate");
        QStringList observed;
        QList<HANDLE> locks;
        bool notified=true;
        auto active=[&]{
            QFile note(marker);
            if(!note.open(QIODevice::ReadOnly))return true;
            const QString path=QString::fromUtf8(note.readAll());
            if(path.isEmpty() || observed.contains(path))return true;
            if(observed.isEmpty() || lockSecond){
                auto native=WordExportWindowsPath(path);
                HANDLE h=CreateFileW(reinterpret_cast<LPCWSTR>(native.utf16()),GENERIC_READ,0,
                                     nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
                if(h==INVALID_HANDLE_VALUE)return true;
                locks.append(h);
            }
            observed.append(path);
            QFile ack(QFileInfo(path).dir().filePath("test-locked"));
            notified=ack.open(QIODevice::WriteOnly);
            return notified;
        };
        const bool saved=IntegratedWordRenderer::Publish(html(),nullptr,destination,active,[&]{return stillAuthorized;});
        for(HANDLE h:locks)CloseHandle(h);
        qunsetenv("CASE_WORD_READY_PATH");
        QVERIFY(notified);
        QCOMPARE(observed.size(),stillAuthorized?2:1);
        QCOMPARE(saved,stillAuthorized && !lockSecond);
        QCOMPARE(QFileInfo::exists(destination),saved);
        QCOMPARE(lastLog()["error_code"].toString(),saved?QString("ok"):
                stillAuthorized?QString("win32_sharing_32"):QString("cancelled"));
        if(saved){
            QFile report(destination);QVERIFY(report.open(QIODevice::ReadOnly));
            QCOMPARE(report.readAll(),QByteArray(800000,'a'));
        }
#else
        QSKIP("Windows sharing modes");
#endif
    }
    void unusableShortTempUsesPrivateWorkspace(){
#ifdef Q_OS_WIN
        QTemporaryDir sandbox;QVERIFY(sandbox.isValid());
        QDir root(sandbox.path());
        const auto bad=root.filePath("file-in-place-of-temp");
        QFile keep(bad);QVERIFY(keep.open(QIODevice::WriteOnly));keep.write("keep");keep.close();
        auto env=QProcessEnvironment::systemEnvironment();
        env.insert("TEMP",bad);env.insert("TMP",bad);env.insert("LOCALAPPDATA",root.path());env.insert("USERPROFILE",root.path());
        QProcess child;child.setProcessEnvironment(env);
        const QString dest=root.filePath("saved.docx");
        child.start(QCoreApplication::applicationFilePath(),{"--test-publish-fixture",dest});
        QVERIFY(child.waitForFinished(60000));QCOMPARE(child.exitCode(),0);
        QZipReader zip(dest);QVERIFY(zip.fileData("word/document.xml").contains("PRIVATE-AMOUNT"));
        QVERIFY(keep.open(QIODevice::ReadOnly));QCOMPARE(keep.readAll(),QByteArray("keep"));
#else
        QSKIP("Windows TEMP fallback");
#endif
    }
    void staleEdgeDoesNotHideSupportedInstall(){
#ifdef Q_OS_WIN
        QString valid,path,error;QJsonObject expected,found;
        QVERIFY(IntegratedWordRenderer::Browser(valid,expected,error));
        const QString stale=QCoreApplication::applicationFilePath();
        QVERIFY(!IntegratedWordRenderer::FindBrowser({stale},path,found,error));
        QVERIFY(path.isEmpty() && found.isEmpty() && !error.isEmpty());
        QVERIFY(IntegratedWordRenderer::FindBrowser({stale,valid},path,found,error));
        QCOMPARE(path,valid);QCOMPARE(found,expected);QVERIFY(error.isEmpty());
#else
        QSKIP("Windows Edge version resources");
#endif
    }
    void windowsSharingRetryIsBoundedAndCancellable(){
#ifdef Q_OS_WIN
        const QString path=WordExportWindowsPath(QDir(privateRoot.path()).filePath("scan-fixture"));
        const auto native=reinterpret_cast<LPCWSTR>(path.utf16());
        HANDLE peer=CreateFileW(native,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
        QVERIFY(peer!=INVALID_HANDLE_VALUE);
        auto openRead=[&]{
            const HANDLE h=CreateFileW(native,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
            if(h==INVALID_HANDLE_VALUE)return false;
            CloseHandle(h);return true;
        };
        QElapsedTimer timer;timer.start();
        QCOMPARE(WordPackagePublish::RetrySharing([&]{return timer.elapsed()<120;},openRead),WordExportDiagnostics::Cancelled);
        QVERIFY(timer.elapsed()<700);
        timer.restart();
        QCOMPARE(WordPackagePublish::RetrySharing([]{return true;},openRead),WordExportDiagnostics::SharingViolation);
        QVERIFY(timer.elapsed()>=1200&&timer.elapsed()<3000);
        timer.restart();
        QCOMPARE(WordPackagePublish::RetrySharing([&]{
            if(peer!=INVALID_HANDLE_VALUE&&timer.elapsed()>120){CloseHandle(peer);peer=INVALID_HANDLE_VALUE;}
            return true;
        },openRead),WordExportDiagnostics::Ok);
        QVERIFY(timer.elapsed()>=120&&timer.elapsed()<1000);
#else
        QSKIP("Windows sharing modes");
#endif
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
    void changedVerifiedWorkerFileCannotPublish_data(){
        QTest::addColumn<QByteArray>("fault");
        QTest::newRow("truncated with nonempty last chunk") << QByteArray("short");
        QTest::newRow("extra bytes") << QByteArray("growth");
        QTest::newRow("same-size changed byte") << QByteArray("replaced");
        QTest::newRow("missing receipt") << QByteArray("missing");
    }
    void changedVerifiedWorkerFileCannotPublish(){
        QFETCH(QByteArray,fault);
        qputenv("CASE_WORKER_FAULT","receipt-"+fault);
        QVERIFY(!IntegratedWordRenderer::Publish(html(),nullptr,destination,[]{return true;},[]{return true;}));
        QVERIFY(!QFileInfo::exists(destination));
        QCOMPARE(lastLog()["error_code"].toString(),fault=="missing"?QString("receipt_invalid"):QString("invalid_package"));
        QFile original(destination);
        QVERIFY(original.open(QIODevice::WriteOnly));
        original.write("original");original.close();
        QVERIFY(!IntegratedWordRenderer::Publish(html(),nullptr,destination,[]{return true;},[]{return true;}));
        QVERIFY(original.open(QIODevice::ReadOnly));
        QCOMPARE(original.readAll(),QByteArray("original"));
    }
    void interruptedDetailCommit_data(){
        QTest::addColumn<QString>("mode");
        for(auto test:{"copying","pending","locked","replaced","edited","committed"})
            QTest::newRow(test)<<QString::fromLatin1(test);
    }
    void interruptedDetailCommit(){
#ifdef Q_OS_WIN
        QFETCH(QString,mode);
        QTemporaryDir sandbox;QVERIFY(sandbox.isValid());
        const QDir dir(sandbox.path());QVERIFY(dir.mkdir("temp"));
        const auto app=QCoreApplication::applicationFilePath(),doc=dir.filePath("report.docx");
        const auto detail=dir.filePath(QStringLiteral("发票明细_0123456789012345_1.xlsx"));
        QFile input(dir.filePath("input.xlsx"));QVERIFY(input.open(QIODevice::WriteOnly));
        QCOMPARE(input.write("original"),qint64(8));input.close();
        auto env=QProcessEnvironment::systemEnvironment();
        env.insert("TEMP",dir.filePath("temp"));env.insert("TMP",dir.filePath("temp"));
        env.insert("CASE_WORKER_FAULT","receipt-valid");
        if(mode=="copying")env.insert("CASE_STOP_DETAIL_COPY","1");
        QProcess child;child.setProcessEnvironment(env);child.start(app,{"--test-pause-details",doc});
        QVERIFY(child.waitForReadyRead(15000));const auto state=child.readLine().trimmed();
        child.kill();QVERIFY(child.waitForFinished(10000));
        QCOMPARE(state,QByteArray(mode=="copying"?"copying":"ready"));
        QCOMPARE(QFileInfo::exists(detail),mode!="copying");
        QVERIFY(dir.entryList({".invoice-*"},QDir::Files|QDir::Hidden).isEmpty());
        const auto stages=dir.entryList({".word-publish-*"},QDir::Dirs|QDir::Hidden);
        QCOMPARE(stages.size(),1);
        const auto stage=dir.filePath(stages.first());
        const auto part=QDir(stage).filePath("report.part");QVERIFY(QFileInfo::exists(part));
        if(mode=="committed")QVERIFY(QFile::rename(part,doc));
        if(mode=="replaced")QVERIFY(QFile::rename(detail,detail+".old"));
        QFile item(detail);
        if(mode=="replaced"||mode=="edited"){
            QVERIFY(item.open(QIODevice::WriteOnly));
            QCOMPARE(item.write(mode=="edited"?"modified":"original"),qint64(8));
            item.close();
        }
        auto recover=[&]{
            QProcess next;next.setProcessEnvironment(env);next.start(app,{"--test-startup-recovery"});
            return next.waitForFinished(15000)&&next.exitCode()==0;
        };
        if(mode=="locked"){
            const auto name=WordExportWindowsPath(detail);
            HANDLE lock=CreateFileW(reinterpret_cast<LPCWSTR>(name.utf16()),GENERIC_READ,0,nullptr,OPEN_EXISTING,0,nullptr);
            QVERIFY(lock!=INVALID_HANDLE_VALUE);
            const bool pass=recover()&&QFileInfo::exists(part)&&QFileInfo::exists(detail);
            CloseHandle(lock);QVERIFY(pass);
        }
        QVERIFY(recover());QVERIFY(!QFileInfo::exists(stage));
        QCOMPARE(QFileInfo::exists(doc),mode=="committed");
        if(mode=="copying"||mode=="pending"||mode=="locked"){QVERIFY(!QFileInfo::exists(detail));}
        else{QVERIFY(item.open(QIODevice::ReadOnly));QCOMPARE(item.readAll(),QByteArray(mode=="edited"?"modified":"original"));}
        QVERIFY(input.open(QIODevice::ReadOnly));QCOMPARE(input.readAll(),QByteArray("original"));
#else
        QSKIP("Windows recovery");
#endif
    }
    void stoppedPublisherRecovery_data() {
        QTest::addColumn<QString>("mode");
        for(const char* name:{"ordinary","replaced-part","replaced-folder","extra-file","offline","locked","shared-delete"})
            QTest::newRow(name)<<QString::fromLatin1(name);
    }
    void stoppedPublisherRecovery() {
#ifndef Q_OS_WIN
        QSKIP("Windows owned-file and process-lease recovery");
#else
        QFETCH(QString,mode);
        QTemporaryDir sandbox;
        QVERIFY(sandbox.isValid());
        QDir root(sandbox.path());
        for(const char* name:{"temp","one","two"}) QVERIFY(root.mkdir(name));
        const auto ordinary=root.filePath("one");
        const auto concurrent=root.filePath("two");
        const auto result=QDir(ordinary).filePath("final.docx");
        QFile original(result);QVERIFY(original.open(QIODevice::WriteOnly));original.write("existing");original.close();
        auto env=QProcessEnvironment::systemEnvironment();
        env.insert("TEMP",root.filePath("temp"));env.insert("TMP",root.filePath("temp"));
        env.insert("CASE_WORKER_FAULT","receipt-valid");
        const QString app=QCoreApplication::applicationFilePath();
        auto paused=[&](QProcess& child,const QString& dest) {
            child.setProcessEnvironment(env);
            child.start(app,{"--test-pause-copy",dest});
            if(!child.waitForReadyRead(12000)) return QString();
            return QString::fromUtf8(child.readLine().trimmed());
        };
        QProcess first,other;
        const QString lost=paused(first,result);
        const QString living=paused(other,QDir(concurrent).filePath("other.docx"));
        QVERIFY(!lost.isEmpty()&&!living.isEmpty());
        const auto part=QDir(lost).filePath("report.part");
        const auto livePart=QDir(living).filePath("report.part");
        QVERIFY(QFileInfo(part).size()>0 && QFileInfo(livePart).size()>0);
        first.kill();QVERIFY(first.waitForFinished(10000));
        auto recover=[&] {
            QProcess p;p.setProcessEnvironment(env);p.start(app,{"--test-startup-recovery"});
            return p.waitForFinished(15000) && p.exitCode()==0;
        };
        QFile replacement(part);
        if(mode=="replaced-part") QVERIFY(QFile::rename(part,part+".retired"));
        if(mode=="replaced-folder") {
            QVERIFY(QDir().rename(lost,lost+".retired"));
            QVERIFY(QDir().mkdir(lost));
        }
        if(mode.startsWith("replaced-")) {
            QVERIFY(replacement.open(QIODevice::WriteOnly));replacement.write("unknown");replacement.close();
        }
        QFile extra(QDir(lost).filePath("unknown"));
        if(mode=="extra-file") { QVERIFY(extra.open(QIODevice::WriteOnly));extra.write("preserve");extra.close(); }
        HANDLE held=INVALID_HANDLE_VALUE;
        if(mode=="locked" || mode=="shared-delete"){
            const DWORD sharing=mode=="shared-delete"?FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE:0;
            held=CreateFileW(reinterpret_cast<LPCWSTR>(WordExportWindowsPath(part).utf16()),GENERIC_READ,sharing,
                             nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
            QVERIFY(held!=INVALID_HANDLE_VALUE);
        }
        if(mode=="offline") QVERIFY(QDir().rename(ordinary,ordinary+".offline"));
        QVERIFY(recover());
        if(mode=="offline"||mode=="locked"||mode=="shared-delete"){
            const auto privateDirs=QDir(root.filePath("temp")).entryInfoList({"caishui-export-*"},QDir::Dirs);
            QCOMPARE(privateDirs.size(),2);
            for(const auto& entry:privateDirs) {
                QDir pending(entry.absoluteFilePath());
                if(entry.fileName().mid(15,32)==QFileInfo(lost).fileName().mid(14,32)) {
                    QVERIFY(!pending.exists("input.u16"));QVERIFY(!pending.exists("ready.docx"));
                    QVERIFY(pending.exists(WordPublishRecovery::RecordName()));
                }
            }
            if(mode=="offline")QVERIFY(QDir().rename(ordinary+".offline",ordinary));else CloseHandle(held);
            QVERIFY(recover());
        }
        QVERIFY(other.state()==QProcess::Running && QFileInfo(livePart).size()>0);
        QVERIFY(original.open(QIODevice::ReadOnly));QCOMPARE(original.readAll(),QByteArray("existing"));original.close();
        if(mode.startsWith("replaced-")){
            QVERIFY(replacement.open(QIODevice::ReadOnly));QCOMPARE(replacement.readAll(),QByteArray("unknown"));
        }else if(mode=="extra-file"){
            QVERIFY(!QFileInfo::exists(part));QVERIFY(extra.open(QIODevice::ReadOnly));QCOMPARE(extra.readAll(),QByteArray("preserve"));
        }else QVERIFY(!QFileInfo::exists(lost));
        other.kill();QVERIFY(other.waitForFinished(10000));QVERIFY(recover());
        QVERIFY(!QFileInfo::exists(living));
        QCOMPARE(QDir(root.filePath("temp/.scm-word-finished-v1")).entryList({"*.job"},QDir::Files).size(),0);
#endif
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
    if(app.arguments().mid(1)==QStringList{"--word-export-session"}){
        QFile marker(QString::fromLocal8Bit(qgetenv("CASE_WORD_SESSION_MARKER")));
        if(marker.open(QIODevice::WriteOnly))marker.write("started");
        return 1;
    }
    if(argc==2&&app.arguments().at(1)=="--idle-word-test-child"){QThread::sleep(30);return 0;}
    if(argc==2 && app.arguments().at(1)=="--test-startup-recovery"){
        IntegratedWordRenderer::QueueRecovery();
        return QThreadPool::globalInstance()->waitForDone(20000)?0:1;
    }
    if(argc==3&&app.arguments().at(1)=="--test-pause-details"){
        WordExportWorkerTest fixture;
        return fixture.pauseWithDetails(app.arguments().at(2))?0:1;
    }
    if(argc==3 && app.arguments().at(1)=="--test-pause-copy"){
        const QString dest=app.arguments().at(2);
        WordExportWorkerTest fixture;
        return fixture.publishFixture(dest,[&] {
            const QDir output=QFileInfo(dest).absoluteDir();
            for(const auto& dir:output.entryInfoList({".word-publish-*"},QDir::Dirs|QDir::Hidden)){
                if(QFileInfo(QDir(dir.absoluteFilePath()).filePath("report.part")).size()>0){
                    std::puts(dir.absoluteFilePath().toUtf8().constData());std::fflush(stdout);
                    QThread::sleep(60);return false;
                }
            }
            return true;
        })?0:1;
    }
    if (argc==3 && app.arguments().at(1)=="--test-publish-fixture") {
        WordExportWorkerTest fixture;
        return fixture.publishFixture(app.arguments().at(2)) ? 0 : 1;
    }
    if (argc == 3 && app.arguments().at(1) == "--test-own-word-dir") {
        WordExportWorkspace owner(app.arguments().at(2));
        if (!owner.isValid()) return 1;
        QFile input(QDir(owner.path()).filePath("input.u16"));
        if (!input.open(QIODevice::WriteOnly) || input.write("anonymous fixture") <= 0) return 2;
        input.close();
        const QByteArray name = QDir(owner.path()).dirName().toLatin1();
        std::puts(name.constData());
        std::fflush(stdout);
        std::getchar();
        return 0;
    }
    if(argc==3&&app.arguments().at(1)=="--test-write-word-log"){
        struct LogThread : QThread {
            int first=0;
            void run() override {
                for(int i=0;i<300;++i)WordExportDiagnostics::Record(
                    WordExportDiagnostics::Stage(1+i%5),first+i,
                    WordExportDiagnostics::Error(i%int(WordExportDiagnostics::Count)));
            }
        } writers[4];
        for(int i=0;i<4;++i){writers[i].first=(app.arguments().at(2).toInt()*4+i)*300;writers[i].start();}
        for(auto& w:writers)w.wait();
        return 0;
    }
    if(IntegratedWordRenderer::IsWorker(argc,argv)){
        const QByteArray fault=qgetenv("CASE_WORKER_FAULT");
        if(fault.startsWith("package-error-") || (fault=="retry-root"&&!QDir::tempPath().endsWith("WordTemp"))){
            QFile input;if(!input.open(stdin,QIODevice::ReadOnly)||input.readLine().isEmpty())return 1;
            const QByteArray receipt=fault=="retry-root"?QByteArray("RPE")+QByteArray::number(WordExportDiagnostics::PackageSharing)
                                                        :fault.mid(sizeof("package-error-")-1);
            std::fprintf(stdout,"%s\n",receipt.constData());std::fflush(stdout);
            return receipt.mid(receipt.indexOf('E')+1).toInt();
        }
        if(fault=="noisy-tree"){
            QFile input;if(!input.open(stdin,QIODevice::ReadOnly)||input.readLine().isEmpty())return 1;
            QProcess child;child.start(app.applicationFilePath(),{"--idle-word-test-child"});
            if(!child.waitForStarted())return 1;
            QFile marker(QString::fromLocal8Bit(qgetenv("CASE_WORD_CHILD_IDS")));
            if(!marker.open(QIODevice::WriteOnly))return 1;
            marker.write(QByteArray::number(app.applicationPid())+' '+QByteArray::number(child.processId()));
            marker.close();
            const QByteArray extra(300,'?');std::fwrite(extra.constData(),1,extra.size(),stdout);std::fflush(stdout);
            QThread::sleep(30);return 0;
        }
        if(fault.startsWith("exit-receipt-")){
            QFile input;if(!input.open(stdin,QIODevice::ReadOnly)||input.readLine().isEmpty())return 1;
            const QByteArray response=QByteArray::fromHex(fault.mid(sizeof("exit-receipt-")-1));
            std::fwrite(response.constData(),1,response.size(),stdout);std::fflush(stdout);
            return 3;
        }
        if(fault.startsWith("receipt-")){
            QFile input;if(!input.open(stdin,QIODevice::ReadOnly))return 1;
            const QString job=QString::fromLatin1(input.readLine().trimmed());
            QByteArray bytes(800000,'a');
            const QByteArray hash=QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex();
            const QByteArray proof="RP!"+QByteArray::number(bytes.size())+':'+hash+'\n';
            if(fault=="receipt-short")bytes.resize(262144+17);
            if(fault=="receipt-growth")bytes+="extra";
            if(fault=="receipt-replaced")bytes[500000]='b';
            QFile file(QDir::temp().filePath(job+"/ready.docx"));
            if(!file.open(QIODevice::WriteOnly)||file.write(bytes)!=bytes.size())return 1;
            file.close();
            if(fault=="receipt-held" || fault=="receipt-held-separate"){
                const QString marker=QFile::decodeName(qgetenv("CASE_WORD_READY_PATH"));
                QSaveFile signal(marker);
                if(!signal.open(QIODevice::WriteOnly)||signal.write(file.fileName().toUtf8())<=0||!signal.commit())return 1;
                QElapsedTimer wait;wait.start();
                const QString ack=fault=="receipt-held" ? marker+".locked" : QFileInfo(file).dir().filePath("test-locked");
                while(!QFileInfo::exists(ack)&&wait.elapsed()<5000)QThread::msleep(10);
                if(!QFileInfo::exists(ack))return 1;
            }
            if(fault!="receipt-missing")std::fwrite(proof.constData(),1,proof.size(),stdout);
            return 0;
        }
#ifdef Q_OS_WIN
        if(qgetenv("CASE_WORKER_FAULT")=="crash")TerminateProcess(GetCurrentProcess(),0xc0000005);
#endif
        if(qgetenv("CASE_WORKER_FAULT")=="stall")QThread::sleep(30);
        return IntegratedWordRenderer::RunWorker();
    }
    WordExportWorkerTest test;return QTest::qExec(&test,argc,argv);
}
#include "word-export-worker-test.moc"
