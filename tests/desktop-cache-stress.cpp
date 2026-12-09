// Native Windows stress probe; use the same signed contract library for both builds.
#include "libraryworkspace.h"
#include "smarttaxworkspace.h"
#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QListWidget>
#include <QPushButton>
#include <windows.h>
#include <psapi.h>

static double privateBytes()
{
    using Read = BOOL (WINAPI *)(HANDLE, PPROCESS_MEMORY_COUNTERS, DWORD);
    static const auto read = reinterpret_cast<Read>(
        GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "K32GetProcessMemoryInfo"));
    PROCESS_MEMORY_COUNTERS_EX counters{};
    counters.cb = sizeof(counters);
    if (!read || !read(GetCurrentProcess(), reinterpret_cast<PPROCESS_MEMORY_COUNTERS>(&counters), sizeof(counters)))
        return -1;
    return double(counters.PrivateUsage);
}

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    if (app.arguments().size() != 2) return 1;
    app.setStyle("Fusion");
    QFile css(":/styles/styles.qss");
    if (!css.open(QIODevice::ReadOnly)) return 2;
    app.setStyleSheet(QString::fromUtf8(css.readAll()));
    SmartTaxWorkspace tax;
    LibraryWorkspace library("contracts");
    tax.resize(1200, 810);
    library.resize(1000, 720);
    tax.show();
    library.show();
    app.processEvents();
    auto* next = library.findChild<QPushButton*>("libraryNextPage");
    auto* previous = library.findChild<QPushButton*>("libraryPreviousPage");
    auto* covers = library.findChild<QListWidget*>("libraryContractGrid");
    if (!next || !previous || !covers || !next->isEnabled() || covers->count() != 10) return 3;
    const QStringList pages{"salary", "annual-planning", "capital-assessment", "invoice-uplift"};
    QJsonArray samples;
    bool forward = true;
    for (int round = 0; round < 11; ++round) {
        QElapsedTimer timer;
        timer.start();
        for (int i = 0; i < 40; ++i) {
            if (!tax.OpenScenario(pages.at(i % pages.size()))) return 4;
            if (!next->isEnabled()) forward = false;
            if (!previous->isEnabled()) forward = true;
            (forward ? next : previous)->click();
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            app.processEvents();
        }
        if (privateBytes() <= 0) return 5;
        QJsonObject sample{{"round",round},{"ms",double(timer.elapsed())},
            {"privateBytes",privateBytes()},{"taxWidgets",tax.findChildren<QWidget*>().size()},
            {"libraryWidgets",library.findChildren<QWidget*>().size()},{"visibleCovers",covers->count()}};
        if (round == 1 || round == 10) {
            QJsonObject inventory;
            for (auto* w : tax.findChildren<QWidget*>()) {
                const QString id = QString(w->metaObject()->className()) + "/" + w->objectName()
                    + "@" + w->parent()->objectName();
                inventory.insert(id, inventory.value(id).toInt() + 1);
            }
            sample.insert("types", inventory);
        }
        samples.append(sample);
    }
    QFile out(app.arguments().at(1));
    if (!out.open(QIODevice::WriteOnly)) return 6;
    if (out.write(QJsonDocument(samples).toJson()) <= 0) return 7;
    const auto warm = samples.at(1).toObject();
    const auto last = samples.last().toObject();
    return last.value("taxWidgets").toInt() == warm.value("taxWidgets").toInt() &&
           last.value("libraryWidgets").toInt() == warm.value("libraryWidgets").toInt() &&
           last.value("privateBytes").toDouble() <= warm.value("privateBytes").toDouble() + 32 * 1024 * 1024 ? 0 : 8;
}
