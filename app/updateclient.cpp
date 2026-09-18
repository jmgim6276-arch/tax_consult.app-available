#include "updateclient.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QMainWindow>
#include <QProcess>
#include <QPushButton>
#include <QStatusBar>
#include <QTimer>
#ifdef Q_OS_WIN
#include <windows.h>
#endif

QString UpdateClient::ManagedRoot()
{
    QDir directory(QCoreApplication::applicationDirPath());
    if (!directory.cdUp() || directory.dirName() != QStringLiteral("versions") || !directory.cdUp())
        return QString();
    if (!QFileInfo::exists(directory.filePath("Launcher.exe"))
            || !QFileInfo::exists(directory.filePath("update-config.json")))
        return QString();
    return directory.absolutePath();
}

UpdateClient::UpdateClient(QMainWindow* window)
    : QObject(window), m_root(ManagedRoot()), m_process(new QProcess(this)),
      m_label(new QLabel(window)), m_button(new QPushButton(QStringLiteral("检查更新"), window))
{
    window->setWindowTitle(window->windowTitle() + QStringLiteral("  v") + QCoreApplication::applicationVersion());
    m_label->setText(QStringLiteral("当前版本 v") + QCoreApplication::applicationVersion());
    window->statusBar()->addWidget(m_label, 1);
    window->statusBar()->addPermanentWidget(m_button);
    m_button->setVisible(!m_root.isEmpty());
    connect(m_button, &QPushButton::clicked, this, [this]() { Check(); });
    connect(m_process, &QProcess::readyReadStandardOutput, this, [this]() { ReadProgress(); });
    connect(m_process, static_cast<void(QProcess::*)(int, QProcess::ExitStatus)>(&QProcess::finished),
            this, [this](int code, QProcess::ExitStatus status) {
        ReadProgress();
        m_button->setEnabled(true);
        if (code == 0 && status == QProcess::NormalExit && m_status == "staged")
            m_label->setText(QStringLiteral("新版已下载，关闭软件后再次打开即可生效。"));
        else if (code == 0 && m_status == "current")
            m_label->setText(QStringLiteral("已是当前发布版本 v") + QCoreApplication::applicationVersion());
        else
            m_label->setText(QStringLiteral("本次未能完成更新，可继续使用；稍后点击“检查更新”重试。"));
    });
    connect(m_process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError) {
        m_button->setEnabled(true);
        m_label->setText(QStringLiteral("更新服务暂不可用，可继续使用。"));
    });
    if (!m_root.isEmpty()) {
        QFile state(QDir(m_root).filePath("state/current.json"));
        if (state.open(QIODevice::ReadOnly)) {
            const QString notice = QJsonDocument::fromJson(state.readAll()).object().value("notice").toString();
            if (notice.contains("retained") || notice.contains("recovered") || notice == "rolled back")
                m_label->setText(QStringLiteral("上次更新未完成，已恢复可用版本 v") + QCoreApplication::applicationVersion());
        }
        QTimer::singleShot(2500, this, [this]() { Check(); });
        QTimer* timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, [this]() { Check(); });
        // Spread repeat checks across devices. Server-side jitter and rollout
        // assignment will be integrated with the account service in phase B.
        timer->start(6 * 60 * 60 * 1000 + (QCoreApplication::applicationPid() % 600) * 1000);
    }
}

UpdateClient::~UpdateClient()
{
    if (m_process->state() != QProcess::NotRunning) {
        m_process->kill();
        m_process->waitForFinished(5000);
    }
}

void UpdateClient::Check()
{
    if (m_root.isEmpty() || m_process->state() != QProcess::NotRunning) return;
    m_output.clear(); m_status.clear(); m_button->setEnabled(false);
    m_label->setText(QStringLiteral("正在检查并准备更新，可继续分析和导出报告…"));
    m_process->setWorkingDirectory(m_root);
    m_process->start(QDir(m_root).filePath("Launcher.exe"), QStringList() << "stage");
}

void UpdateClient::ReadProgress()
{
    m_output += m_process->readAllStandardOutput();
    m_process->readAllStandardError(); // Do not expose endpoint or file paths in the customer UI.
    int newline = -1;
    while ((newline = m_output.indexOf('\n')) >= 0) {
        const QJsonObject message = QJsonDocument::fromJson(m_output.left(newline)).object();
        m_output.remove(0, newline + 1);
        m_status = message.value("status").toString();
        if (m_status == "downloading")
            m_label->setText(QStringLiteral("正在准备更新（%1/%2），可继续使用…")
                             .arg(message.value("done").toInt()).arg(message.value("total").toInt()));
    }
    if (m_output.size() > 16384) m_output.clear();
}

int UpdateClient::HealthCheck(const QStringList& arguments)
{
    const int flag = arguments.indexOf("--update-health-check");
    if (flag < 0 || flag + 1 >= arguments.size() || arguments.at(flag + 1) != QCoreApplication::applicationVersion())
        return 21;
    const QDir installed(QCoreApplication::applicationDirPath());
    const QStringList required = QStringList() << "excel-parser.exe" << "pdf-parser.exe" << "pdfium.dll"
        << "library/index.json" << "runtime/python/python.exe" << "legacy-ppt.ini";
    for (const QString& file : required)
        if (!QFileInfo(installed.filePath(file)).isFile()) return 22;
    // Keep the lists alive: operator<< returns a reference to a temporary, whose
    // lifetime is not extended by range-for in this C++11 build.
    const QStringList types = QStringList() << "cw" << "sw";
    const QStringList themes = QStringList() << "commercial" << "dark" << "red" << "green" << "white";
    for (const QString& type : types)
        for (const QString& theme : themes)
            if (!QFileInfo(installed.filePath("templates/ppt/" + type + "_" + theme + ".pptx")).isFile()) return 23;
    QProcess python;
    python.setWorkingDirectory(installed.absolutePath());
    python.start(installed.filePath("runtime/python/python.exe"), QStringList() << "-B" << "-c"
                 << "import pptx, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot; from lxml import etree; from PIL import Image");
    if (!python.waitForStarted(5000)) return 24;
    if (!python.waitForFinished(30000)) { python.kill(); python.waitForFinished(5000); return 25; }
    return python.exitStatus() == QProcess::NormalExit && python.exitCode() == 0 ? 0 : 26;
}

ApplicationUpdateLock::ApplicationUpdateLock() : m_handle(0) {}
ApplicationUpdateLock::~ApplicationUpdateLock()
{
#ifdef Q_OS_WIN
    if (m_handle) CloseHandle(static_cast<HANDLE>(m_handle));
#endif
}
bool ApplicationUpdateLock::Acquire(const QString& root)
{
    if (root.isEmpty()) return true;
#ifdef Q_OS_WIN
    const QString path = QDir::toNativeSeparators(QDir(root).filePath("state/running.lock"));
    HANDLE handle = CreateFileW(reinterpret_cast<LPCWSTR>(path.utf16()), GENERIC_READ | GENERIC_WRITE,
                                FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (handle == INVALID_HANDLE_VALUE) return false;
    OVERLAPPED overlapped = {};
    if (!LockFileEx(handle, LOCKFILE_FAIL_IMMEDIATELY, 0, MAXDWORD, MAXDWORD, &overlapped)) {
        CloseHandle(handle); return false;
    }
    m_handle = handle;
#endif
    return true;
}
