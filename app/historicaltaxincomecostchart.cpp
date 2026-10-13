#include "historicaltaxincomecostchart.h"
#include <QBuffer>
#include <QFontMetricsF>
#include <QImage>
#include <QLocale>
#include <QPainter>
#include <QPainterPath>
#include <cmath>

namespace {
QFont Font(double points)
{QFont font(QStringLiteral("Microsoft YaHei"));font.setPixelSize(qRound(points*100/72.0));return font;}
QString Number(double value,bool grouped)
{
    if(grouped)return QLocale(QLocale::English,QLocale::UnitedStates).toString(value,'f',2);
    if(value==0&&std::signbit(value))return QStringLiteral("-0.0");
    QString result=QString::number(value,'g',15);if(!result.contains('.')&&!result.contains('e'))result+=".0";return result;
}
qint64 Coordinate(double value)
{return qRound64(QString::number(12.45*value/500.0,'f',2).toDouble()*360000);}
bool Scale(const HistoricalTaxIncomeCostChartData& data,PresentationChartLayout& layout,QString& error)
{
    const auto& chart=data.chart;const int count=chart.categories.size();
    if(!data.visible||count<1||count>8||chart.series.isEmpty()||chart.series.size()>2||chart.size!=QSize(600,370)||
       chart.labelOffsetsData.size()!=2||!std::isfinite(data.labelOffsetX)||!std::isfinite(chart.labelOffsetPoints))
    {error=QStringLiteral("收入成本费用图表结构无效");return false;}
    double low=0,high=0;bool first=true;
    for(const auto& series:chart.series)
    {
        if(series.values.size()!=count||series.colors.size()!=count||series.labels.size()!=count)
        {error=QStringLiteral("收入成本费用图表序列无效");return false;}
        for(int i=0;i<count;++i)
        {
            const double value=series.values[i];
            if(!std::isfinite(value)||std::abs(value)>1e12||!series.colors[i].isValid())
            {error=QStringLiteral("收入成本费用图表金额或配色无效");return false;}
            if(first){low=high=value;first=false;}else{low=qMin(low,value);high=qMax(high,value);}
            for(const QString& line:series.labels[i].split('\n'))if(QFontMetricsF(Font(10)).width(line)>480)
            {error=QStringLiteral("收入成本费用图表标注过长");return false;}
        }
    }
    for(double offset:chart.labelOffsetsData)if(!std::isfinite(offset))
    {error=QStringLiteral("收入成本费用图表偏移无效");return false;}
    if(!chart.lines){low=qMin(0.0,low);high=qMax(0.0,high);}
    if(low==high){const double pad=low==0?.05:std::abs(low)*.05;low-=pad;high+=pad;}
    const double span=high-low,tolerance=1e-5*qMax(qMax(std::abs(low),std::abs(high)),span);
    const bool stickyLow=!chart.lines&&low+tolerance>0,stickyHigh=!chart.lines&&high-tolerance<=0;
    low-=span*.05;high+=span*.05;if(stickyLow)low=qMax(0.0,low);if(stickyHigh)high=qMin(0.0,high);
    layout.yMinimum=low;layout.yMaximum=high;
    const double ideal=(high-low)/9,power=std::pow(10.0,std::floor(std::log10(ideal)));
    if(!std::isfinite(power)||power<=0){error=QStringLiteral("收入成本费用图表刻度无效");return false;}
    double step=10*power;for(double n:{1.0,2.0,2.5,5.0,10.0})if(n*power>=ideal){step=n*power;break;}
    int decimals=0;while(decimals<12&&std::abs(step*std::pow(10.0,decimals)-std::round(step*std::pow(10.0,decimals)))>1e-8)++decimals;
    for(double value=std::ceil(low/step)*step;value<=high+step*1e-9&&layout.ticks.size()<64;value+=step)
    {if(std::abs(value)<step*1e-9)value=0;layout.ticks<<value;layout.tickLabels<<QString::number(value,'f',decimals);}
    return true;
}
}

bool HistoricalTaxIncomeCostChart::Build(const HistoricalTaxIncomeCostData& subjects,bool yuan,const QStringList& periods,
    ENUM_Report_Theme theme,const QStringList& colors,QVector<HistoricalTaxIncomeCostChartData>& output,QString& error)
{
    error.clear();QVector<HistoricalTaxIncomeCostChartData> result;if(!subjects.visible){output=result;return true;}
    if(periods.size()!=2){error=QStringLiteral("收入成本费用期间无效");return false;}
    QStringList palette=colors;
    if(palette.isEmpty()){QString a,b,c,d;CWTJ_Base::GetRandom4ColorStr(a,b,c,d,theme==etheme_ppt_dark);palette<<a<<b<<c<<d;}
    if(palette.size()!=4){error=QStringLiteral("收入成本费用需要四种配色");return false;}
    for(const QString& color:palette)if(!QColor(color).isValid()){error=QStringLiteral("收入成本费用配色无效");return false;}
    for(int part=0;part<2;++part)
    {
        HistoricalTaxIncomeCostChartData data;data.visible=true;auto& chart=data.chart;
        chart.size=QSize(600,370);chart.dark=theme==etheme_ppt_dark;chart.lines=part==1;
        chart.categories=part?subjects.expenseNames:subjects.incomeNames;
        chart.title=part?QStringLiteral("相关费用支出汇总"):QStringLiteral("收入成本相关数据");
        chart.titlePointSize=part?14:12;chart.labelPointSize=8;chart.yAxisTitle=QStringLiteral("金额（万元）");
        const QVector<double> previous=part?subjects.expenseComparison:subjects.incomeComparison;
        const QVector<double> current=part?subjects.expenseCurrent:subjects.incomeCurrent;
        if(previous.size()!=chart.categories.size()||current.size()!=chart.categories.size()||(!part&&previous.size()<2))
        {error=QStringLiteral("收入成本费用图表序列无效");return false;}
        double low=0,high=0;bool first=true;
        for(int i=0;i<previous.size();++i)for(double value:{previous[i],current[i]})
        {
            if(!std::isfinite(value)||std::abs(value/(yuan?10000:1))>1e12){error=QStringLiteral("收入成本费用金额无效");return false;}
            // The legacy cumulative expense offset uses only the cumulative series.
        }
        for(int i=0;i<previous.size();++i)
        {
            QVector<double> values{previous[i]};if(!subjects.cumulative)values<<current[i];
            for(double value:values){if(first){low=high=value;first=false;}else{low=qMin(low,value);high=qMax(high,value);}}
        }
        const double spread=(high-low)/(yuan?10000.0:1.0);data.labelOffsetX=chart.categories.size()>3?.2:.05;
        chart.labelOffsetsData={QString::number(spread/30,'f',2).toDouble(),-QString::number(spread/15,'f',2).toDouble()};
        for(int j=0;j<(subjects.cumulative?1:2);++j)
        {
            const bool usePrevious=subjects.cumulative||(!part?j==0:j==1);
            PresentationChartSeries series;series.name=CWTJ_Base::GetZCFZB_SQName(periods[usePrevious?0:1]);
            for(double value:usePrevious?previous:current)
            {
                const double rounded=CWTJ_Base::GetStrDouble(value/(yuan?10000.0:1.0)).toDouble();
                series.values<<rounded;series.colors<<QColor(palette[part*2+j]);
                series.labels<<series.name+'\n'+Number(rounded,!chart.lines)+QStringLiteral("万");
            }
            chart.series<<series;
        }
        result<<data;
    }
    output=result;return true;
}

bool HistoricalTaxIncomeCostChart::Render(const HistoricalTaxIncomeCostChartData& data,QByteArray& output,QString& error,
    PresentationChartLayout* result,QVector<QRectF>* labelBounds)
{
    if(data.chart.categories.isEmpty()&&data.visible&&data.chart.lines)
    {
        if(data.chart.size!=QSize(600,370)||data.chart.series.isEmpty()||data.chart.series.size()>2)
        {error=QStringLiteral("空费用图表结构无效");return false;}
        for(const auto& series:data.chart.series)if(!series.values.isEmpty()||!series.labels.isEmpty()||!series.colors.isEmpty())
        {error=QStringLiteral("空费用图表不能含金额序列");return false;}
        // Original empty axes retain their tight-layout box in the PNG crop.
        QImage image(523,359,QImage::Format_ARGB32_Premultiplied);image.fill(Qt::transparent);
        QPainter painter(&image);painter.setPen(data.chart.dark?Qt::white:Qt::black);painter.setFont(Font(14));
        painter.drawText(QRectF(0,0,523,40),Qt::AlignCenter,data.chart.title);painter.setFont(Font(10));
        painter.setPen(data.chart.dark?QColor("#d9d9d9"):QColor("#1B2940"));
        painter.drawText(QRectF(0,182,523,40),Qt::AlignCenter,QStringLiteral("当前展示条件下无费用明细"));painter.end();
        QByteArray png;QBuffer buffer(&png);if(!buffer.open(QIODevice::WriteOnly)||!image.save(&buffer,"PNG"))
        {error=QStringLiteral("空费用图表编码失败");return false;}
        output=png;if(result)*result=PresentationChartLayout();if(labelBounds)labelBounds->clear();error.clear();return true;
    }
    error.clear();PresentationChartLayout layout;if(!Scale(data,layout,error))return false;
    const auto& chart=data.chart;const int count=chart.categories.size();const QFontMetricsF metrics(Font(8)),ticksMetrics(Font(10));
    double tickWidth=0;for(const QString& label:layout.tickLabels)tickWidth=qMax(tickWidth,ticksMetrics.width(label));
    const double barHalf=chart.series.size()==1?.125:.25;
    double xMin=chart.lines?0:-barHalf,xMax=chart.lines?count-1:count-1+barHalf;
    if(xMin==xMax){xMin-=.05;xMax+=.05;}const double span=xMax-xMin;xMin-=span*.05;xMax+=span*.05;
    auto xRatio=[&](double value){return (value-xMin)/(xMax-xMin);};
    auto yRatio=[&](double value){return (value-layout.yMinimum)/(layout.yMaximum-layout.yMinimum);};
    double left=46.7777777778+tickWidth+(chart.lines?2.0:0),right=15,top=15,bottom=40.7222222222;
    // One original tight_layout pass starts from Matplotlib's default axes.
    // Reserve the annotations' extents, including the two-line amount labels.
    double leftExtra=0,rightExtra=0,topExtra=0,bottomExtra=0;
    for(int j=0;j<chart.series.size();++j)for(int i=0;i<count;++i)
    {
        const double x=xRatio(i+(chart.lines?(j?1:-1)*data.labelOffsetX:(chart.series.size()==1?0:(j?.125:-.125))))*465+
            (chart.lines?0:(j?1:-1)*chart.labelOffsetPoints*100/72);
        const bool zeroPair=false;
        const double y=zeroPair?yRatio(0)*284.9+(j?36:8)*100/72.0:
            yRatio(chart.series[j].values[i]+(chart.lines?chart.labelOffsetsData[j]:0))*284.9;
        double width=0;for(const QString& line:chart.series[j].labels[i].split('\n'))width=qMax(width,metrics.width(line));
        leftExtra=qMax(leftExtra,width/2-x);rightExtra=qMax(rightExtra,x+width/2-465);
        topExtra=qMax(topExtra,y+(chart.lines?24.2:27.2)-284.9);bottomExtra=qMax(bottomExtra,-y+(chart.lines&&!zeroPair?4:0));
    }
    for(int i=0;i<count;++i){const double x=xRatio(i)*465,width=ticksMetrics.width(chart.categories[i]);
        leftExtra=qMax(leftExtra,width/2-x);rightExtra=qMax(rightExtra,x+width/2-465);}
    for(double tick:layout.ticks){const double y=yRatio(tick)*284.9;topExtra=qMax(topExtra,y+6-284.9);bottomExtra=qMax(bottomExtra,10-y);}
    left=qMax(left,15+leftExtra);right+=rightExtra;top+=qMax(topExtra,chart.lines?43.7777777778:41.7777777778);bottom=qMax(bottom,15+bottomExtra);
    layout.plot=QRectF(left,top,600-left-right,370-top-bottom);
    if(layout.plot.width()<100||layout.plot.height()<100){error=QStringLiteral("收入成本费用图表没有足够标注空间");return false;}
    const QRectF plot=layout.plot;
    auto point=[&](double index,double value){return QPointF(plot.left()+xRatio(index)*plot.width(),plot.bottom()-yRatio(value)*plot.height());};
    QImage image(QSize(1212,856),QImage::Format_ARGB32_Premultiplied);image.fill(Qt::transparent);image.setDotsPerMeterX(3937);image.setDotsPerMeterY(3937);
    QPainter painter(&image);painter.translate(256,128);painter.setRenderHints(QPainter::Antialiasing|QPainter::TextAntialiasing);
    const QColor axes=chart.dark?QColor(Qt::white):QColor(Qt::black);
    painter.save();painter.setClipRect(plot);
    auto grid=[&](){QPen pen(QColor(176,176,176,chart.lines?255:178),.8*100/72);pen.setDashPattern(QVector<qreal>{3.7,1.6});painter.setPen(pen);
        for(double value:layout.ticks){const double y=point(0,value).y();painter.drawLine(QPointF(plot.left(),y),QPointF(plot.right(),y));}};
    if(chart.lines)grid();
    for(int j=0;j<chart.series.size();++j)
    {
        const auto& series=chart.series[j];
        if(chart.lines)
        {
            QPainterPath path;path.moveTo(point(0,series.values[0]));for(int i=1;i<count;++i)path.lineTo(point(i,series.values[i]));
            painter.setPen(QPen(series.colors[0],1.5*100/72));painter.setBrush(Qt::NoBrush);painter.drawPath(path);
            painter.setPen(QPen(series.colors[0],100/72.0));painter.setBrush(series.colors[0]);
            for(int i=0;i<count;++i)painter.drawEllipse(point(i,series.values[i]),4*100/72.0,4*100/72.0);
        }
        else for(int i=0;i<count;++i)painter.fillRect(QRectF(point(i+(chart.series.size()==1?-.125:(j?0:-.25)),0),point(i+(chart.series.size()==1?.125:(j?.25:0)),series.values[i])).normalized(),series.colors[i]);
    }
    if(!chart.lines)grid();painter.restore();painter.setPen(QPen(axes,.8*100/72));painter.setFont(Font(10));
    painter.drawLine(plot.bottomLeft(),plot.topLeft());painter.drawLine(plot.bottomLeft(),plot.bottomRight());
    for(int i=0;i<count;++i){const double x=point(i,0).x();painter.drawLine(QPointF(x,plot.bottom()),QPointF(x,plot.bottom()+5));
        painter.drawText(QPointF(x-ticksMetrics.width(chart.categories[i])/2,plot.bottom()+10+ticksMetrics.ascent()),chart.categories[i]);}
    for(int i=0;i<layout.ticks.size();++i){const double y=point(0,layout.ticks[i]).y();painter.drawLine(QPointF(plot.left()-5,y),QPointF(plot.left(),y));
        painter.drawText(QPointF(plot.left()-10-ticksMetrics.width(layout.tickLabels[i]),y+(ticksMetrics.ascent()-ticksMetrics.descent())/2),layout.tickLabels[i]);}
    painter.save();painter.setFont(Font(chart.lines?12:10));const QFontMetricsF axisFont(painter.font());
    painter.translate(15-axisFont.tightBoundingRect(chart.yAxisTitle).top(),plot.center().y());painter.rotate(-90);
    painter.drawText(QPointF(-axisFont.width(chart.yAxisTitle)/2,0),chart.yAxisTitle);painter.restore();
    painter.setFont(Font(chart.titlePointSize));painter.setPen(axes);
    const QFontMetricsF titleMetrics(painter.font());
    painter.drawText(QPointF(chart.lines?plot.center().x()-titleMetrics.width(chart.title)/2:plot.left(),plot.top()-20*100/72.0),chart.title);
    painter.setFont(Font(8));const QRectF fontBox=metrics.tightBoundingRect(QStringLiteral("lp"));const double descent=qMax(0.0,fontBox.bottom());
    QVector<double> horizontalOffsets(count*chart.series.size(),0);
    if(chart.lines)for(int i=0;i<count;++i)
    {
        double left=1e100,right=-1e100;QVector<double> periodLeft,periodRight;
        for(int j=0;j<chart.series.size();++j)
        {
            const double x=point(i+(j?1:-1)*data.labelOffsetX,0).x();
            double a=1e100,b=-1e100;
            for(const QString& line:chart.series[j].labels[i].split('\n'))
            {
                const QRectF box=metrics.tightBoundingRect(line);const double origin=x-metrics.width(line)/2;
                a=qMin(a,origin+box.left());b=qMax(b,origin+box.right());
            }
            periodLeft<<a;periodRight<<b;left=qMin(left,a);right=qMax(right,b);
        }
        for(int j=0;j<chart.series.size();++j)
        {
            const bool together=right-left<=plot.width()-6;
            const double a=together?left:periodLeft[j],b=together?right:periodRight[j];
            if(b-a>plot.width()-6){error=QStringLiteral("费用标注超出绘图区宽度");return false;}
            horizontalOffsets[j*count+i]=qBound(plot.left()+3-a,0.0,plot.right()-3-b);
        }
    }
    QVector<QRectF> bounds;
    for(int j=0;j<chart.series.size();++j)for(int i=0;i<count;++i)
    {
        const auto& series=chart.series[j];QPointF anchor=point(i+(chart.lines?(j?1:-1)*data.labelOffsetX:(chart.series.size()==1?0:(j?.125:-.125))),
            series.values[i]+(chart.lines?chart.labelOffsetsData[j]:0));
        const bool zeroPair=false;
        // Shift each expense category's periods together; never change data or vertical placement.
        anchor.rx()+=horizontalOffsets[j*count+i];
        if(zeroPair)anchor.setY(point(0,0).y()-(j?36:8)*100/72.0);
        if(!chart.lines)anchor.rx()+=(j?1:-1)*chart.labelOffsetPoints*100/72;
        painter.setPen(chart.lines?series.colors[i]:chart.dark?QColor("#d9d9d9"):QColor("#1B2940"));
        double baseline=anchor.y()-(chart.lines&&!zeroPair?0:descent);const QStringList lines=series.labels[i].split('\n');
        QRectF label;
        for(int line=lines.size()-1;line>=0;--line){const QPointF origin(anchor.x()-metrics.width(lines[line])/2,baseline);painter.drawText(origin,lines[line]);
            const QRectF box=metrics.tightBoundingRect(lines[line]);label=label.united(box.translated(origin));baseline-=qMax(-box.top(),-fontBox.top())*1.2+qMax(descent,box.bottom());}
        bounds<<label;
    }
    painter.end();int minX=image.width(),minY=image.height(),maxX=-1,maxY=-1;
    for(int y=0;y<image.height();++y){const QRgb* pixels=reinterpret_cast<const QRgb*>(image.constScanLine(y));for(int x=0;x<image.width();++x)if(qAlpha(pixels[x]))
        {minX=qMin(minX,x);maxX=qMax(maxX,x);minY=qMin(minY,y);maxY=qMax(maxY,y);}}
    if(minX<=10||minY<=10||maxX>=image.width()-11||maxY>=image.height()-11){error=QStringLiteral("收入成本费用图表标注超出画布");return false;}
    image=image.copy(QRect(QPoint(minX-10,minY-10),QPoint(maxX+10,maxY+10)));QByteArray png;QBuffer buffer(&png);
    if(!buffer.open(QIODevice::WriteOnly)||!image.save(&buffer,"PNG")){error=QStringLiteral("收入成本费用图表编码失败");return false;}
    output=png;if(result)*result=layout;if(labelBounds)*labelBounds=bounds;return true;
}

bool HistoricalTaxIncomeCostChart::AppendChapter(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
    ENUM_Report_Theme theme,const QStringList& colors,PresentationTemplatePlan& plan,QString& error)
{
    HistoricalTaxIncomeCostData subjects;QVector<HistoricalTaxIncomeCostChartData> charts;PresentationTemplatePlan local;
    if(!HistoricalTaxIncomeCostChapter::BuildText(report,industry,taxpayer,subjects,local,error)||
       !Build(subjects,report.lrb.strDW==QStringLiteral("元"),{report.lrb.strSQName,report.lrb.strBQName},theme,colors,charts,error))return false;
    for(int part=0;part<charts.size();++part)
    {
        QByteArray png;if(!Render(charts[part],png,error))return false;const QImage image=QImage::fromData(png,"PNG");
        PresentationTemplateImage placed;placed.slide=part?subjects.expenseSlide:subjects.incomeSlide;
        placed.name=QString("srcbfy%1.png").arg(part+1);placed.png=png;
        placed.x=Coordinate(60);placed.y=Coordinate(128);placed.height=Coordinate(400);
        placed.width=qRound64(double(placed.height)*image.width()/image.height());local.images<<placed;
    }
    plan.replacements+=local.replacements;plan.tables+=local.tables;plan.cells+=local.cells;plan.rowHeights+=local.rowHeights;
    plan.deletedSlides+=local.deletedSlides;plan.continuations+=local.continuations;plan.images+=local.images;return true;
}
