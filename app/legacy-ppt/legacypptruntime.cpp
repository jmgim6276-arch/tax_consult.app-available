#include "legacypptruntime.h"
#include <QDir>
#include <QFile>
#include <QElapsedTimer>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QProcessEnvironment>
#include <QSaveFile>

namespace
{
QString jobDirectory;
QStringList chartScripts;
int scriptSequence = 0;

bool Save(const QString& path, const QByteArray& bytes)
{
    QSaveFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(bytes) == bytes.size() && file.commit();
}

QString Literal(const QString& value)
{
    QJsonArray array;
    array.append(value);
    const QString json = QString::fromUtf8(QJsonDocument(array).toJson(QJsonDocument::Compact));
    return json.mid(1, json.size()-2);
}
}

QString GetCutZeroDouble(double value)
{
    QString text = QString::number(value, 'f', 2);
    CutDoubleStringTailZero(text);
    return text == QStringLiteral("-0") ? QStringLiteral("0") : text;
}

void LegacyPptRuntime::Begin(const QString& directory)
{
    jobDirectory = directory;
    chartScripts.clear();
    scriptSequence = 0;
}

QString LegacyPptRuntime::ApplicationDirectory() { return jobDirectory; }

void LegacyPptRuntime::GetFilePath(const QString& prefix, QString& path)
{
    path = QDir(jobDirectory).filePath(prefix + QString::number(++scriptSequence) + QStringLiteral(".py"));
}

bool LegacyPptRuntime::AddMatplotlib(const std::vector<QString>& lines, QString& error,
                                    const QString& pngName, bool whole)
{
    QString script;
    if (!whole)
        script = QStringLiteral("import matplotlib.pyplot as plt\nimport numpy as np\n"
                                "from matplotlib.ticker import FuncFormatter\n"
                                "def generate_png():\n"
                                "    plt.rcParams['font.family'] = ['Microsoft YaHei', 'SimHei']\n"
                                "    plt.rcParams['axes.unicode_minus'] = False\n");
    for (const QString& line : lines) script += line + QLatin1Char('\n');
    if (!whole)
        script += QStringLiteral("    plt.savefig(%1, dpi=100, bbox_inches='tight', transparent=True)\n"
                                 "    plt.close()\nif __name__ == '__main__':\n    generate_png()\n")
                .arg(Literal(QDir(jobDirectory).filePath(QStringLiteral("report/pic/") + pngName)));
    QString path;
    GetFilePath(QStringLiteral("chart-"), path);
    if (!Save(path, script.toUtf8()))
    {
        error = QStringLiteral("无法写入原版 PPT 图表任务");
        return false;
    }
    chartScripts.append(path);
    return true;
}

bool LegacyPptRuntime::Execute(const QString& python, const QString& presentationScript,
                              QString& error, int timeoutMs)
{
    QJsonArray scripts;
    for (const QString& path : chartScripts) scripts.append(path);
    scripts.append(presentationScript);
    if (!Save(QDir(jobDirectory).filePath(QStringLiteral("scripts.json")),
              QJsonDocument(scripts).toJson()))
    {
        error = QStringLiteral("无法写入原版 PPT 任务清单");
        return false;
    }
    // Only scripts produced from compiled, source-controlled generators are run.
    // Report text is escaped at the C++ boundary; stderr never enters user logs.
    const QByteArray driver =
        "import json, pathlib, runpy, sys, traceback\n"
        "root = pathlib.Path(__file__).resolve().parent\n"
        "try:\n"
        "    import matplotlib\n"
        "    matplotlib.use('Agg')\n"
        "    import pptx, numpy, PIL, lxml\n"
        "    for name in json.loads((root / 'scripts.json').read_text(encoding='utf-8')):\n"
        "        script = pathlib.Path(name).resolve()\n"
        "        if script.parent != root: raise ValueError('invalid job path')\n"
        "        runpy.run_path(str(script), run_name='__main__')\n"
        "except Exception as exc:\n"
        "    frames = traceback.extract_tb(exc.__traceback__)\n"
        "    frame = frames[-1]\n"
        "    print(json.dumps({'error':type(exc).__name__, 'file':pathlib.Path(frame.filename).name,"
        " 'line':frame.lineno}))\n"
        "    sys.exit(1)\n"
        "print('LEGACY_PPT_OK')\n";
    const QString driverPath = QDir(jobDirectory).filePath(QStringLiteral("run.py"));
    if (!Save(driverPath, driver))
    {
        error = QStringLiteral("无法写入原版 PPT 执行任务");
        return false;
    }
    QProcess process;
    QProcessEnvironment environment = QProcessEnvironment::systemEnvironment();
    environment.remove(QStringLiteral("PYTHONHOME"));
    environment.remove(QStringLiteral("PYTHONPATH"));
    environment.insert(QStringLiteral("MPLBACKEND"), QStringLiteral("Agg"));
    environment.insert(QStringLiteral("MPLCONFIGDIR"), QDir(jobDirectory).filePath(QStringLiteral("mpl-cache")));
    process.setProcessEnvironment(environment);
    process.setWorkingDirectory(jobDirectory);
    // Isolated Python ignores PYTHON* variables; prevent cache writes before sitecustomize runs.
    process.start(python, QStringList() << QStringLiteral("-I") << QStringLiteral("-B") << QStringLiteral("-X")
                  << QStringLiteral("utf8") << driverPath);
    if (!process.waitForStarted(5000))
    {
        error = QStringLiteral("原版 PPT Python 运行环境无法启动");
        return false;
    }
    QElapsedTimer timer;
    timer.start();
    QByteArray output;
    qint64 outputBytes = 0;
    while (process.state() != QProcess::NotRunning)
    {
        process.waitForFinished(100);
        const QByteArray out = process.readAllStandardOutput();
        const QByteArray err = process.readAllStandardError();
        outputBytes += out.size() + err.size();
        output += out;
        if (timer.elapsed() > timeoutMs || outputBytes > 1024*1024)
        {
            process.kill();
            process.waitForFinished(5000);
            error = QStringLiteral("原版 PPT 生成超过运行时间或输出限制");
            return false;
        }
    }
    output += process.readAllStandardOutput();
    if (process.exitStatus() != QProcess::NormalExit || process.exitCode() != 0
            || !output.contains("LEGACY_PPT_OK"))
    {
        // Driver diagnostics contain exception class, basename and line only.
        error = QStringLiteral("原版 PPT 生成失败：%1").arg(QString::fromUtf8(output.left(2048)).trimmed());
        return false;
    }
    return true;
}

bool LegacyPptRuntime::MixPresentations(const QString& python, const QStringList& sources,
                                       const QString& output, QString& error, int timeoutMs)
{
    QFile helper(QStringLiteral(":/legacy-ppt/mixpresentations.py"));
    QJsonObject job;
    job.insert(QStringLiteral("sources"), QJsonArray::fromStringList(sources));
    job.insert(QStringLiteral("output"), output);
    const QString script = QDir(jobDirectory).filePath(QStringLiteral("mix.py"));
    if (!helper.open(QIODevice::ReadOnly) || !Save(script, helper.readAll())
            || !Save(QDir(jobDirectory).filePath(QStringLiteral("mix.json")), QJsonDocument(job).toJson()))
    {
        error = QStringLiteral("无法准备彩色 PPT 混配任务");
        return false;
    }
    return Execute(python, script, error, timeoutMs);
}
