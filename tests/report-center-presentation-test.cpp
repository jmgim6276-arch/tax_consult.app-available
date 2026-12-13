#include <QtTest>
#include "integratedreportdocument.h"
#include "intermediaryrenderer.h"

class ReportCenterPresentationTest:public QObject {
    Q_OBJECT
private slots:
    void keepsBusinessReferencesAndReviewReminder(){
        const QString advice=QStringLiteral("<p>各项测算仅供参考，请结合实际业务和适用政策复核。</p>");
        const QString reference=QStringLiteral("<p>来源：企业提供的原版合同附件。</p>");
        const QString html=QStringLiteral("<section id='smart-tax-context'>")+reference+advice+"</section>";
        QJsonArray changes;
        QCOMPARE(IntegratedReportDocument::AudienceCopy("closure",html,&changes),html);
        QVERIFY(changes.isEmpty());
    }
    void intermediaryErrorsUseCustomerLanguage(){
        QString error;
        QVERIFY(IntermediaryReport::Render(QStringList{"<unsupported>example"},error).isEmpty());
        QVERIFY(!error.isEmpty());
        QVERIFY(!error.contains(QStringLiteral("原版")));
    }
    void removesOnlyRequestedAggregateContent(){
        const QString provenance=QStringLiteral("来源：cwtjzx.cpp::GenerateReport / qzxnewdlg.cpp::on_pushButton_calc_clicked。保留原版报告逻辑和措辞；未据此核准现行政策或个案适用性。");
        const QString closure=QStringLiteral("<html><head></head><body><p>原科目建议保留</p><section class='smart-tax-context' id='smart-tax-context'><h2>本次分析参数与口径</h2><p>科目口径保留</p><p>%1</p></section></body></html>").arg(provenance);
        const QString equity=QStringLiteral("<html><head></head><body><h2>原股权结论保留</h2><section class='smart-tax-context' id='smart-tax-context'><h2>本次分析参数与口径</h2><p>指定移除的股权口径</p><table><tr><td>第1号股东</td><td>50.00%</td></tr></table><p>来源：cwtjgq.cpp::GenerateReport / qgqsjdlg.cpp::on_pushButton_assess_clicked。</p></section></body></html>");
        IntegratedReportDraft draft;IntegratedReportSection a,b;
        a.id="closure";a.title=QStringLiteral("企业科目建议报告");a.status="ready";a.html=closure;
        b.id="equity";b.title=QStringLiteral("股权结构评估报告");b.status="ready";b.html=equity;
        draft.sections<<a<<b;QString error;QVERIFY2(IntegratedReportDocument::Build(draft,error),qPrintable(error));
        QVERIFY(draft.sections[0].html.contains(QStringLiteral("原科目建议保留")));
        QVERIFY(draft.sections[0].html.contains(QStringLiteral("科目口径保留")));
        QVERIFY(!draft.sections[0].html.contains(provenance));
        QVERIFY(draft.sections[1].html.contains(QStringLiteral("原股权结论保留")));
        QVERIFY(!draft.sections[1].html.contains("smart-tax-context"));
        QVERIFY(!draft.document.contains(QStringLiteral("指定移除的股权口径")));
        QCOMPARE(draft.presentationChanges.size(),2);
        QCOMPARE(IntegratedReportDocument::AudienceCopy("financial",equity),equity);
        // The source report strings remain available unchanged outside this copy.
        QVERIFY(closure.contains(provenance));QVERIFY(equity.contains("smart-tax-context"));
    }
};
QTEST_GUILESS_MAIN(ReportCenterPresentationTest)
#include "report-center-presentation-test.moc"
