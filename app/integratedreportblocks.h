#ifndef INTEGRATEDREPORTBLOCKS_H
#define INTEGRATEDREPORTBLOCKS_H
#include <QString>
#include <QRegularExpression>

// Consume explicit renderer boundaries, never business prose. The caller keeps
// the once-generated source for content-conservation checks.
class IntegratedReportBlocks {
    static QString Marker(const QString& key, bool end) {
        return "<!--report-block:" + key + (end ? ":end-->" : ":begin-->");
    }
    static bool Take(QString& source, const QString& key, QString& block) {
        const QString begin=Marker(key,false), end=Marker(key,true);
        const int start=source.indexOf(begin), finish=source.indexOf(end);
        if(start<0 || finish<start || source.indexOf(begin,start+1)>=0)return false;
        block=source.mid(start+begin.size(),finish-start-begin.size());
        source.remove(start,finish+end.size()-start);return true;
    }
    static QString ChartScript(const QString& source, const QString& body) {
        QString scripts="<script>window.historicalReportCharts=[];\n";
        const QRegularExpression chart("/\\*report-chart:([A-Za-z0-9_]+):begin\\*/([\\s\\S]*?)/\\*report-chart:\\1:end\\*/");
        auto matches=chart.globalMatch(source);
        while(matches.hasNext()) {const auto match=matches.next();
            if(body.contains("id=\""+match.captured(1)+"\"") || body.contains("id='"+match.captured(1)+"'"))scripts+=match.captured(2);
        }
        return scripts+"document.documentElement.dataset.reportChartsReady='true';</script>";
    }
public:
    static bool Split(const QString& source,const QString& key,QString& remainder,QString& moved,QString& error) {
        remainder=source;QString body,script;
        if(!Take(remainder,key,body)) {error=QStringLiteral("报告内容分块标记缺失，请检查配套版本。");return false;}
        if(key=="tax-score" && !Take(remainder,key+"-script",script)) {error=QStringLiteral("评分图表分块标记缺失。");return false;}
        const QRegularExpression initializer("<script>\\s*window\\.historicalReportCharts=\\[\\];[\\s\\S]*?</script>");
        remainder.remove(initializer);
        remainder.replace("</body>",ChartScript(source,remainder)+"</body>");
        const int headEnd=source.indexOf("</head>");
        const auto bodyTag=QRegularExpression("<body\\b[^>]*>",QRegularExpression::CaseInsensitiveOption).match(source);
        if(headEnd<0 || !bodyTag.hasMatch()){error=QStringLiteral("报告文档结构无效。");return false;}
        moved=source.left(headEnd+7)+bodyTag.captured(0)+"<div class='container mx-auto px-4 py-8'>"+body+"</div>"+script+ChartScript(source,body)+"</body></html>";
        if(key=="financial-summary")moved.replace(QStringLiteral("4、总结"),QStringLiteral("经营优势与亮点"));
        return true;
    }
};
#endif
