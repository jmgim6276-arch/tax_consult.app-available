#include "smarttaxreports.h"
#include "historicalequitysource.h"
#include "historicalclosuresource.h"
#include "historicalchartcompiler.h"
#include "historicalhtmlrenderer.h"
#include <QFile>
#include <QRegularExpression>
#include <QSet>
#include <cmath>

namespace {
QString AssetDataUrl(const QString& name,const QString& mime,QString& error)
{
    QFile file(QStringLiteral(":/historical/")+name);
    if(!file.open(QIODevice::ReadOnly)) { error=QStringLiteral("离线报告资源缺失：")+name; return QString(); }
    QByteArray bytes=file.readAll();
    if(name==QStringLiteral("fontawesome4/css/font-awesome.min.css")) {
        QString css=QString::fromUtf8(bytes);
        QRegularExpression urls(QStringLiteral("url\\(['\"]?\\.\\./fonts/([^)'\"]+)['\"]?\\)"));
        auto matches=urls.globalMatch(css);
        while(matches.hasNext()) {
            const auto match=matches.next(); const QString filename=match.captured(1).section('?',0,0).section('#',0,0);
            QString font=AssetDataUrl(QStringLiteral("fontawesome4/fonts/")+filename,QStringLiteral("application/octet-stream"),error);
            if(font.isEmpty()) return QString();
            css.replace(match.captured(0),QStringLiteral("url('")+font+QStringLiteral("')"));
        }
        bytes=css.toUtf8();
    }
    return QStringLiteral("data:")+mime+QStringLiteral(";base64,")+QString::fromLatin1(bytes.toBase64());
}

bool Render(const QString& specification,const QString& body,QString& html,QString& error)
{
    QFile schema(QStringLiteral(":/historical/historical-chart-schema.json"));
    if(!schema.open(QIODevice::ReadOnly)) { error=QStringLiteral("报告图表资源缺失。"); return false; }
    QList<HistoricalChart> charts; QMap<QString,QString> fragments;
    if(!HistoricalChartCompiler::Compile(specification,schema.readAll(),charts,fragments,error)
            || !HistoricalHtmlRenderer::ExpandTemplate(body,fragments,html,error)) return false;
    const bool missingTailwind=html.contains(QStringLiteral("tailwind.config")) && !html.contains(QStringLiteral("https://cdn.tailwindcss.com"));
    const QMap<QString,QString> assets={
        {"https://cdn.tailwindcss.com","tailwind.js"},
        {"https://cdn.jsdelivr.net/npm/bootstrap@5.3.0/dist/css/bootstrap.min.css","bootstrap.min.css"},
        {"https://cdn.jsdelivr.net/npm/font-awesome@4.7.0/css/font-awesome.min.css","fontawesome4/css/font-awesome.min.css"},
        {"https://cdn.jsdelivr.net/npm/chart.js@4.4.8/dist/chart.umd.min.js","chart.umd.js"},
        {"https://cdn.jsdelivr.net/npm/chartjs-plugin-datalabels@2.2.0/dist/chartjs-plugin-datalabels.min.js","chartjs-plugin-datalabels.min.js"}};
    for(auto it=assets.begin();it!=assets.end();++it) if(html.contains(it.key())) {
        QString data=AssetDataUrl(it.value(),it.value().endsWith(".css")?"text/css":"application/javascript",error);
        if(data.isEmpty()) return false;
        html.replace(it.key(),data);
    }
    if(missingTailwind) {
        QString data=AssetDataUrl(QStringLiteral("tailwind.js"),QStringLiteral("application/javascript"),error);
        if(data.isEmpty()) return false;
        html.insert(html.indexOf(QStringLiteral("<head>"))+6,QStringLiteral("<script src=\"")+data+QStringLiteral("\"></script>"));
    }
    QString script=QStringLiteral("<script>window.historicalReportCharts=[];\n");
    if(!charts.isEmpty()) {
        const QString data=AssetDataUrl(QStringLiteral("echarts.min.js"),QStringLiteral("application/javascript"),error);
        if(data.isEmpty()) return false;
        html.insert(html.indexOf(QStringLiteral("</head>")),QStringLiteral("<script src=\"")+data+QStringLiteral("\"></script>"));
        for(const HistoricalChart& chart:charts) {
            script+=QStringLiteral("var %1=echarts.init(document.getElementById('%1'),'%2',{renderer:'canvas'});\n")
                .arg(chart.id,chart.theme);
            script+=chart.id+QStringLiteral(".setOption(")+HistoricalChartCompiler::JavascriptValue(chart.option)
                +QStringLiteral(");window.historicalReportCharts.push(")+chart.id+QStringLiteral(");\n");
        }
    }
    script+=QStringLiteral("window.addEventListener('resize',function(){window.historicalReportCharts.forEach(function(c){c.resize();});});\n"
                          "document.documentElement.dataset.reportChartsReady='true';\n");
    script.replace(QStringLiteral("</"),QStringLiteral("<\\/")); script+=QStringLiteral("</script>");
    html.insert(html.lastIndexOf(QStringLiteral("</body>")),script);
    if(!html.contains(QStringLiteral("name=\"viewport\"")))
        html.insert(html.indexOf(QStringLiteral("</head>")),QStringLiteral("<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">"));
    html.insert(html.indexOf(QStringLiteral("</head>")),QStringLiteral("<style>.chart-container{max-width:100%}.smart-tax-context{max-width:1100px;margin:24px auto;padding:20px;color:#343a40;background:#fff;font:14px/1.7 'Microsoft YaHei',sans-serif}.smart-tax-context table{width:100%;border-collapse:collapse}.smart-tax-context td{padding:4px 12px;border-bottom:1px solid #ddd}</style>"));
    return true;
}
SmartTaxResult Error(SmartTaxResult r,const QString& message,const QString& field=QString())
{
    r.ok=false; r.error=message; r.errorField=field; r.rows.clear(); r.reportHtml.clear(); return r;
}
}

SmartTaxResult SmartTaxReports::Generate(const SmartTaxRequest& request,SmartTaxResult result)
{
    QMap<QString,double> v=result.inputsInYuan;
    QString specification,body,error;
    QList<int> reportSlots;
    if(request.scenarioId==QStringLiteral("equity-structure")) {
        if(request.shareholders.isEmpty() || request.shareholders.size()>10)
            return Error(result,QStringLiteral("请填写 1 至 10 位股东。"),"shareholders");
        vector<COLLIDES_IMAGE_INFO> owners; vector<int> indices;
        QSet<int> reservedSlots;
        for(const SmartTaxRequest::Shareholder& owner:request.shareholders) {
            if(owner.slotIndex<-1 || owner.slotIndex>=10
                    || (owner.slotIndex>=0 && reservedSlots.contains(owner.slotIndex)))
                return Error(result,QStringLiteral("股东席位须在 1 至 10 号之间且不能重复。"),"shareholders");
            if(owner.slotIndex>=0) reservedSlots.insert(owner.slotIndex);
        }
        qint64 total=0; bool allLimited=true;
        for(const SmartTaxRequest::Shareholder& owner:request.shareholders) {
            if(owner.type<0 || owner.type>3 || !std::isfinite(owner.share) || owner.share<=0 || owner.share>100
                    || std::abs(owner.share*100-std::round(owner.share*100))>0.000001)
                return Error(result,QStringLiteral("股东身份须有效，持股比例须大于 0、不超过 100%，最多两位小数。"),"shareholders");
            int slot=owner.slotIndex;
            if(slot<0) {
                slot=0;
                while(reservedSlots.contains(slot)) ++slot;
                reservedSlots.insert(slot);
            }
            COLLIDES_IMAGE_INFO item; item.eGDType=static_cast<ENUM_GD_TYPE>(owner.type);
            item.dbl=owner.share; item.bGP=owner.generalPartner; item.nIndex=owners.size();
            indices.push_back(slot); owners.push_back(item); reportSlots<<slot;
            total+=qRound64(owner.share*100); allLimited=allLimited && !owner.generalPartner;
            SmartTaxRow row; row.id=QStringLiteral("owner%1").arg(slot+1);
            row.label=QStringLiteral("第 %1 号股东持股比例").arg(slot+1); row.value=owner.share; row.percent=true;
            result.rows<<row;
        }
        if(total!=10000) return Error(result,QStringLiteral("持股比例合计为 %1%，请调整为 100%。").arg(total/100.0,0,'f',2),"shareholders");
        const bool companyRules=v["targetType"]==0 || allLimited;
        // Preserve the original caller's all-LP fallback to company-rule analysis.
        if(v["targetType"]==1 && allLimited)
            result.notes<<QStringLiteral("原版在所有合伙人均为 LP 时使用公司股权分析分支；此分支不证明该合伙结构有效。");
        if(v["targetType"]==1 && request.shareholders.size()==1)
            return Error(result,QStringLiteral("合伙企业请填写至少两位合伙人。"),"shareholders");
        HistoricalEquitySource source;
        if(!source.GenerateReport(owners,indices,companyRules,specification,body,error)) return Error(result,error);
        result.conclusion=QStringLiteral("股权设计分析报告已生成，包含持股结构、控制权及股东身份分析。");
        bool sparseSlots=false;
        for(int i=0;i<reportSlots.size();++i) if(reportSlots[i]!=i) sparseSlots=true;
        result.notes<< (sparseSlots
            ? QStringLiteral("此处分析一层直接持股关系；各股东编号与股权图中的席位一致。")
            : QStringLiteral("此处分析一层直接持股关系；各股东编号与输入表格行号一致。"));
    } else {
        static const char* keys[]={"cash","receivables","inventory","fixedAssets","intangibles","otherReceivables",
            "shortLoans","longLoans","payables","payroll","taxPayable","otherPayables","capital","capitalReserve",
            "surplusReserve","retainedProfit","totalAssets","totalLiabilities"};
        double b[18]; for(int i=0;i<18;++i) b[i]=v[keys[i]];
        if(b[16]<=0 || b[17]<=0)
            return Error(result,QStringLiteral("原版注销报告要求资产合计、负债合计均大于 0；零负债企业暂不适用此原版入口。"),b[16]<=0?"totalAssets":"totalLiabilities");
        HistoricalClosureSource source;
        if(!source.GenerateReport(b[0],b[1],b[2],b[3],b[4],b[5],b[6],b[7],b[8],b[9],b[10],b[11],b[12],b[13],b[14],b[15],b[16],b[17],
            static_cast<ENUM_CWBB_QYLX>(v["taxpayer"]),static_cast<ENUM_CWBB_QYSX>(v["enterprise"]),
            static_cast<ENUM_CWBB_DQ>(v["region"]),specification,body,error)) return Error(result,error);
        for(int i=16;i<18;++i) {
            SmartTaxRow row; row.id=keys[i]; row.label=i==16?QStringLiteral("资产合计"):QStringLiteral("负债合计");
            row.value=b[i]; result.rows<<row;
        }
        result.conclusion=QStringLiteral("企业注销清账分析报告已生成，按本次余额展示科目清理方案。");
        result.notes<<QStringLiteral("报告中的处置价格、回收比例等部分数值由原版构造为示例；不同方案互斥，不能将其税额直接相加。")
                    <<QStringLiteral("仅含所列常用科目；总额使用本次输入值，不自动补平资产负债表。固定资产余额不超过 10 元时，原版不生成该章节。");
    }
    if(!Render(specification,body,result.reportHtml,error)) return Error(result,error);
    QString context=QStringLiteral("<section class='smart-tax-context' id='smart-tax-context'><h2>本次分析参数与口径</h2><p>%1</p>").arg(result.basis.toHtmlEscaped());
    for(const QString& note:result.notes) context+=QStringLiteral("<p>%1</p>").arg(note.toHtmlEscaped());
    context+=QStringLiteral("<table>");
    for(const SmartTaxScenario& scenario:SmartTaxEngine::Scenarios()) if(scenario.id==request.scenarioId)
        for(const SmartTaxField& f:scenario.fields) {
            QString value=f.kind==SmartTaxField::Choice ? f.options.value(f.optionValues.indexOf(v[f.id])) :
                QString::number(v[f.id],'f',2)+QStringLiteral(" 元");
            context+=QStringLiteral("<tr><td>%1</td><td>%2</td></tr>").arg(f.label.toHtmlEscaped(),value.toHtmlEscaped());
        }
    const QStringList types={QStringLiteral("自然人"),QStringLiteral("有限公司"),QStringLiteral("个人独资企业"),QStringLiteral("合伙企业")};
    for(int i=0;i<request.shareholders.size();++i) {
        const auto& owner=request.shareholders[i];
        context+=QStringLiteral("<tr><td>第 %1 号股东</td><td>%2，%3%%4</td></tr>").arg(reportSlots[i]+1)
            .arg(types.value(owner.type),QString::number(owner.share,'f',2),v["targetType"]==1 ? (owner.generalPartner?QStringLiteral("，GP 普通合伙人"):QStringLiteral("，LP 有限合伙人")):QString());
    }
    context+=QStringLiteral("</table><p>来源：%1。保留原版报告逻辑和措辞；未据此核准现行政策或个案适用性。</p></section>").arg(result.source.toHtmlEscaped());
    result.reportHtml.insert(result.reportHtml.lastIndexOf(QStringLiteral("</body>")),context);
    result.ok=true;
    return result;
}
