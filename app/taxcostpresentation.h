#pragma once
#include "contentcatalog.h"
#include "smarttaxengine.h"

// Issue84: wording transcribed from hash-pinned qsfldsdlg.cpp calc1/calc2.
// Values always come from the current engine, never from the presentation formulas.
namespace TaxCost {
inline bool Owns(const QString& id) { return id=="vat-cost" || id=="income-cost"; }
inline double Value(const SmartTaxResult& result,const QString& id) {
    for(const auto& row:result.rows)if(row.id==id)return row.value;
    return 0;
}
inline QString Money(double value) {return QString::number(value,'f',2);}
inline QStringList Lines(const QString& id,const SmartTaxResult& r) {
    if(!r.ok || !Owns(id))return {};
    const auto v=r.inputsInYuan;
    const QString gross=Money(v.value("gross")),out=QString::number(v.value("outputRate")),
        in=QString::number(v.value("inputRate")),burden=Money(v.value("burden")),
        cost=Money(Value(r,"cost"));
    auto line=[](const QString& title,const QString& amount,const QString& formula) {
        return QStringLiteral("%1：<strong>%2</strong> 元 <span style='color:#526D88'>(“%3”)</span>").arg(title,amount,formula);
    };
    QStringList lines;
    if(id=="vat-cost") {
        const QString output=Money(Value(r,"outputVat")),credit=Money(Value(r,"credit"));
        lines<<line(QStringLiteral("销项税额"),output,QStringLiteral("=%1÷(1+%2%)×%2%").arg(gross,out));
        lines<<line(QStringLiteral("进项税额"),credit,QStringLiteral("=(%1-%2)×(%3%-%4%)").arg(gross,output,out,burden));
        lines<<line(QStringLiteral("应缴增值税税额"),Money(Value(r,"vat")),QStringLiteral("=%1-%2").arg(output,credit));
        lines<<line(QStringLiteral("<strong>可抵扣进项成本</strong>含税金额"),cost,QStringLiteral("=%1×(1+%2%)÷%2%").arg(credit,in));
    } else {
        const QString sales=Money(Value(r,"sales")),net=Money(Value(r,"costExcludingVat"));
        lines<<line(QStringLiteral("不含税销售额"),sales,QStringLiteral("=%1÷(1+%2%)").arg(gross,out));
        lines<<line(QStringLiteral("不含税成本费用"),net,QStringLiteral("=%1×(1-%2%÷%3%)").arg(sales,burden,QString::number(v.value("incomeRate"))));
        lines<<line(QStringLiteral("<strong>成本费用</strong>含税金额"),cost,QStringLiteral("=%1×(1+%2%)").arg(net,in));
    }
    if(v.value("gross")==0)lines<<QStringLiteral("成本率：—（含税销售收入为0，无法计算）");
    else lines<<QStringLiteral("成本率：<strong>%1%</strong> <span style='color:#526D88'>(“%2÷%3×100%”)</span>")
        .arg(Money(Value(r,"cost")/v.value("gross")*100),cost,gross);
    return lines;
}
inline QString Html(const QStringList& lines,int visible=-1) {
    QString html=QStringLiteral("<html><head><meta charset='utf-8'></head><body style='font-family:Microsoft YaHei;font-size:14px;color:#163A5F;'>");
    for(int i=0;i<lines.size();++i) {
        // Reserve every line during reveal: animation never changes layout geometry.
        QString line=lines[i];
        if(visible>=0 && i>=visible){line.replace("#526D88","#FFFFFF");line="<span style='color:#FFFFFF'>"+line+"</span>";}
        html+=QStringLiteral("<p style='margin:3px 0;line-height:115%;'>%1</p>").arg(line);
    }
    return html+"</body></html>";
}
struct Industry { QString name;double rate; };
inline QList<Industry> Industries(bool income) {
    const QString key=income?"industry-income":"industry-vat";
    if(ContentCatalog::Current().entries.contains(key)) {
        QList<Industry> rows;
        for(const auto value:ContentCatalog::Document(key).value("entries").toArray()) {
            const auto item=value.toObject();rows.append({item.value("name").toString(),item.value("value").toDouble()});
        }
        return rows;
    }
    // User's original-table screenshots 210914 / 210924; not current official thresholds.
    if(!income)return {{"农副产品加工",3.5},{"食品饮料",4.5},{"纺织品(化纤)",2.25},{"纺织服装/皮革羽毛(绒)及制品",2.91},
        {"造纸及纸制品业",5},{"建材产品",4.98},{"化工产品",3.35},{"医药制造业",8.5},{"卷烟加工",12.5},{"塑料制品业",3.5},
        {"非金属矿物制品",5.5},{"金属制品业",2.2},{"机械交通运输设备",3.7},{"电子通信设备",2.65},{"工艺品及其他制造业",3.5},
        {"电气机械及器材",3.7},{"电力、热力生产和供应业",4.95},{"商业批发",0.9},{"商业零售",2.5},{"其他",3.5}};
    return {{"租赁行业",1.5},{"设备制造业",2},{"技术服务业",2.5},{"机械制造业",2},{"造纸业",1},
        {"零售业",1.5},{"纺织业",1},{"房地产业",4},{"建筑安装业",1.5},{"家具制造业",1.5},
        {"金属制造",2},{"道路运输业",2},{"居民服务业",1.29},{"网络服务业",2},{"建材制造业",3},
        {"轴瓦制造",6},{"弹簧制造",3},{"非金属矿制造业",1},{"工业品制造",1.5},{"机械器材业",2},
        {"化工制造",2},{"电热供应业",1.5},{"珍珠制造业",1},{"服装鞋帽业",1},{"水泥制造业",2},
        {"废旧回收",1.5},{"木制品加工",1},{"饮料制造业",2},{"医药制造业",2.5},{"畜牧业",1.2},
        {"塑料制品",3},{"普通设备制造",2},{"食品制造业",1},{"商务服务业",2.5},{"管业制造",3},
        {"批发业",1},{"其他采矿业",1},{"其他服务业",4},{"其他建筑业",1.5},{"其他制造业",1.5},
        {"农副加工",1},{"农林牧渔业",1.1},{"印刷复制业",1},{"毛皮制品业",1},{"通讯电子业",2}};
}
}
