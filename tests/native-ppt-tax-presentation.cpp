#define main SectionFixtureMain
#include "native-ppt-sections.cpp"
#undef main
#include "historicaltaxpresentation.h"
#include "legacy-ppt/legacypptruntime.h"
#include <QJsonObject>
#include <random>
#include <limits>

static std::mt19937 generator;
int TaxRateOracleRandom(int maximum) { return std::uniform_int_distribution<int>(0,maximum)(generator); }
bool Save(const QString& path,const QByteArray& data)
{ QFile file(path);return file.open(QIODevice::WriteOnly)&&file.write(data)==data.size(); }

SWFX_RESULT Score(int variant)
{
    SWFX_RESULT result;const int scores[]={100,59,80,60};result.nfs=scores[variant];
    result.strFSTitle=QStringLiteral("合成等级%1").arg(variant);
    result.strFSMS=QStringLiteral("整份报告组合测试，非实际企业结论");
    result.lrsyzb.bHaveValue=variant>=2;
    SWFX_UNIT* units[]={&result.sflzb,&result.wl,&result.srcbfy,&result.syzqy,&result.zc,&result.yjsf,&result.lrsyzb};
    for(int i=0;i<7;++i){units[i]->dfs=(i+variant)%7/6.0;units[i]->dqz=i==5?(variant>=2?2:3):i==2||i==3?1.5:i==4?2:1;}
    if(variant)for(int i=0;i<variant;++i){SWFX_MS text;text.epart=static_cast<ENUM_SWFX_Part>(i);
        text.strTitle=QStringLiteral("合成重点%1").arg(i+1);text.strMS=QStringLiteral("用于完整页面核对的说明%1").arg(i+1);
        result.vecWeak.push_back(text);result.vecAdv.push_back(text);}
    return result;
}

int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3&&app.arguments().size()!=4)return 1;
    const QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());
    const QStringList themes={"commercial","dark","red","green","white"};QString error;int count=0;
    if(app.arguments().size()==4)
    {
        if(app.arguments()[3]!="--writer-only")return 1;
        for(int theme=6;theme<=10;++theme){HistoricalTaxPresentationParameters p;p.theme=static_cast<ENUM_Report_Theme>(theme);
            if(!HistoricalTaxPresentation::Write(templates.absolutePath(),root.absoluteFilePath(QString("writer-%1.pptx").arg(theme)),
                Sample(0),Score(0),p,error)){QTextStream(stderr)<<error<<endl;return 14;}}
        QTextStream(stdout)<<"PASS five direct writer outputs"<<endl;return 0;
    }
    for(int variant=0;variant<4;++variant)for(int theme=6;theme<=10;++theme)
    {
        const QString name=QString("case-%1-%2").arg(variant).arg(theme),path=root.absoluteFilePath(name);
        QDir().mkpath(path+"/report/pic");QDir().mkpath(path+"/report/tempt");
        CWBB report=Sample(variant);auto& l=report.lrb;
        if(variant>=2){l.dyysr_bq=3000;l.dyysr_sq=2800;l.dyycb_bq=1500;l.dyycb_sq=1400;
            l.dqtsy_sq=10;l.dqtsy_bq=20;l.dtzsy_sq=-5;l.dtzsy_bq=15;l.djcktqsy_sq=8;l.djcktqsy_bq=3;
            l.dgyjzbdsy_sq=5;l.dgyjzbdsy_bq=7;l.dxyjzss_sq=-9;l.dxyjzss_bq=-4;
            l.dzcjzss_sq=-7;l.dzcjzss_bq=-2;l.dzcczsy_sq=9;l.dzcczsy_bq=1;}
        l.bSQIsBNLJ=variant==3;if(l.bSQIsBNLJ)l.strSQName=QStringLiteral("本年累计金额");
        auto result=Score(variant);HistoricalTaxPresentationParameters parameters;
        parameters.theme=static_cast<ENUM_Report_Theme>(theme);parameters.maskCompany=variant==3;
        parameters.taxpayer=variant%2?eqylx_xgm:eqylx_ybnsr;
        PresentationTemplatePlan plan;generator.seed(variant);
        if(!HistoricalTaxPresentation::Build(report,result,parameters,plan,error))
        {QTextStream(stderr)<<name<<": native "<<error<<endl;return 2;}
        const QString file="sw_"+themes[theme-6]+".pptx";
        if(!NativePresentationTemplate::Write(templates.absoluteFilePath(file),path+"/native.pptx",plan,error))
        {QTextStream(stderr)<<name<<": package "<<error<<endl;return 3;}
        QJsonArray images,deleted,continuations;
        auto image=[&](const PresentationTemplateImage& item){if(!Save(path+"/report/pic/"+item.name,item.png))return false;
            images.append(QJsonObject{{"name",item.name},{"slide",item.slide}});return true;};
        for(const auto& item:plan.images)if(!image(item))return 4;
        for(const auto& page:plan.continuations){continuations.append(QJsonObject{{"source",page.sourceSlide},{"after",page.afterSlide}});
            for(const auto& item:page.images)if(!image(item))return 4;}
        for(int page:plan.deletedSlides)deleted.append(page);
        // Actual original whole-report instructions, using the same controlled
        // wording stream. Native PNGs isolate composition from raster differences.
        LegacyPptRuntime::Begin(path);QString script,original;generator.seed(variant);
        if(!CWTJ_DC_SW_ppt::GenerateReport(report,result,parameters.maskCompany,script,original,error,
            parameters.industry,parameters.theme,parameters.taxpayer,parameters.enterprise,parameters.region))
        {QTextStream(stderr)<<name<<": original "<<error<<endl;return 5;}
        const QString templateCopy=path+"/report/tempt/"+file;
        if(!QFile::exists(templateCopy)&&!QFile::copy(templates.absoluteFilePath(file),templateCopy))return 6;
        if(!Save(path+"/manifest.json",QJsonDocument(QJsonObject{{"script",script},{"original",original},{"images",images},
            {"deleted",deleted},{"continuations",continuations},{"score",result.nfs},{"seven",result.lrsyzb.bHaveValue}}).toJson()))return 7;
        ++count;QTextStream(stdout)<<"Generated "<<name<<endl;
    }
    PresentationTemplatePlan previous;previous.deletedSlides<<999;HistoricalTaxPresentationParameters p;CWBB report=Sample(1);
    auto invalid=Score(0);invalid.nfs=101;
    if(HistoricalTaxPresentation::Build(report,invalid,p,previous,error)||previous.deletedSlides!=QVector<int>{999}||error.isEmpty())return 8;
    invalid=Score(0);p.theme=etheme_ppt_color;
    if(HistoricalTaxPresentation::Build(report,invalid,p,previous,error)||previous.deletedSlides!=QVector<int>{999}||error.isEmpty())return 9;
    p.theme=etheme_ppt_commercial;report.lrb.dqtsy_bq=std::numeric_limits<double>::infinity();
    if(HistoricalTaxPresentation::Build(report,invalid,p,previous,error)||previous.deletedSlides!=QVector<int>{999}||error.isEmpty())return 10;
    const QString protectedFile=root.absoluteFilePath("protected.pptx");if(!Save(protectedFile,"previous"))return 11;
    if(HistoricalTaxPresentation::Write(root.absoluteFilePath("missing"),protectedFile,Sample(0),Score(0),p,error))return 12;
    QFile old(protectedFile);if(!old.open(QIODevice::ReadOnly)||old.readAll()!="previous")return 13;
    QTextStream(stdout)<<"PASS "<<count<<" whole tax candidates and atomic failure guards"<<endl;
}
