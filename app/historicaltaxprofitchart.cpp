#include "historicaltaxprofitchart.h"
#include <QBuffer>
#include <QFontMetricsF>
#include <QImage>
#include <QLocale>
#include <QMutex>
#include <QMutexLocker>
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
QStringList Wrapped(const QString& name)
{QStringList lines;for(int i=0;i<name.size();i+=5)lines<<name.mid(i,5);return lines;}
qint64 Coordinate(double value)
{return qRound64(QString::number(12.45*value/500.0,'f',2).toDouble()*360000);}
bool Scale(const HistoricalTaxProfitChartData& data,PresentationChartLayout& layout,QString& error)
{
    const auto& chart=data.chart;const int count=chart.categories.size();
    if(!data.visible||count<1||count>7||(chart.series.isEmpty()||chart.series.size()>2)||chart.size!=QSize(700,600)||
       chart.labelOffsetsData.size()!=2||!std::isfinite(data.labelOffsetX)||!std::isfinite(chart.labelOffsetPoints))
    {error=QStringLiteral("利润收益图表结构无效");return false;}
    double low=0,high=0;bool first=true;
    for(const auto& series:chart.series)
    {
        if(series.values.size()!=count||series.colors.size()!=count||series.labels.size()!=count)
        {error=QStringLiteral("利润收益图表序列无效");return false;}
        for(int i=0;i<count;++i)
        {
            const double value=series.values[i];
            if(!std::isfinite(value)||std::abs(value)>1e12||!series.colors[i].isValid())
            {error=QStringLiteral("利润收益图表金额或配色无效");return false;}
            if(first){low=high=value;first=false;}else{low=qMin(low,value);high=qMax(high,value);}
            for(const QString& line:series.labels[i].split('\n'))if(QFontMetricsF(Font(10)).width(line)>480)
            {error=QStringLiteral("利润收益图表标注过长");return false;}
        }
    }
    for(double offset:chart.labelOffsetsData)if(!std::isfinite(offset))
    {error=QStringLiteral("利润收益图表偏移无效");return false;}
    if(!chart.lines){low=qMin(0.0,low);high=qMax(0.0,high);}
    if(low==high){const double pad=low==0?.05:std::abs(low)*.05;low-=pad;high+=pad;}
    const double span=high-low,tolerance=1e-5*qMax(qMax(std::abs(low),std::abs(high)),span);
    const bool stickyLow=!chart.lines&&low+tolerance>0,stickyHigh=!chart.lines&&high-tolerance<=0;
    low-=span*.05;high+=span*.05;if(stickyLow)low=qMax(0.0,low);if(stickyHigh)high=qMin(0.0,high);
    layout.yMinimum=low;layout.yMaximum=high;
    const double ideal=(high-low)/9,power=std::pow(10.0,std::floor(std::log10(ideal)));
    if(!std::isfinite(power)||power<=0){error=QStringLiteral("利润收益图表刻度无效");return false;}
    double step=10*power;for(double n:{1.0,2.0,2.5,5.0,10.0})if(n*power>=ideal){step=n*power;break;}
    int decimals=0;while(decimals<12&&std::abs(step*std::pow(10.0,decimals)-std::round(step*std::pow(10.0,decimals)))>1e-8)++decimals;
    for(double value=std::ceil(low/step)*step;value<=high+step*1e-9&&layout.ticks.size()<64;value+=step)
    {if(std::abs(value)<step*1e-9)value=0;layout.ticks<<value;layout.tickLabels<<QString::number(value,'f',decimals);}
    return true;
}
}

bool HistoricalTaxProfitChart::Build(const HistoricalTaxProfitAdjustmentsData& subjects,bool yuan,ENUM_Report_Theme theme,
    Kind kind,const QStringList& colors,HistoricalTaxProfitChartData& output,QString& error)
{
    error.clear();HistoricalTaxProfitChartData data;
    if(kind<Automatic||kind>Lines){error=QStringLiteral("利润收益图形类型无效");return false;}
    if(!subjects.visible){output=data;return true;}
    const int count=subjects.names.size();
    if(count<1||count>7||subjects.comparison.size()!=count||subjects.current.size()!=count||subjects.periods.size()!=2)
    {error=QStringLiteral("利润收益图表输入无效");return false;}
    auto& chart=data.chart;chart.size=QSize(700,600);chart.dark=theme==etheme_ppt_dark;chart.yAxisTitle=QStringLiteral("金额（万元）");chart.categories=subjects.names;
    const int seriesCount=subjects.cumulative?1:2;double low=0,high=0;bool first=true;
    for(int i=0;i<count;++i)
    {
        for(double value:{subjects.comparison[i],subjects.current[i]})
            if(!std::isfinite(value)||std::abs(value/(yuan?10000:1))>1e12){error=QStringLiteral("利润收益图表金额无效");return false;}
        if((subjects.cumulative?subjects.comparison[i]:subjects.current[i])==0){error=QStringLiteral("利润收益图表含未选中科目");return false;}
        for(int j=0;j<seriesCount;++j){const double value=j?subjects.current[i]:subjects.comparison[i];
            if(first){low=high=value;first=false;}else{low=qMin(low,value);high=qMax(high,value);}}
    }
    QStringList palette=colors;
    if(palette.isEmpty()){QString a,b,c,d;CWTJ_Base::GetRandom4ColorStr(a,b,c,d,chart.dark);palette<<a<<b<<c<<d;}
    if(palette.size()!=4){error=QStringLiteral("利润收益图表需要四种配色");return false;}
    for(const QString& color:palette)if(!QColor(color).isValid()){error=QStringLiteral("利润收益图表配色无效");return false;}
    if(kind==Automatic)
    {
        static QMutex mutex;QMutexLocker lock(&mutex);static int choice=CWTJ_Base::GetRandomInt(1);
        choice=(choice+1)%2;if(count<3)choice=0;chart.lines=choice==1;
    }
    else chart.lines=kind==Lines&&count>=3;
    const double spread=(high-low)/(yuan?10000.0:1.0);
    chart.labelOffsetPoints=spread>=100?15:1.5;data.labelOffsetX=count>2?.2:.05;
    chart.labelOffsetsData={QString::number(spread/30,'f',2).toDouble(),-QString::number(spread/15,'f',2).toDouble()};
    for(int j=0;j<seriesCount;++j)
    {
        PresentationChartSeries series;series.name=CWTJ_Base::GetZCFZB_SQName(subjects.periods[j]);
        for(double value:j?subjects.current:subjects.comparison){const double rounded=CWTJ_Base::GetStrDouble(value/(yuan?10000.0:1.0)).toDouble();
            series.values<<rounded;series.colors<<QColor(palette[(chart.lines?2:0)+j]);
            series.labels<<series.name+'\n'+Number(rounded,!chart.lines)+QStringLiteral("万");}
        chart.series<<series;
    }
    data.visible=true;output=data;return true;
}

bool HistoricalTaxProfitChart::Render(const HistoricalTaxProfitChartData& data,QByteArray& output,QString& error,
    PresentationChartLayout* result,QVector<QRectF>* labelBounds,QVector<QRectF>* categoryBounds)
{
    error.clear();PresentationChartLayout layout;if(!Scale(data,layout,error))return false;
    const auto& chart=data.chart;const int count=chart.categories.size();const QFontMetricsF metrics(Font(10));
    double tickWidth=0;for(const QString& label:layout.tickLabels)tickWidth=qMax(tickWidth,metrics.width(label));
    const double barHalf=chart.series.size()==1?.125:.25;
    double xMin=chart.lines?0:-barHalf,xMax=chart.lines?count-1:count-1+barHalf;
    if(xMin==xMax){xMin-=.05;xMax+=.05;}const double span=xMax-xMin;xMin-=span*.05;xMax+=span*.05;
    auto xRatio=[&](double value){return (value-xMin)/(xMax-xMin);};
    auto yRatio=[&](double value){return (value-layout.yMinimum)/(layout.yMaximum-layout.yMinimum);};
    int categoryLines=1;for(const auto& name:chart.categories)categoryLines=qMax(categoryLines,Wrapped(name).size());
    double left=46.7777777778+tickWidth+(chart.lines?2.0:0),right=15,top=15,bottom=40.7222222222+(categoryLines-1)*18.4;
    // One original tight_layout pass starts from Matplotlib's default axes.
    // Reserve the annotations' extents, including the two-line amount labels.
    double leftExtra=0,rightExtra=0,topExtra=0,bottomExtra=0;
    for(int j=0;j<chart.series.size();++j)for(int i=0;i<count;++i)
    {
        const double x=xRatio(i+(chart.lines?(j?1:-1)*data.labelOffsetX:(chart.series.size()==1?0:(j?.125:-.125))))*542.5+
            (chart.lines?0:(j?1:-1)*chart.labelOffsetPoints*100/72);
        const double y=yRatio(chart.series[j].values[i]+(chart.lines?chart.labelOffsetsData[j]:0))*462;
        double width=0;for(const QString& line:chart.series[j].labels[i].split('\n'))width=qMax(width,metrics.width(line));
        leftExtra=qMax(leftExtra,width/2-x);rightExtra=qMax(rightExtra,x+width/2-542.5);
        topExtra=qMax(topExtra,y+(chart.lines?30.4:34.4)-462);bottomExtra=qMax(bottomExtra,-y+(chart.lines?4:0));
    }
    for(int i=0;i<count;++i){const double x=xRatio(i)*542.5;double width=0;
        for(const auto& line:Wrapped(chart.categories[i]))width=qMax(width,metrics.width(line));
        leftExtra=qMax(leftExtra,width/2-x);rightExtra=qMax(rightExtra,x+width/2-542.5);}
    for(double tick:layout.ticks){const double y=yRatio(tick)*462;topExtra=qMax(topExtra,y+6-462);bottomExtra=qMax(bottomExtra,10-y);}
    left=qMax(left,15+leftExtra);right+=rightExtra;top+=topExtra;bottom=qMax(bottom,15+bottomExtra);
    layout.plot=QRectF(left,top,700-left-right,600-top-bottom);
    if(layout.plot.width()<100||layout.plot.height()<100){error=QStringLiteral("利润收益图表没有足够标注空间");return false;}
    const QRectF plot=layout.plot;
    auto point=[&](double index,double value){return QPointF(plot.left()+xRatio(index)*plot.width(),plot.bottom()-yRatio(value)*plot.height());};
    QImage image(QSize(1212,856),QImage::Format_ARGB32_Premultiplied);image.fill(Qt::transparent);image.setDotsPerMeterX(3937);image.setDotsPerMeterY(3937);
    QPainter painter(&image);painter.translate(256,128);painter.setRenderHints(QPainter::Antialiasing|QPainter::TextAntialiasing);
    const QColor axes=chart.dark?QColor(Qt::white):QColor(Qt::black);
    painter.save();painter.setClipRect(plot);
    auto grid=[&](){QPen pen(QColor(176,176,176,178),.8*100/72);pen.setDashPattern(QVector<qreal>{3.7,1.6});painter.setPen(pen);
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
    QVector<QRectF> categories;
    for(int i=0;i<count;++i){const double x=point(i,0).x();painter.drawLine(QPointF(x,plot.bottom()),QPointF(x,plot.bottom()+5));
        double baseline=plot.bottom()+10+metrics.ascent();QRectF box;
        for(const auto& line:Wrapped(chart.categories[i])){const QPointF origin(x-metrics.width(line)/2,baseline);
            painter.drawText(origin,line);box=box.united(metrics.tightBoundingRect(line).translated(origin));baseline+=18.4;}
        categories<<box;}
    for(int i=0;i<layout.ticks.size();++i){const double y=point(0,layout.ticks[i]).y();painter.drawLine(QPointF(plot.left()-5,y),QPointF(plot.left(),y));
        painter.drawText(QPointF(plot.left()-10-metrics.width(layout.tickLabels[i]),y+(metrics.ascent()-metrics.descent())/2),layout.tickLabels[i]);}
    painter.save();painter.setFont(Font(chart.lines?12:10));const QFontMetricsF axisFont(painter.font());
    painter.translate(15-axisFont.tightBoundingRect(chart.yAxisTitle).top(),plot.center().y());painter.rotate(-90);
    painter.drawText(QPointF(-axisFont.width(chart.yAxisTitle)/2,0),chart.yAxisTitle);painter.restore();
    painter.setFont(Font(10));const QRectF fontBox=metrics.tightBoundingRect(QStringLiteral("lp"));const double descent=qMax(0.0,fontBox.bottom());
    QVector<QRectF> bounds;QVector<QPointF> anchors;
    for(int j=0;j<chart.series.size();++j)for(int i=0;i<count;++i)
    {
        const auto& series=chart.series[j];QPointF anchor=point(i+(chart.lines?(j?1:-1)*data.labelOffsetX:(chart.series.size()==1?0:(j?.125:-.125))),
            series.values[i]+(chart.lines?chart.labelOffsetsData[j]:0));
        if(!chart.lines)anchor.rx()+=(j?1:-1)*chart.labelOffsetPoints*100/72;
        double baseline=anchor.y()-(chart.lines?0:descent);const QStringList lines=series.labels[i].split('\n');
        QRectF label;
        for(int line=lines.size()-1;line>=0;--line){const QPointF origin(anchor.x()-metrics.width(lines[line])/2,baseline);
            const QRectF box=metrics.tightBoundingRect(lines[line]);label=label.united(box.translated(origin));baseline-=qMax(-box.top(),-fontBox.top())*1.2+qMax(descent,box.bottom());}
        bounds<<label;anchors<<anchor;
    }
    QVector<QRectF> placed;
    for(int i=0;i<count;++i)for(int j=0;j<chart.series.size();++j)
    {
        const int index=j*count+i;const QRectF old=bounds[index];QRectF box=old;
        if(box.width()>plot.width()-6){error=QStringLiteral("利润收益标签超出绘图区宽度");return false;}
        box.moveLeft(qBound(plot.left()+3,box.left(),plot.right()-3-box.width()));
        const double wanted=qBound(10.0,box.top(),plot.bottom()-3-box.height());
        QVector<QRectF> obstacles=placed;
        if(chart.lines)for(const auto& series:chart.series)
        {
            for(int subject=0;subject<count;++subject){const auto marker=point(subject,series.values[subject]);
                obstacles<<QRectF(marker-QPointF(7,7),QSizeF(14,14));}
            for(int segment=0;segment+1<count;++segment)
            {
                const auto a=point(segment,series.values[segment]),b=point(segment+1,series.values[segment+1]);
                const double l=qMax(a.x(),box.left()-2),r=qMin(b.x(),box.right()+2);if(r<=l)continue;
                const double y1=a.y()+(b.y()-a.y())*(l-a.x())/(b.x()-a.x()),y2=a.y()+(b.y()-a.y())*(r-a.x())/(b.x()-a.x());
                obstacles<<QRectF(l,qMin(y1,y2)-3,r-l,std::abs(y2-y1)+6);
            }
        }
        QVector<double> candidates{wanted};for(auto obstacle:obstacles)candidates<<obstacle.top()-4-box.height()<<obstacle.bottom()+4;
        bool found=false;double best=0,distance=0;
        for(double top:candidates)
        {
            if(top<10-1e-7||top+box.height()>plot.bottom()-3+1e-7)continue;
            QRectF proposed=box;proposed.moveTop(top);bool clear=true;
            for(auto obstacle:obstacles)if(proposed.adjusted(-2,-2,2,2).intersects(obstacle)){clear=false;break;}
            const double delta=std::abs(top-wanted);
            if(clear&&(!found||delta<distance||(delta==distance&&top<best))){found=true;best=top;distance=delta;}
        }
        if(!found){error=QStringLiteral("利润收益金额标签没有足够间距");return false;}box.moveTop(best);
        anchors[index]+=box.topLeft()-old.topLeft();bounds[index]=box;placed<<box;
    }
    for(int j=0;j<chart.series.size();++j)for(int i=0;i<count;++i)
    {
        const auto& series=chart.series[j];const QPointF anchor=anchors[j*count+i];
        painter.setPen(chart.lines?series.colors[i]:chart.dark?QColor("#d9d9d9"):QColor("#1B2940"));
        double baseline=anchor.y()-(chart.lines?0:descent);const auto lines=series.labels[i].split('\n');
        for(int line=lines.size()-1;line>=0;--line){painter.drawText(QPointF(anchor.x()-metrics.width(lines[line])/2,baseline),lines[line]);
            const auto box=metrics.tightBoundingRect(lines[line]);baseline-=qMax(-box.top(),-fontBox.top())*1.2+qMax(descent,box.bottom());}
    }
    painter.end();int minX=image.width(),minY=image.height(),maxX=-1,maxY=-1;
    for(int y=0;y<image.height();++y){const QRgb* pixels=reinterpret_cast<const QRgb*>(image.constScanLine(y));for(int x=0;x<image.width();++x)if(qAlpha(pixels[x]))
        {minX=qMin(minX,x);maxX=qMax(maxX,x);minY=qMin(minY,y);maxY=qMax(maxY,y);}}
    if(minX<=10||minY<=10||maxX>=image.width()-11||maxY>=image.height()-11){error=QStringLiteral("利润收益图表标注超出画布");return false;}
    image=image.copy(QRect(QPoint(minX-10,minY-10),QPoint(maxX+10,maxY+10)));QByteArray png;QBuffer buffer(&png);
    if(!buffer.open(QIODevice::WriteOnly)||!image.save(&buffer,"PNG")){error=QStringLiteral("利润收益图表编码失败");return false;}
    output=png;if(result)*result=layout;if(labelBounds)*labelBounds=bounds;if(categoryBounds)*categoryBounds=categories;return true;
}

bool HistoricalTaxProfitChart::AppendChapter(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
    ENUM_CWBB_QYSX enterprise,ENUM_Report_Theme theme,Kind kind,const QStringList& colors,PresentationTemplatePlan& plan,QString& error)
{
    HistoricalTaxProfitAdjustmentsData subjects;HistoricalTaxProfitChartData data;PresentationTemplatePlan local;
    if(!HistoricalTaxProfitAdjustments::BuildText(report,industry,taxpayer,enterprise,subjects,local,error)||
       !Build(subjects,report.lrb.strDW==QStringLiteral("元"),theme,kind,colors,data,error))return false;
    if(data.visible)
    {
        QByteArray png;if(!Render(data,png,error))return false;const QImage image=QImage::fromData(png,"PNG");
        PresentationTemplateImage placed;placed.slide=88;placed.name=QStringLiteral("lrcs.png");placed.png=png;
        placed.x=Coordinate(47);placed.y=Coordinate(178);placed.height=Coordinate(520);
        placed.width=qRound64(double(placed.height)*image.width()/image.height());local.images<<placed;
    }
    plan.replacements+=local.replacements;plan.tables+=local.tables;plan.cells+=local.cells;plan.rowHeights+=local.rowHeights;
    plan.deletedSlides+=local.deletedSlides;plan.continuations+=local.continuations;plan.images+=local.images;return true;
}
