#include "historicalpresentationsections.h"
#include "legacy-ppt/cwtjdccwppt.h"
#include "legacy-ppt/cwtjbaseppt.h"
#include "legacy-ppt/legacypptruntime.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <QTextStream>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSet>
#include <algorithm>

QDateTime g_timeStart = QDateTime::currentDateTime();
QString Literal(const QString& text)
{
    QJsonArray a; a.append(text);
    const QString json = QString::fromUtf8(QJsonDocument(a).toJson(QJsonDocument::Compact));
    return json.mid(1, json.size()-2);
}

bool WritePair(const QString& source, const QString& root, const QString& name,
               PresentationTemplatePlan plan, const std::vector<QString>& lines,
               const std::vector<int>& deleted, const QSet<int>& keep, QTextStream& script)
{
    QSet<int> omitted;
    for (int page = 0; page < 40; ++page) if (!keep.contains(page)) omitted.insert(page);
    // Independent original deletion decisions must agree before writing files.
    for (int page : deleted) if (keep.contains(page)) return false;
    for (int page : plan.deletedSlides) if (keep.contains(page)) return false;
    plan.deletedSlides = omitted.values().toVector();
    QString error;
    if (!NativePresentationTemplate::Write(source, QDir(root).filePath(name+"-native.pptx"), plan, error))
    { QTextStream(stderr) << name << ": " << error << endl; return false; }
    script << "def case_" << name << "():\n    prs = Presentation(" << Literal(source) << ")\n";
    for (const QString& line : lines) script << line << "\n";
    QList<int> indices = omitted.values(); std::sort(indices.begin(), indices.end(), std::greater<int>());
    for (int page : indices) script << CWTJ_Base_ppt::DeletePage(page) << "\n";
    script << "    prs.save(" << Literal(QDir(root).filePath(name+"-original.pptx")) << ")\ncase_" << name << "()\n";
    return true;
}

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    if (app.arguments().size() != 3) return 1;
    const QString templates = QDir(app.arguments()[1]).absolutePath(), root = QDir(app.arguments()[2]).absolutePath();
    if (!QDir().mkpath(root)) return 2;
    QTemporaryDir noCharts;
    if (!noCharts.isValid()) return 3;
    LegacyPptRuntime::Begin(noCharts.path());
    QFile oracle(QDir(root).filePath("oracle.py"));
    if (!oracle.open(QIODevice::WriteOnly)) return 4;
    QTextStream script(&oracle); script.setCodec("UTF-8");
    script << "import os\nfrom pptx import Presentation\nfrom pptx.util import Pt, Cm, Inches\nfrom pptx.dml.color import RGBColor\nfrom pptx.oxml import parse_xml\n";
    script << CWTJ_Base_ppt::ReplaceTableContent() << "\n" << CWTJ_Base_ppt::InsertTableFun() << "\n" << CWTJ_Base_ppt::AdjustTableRowHeights() << "\n";
    CWBB report;
    report.lrb.strBQName = QStringLiteral("本期金额"); report.lrb.strSQName = QStringLiteral("上年同期金额");
    const QStringList themes = {"commercial","dark","red","green","white"};
    for (int t = 0; t < themes.size(); ++t)
    {
        const auto theme = static_cast<ENUM_Report_Theme>(6+t);
        const QString source = QDir(templates).filePath("cw_"+themes[t]+".pptx");
        for (int sample = 0; sample < 10; ++sample)
        {
            const int mask = sample < 8 ? sample : 7, count = sample < 8 ? 1 : sample-6;
            CWZT_RESULT result;
            QStringList* titles[] = {&result.strListAdv,&result.strListWeak,&result.strListYD};
            QStringList* details[] = {&result.strListAdvMS,&result.strListWeakMS,&result.strListYDMS};
            for (int group = 0; group < 3; ++group)
                if (mask & (1 << group)) for (int row = 0; row < count; ++row)
                {
                    *titles[group] << QStringLiteral("合成标题%1-%2").arg(group).arg(row);
                    *details[group] << QStringLiteral("合成说明%1-%2，金额-1,234.50万元").arg(group).arg(row);
                }
            if (sample % 2) result.strEnding = QStringLiteral("合成结语");
            PresentationTemplatePlan plan; QString error;
            if (!HistoricalPresentationSections::FinancialSummary(result, plan, error)) return 5;
            CWTJ_DC_CW_ppt::s_cwztresult = result;
            std::vector<QString> lines; std::vector<int> deleted;
            if (!CWTJ_DC_CW_ppt::GenSummaryAndEnding(report, lines, deleted, error, ehy_QT, theme)) return 6;
            if (QVector<int>::fromStdVector(deleted) != plan.deletedSlides) return 7;
            QSet<int> keep{39}; if (mask) keep.insert(mask & 1 ? 35 : 36);
            const QString name = QString("summary_%1_%2").arg(themes[t]).arg(sample);
            if (!WritePair(source,root,name,plan,lines,deleted,keep,script)) return 8;
        }
        for (int columns : {4,6}) for (int count : {1,2,8,9,10,11,12,13})
        {
            std::vector<QStringList> rows;
            for (int r = 0; r < count; ++r)
            {
                QStringList row; row << QStringLiteral("指标%1").arg(r);
                for (int c = 1; c < columns; ++c) row << QString("%1.%2%").arg(r == 0 ? 0 : -r).arg(c);
                rows.push_back(row);
            }
            PresentationTemplatePlan plan; QString error;
            if (!HistoricalPresentationSections::FinancialIndicatorsTable(report, rows, plan, error)) return 9;
            std::vector<QString> lines; std::vector<int> deleted;
            if (!CWTJ_DC_CW_ppt::GenCWZB_fx(report,rows,lines,deleted,error,ehy_QT,theme)) return 10;
            if (QVector<int>::fromStdVector(deleted) != plan.deletedSlides) return 11;
            const QString name = QString("table_%1_%2_%3").arg(themes[t]).arg(columns).arg(count);
            if (!WritePair(source,root,name,plan,lines,deleted,QSet<int>{columns == 4 ? 33 : 34,39},script)) return 12;
        }
        QTextStream(stdout) << "PASS native summary and indicator table: " << themes[t] << endl;
    }
    PresentationTemplatePlan unchanged; unchanged.deletedSlides << 7;
    CWZT_RESULT invalid; invalid.strListAdv << "missing detail";
    QString error;
    if (HistoricalPresentationSections::FinancialSummary(invalid,unchanged,error) || error.isEmpty()
            || unchanged.deletedSlides != QVector<int>{7} || !unchanged.replacements.isEmpty()) return 13;
    std::vector<QStringList> mixed{QStringList{"1","2","3","4"},QStringList{"1","2","3"}};
    if (HistoricalPresentationSections::FinancialIndicatorsTable(report,mixed,unchanged,error) || error.isEmpty()
            || !unchanged.tables.isEmpty() || unchanged.deletedSlides != QVector<int>{7}) return 14;
    return 0;
}
