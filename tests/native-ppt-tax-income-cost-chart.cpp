#define main IncomeCostTextOracleMain
#include "native-ppt-tax-income-cost.cpp"
#undef main
#include "historicaltaxincomecostchart.h"
#include <QRegularExpression>
QJsonArray Numbers(const QVector<double>& values){QJsonArray result;for(double v:values)result<<v;return result;}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3&&app.arguments().size()!=4)return 1;
    const bool modelsOnly=app.arguments().size()==4&&app.arguments()[3]=="--models-only";
    const bool emptyOnly=app.arguments().size()==4&&app.arguments()[3]=="--empty-only";
    QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());QDir().mkpath(root.absolutePath());
    Save(root.absoluteFilePath("table-helper.py"),(CWTJ_Base_ppt::InsertTableFun()+"\n"+CWTJ_Base_ppt::ReplaceTableContent()+"\n"+CWTJ_Base_ppt::AdjustTableRowHeights()).toUtf8());
    const QStringList themes={"commercial","dark","red","green","white"};int cases=0;
    for(int scenario:{1,2,4,13,19,22,26,38,39,40,42,43})for(bool cumulative:{false,true})for(bool yuan:{false,true})for(int theme=6;theme<=10;++theme)
    {
        if(emptyOnly&&scenario!=42)continue;
        const QString directory=root.absoluteFilePath(QString("case-%1-%2-%3-%4").arg(scenario).arg(cumulative?1:0).arg(yuan?1:0).arg(theme));
        QDir().mkpath(directory+"/report/pic");CWBB report=Sample(scenario,cumulative,yuan);const auto appearance=static_cast<ENUM_Report_Theme>(theme);
        LegacyPptRuntime::Begin(directory);generator.seed(0);QString error;std::vector<ENUM_CWBB_SRCB_SWFX> findings;std::vector<QStringList> income,expense;
        if(!CWTJ_DC_SW_ppt::GenSRCBFYPng(report,findings,income,expense,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 2;
        QStringList palette;QJsonArray scripts;
        for(int part=0;part<2;++part)
        {
            const QString path=directory+QString("/chart-%1.py").arg(part+1);scripts<<path;QFile file(path);if(!file.open(QIODevice::ReadOnly))return 3;
            const QString program=QString::fromUtf8(file.readAll());QRegularExpression pattern(part?"ax\\.plot\\([^\\n]+color=\"([^\"]+)\"":"color_[sb]q = \"([^\"]+)\"");
            auto matches=pattern.globalMatch(program);int count=0;while(matches.hasNext()){palette<<matches.next().captured(1);++count;}
            if(count<1||count>2)return 4;if(count==1)palette<<"#777777";
        }
        std::vector<QString> instructions;std::vector<int> deleted;
        if(!CWTJ_DC_SW_ppt::GenSRCBFY(report,findings,income,expense,instructions,deleted,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 5;
        generator.seed(0);HistoricalTaxIncomeCostData subjects;PresentationTemplatePlan text;
        if(!HistoricalTaxIncomeCostChapter::BuildText(report,ehy_QT,eqylx_ybnsr,subjects,text,error))return 6;
        QVector<HistoricalTaxIncomeCostChartData> charts;
        if(!HistoricalTaxIncomeCostChart::Build(subjects,yuan,{report.lrb.strSQName,report.lrb.strBQName},appearance,palette,charts,error)||charts.size()!=2)return 7;
        QJsonArray models;
        for(int part=0;part<2;++part)
        {
            QByteArray png;PresentationChartLayout layout;QVector<QRectF> bounds;if(!HistoricalTaxIncomeCostChart::Render(charts[part],png,error,&layout,&bounds)){QTextStream(stderr)<<directory<<": "<<error<<endl;return 8;}
            Save(directory+QString("/native-%1.png").arg(part),png);const auto& chart=charts[part].chart;QJsonArray series;
            for(const auto& item:chart.series){QJsonArray colors;for(auto color:item.colors)colors<<color.name();series.append(QJsonObject{{"values",Numbers(item.values)},{"colors",colors},{"labels",QJsonArray::fromStringList(item.labels)}});}
            QJsonArray boxes;for(const auto& box:bounds)boxes<<QJsonArray{box.x(),box.y(),box.width(),box.height()};
            models.append(QJsonObject{{"labelBounds",boxes},{"line",chart.lines},{"series",series},{"title",chart.title},{"axisTitle",chart.yAxisTitle},{"categories",QJsonArray::fromStringList(chart.categories)},
                {"offsetX",charts[part].labelOffsetX},{"offsets",Numbers(chart.labelOffsetsData)},{"limits",QJsonArray{layout.yMinimum,layout.yMaximum}},{"ticks",Numbers(layout.ticks)},
                {"tickLabels",QJsonArray::fromStringList(layout.tickLabels)},{"plot",QJsonArray{layout.plot.x(),layout.plot.y(),layout.plot.width(),layout.plot.height()}}});
        }
        generator.seed(0);PresentationTemplatePlan plan;
        if(!modelsOnly&&(!HistoricalTaxIncomeCostChart::AppendChapter(report,ehy_QT,eqylx_ybnsr,appearance,palette,plan,error)||plan.images.size()!=2))return 9;
        QJsonArray code,pages;for(auto line:instructions)code<<line;for(int page:deleted)pages<<page;
        Save(directory+"/native.json",QJsonDocument(QJsonObject{{"models",models},{"scripts",scripts},{"theme",theme},{"lines",code},{"deleted",pages}}).toJson());
        for(int page=1;page<107;++page)if(page<32||page>44)plan.deletedSlides<<page;
        if(!modelsOnly&&!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+themes[theme-6]+".pptx"),directory+"/native.pptx",plan,error))return 10;++cases;
    }
    QString error;CWBB empty;PresentationTemplatePlan old;old.deletedSlides<<100;
    if(!HistoricalTaxIncomeCostChart::AppendChapter(empty,ehy_QT,eqylx_ybnsr,etheme_ppt_dark,{},old,error)||!old.images.isEmpty()||old.deletedSlides.size()!=14)return 11;
    HistoricalTaxIncomeCostChartData invalid;QByteArray png("unchanged");
    if(HistoricalTaxIncomeCostChart::Render(invalid,png,error)||png!="unchanged"||error.isEmpty())return 12;
    invalid.visible=true;invalid.chart.lines=true;
    if(HistoricalTaxIncomeCostChart::Render(invalid,png,error)||png!="unchanged"||error.isEmpty())return 13;
    HistoricalTaxIncomeCostData wide;wide.visible=true;wide.incomeNames=QStringList{"income","cost"};wide.incomeComparison=wide.incomeCurrent={1000,700};
    wide.expenseNames=QStringList{"expense"};wide.expenseComparison=wide.expenseCurrent={123456.78};QVector<HistoricalTaxIncomeCostChartData> wideCharts;
    if(!HistoricalTaxIncomeCostChart::Build(wide,false,{QStringLiteral("上年同期金额"),QStringLiteral("本期金额")},etheme_ppt_dark,{},wideCharts,error))return 14;
    PresentationChartLayout wideLayout;QVector<QRectF> wideBounds;
    if(!HistoricalTaxIncomeCostChart::Render(wideCharts[1],png,error,&wideLayout,&wideBounds)||wideBounds.size()!=2)return 15;
    for(const auto& box:wideBounds)if(box.left()<wideLayout.plot.left()+3-1e-6||box.right()>wideLayout.plot.right()-3+1e-6)return 16;
    QTextStream(stdout)<<"PASS "<<cases<<(modelsOnly?" chart models only; PPT files not refreshed":" two-chart chapters and empty/failure guards")<<endl;
}
