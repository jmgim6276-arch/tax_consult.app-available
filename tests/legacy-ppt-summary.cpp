#include "cwtjdccwppt.h"
#include <QCoreApplication>
#include <QTextStream>
#include <algorithm>

QDateTime g_timeStart = QDateTime::currentDateTime();

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    CWBB report;
    int failures = 0;
    // Exercise the real archived generator for every combination of the three
    // summary lists. Page indices refer to the unmodified forty-slide template.
    for (int mask = 0; mask < 8; ++mask)
    {
        CWZT_RESULT result;
        if (mask & 1) { result.strListAdv << "adv"; result.strListAdvMS << "adv-detail"; }
        if (mask & 2) { result.strListWeak << "risk"; result.strListWeakMS << "risk-detail"; }
        if (mask & 4) { result.strListYD << "action"; result.strListYDMS << "action-detail"; }
        CWTJ_DC_CW_ppt::s_cwztresult = result;
        vector<QString> lines;
        vector<int> deleted;
        QString error;
        const bool ok = CWTJ_DC_CW_ppt::GenSummaryAndEnding(report, lines, deleted, error, ehy_QT, etheme_ppt_commercial);
        const vector<int> expected = mask == 0 ? vector<int>{35, 36}
                : (mask & 1) ? vector<int>{36} : vector<int>{35};
        if (!ok || deleted != expected || (mask == 0 && !lines.empty()))
        {
            QTextStream(stderr) << "FAIL summary mask=" << mask << ": deleted";
            for (int page : deleted) QTextStream(stderr) << " " << page;
            QTextStream(stderr) << "; expected";
            for (int page : expected) QTextStream(stderr) << " " << page;
            QTextStream(stderr) << "\n";
            ++failures;
        }
        if (mask != 0)
        {
            QString generated;
            for (const QString& line : lines) generated += line + '\n';
            const QString selected = mask & 1 ? "prs.slides[35]" : "prs.slides[36]";
            if (!generated.contains(selected)) ++failures;
        }
    }
    if (failures) return 1;
    QTextStream(stdout) << "PASS all eight summary-list combinations; only original summary pages deleted" << endl;
    return 0;
}
