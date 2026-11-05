#include "mainwindow.h"
#include "accountclient.h"
#include "accountlogindialog.h"
#include "adaptivewindow.h"
#include "startupappearance.h"
#include "updateclient.h"
#include "accountwidget.h"
#include "dialogs/qgzchdlg.h"
#include <QLabel>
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
#include <QFileInfo>
#include <QDir>
#include "caishui-version.h"
#include <cstdio>

static void settle() { QEventLoop loop; QTimer::singleShot(30, &loop, &QEventLoop::quit); loop.exec(); }

int main(int argc, char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc, argv);
    app.setApplicationVersion(QString::fromLatin1(CAISHUI_VERSION));
    app.setStyle("Fusion"); app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
    QFile style(":/styles/styles.qss");
    if (style.open(QIODevice::ReadOnly)) app.setStyleSheet(QString::fromUtf8(style.readAll()));
    if(argc==3 && QString::fromLocal8Bit(argv[1])=="--export-icon")
        return StartupAppearance::WindowIcon().pixmap(64,64).save(QString::fromLocal8Bit(argv[2]),"PNG") ? 0 : 3;
    if (argc < 3) return 2;
    const QSize available(QString::fromLocal8Bit(argv[1]).toInt(), QString::fromLocal8Bit(argv[2]).toInt());
    QRect workArea(QPoint(),available);
    AdaptiveWindow::Policy displayPolicy(&app, [&workArea](QWidget*) { return workArea; });
    QJsonArray rows;
    QJsonObject capture;
    const auto arguments=app.arguments();
    const int captureArgument=arguments.indexOf("--capture-state"),outputArgument=arguments.indexOf("--capture-output");
    const QString captureState=captureArgument>=0 ? arguments.value(captureArgument+1) : QString();
    const QString captureOutput=outputArgument>=0 ? arguments.value(outputArgument+1) : QString();
    const bool preflight=arguments.contains("--preflight");
    if(!captureState.isEmpty() && (captureOutput.isEmpty() || QFileInfo::exists(captureOutput)))return 4;
    bool passed = true;
    MainWindow window;
    UpdateClient updates(&window);
    auto check = [&](QWidget& widget, const QString& name) {
        QSize desired=available;
        if(!captureState.isEmpty() && (name=="login" || name=="registration"))desired=QSize(460,600).boundedTo(available);
        if(!captureState.isEmpty() && name=="account-support")desired=QSize(620,760).boundedTo(available);
        widget.resize(desired); widget.show(); settle();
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
        if(name==captureState) {
            for(auto* scroll:widget.findChildren<QScrollArea*>()) {
                scroll->horizontalScrollBar()->setValue(0);scroll->verticalScrollBar()->setValue(0);
            }
            settle();
            capture=QJsonObject{{"state",name},{"logicalWidth",widget.width()},{"logicalHeight",widget.height()},
                {"dpr",widget.devicePixelRatioF()},{"platform",app.platformName()},
                {"screenLogicalDpi",app.primaryScreen()->logicalDotsPerInch()},
                {"screenWidth",app.primaryScreen()->geometry().width()},{"screenHeight",app.primaryScreen()->geometry().height()},
                {"output",captureOutput},{"captured",!preflight}};
            if(!preflight) {
                QDir().mkpath(QFileInfo(captureOutput).absolutePath());
                const auto pixmap=widget.grab();
                if(!pixmap.save(captureOutput,"PNG"))passed=false;
                capture["pixelWidth"]=pixmap.width();capture["pixelHeight"]=pixmap.height();
            }
        }
    };
    auto* modules = window.findChild<QListWidget*>("moduleList");
    for (int row = 0; row < modules->count(); ++row) {
        modules->setCurrentRow(row); settle();
        check(window, modules->item(row)->data(Qt::UserRole).toString());
    }
    window.findChild<QPushButton*>("secondaryNavigation")->click();
    check(window, "report-center");
    auto* updateButton=window.findChild<QPushButton*>("checkForUpdates");updateButton->click();settle();
    const auto updateStatus=window.findChild<QLabel*>("programUpdateStatus")->text();
    const bool honestUnconfigured=updateStatus.contains(QStringLiteral("未配置")) && !updateStatus.contains(QStringLiteral("最新版"));
    rows.append(QJsonObject{{"state","unconfigured-update-channel"},{"passed",honestUnconfigured}});passed=passed && honestUnconfigured;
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
    QDialog support;auto* supportLayout=new QVBoxLayout(&support);supportLayout->addWidget(new AccountWidget(&client,&support,true));
    check(support,"account-support");support.hide();
    QDialog largeDialog;
    auto* dialogLayout=new QVBoxLayout(&largeDialog);
    dialogLayout->addWidget(new QPushButton("First action",&largeDialog));
    dialogLayout->addSpacing(700);
    dialogLayout->addWidget(new QPushButton("Last action",&largeDialog));
    largeDialog.setFixedSize(1400,1000);
    check(largeDialog,"oversized-dialog");largeDialog.hide();
    QDialog absoluteDialog;absoluteDialog.setFixedSize(1400,1000);
    auto* absoluteButton=new QPushButton("Absolute action",&absoluteDialog);absoluteButton->setGeometry(1100,900,160,40);
    check(absoluteDialog,"absolute-position-dialog");absoluteDialog.hide();
    passed=passed && absoluteButton->geometry()==QRect(1100,900,160,40);
    QGZCHDlg payroll;check(payroll,"payroll-calculator-dialog");payroll.hide();
    const QJsonObject result{{"passed", passed}, {"availableWidth", available.width()}, {"availableHeight", available.height()},
        {"platform", app.platformName()}, {"dpr", app.primaryScreen()->devicePixelRatio()}, {"states", rows},{"capture",capture}};
    const QByteArray bytes = QJsonDocument(result).toJson();
    std::fwrite(bytes.constData(), 1, size_t(bytes.size()), stdout);
    return passed ? 0 : 7;
}
