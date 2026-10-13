#include "legacy-ppt/cwtjdcswppt.h"
#include "legacy-ppt/cwtjbaseppt.h"
#include "legacy-ppt/legacypptruntime.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
#include <random>
QDateTime g_timeStart=QDateTime::currentDateTime();
static std::mt19937 generator;
int TaxRateOracleRandom(int maximum){return std::uniform_int_distribution<int>(0,maximum)(generator);}
bool Save(const QString& path,const QByteArray& bytes){QFile f(path);return f.open(QIODevice::WriteOnly)&&f.write(bytes)==bytes.size();}
QJsonArray Table(const std::vector<QStringList>& rows){QJsonArray result;for(auto row:rows)result<<QJsonArray::fromStringList(row);return result;}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=2)return 1;QDir root(QDir(app.arguments()[1]).absolutePath());QDir().mkpath(root.absolutePath());
    Save(root.absoluteFilePath("table-helper.py"),(CWTJ_Base_ppt::InsertTableFun()+"\n"+CWTJ_Base_ppt::ReplaceTableContent()+"\n"+CWTJ_Base_ppt::AdjustTableRowHeights()).toUtf8());
    int cases=0,bad=0;
    for(int mode=0;mode<3;++mode)for(bool cumulative:{false,true})for(bool yuan:{false,true})for(int count:{1,4})for(int seed=0;seed<4;++seed)
    {
        const QString path=root.absoluteFilePath(QString("case-%1-%2-%3-%4-%5").arg(mode).arg(cumulative?1:0).arg(yuan?1:0).arg(count).arg(seed));
        QDir().mkpath(path+"/report/pic");LegacyPptRuntime::Begin(path);generator.seed(seed);CWBB report;const double factor=yuan?10000:1;
        report.lrb.strDW=report.zcfzb.strDW=yuan?QStringLiteral("元"):QStringLiteral("万元");report.lrb.bSQIsBNLJ=cumulative;
        report.lrb.strSQName=cumulative?QStringLiteral("本年累计金额"):QStringLiteral("上年同期金额");report.lrb.strBQName=QStringLiteral("本期金额");
        const double revenue=(mode==0?0:mode==1?100:-100)*factor;
        report.lrb.dyysr_sq=cumulative?revenue:300*factor;report.lrb.dyysr_bq=cumulative?300*factor:revenue;
        report.lrb.dyycb_sq=report.lrb.dyycb_bq=20*factor;
        report.lrb.dxsfy_sq=10*factor;report.lrb.dxsfy_bq=15*factor;
        if(count==4){report.lrb.dglfy_sq=20*factor;report.lrb.dglfy_bq=25*factor;report.lrb.dcwfy_sq=-2*factor;report.lrb.dcwfy_bq=-3*factor;
            report.lrb.dyffy_sq=30*factor;report.lrb.dyffy_bq=35*factor;}
        // Ensure the cumulative one-expense case also has a selectable finding.
        report.lrb.dsjjfj_sq=report.lrb.dsjjfj_bq=factor;
        const auto industry=static_cast<ENUM_CWTJ_HY>(seed);const auto taxpayer=static_cast<ENUM_CWBB_QYLX>(seed%2);
        std::vector<ENUM_CWBB_SRCB_SWFX> findings;std::vector<QStringList> first,second;std::vector<QString> lines;std::vector<int> deleted;QString error;
        if(!CWTJ_DC_SW_ppt::GenSRCBFYPng(report,findings,first,second,error,industry,etheme_ppt_commercial,taxpayer,eqysx_ybqy,edq_sq)||findings.size()!=2)return 2;
        if(!CWTJ_DC_SW_ppt::GenSRCBFY(report,findings,first,second,lines,deleted,error,industry,etheme_ppt_commercial,taxpayer,eqysx_ybqy,edq_sq))return 3;
        bool valid=second.size()>1;for(const auto& row:second)valid=valid&&row.size()==(cumulative?3:5);
        if(mode==0)for(int i=1;i<int(second.size());++i)valid=valid&&second[i].last()==QStringLiteral("收入为0");
        if(!valid)++bad;
        QJsonArray instructions,pages,selected;for(auto line:lines)instructions<<line;for(int page:deleted)pages<<page;for(auto f:findings)selected<<int(f);
        Save(path+"/case.json",QJsonDocument(QJsonObject{{"lines",instructions},{"deleted",pages},{"first",Table(first)},{"second",Table(second)},
            {"cumulative",cumulative},{"zero",mode==0},{"decks",count==4&&seed==0},{"findings",selected}}).toJson());++cases;
    }
    QTextStream(stdout)<<"cases="<<cases<<" wrong_expense_table_shapes="<<bad<<endl;return bad?4:0;
}
