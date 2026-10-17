#include "analysisworkspace.h"
#include <QApplication>
#include <QTableWidget>
#include <QTabWidget>
#include <QPushButton>
#include <QDebug>
#include <QFile>
#include <QDir>
#include <QScrollArea>
#include <QFont>

int main(int argc, char** argv)
{
    QApplication application(argc, argv);
    application.setStyle("Fusion");
    application.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
    QFile style("app/styles.qss");
    if (style.open(QIODevice::ReadOnly)) application.setStyleSheet(QString::fromUtf8(style.readAll()));
    QList<FileRequirement> files;
    files << FileRequirement("purchase", QStringLiteral("进项发票"), QString(), {"xls", "xlsx"})
          << FileRequirement("sales", QStringLiteral("销项发票"), QString(), {"xls", "xlsx"});
    AnalysisWorkspace workspace(AnalysisModuleDefinition("purchase-sales-invoices",
        QStringLiteral("票据处理"), QString(), files));
    workspace.resize(1020, 748);
    workspace.show();
    application.processEvents();
    int failures = 0;
    const auto check = [&failures](bool passed, const char* message) {
        if (passed) qInfo("PASS: %s", message);
        else { qCritical("FAIL: %s", message); ++failures; }
    };
    QTableWidget* purchase = workspace.findChild<QTableWidget*>("invoicePurchaseDetailsTable");
    QTableWidget* sales = workspace.findChild<QTableWidget*>("invoiceSalesDetailsTable");
    check(purchase && sales, "purchase and sales tables exist");
    if (!purchase || !sales) return 1;
    check(purchase->horizontalHeaderItem(2)->text() == QStringLiteral("销方名称"),
          "purchase table identifies the supplier");
    check(sales->horizontalHeaderItem(2)->text() == QStringLiteral("购方名称"),
          "sales table identifies the customer");
    check(sales->mapTo(&workspace, QPoint()).y() < purchase->mapTo(&workspace, QPoint()).y(),
          "sales table precedes purchase table as in the reference");
    check(workspace.findChild<QPushButton*>("invoiceClearPurchase")
          && workspace.findChild<QPushButton*>("invoiceClearSales"),
          "each direction has an explicit clear action");
    check(purchase->minimumHeight() >= 160 && sales->minimumHeight() >= 160,
          "detail tables have useful reading space");
    const QString captures = QString::fromLocal8Bit(qgetenv("INVOICE_NATIVE_CAPTURE_DIR"));
    if (!captures.isEmpty()) {
        QDir().mkpath(captures);
        QScrollArea frame;
        frame.setWidgetResizable(true); frame.setWidget(&workspace);
        auto* tabs = workspace.findChild<QTabWidget*>("invoiceWorkflowTabs");
        for (int width : {1020, 1120}) {
            frame.resize(width, 748); frame.show();
            tabs->setCurrentIndex(1); application.processEvents();
            check(frame.grab().save(QDir(captures).filePath(QString("analysis-%1.png").arg(width))), "save analysis native capture");
            tabs->setCurrentIndex(0); application.processEvents();
            check(frame.grab().save(QDir(captures).filePath(QString("batch-%1.png").arg(width))), "save PDF native capture");
        }
        frame.takeWidget();
    }
    qInfo("RESULT: %d failures", failures);
    return failures ? 1 : 0;
}
