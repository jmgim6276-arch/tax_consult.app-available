#include "mainwindow.h"
#include "accountclient.h"
#include "accountlogindialog.h"
#include "adaptivewindow.h"
#include <QApplication>
#include <QFile>
#include <QFont>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QListWidget>
#include <QPushButton>
#include <QScreen>
#include <QTemporaryDir>
#include <QScrollArea>
#include <QScrollBar>
#include <QTimer>
#include <QEventLoop>
#include <QVBoxLayout>
#include <cstdio>

static void settle() { QEventLoop loop; QTimer::singleShot(30, &loop, &QEventLoop::quit); loop.exec(); }

int main(int argc, char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc, argv);
    app.setStyle("Fusion"); app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
    QFile style(":/styles/styles.qss");
    if (style.open(QIODevice::ReadOnly)) app.setStyleSheet(QString::fromUtf8(style.readAll()));
    if (argc < 3) return 2;
    const QSize available(QString::fromLocal8Bit(argv[1]).toInt(), QString::fromLocal8Bit(argv[2]).toInt());
    QRect workArea(QPoint(),available);
    AdaptiveWindow::Policy displayPolicy(&app, [&workArea](QWidget*) { return workArea; });
    QJsonArray rows;
    bool passed = true;
    MainWindow window;
    auto check = [&](QWidget& widget, const QString& name) {
        widget.resize(available); widget.show(); settle();
        const bool fits = widget.width() <= available.width() && widget.height() <= available.height();
        QJsonArray unreachable;
        for (auto* button : widget.findChildren<QPushButton*>()) {
            if (!button->isVisibleTo(&widget) || button->text().isEmpty()) continue;
            for (QWidget* ancestor=button->parentWidget(); ancestor && ancestor!=&widget; ancestor=ancestor->parentWidget())
                if (auto* scroll=qobject_cast<QScrollArea*>(ancestor)) scroll->ensureWidgetVisible(button, 2, 2);
            settle();
            QRect visible(button->mapToGlobal(QPoint()),button->size());
            visible=visible.intersected(QRect(widget.mapToGlobal(QPoint()),widget.size()));
            for (QWidget* ancestor=button->parentWidget(); ancestor && ancestor!=&widget; ancestor=ancestor->parentWidget())
                visible=visible.intersected(QRect(ancestor->mapToGlobal(QPoint()),ancestor->size()));
            if (visible.width()<qMin(24,button->width()) || visible.height()<qMin(20,button->height()))
                unreachable.append(button->objectName()+":"+button->text());
        }
        rows.append(QJsonObject{{"state", name}, {"width", widget.width()}, {"height", widget.height()},
            {"minimumWidth", widget.minimumSize().width()}, {"minimumHeight", widget.minimumSize().height()}, {"fits", fits}, {"unreachable", unreachable}});
        passed = passed && fits && unreachable.isEmpty();
    };
    auto* modules = window.findChild<QListWidget*>("moduleList");
    for (int row = 0; row < modules->count(); ++row) {
        modules->setCurrentRow(row); settle();
        check(window, modules->item(row)->data(Qt::UserRole).toString());
    }
    window.findChild<QPushButton*>("secondaryNavigation")->click();
    check(window, "report-center");
    workArea=QRect(0,0,400,260);
    QEvent changed(QEvent::ScreenChangeInternal); QApplication::sendEvent(&window,&changed); settle();
    const bool movedFits=window.width()<=workArea.width() && window.height()<=workArea.height();
    rows.append(QJsonObject{{"state","move-to-smaller-screen"},{"fits",movedFits}});passed=passed && movedFits;
    workArea=QRect(QPoint(),available);window.hide();
    WorkAuthorization authorization; QTemporaryDir state;
    AccountClient client(QUrl("https://example.invalid"), state.path(), false, &authorization);
    AccountLoginDialog login(&client);
    check(login, "login"); login.findChild<QPushButton*>("accountLink")->click();
    check(login, "registration"); login.hide();
    QDialog largeDialog;
    auto* dialogLayout=new QVBoxLayout(&largeDialog);
    dialogLayout->addWidget(new QPushButton("First action",&largeDialog));
    dialogLayout->addSpacing(700);
    dialogLayout->addWidget(new QPushButton("Last action",&largeDialog));
    largeDialog.setFixedSize(1400,1000);
    check(largeDialog,"oversized-dialog");largeDialog.hide();
    const QJsonObject result{{"passed", passed}, {"availableWidth", available.width()}, {"availableHeight", available.height()},
        {"platform", app.platformName()}, {"dpr", app.primaryScreen()->devicePixelRatio()}, {"states", rows}};
    const QByteArray bytes = QJsonDocument(result).toJson();
    std::fwrite(bytes.constData(), 1, size_t(bytes.size()), stdout);
    return passed ? 0 : 7;
}
