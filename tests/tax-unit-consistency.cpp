#include "swtjzb.h"
#include <QCoreApplication>
#include <QTextStream>
#include <cmath>

CWBB Fixture(double payable, bool wan)
{
    CWBB report;
    const double scale = wan ? 10000.0 : 1.0;
    report.zcfzb.strDW = report.lrb.strDW = wan ? QStringLiteral("万元") : QStringLiteral("元");
    const QStringList names{QStringLiteral("资产合计"), QStringLiteral("流动资产合计"),
        QStringLiteral("负债合计"), QStringLiteral("所有者权益合计"), QStringLiteral("应交税费"),
        QStringLiteral("应收账款"), QStringLiteral("存货"), QStringLiteral("未分配利润")};
    const double amounts[]{8000000, 6000000, 3000000, 5000000, payable, 1000000, 2000000, 1000000};
    for (int i = 0; i < names.size(); ++i)
    {
        ZCFZB_Item item; item.strName = names[i]; item.dqc = amounts[i]/scale; item.dqm = amounts[i]/scale;
        report.zcfzb.vecItem.push_back(item);
    }
    report.lrb.bHaveCSWHJSS = true;
    report.lrb.dyysr_bq = report.lrb.dyysr_sq = 100000000/scale;
    report.lrb.dyycb_bq = report.lrb.dyycb_sq = 60000000/scale;
    report.lrb.dxsfy_bq = report.lrb.dxsfy_sq = 20000000/scale;
    report.lrb.dglfy_bq = report.lrb.dglfy_sq = 10000000/scale;
    report.lrb.dlrze_bq = report.lrb.dlrze_sq = 10000000/scale;
    report.lrb.dsdsfy_bq = report.lrb.dsdsfy_sq = 1000000/scale;
    report.lrb.dsjjfj_bq = report.lrb.dsjjfj_sq = 500000/scale;
    report.lrb.dcswhjss_bq = report.lrb.dcswhjss_sq = 30000/scale;
    report.lrb.djlr_bq = report.lrb.djlr_sq = 9000000/scale;
    return report;
}

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    const double cases[]{-300000.01,-300000,-100,0,99.99,100,100.01,12345.67,299999.99,300000,300000.01};
    int checks = 0;
    for (double amount : cases)
        for (int industry : {0,4,9})
        {
            CWBB yuan = Fixture(amount, false), wan = Fixture(amount, true);
            SWFX_RESULT a, b; SWTJ_ZB engine;
            engine.GetZHFXZB(yuan, a, static_cast<ENUM_CWTJ_HY>(industry), eqylx_ybnsr, eqysx_xwqy, edq_sq);
            engine.GetZHFXZB(wan, b, static_cast<ENUM_CWTJ_HY>(industry), eqylx_ybnsr, eqysx_xwqy, edq_sq);
            const SWFX_UNIT left[]{a.sflzb,a.wl,a.srcbfy,a.syzqy,a.zc,a.yjsf,a.lrsyzb};
            const SWFX_UNIT right[]{b.sflzb,b.wl,b.srcbfy,b.syzqy,b.zc,b.yjsf,b.lrsyzb};
            bool equal = a.nfs == b.nfs;
            for (int i=0;i<7;++i) equal = equal && std::abs(left[i].dfs-right[i].dfs)<1e-6;
            if (!equal)
            {
                QTextStream(stderr) << "FAIL: same amount " << amount << " industry=" << industry
                    << " yuan=" << a.nfs << " wanyuan=" << b.nfs << endl;
                return 1;
            }
            if (wan.zcfzb.strDW != QStringLiteral("万元") || wan.lrb.dyysr_bq != 10000.0)
                return 2;
            ++checks;
        }
    QTextStream(stdout) << "PASS: " << checks << " same-amount unit cases including zero, negatives and thresholds; input preserved." << endl;
    return 0;
}
