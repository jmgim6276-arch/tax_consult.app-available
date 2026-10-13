#include "historicalpresentationcharts.h"
#include <QBuffer>
#include <QFontMetricsF>
#include <QImage>
#include <QLocale>
#include <QPainter>
#include <QPainterPath>
#include <QtMath>
#include <algorithm>
#include <cmath>

namespace {
double Rounded(double value) { return CWTJ_Base::GetStrDouble(value).toDouble(); }
double Range(const QVector<double>& values)
{
    const auto limits = std::minmax_element(values.begin(), values.end());
    return *limits.second - *limits.first;
}
QFont Font(double points)
{
    QFont font(QStringLiteral("Microsoft YaHei"));
    font.setPixelSize(qRound(points * 100.0 / 72.0));
    return font;
}
QString Numeric(double value, bool fixed)
{
    if (fixed) return QLocale(QLocale::English, QLocale::UnitedStates).toString(value, 'f', 2);
    QString text = QString::number(value, 'g', 15);
    if (!text.contains('.') && !text.contains('e')) text += QStringLiteral(".0");
    return text;
}
}

bool HistoricalPresentationCharts::BuildOverview(CWBB& report, HistoricalOverviewChart kind, ENUM_Report_Theme theme,
                                                const QStringList& colors, PresentationCartesianChart& output, QString& error)
{
    error.clear();
    PresentationCartesianChart chart;
    chart.dark = theme == etheme_ppt_dark;
    chart.lines = kind == HistoricalOverviewChart::Profit;
    chart.size = chart.lines ? QSize(800,620) : QSize(1170,430);
    QStringList palette = colors;
    if (palette.isEmpty())
    {
        QString a,b,c,d;
        CWTJ_Base::GetRandom4ColorStr(a,b,c,d,chart.dark);
        palette << a << b << c << d;
    }
    if (palette.size() != 4) { error = QStringLiteral("原版图表需要四个配色值"); return false; }
    for (const QString& value : palette)
        if (!QColor(value).isValid()) { error = QStringLiteral("图表配色无效"); return false; }
    PresentationChartSeries initial, ending;
    QVector<double> rawInitial, rawEnding;
    bool yuan;
    if (chart.lines)
    {
        yuan = report.lrb.strDW == QStringLiteral("元");
        chart.categories = QStringList{QStringLiteral("营业收入"),QStringLiteral("营业成本"),QStringLiteral("营业利润"),QStringLiteral("利润总额"),QStringLiteral("净利润")};
        initial.name = CWTJ_Base::GetZCFZB_SQName(report.lrb.strSQName);
        ending.name = CWTJ_Base::GetZCFZB_SQName(report.lrb.strBQName);
        rawInitial = {report.lrb.dyysr_sq,report.lrb.dyycb_sq,report.lrb.dyylr_sq,report.lrb.dlrze_sq,report.lrb.djlr_sq};
        rawEnding = {report.lrb.dyysr_bq,report.lrb.dyycb_bq,report.lrb.dyylr_bq,report.lrb.dlrze_bq,report.lrb.djlr_bq};
    }
    else
    {
        yuan = report.zcfzb.strDW == QStringLiteral("元");
        initial.name = CWTJ_Base::GetZCFZB_SQName(report.zcfzb.strQCName);
        ending.name = CWTJ_Base::GetZCFZB_SQName(report.zcfzb.strQMName);
        const bool assets = kind == HistoricalOverviewChart::Assets;
        if (!assets && kind != HistoricalOverviewChart::Liabilities)
        { error = QStringLiteral("未知原版概览图类型"); return false; }
        chart.categories = assets ? QStringList{QStringLiteral("资产合计"),QStringLiteral("流动资产合计"),QStringLiteral("非流动资产合计")}
                                  : QStringList{QStringLiteral("负债合计"),QStringLiteral("流动负债合计"),QStringLiteral("非流动负债合计")};
        chart.title = (assets ? QStringLiteral("资产") : QStringLiteral("负债")) + initial.name + QStringLiteral("和") + ending.name + QStringLiteral("对比情况");
        for (bool opening : {true,false})
        {
            double total = report.zcfzb.GetValue(assets ? QStringLiteral("资产总计") : QStringLiteral("负债总计"), opening);
            const double current = report.zcfzb.GetValue(assets ? QStringLiteral("流动资产合计") : QStringLiteral("流动负债合计"), opening);
            double other = report.zcfzb.GetValue(assets ? QStringLiteral("非流动资产合计") : QStringLiteral("非流动负债合计"), opening);
            // Preserve original zero-triggered aliases/derivations; the source
            // rule's treatment of missing values is not changed by rendering.
            if (assets)
            {
                if (total-current != other && other == 0.0) other = total-current;
            }
            else
            {
                if (other == 0.0) other = report.zcfzb.GetValue(QStringLiteral("长期负债合计"), opening);
                if (other == 0.0 && total != 0.0 && total-current != 0.0) other = total-current;
                if (total == 0.0 && (current != 0.0 || other != 0.0)) total = current+other;
            }
            (opening ? rawInitial : rawEnding) = {total,current,other};
        }
    }
    QVector<double> all = rawInitial; all += rawEnding;
    for (double value : all) if (!std::isfinite(value)) { error = QStringLiteral("图表金额不是有限数值"); return false; }
    const double spread = Range(all) / (yuan ? 10000.0 : 1.0);
    if (!std::isfinite(spread)) { error = QStringLiteral("图表金额范围过大"); return false; }
    chart.labelOffsetPoints = spread >= 100 ? 15 : 1.5;
    chart.labelOffsetsData = {QString::number(spread/30.0,'f',2).toDouble(), -QString::number(spread/15.0,'f',2).toDouble()};
    for (int index = 0; index < rawInitial.size(); ++index)
    {
        initial.values << Rounded(rawInitial[index] / (yuan ? 10000.0 : 1.0));
        ending.values << Rounded(rawEnding[index] / (yuan ? 10000.0 : 1.0));
        initial.colors << QColor(palette[chart.lines || index == 0 ? 0 : 1]);
        ending.colors << QColor(palette[chart.lines ? 1 : index == 0 ? 2 : 3]);
        initial.labels << initial.name+'\n'+Numeric(initial.values.last(),!chart.lines)+QStringLiteral("万");
        ending.labels << ending.name+'\n'+Numeric(ending.values.last(),!chart.lines)+QStringLiteral("万");
    }
    chart.series << initial << ending;
    output = chart;
    return true;
}

bool HistoricalPresentationCharts::Render(const PresentationCartesianChart& chart, QByteArray& output, QString& error,
                                          PresentationChartLayout* layout)
{
    error.clear();
    const int count = chart.categories.size();
    if (count < 1 || count > 32 || chart.series.size() != 2 || chart.size.width() < 400 || chart.size.height() < 300
            || chart.size.width() > 4096 || chart.size.height() > 4096 || chart.labelOffsetsData.size() != 2)
    { error = QStringLiteral("图表结构或尺寸无效"); return false; }
    for(double points:{chart.titlePointSize,chart.categoryPointSize,chart.labelPointSize})
        if(!std::isfinite(points)||points<1||points>36)
        {error=QStringLiteral("图表字号无效");return false;}
    if(!std::isfinite(chart.axisPointSize)||chart.axisPointSize<0||chart.axisPointSize>36
            ||(chart.axisPointSize>0&&chart.axisPointSize<1)
            ||!std::isfinite(chart.plotTop)||chart.plotTop<0||chart.plotTop>chart.size.height()/2)
    {error=QStringLiteral("图表标题布局无效");return false;}
    QVector<double> values;
    for (const auto& series : chart.series)
    {
        if (series.values.size() != count || series.colors.size() != count || series.labels.size() != count)
        { error = QStringLiteral("图表分类、数值和颜色数量不一致"); return false; }
        for (int i = 0; i < count; ++i)
            if (!std::isfinite(series.values[i]) || !series.colors[i].isValid())
            { error = QStringLiteral("无效图表数值或颜色"); return false; }
        values += series.values;
    }
    if (!std::isfinite(chart.labelOffsetPoints) || std::abs(chart.labelOffsetPoints) > 1000
            || !std::isfinite(chart.labelOffsetsData[0]) || !std::isfinite(chart.labelOffsetsData[1]))
    { error = QStringLiteral("图表标注偏移无效"); return false; }
    const auto limits = std::minmax_element(values.begin(), values.end());
    double lo = *limits.first, hi = *limits.second;
    if (!chart.lines) { lo = qMin(0.0,lo); hi = qMax(0.0,hi); }
    if (lo == hi) { const double delta = lo == 0.0 ? 0.05 : std::abs(lo)*0.05; lo -= delta; hi += delta; }
    const double span = hi-lo;
    if (!std::isfinite(span) || span <= 0 || span > 1e100)
    { error = QStringLiteral("图表数值范围无法绘制"); return false; }
    if (chart.lines || lo < 0) lo -= span*0.05;
    if (chart.lines || hi > 0) hi += span*0.05;
    // Annotations are not clipped at the figure boundary in tight exports.
    // Render into a bounded overscan surface, then crop visible content below.
    QImage image(chart.size+QSize(512,256), QImage::Format_ARGB32_Premultiplied);
    if (image.isNull()) { error=QStringLiteral("无法分配图表画布"); return false; }
    image.setDotsPerMeterX(3937); image.setDotsPerMeterY(3937);
    image.fill(Qt::transparent);
    QPainter painter(&image);
    painter.translate(256,128);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    painter.setFont(Font(10));
    const QFontMetricsF metrics(painter.font());
    const QFontMetricsF labelValidationMetrics(Font(chart.labelPointSize));
    for (const auto& series : chart.series) for (const QString& label : series.labels)
        for (const QString& line : label.split('\n')) if (labelValidationMetrics.width(line)>480)
        { error=QStringLiteral("图表标注过长，无法完整绘制"); return false; }
    // Match the original AutoLocator's 1/2/2.5/5 step family and cap of nine
    // intervals; its vertical tick spacing is two nominal ten-point labels.
    const int bins = qBound(3, int((chart.size.height()-90) / (20.0*100/72.0)), 9);
    const double ideal = (hi-lo)/bins;
    const double power = std::pow(10.0,std::floor(std::log10(ideal)));
    if (!std::isfinite(power) || power <= 0)
    { error = QStringLiteral("图表数值范围过小，无法生成刻度"); return false; }
    double step = 10*power;
    for (double multiplier : {1.0,2.0,2.5,5.0,10.0})
        if (multiplier*power >= ideal) { step=multiplier*power; break; }
    QVector<double> ticks;
    QStringList tickLabels;
    double tickWidth = 0;
    int decimals=0;
    while(decimals<12 && std::abs(step*std::pow(10.0,decimals)-std::round(step*std::pow(10.0,decimals)))>1e-8)
        ++decimals;
    for (double value = std::ceil(lo/step)*step; value <= hi+step*1e-9 && ticks.size() < 64; value += step)
    {
        if (std::abs(value) < step*1e-9) value = 0;
        ticks << value;
        tickLabels << QString::number(value,'f',decimals);
        tickWidth = qMax(tickWidth,metrics.width(tickLabels.last()));
    }
    const double left = (chart.lines ? 48 : 45)+tickWidth+(chart.axisPointSize>0?(chart.axisPointSize-10)*100/72.0:0);
    const double top = chart.plotTop>0?chart.plotTop:(chart.lines ? 52 : 37);
    const double right = chart.size.width()-(chart.lines ? 64 : 15);
    const QRectF plot(left,top,right-left,chart.size.height()-41-top-qMax(0.0,chart.categoryPointSize-10)*1.4);
    const double xSpan = chart.lines ? qMax(1,count-1)*1.1 : (count-1+0.7)*1.1;
    const double xLo = chart.lines ? -(count-1)*0.05 : -0.35-(count-1+0.7)*0.05;
    auto x = [&](double value) { return plot.left()+(value-xLo)/xSpan*plot.width(); };
    auto y = [&](double value) { return plot.bottom()-(value-lo)/(hi-lo)*plot.height(); };
    const QColor axes = chart.dark ? QColor(Qt::white) : QColor(Qt::black);
    painter.save(); painter.setClipRect(plot);
    QPen grid(QColor(176,176,176,178), 0.8*100/72.0);
    grid.setDashPattern(QVector<qreal>{3.7,1.6});
    auto drawGrid = [&]() {
        painter.setPen(grid);
        for (double value : ticks) painter.drawLine(QPointF(plot.left(),y(value)),QPointF(plot.right(),y(value)));
    };
    if (chart.lines) drawGrid();
    for (int series = 0; series < 2; ++series)
    {
        const auto& data = chart.series[series];
        if (chart.lines)
        {
            QPainterPath path;
            for (int i = 0; i < count; ++i) { const QPointF point(x(i),y(data.values[i])); if (i) path.lineTo(point); else path.moveTo(point); }
            painter.setPen(QPen(data.colors[0],3.5*100/72.0)); painter.setBrush(Qt::NoBrush); painter.drawPath(path);
            painter.setBrush(data.colors[0]); painter.setPen(Qt::NoPen);
            for (int i = 0; i < count; ++i) painter.drawEllipse(QPointF(x(i),y(data.values[i])),4*100/72.0,4*100/72.0);
        }
        else for (int i = 0; i < count; ++i)
        {
            const double center = i + (series ? 0.175 : -0.175);
            painter.fillRect(QRectF(QPointF(x(center-0.175),y(0)),QPointF(x(center+0.175),y(data.values[i]))).normalized(),data.colors[i]);
        }
    }
    if (!chart.lines) drawGrid(); // original grid is visible across filled bars
    painter.restore();
    painter.setPen(QPen(axes,0.8*100/72.0));
    painter.drawLine(plot.bottomLeft(),plot.topLeft()); painter.drawLine(plot.bottomLeft(),plot.bottomRight());
    for (int index=0; index<ticks.size(); ++index)
    {
        const double value=ticks[index];
        painter.drawLine(QPointF(plot.left()-5,y(value)),QPointF(plot.left(),y(value)));
        painter.drawText(QRectF(25,y(value)-metrics.height()/2,plot.left()-34,metrics.height()),Qt::AlignRight|Qt::AlignVCenter,tickLabels[index]);
    }
    painter.setFont(Font(chart.categoryPointSize));
    const QFontMetricsF categoryMetrics(painter.font());
    for (int i = 0; i < count; ++i)
    {
        painter.drawLine(QPointF(x(i),plot.bottom()),QPointF(x(i),plot.bottom()+5));
        painter.drawText(QRectF(x(i)-120,plot.bottom()+8,240,categoryMetrics.height()*1.4),Qt::AlignHCenter|Qt::AlignTop,chart.categories[i]);
    }
    painter.save();
    painter.setFont(Font(chart.axisPointSize>0?chart.axisPointSize:(chart.lines ? 12 : 10)));
    const QString axisTitle=chart.yAxisTitle.isEmpty()?QStringLiteral("金额（万元）"):chart.yAxisTitle;
    const QFontMetricsF titleMetrics(painter.font());
    // Tight-layout leaves 15 nominal pixels before the ylabel's glyph bounds,
    // not before an arbitrary rotated text rectangle. This also fixes PNG crop.
    painter.translate(15-titleMetrics.tightBoundingRect(axisTitle).top(),plot.center().y()); painter.rotate(-90);
    painter.drawText(QPointF(-titleMetrics.width(axisTitle)/2,0),axisTitle); painter.restore();
    if (!chart.title.isEmpty())
    { painter.setFont(Font(chart.titlePointSize)); painter.drawText(QRectF(plot.left(),8,plot.width(),25),Qt::AlignCenter,chart.title); }
    painter.setFont(Font(chart.labelPointSize));
    const QFontMetricsF labelMetrics(painter.font());
    for (int series = 0; series < 2; ++series)
    {
        const auto& data = chart.series[series];
        for (int i = 0; i < count; ++i)
        {
            const double horizontal = chart.lines ? x(i+(series ? 0.2 : -0.2))
                : x(i+(series ? 0.175 : -0.175)) + (series ? 1 : -1)*chart.labelOffsetPoints*100/72.0;
            const double vertical = y(data.values[i]+(chart.lines ? chart.labelOffsetsData[series] : 0));
            painter.setPen(chart.lines ? data.colors[i] : chart.dark ? QColor("#d9d9d9") : QColor("#1B2940"));
            // Matplotlib line labels use a baseline anchor, whereas bar
            // annotations use a bottom anchor. Aligning both to a Qt rectangle
            // bottom shifts the line's amount above its original data position.
            const QStringList lines=data.labels[i].split('\n');
            const QRectF fontBox=labelMetrics.tightBoundingRect(QStringLiteral("lp"));
            const double descent=qMax(0.0,fontBox.bottom());
            double baseline=vertical-(chart.lines?0:descent);
            for(int line=lines.size()-1;line>=0;--line)
            {
                const QRectF box=labelMetrics.tightBoundingRect(lines[line]);
                painter.drawText(QPointF(horizontal-labelMetrics.width(lines[line])/2,baseline),lines[line]);
                baseline-=qMax(-box.top(),-fontBox.top())*1.2+qMax(descent,box.bottom());
            }
        }
    }
    if (chart.lines)
    {
        const double point=100.0/72.0;
        const double width = qMax(metrics.width(chart.series[0].name),metrics.width(chart.series[1].name))+36*point;
        const double lineHeight=qMax(metrics.tightBoundingRect(QStringLiteral("lp")).height(),
                qMax(metrics.tightBoundingRect(chart.series[0].name).height(),metrics.tightBoundingRect(chart.series[1].name).height()));
        QRectF legend(chart.size.width()*0.97-width-5*point,chart.size.height()*0.05+5*point,width,lineHeight*2+13*point);
        painter.setPen(QColor("#cccccc")); painter.setBrush(QColor(255,255,255,204)); painter.drawRoundedRect(legend,3,3);
        for (int series = 0; series < 2; ++series)
        {
            const double center = legend.top()+4*point+lineHeight/2+series*(lineHeight+5*point);
            painter.setPen(QPen(chart.series[series].colors[0],3.5*100/72.0));
            painter.drawLine(QPointF(legend.left()+4*point,center),QPointF(legend.left()+24*point,center));
            painter.setBrush(chart.series[series].colors[0]);
            painter.drawEllipse(QPointF(legend.left()+14*point,center),4*point,4*point);
            painter.setPen(Qt::black); painter.drawText(QRectF(legend.left()+32*point,center-metrics.height()/2,width-36*point,metrics.height()),Qt::AlignLeft|Qt::AlignVCenter,chart.series[series].name);
        }
    }
    painter.end();
    // Transparent print assets retain a ten-pixel border around visible
    // content, corresponding to the original tight PNG export's 0.1 inch pad.
    int minX=image.width(),minY=image.height(),maxX=-1,maxY=-1;
    for (int row=0;row<image.height();++row)
    {
        const QRgb* pixels=reinterpret_cast<const QRgb*>(image.constScanLine(row));
        for (int column=0;column<image.width();++column) if(qAlpha(pixels[column]))
        { minX=qMin(minX,column); maxX=qMax(maxX,column); minY=qMin(minY,row); maxY=qMax(maxY,row); }
    }
    if(maxX<minX) { error=QStringLiteral("原生图表没有可见内容"); return false; }
    image=image.copy(QRect(QPoint(minX-10,minY-10),QPoint(maxX+10,maxY+10)));
    QByteArray png; QBuffer buffer(&png);
    if (!buffer.open(QIODevice::WriteOnly) || !image.save(&buffer,"PNG"))
    { error = QStringLiteral("无法编码原生图表 PNG"); return false; }
    output = png;
    if(layout)
    {
        layout->plot=plot; layout->yMinimum=lo; layout->yMaximum=hi;
        layout->ticks=ticks; layout->tickLabels=tickLabels;
    }
    return true;
}

bool HistoricalPresentationCharts::AppendOverviewImage(HistoricalOverviewChart kind, const QByteArray& png,
                                                       PresentationTemplatePlan& plan, QString& error)
{
    error.clear();
    if (kind != HistoricalOverviewChart::Assets && kind != HistoricalOverviewChart::Liabilities
            && kind != HistoricalOverviewChart::Profit)
    { error = QStringLiteral("未知原版概览图类型"); return false; }
    QImage image;
    if (!image.loadFromData(png, "PNG") || image.width() <= 0 || image.height() <= 0)
    { error = QStringLiteral("原版概览图 PNG 无效"); return false; }
    const bool profit = kind == HistoricalOverviewChart::Profit;
    // Centimetre hundredths emitted by the original InsertPng calls:
    // (118,122,405) -> (2.94,3.04,10.08); (50,130,600) -> (1.24,3.24,14.94).
    // Keep the captured coordinates explicit: x87/constant folding can round
    // 1.245 differently, and parsing 2.94 then truncating loses one EMU in Qt.
    PresentationTemplateImage placed;
    placed.slide = profit ? 18 : kind == HistoricalOverviewChart::Assets ? 1 : 7;
    placed.name = profit ? QStringLiteral("lrbwhole.png") : kind == HistoricalOverviewChart::Assets
            ? QStringLiteral("zzcbh.png") : QStringLiteral("zfzbh.png");
    placed.png = png;
    placed.x = (profit ? 124 : 294)*3600;
    placed.y = (profit ? 324 : 304)*3600;
    placed.height = (profit ? 1494 : 1008)*3600;
    placed.width = qRound64(double(placed.height)*image.width()/image.height());
    plan.images.append(placed);
    return true;
}
