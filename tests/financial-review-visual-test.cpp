#include "mainwindow.h"
#include "analysisworkspace.h"
#include "analysisresultwidget.h"
#include "fileslotwidget.h"
#include "readingview.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QListWidget>
#include <QPushButton>
#include <QLabel>
#include <QToolButton>
#include <QRadioButton>
#include <QProgressBar>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>

class FinancialReviewVisualTest : public QObject
{
    Q_OBJECT
private slots:
    void referenceViewport()
    {
        QTemporaryDir settings;
        QSettings::setDefaultFormat(QSettings::IniFormat);
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, settings.path());
        qApp->setStyle(QStringLiteral("Fusion"));
        qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
        QFile style(QStringLiteral(":/styles/styles.qss"));
        QVERIFY(style.open(QIODevice::ReadOnly));
        qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
        MainWindow window;
        window.resize(1248, 828);
        window.show();
        QListWidget* navigation = window.findChild<QListWidget*>("moduleList");
        QVERIFY(navigation);
        for (int index = 0; index < navigation->count(); ++index)
            if (navigation->item(index)->data(Qt::UserRole).toString() == QStringLiteral("financial-statements"))
                navigation->setCurrentRow(index);
        AnalysisWorkspace* finance = nullptr;
        for (AnalysisWorkspace* candidate : window.findChildren<AnalysisWorkspace*>())
            if (candidate->ModuleId() == QStringLiteral("financial-statements")) finance = candidate;
        QVERIFY(finance);
        QScrollArea* area = nullptr;
        for (QWidget* ancestor = finance->parentWidget(); ancestor; ancestor = ancestor->parentWidget())
            if ((area = qobject_cast<QScrollArea*>(ancestor))) break;
        QVERIFY(area);
        const QString directory = QString::fromLocal8Bit(qgetenv("SYY_CAPTURE_DIR"));
        const auto capture = [&](const QString& name) {
            if (directory.isEmpty()) return true;
            return QDir().mkpath(directory) && window.grab().save(QDir(directory).filePath(name));
        };
        QTest::qWait(100);
        // A constrained physical monitor can clamp the requested logical window.
        // At full reference size the original zero-scroll contract still applies.
        const auto referenceFits=[&]{return window.width()>=1248 && window.height()>=828;};
        if(referenceFits())QCOMPARE(area->horizontalScrollBar()->maximum(), 0);
        if(referenceFits())QCOMPARE(area->verticalScrollBar()->maximum(), 0);
        QVERIFY(capture(QStringLiteral("desktop-empty-1248.png")));
        quint64 validationId = 0;
        quint64 reviewId = 0;
        connect(finance, &AnalysisWorkspace::ValidationRequested, finance,
                [&](const QString&, quint64 request, const QStringList&, const AnalysisParameters&) { validationId = request; });
        connect(finance, &AnalysisWorkspace::ReviewRequested, finance,
                [&](const QString&, quint64 request, const QStringList&, const AnalysisParameters&) { reviewId = request; });
        finance->findChildren<FileSlotWidget*>().first()->SetFilePath(QStringLiteral("C:/anonymous/financial-fixture.xlsx"));
        FinancialPreviewData preview;
        preview.company = QStringLiteral("匿名测试企业有限公司");
        preview.period = QStringLiteral("2026年一季度");
        preview.amountUnit = QStringLiteral("万元");
        preview.values = {
            {QStringLiteral("收入金额"), 9.0, false},
            {QStringLiteral("成本金额"), 5.0, false},
            {QStringLiteral("税金金额"), 0.18, false},
            {QStringLiteral("费用金额（期间费用）"), 1.98, false},
            {QStringLiteral("利润金额（利润总额）"), 1.84, false},
            {QStringLiteral("营业利润率"), 0.20444444, true},
            {QStringLiteral("毛利率"), 0.44444444, true},
            {QStringLiteral("净利率"), 0.15333333, true}
        };
        finance->SetFinancialPreview(validationId, preview);
        finance->SetValidationResult(validationId, true, QStringLiteral("匿名测试数据：用于界面验证，不是企业诊断结论"));
        QTest::qWait(1500);
        const QList<QFrame*> cards = finance->findChild<QFrame*>("financialOverview")
            ->findChildren<QFrame*>("financialOverviewCard");
        QCOMPARE(cards.size(), 8);
        for (QFrame* card : cards)
        {
            QLabel* title = card->findChild<QLabel*>("financialOverviewLabel");
            QToolButton* help = card->findChild<QToolButton*>();
            QVERIFY(title && help && !title->geometry().intersects(help->geometry()));
            const auto* value=card->findChild<QLabel*>("financialOverviewValue");
            const auto* unit=card->findChild<QLabel*>("financialOverviewUnit");
            const auto* bar=card->findChild<QProgressBar*>("financialOverviewBar");
            QVERIFY(value && unit && bar);
            for(const auto* item:QList<const QWidget*>{title,help,value,unit,bar}) {
                QVERIFY(card->rect().contains(item->geometry()));
                QVERIFY(item->width()>0 && item->height()>0);
            }
            for(const auto* text:{value,unit})
                QVERIFY2(text->fontMetrics().width(text->text())<=text->contentsRect().width(),
                         qPrintable(text->objectName()+": "+text->text()));
            QVERIFY(title->heightForWidth(title->width())<=title->height());
            QVERIFY(!value->geometry().intersects(unit->geometry()));
            QVERIFY(bar->geometry().top()>value->geometry().bottom());
            QCOMPARE(bar->height(),6);
            if(!referenceFits()) {
                area->ensureWidgetVisible(card,0,0);
                QCoreApplication::processEvents();
                const auto at=card->mapTo(area->viewport(),card->rect().center());
                QVERIFY(area->viewport()->rect().contains(at));
            }
        }
        if(referenceFits())QCOMPARE(area->horizontalScrollBar()->maximum(), 0);
        if(referenceFits())QCOMPARE(area->verticalScrollBar()->maximum(), 0);
        QVERIFY(capture(QStringLiteral("desktop-imported-1248.png")));
        finance->findChild<QPushButton*>("primaryButton")->click();
        QVERIFY(reviewId);
        AnalysisSummary summary;
        summary.analysisId = QStringLiteral("anonymous-visual-fixture");
        summary.company = preview.company;
        summary.period = preview.period;
        summary.context = QStringLiteral("软件/互联网 / 小规模纳税人 / 小微企业 / 县城、镇");
        summary.dashboardAmountUnit = preview.amountUnit;
        summary.dashboardValues = preview.values;
        summary.financialRisks << QStringLiteral("资产构成单一") << QStringLiteral("获利效率指标");
        summary.financialRiskDetails << QStringLiteral("匿名界面测试：资产结构需要结合原始财务报表、企业经营阶段和行业特点核对。本段仅用于展示完整说明的排版。")
            << QStringLiteral("匿名界面测试：收入、成本、税金和费用使用上方示例值，图形入场动效结束后固定为最终金额。");
        summary.financialActions << QStringLiteral("核对资产配置与费用构成");
        summary.financialActionDetails << QStringLiteral("匿名界面测试：结合企业经营资料核对资产分类与期间费用，不能仅凭可视化图形作经营决策。");
        summary.taxRisks << QStringLiteral("税务指标核对");
        summary.taxRiskDetails << QStringLiteral("匿名界面测试：结合本期申报表和适用优惠政策核对税务指标。本段不是新增税务规则或真实风险结论。");
        summary.financialConclusion = QStringLiteral("匿名界面测试：财务分析正文与税务分析正文连续展示，滚动正文不移动下方的主题选择面板。");
        summary.taxConclusion = QStringLiteral("匿名界面测试：具体结果以实际导入文件和最终确认的分析参数为准。");
        finance->SetAnalysisReady(reviewId, summary);
        QTest::qWait(100);
        if(referenceFits())QCOMPARE(area->horizontalScrollBar()->maximum(), 0);
        if(referenceFits())QCOMPARE(area->verticalScrollBar()->maximum(), 0);
        QVERIFY(capture(QStringLiteral("desktop-results-html-1248.png")));
        AnalysisResultWidget* result = finance->findChild<AnalysisResultWidget*>();
        QVERIFY(result);
        result->findChild<QRadioButton*>("reportPptMode")->click();
        QTest::qWait(70);
        QVERIFY(capture(QStringLiteral("desktop-results-ppt-1248.png")));
        window.resize(1360, 860);
        QTest::qWait(100);
        if(referenceFits())QCOMPARE(area->horizontalScrollBar()->maximum(), 0);
        if(referenceFits())QCOMPARE(area->verticalScrollBar()->maximum(), 0);
        QVERIFY(capture(QStringLiteral("wide-results-ppt-1360.png")));
        result->findChild<QPushButton*>("financialReportBack")->click();
        QTest::qWait(100);
        if(referenceFits())QCOMPARE(area->horizontalScrollBar()->maximum(), 0);
        if(referenceFits())QCOMPARE(area->verticalScrollBar()->maximum(), 0);
        QVERIFY(capture(QStringLiteral("wide-imported-1360.png")));
    }
};

int main(int argc, char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication application(argc, argv);
    application.setOrganizationName("CaishuiTests");
    application.setApplicationName("FinancialVisualReview");
    FinancialReviewVisualTest test;
    return QTest::qExec(&test, argc, argv);
}
#include "financial-review-visual-test.moc"
