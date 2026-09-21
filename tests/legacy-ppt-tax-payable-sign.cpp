#include "legacy-ppt/cwtjdcswppt.h"
#include "legacy-ppt/legacypptruntime.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
QDateTime g_timeStart=QDateTime::currentDateTime();
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=2)return 1;
    QDir root(QDir(app.arguments()[1]).absolutePath());if(!QDir().mkpath(root.absolutePath()))return 2;
    const double amounts[]={-10000,-100.01,-100,-99.99,-.01,0,.01,99.99,100,100.01,10000};
    const double prior[]={0,100,-100};int cases=0,cards=0,failures=0;
    for(int variant=0;variant<11;++variant)for(bool yuan:{false,true})for(bool cumulative:{false,true})for(int previous=0;previous<3;++previous)
    {
        CWBB report;report.zcfzb.strDW=report.lrb.strDW=yuan?QStringLiteral("元"):QStringLiteral("万元");
        report.zcfzb.strQCName=QStringLiteral("期初金额");report.zcfzb.strQMName=QStringLiteral("期末金额");
        report.lrb.strSQName=cumulative?QStringLiteral("本年累计金额"):QStringLiteral("上期金额");report.lrb.strBQName=QStringLiteral("本期金额");
        report.lrb.bSQIsBNLJ=cumulative;
        ZCFZB_Item item;item.strName=QStringLiteral("应交税费");item.dqc=prior[previous];item.dqm=amounts[variant];report.zcfzb.vecItem.push_back(item);
        report.lrb.dyysr_bq=report.lrb.dsjjfj_bq=report.lrb.dsdsfy_bq=amounts[variant];
        report.lrb.dyysr_sq=report.lrb.dsjjfj_sq=report.lrb.dsdsfy_sq=prior[previous];
        std::vector<QString> lines;std::vector<int> deleted;QString error;LegacyPptRuntime::Begin(root.absolutePath());
        if(!CWTJ_DC_SW_ppt::GenYJSF(report,lines,deleted,error,ehy_QT,etheme_ppt_commercial,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 3;
        QJsonObject values;QJsonArray instructions;for(const QString& line:lines)
        {
            instructions.append(line);if(!line.trimmed().startsWith("replace_map_yjsfzb_"))continue;
            const int start=line.indexOf(" = {");if(start<0)return 4;
            QJsonParseError parse;const QJsonDocument json=QJsonDocument::fromJson(line.mid(start+3).toUtf8(),&parse);
            if(parse.error!=QJsonParseError::NoError||!json.isObject())return 5;
            const auto object=json.object();for(auto it=object.begin();it!=object.end();++it)values[it.key()]=it.value();
        }
        const QString name=QString("case-%1-%2-%3-%4").arg(variant).arg(yuan?1:0).arg(cumulative?1:0).arg(previous);
        const bool visible=amounts[variant]!=0||prior[previous]!=0;
        if(visible)
        {
            for(int card=1;card<=4;++card)
            {
                const double expected=card==1?amounts[variant]:cumulative?prior[previous]:amounts[variant];
                const QString key=QString::number(card)+"-2";if(!values.contains(key))return 6;
                const QString amount=values[key].toString();
                if(amount.contains('-')!=(expected<0))
                {++failures;if(failures<=3)QTextStream(stderr)<<"FAIL minus sign: "<<name<<" card="<<card<<endl;}
                ++cards;
            }
        }
        else if(!values.isEmpty())return 7;
        QFile file(root.absoluteFilePath(name+".json"));if(!file.open(QIODevice::WriteOnly))return 8;
        file.write(QJsonDocument(QJsonObject{{"values",values},{"lines",instructions},{"visible",visible},
            {"current",amounts[variant]},{"previous",prior[previous]},{"yuan",yuan},{"cumulative",cumulative}}).toJson());++cases;
    }
    QTextStream(stdout)<<"Checked "<<cases<<" actual report branches, "<<cards<<" cards; lost signs="<<failures<<endl;
    return cases==132&&cards==512&&failures==0?0:9;
}
