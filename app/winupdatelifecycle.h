#ifndef WINUPDATELIFECYCLE_H
#define WINUPDATELIFECYCLE_H

#include <QApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLockFile>
#include <QMessageBox>
#include <QPointer>
#include <QProcess>
#include <QStandardPaths>
#include <QTimer>
#include <QWidget>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace WinUpdateLifecycle {
#ifdef Q_OS_WIN

// Each managed application advertises a hidden broker on its interactive desktop.
// An explicit restart asks peers for consent before any window receives Close.
class Broker final : public QWidget {
public:
    explicit Broker(const QString& directory)
        : root(QFileInfo(directory).canonicalFilePath())
    {
        setAttribute(Qt::WA_DontShowOnScreen);
        const QString userRoot = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
        key = QStringLiteral("CaishuiUpdateWindow_") + QString::fromLatin1(
            QCryptographicHash::hash((userRoot + QLatin1Char('|') + root.toCaseFolded()).toUtf8(),
                                     QCryptographicHash::Sha256).toHex());
        message = RegisterWindowMessageW(L"CaishuiUpdateLifecycle_v1");
        registered = message && SetPropW(handle(), wide(key), reinterpret_cast<HANDLE>(1));
        connect(qApp, &QGuiApplication::commitDataRequest, this, [this] { ending = true; });
    }
    ~Broker() override {
        if (registered) RemovePropW(handle(), wide(key));
    }

    bool restart(const QString& directory) {
        if (!registered || root.compare(QFileInfo(directory).canonicalFilePath(), Qt::CaseInsensitive) != 0
            || unavailable()) return false;
        const QString digest = requestedDigest();
        if (digest.isEmpty() || !target()) return false;
        const QString launcher = QDir(root).filePath(QStringLiteral("税参谋2.0.exe"));
        if (!QFileInfo(launcher).isFile()) return false;
        QLockFile request(QDir(root).filePath(QStringLiteral("state/restart-request.lock")));
        request.setStaleLockTime(0);
        if (!request.tryLock(0)) return false;
        const QVector<HWND> peers = others();
        for (HWND peer : peers) post(peer, Prepare);
        bool accepted = await(peers, Approved, digest);
        // A new window or editor opened while another user was answering.
        if (accepted)
            for (HWND peer : others()) if (!peers.contains(peer)) accepted = false;
        if (accepted && target()) {
            for (HWND peer : peers) post(peer, Commit);
            accepted = await(peers, Closed, digest);
        } else {
            accepted = false;
        }
        for (HWND peer : peers) post(peer, Cancel);
        QWidget* own = target();
        if (!accepted || unavailable() || !own || requestedDigest() != digest || !own->close()) return false;
        return QProcess::startDetached(launcher, QStringList() << "restart-ready" << digest, root);
    }

private:
    enum Action { Prepare = 1, Commit, Cancel };
    enum Vote { Waiting = 1, Approved, Declined, Closed };
    QString root, key, invitation;
    HWND owner = nullptr;
    UINT message = 0;
    bool registered = false, ending = false;
    QPointer<QMessageBox> prompt;

    static LPCWSTR wide(const QString& s) { return reinterpret_cast<LPCWSTR>(s.utf16()); }
    HWND handle() { return reinterpret_cast<HWND>(winId()); }
    bool unavailable() const { return ending || qApp->isSavingSession() || GetSystemMetrics(SM_SHUTTINGDOWN); }
    QWidget* target() const {
        QWidget* rootWindow = nullptr;
        for (QWidget* w : QApplication::topLevelWidgets()) {
            if (!w->isVisible()) continue;
            if (w->property("desktopActivationRoot").toBool()) {
                if (rootWindow) return nullptr;
                rootWindow = w;
            } else if (w->windowType() != Qt::ToolTip) {
                // Let the user finish editing/confirming an open business dialog.
                return nullptr;
            }
        }
        return rootWindow;
    }
    QString requestedDigest() const {
        QFile f(QDir(root).filePath(QStringLiteral("state/staged-ready.json")));
        if (!f.open(QIODevice::ReadOnly) || f.size() > 4096) return {};
        auto json = QJsonDocument::fromJson(f.readAll()).object();
        if (json.value("schemaVersion").toInt() != 1 || json.value("product").toString() != "caishui-expert"
            || json.value("intent").toString() != "restart-now") return {};
        const QString digest = json.value("manifestSha256").toString();
        if (digest.size() != 64) return {};
        for (auto c : digest)
            if (!(c >= '0' && c <= '9') && !(c >= 'a' && c <= 'f')) return {};
        return digest;
    }
    struct Search { LPCWSTR key; HWND self; QVector<HWND> peers; };
    static BOOL CALLBACK collect(HWND hwnd, LPARAM arg) {
        auto* search = reinterpret_cast<Search*>(arg);
        if (hwnd != search->self && GetPropW(hwnd, search->key)) search->peers.append(hwnd);
        return TRUE;
    }
    QVector<HWND> others() {
        Search search{wide(key), handle(), {}};
        EnumWindows(collect, reinterpret_cast<LPARAM>(&search));
        return search.peers;
    }
    void post(HWND peer, Action action) {
        PostMessageW(peer, message, static_cast<WPARAM>(action), reinterpret_cast<LPARAM>(handle()));
    }
    void vote(Vote value) {
        SetPropW(handle(), L"CaishuiUpdateVote_v1", reinterpret_cast<HANDLE>(static_cast<quintptr>(value)));
    }
    void reset() {
        owner = nullptr;
        invitation.clear();
        if (prompt) prompt->reject();
        RemovePropW(handle(), L"CaishuiUpdateOwner_v1");
        RemovePropW(handle(), L"CaishuiUpdateVote_v1");
    }
    bool await(const QVector<HWND>& peers, Vote goal, const QString& digest) {
        if (peers.isEmpty()) return true;
        QElapsedTimer elapsed;
        elapsed.start();
        QEventLoop loop;
        QTimer poll;
        bool accepted = false;
        connect(&poll, &QTimer::timeout, &loop, [&] {
            if (unavailable() || requestedDigest() != digest || elapsed.elapsed() > 120000) {
                loop.quit(); return;
            }
            bool ready = true;
            for (HWND peer : peers) {
                if (!GetPropW(peer, wide(key))) continue; // user already closed it
                if (GetPropW(peer,L"CaishuiUpdateOwner_v1") != handle()) { ready = false; continue; }
                auto value = reinterpret_cast<quintptr>(GetPropW(peer,L"CaishuiUpdateVote_v1"));
                if (value == Declined) { loop.quit(); return; }
                if (value != goal) ready = false;
            }
            if (!ready) return;
            accepted = true;
            loop.quit();
        });
        poll.start(100);
        loop.exec();
        return accepted;
    }
    void prepare(HWND sender) {
        if (owner && IsWindow(owner) && owner != sender) return;
        reset();
        owner = sender;
        SetPropW(handle(), L"CaishuiUpdateOwner_v1", sender);
        invitation = requestedDigest();
        QWidget* window = target();
        if (!window || unavailable() || invitation.isEmpty()) { vote(Declined); return; }
        vote(Waiting);
        auto* box = new QMessageBox(QMessageBox::Question, QStringLiteral("准备更新税参谋2.0"),
            QStringLiteral("另一个窗口准备重启更新。确认本窗口的工作已保存并允许关闭？"),
            QMessageBox::Yes | QMessageBox::No, window);
        box->setDefaultButton(QMessageBox::No);
        box->setAttribute(Qt::WA_DeleteOnClose);
        prompt = box;
        QTimer* monitor = new QTimer(box);
        connect(monitor, &QTimer::timeout, this, [this, sender] {
            if (owner == sender && (!GetPropW(sender, wide(key)) || requestedDigest() != invitation))
                reset();
        });
        monitor->start(1000);
        connect(box, &QDialog::finished, this, [this, box, sender](int) {
            if (owner != sender || prompt != box) return;
            vote(box->standardButton(box->clickedButton()) == QMessageBox::Yes ? Approved : Declined);
            prompt = nullptr;
        });
        box->open();
    }
    bool nativeEvent(const QByteArray& type, void* data, long* result) override {
        auto* event = static_cast<MSG*>(data);
        if (message && event->message == message) {
            auto sender = reinterpret_cast<HWND>(event->lParam);
            if (sender && sender != handle() && GetPropW(sender, wide(key))) {
                if (event->wParam == Prepare) prepare(sender);
                else if (sender == owner && event->wParam == Cancel) reset();
                else if (sender == owner && event->wParam == Commit) {
                    QWidget* window = target();
                    const auto prior = reinterpret_cast<quintptr>(GetPropW(handle(), L"CaishuiUpdateVote_v1"));
                    const bool ok = prior == Approved && !unavailable() && window &&
                        invitation == requestedDigest() && window->close();
                    vote(ok ? Closed : Declined);
                }
            }
            *result = 0;
            return true;
        }
        return QWidget::nativeEvent(type, data, result);
    }
};

inline QPointer<Broker>& activeBroker() { static QPointer<Broker> broker; return broker; }
inline void Install(const QString& root) {
    if (root.isEmpty() || activeBroker()) return;
    auto* broker = new Broker(root);
    activeBroker() = broker;
    QObject::connect(qApp, &QObject::destroyed, [broker]{ if (activeBroker()) delete broker; });
}
inline bool RequestRestart(const QString& root) {
    return activeBroker() && activeBroker()->restart(root);
}
#else
inline void Install(const QString&) {}
inline bool RequestRestart(const QString&) { return false; }
#endif
}
#endif
