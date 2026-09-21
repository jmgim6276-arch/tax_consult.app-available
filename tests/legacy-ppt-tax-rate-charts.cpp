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
    const QDir root(QDir(app.arguments()[1]).absolutePath());int count=0;
    for(int variant=0;variant<6;++variant)for(bool hasVat:{false,true})for(int theme=6;theme<=10;++theme)
    {
        const QString directory=root.absoluteFilePath(QString("case-%1-%2-%3").arg(variant).arg(hasVat?4:3).arg(theme));
        if(!QDir().mkpath(directory+"/report/pic"))return 2;
        CWBB report;auto& income=report.lrb;income.bHaveCSWHJSS=hasVat;
        income.bSQIsBNLJ=variant%2;
        income.dyysr_bq=100;income.dyysr_sq=200;
        income.dyycb_bq=variant==1?100:variant==2?130:variant==3?0:variant==4?99.99:70;
        income.dyycb_sq=income.dyycb_bq*2;
        income.dsdsfy_bq=variant==1?0:variant==2?-2:2.5;income.dsdsfy_sq=income.dsdsfy_bq*2;
        income.dxsfy_bq=variant==1?0:variant==5?150:4;income.dxsfy_sq=income.dxsfy_bq*2;
        income.dcswhjss_bq=variant==1?0:0.07;income.dcswhjss_sq=income.dcswhjss_bq*2;
        bool vat=false;double margin=0,vatRate=0,tax=0,expense=0;QString error;
        LegacyPptRuntime::Begin(directory);
        if(!CWTJ_DC_SW_ppt::GenSFLPng(report,vat,margin,vatRate,tax,expense,error,ehy_QT,
                static_cast<ENUM_Report_Theme>(theme),eqylx_ybnsr,eqysx_ybqy,edq_sq))return 3;
        if(vat!=hasVat)return 4;
        QJsonArray rates;rates.append(margin);if(vat)rates.append(vatRate);rates.append(tax);rates.append(expense);
        QFile input(directory+"/input.json");if(!input.open(QIODevice::WriteOnly))return 5;
        input.write(QJsonDocument(QJsonObject{{"rates",rates},{"theme",theme},{"variant",variant},{"vat",vat}}).toJson());++count;
    }
    QTextStream(stdout)<<"PASS "<<count<<" original tax-rate chart programs and unrounded inputs"<<endl;
}
