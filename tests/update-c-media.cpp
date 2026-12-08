// Link with the product objects so the probe exercises the real widgets.
#include "accountclient.h"
#include "accountlogindialog.h"
#include "analysisresultwidget.h"
#include "externalhelpassets.h"
#include "smarttaxworkspace.h"
#include <QApplication>
#include <QComboBox>
#include <QDir>
#include <QFileInfo>
#include <QGridLayout>
#include <QPushButton>
#include <QHelpEvent>
#include <QMovie>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QToolTip>
#include <QtTest/QTest>

static void check(bool value, const QString& reason)
{
    if (!value) { fprintf(stderr, "FAILED: %s\n",qPrintable(reason)); fflush(stderr); std::exit(7); }
}

static void capture(QWidget& view, const QString& dir, const QString& name)
{
    fprintf(stderr,"capture %s\n",qPrintable(name)); fflush(stderr);
    check(view.grab().save(dir + "/" + name + ".png"), name);
}

static void playback(QMovie* movie, const QString& alias)
{
    check(movie && movie->isValid() && movie->fileName() == ExternalHelpAssets::path(alias), alias);
    const auto frame = movie->currentFrameNumber();
    QElapsedTimer wait;
    wait.start();
    while (frame == movie->currentFrameNumber() && wait.elapsed() < 3500) QTest::qWait(10);
    check(frame != movie->currentFrameNumber(), "frame advance: " + alias);
}

int main(int argc, char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication app(argc, argv);
    check(argc == 2, "supply a capture directory");
    QStandardPaths::setTestModeEnabled(true);
    app.setOrganizationName("UpdateCIsolated");
    app.setApplicationName("MediaProbe");
    const auto dir = QString::fromLocal8Bit(argv[1]);
    check(QDir().mkpath(dir), "capture directory");
    QFile style(":/styles/styles.qss");
    check(style.open(QIODevice::ReadOnly), "product stylesheet");
    app.setStyleSheet(QString::fromUtf8(style.readAll()));
    check(!QFile::exists(":/original-help/kxczlogin.gif") && !QFile::exists(":/smart-tax/info/gzzc.gif"), "embedded media");
    QTemporaryDir state;
    WorkAuthorization authorization;
    AccountClient account(QUrl("https://example.invalid"),state.path(),false,&authorization);
    AccountLoginDialog login(&account);
    login.show();
    auto* logo = login.findChild<QWidget*>("accountLogo");
    check(logo && logo->isVisible() && !QImage(ExternalHelpAssets::path(":/original-help/kxczlogin.gif")).isNull(), "login art");
    capture(login,dir,"login");
    login.hide();

    SmartTaxWorkspace page;
    page.resize(1000,650);
    page.show();
    for (auto id : {QString("salary"), QString("annual-planning")}) {
        fprintf(stderr,"opening %s\n",qPrintable(id)); fflush(stderr);
        check(page.OpenScenario(id),id);
        QTest::qWait(100);
        const auto name = id == "salary" ? "salaryFieldHelp_salary" : "smartTaxFieldHelp_gross";
        QToolButton* help = nullptr;
        for (auto button : page.findChildren<QToolButton*>(name)) if (button->isVisible()) help = button;
        check(help && help->toolTip() == QStringLiteral("点击查看收入的6种组成"),id+" hover binding");
        const auto pos = help->rect().center();
        QHelpEvent event(QEvent::ToolTip,pos,help->mapToGlobal(pos));
        QApplication::sendEvent(help,&event);
        check(QToolTip::text() == help->toolTip(), id+" tooltip");
        QTest::qWait(120);
        for (QWidget* top : QApplication::topLevelWidgets())
            if (top->isVisible() && top->windowType() == Qt::ToolTip) capture(*top,dir,id+"-hover");
        check(QFileInfo::exists(dir+"/"+id+"-hover.png"),id+" tooltip capture");
        capture(page,dir,id);
        QToolTip::hideText();
        help->click();
        QTest::qWait(100);
        auto* dialog = page.findChild<QDialog*>("originalHelp_gzzc");
        check(dialog && dialog->isVisible(),id+" dialog");
        auto* movie = dialog->findChild<QMovie*>("originalHelpMovie");
        playback(movie,":/smart-tax/info/gzzc.gif");
        check(movie->frameCount() == 342, id+" original frame count");
        movie->setPaused(true);
        for (int i = 0; movie->currentFrameNumber() < 280 && i < 342; ++i)
            check(movie->jumpToNextFrame(), id+" illustration frame");
        QApplication::processEvents();
        capture(*dialog,dir,id+"-gif");
        fprintf(stderr,"captured %s\n",qPrintable(id)); fflush(stderr);
        dialog->close();
        QTest::qWait(350);
    }
    page.hide();
    auto appearance = new QWidget;
    auto tiles = new QGridLayout(appearance);
    auto theme = new QComboBox(appearance);
    theme->setObjectName("financialHtmlThemeCombo");
    tiles->addWidget(theme);
    AnalysisResultWidget report(appearance);
    report.resize(1000,650);
    report.show();
    check(report.findChild<QPushButton*>("exportReportButton") != nullptr, "native export button");
    capture(report,dir,"financial-report");
    const double scale = qgetenv("QT_SCALE_FACTOR").toDouble();
    check(qAbs(report.devicePixelRatioF() - scale) < 0.02, "device pixel ratio");
    fprintf(stderr,"passed media verification; dpr=%g\n",report.devicePixelRatioF());
}
