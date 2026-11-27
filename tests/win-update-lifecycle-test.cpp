#include "../app/winupdatelifecycle.h"
#include <QCloseEvent>
#include <QFile>
#include <QJsonObject>
#include <QPushButton>
#include <QTemporaryDir>
#include <QtTest>

namespace {
void write(const QString& path, const QByteArray& data) {
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly) || f.write(data) != data.size()) qFatal("write fixture");
}
#ifdef Q_OS_WIN
const QString launcherName = QStringLiteral("税参谋2.0.exe");
struct Window : QWidget {
    bool veto = false;
    void closeEvent(QCloseEvent* event) override { veto ? event->ignore() : event->accept(); }
};
int peer(QApplication& app, const QString& root, const QString& mode) {
    Window window;
    window.setProperty("desktopActivationRoot", true);
    window.veto = mode == "veto";
    window.showMinimized();
    WinUpdateLifecycle::Install(root);
    QTimer answer;
    QObject::connect(&answer, &QTimer::timeout, [&] {
        for (QWidget* w : app.topLevelWidgets()) {
            auto* box = qobject_cast<QMessageBox*>(w);
            if (box && box->isVisible()) {
                box->button(mode == "decline" ? QMessageBox::No : QMessageBox::Yes)->click();
                return;
            }
        }
        if (QFile::exists(QDir(root).filePath("fixture-close"))) app.quit();
    });
    answer.start(30);
    write(QDir(root).filePath("fixture-ready"), "ready");
    return app.exec();
}
#endif
}

class Tests : public QObject {
    Q_OBJECT
private slots:
    void restart_data() {
        QTest::addColumn<QString>("mode");
        QTest::addColumn<bool>("expected");
        QTest::newRow("all windows accept") << "approve" << true;
        QTest::newRow("peer declines") << "decline" << false;
        QTest::newRow("normal close handler vetoes") << "veto" << false;
    }
    void restart() {
#ifdef Q_OS_WIN
        QFETCH(QString, mode);
        QFETCH(bool, expected);
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QDir root(dir.path());
        QVERIFY(root.mkdir("state"));
        const QString digest(64, 'a');
        QJsonObject marker{{"product","caishui-expert"},{"schemaVersion",1},{"channel","test"},
                           {"manifestSha256",digest},{"intent","restart-now"}};
        write(root.filePath("state/staged-ready.json"),QJsonDocument(marker).toJson());
        QVERIFY(QFile::copy(QCoreApplication::applicationFilePath(),root.filePath(launcherName)));
        Window own;
        own.setProperty("desktopActivationRoot",true);
        own.showMinimized();
        WinUpdateLifecycle::Broker broker(root.path());
        QProcess other;
        other.start(QCoreApplication::applicationFilePath(),QStringList() << "--peer" << root.path() << mode);
        QVERIFY(other.waitForStarted());
        QTRY_VERIFY(QFile::exists(root.filePath("fixture-ready")));
        bool accepted = broker.restart(root.path());
        // Clean up test peers even if an assertion fails.
        write(root.filePath("fixture-close"),"done");
        QVERIFY(other.waitForFinished(6000) || other.state() == QProcess::NotRunning);
        QCOMPARE(accepted, expected);
        QCOMPARE(own.isVisible(), !expected);
        if (expected) {
            QTRY_VERIFY(QFile::exists(root.filePath("fixture-restarted")));
            QFile restarted(root.filePath("fixture-restarted"));
            QVERIFY(restarted.open(QIODevice::ReadOnly));
            QCOMPARE(restarted.readAll(), digest.toLatin1());
        } else {
            QVERIFY(!QFile::exists(root.filePath("fixture-restarted")));
        }
#else
        QSKIP("Windows lifecycle");
#endif
    }
};
int main(int argc, char** argv) {
    QApplication app(argc,argv);
    const QStringList args = app.arguments();
#ifdef Q_OS_WIN
    if (args.value(1) == "--peer") return peer(app,args.value(2),args.value(3));
    if (args.value(1) == "restart-ready") {
        write(QDir::current().filePath("fixture-restarted"),args.value(2).toLatin1());
        return 0;
    }
#endif
    app.setQuitOnLastWindowClosed(false);
    Tests tests;
    return QTest::qExec(&tests,argc,argv);
}
#include "win-update-lifecycle-test.moc"
