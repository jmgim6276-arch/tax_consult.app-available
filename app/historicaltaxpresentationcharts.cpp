#include "historicaltaxpresentationcharts.h"
#include <QBuffer>
#include <QImage>
#include <QPainter>
#include <QPainterPath>
#include <QtMath>
#include <cmath>

bool HistoricalTaxPresentationCharts::Build(const SWFX_RESULT& result,ENUM_Report_Theme theme,const QString& color,
                                           TaxPresentationChartModel& output,QString& error)
{
    error.clear();
    if(result.nfs<0 || result.nfs>100){error=QStringLiteral("税务总分超出仪表范围");return false;}
    TaxPresentationChartModel model;model.score=result.nfs;
    model.needleAngle=180-QString::number(result.nfs/100.0*180.0,'f',2).toDouble();
    model.needleColor=QColor(result.nfs<60?"#d64f1a":result.nfs<80?"#dac90c":"#60a713");
    model.radarLabels=QStringList{QStringLiteral("税负率"),QStringLiteral("往来款"),QStringLiteral("成本费用"),
        QStringLiteral("所有者权益"),QStringLiteral("资产"),QStringLiteral("应交税费")};
    if(result.lrsyzb.bHaveValue)model.radarLabels<<QStringLiteral("利润收益指标");
    const SWFX_UNIT units[]={result.sflzb,result.wl,result.srcbfy,result.syzqy,result.zc,result.yjsf,result.lrsyzb};
    for(int i=0;i<model.radarLabels.size();++i)
    {
        if(!std::isfinite(units[i].dfs) || units[i].dfs<0 || units[i].dfs>1)
        {error=QStringLiteral("税务雷达分项得分无效");return false;}
        model.radarValues<<QString::number(units[i].dfs*10.0,'f',2).toDouble();
    }
    QString selected=color;
    if(selected.isEmpty())
    {QString unused1,unused2,unused3;CWTJ_Base::GetRandom4ColorStr(selected,unused1,unused2,unused3,theme==etheme_ppt_dark);}
    model.radarColor=QColor(selected);if(!model.radarColor.isValid()){error=QStringLiteral("雷达图颜色无效");return false;}
    model.textColor=QColor(theme==etheme_ppt_dark?"#d9d9d9":"#333333");
    output=model;return true;
}

bool HistoricalTaxPresentationCharts::Gauge(const TaxPresentationChartModel& model,QByteArray& output,QString& error)
{
    error.clear();
    if(model.score<0 || model.score>100 || !std::isfinite(model.needleAngle)
            || model.needleAngle<0 || model.needleAngle>180 || !model.needleColor.isValid())
    {error=QStringLiteral("税务仪表图模型无效");return false;}
    const double angle=qDegreesToRadians(model.needleAngle);
    const QPointF direction(std::cos(angle),std::sin(angle)),normal(-std::sin(angle),std::cos(angle));
    // Original FancyArrow: .225 shaft, additional .07 head, .02 shaft width.
    const QVector<QPointF> arrow={direction*.295,direction*.225+normal*.035,direction*.225+normal*.01,
                                 normal*.01,-normal*.01,direction*.225-normal*.01,direction*.225-normal*.035};
    double minimumY=-.02;
    for(const auto& point:arrow)minimumY=qMin(minimumY,point.y());
    const double centerY=(minimumY+.4)/2;
    const double scale=610.0/.88;
    auto point=[&](const QPointF& data){return QPointF(320+data.x()*scale,240-(data.y()-centerY)*scale);};
    QImage image(640,480,QImage::Format_ARGB32_Premultiplied);image.fill(Qt::transparent);
    image.setDotsPerMeterX(3937);image.setDotsPerMeterY(3937);
    QPainter painter(&image);painter.setRenderHints(QPainter::Antialiasing|QPainter::TextAntialiasing);
    const QPointF center=point(QPointF(0,0));
    const QColor colors[]={QColor("#60a713"),QColor("#dac90c"),QColor("#d64f1a"),QColor("#d64f1a"),QColor("#d64f1a")};
    const QStringList labels={"80-100","60-80","40-60","20-40","0-20"};
    const QRectF outer(center.x()-.4*scale,center.y()-.4*scale,.8*scale,.8*scale);
    const QRectF inner(center.x()-.3*scale,center.y()-.3*scale,.6*scale,.6*scale);
    for(int i=0;i<5;++i)
    {
        QPainterPath sector;sector.arcMoveTo(outer,i*36);sector.arcTo(outer,i*36,36);
        const double end=qDegreesToRadians(double((i+1)*36));
        sector.lineTo(center+QPointF(.3*scale*std::cos(end),-.3*scale*std::sin(end)));
        sector.arcTo(inner,(i+1)*36,-36);sector.closeSubpath();
        painter.fillPath(sector,colors[i]);
        const double middle=i*36+18;
        const QPointF location=point(QPointF(.35*std::cos(qDegreesToRadians(middle)),.35*std::sin(qDegreesToRadians(middle))));
        painter.save();painter.translate(location);painter.rotate(90-middle);
        QFont font(QStringLiteral("Microsoft YaHei"));font.setPixelSize(qRound(14*100.0/72));font.setBold(true);painter.setFont(font);painter.setPen(Qt::black);
        painter.drawText(QRectF(-80,-20,160,40),Qt::AlignCenter,labels[i]);painter.restore();
    }
    QPainterPath pointer;pointer.moveTo(point(arrow[0]));
    for(int i=1;i<arrow.size();++i)pointer.lineTo(point(arrow[i]));pointer.closeSubpath();
    painter.setPen(QPen(model.needleColor,100.0/72));painter.setBrush(model.needleColor);painter.drawPath(pointer);
    painter.setPen(Qt::NoPen);painter.drawEllipse(center,.02*scale,.02*scale);
    painter.setBrush(Qt::white);painter.drawEllipse(center,.01*scale,.01*scale);
    QFont font(QStringLiteral("Microsoft YaHei"));font.setPixelSize(qRound(22*100.0/72));font.setBold(true);painter.setFont(font);painter.setPen(Qt::black);
    const QPointF title=point(QPointF(0,-.05));
    const QString titleText=QString::number(model.score)+QStringLiteral("分");
    const QRectF titleBounds=QFontMetricsF(font).tightBoundingRect(titleText);
    painter.drawText(title-QPointF(titleBounds.center().x(),titleBounds.center().y()),titleText);
    painter.end();
    QByteArray png;QBuffer buffer(&png);
    if(!buffer.open(QIODevice::WriteOnly)||!image.save(&buffer,"PNG")){error=QStringLiteral("无法编码税务仪表图");return false;}
    output=png;return true;
}

bool HistoricalTaxPresentationCharts::AppendGauge(const QByteArray& png,PresentationTemplatePlan& plan,QString& error)
{
    error.clear();const QImage image=QImage::fromData(png,"PNG");
    if(image.size()!=QSize(640,480)){error=QStringLiteral("税务仪表图尺寸与报告模板不符");return false;}
    PresentationTemplateImage gauge;gauge.slide=101;gauge.name=QStringLiteral("fs.png");gauge.png=png;
    // Original InsertPng(95,-16,260) emits Cm(2.37), Cm(-0.4), Cm(6.47).
    gauge.x=237*3600;gauge.y=-40*3600;gauge.height=647*3600;
    gauge.width=qRound64(double(gauge.height)*image.width()/image.height());
    plan.images.append(gauge);return true;
}

bool HistoricalTaxPresentationCharts::Radar(const TaxPresentationChartModel& model,QByteArray& output,QString& error)
{
    error.clear();const int count=model.radarValues.size();
    if((count!=6 && count!=7) || model.radarLabels.size()!=count || !model.radarColor.isValid() || !model.textColor.isValid())
    {error=QStringLiteral("税务雷达图模型无效");return false;}
    for(double value:model.radarValues)if(!std::isfinite(value) || value<0 || value>10)
    {error=QStringLiteral("税务雷达分项得分无效");return false;}
    // Frozen layout from the corrected original's 600x500 canvas, fixed Chinese
    // labels and Microsoft YaHei. Six/seven dimensions have different tight layouts.
    const double radius=count==6?235.0:212.86944527924128;
    const QPointF center(count==6?306.9375:299.87152777777777,250);
    auto point=[&](int i,double score){const double angle=2*M_PI*i/count;
        return center+QPointF(std::cos(angle),-std::sin(angle))*(score*radius/10.5);};
    QImage image(600,500,QImage::Format_ARGB32_Premultiplied);image.fill(Qt::transparent);
    QPainter painter(&image);painter.setRenderHints(QPainter::Antialiasing|QPainter::TextAntialiasing);
    QPolygonF polygon;for(int i=0;i<count;++i)polygon<<point(i,model.radarValues[i]);
    QColor fill=model.radarColor;fill.setAlphaF(.5);
    painter.setPen(Qt::NoPen);painter.setBrush(fill);painter.drawPolygon(polygon);
    QColor grid("#f0f0f0");grid.setAlphaF(.5);painter.setPen(QPen(grid,.8*100/72));painter.setBrush(Qt::NoBrush);
    for(int score=2;score<=10;score+=2)painter.drawEllipse(center,radius*score/10.5,radius*score/10.5);
    for(int i=0;i<count;++i)painter.drawLine(center,point(i,10.5));
    painter.setPen(QPen(model.radarColor,1.5*100/72));painter.drawPolygon(polygon);
    QColor spine("#c7c7c7");spine.setAlphaF(.5);painter.setPen(QPen(spine,100.0/72));painter.drawEllipse(center,radius,radius);
    QRectF bounds(center-QPointF(radius,radius),QSizeF(radius*2,radius*2));
    auto label=[&](const QString& text,const QPointF& location,int size){
        QFont font(QStringLiteral("Microsoft YaHei"));font.setPixelSize(size);painter.setFont(font);painter.setPen(model.textColor);
        const QRectF glyph=QFontMetricsF(font).tightBoundingRect(text);
        const QPointF baseline=location-glyph.center();
        bounds=bounds.united(glyph.translated(baseline));painter.drawText(baseline,text);
    };
    for(int i=0;i<count;++i)
    {
        label(model.radarLabels[i],point(i,10.5*(radius+19.4444444444)/radius),qRound(10*100.0/72));
        QString value=QString::number(model.radarValues[i],'f',2);
        if(value.endsWith('0'))value.chop(1); // Python float annotations retain at least one decimal.
        label(value,point(i,qMax(2.0,model.radarValues[i]+.3)),qRound(12*100.0/72));
    }
    painter.end();const QRect crop=bounds.adjusted(-10,-10,10,10).toAlignedRect();
    if(!image.rect().contains(crop)){error=QStringLiteral("税务雷达图文字超出画布");return false;}
    QImage cropped=image.copy(crop);cropped.setDotsPerMeterX(3937);cropped.setDotsPerMeterY(3937);
    QByteArray png;QBuffer buffer(&png);
    if(!buffer.open(QIODevice::WriteOnly)||!cropped.save(&buffer,"PNG")){error=QStringLiteral("无法编码税务雷达图");return false;}
    output=png;return true;
}

bool HistoricalTaxPresentationCharts::AppendRadar(const QByteArray& png,bool seven,PresentationTemplatePlan& plan,QString& error)
{
    error.clear();const QImage image=QImage::fromData(png,"PNG");
    if(image.isNull() || image.width()>650 || image.height()>550 || image.width()<400 || image.height()<400)
    {error=QStringLiteral("税务雷达图尺寸无效");return false;}
    PresentationTemplateImage radar;radar.slide=seven?103:102;radar.name=QStringLiteral("radar.png");radar.png=png;
    radar.x=112*3600;radar.y=(seven?523:548)*3600;radar.height=(seven?1195:1071)*3600;
    radar.width=qRound64(double(radar.height)*image.width()/image.height());
    plan.images.append(radar);return true;
}
