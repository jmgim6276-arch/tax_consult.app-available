#include "historicalfinancialassetschapter.h"
#include "cwtjms.h"
#include "cwtjzb.h"
#include <QBuffer>
#include <QFontMetricsF>
#include <QImage>
#include <QLocale>
#include <QPainter>
#include <QtMath>
#include <algorithm>
#include <cmath>

bool HistoricalFinancialAssetsChapter::Build(CWBB& cwbb, ENUM_CWTJ_HY ehy,
        ENUM_Report_Theme theme, const QStringList& colors, FinancialAssetsChartData& output,
        PresentationTemplatePlan& outputPlan, QString& error)
{
    error.clear();
    if (theme < etheme_ppt_commercial || theme > etheme_ppt_white)
    { error=QStringLiteral("财务资产章节仅支持五套固定 PPT 模板"); return false; }
    vector<ZCFZB_Item> veczcxm, selected;
    cwbb.zcfzb.Get_xm(veczcxm,ezcfz_zc);
    if (veczcxm.empty())
    { error=QStringLiteral("资产负债表中未解析到任何资产项目"); return false; }
    // 要重点分析的项目
    QList<QString> lstxm;
    lstxm.append("货币资金");
    lstxm.append("应收账款");
    lstxm.append("存货");
    lstxm.append("其他应收款");
    lstxm.append("固定资产");
    lstxm.append("固定资产合计");
    lstxm.append("固定资产总计");
    lstxm.append("固定资产账面价值");
    lstxm.append("固定资产净额");
    lstxm.append("无形资产");
    lstxm.append("长期待摊费用");
    lstxm.append("交易性金融资产");
    lstxm.append("以公允价值计量且其变动计入当期损益的金融资产");
    lstxm.append("衍生金融资产");
    lstxm.append("长期股权投资");
    lstxm.append("债权投资");
    lstxm.append("债券投资");
    lstxm.append("其他债权投资");
    lstxm.append("其他债券投资");
    lstxm.append("其他权益工具投资");
    lstxm.append("投资性房地产");
    lstxm.append("其他非流动金融资产");
    for (ZCFZB_Item item : veczcxm)
    {
        if (lstxm.contains(item.strName)) // 如果期初、期末都为0，像存货是可以分析一下的
            selected.push_back(item);
    }

    vector<ZCFZB_Item> active;
    for (const ZCFZB_Item& item : selected) {
        if (!std::isfinite(item.dqc) || !std::isfinite(item.dqm))
        { error=QStringLiteral("资产项目金额不是有限数值"); return false; }
        if ((item.dqc==0.0 && item.dqm==0.0 && item.strName!=QStringLiteral("存货")) || item.dqm<0.0) continue;
        active.push_back(item);
    }
    FinancialAssetsChartData chart;
    PresentationTemplatePlan plan=outputPlan;
    if (active.empty()) {
        for (int page=2;page<=6;++page) plan.deletedSlides.append(page);
        output=chart; outputPlan=plan; return true;
    }
    const int count=static_cast<int>(active.size());
    const int slide=qMin(count+1,6);
    for (int page=2;page<=6;++page) if (page!=slide) plan.deletedSlides.append(page);
    const bool bYuan=cwbb.zcfzb.strDW==QStringLiteral("元");
    chart.dark=theme==etheme_ppt_dark;
    QStringList palette=colors;
    if (palette.isEmpty()) {
        QString a,b,c,d;
        CWTJ_Base::GetRandom4ColorStr(a,b,c,d,chart.dark);
        palette << a << b << c << d;
    }
    if (palette.size()!=4) { error=QStringLiteral("原版图表需要四个配色值"); return false; }
    for (const QString& value : palette) if (!QColor(value).isValid())
    { error=QStringLiteral("图表配色无效"); return false; }
    chart.openingColor=QColor(palette[0]); chart.closingColor=QColor(palette[1]);
    chart.openingLabel=CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName);
    chart.closingLabel=CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName);
    chart.title=QStringLiteral("资产重点项目")+chart.openingLabel+QStringLiteral("和期末对比情况");
    for (auto it=active.rbegin();it!=active.rend();++it) {
        chart.categories.append(it->strName);
        chart.opening.append(CWTJ_Base::GetStrDouble(bYuan?it->dqc/10000.0:it->dqc).toDouble());
        chart.closing.append(CWTJ_Base::GetStrDouble(bYuan?it->dqm/10000.0:it->dqm).toDouble());
    }
    CWTJ_MS cwtjms; CWTJ_ZB cwtjzb;
    QString strLine;
    if (count<=4) {
        PresentationTemplateReplacement replacement; replacement.slide=slide;
        int index=0;
        for (ZCFZB_Item item : active) {
            QString change;
            if (qFuzzyCompare(item.dqc,item.dqm)) change=QStringLiteral("--");
            else if (item.dqc!=0.0) {
                change=CWTJ_Base::GetChangeBFB(item.dqm,item.dqc);
                if (change.startsWith('+')) change.replace(QStringLiteral("+"),QStringLiteral("↑"));
                else if (change.startsWith('-')) change.replace(QStringLiteral("-"),QStringLiteral("↓"));
            } else change=(item.dqm>0.0?QStringLiteral("↑"):QStringLiteral("↓"))
                    +CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0:item.dqm)+QStringLiteral("万");
            const QString prefix=QString::number(++index)+QLatin1Char('-');
            const QStringList values={item.strName,cwbb.zcfzb.strQCName,
                CWTJ_Base::GetLocaleDouble(bYuan?item.dqc/10000.0:item.dqc)+QStringLiteral("万"),
                cwbb.zcfzb.strQMName,CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0:item.dqm)+QStringLiteral("万"),
                QStringLiteral("变动幅度"),change,cwtjzb.GetZCZBFX(cwbb,item,ehy)};
            // The original four-card slide has no change-caption/value placeholders.
            // Original ReplaceText ignores these two unused map entries.
            for (int i=0;i<values.size();++i) {
                if (count==4 && (i==5 || i==6)) continue;
                replacement.values[prefix+QString::number(i+1)].text=values[i];
            }
        }
        plan.replacements.append(replacement);
    } else {
        PresentationTemplateTable table; table.slide=6;
        for (size_t i=0; i<selected.size(); ++i)
        {
            ZCFZB_Item item = selected.at(i);
            if ((item.dqc==0.0f && item.dqm==0.0f && item.strName!="存货") || item.dqm<0.0f)
                continue;

            strLine.clear();
            if (!qFuzzyCompare(item.dqc, item.dqm))
            {
                strLine += "从";
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(item.dqc/10000.0f):item.dqc);
                strLine += "万元";
                if (item.dqm > item.dqc) // 上升了
                    strLine += cwtjms.GetIncrease();
                else
                    strLine += cwtjms.GetDecrease();
                strLine += "到";
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm);
                strLine += "万元";
                strLine += "，";

                if (qFuzzyCompare(item.dqm, 0.0f)) // 期末降为0了
                    strLine += cwtjms.GetTo0MS(item.strName);
                else
                {
                    if (item.dqm > item.dqc) // 上升了
                        strLine += cwtjms.GetIncrease();
                    else
                        strLine += cwtjms.GetDecrease();
                    strLine += "了";
                    strLine += CWTJ_Base::GetLocaleDouble(bYuan?((item.dqm-item.dqc)/10000.0f):(item.dqm-item.dqc)).remove('-');
                    strLine += "万元";
                    if (item.dqc != 0.0f)
                    {
                        strLine += "（";
                        strLine += CWTJ_Base::GetChangeBFB(item.dqm, item.dqc);
                        strLine += "），";
                    }
                    else
                        strLine += "，";

                    strLine += cwtjzb.GetZCZBFX(cwbb, selected.at(i), ehy);
                }
            }
            else
            {
                QString strReturn = cwtjzb.GetZCZBFX(cwbb, selected.at(i), ehy);
                if (!strReturn.isEmpty())
                    strLine += strReturn;
                else
                    strLine += "期初与期末的值" + cwtjms.GetSame();
            }

            table.rows.append(QStringList{item.strName, strLine});
        }

        plan.tables.append(table);
        PresentationTemplateRowHeight height; height.slide=6;
        const double inches=count==5?1.058:count==6?0.908:count==7?0.799:count==8?0.705:0.605;
        height.height=static_cast<qint64>(inches*914400.0);
        plan.rowHeights.append(height);
    }
    output=chart; outputPlan=plan;
    return true;
}

bool HistoricalFinancialAssetsChapter::Render(const FinancialAssetsChartData& chart, QByteArray& output, QString& error)
{
    error.clear();
    const int count=chart.categories.size();
    if (!count || chart.opening.size()!=count || chart.closing.size()!=count
            || !chart.openingColor.isValid() || !chart.closingColor.isValid())
    { error=QStringLiteral("资产图表数据不完整"); return false; }
    QImage image(650,650,QImage::Format_ARGB32_Premultiplied); image.fill(Qt::transparent);
    QPainter painter(&image); painter.setRenderHint(QPainter::Antialiasing);
    QFont font(QStringLiteral("Microsoft YaHei")); font.setPixelSize(14); painter.setFont(font);
    const QFontMetricsF metrics(font);
    double categoryWidth=0, amountWidth=0, amountInkHeight=0, lo=0, hi=0;
    const auto amount=[](double value) { return QString::number(value,'f',2)+QStringLiteral("万"); };
    for(int i=0;i<count;++i) {
        categoryWidth=qMax(categoryWidth,metrics.width(chart.categories[i]));
        for(double value : {chart.opening[i],chart.closing[i]}) {
            if(!std::isfinite(value)) { error=QStringLiteral("资产图表金额不是有限数值"); return false; }
            lo=qMin(lo,value); hi=qMax(hi,value); amountWidth=qMax(amountWidth,metrics.width(amount(value)));
            amountInkHeight=qMax(amountInkHeight,metrics.tightBoundingRect(amount(value)).height());
        }
    }
    const QRectF plot(categoryWidth+18,82,650-categoryWidth-amountWidth-48,510);
    // Adjacent labels need their visible glyph bounds plus a two-pixel gap.
    // Font line height includes unused leading and rejected a readable nine-row plot.
    if(plot.width()<180 || plot.height()/count*0.35<amountInkHeight+2.0)
    { error=QStringLiteral("原版资产图表空间不足，需单独验收分页方案"); return false; }
    if(lo==hi) {lo=-0.05;hi=0.05;}
    const double span=hi-lo; lo-=span*0.05; hi+=span*0.05;
    const auto x=[&](double value){return plot.left()+(value-lo)/(hi-lo)*plot.width();};
    const QColor foreground=chart.dark?QColor("#d9d9d9"):QColor("#1B2940");
    painter.setPen(foreground);
    QFont title=font;title.setPixelSize(17);painter.setFont(title);
    painter.drawText(QRectF(0,6,650,25),Qt::AlignCenter,chart.title);
    painter.setFont(font);
    painter.fillRect(QRectF(20,40,17,11),chart.openingColor);
    painter.drawText(QPointF(42,51),chart.openingLabel);
    const double legendX=55+metrics.width(chart.openingLabel);
    painter.fillRect(QRectF(legendX,40,17,11),chart.closingColor);
    painter.drawText(QPointF(legendX+22,51),chart.closingLabel);
    const double magnitude=std::pow(10.0,std::floor(std::log10((hi-lo)/6.0)));
    double step=10.0*magnitude;
    for(double multiple : {1.0,2.0,2.5,5.0,10.0}) if(multiple*magnitude >= (hi-lo)/6.0) {step=multiple*magnitude;break;}
    const int firstTick=static_cast<int>(std::ceil(lo/step));
    const int lastTick=static_cast<int>(std::floor(hi/step));
    for(int tick=firstTick;tick<=lastTick;++tick) {
        const double value=tick*step;
        QPen grid(foreground);grid.setStyle(Qt::DashLine);grid.setColor(QColor(chart.dark?"#666666":"#cccccc"));
        painter.setPen(grid);painter.drawLine(QPointF(x(value),plot.top()),QPointF(x(value),plot.bottom()));
        painter.setPen(foreground);
        painter.drawText(QRectF(x(value)-40,plot.bottom()+5,80,20),Qt::AlignCenter,QString::number(value,'g',4));
    }
    painter.drawLine(plot.bottomLeft(),plot.bottomRight());painter.drawLine(plot.topLeft(),plot.bottomLeft());
    const double row=plot.height()/count;
    for(int i=0;i<count;++i) {
        const double center=plot.bottom()-row*(i+0.5);
        painter.drawText(QRectF(2,center-12,categoryWidth+8,24),Qt::AlignRight|Qt::AlignVCenter,chart.categories[i]);
        for(int series=0;series<2;++series) {
            const double value=series?chart.closing[i]:chart.opening[i];
            const double y=center+(series?0.175:-0.175)*row;
            painter.fillRect(QRectF(qMin(x(0),x(value)),y-row*0.175,qAbs(x(value)-x(0)),row*0.35),
                             series?chart.closingColor:chart.openingColor);
            // Preserve the original at-end amount labels and account for negative bars.
            painter.drawText(QPointF(x(value)+2,y+(metrics.ascent()-metrics.descent())/2),amount(value));
        }
    }
    painter.drawText(QRectF(0,622,650,24),Qt::AlignCenter,QStringLiteral("金额（万元）"));
    painter.end();
    QByteArray bytes;QBuffer buffer(&bytes);
    if(!buffer.open(QIODevice::WriteOnly)||!image.save(&buffer,"PNG"))
    {error=QStringLiteral("无法编码资产图表 PNG");return false;}
    output=bytes;return true;
}

bool HistoricalFinancialAssetsChapter::AppendImage(const FinancialAssetsChartData& chart,
        const QByteArray& png, PresentationTemplatePlan& plan, QString& error)
{
    error.clear();
    const int count=chart.categories.size();
    if(!count) return true;
    QImage image;
    if(!image.loadFromData(png,"PNG")) {error=QStringLiteral("资产图表 PNG 无效");return false;}
    PresentationTemplateImage picture;
    picture.slide=qMin(count+1,6);picture.name=QStringLiteral("zcgjxm.png");picture.png=png;
    picture.x=(count==2||count==3?132:52)*3600;picture.y=256*3600;picture.height=1584*3600;
    picture.width=qRound64(double(picture.height)*image.width()/image.height());
    plan.images.append(picture);return true;
}
