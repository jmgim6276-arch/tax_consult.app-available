#include "historicaltaxpayablechart.h"
#include "historicaltaxpayablechapter.h"
#include <QBuffer>
#include <QFontMetricsF>
#include <QImage>
#include <QLocale>
#include <QPainter>
#include <cmath>

namespace {
QFont Font(double points,bool bold=false)
{QFont f(QStringLiteral("Microsoft YaHei"));f.setPixelSize(qRound(points*100/72.0));f.setBold(bold);return f;}
QString Amount(double value,bool grouped)
{return grouped?QLocale(QLocale::English,QLocale::UnitedStates).toString(value,'f',2):QString::number(value,'f',2);}
bool Panel(PresentationCartesianChart& panel,const QVector<QVector<double>>& raw,bool yuan,
           const QStringList& names,const QStringList& colors,bool income,QString& error)
{
    bool wan=!yuan;
    if(yuan)
    {
        wan=true;
        for(const auto& series:raw)for(double value:series)if(value!=0&&std::abs(value)<100)wan=false;
    }
    const QString unit=wan?QStringLiteral("万"):QStringLiteral("元");
    panel.yAxisTitle=income&&!panel.dark?QStringLiteral("金额(")+unit+")":
        QStringLiteral("金额（")+(income?unit:wan?QStringLiteral("万元"):QStringLiteral("元"))+QStringLiteral("）");
    for(int j=0;j<raw.size();++j)
    {
        PresentationChartSeries series;series.name=names[j];
        for(double value:raw[j])
        {
            if(!std::isfinite(value)){error=QStringLiteral("应交税费图表金额无效");return false;}
            const double number=CWTJ_Base::GetStrDouble(value/(yuan&&wan?10000.0:1.0)).toDouble();
            series.values<<number;series.colors<<QColor(colors[j]);series.labels<<Amount(number,income)+unit;
        }
        panel.series<<series;
    }
    return true;
}
bool Scale(const PresentationCartesianChart& panel,bool income,PresentationChartLayout& layout,QString& error)
{
    if(panel.categories.size()!=(income?3:1)||panel.series.size()<1||panel.series.size()>2||(!income&&panel.series.size()!=2))
    {error=QStringLiteral("应交税费图表结构无效");return false;}
    double lo=0,hi=0;
    for(const auto& series:panel.series)
    {
        if(series.values.size()!=panel.categories.size()||series.labels.size()!=series.values.size()||series.colors.size()!=series.values.size())
        {error=QStringLiteral("应交税费图表序列无效");return false;}
        for(int i=0;i<series.values.size();++i)
        {
            const double value=series.values[i];
            if(!std::isfinite(value)||!series.colors[i].isValid()||QFontMetricsF(Font(income?9:10,true)).width(series.labels[i])>480)
            {error=QStringLiteral("应交税费图表数值或标注无效");return false;}
            lo=qMin(lo,value);hi=qMax(hi,value);
        }
    }
    if(lo==hi){lo=-.05;hi=.05;}
    double span=hi-lo;
    if(!std::isfinite(span)||span<=0||span>1e100){error=QStringLiteral("应交税费图表范围无效");return false;}
    // Preserve Matplotlib's zero sticky-edge tolerance, including a tiny
    // negative value next to a much larger positive amount.
    const double tolerance=1e-5*qMax(qMax(std::abs(lo),std::abs(hi)),span);
    const bool stickyLow=lo+tolerance>0,stickyHigh=hi-tolerance<=0;
    lo-=span*.05;hi+=span*.05;
    if(stickyLow)lo=qMax(0.0,lo);if(stickyHigh)hi=qMin(0.0,hi);
    layout.yMinimum=lo;layout.yMaximum=hi;
    const double ideal=(hi-lo)/9,power=std::pow(10.0,std::floor(std::log10(ideal)));
    if(!std::isfinite(power)||power<=0){error=QStringLiteral("应交税费图表刻度无效");return false;}
    double step=10*power;
    for(double multiplier:{1.0,2.0,2.5,5.0,10.0})if(multiplier*power>=ideal){step=multiplier*power;break;}
    int decimals=0;
    while(decimals<12&&std::abs(step*std::pow(10.0,decimals)-std::round(step*std::pow(10.0,decimals)))>1e-8)++decimals;
    const QString unit=panel.series[0].labels[0].right(1);
    for(double value=std::ceil(lo/step)*step;value<=hi+step*1e-9&&layout.ticks.size()<64;value+=step)
    {
        if(std::abs(value)<step*1e-9)value=0;
        layout.ticks<<value;layout.tickLabels<<(income?Amount(value,true)+unit:QString::number(value,'f',decimals));
    }
    return true;
}
void Draw(QPainter& painter,const PresentationCartesianChart& panel,const PresentationChartLayout& layout,bool income)
{
    const QRectF plot=layout.plot;const int count=panel.categories.size();
    const double width=income?.35:.15;
    const double minimum=-width;
    const double maximum=count-1+(panel.series.size()==2?width:0);
    const double spread=maximum-minimum;
    auto x=[&](double value){return plot.left()+(value-(minimum-spread*.05))/(spread*1.1)*plot.width();};
    auto y=[&](double value){return plot.bottom()-(value-layout.yMinimum)/(layout.yMaximum-layout.yMinimum)*plot.height();};
    const QColor axes=panel.dark?QColor(Qt::white):QColor(Qt::black);
    painter.save();painter.setClipRect(plot);
    for(int j=0;j<panel.series.size();++j)for(int i=0;i<count;++i)
    {
        const double center=i+(j?width/2:-width/2);
        painter.fillRect(QRectF(QPointF(x(center-width/2),y(0)),QPointF(x(center+width/2),y(panel.series[j].values[i]))).normalized(),panel.series[j].colors[i]);
    }
    QPen grid(QColor(176,176,176,178),.8*100/72.0);grid.setDashPattern(QVector<qreal>{3.7,1.6});painter.setPen(grid);
    for(double value:layout.ticks)painter.drawLine(QPointF(plot.left(),y(value)),QPointF(plot.right(),y(value)));
    painter.restore();painter.setPen(QPen(axes,.8*100/72.0));painter.setFont(Font(10));
    const QFontMetricsF metrics(painter.font());
    painter.drawLine(plot.bottomLeft(),plot.topLeft());painter.drawLine(plot.bottomLeft(),plot.bottomRight());
    for(int i=0;i<layout.ticks.size();++i)
    {
        const double cy=y(layout.ticks[i]);painter.drawLine(QPointF(plot.left()-5,cy),QPointF(plot.left(),cy));
        painter.drawText(QPointF(plot.left()-10-metrics.width(layout.tickLabels[i]),cy+(metrics.ascent()-metrics.descent())/2),layout.tickLabels[i]);
    }
    for(int i=0;i<count;++i)
    {
        painter.drawLine(QPointF(x(i),plot.bottom()),QPointF(x(i),plot.bottom()+5));
        painter.drawText(QRectF(x(i)-120,plot.bottom()+8,240,metrics.height()*1.4),Qt::AlignHCenter|Qt::AlignTop,panel.categories[i]);
    }
    double tickWidth=0;for(const auto& label:layout.tickLabels)tickWidth=qMax(tickWidth,metrics.width(label));
    // Align the ylabel's visible glyph bounds to tight_layout's outer padding;
    // aligning its baseline instead expands the PNG crop and shifts both plots.
    painter.save();painter.translate(plot.left()-tickWidth-32.0277777778-metrics.tightBoundingRect(panel.yAxisTitle).top(),plot.center().y());painter.rotate(-90);
    painter.drawText(QPointF(-metrics.width(panel.yAxisTitle)/2,0),panel.yAxisTitle);painter.restore();
    painter.setFont(Font(12));painter.drawText(QRectF(plot.left(),plot.top()-34,plot.width(),23),Qt::AlignCenter,panel.title);
    painter.setFont(Font(income?9:10,true));const QFontMetricsF labels(painter.font());
    painter.setPen(panel.dark?QColor("#d9d9d9"):QColor("#1B2940"));
    for(int j=0;j<panel.series.size();++j)for(int i=0;i<count;++i)
    {
        const QString text=panel.series[j].labels[i];
        painter.drawText(QPointF(x(i+(j?width/2:-width/2))-labels.width(text)/2,y(panel.series[j].values[i])-qMax(0.0,labels.tightBoundingRect("lp").bottom())),text);
    }
    painter.setFont(Font(10));double legendWidth=0,lineHeight=metrics.tightBoundingRect("lp").height();
    for(const auto& series:panel.series){legendWidth=qMax(legendWidth,metrics.width(series.name));lineHeight=qMax(lineHeight,metrics.tightBoundingRect(series.name).height());}
    const double point=100/72.0,row=lineHeight+5*point;
    // Matplotlib defaults: borderaxespad=.5, borderpad=.4, labelspacing=.5
    // in ten-point units. Extra row height would obscure the top amount label.
    QRectF legend(plot.right()-legendWidth-36*point-5*point,plot.top()-.15*plot.height()+5*point,
                  legendWidth+36*point,lineHeight*panel.series.size()+(panel.series.size()-1)*5*point+8*point);
    painter.setPen(QColor("#cccccc"));painter.setBrush(QColor(255,255,255,204));painter.drawRoundedRect(legend,3,3);
    for(int j=0;j<panel.series.size();++j)
    {
        double center=legend.top()+4*point+lineHeight/2+row*j;painter.fillRect(QRectF(legend.left()+4*point,center-4*point,20*point,8*point),panel.series[j].colors[0]);
        painter.setPen(Qt::black);painter.drawText(QRectF(legend.left()+32*point,center-metrics.height()/2,legendWidth,metrics.height()),Qt::AlignVCenter,panel.series[j].name);
    }
}
}

bool HistoricalTaxPayableChart::Build(CWBB& report,ENUM_Report_Theme theme,const QStringList& colors,
                                    HistoricalTaxPayableChartData& output,QString& error)
{
    error.clear();HistoricalTaxPayableChartData result;
    double opening=report.zcfzb.GetValue(QStringLiteral("应交税费"),true),ending=report.zcfzb.GetValue(QStringLiteral("应交税费"),false);
    if(opening==0)opening=report.zcfzb.GetValue(QStringLiteral("应交税金"),true);
    if(ending==0)ending=report.zcfzb.GetValue(QStringLiteral("应交税金"),false);
    if(opening==0&&ending==0){output=result;return true;}
    QStringList palette=colors;
    if(palette.isEmpty()){QString a,b,c,d;CWTJ_Base::GetRandom4ColorStr(a,b,c,d,theme==etheme_ppt_dark);palette<<a<<b<<c<<d;}
    if(palette.size()!=4){error=QStringLiteral("应交税费图表需要四个配色");return false;}
    for(const QString& color:palette)if(!QColor(color).isValid()){error=QStringLiteral("应交税费图表配色无效");return false;}
    result.payable.dark=result.income.dark=theme==etheme_ppt_dark;
    result.payable.title=QStringLiteral("应交税费期初期末对比");result.income.title=QStringLiteral("其他相关数据");
    result.payable.categories=QStringList{QStringLiteral("应交税费")};
    result.income.categories=QStringList{QStringLiteral("营业收入"),QStringLiteral("税金及附加"),QStringLiteral("所得税费用")};
    const bool yuan=report.zcfzb.strDW==QStringLiteral("元");
    if(!Panel(result.payable,{{opening},{ending}},yuan,{CWTJ_Base::GetZCFZB_SQName(report.zcfzb.strQCName),CWTJ_Base::GetZCFZB_SQName(report.zcfzb.strQMName)},palette.mid(0,2),false,error))return false;
    QVector<QVector<double>> raw{{report.lrb.dyysr_sq,report.lrb.dsjjfj_sq,report.lrb.dsdsfy_sq}};
    QStringList names{CWTJ_Base::GetZCFZB_SQName(report.lrb.strSQName)};
    if(!report.lrb.bSQIsBNLJ){raw<<QVector<double>{report.lrb.dyysr_bq,report.lrb.dsjjfj_bq,report.lrb.dsdsfy_bq};names<<CWTJ_Base::GetZCFZB_SQName(report.lrb.strBQName);}
    if(!Panel(result.income,raw,yuan,names,palette.mid(2,2),true,error))return false;
    result.visible=true;output=result;return true;
}

bool HistoricalTaxPayableChart::Render(const HistoricalTaxPayableChartData& chart,QByteArray& output,QString& error,
                                     QVector<PresentationChartLayout>* layouts)
{
    error.clear();if(!chart.visible){error=QStringLiteral("应交税费章节没有图表");return false;}
    QVector<PresentationChartLayout> geometry(2);
    if(!Scale(chart.payable,false,geometry[0],error)||!Scale(chart.income,true,geometry[1],error))return false;
    QFontMetricsF metrics(Font(10));double labelWidth[2]={0,0};
    for(int j=0;j<2;++j)for(const QString& label:geometry[j].tickLabels)labelWidth[j]=qMax(labelWidth[j],metrics.width(label));
    // Original 13x4.5 inch, 100 dpi tight_layout: 15 px padding, 3.5 pt
    // ticks, 3.5 pt tick padding and 4 pt ylabel padding. Single-series
    // income bars keep their original left offset; the last category extends
    // beyond the initial axes and contributes to the outer right margin.
    const double left=47.0277777778+labelWidth[0],gap=47.6527777778+labelWidth[1];
    const double overhang=chart.income.series.size()==1?qMax(0.0,metrics.width(chart.income.categories.last())/2-549.545454545/22):0;
    const double width=(1300-15-overhang-left-gap)/2.5,top=60.0305555556,bottom=409.277777778;
    geometry[0].plot=QRectF(left,top,width,bottom-top);geometry[1].plot=QRectF(left+width+gap,top,width*1.5,bottom-top);
    QImage image(QSize(1812,706),QImage::Format_ARGB32_Premultiplied);image.fill(Qt::transparent);
    image.setDotsPerMeterX(3937);image.setDotsPerMeterY(3937);
    QPainter painter(&image);painter.translate(256,128);painter.setRenderHints(QPainter::Antialiasing|QPainter::TextAntialiasing);
    Draw(painter,chart.payable,geometry[0],false);Draw(painter,chart.income,geometry[1],true);painter.end();
    int minX=image.width(),minY=image.height(),maxX=-1,maxY=-1;
    for(int row=0;row<image.height();++row){const QRgb* pixels=reinterpret_cast<const QRgb*>(image.constScanLine(row));for(int col=0;col<image.width();++col)if(qAlpha(pixels[col])){minX=qMin(minX,col);maxX=qMax(maxX,col);minY=qMin(minY,row);maxY=qMax(maxY,row);}}
    if(maxX<0){error=QStringLiteral("应交税费图表没有可见内容");return false;}
    image=image.copy(QRect(QPoint(minX-10,minY-10),QPoint(maxX+10,maxY+10)));
    QByteArray png;QBuffer buffer(&png);if(!buffer.open(QIODevice::WriteOnly)||!image.save(&buffer,"PNG")){error=QStringLiteral("应交税费图表编码失败");return false;}
    output=png;if(layouts)*layouts=geometry;return true;
}

bool HistoricalTaxPayableChart::AppendChapter(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
    ENUM_CWBB_QYSX enterprise,ENUM_Report_Theme theme,const QStringList& palette,PresentationTemplatePlan& plan,QString& error)
{
    PresentationTemplatePlan local;HistoricalTaxPayableChartData data;
    if(!HistoricalTaxPayableChapter::BuildText(report,industry,taxpayer,enterprise,local,error)||!Build(report,theme,palette,data,error))return false;
    if(data.visible)
    {
        QByteArray png;if(!Render(data,png,error))return false;
        QImage image=QImage::fromData(png,"PNG");PresentationTemplateImage placed;placed.slide=75;placed.name=QStringLiteral("yjsf.png");placed.png=png;
        // Original InsertPng(78,310,410) emitted Cm(1.94), Cm(7.72), Cm(10.21).
        placed.x=194*3600;placed.y=772*3600;placed.height=1021*3600;
        placed.width=qRound64(double(placed.height)*image.width()/image.height());local.images<<placed;
    }
    plan.replacements+=local.replacements;plan.deletedSlides+=local.deletedSlides;plan.continuations+=local.continuations;plan.images+=local.images;return true;
}
