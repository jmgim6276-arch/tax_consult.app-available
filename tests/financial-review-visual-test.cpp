#include "mainwindow.h"
#include "analysisworkspace.h"
#include "analysisresultwidget.h"
#include "fileslotwidget.h"
#include "readingview.h"
#include "financialmetriclayout.h"
#include "financialmetriccard.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QListWidget>
#include <QPushButton>
#include <QLabel>
#include <QToolButton>
#include <QRadioButton>
#include <algorithm>
#include <QLineF>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>
#include <QVariantAnimation>
#include <QSignalSpy>
#include <QSet>

class FinancialReviewVisualTest : public QObject
{
    Q_OBJECT
    static void checkMotion(QWidget* surface, const QString& captureName, const QString& dir)
    {
        const auto animations=surface->findChildren<QVariantAnimation*>("reportMotionTimeline");
        QVERIFY(!animations.isEmpty());
        QList<QImage> samples;
        for (int moment : {0, 46, 92, 120, 184, 230, 276, 322, 368, 414, 460}) {
            for (auto* animation:animations) {
                QCOMPARE(animation->loopCount(),1);
                if (animation->state()==QAbstractAnimation::Running) animation->pause();
                animation->setCurrentTime(qRound(moment * animation->duration() / 460.0));
            }
            auto image=surface->grab().toImage();
            if (!dir.isEmpty()) QVERIFY(image.save(QDir(dir).filePath(captureName+QString::number(moment)+".png")));
            samples<<image;
        }
        QVERIFY(std::any_of(samples.begin()+1,samples.end(),[&](const QImage& image){return image!=samples.first();}));
        const auto assertStaticInk = [&](const QRect& logicalArea) {
            const qreal scale = surface->devicePixelRatioF();
            const QRect pixels(qRound(logicalArea.x() * scale), qRound(logicalArea.y() * scale),
                               qRound(logicalArea.width() * scale), qRound(logicalArea.height() * scale));
            QVERIFY(samples.first().rect().contains(pixels));
            const auto start = samples.first().copy(pixels);
            for (const auto& frame : samples) QVERIFY(start == frame.copy(pixels));
        };
        for (const auto* label : surface->findChildren<QLabel*>()) {
            if (!label->isVisible()) continue;
            assertStaticInk(QRect(label->mapTo(surface, QPoint()), label->size()));
        }
        if (const auto* button = qobject_cast<QPushButton*>(surface)) {
            assertStaticInk(static_cast<const ReportMotion::Button*>(button)->captionRect());
            if (button->objectName()==QStringLiteral("financialReportBack")) {
                const QColor corner=samples.first().pixelColor(0,0);
                QVERIFY2(corner.alpha()<32 || corner.saturation()<40,"Burgundy underpaint squared off the return pill");
            }
        }
        for (auto* animation:animations) animation->stop();
    }

    static void checkButton(QPushButton* button)
    {
        QVERIFY(button && button->isVisible());
        QVERIFY(button->rect().contains(static_cast<ReportMotion::Button*>(button)->captionRect()));
        QVERIFY(button->findChild<QVariantAnimation*>("reportMotionTimeline"));
        const QFontMetrics metrics(button->font());
        QVERIFY(metrics.width(button->text())+4<=button->contentsRect().width());
        QVERIFY(metrics.height()<=button->contentsRect().height());
    }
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
        finance->findChildren<FileSlotWidget*>().first()->SetFilePath(QStringLiteral("D:/anonymous/financial-fixture.xlsx"));
        FinancialPreviewData preview;
        preview.company = QStringLiteral("匿名测试企业有限公司");
        preview.period = QStringLiteral("2026年一季度");
        preview.amountUnit = QStringLiteral("万元");
        preview.values = {
            {QStringLiteral("收入金额"), 100000.0, false},
            {QStringLiteral("成本金额"), 500.0, false},
            {QStringLiteral("税金金额"), 0.18, false},
            {QStringLiteral("费用金额（期间费用）"), 1.98, false},
            {QStringLiteral("利润金额（利润总额）"), 1.84, false},
            {QStringLiteral("营业利润率"), 0.20444444, true},
            {QStringLiteral("毛利率"), 0.44444444, true},
            {QStringLiteral("净利率"), 0.15333333, true}
        };
        finance->SetFinancialPreview(validationId, preview);
        finance->SetValidationResult(validationId, true, QStringLiteral("匿名测试数据：用于界面验证，不是企业诊断结论"));
        QTest::qWait(1520);
        auto* overview=finance->findChild<QFrame*>("financialOverview");
        checkMotion(overview,"dashboard-phase-",directory);
        auto* reviewAction=finance->findChild<QPushButton*>("primaryButton");
        checkButton(reviewAction); checkMotion(reviewAction,"review-phase-",directory);
        const QList<QFrame*> cards = finance->findChild<QFrame*>("financialOverview")
            ->findChildren<QFrame*>("financialOverviewCard");
        QCOMPARE(cards.size(), 8);
        for (int i=0;i<cards.size();++i)
        {
            QFrame* card = cards.at(i);
            QVERIFY2(overview->rect().contains(card->geometry()), "Card escaped the financial overview");
            auto* title=card->findChild<QLabel*>("financialOverviewLabel");
            auto* help=card->findChild<QToolButton*>();
            auto* value=card->findChild<QLabel*>("financialOverviewValue");
            auto* unit=card->findChild<QLabel*>("financialOverviewUnit");
            QVERIFY(title && help && value && unit);
            QList<const QWidget*> parts{title,help,value,unit};
            const auto* glyph=card->findChild<QWidget*>("financialOverviewGlyph");
            const auto* icon=card->findChild<QWidget*>("financialOverviewIcon");
            QCOMPARE(glyph!=nullptr,i<5);
            QCOMPARE(icon!=nullptr,i<4);
            if (glyph) parts.append(glyph);
            if (icon) parts.append(icon);
            for (int a=0;a<parts.size();++a) {
                const QRect bounds=parts[a]->geometry();
                QVERIFY(card->rect().contains(bounds) && !bounds.isEmpty());
                for (int b=a+1;b<parts.size();++b) QVERIFY(!bounds.intersects(parts[b]->geometry()));
            }
            for (const auto* label:{title,value,unit}) {
                QVERIFY2(label->contentsRect().width()>=label->fontMetrics().width(label->text()),qPrintable(label->text()));
                QVERIFY(label->contentsRect().height()>=label->fontMetrics().height());
            }
            if (i>=5) {
                const QPointF center(card->width()/2.,card->height()/2.);
                const qreal hole=(qMin(card->width(),card->height())-6)*64./164;
                for (const auto* item:parts) {
                    const QRect bounds=item->geometry();
                    for (const QPoint& point : {bounds.topLeft(),bounds.topRight(),bounds.bottomLeft(),bounds.bottomRight()})
                        QVERIFY2(QLineF(center,point).length()<hole,"Text or help entered the colored ring");
                }
            }
            const auto item=preview.values.at(i);
            QCOMPARE(value->text(),QString::number(item.value*(item.percentage?100:1),'f',2));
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
        QTest::mouseClick(reviewAction, Qt::LeftButton);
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
        QVERIFY(!result->findChild<QPushButton*>("openGeneratedReportButton"));
        // Keep true export actions and their signal wiring, stop at the export
        // boundary so this visual test never invokes a file picker or Office.
        QVERIFY(QObject::disconnect(result, SIGNAL(ExportClicked()), finance, nullptr));
        QSignalSpy exports(result, &AnalysisResultWidget::ExportClicked);
        for (const auto* id:{"financialReportBack","exportReportButton","exportTaxReportButton"}) {
            auto* action=result->findChild<QPushButton*>(id);checkButton(action);checkMotion(action,QString::fromLatin1(id)+"-phase-",directory);
            if (id != QStringLiteral("financialReportBack")) {
                area->ensureWidgetVisible(action);
                QTest::mouseClick(action, Qt::LeftButton);
            }
        }
        QCOMPARE(exports.count(), 2);
        result->findChild<QRadioButton*>("reportPptMode")->click();
        QTest::qWait(70);
        QVERIFY(capture(QStringLiteral("desktop-results-ppt-1248.png")));
        window.resize(1360, 860);
        QTest::qWait(100);
        if(referenceFits())QCOMPARE(area->horizontalScrollBar()->maximum(), 0);
        if(referenceFits())QCOMPARE(area->verticalScrollBar()->maximum(), 0);
        QVERIFY(capture(QStringLiteral("wide-results-ppt-1360.png")));
        QTest::mouseClick(result->findChild<QPushButton*>("financialReportBack"), Qt::LeftButton);
        QTest::qWait(100);
        if(referenceFits())QCOMPARE(area->horizontalScrollBar()->maximum(), 0);
        if(referenceFits())QCOMPARE(area->verticalScrollBar()->maximum(), 0);
        QVERIFY(capture(QStringLiteral("wide-imported-1360.png")));
    }

    void responsiveMetricsAndActions()
    {
        // A scrollable workflow may be taller than the physical desktop. Use
        // a real child canvas so Windows does not clamp the canvas itself.
        QScrollArea viewport;
        QWidget board;
        viewport.setWidget(&board);
        auto* grid = new FinancialMetricLayout;
        board.setLayout(grid);
        QList<FinancialMetricCard*> cards;
        const double inputs[] = {1000000000.0, 5000000.0, -123456789.0, 0.0, 1.0, -0.25, 0.615, 1.2};
        for (int i = 0; i < 8; ++i) {
            auto* card = new FinancialMetricCard(i, QStringLiteral("匿名测试指标"), &board);
            card->SetValue(inputs[i], i >= 5, QStringLiteral("元"));
            grid->addWidget(card);
            cards.append(card);
        }
        viewport.resize(480, 360);
        viewport.show();
        QCoreApplication::processEvents();
        const int cardWidth = grid->minimumSize().width();
        for (const int columns : {1, 2, 4}) {
            const int width = columns * cardWidth + (columns - 1) * grid->spacing() + 2;
            board.resize(width, grid->heightForWidth(width));
            QCoreApplication::processEvents();
            QSet<int> positions;
            for (const auto* card : cards) {
                positions.insert(card->x());
                QVERIFY(board.rect().contains(card->geometry()));
                const auto* value = card->findChild<QLabel*>("financialOverviewValue");
                const auto* unit = card->findChild<QLabel*>("financialOverviewUnit");
                const auto* glyph = card->findChild<QWidget*>("financialOverviewGlyph");
                for (const auto* text : {value, unit}) {
                    QVERIFY(text->contentsRect().width() >= text->fontMetrics().width(text->text()));
                    QVERIFY(text->contentsRect().height() >= text->fontMetrics().height());
                    QVERIFY(card->rect().contains(text->geometry()));
                    if (glyph) QVERIFY(!glyph->geometry().intersects(text->geometry()));
                }
            }
            QCOMPARE(positions.size(), columns);
            qInfo("card layout width %d: %d columns, device scale %.2f", width, columns, board.devicePixelRatioF());
        }
        for (int index : {5, 6, 7}) {
            QCOMPARE(cards[index]->property("targetValue").toDouble(),inputs[index]);
            QCOMPARE(cards[index]->findChild<QLabel*>("financialOverviewValue")->text(),
                     QString::number(inputs[index]*100.0, 'f', 2));
        }
        for (auto action : {ReportMotion::Review, ReportMotion::Financial, ReportMotion::Tax, ReportMotion::Back}) {
            ReportMotion::Button button(QStringLiteral("生成报告"), action, viewport.viewport());
            button.show();
            auto* motion = button.findChild<QVariantAnimation*>("reportMotionTimeline");
            QVERIFY(motion);
            QTRY_COMPARE(motion->state(), QAbstractAnimation::Stopped);
            QCOMPARE(motion->currentTime(), motion->duration());
            QSignalSpy clicks(&button, &QPushButton::clicked);
            QTest::mouseClick(&button, Qt::LeftButton);
            QCOMPARE(clicks.count(), 1);
            button.setText(QStringLiteral("正在生成…"));
            button.adjustSize();
            checkButton(&button);
            button.setDisabled(true);
            QTest::mouseClick(&button, Qt::LeftButton);
            QCOMPARE(clicks.count(), 1);
        }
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
