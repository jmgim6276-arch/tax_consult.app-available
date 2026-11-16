#include "dialogs/socialcontributiondialog.h"
#include <QApplication>
#include <QPushButton>
#include <QTimer>
#include <cstdio>

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false);
    for (const auto& mode : {QString("disabled"), QString("hidden"), QString("closed"), QString("normal")}) {
        QWidget root;
        QWidget page(&root);
        root.show(); page.show();
        SocialContributionDialog dialog(SocialContributionRules(), &page);
        bool watchdog = false;
        QTimer::singleShot(50, &dialog, [&] {
            if (mode == "disabled") page.setEnabled(false);
            if (mode == "hidden") page.hide();
            if (mode == "closed") root.close();
            auto* cancel = dialog.findChild<QPushButton*>("socialCancel");
            if (cancel) cancel->click();
        });
        QTimer::singleShot(1000, &dialog, [&] { watchdog = true; dialog.reject(); });
        const int result = dialog.exec();
        if (watchdog || result != QDialog::Rejected) {
            std::fprintf(stderr, "FAIL: social modal %s did not cancel safely\n", mode.toLatin1().constData());
            return 1;
        }
        std::printf("PASS: social modal %s cancels without accepting draft\n", mode.toLatin1().constData());
    }
    return 0;
}
