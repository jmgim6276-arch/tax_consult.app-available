#include "historicaltaxcounterpartychart.h"
#include <QBuffer>
#include <QFontMetricsF>
#include <QImage>
#include <QLocale>
#include <QMutex>
#include <QMutexLocker>
#include <QPainter>
#include <QPainterPath>
#include <algorithm>
#include <cmath>

namespace {
QFont Font(double points)
{QFont font(QStringLiteral("Microsoft YaHei"));font.setPixelSize(qRound(points*100/72.0));return font;}
QString FloatLabel(double value)
{
    if(value==0&&std::signbit(value))return QStringLiteral("-0.0万元");
    QString text=QString::number(value,'g',15);
    if(!text.contains('.')&&!text.contains('e'))text+=".0";
    return text+QStringLiteral("万元");
}
bool Scale(const HistoricalTaxCounterpartyChartData& data,PresentationChartLayout& layout,QString& error)
{
    const auto& chart=data.chart;
    if(!data.visible||chart.series.size()!=1||chart.categories.isEmpty()||chart.categories.size()>9||
       chart.series[0].values.size()!=chart.categories.size()||chart.series[0].labels.size()!=chart.categories.size()||
       chart.series[0].colors.size()!=chart.categories.size()||!data.lineColor.isValid()||!std::isfinite(data.labelOffset)||
       chart.size.width()<100||chart.size.width()>2000||chart.size.height()<100||chart.size.height()>2000||
       (data.horizontal&&chart.lines))
    {error=QStringLiteral("往来款项图表结构无效");return false;}
    double low=chart.series[0].values[0],high=low;
    for(int i=0;i<chart.categories.size();++i)
    {
        const double value=chart.series[0].values[i];
        if(!std::isfinite(value)||std::abs(value)>1e12||!chart.series[0].colors[i].isValid())
        {error=QStringLiteral("往来款项图表数值或配色无效");return false;}
        low=qMin(low,value);high=qMax(high,value);
    }
    if(!chart.lines){low=qMin(0.0,low);high=qMax(0.0,high);}
    if(low==high){const double pad=low==0?.05:std::abs(low)*.05;low-=pad;high+=pad;}
    const double span=high-low,tolerance=1e-5*qMax(qMax(std::abs(low),std::abs(high)),span);
    const bool stickyLow=!chart.lines&&low+tolerance>0,stickyHigh=!chart.lines&&high-tolerance<=0;
    low-=span*.05;high+=span*.05;
    if(stickyLow)low=qMax(0.0,low);if(stickyHigh)high=qMin(0.0,high);
    layout.yMinimum=low;layout.yMaximum=high;
    const double ideal=(high-low)/(data.horizontal?8:9),power=std::pow(10.0,std::floor(std::log10(ideal)));
    double step=10*power;
    for(double n:{1.0,2.0,2.5,5.0,10.0})if(n*power>=ideal){step=n*power;break;}
    int decimals=0;while(decimals<12&&std::abs(step*std::pow(10.0,decimals)-std::round(step*std::pow(10.0,decimals)))>1e-8)++decimals;
    for(double value=std::ceil(low/step)*step;value<=high+step*1e-9&&layout.ticks.size()<64;value+=step)
    {
        if(std::abs(value)<step*1e-9)value=0;
        layout.ticks<<value;layout.tickLabels<<QString::number(value,'f',decimals);
    }
    return true;
}
qint64 Coordinate(double value)
{return qRound64(QString::number(12.45*value/500.0,'f',2).toDouble()*360000);}
}

bool HistoricalTaxCounterpartyChart::Build(const HistoricalTaxCounterpartyData& subjects,bool yuan,ENUM_Report_Theme theme,
    Kind kind,const QColor& color,HistoricalTaxCounterpartyChartData& output,QString& error)
{
    error.clear();HistoricalTaxCounterpartyChartData data;const int count=subjects.names.size();
    if(count!=subjects.amounts.size()||count>9||kind<Automatic||kind>Lines)
    {error=QStringLiteral("往来款项图表输入无效");return false;}
    if(!count){output=data;return true;}
    double low=subjects.amounts[0],high=low;
    for(double value:subjects.amounts)
    {
        if(!std::isfinite(value)||std::abs(value/(yuan?10000:1))>1e12)
        {error=QStringLiteral("往来款项图表金额无效");return false;}
        low=qMin(low,value);high=qMax(high,value);
    }
    data.horizontal=count==9;data.visible=true;data.chart.dark=theme==etheme_ppt_dark;
    data.chart.size=count<=2?QSize(1000,500):count==9?QSize(500,520):QSize(1200,(count==4||count==7||count==8)?410:500);
    data.chart.title=QStringLiteral("相关往来科目汇总");data.chart.yAxisTitle=QStringLiteral("金额（万元）");
    data.labelOffset=QString::number((high-low)/(yuan?10000.0:1.0)/50.0,'f',2).toDouble();
    if(kind==Automatic)
    {
        static QMutex mutex;QMutexLocker lock(&mutex);
        static int choice=CWTJ_Base::GetRandomInt(1);
        choice=(choice+1)%2;if(data.horizontal)choice=0;
        data.chart.lines=choice==1;
    }
    else data.chart.lines=kind==Lines&&!data.horizontal;
    data.lineColor=color;
    if(!data.lineColor.isValid())
    {QString a,b,c,d;CWTJ_Base::GetRandom4ColorStr(a,b,c,d,data.chart.dark);data.lineColor=QColor(a);}
    const QStringList palette=data.chart.dark?
        QStringList{"#4BBBFB","#00B050","#95B20B","#EF4444","#C05697","#E22DED","#078F5A","#F59E0B","#0BC325"}:
        QStringList{"#316BF3","#2EA3BF","#95b20b","#EF4444","#800080","#ea50f0","#0c4c8a","#F59E0B","#0bc325"};
    PresentationChartSeries series;
    for(int j=0;j<count;++j)
    {
        const int i=data.horizontal?count-j-1:j;
        const double value=CWTJ_Base::GetStrDouble(subjects.amounts[i]/(yuan?10000.0:1.0)).toDouble();
        data.chart.categories<<subjects.names[i];series.values<<value;series.colors<<QColor(palette[i]);
        series.labels<<(data.chart.lines?FloatLabel(value):QLocale(QLocale::English,QLocale::UnitedStates).toString(value,'f',2)+QStringLiteral("万元"));
    }
    data.chart.series<<series;output=data;return true;
}

bool HistoricalTaxCounterpartyChart::Render(const HistoricalTaxCounterpartyChartData& data,QByteArray& output,QString& error,
    PresentationChartLayout* result)
{
    error.clear();PresentationChartLayout layout;if(!Scale(data,layout,error))return false;
    const auto& chart=data.chart;const auto& series=chart.series[0];const int count=chart.categories.size();
    QFontMetricsF tickFont(Font(10)),labelFont(Font(data.horizontal?10:12));
    double tickWidth=0;for(const QString& text:layout.tickLabels)tickWidth=qMax(tickWidth,tickFont.width(text));
    double categoryWidth=0;for(const QString& text:chart.categories)categoryWidth=qMax(categoryWidth,tickFont.width(text));
    // Original tight_layout uses 15 px outer padding, 3.5 pt ticks and
    // 3.5 pt tick padding. Vertical labels add 4 pt (bars) / 10 pt (line).
    const double left=data.horizontal?24.7222222222+categoryWidth:48.2777777778+(chart.lines?8.3333333333:0)+tickWidth;
    const double top=data.horizontal?54.7777777778:59.7777777778,bottom=chart.size.height()-(data.horizontal?62.2777777778:40.7222222222);
    double catMin=chart.lines?0:-.15,catMax=chart.lines?count-1:count-1+.15;
    if(catMin==catMax){catMin-=.05;catMax+=.05;}
    const double catSpan=catMax-catMin;catMin-=catSpan*.05;catMax+=catSpan*.05;
    auto category=[&](double value){return (value-catMin)/(catMax-catMin);};
    double width=chart.size.width()-left-15;
    if(data.horizontal)
    {
        // GenWLPng calls tight_layout twice for the nine-subject chart.
        // Left-aligned amount labels beyond the right edge shrink both passes.
        width=chart.size.width()*.775;
        for(int pass=0;pass<2;++pass)
        {
            double overhang=0;
            for(int i=0;i<count;++i)
            {
                const double ratio=(series.values[i]-layout.yMinimum)/(layout.yMaximum-layout.yMinimum);
                overhang=qMax(overhang,(ratio-1)*width+labelFont.width(series.labels[i]));
            }
            width=chart.size.width()-left-15-overhang;
        }
    }
    else
    {
        // The original single tight_layout pass also reserves right margin
        // for a centered amount/category extending past the initial axes.
        double overhang=0;
        for(int i=0;i<count;++i)
        {
            const double halfWidth=qMax(tickFont.width(chart.categories[i]),labelFont.width(series.labels[i]))/2;
            overhang=qMax(overhang,(category(i)-1)*chart.size.width()*.775+halfWidth);
        }
        width-=overhang;
    }
    if(width<100){error=QStringLiteral("往来款项图表标注没有足够空间");return false;}
    layout.plot=QRectF(left,top,width,bottom-top);
    const QRectF plot=layout.plot;
    auto amount=[&](double value){return (value-layout.yMinimum)/(layout.yMaximum-layout.yMinimum);};
    auto point=[&](double index,double value){return data.horizontal?QPointF(plot.left()+amount(value)*plot.width(),plot.bottom()-category(index)*plot.height()):
        QPointF(plot.left()+category(index)*plot.width(),plot.bottom()-amount(value)*plot.height());};
    QImage image(QSize(chart.size.width()+512,chart.size.height()+256),QImage::Format_ARGB32_Premultiplied);image.fill(Qt::transparent);
    image.setDotsPerMeterX(3937);image.setDotsPerMeterY(3937);
    QPainter painter(&image);painter.translate(256,128);painter.setRenderHints(QPainter::Antialiasing|QPainter::TextAntialiasing);
    const QColor axes=chart.dark?QColor(Qt::white):QColor(Qt::black);
    painter.save();painter.setClipRect(plot);
    auto drawGrid=[&]()
    {
        QPen grid(QColor(176,176,176,178),.8*100/72);grid.setDashPattern(QVector<qreal>{3.7,1.6});painter.setPen(grid);
        for(double value:layout.ticks)
        {
            const QPointF p=point(0,value);
            if(data.horizontal)painter.drawLine(QPointF(p.x(),plot.top()),QPointF(p.x(),plot.bottom()));
            else painter.drawLine(QPointF(plot.left(),p.y()),QPointF(plot.right(),p.y()));
        }
    };
    // Original axisbelow='line': grid above bars, below lines and markers.
    if(chart.lines)drawGrid();
    if(chart.lines)
    {
        QPainterPath path;path.moveTo(point(0,series.values[0]));for(int i=1;i<count;++i)path.lineTo(point(i,series.values[i]));
        painter.setPen(QPen(data.lineColor,3.5*100/72));painter.drawPath(path);painter.setBrush(data.lineColor);
        // Matplotlib's default marker edge is 1 pt, independent of line width.
        painter.setPen(QPen(data.lineColor,100/72.0));
        for(int i=0;i<count;++i)painter.drawEllipse(point(i,series.values[i]),3*100/72.0,3*100/72.0);
    }
    else for(int i=0;i<count;++i)painter.fillRect(QRectF(point(i-.15,0),point(i+.15,series.values[i])).normalized(),series.colors[i]);
    if(!chart.lines)drawGrid();
    painter.restore();painter.setPen(QPen(axes,.8*100/72));painter.setFont(Font(10));
    painter.drawLine(plot.bottomLeft(),plot.topLeft());painter.drawLine(plot.bottomLeft(),plot.bottomRight());
    auto xLabel=[&](double x,const QString& text){painter.drawLine(QPointF(x,plot.bottom()),QPointF(x,plot.bottom()+5));painter.drawText(QPointF(x-tickFont.width(text)/2,plot.bottom()+10+tickFont.ascent()),text);};
    auto yLabel=[&](double y,const QString& text){painter.drawLine(QPointF(plot.left()-5,y),QPointF(plot.left(),y));painter.drawText(QPointF(plot.left()-10-tickFont.width(text),y+(tickFont.ascent()-tickFont.descent())/2),text);};
    for(int i=0;i<count;++i){const QPointF p=point(i,0);if(data.horizontal)yLabel(p.y(),chart.categories[i]);else xLabel(p.x(),chart.categories[i]);}
    for(int i=0;i<layout.ticks.size();++i){const QPointF p=point(0,layout.ticks[i]);if(data.horizontal)xLabel(p.x(),layout.tickLabels[i]);else yLabel(p.y(),layout.tickLabels[i]);}
    painter.setFont(Font(data.horizontal?10:12));const QFontMetricsF axisFont(painter.font());
    if(data.horizontal)painter.drawText(QPointF(plot.center().x()-axisFont.width(chart.yAxisTitle)/2,chart.size.height()-15),chart.yAxisTitle);
    else{painter.save();painter.translate(15-axisFont.tightBoundingRect(chart.yAxisTitle).top(),plot.center().y());painter.rotate(-90);painter.drawText(QPointF(-axisFont.width(chart.yAxisTitle)/2,0),chart.yAxisTitle);painter.restore();}
    painter.setFont(Font(data.horizontal?11:chart.lines?15:16));
    painter.drawText(QRectF(plot.left(),plot.top()-52,plot.width(),28),Qt::AlignCenter,chart.title);
    painter.setFont(Font(data.horizontal?10:12));painter.setPen(chart.dark?QColor("#d9d9d9"):QColor("#1B2940"));
    for(int i=0;i<count;++i)
    {
        const double value=series.values[i];const QString text=series.labels[i];
        QPointF p=point(i,chart.lines?value+data.labelOffset:data.horizontal?value:qMax(0.0,value));
        if(data.horizontal)p+=QPointF(0,(labelFont.ascent()-labelFont.descent())/2);
        else p+=QPointF(-labelFont.width(text)/2,chart.lines?0:-qMax(0.0,labelFont.tightBoundingRect("lp").bottom()));
        painter.drawText(p,text);
    }
    painter.end();int minX=image.width(),minY=image.height(),maxX=-1,maxY=-1;
    for(int y=0;y<image.height();++y){const QRgb* pixels=reinterpret_cast<const QRgb*>(image.constScanLine(y));for(int x=0;x<image.width();++x)if(qAlpha(pixels[x])){minX=qMin(minX,x);maxX=qMax(maxX,x);minY=qMin(minY,y);maxY=qMax(maxY,y);}}
    if(minX<=10||minY<=10||maxX>=image.width()-11||maxY>=image.height()-11){error=QStringLiteral("往来款项图表标注超出画布");return false;}
    image=image.copy(QRect(QPoint(minX-10,minY-10),QPoint(maxX+10,maxY+10)));
    QByteArray png;QBuffer buffer(&png);if(!buffer.open(QIODevice::WriteOnly)||!image.save(&buffer,"PNG")){error=QStringLiteral("往来款项图表编码失败");return false;}
    output=png;if(result)*result=layout;return true;
}

bool HistoricalTaxCounterpartyChart::AppendChapter(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
    ENUM_CWBB_QYSX enterprise,ENUM_Report_Theme theme,Kind kind,const QColor& color,PresentationTemplatePlan& plan,QString& error)
{
    PresentationTemplatePlan local;HistoricalTaxCounterpartyData subjects;HistoricalTaxCounterpartyChartData data;
    if(!HistoricalTaxCounterpartyChapter::BuildText(report,industry,taxpayer,enterprise,subjects,local,error)||
       !Build(subjects,report.zcfzb.strDW==QStringLiteral("元"),theme,kind,color,data,error))return false;
    if(data.visible)
    {
        QByteArray png;if(!Render(data,png,error))return false;const QImage image=QImage::fromData(png,"PNG");
        const int n=subjects.names.size();const bool red=theme==etheme_ppt_red;
        const double x=n<=2?265:n==3?167:n==4?65:n<=6?172:n<=8?65:698;
        const double y=n<=3?(red?305:320):n==4?(red?300:315):n<=6?(red?320:330):n<=8?315:red?88:95;
        PresentationTemplateImage placed;placed.slide=subjects.overviewSlide;placed.name=QStringLiteral("wl.png");placed.png=png;
        placed.x=Coordinate(x);placed.y=Coordinate(y);placed.height=Coordinate(n==9?630:410);
        placed.width=qRound64(double(placed.height)*image.width()/image.height());local.images<<placed;
    }
    plan.replacements+=local.replacements;plan.tables+=local.tables;plan.deletedSlides+=local.deletedSlides;
    plan.continuations+=local.continuations;plan.images+=local.images;return true;
}
