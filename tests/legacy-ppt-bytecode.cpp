#include "legacypptruntime.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QTextStream>

QDateTime g_timeStart = QDateTime::currentDateTime();

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    if (app.arguments().size() != 3) return 64;
    QFile cache(app.arguments().at(2));
    if (!cache.open(QIODevice::ReadOnly)) return 65;
    const QByteArray before = cache.readAll();
    cache.close();
    QTemporaryDir job;
    if (!job.isValid()) return 66;
    const QString script = QDir(job.path()).filePath(QStringLiteral("probe.py"));
    QFile input(script);
    if (!input.open(QIODevice::WriteOnly)) return 67;
    input.write("# The actual runtime driver imports the real PPT dependencies.\npass\n");
    input.close();
    LegacyPptRuntime::Begin(job.path());
    QString error;
    if (!LegacyPptRuntime::Execute(app.arguments().at(1), script, error, 30000)) {
        QTextStream(stderr) << error << endl;
        return 1;
    }
    if (!cache.open(QIODevice::ReadOnly)) return 68;
    const QByteArray after = cache.readAll();
    QJsonObject result;
    result["workerCompleted"] = true;
    result["cacheUnchanged"] = before == after;
    result["beforeBytes"] = before.size();
    result["afterBytes"] = after.size();
    QTextStream(stdout) << QJsonDocument(result).toJson(QJsonDocument::Compact) << endl;
    return before == after ? 0 : 2;
}
