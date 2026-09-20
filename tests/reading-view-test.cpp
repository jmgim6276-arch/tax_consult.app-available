#include "analysisresultwidget.h"
#include "analysisworkspace.h"
#include "readingview.h"
#include "analysisdetailcomposer.h"
#include "analysisbasiscomposer.h"
#include <QApplication>
#include <QClipboard>
#include <QComboBox>
#include <QElapsedTimer>
#include <QFile>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QStackedWidget>
#include <QTemporaryDir>
#include <QTextBlock>
#include <QTextBrowser>
#include <QToolButton>
#include <QtTest>

static AnalysisSummary Example(bool longText = true)
{
    AnalysisSummary summary;
    summary.analysisId = "synthetic-reading-one";
    summary.company = QStringLiteral("示例企业（合成数据）");
    summary.period = QStringLiteral("2026年二季度");
    summary.context = QStringLiteral("制造业 / 一般纳税人 / 小微企业 / 城区");
    summary.financialAdvantages << QStringLiteral("营业收入 1,234,567.89 元；本期增长 12.50%。");
    summary.financialRisks << QStringLiteral("应收账款需关注；本期净额 -12,000.00 元，零值 0.00 元。")
                           << QStringLiteral("缺少所有者权益明细；已识别的合计金额仍保留。<合成说明> & 原文");
    summary.financialActions << QStringLiteral("核对账龄及收款进度，保留原始凭据。");
    summary.financialConclusion = QStringLiteral("这是阅读界面验证使用的合成数据，不作为财税结论。\n各项金额、单位和说明保持原文。");
    if (longText) for (int i = 0; i < 40; ++i)
        summary.financialRisks << QStringLiteral("合成条目 %1：核对期末余额与明细账，检查本期与上期的变动情况，持续关注经营活动现金流量及回款进度。所有信息仅用于验证长正文的阅读、定位和复制。").arg(i + 1);
    summary.taxScore = 96;
    summary.taxTitle = QStringLiteral("税务分析（合成示例）");
    summary.taxConclusion = QStringLiteral("这段文字用于检查财务章节之后的税务定位与查找。");
    summary.taxAdvantages << QStringLiteral("原文中的 0%、-5% 与金额 9,999,999,999.99 元均应保留。");
    summary.taxRisks << QStringLiteral("关注申报口径与账面金额的一致性。");
    return summary;
}

class ReadingTests : public QObject
{
    Q_OBJECT
private slots:
    void contentsAndZoom();
    void findAndCopy();
    void identityAndSections();
    void emptyAndShort();
    void workspaceGeometry_data();
    void workspaceGeometry();
    void longDocument();
    void balanceDetails();
    void incomeDetails();
    void findingBasis();
};

void ReadingTests::findingBasis()
{
    AnalysisSummary summary=Example(false);
    FinancialStatementValues source;
    source.statement=QStringLiteral("利润表"); source.period=summary.period;
    source.unit=QStringLiteral("元"); source.unitState=FinancialUnitState::Known;
    source.currentColumn=QStringLiteral("本期金额"); source.comparisonColumn=QStringLiteral("上期金额");
    source.fileName="synthetic.xlsx"; source.sheetName=source.statement;
    // Every declared legacy rule must have an explicit registry entry. Supply
    // all income dependencies and leave balance dependencies missing on purpose.
    QSet<QString> keys;
    QSet<QString> ruleIds;
    for (int rule=ecwbb_adv_jlrgmd;rule<=ecwbb_weak_qtfldjrzc;++rule) {
        const auto reference=FinancialRuleReferenceFor(rule);
        QVERIFY(!reference.id.isEmpty()); QVERIFY(!ruleIds.contains(reference.id));
        ruleIds.insert(reference.id);
        for (const auto& key : reference.income) keys.insert(key);
    }
    for (const auto& key : keys) {
        FinancialValueRow row; row.key=key; row.label=row.originalItem=key;
        row.current.state=row.comparison.state=FinancialValueState::Present;
        row.current.value=key=="dyysr" ? 1200000 : key=="djlr" ? 120000 : 0;
        row.current.location="C4"; row.comparison.location="D4"; source.rows.append(row);
    }
    summary.incomeValues=source;
    summary.incomeDetails=AnalysisDetailComposer::Income(source,false);
    source.statement=QStringLiteral("资产负债表"); source.rows.clear();
    summary.balanceValues=source;
    summary.balanceDetails=AnalysisDetailComposer::Balance(source);
    CWZT_RESULT result;
    for (int rule=ecwbb_adv_jlrgmd;rule<=ecwbb_weak_qtfldjrzc;++rule) {
        result.weaknessRuleIds.push_back(rule);
        result.strListWeak << QStringLiteral("合成规则 %1 <原文> & 保留").arg(rule);
        result.strListWeakMS << QStringLiteral("仅验证关联、缺项与核准状态，不作为新规则。");
        result.strListYD << QStringLiteral("合成建议 %1").arg(rule);
        result.strListYDMS << QStringLiteral("建议原文 %1").arg(rule);
    }
    result.strEnding=summary.financialConclusion;
    result.weaknessRuleIds.push_back(-1);
    result.strListWeak << QStringLiteral("缺原始规则来源的合成记录");
    result.strListWeakMS << QStringLiteral("此记录只验证未知来源不会被伪装成已核准。");
    summary.financialRisks=result.strListWeak; summary.financialActions=result.strListYD;
    AnalysisDisplayMetric metric; metric.id="metric-net-margin"; metric.value="10.00"; metric.unit="%";
    metric.basis=QStringLiteral("本期净利润 ÷ 本期营业收入 × 100%"); summary.metrics.append(metric);
    summary.financialFindings=AnalysisBasisComposer::Compose(summary,result);
    QCOMPARE(summary.financialFindings.last().explanation,QStringLiteral("10.00%"));
    QVERIFY(FinancialRuleReferenceFor(-1).id.isEmpty());
    AnalysisResultWidget widget(new QWidget); widget.resize(1040,820); widget.show(); widget.SetSummary(summary);
    QApplication::processEvents();
    auto* browser=widget.findChild<QTextBrowser*>("analysisSummaryBrowser");
    auto* back=widget.findChild<QToolButton*>("readingBack");
    const QString text=browser->toPlainText();
    QVERIFY(text.contains(QStringLiteral("待核准")) && text.contains(QStringLiteral("源表未识别到该项目行")));
    QSet<QString> anchors, links;
    for (QTextBlock block=browser->document()->begin();block.isValid();block=block.next())
        for (auto it=block.begin();!it.atEnd();++it) {
            const auto format=it.fragment().charFormat();
            for (const auto& anchor : format.anchorNames()) anchors.insert(anchor);
            if (!format.anchorHref().isEmpty()) links.insert(format.anchorHref());
        }
    for (const auto& link : links) QVERIFY2(link.startsWith('#') && anchors.contains(link.mid(1)),qPrintable(link));
    for (const auto& finding : summary.financialFindings) {
        QVERIFY(anchors.contains(finding.id));
        if (finding.ruleId.startsWith("untracked-")) {
            QVERIFY(finding.evidence.isEmpty());
            QCOMPARE(finding.approvalStatus,QStringLiteral("待核准"));
            QVERIFY(finding.calculation.contains(QStringLiteral("未记录")));
        } else QVERIFY(!finding.evidence.isEmpty());
        QVERIFY(!finding.period.isEmpty() && !finding.context.isEmpty());
    }
    QVERIFY(!back->isEnabled());
    QVERIFY(browser->find(QStringLiteral("合成规则 0")));
    const int start=browser->verticalScrollBar()->value();
    const int cursor=browser->textCursor().position();
    // The signal used by both keyboard and mouse activation invokes the real
    // internal-link handler, without relying on screen coordinates.
    browser->anchorClicked(QUrl("#basis-net-margin"));
    QVERIFY(browser->textCursor().block().text().contains(QStringLiteral("净利率取数")));
    const int basisPosition=browser->verticalScrollBar()->value();
    browser->anchorClicked(QUrl("#fin.is.djlr"));
    QVERIFY(browser->textCursor().block().text().contains("djlr"));
    widget.SetSummary(summary); // same snapshot retains nested navigation history
    back->click(); QCOMPARE(browser->verticalScrollBar()->value(),basisPosition);
    back->click(); QCOMPARE(browser->verticalScrollBar()->value(),start);
    QCOMPARE(browser->textCursor().position(),cursor); QVERIFY(!back->isEnabled());
    browser->anchorClicked(QUrl("#missing-target")); QVERIFY(!back->isEnabled());
    browser->anchorClicked(QUrl("https://example.invalid/#fin.is.djlr")); QVERIFY(!back->isEnabled());
    const int block=browser->cursorForPosition(QPoint(4,4)).blockNumber();
    browser->anchorClicked(QUrl("#basis-net-margin"));
    widget.findChild<ReadingView*>()->SetZoomPercent(200);
    back->click(); QVERIFY(qAbs(browser->cursorForPosition(QPoint(4,4)).blockNumber()-block)<=1);
    QCOMPARE(browser->toPlainText(),text);
    browser->anchorClicked(QUrl("#basis-net-margin"));
    summary.analysisId="next-basis"; widget.SetSummary(summary); QVERIFY(!back->isEnabled());
}

void ReadingTests::incomeDetails()
{
    FinancialStatementValues source;
    source.statement=QStringLiteral("利润表"); source.period=QStringLiteral("2026年第二季度");
    source.unit=QStringLiteral("万元"); source.unitState=FinancialUnitState::Known;
    source.currentColumn=QStringLiteral("本期金额"); source.comparisonColumn=QStringLiteral("本年累计金额");
    source.fileName="synthetic.xlsx"; source.sheetName=source.statement;
    const QStringList keys={"dyysr","djlr","dcwfy","dyffy"};
    const QStringList labels={QStringLiteral("营业收入"),QStringLiteral("净利润"),QStringLiteral("财务费用"),QStringLiteral("研发费用")};
    for (int i=0;i<keys.size();++i) {
        FinancialValueRow row;
        row.key=keys[i]; row.label=row.originalItem=labels[i];
        row.current.state=row.comparison.state=FinancialValueState::Present;
        row.current.value=i==0 ? 30 : i==1 ? -1.5 : 0;
        row.comparison.value=i==0 ? 55 : 0;
        row.current.location=QStringLiteral("C%1").arg(i+4); row.comparison.location=QStringLiteral("D%1").arg(i+4);
        if (i==3) { row.current.state=FinancialValueState::MissingRow; row.current.location.clear(); }
        source.rows.append(row);
    }
    AnalysisSummary summary=Example(false);
    summary.incomeDetails=AnalysisDetailComposer::Income(source,true);
    AnalysisResultWidget widget(new QWidget);
    widget.resize(1040,820); widget.show(); widget.SetSummary(summary);
    QApplication::processEvents();
    auto* browser=widget.findChild<QTextBrowser*>("analysisSummaryBrowser");
    const QString content=browser->toPlainText();
    QVERIFY(content.contains(QStringLiteral("比较期 / 本年累计金额")));
    QVERIFY(content.contains(QStringLiteral("不代表同比或环比")));
    QVERIFY(content.contains("30.00") && content.contains("-1.50") && content.contains("0.00"));
    QVERIFY(content.contains(QStringLiteral("源表未识别到该项目行")));
    for (auto* button : widget.findChildren<QToolButton*>("readingSection"))
        if (button->text()==QStringLiteral("收入利润明细")) button->click();
    QVERIFY(browser->textCursor().block().text().contains(QStringLiteral("收入、成本、费用与利润明细")));
    QVERIFY(browser->find(QStringLiteral("-1.50")));
    browser->copy(); QCOMPARE(QApplication::clipboard()->text(),QStringLiteral("-1.50"));
    const int position=browser->verticalScrollBar()->value();
    widget.SetSummary(summary); QCOMPARE(browser->verticalScrollBar()->value(),position);
    widget.findChild<ReadingView*>()->SetZoomPercent(200); QCOMPARE(browser->toPlainText(),content);
}

void ReadingTests::balanceDetails()
{
    FinancialStatementValues source;
    source.statement=QStringLiteral("资产负债表"); source.period=QStringLiteral("2025年度");
    source.unit=QStringLiteral("元"); source.unitState=FinancialUnitState::Known;
    source.currentColumn=QStringLiteral("期末余额"); source.comparisonColumn=QStringLiteral("年初余额");
    source.fileName="synthetic.xlsx"; source.sheetName=source.statement;
    for (int i=0;i<100;++i) {
        FinancialValueRow row;
        row.label=row.key=QStringLiteral("合成长期明细项目 %1 <原名> & 核对").arg(i);
        row.originalItem=row.label; row.group=QStringLiteral("非流动资产");
        row.current.state=row.comparison.state=FinancialValueState::Present;
        row.current.value=i; row.comparison.value=0;
        row.current.location=QStringLiteral("C%1").arg(i+5); row.comparison.location=QStringLiteral("D%1").arg(i+5);
        source.rows.append(row);
    }
    AnalysisSummary summary=Example(false);
    summary.balanceDetails=AnalysisDetailComposer::Balance(source);
    AnalysisResultWidget widget(new QWidget);
    widget.resize(1040,820); widget.show(); widget.SetSummary(summary);
    QApplication::processEvents();
    auto* browser=widget.findChild<QTextBrowser*>("analysisSummaryBrowser");
    const QString content=browser->toPlainText();
    QVERIFY(content.contains(QStringLiteral("合成长期明细项目 99 <原名> & 核对")));
    QVERIFY(content.contains(QStringLiteral("期初金额 / 年初余额")));
    QVERIFY(content.contains(QStringLiteral("期末金额 / 期末余额")));
    QVERIFY(content.contains(QStringLiteral("源表未识别到该项目行")));
    QVERIFY(content.contains(QStringLiteral("比较基数为零，变动率不可计算")));
    QVERIFY(content.contains("C104") && content.contains("D104"));
    for (auto* button : widget.findChildren<QToolButton*>("readingSection"))
        if (button->text()==QStringLiteral("资产负债明细")) button->click();
    QVERIFY(browser->textCursor().block().text().contains(QStringLiteral("资产、负债与所有者权益明细")));
    QVERIFY(browser->find(QStringLiteral("合成长期明细项目 99")));
    browser->copy();
    QCOMPARE(QApplication::clipboard()->text(),QStringLiteral("合成长期明细项目 99"));
    const int position=browser->verticalScrollBar()->value();
    widget.SetSummary(summary);
    QCOMPARE(browser->verticalScrollBar()->value(),position);
    widget.findChild<ReadingView*>()->SetZoomPercent(200);
    QCOMPARE(browser->toPlainText(),content);
    widget.findChild<QToolButton*>("readingFind")->click();
    auto* query=widget.findChild<QLineEdit*>("readingQuery");
    query->setText(QStringLiteral("合成长期明细项目 99"));
    widget.findChild<ReadingView*>()->SetZoomPercent(100);
    widget.findChild<ReadingView*>()->SetZoomPercent(200);
    QTest::qWait(50);
    QCOMPARE(browser->extraSelections().size(),1);
    const auto match=browser->extraSelections().first().cursor;
    QTextCursor start=match; start.setPosition(match.selectionStart());
    QVERIFY(browser->cursorRect(start).top()>=0);
    QVERIFY(browser->cursorRect(match).bottom()<browser->viewport()->height());
    QCOMPARE(browser->horizontalScrollBar()->maximum(),0);
    // A pending reveal must not undo an explicit chapter jump.
    query->setText(QStringLiteral("合成长期明细项目 98"));
    browser->anchorClicked(QUrl("#tax"));
    QTest::qWait(50);
    QVERIFY(browser->textCursor().block().text().startsWith(QStringLiteral("税务分析")));
    QVERIFY(browser->cursorRect(browser->textCursor()).top()>=0);
    summary.analysisId="next-details"; summary.balanceDetails.clear();
    widget.SetSummary(summary);
    QCOMPARE(browser->verticalScrollBar()->value(),0);
    QVERIFY(!browser->toPlainText().contains(QStringLiteral("合成长期明细项目 99")));
}

void ReadingTests::contentsAndZoom()
{
    AnalysisResultWidget widget(new QWidget);
    widget.resize(900, 720);
    widget.show();
    widget.SetSummary(Example(false));
    QApplication::processEvents();
    ReadingView* reader = widget.findChild<ReadingView*>();
    QTextBrowser* browser = widget.findChild<QTextBrowser*>("analysisSummaryBrowser");
    const QString original = browser->toPlainText();
    const AnalysisSummary summary = Example(false);
    for (const QString& text : summary.financialRisks + summary.financialAdvantages
         + summary.financialActions + summary.taxRisks + summary.taxAdvantages)
        QVERIFY2(original.contains(text), qPrintable(text));
    QVERIFY(original.contains(summary.financialConclusion));
    QVERIFY(original.contains(summary.taxConclusion));
    QVERIFY(original.contains(QStringLiteral("税务分析 · 96 分")));
    const QString originalHtml = browser->document()->toHtml();
    const qreal titleSize = browser->document()->begin().begin().fragment().charFormat().fontPointSize();
    reader->SetZoomPercent(200);
    QCOMPARE(browser->document()->begin().begin().fragment().charFormat().fontPointSize(), titleSize * 2);
    QCOMPARE(browser->toPlainText(), original);
    QVERIFY(!widget.findChild<QToolButton*>("readingZoomIn")->isEnabled());
    reader->SetZoomPercent(50);
    QCOMPARE(reader->ZoomPercent(), 80);
    QVERIFY(!widget.findChild<QToolButton*>("readingZoomOut")->isEnabled());
    reader->SetZoomPercent(100);
    QCOMPARE(browser->document()->toHtml(), originalHtml);
    // The only persisted preference is size, never the document identity or content.
    QCOMPARE(QSettings().allKeys(), QStringList() << "reading/zoomPercent");
    QCOMPARE(widget.ReportType(), QString("financial"));
    QCOMPARE(widget.Format(), QString("html"));
}

void ReadingTests::findAndCopy()
{
    AnalysisResultWidget widget(new QWidget);
    widget.resize(850, 760);
    widget.show();
    widget.activateWindow();
    widget.SetSummary(Example());
    QTextBrowser* browser = widget.findChild<QTextBrowser*>("analysisSummaryBrowser");
    QLineEdit* query = widget.findChild<QLineEdit*>("readingQuery");
    const QString original = browser->toPlainText();
    QApplication::processEvents();
    // Process show/activation events before assigning the Qt shortcut context.
    QApplication::setActiveWindow(&widget);
    browser->setFocus();
    QCOMPARE(QApplication::activeWindow(), static_cast<QWidget*>(&widget));
    QTest::keyClick(browser, Qt::Key_F, Qt::ControlModifier);
    QTRY_VERIFY(query->isVisible());
    QVERIFY(query->hasFocus());
    query->setText(QStringLiteral("合成条目"));
    QCOMPARE(browser->extraSelections().size(), 1);
    const int first = browser->extraSelections().first().cursor.selectionStart();
    QTest::keyClick(query, Qt::Key_Return);
    QVERIFY(browser->extraSelections().first().cursor.selectionStart() > first);
    QTest::keyClick(query, Qt::Key_Return, Qt::ShiftModifier);
    QCOMPARE(browser->extraSelections().first().cursor.selectionStart(), first);
    QTest::keyClick(query, Qt::Key_Return, Qt::ShiftModifier);
    QVERIFY(browser->extraSelections().first().cursor.selectionStart() > first);
    QVERIFY(widget.findChild<QLabel*>("readingMatchStatus")->text().contains(QStringLiteral("循环")));
    query->setText(QStringLiteral("-12,000.00"));
    QCOMPARE(browser->extraSelections().first().cursor.selectedText(), QString("-12,000.00"));
    query->setText(".*[missing]");
    QCOMPARE(browser->extraSelections().size(), 0);
    QCOMPARE(widget.findChild<QLabel*>("readingMatchStatus")->text(), QStringLiteral("未找到匹配内容"));
    query->setText(QStringLiteral("<合成说明> & 原文"));
    QCOMPARE(browser->extraSelections().size(), 1);
    browser->selectAll();
    browser->copy();
    QCOMPARE(QApplication::clipboard()->text(), original);
    browser->setFocus();
    QTest::keyClick(browser, Qt::Key_Escape);
    QVERIFY(!query->isVisible());
    QCOMPARE(browser->extraSelections().size(), 0);
    QCOMPARE(browser->toPlainText(), original);
    // Ctrl+F on an unrelated field is not captured by the reading view.
    QLineEdit outside(&widget);
    outside.show(); outside.setFocus();
    QTest::keyClick(&outside, Qt::Key_F, Qt::ControlModifier);
    QVERIFY(!query->isVisible());
}

void ReadingTests::identityAndSections()
{
    AnalysisResultWidget widget(new QWidget);
    widget.resize(850, 740);
    widget.show();
    AnalysisSummary summary = Example();
    widget.SetSummary(summary);
    QApplication::processEvents();
    QTextBrowser* browser = widget.findChild<QTextBrowser*>("analysisSummaryBrowser");
    ReadingView* reader = widget.findChild<ReadingView*>();
    const QList<QToolButton*> sections = widget.findChildren<QToolButton*>("readingSection");
    QCOMPARE(sections.size(), 6);
    sections.first()->click();
    QVERIFY(browser->textCursor().block().text().startsWith(QStringLiteral("关键指标")));
    sections.last()->click();
    QVERIFY(browser->textCursor().block().text().startsWith(QStringLiteral("税务分析")));
    QVERIFY(browser->verticalScrollBar()->value() > 0);
    browser->verticalScrollBar()->setValue(browser->verticalScrollBar()->maximum() / 2);
    const int position = browser->verticalScrollBar()->value();
    widget.SetSummary(summary);
    QCOMPARE(browser->verticalScrollBar()->value(), position);
    const int paragraph = browser->cursorForPosition(QPoint(4, 4)).blockNumber();
    reader->SetZoomPercent(200);
    QVERIFY(qAbs(browser->cursorForPosition(QPoint(4, 4)).blockNumber() - paragraph) <= 1);
    widget.findChild<QToolButton*>("readingFind")->click();
    widget.findChild<QLineEdit*>("readingQuery")->setText(QStringLiteral("合成条目"));
    summary.analysisId = "next-company";
    widget.SetSummary(summary);
    QCOMPARE(browser->verticalScrollBar()->value(), 0);
    QVERIFY(widget.findChild<QLineEdit*>("readingQuery")->text().isEmpty());
    QCOMPARE(browser->extraSelections().size(), 0);
    QVERIFY(!widget.findChild<QLineEdit*>("readingQuery")->isVisible());
    QCOMPARE(reader->ZoomPercent(), 200);
    reader->SetZoomPercent(100);
}

void ReadingTests::workspaceGeometry_data()
{
    QTest::addColumn<QSize>("size");
    QTest::addColumn<bool>("longCompany");
    QTest::newRow("minimum") << QSize(1120, 720) << false;
    QTest::newRow("default") << QSize(1360, 860) << false;
    QTest::newRow("long-company") << QSize(1120, 720) << true;
}

void ReadingTests::emptyAndShort()
{
    AnalysisResultWidget widget(new QWidget);
    widget.SetSummary(AnalysisSummary());
    QTextBrowser* browser = widget.findChild<QTextBrowser*>();
    QCOMPARE(browser->toPlainText().count(QStringLiteral("本次分析未列出该类事项")), 5);
    ReadingView* reader = widget.findChild<ReadingView*>();
    reader->SetHtml(QStringLiteral("<p>短文 -1.00 元，0%。</p>"), "short");
    const QString plain = browser->toPlainText();
    reader->SetZoomPercent(200);
    QCOMPARE(browser->toPlainText(), plain);
    reader->SetHtml(QString(), "empty");
    QVERIFY(browser->toPlainText().isEmpty());
    reader->SetZoomPercent(100);
}

void ReadingTests::workspaceGeometry()
{
    QFETCH(QSize, size);
    QFETCH(bool, longCompany);
    QWidget window;
    QHBoxLayout* layout = new QHBoxLayout(&window);
    layout->setContentsMargins(0, 0, 0, 0);
    QWidget* sidebar = new QWidget;
    sidebar->setFixedWidth(248);
    layout->addWidget(sidebar);
    QScrollArea* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    layout->addWidget(scroll);
    QList<FileRequirement> files;
    files << FileRequirement("financial-statements", QStringLiteral("财务报表"), QString(), QStringList() << "xlsx");
    AnalysisWorkspace* workspace = new AnalysisWorkspace(AnalysisModuleDefinition("financial-statements", QStringLiteral("财务报表分析"), QString(), files));
    scroll->setWidget(workspace);
    AnalysisResultWidget* result = workspace->findChild<AnalysisResultWidget*>();
    AnalysisSummary summary = Example();
    if (longCompany) summary.company = QStringLiteral("用于验证换行的超长企业名称（合成数据）").repeated(4);
    summary.analyzedAt = QDateTime::currentDateTime();
    for (int i = 0; i < 9; ++i) {
        AnalysisDisplayMetric metric;
        metric.label = QStringLiteral("合成指标 %1").arg(i);
        metric.value = "-1234567.89"; metric.unit = QStringLiteral("万元");
        metric.basis = QStringLiteral("利润表本期金额"); metric.source = QStringLiteral("利润表 / 本期金额 / 合成项目");
        if (i == 8) { metric.value.clear(); metric.unavailableReason = QStringLiteral("源模型未区分真实零值与缺项，请核对源表"); }
        summary.metrics.append(metric);
    }
    quint64 reviewId = 0;
    QObject::connect(workspace, &AnalysisWorkspace::ReviewRequested,
        [&](const QString&, quint64 id, const QStringList&, const AnalysisParameters&) { reviewId = id; });
    workspace->SetPreviewReadyState({"synthetic.xlsx"});
    workspace->findChild<QPushButton*>("primaryButton")->click();
    QVERIFY(reviewId > 0);
    workspace->SetAnalysisReady(reviewId, summary);
    result->SetExportStatus(QStringLiteral("合成报告已生成"), true);
    window.resize(size);
    window.show();
    QApplication::processEvents();
    QCOMPARE(window.size(), size);
    qInfo() << "geometry" << size << scroll->viewport()->size() << workspace->size()
            << workspace->minimumSize() << workspace->minimumSizeHint()
            << result->minimumSizeHint() << result->size()
            << result->findChild<QTextBrowser*>()->size()
            << "reading viewport" << result->findChild<QTextBrowser*>()->viewport()->size();
    QCOMPARE(scroll->verticalScrollBar()->maximum(), 0);
    QVERIFY(result->findChild<QTextBrowser*>()->viewport()->height() >= 160);
    QVERIFY(result->findChild<QTextBrowser*>()->viewport()->width() <= 840);
    result->findChild<QToolButton*>("readingFind")->click();
    result->findChild<ReadingView*>()->SetZoomPercent(200);
    QApplication::processEvents();
    QCOMPARE(scroll->verticalScrollBar()->maximum(), 0);
    QVERIFY(result->findChild<QPushButton*>("exportReportButton")->isVisible());
    QVERIFY(result->findChild<QLineEdit*>("readingQuery")->width() >= 70);
    result->findChild<ReadingView*>()->SetZoomPercent(100);
    result->findChild<QPushButton*>("secondaryButton")->click();
    QApplication::processEvents();
    QCOMPARE(scroll->horizontalScrollBar()->maximum(), 0);
    QVERIFY(workspace->findChild<QLabel*>("recentAnalysisMetadata")->text().contains(summary.company));
    QVERIFY(workspace->findChild<QPushButton*>("openRecentAnalysisButton")->isVisible());
    scroll->verticalScrollBar()->setValue(scroll->verticalScrollBar()->maximum());
    QPushButton* analyze = workspace->findChild<QPushButton*>("primaryButton");
    const QRect buttonRect(analyze->mapTo(scroll->viewport(), QPoint()), analyze->size());
    QVERIFY(scroll->viewport()->rect().contains(buttonRect));
}

void ReadingTests::longDocument()
{
    QTextBrowser* browser = new QTextBrowser;
    ReadingView view(browser);
    view.resize(800, 500); view.show();
    QString html;
    for (int i = 0; i < 1000; ++i) html += QStringLiteral("<p>合成明细 %1：金额 -123,456.78 元，比例 12.50%，原文与说明完整保留。</p>").arg(i);
    QElapsedTimer time; time.start();
    view.SetHtml(html, "large");
    const qint64 loadMs = time.elapsed();
    const QString original = browser->toPlainText();
    time.restart();
    view.findChild<QToolButton*>("readingFind")->click();
    view.findChild<QLineEdit*>("readingQuery")->setText(QStringLiteral("合成明细 999"));
    const qint64 findMs = time.elapsed();
    QCOMPARE(browser->extraSelections().size(), 1);
    time.restart(); view.SetZoomPercent(200);
    const qint64 zoomMs = time.elapsed();
    QCOMPARE(browser->toPlainText(), original);
    qInfo("1000 paragraphs: load=%lldms, find=%lldms, zoom=%lldms", loadMs, findMs, zoomMs);
    view.SetZoomPercent(100);
}

int main(int argc, char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    QTemporaryDir settings;
    app.setOrganizationName("CaishuiReadingTests");
    app.setApplicationName("BriefReading");
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, settings.path());
    QFile style(":/styles/styles.qss");
    if (!style.open(QIODevice::ReadOnly)) return 2;
    app.setStyleSheet(QString::fromUtf8(style.readAll()));
    app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
    if (app.arguments().contains("--preview")) {
        AnalysisResultWidget widget(new QLabel(QStringLiteral("合成数据试读 · 导出操作不启用")));
        widget.setWindowTitle(QStringLiteral("分析简报阅读试读（合成数据）"));
        widget.resize(1060, 820);
        widget.SetSummary(Example());
        widget.findChild<QPushButton*>("exportReportButton")->setEnabled(false);
        QObject::connect(&widget, &AnalysisResultWidget::BackClicked, &widget, &QWidget::close);
        widget.show();
        return app.exec();
    }
    ReadingTests tests;
    return QTest::qExec(&tests, argc, argv);
}

#include "reading-view-test.moc"
