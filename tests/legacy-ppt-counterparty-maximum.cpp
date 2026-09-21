#include "legacy-ppt/cwtjdcswppt.h"
#include "legacy-ppt/legacypptruntime.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTextStream>
QDateTime g_timeStart=QDateTime::currentDateTime();
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=2)return 1;
    QDir root(QDir(app.arguments()[1]).absolutePath());if(!QDir().mkpath(root.absolutePath()+"/report/pic"))return 2;
    const QStringList names={"应收账款","应收票据","预付账款","其他应收款","应付账款","应付票据","预收账款","其他应付款","合同负债"};
    int cases=0,failures=0;
    for(int count=0;count<=9;++count)for(int maximum=0;maximum<qMax(count,1);++maximum)for(int mode=0;mode<3;++mode)for(bool yuan:{false,true})
    {
        CWBB report;report.zcfzb.strDW=yuan?QStringLiteral("元"):QStringLiteral("万元");
        for(int i=0;i<count;++i){ZCFZB_Item item;item.strName=names[i];item.dqm=(mode==2?100:i==maximum?1000:10+i)*(mode==1?-1:1)*(yuan?10000:1);report.zcfzb.vecItem.push_back(item);}
        QString error,largest;int actual=0;std::vector<QString> labels,lines;std::vector<double> values;std::vector<int> deleted;
        const QString name=QString("case-%1-%2-%3-%4").arg(count).arg(maximum).arg(mode).arg(yuan?1:0);
        if(!QDir().mkpath(root.absoluteFilePath(name+"/report/pic")))return 2;
        LegacyPptRuntime::Begin(root.absoluteFilePath(name));
        if(!CWTJ_DC_SW_ppt::GenWLPng(report,actual,largest,labels,values,error,ehy_QT,etheme_ppt_commercial,eqylx_ybnsr,eqysx_ybqy,edq_sq))
        {QTextStream(stderr)<<name<<": "<<error<<endl;return 3;}
        if(actual!=count||int(labels.size())!=count||int(values.size())!=count)return 4;
        const bool card=count>=5&&count%2;
        const QString expected=card?names[mode==2?0:maximum]:QString();
        if(largest!=expected){++failures;if(failures<=3)QTextStream(stderr)<<"FAIL max count="<<count<<" position="<<maximum<<" mode="<<mode<<endl;}
        if(!CWTJ_DC_SW_ppt::GenWL(report,actual,largest,labels,values,lines,deleted,error,ehy_QT,etheme_ppt_commercial,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 5;
        QJsonObject mapping;QJsonArray instructions,removed;
        for(const QString& line:lines)
        {
            instructions<<line;if(!line.trimmed().startsWith("replace_map_wl_zb ="))continue;
            QJsonParseError parse;auto object=QJsonDocument::fromJson(line.mid(line.indexOf(" = {")+3).toUtf8(),&parse);
            if(parse.error!=QJsonParseError::NoError||!object.isObject())return 6;mapping=object.object();
        }
        for(int page:deleted)removed<<page;
        if(card)
        {
            const QString key=QString::number(count+1);
            const QString headline=expected+(mode==2?QStringLiteral("并列最大"):QStringLiteral("占比突出"));
            const QString detail=mode==2?QStringLiteral("绝对金额与其他最大科目相同"):QStringLiteral("绝对金额超过其他往来款项");
            if(mapping[key+"-2"].toString()!=headline||mapping[key+"-3"].toString()!=detail)++failures;
        }
        QFile file(root.absoluteFilePath(name+".json"));if(!file.open(QIODevice::WriteOnly))return 7;
        file.write(QJsonDocument(QJsonObject{{"count",count},{"maximum",maximum},{"mode",mode},{"yuan",yuan},
            {"expected",expected},{"largest",largest},{"mapping",mapping},{"lines",instructions},{"deleted",removed}}).toJson());++cases;
    }
    QTextStream(stdout)<<"Checked "<<cases<<" actual counterparty branches; failures="<<failures<<endl;
    return cases==276&&failures==0?0:8;
}
