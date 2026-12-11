#ifndef WORDCDPSESSION_H
#define WORDCDPSESSION_H
#include "wordworkerprocess.h"
#include "wordexportworkspace.h"
#include <QElapsedTimer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrl>
#include <memory>

// One process per desktop instance. Each report gets a new incognito browser
// context and download directory. The browser has no debugging TCP listener.
class WordCdpSession {
    std::unique_ptr<WordExportWorkspace> profile;
    WordWorkerProcess child;
    QByteArray messages;
    QString executable;
    int sequence = 0;

    bool command(
        const QString& method, const QJsonObject& params, QJsonObject& result, const QString& session = {},
        int deadlineMs = 10000, bool* timedOut = nullptr)
    {
        if (timedOut)
            *timedOut = false;
        const int id = ++sequence;
        QJsonObject req { { "id", id }, { "method", method }, { "params", params } };
        if (!session.isEmpty())
            req["sessionId"] = session;
        auto request = QJsonDocument(req).toJson(QJsonDocument::Compact);
        request.append('\0');
        if (!child.send(request))
            return false;
        QElapsedTimer timer;
        timer.start();
        while (timer.elapsed() < deadlineMs) {
            int end = messages.indexOf('\0');
            if (end < 0) {
                if (!child.receive(messages, 4 * 1024 * 1024))
                    return false;
                Sleep(4);
                continue;
            }
            const auto reply = QJsonDocument::fromJson(messages.left(end)).object();
            messages.remove(0, end + 1);
            if (reply.value("id").toInt() != id)
                continue;
            if (reply.contains("error") || !reply.value("result").isObject())
                return false;
            result = reply.value("result").toObject();
            return true;
        }
        if (timedOut)
            *timedOut = true;
        return false;
    }
    void reset()
    {
        child.stop();
        profile.reset();
        messages.clear();
        executable.clear();
        sequence = 0;
    }
    bool startOnce(const QString& edge, int handshakeMs, bool& handshakeTimeout)
    {
        handshakeTimeout = false;
        profile.reset(new WordExportWorkspace(QDir::tempPath()));
        if (!profile->isValid())
            return false;
        const auto data = QDir(profile->path()).filePath("profile");
        QStringList args { "--headless", "--remote-debugging-pipe", "--no-first-run", "--no-default-browser-check",
            "--disable-background-networking", "--disable-component-update", "--disable-sync",
            "--disable-extensions", "--metrics-recording-only", "--host-resolver-rules=MAP * ~NOTFOUND",
            "--force-prefers-reduced-motion", "--window-size=1280,900",
            "--user-data-dir=" + QDir::toNativeSeparators(data), "about:blank" };
        QJsonObject version, blank;
        // Edge may exit as its last incognito target closes. Keep one explicit,
        // empty default-context tab for the process lifetime. No report is loaded there.
        if (!child.start(edge, args, profile->path(), true)
            || !command("Browser.getVersion", {}, version, {}, handshakeMs, &handshakeTimeout)
            || !command("Target.createTarget", { { "url", "about:blank" }, { "background", true } }, blank)
            || blank.value("targetId").toString().isEmpty()) {
            reset();
            return false;
        }
        executable = edge;
        return true;
    }
    bool start(const QString& edge, bool& handshakeTimeout)
    {
        handshakeTimeout = false;
        if (child.running() && executable == edge)
            return true;
        reset();
        if (startOnce(edge, 10000, handshakeTimeout))
            return true;
        // Only retry a slow first handshake. No report has been opened or written yet.
        return handshakeTimeout && startOnce(edge, 30000, handshakeTimeout);
    }
    bool renderPage(
        const QString& context, const QString& file, const QDir& work, const std::function<bool()>& active)
    {
        QJsonObject out;
        if (!command("Target.createTarget", { { "url", "about:blank" }, { "browserContextId", context } }, out))
            return false;
        const auto target = out.value("targetId").toString();
        if (target.isEmpty())
            return false;
        if (!command("Target.attachToTarget", { { "targetId", target }, { "flatten", true } }, out))
            return false;
        const auto session = out.value("sessionId").toString();
        if (session.isEmpty())
            return false;
        const QString receive = work.filePath("word-parts.dat");
        if (QFileInfo::exists(receive))
            return false;
        if (!command("Browser.setDownloadBehavior",
                { { "behavior", "allow" }, { "downloadPath", QDir::toNativeSeparators(work.absolutePath()) },
                    { "browserContextId", context }, { "eventsEnabled", true } },
                out))
            return false;
        if (!command("Page.navigate", { { "url", QUrl::fromLocalFile(file).toString(QUrl::FullyEncoded) } }, out,
                session)
            || out.contains("errorText"))
            return false;
        QElapsedTimer timer;
        timer.start();
        QString guid;
        bool completed = false;
        while (timer.elapsed() < 120000 && active() && child.running()) {
            if (completed && QFileInfo::exists(receive))
                return true;
            if (!child.receive(messages, 4 * 1024 * 1024))
                return false;
            for (int end; (end = messages.indexOf('\0')) >= 0;) {
                const auto event = QJsonDocument::fromJson(messages.left(end)).object();
                messages.remove(0, end + 1);
                const auto type = event.value("method").toString();
                const auto detail = event.value("params").toObject();
                if (type == "Browser.downloadWillBegin"
                    && detail.value("suggestedFilename").toString() == "word-parts.dat")
                    guid = detail.value("guid").toString();
                if (type == "Browser.downloadProgress" && !guid.isEmpty()
                    && detail.value("guid").toString() == guid) {
                    const auto state = detail.value("state").toString();
                    if (state == "canceled")
                        return false;
                    if (state == "completed")
                        completed = true;
                }
            }
            Sleep(15);
        }
        return false;
    }

public:
    ~WordCdpSession() { reset(); }
    void close()
    {
        if (child.running()) {
            QByteArray closeRequest("{\"id\":0,\"method\":\"Browser.close\"}");
            closeRequest.append('\0');
            child.send(closeRequest);
            QElapsedTimer timer;
            timer.start();
            while (child.running() && timer.elapsed() < 2000)
                Sleep(10);
        }
        reset();
    }
    bool render(const QString& edge, const QString& file, const QDir& work, const std::function<bool()>& active,
        bool& handshakeTimeout)
    {
        QJsonObject out;
        if (!start(edge, handshakeTimeout))
            return false;
        if (!command("Target.createBrowserContext", { { "disposeOnDetach", true } }, out)) {
            // The browser may have exited during an idle interval. No source
            // or destination has been opened, so retry the empty handshake once.
            reset();
            if (!start(edge, handshakeTimeout) || !command("Target.createBrowserContext", { { "disposeOnDetach", true } }, out)) {
                reset();
                return false;
            }
        }
        const auto context = out.value("browserContextId").toString();
        if (context.isEmpty()) {
            reset();
            return false;
        }
        const bool rendered = renderPage(context, file, work, active);
        // Drop all document references, storage, blobs and open handles before
        // another customer's report can be submitted to this browser.
        if (!command("Target.disposeBrowserContext", { { "browserContextId", context } }, out) || !rendered) {
            reset();
            return false;
        }
        return true;
    }
};
#endif
