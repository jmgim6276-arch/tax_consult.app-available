#include "smarttaxrestoration.h"
#include "historicalsmarttaxdialogs.h"
#include "historicalsmarttaxflows.h"
#include "historicalsmarttaxworkers.h"
#include "intermediaryrenderer.h"
#include "historicalsmarttaxpayroll.h"
#include "historicaltaxcalculations.h"
#include <QLocale>
#include <cmath>
#include <QDate>
#include <QFile>

namespace {
SmartTaxField Money(const char* id,const char* label,double value=0)
{
    SmartTaxField f; f.id=id; f.label=QString::fromUtf8(label); f.kind=SmartTaxField::Money;
    f.minimum=0; f.maximum=1000000000; f.defaultValue=value; f.hasDefault=true; return f;
}
SmartTaxField Number(const char* id,const char* label,double value=0)
{
    SmartTaxField f=Money(id,label,value); f.kind=SmartTaxField::Number; f.maximum=100; return f;
}
SmartTaxField Choice(const char* id,const char* label,const char* options,QList<double> values,double selected=0)
{
    SmartTaxField f=Number(id,label,selected); f.kind=SmartTaxField::Choice;
    f.options=QString::fromUtf8(options).split('|'); f.optionValues=values; return f;
}
SmartTaxField Region() { return Choice("region","所在地区","市区|县城、镇|其他地区",{0,1,2}); }
SmartTaxField Integer(const char* id,const char* label,int value,int minimum,int maximum)
{
    SmartTaxField f=Number(id,label,value); f.minimum=minimum; f.maximum=maximum; f.integer=true; return f;
}
SmartTaxField Date(const char* id,const char* label,int value=0)
{
    // Dates are numeric request values, never a round-trip through localized digits.
    const QDate today=QDate::currentDate();
    SmartTaxField f=Number(id,label,value?value:today.year()*10000+today.month()*100+today.day());
    f.kind=SmartTaxField::Date; f.minimum=19000101; f.maximum=21001231; f.integer=true; return f;
}
SmartTaxField Enterprise() { return Choice("incomeRate","企业所得税口径","一般企业 25%|高新企业 15%|小型微利企业 5%",{25,15,5},25); }
SmartTaxScenario Scenario(const char* id,const char* category,const char* title,const char* source,QList<SmartTaxField> fields)
{
    SmartTaxScenario s; s.id=id; s.category=QString::fromUtf8(category); s.title=QString::fromUtf8(title);
    s.source=QString::fromUtf8(source); s.fields=fields;
    s.description=QStringLiteral("选择实际业务条件，查看原版完整计算过程和说明。");
    s.basis=QStringLiteral("按提供的原版源码恢复各分支；报告内原版表述和适用条件需结合本次业务复核。");
    return s;
}
void Row(SmartTaxResult& r,const QString& id,const QString& label,double value,bool percent=false)
{
    SmartTaxRow row; row.id=id; row.label=label; row.value=value; row.percent=percent; r.rows<<row;
}
QString MoneyText(double value) { return QLocale(QLocale::English).toString(value,'f',2); }
QString TableHtml(const QStringList& headers,const QList<QStringList>& rows)
{
    QString html="<table width='1000' border='1' cellspacing='0' cellpadding='6'><tr>";
    for(const QString& h:headers)html+="<th>"+h.toHtmlEscaped()+"</th>";html+="</tr>";
    for(const auto& row:rows){html+="<tr>";for(const QString& cell:row)html+="<td>"+cell.toHtmlEscaped().replace("\n","<br>")+"</td>";html+="</tr>";}
    return html+"</table>";
}
void Details(SmartTaxResult& r,const QStringList& text,const QString& error)
{
    if(!error.isEmpty()) { r.ok=false; r.error=error; r.rows.clear(); r.detailHtml.clear(); return; }
    r.detailHtml=QStringLiteral("<h3>原版计算过程与说明</h3><div style='background-color:#050f28;color:#F0F0F0;padding:18px;line-height:1.8'>")+text.join("\n")+"</div>";
    r.ok=true;
}
QString EntityHtml(const QStringList& parts)
{
    QString html=QStringLiteral("<div style='background-color:white;color:#17212B;line-height:1.8'><p>");
    for(const QString& part:parts) {
        if(part.startsWith("<pbegin>")) html+="</p><p>"+part.mid(8).toHtmlEscaped();
        else if(part.startsWith("<p>")) html+=part.mid(3).toHtmlEscaped();
        else if(part.startsWith("<strong#")) {
            const int end=part.indexOf('>');
            html+="<strong style='color:"+part.mid(7,end-7).toHtmlEscaped()+"'>"+part.mid(end+1).toHtmlEscaped()+"</strong>";
        } else if(part.startsWith("<img>")) {
            QFile image(":/smart-tax/"+part.mid(5));
            if(image.open(QIODevice::ReadOnly)) html+="</p><p><img width='600' src='data:image/png;base64,"+QString::fromLatin1(image.readAll().toBase64())+"'></p><p>";
        } else html+=part.toHtmlEscaped();
    }
    return html+"</p></div>";
}
void Internet(const QMap<QString,double>& v,SmartTaxResult& r)
{
    using namespace HistoricalTaxCalculations;
    double total=0,vatTotal=0,cityTotal=0,educationTotal=0,localTotal=0,prepaid=0,netTotal=0,incomeTotal=0;
    double lastGross=0,lastTax=0; int consecutive=0;
    QString html=QStringLiteral("<h3>互联网劳务逐月明细</h3><table width='1000' border='1' cellspacing='0' cellpadding='6'><tr><th>月份</th><th>税前收入</th><th>增值税</th><th>城建税</th><th>教育附加</th><th>地方教育附加</th><th>预扣个税</th><th>到手</th></tr>");
    for(int month=1;month<=12;++month) {
        const double gross=v.value("month"+QString::number(month));
        if(gross==0) { lastGross=0; lastTax=0; consecutive=0; continue; }
        double excluding=gross/1.01,vat=0,city=0,education=0,local=0;
        if(excluding<=100000) excluding=gross;
        else {
            vat=gross/1.01*0.01;
            const double rates[]={0.07,0.05,0.01}; city=vat*rates[int(v["region"])]*0.5;
            education=vat*0.03*0.5; local=vat*0.02*0.5;
        }
        ++consecutive;
        const double taxable=(excluding+lastGross)*0.8-consecutive*5000;
        lastGross+=excluding;
        const double tax=qMax(0.0,GetGZGS(taxable)-lastTax); lastTax+=tax;
        const double net=gross-vat-city-education-local-tax;
        total+=gross; vatTotal+=vat; cityTotal+=city; educationTotal+=education; localTotal+=local;
        prepaid+=tax; netTotal+=net; incomeTotal+=excluding*0.8;
        html+="<tr><td>"+QString::number(month)+QStringLiteral(" 月</td>");
        for(double amount : {gross,vat,city,education,local,tax,net}) html+="<td align='right'>"+MoneyText(amount)+"</td>";
        html+="</tr>";
    }
    if(total==0) { r.error=QStringLiteral("请至少输入一个月的互联网劳务收入。"); return; }
    html+=QStringLiteral("<tr><th>合计</th>");
    for(double amount : {total,vatTotal,cityTotal,educationTotal,localTotal,prepaid,netTotal}) html+="<td align='right'>"+MoneyText(amount)+"</td>";
    html+="</tr></table>";
    const double paid=(v["social"]+v["fund"])*12,deduction=60000+paid+v["special"]*12;
    const double salary=v["employed"]==1?v["salaryAnnual"]:0;
    const double salaryTax=v["employed"]==1?GetGZGS(salary-deduction):0;
    const double annualTax=GetGZGS(incomeTotal+salary-deduction);
    Row(r,"gross",QStringLiteral("全年互联网劳务收入"),total);
    Row(r,"vat",QStringLiteral("全年劳务增值税"),vatTotal);
    Row(r,"surcharge",QStringLiteral("全年三项附加税"),cityTotal+educationTotal+localTotal);
    Row(r,"laborPrepaid",QStringLiteral("全年劳务预扣个税"),prepaid);
    Row(r,"salaryPrepaid",QStringLiteral("工资预缴个税测算"),salaryTax);
    Row(r,"taxable",QStringLiteral("汇算应纳税所得额（原版）"),incomeTotal+salary-deduction);
    Row(r,"incomeTax",QStringLiteral("年度汇算个税（原版）"),annualTax);
    Row(r,"difference",QStringLiteral("补退个税（正补负退）"),annualTax-prepaid-salaryTax);
    const double totalTax=vatTotal+cityTotal+educationTotal+localTotal+annualTax;
    Row(r,"tax",QStringLiteral("年度最终税费合计（原版）"),totalTax);
    Row(r,"net",QStringLiteral("年度工资劳务到手合计（原版）"),total+salary-totalTax-paid);
    Row(r,"burden",QStringLiteral("综合税负率（原版）"),totalTax/(total+salary)*100,true);
    QMap<QString,double> settlement=v;settlement["gross"]=total;
    QStringList explanation;QString error;HistoricalSmartTaxDialogs::InternetSettlement(settlement,explanation,error);
    Details(r,explanation,error);if(r.ok)r.detailHtml=html+r.detailHtml;
}
}

QList<SmartTaxScenario> SmartTaxRestoration::Scenarios()
{
    QList<SmartTaxScenario> s;
    s<<Scenario("equity-income","股权分红转让算税","股权分红与转让","qgqdlg.cpp::on_pushButton_calc_clicked",
        {Choice("mode","所得类型","股权分红|股权转让溢价所得",{0,1}),
         Choice("investor","投资者身份","自然人|有限公司|个人独资企业|合伙企业",{0,1,2,3}),
         Choice("target","被投资主体","有限公司|合伙企业|个人独资企业（仅自然人）",{0,1,2}), Enterprise(),Money("gross","分红收入或转让溢价所得",100000)});
    s<<Scenario("capital-assessment","出资方式评估","个人股东出资方式评估","qczdlg.cpp::on_pushButton_calc_clicked / HBCZ / ZQCZ / FZ / CF / CZ / SBCZ / WXZCCZ",
        {Choice("capitalKind","出资方式","货币|债权|房屋|车辆|厂房|生产设备|原材料|产成品|商标|专利|软件著作权|特许经营权|非专利技术|集成电路布图设计权|植物新品种权|生物医药新品种",{0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15}),Money("capitalValue","出资价值",100000)});
    s<<Scenario("invoice-uplift","开票加点测算","开票加点与报价","qkpjddlg.cpp::Calc",
        {Money("gross","未加点前的原销售价格",100000),Choice("general","销售方纳税人类型","小规模纳税人|一般纳税人",{0,1},1),Enterprise(),Region(),
         Choice("invoiceType","销项发票选项","一般：13% / 小规模：普票未超限|一般：9% / 小规模：普票已超限|一般：6% / 小规模：3%专票|小规模：1%专票|小规模：免税发票",{0,1,2,3,4}),
         Number("burden","一般纳税人税负率 / 小规模毛利率（%）",3),Number("supplierUplift","采购供应商加点（%）",0)});
    s<<Scenario("labor-net","个人代开发票算税","劳务到手金额倒算税前","qlwbcdlg.cpp::on_pushButton_dcsqje_clicked",{Money("net","单次要求到手金额",10000),Region()});
    s<<Scenario("personal-business","个人代开发票算税","个人经营所得代开测算","qlwbcdlg.cpp::JYSDSS",
        {Money("gross","本期经营所得含税收入",100000),Region(),Choice("assessed","成本确定方式","实际成本|核定利润率",{0,1},0),
         Money("costOrProfitRate","实际成本（元）",0),Number("profitRate","核定利润率（%）",10),Money("prepaid","本年前期已缴经营所得税",0)});
    QList<SmartTaxField> internet={Region(),Choice("employed","是否同时在其他单位领工资","只有互联网劳务|同时领取工资",{0,1}),Money("salaryAnnual","全年工资收入"),Money("social","每月个人社保"),Money("fund","每月个人公积金"),Money("special","每月专项附加扣除")};
    for(int month=1;month<=12;++month) {
        SmartTaxField f=Money("", "", month==1?10000:0); f.id="month"+QString::number(month); f.label=QStringLiteral("%1 月平台含税收入").arg(month); internet<<f;
    }
    s<<Scenario("internet-labor","劳务报酬算税（互联网）","互联网劳务逐月与汇算","qlwbchlwdlg.cpp::CalcYJ / on_pushButton_yj_clicked / on_pushButton_hsqj_clicked",internet);
    QList<SmartTaxField> retirement={Choice("retirementType","原法定退休类别","男性（原 60 岁）|女干部（原 55 岁）|女工人（原 50 岁）",{0,1,2}),Integer("birthYear","出生年份",1970,1900,2100),Integer("birthMonth","出生月份",1,1,12),Date("asOfDate","测算日期")};
    s<<Scenario("retirement-age","退休年龄/养老金","延迟退休年龄与年月","qyljdlg.cpp::on_pushButton_calc_txnl_clicked",retirement);
    SmartTaxField base=Money("localBase","所选地区上年平均养老金计发基数"); base.hasDefault=false; base.hint=QStringLiteral("请填写实际地区和对应年度的计发基数；此处不预设地区数据。");
    retirement<<Integer("insuredYears","已经参保年限",20,0,80)<<Money("contributionBase","个人当前缴费基数",6000)<<base;
    SmartTaxScenario pension=Scenario("pension","退休年龄/养老金","退休养老金预测","qyljdlg.cpp::on_pushButton_calc_ylj_clicked / InitJFYS",retirement);
    pension.description=QStringLiteral("填入地区上年计发基数，按原版推算退休年月、基础养老金和个人账户养老金。");
    pension.basis=QStringLiteral("原版预测模型：计发基数每年增长 3%，个人账户估算乘 0.87；地区上年计发基数由本次输入确定。输出为预测值。"); s<<pension;
    s<<Scenario("property-sale","个人卖房算税","个人卖房给公司","qmfdlg.cpp::on_pushButton_calc_clicked",
        {Choice("propertyType","房产类型","住宅|非住宅",{0,1}),Date("purchaseDate","个人购房日期",20200101),Date("asOfDate","卖房测算日期"),Choice("onlyHome","个人名下唯一住房","否|是",{0,1}),Region(),
         Choice("priceProof","房屋原价证明","能提供购房发票|经主管税务机关确认的评估价|没有购房发票且未评估",{0,1,2}),Money("salePrice","卖给公司的价格",2000000),Money("originalPrice","购房发票原价或确认的评估价",1200000),Money("deedTax","购房时已缴契税",36000),Number("assessedRate","核定土地增值税税率（%）",5)});
    s<<Scenario("salary-raise","工资个税规划","年中涨薪与年终奖规划","qzxchdlg.cpp::on_pushButton_calc_clicked",
        {Integer("raiseMonth","开始涨薪月份",7,2,12),Money("salary","涨薪前月工资",10000),Money("raise","计划每月涨薪额度",2000),Money("bonus","原计划年终奖",36000),Money("social","每月个人社保",1000),Money("fund","每月个人公积金",500),Money("special","每月专项附加扣除",2000)});
    SmartTaxField localAverage=Money("localAverage","所在地区上年度职工年平均工资"); localAverage.hasDefault=false;
    localAverage.hint=QStringLiteral("原方法输入为年值；补偿金页面的地区月平均工资只转换一次为年值。");
    s<<Scenario("severance","工资个税规划","离职补偿金与个税","qlzbcjdlg.cpp::on_pushButton_calc_clicked",
        {Choice("departure","离职情形","主动辞职|被动辞职|单位提出协商解除|员工提出协商解除|过错性辞退|非过错性辞退|经济性裁员",{0,1,2,3,4,5,6},1),Date("employmentDate","入职日期",20200101),Date("asOfDate","离职日期"),Money("averageSalary","员工过去 12 个月平均月工资",10000),Money("lastSalary","员工上月工资（N+1 使用）",10000),localAverage});
    s<<Scenario("personal-business-net","个人代开发票算税","经营所得到手倒算税前","qlwbcdlg.cpp::JYSDJSDS / JYSDHDDS",
        {Money("net","本期要求到手金额",100000),Region(),Choice("assessed","成本确定方式","实际成本|核定利润率",{0,1}),Money("costOrProfitRate","实际成本",0),Number("profitRate","核定利润率（%）",10),Money("prepaid","本年前期已缴经营所得税",0)});
    SmartTaxField industry=Choice("industry","从事行业","",{}); industry.options=HistoricalSmartTaxFlows::Industries();
    for(int i=0;i<industry.options.size();++i) industry.optionValues<<i;
    s<<Scenario("business-entity","开公司类型选择","创业经营主体类型选择","qkgsdlg.cpp::on_pushButton_calc_clicked / CalcXGMZZS / CalcYBRZZS",
        {industry,Choice("founders","创业人数","1 个人|多个人",{1,2},1),Choice("futureChange","未来股东人数是否可能变化","预计不变|可能变化",{0,1}),Money("gross","预计全年销售额",500000),Money("cost","全年有票成本费用及人员工资",200000)});
    QList<SmartTaxField> quotes={Choice("withSale","比较方式","无销售价：比较实际采购支出|有销售价：比较利润与老板到手",{0,1}),Choice("general","购买方纳税人类型","小规模纳税人|一般纳税人",{0,1},1),Enterprise(),Region(),Money("salePrice","对外含税销售价格",150000),Choice("invoiceType","对外销售发票","13% / 小规模普票未超限|9% / 小规模普票已超限|6% / 小规模3%专票|免税 / 小规模1%专票|小规模免税",{0,1,2,3,4})};
    const QStringList quoteLabels=QStringLiteral("13%专票|9%专票|6%专票|3%专票|1%专票|普通发票|无发票").split('|');
    for(int i=0;i<7;++i) { SmartTaxField f=Money("","",100000); f.id="quote"+QString::number(i+2); f.label=quoteLabels[i]+QStringLiteral("供应商报价（0 表示无此报价）"); quotes<<f; }
    s<<Scenario("procurement","采购比价","不同发票与采购报价比较","qcgbjdlg.cpp::UpdateNoPrice / UpdateNoPriceItem / UpdatePrice / UpdatePriceItem",quotes);
    const QList<SmartTaxField> payroll={Money("salary","每月工资（当前公司固定工资或其他单位工资）",10000),Money("bonus","年终奖",36000),Money("social","每月个人社保",1000),Money("fund","每月个人公积金",500),Money("special","每月专项附加扣除",2000)};
    QList<SmartTaxField> comparison={Money("gross","本年含税收入",300000),Money("cost","本年成本费用",100000),Region(),Choice("payment","收入支付方式","一次取得|分季度取得",{0,1}),Choice("individualSocial","个体户社保方式","本单位交社保公积金|未在其他单位任职且不缴社保|在其他单位任职并缴社保",{0,1,2}),Choice("companySalary","公司老板领取方式","本公司固定工资奖金|本公司优化工资奖金并缴社保|其他单位领工资缴社保",{0,1,2},1)};
    comparison.append(payroll);
    s<<Scenario("individual-company","个体/公司缴税对比","个体户与有限公司全年缴税对比","qgthvsgsdlg.cpp::on_pushButton_calc_clicked / qgthvsgsthread.cpp",comparison);
    SmartTaxField intermediaryGross=Money("gross","居间费含税收入");
    intermediaryGross.hasDefault=false;
    QList<SmartTaxField> intermediary={intermediaryGross,Region(),Choice("payment","支付方式","一次支付|按季度分次支付",{0,1}),Integer("months","领取月份数",12,1,12),Choice("socialMode","社保公积金承担方式","在其他单位领工资并交社保|由灵活就业转至本公司缴纳|无其他单位工资社保",{0,1,2},0),Choice("extraSocial","单位社保公积金是否在居间费外承担","包含在居间费中|在居间费以外额外承担",{0,1}),Money("bossSalary","公司方案全年工资及年终奖（0 自动优化）",0),Number("assessedRate","核定个体户征收率（%）",1.5),Money("exemptAmount","核定个体户月个税免税额度",20000),Money("cost","查账个体户全年成本费用",0),Money("partnershipCost","个独及合伙企业全年成本费用",0),Money("companyCost","有限公司全年成本费用",0)};
    for(SmartTaxField& field:intermediary) if(field.id=="bossSalary")
        field.hint=QStringLiteral("给老板一整年发放的工资和年终奖总金额；填 0 时自动测算最优发放方案。");
    intermediary.append(payroll);
    s<<Scenario("intermediary","居间费算税","居间费六种领取方式比较","qjjfdlg.cpp::CalcGZ / CalcLWBC / CalcHDGTH / CalcCZGTH / CalcGDHH / qjjfthread.cpp",intermediary);
    s<<Scenario("boss-income","工资个税规划","老板领取企业利润规划","qlblgzdlg.cpp::on_pushButton_calc_clicked / qlblgzthread.cpp",
        {Money("profit","公司预计全年利润",300000),Enterprise(),Integer("people","领取人数",1,1,20),Money("social","每人每月个人社保",1000),Money("fund","每人每月个人公积金",500),Money("special","每人每月专项附加扣除",2000)});
    SmartTaxScenario reduction=Scenario("capital-reduction","企业减资算税","企业减资逐股东测算","qjzdlg.cpp::CalcTZBL / CalcJZJE / on_pushButton_calc_clicked",
        {Choice("reductionMode","减资方式","等比例减资|不等比例减资",{0,1}),Number("reductionRate","统一减资比例（%）",20),Money("retainedProfit","账面未分配利润",100000)});
    SmartTaxField investment=Money("investment","投资额",500000);investment.minimum=0.01;
    reduction.recordColumns={Choice("ownerType","股东身份","个人|公司",{0,1}),investment,Money("paid","实缴额",500000),Money("reduction","减资额（不等比例）",100000),Money("received","实际到手",100000)};
    reduction.description=QStringLiteral("逐行填写股东投资、实缴及到手金额。等比例模式按统一比例生成减资额；不等比例模式使用每行减资额。");s<<reduction;
    const QList<SmartTaxField> floor={Choice("salaryFloor","优化后的月工资下限","个人社保公积金合计|所在地区最低工资|自定义下限",{0,1,2}),Money("minimumSalary","地区最低工资或自定义月工资下限",2500)};
    QList<SmartTaxField> bonus=payroll;bonus<<Integer("months","本年工资发放月数",12,1,12);bonus.append(floor);
    s<<Scenario("bonus-planning","工资个税规划","年终奖与工资重新分配","qnzjchdlg.cpp::on_pushButton_calc_clicked",bonus);
    QList<SmartTaxField> multi={Money("gross","全年工资、奖金及劳务总收入",300000),Region(),Choice("laborPayment","劳务发放方式","一次性发放|按月分批发放",{0,1}),Money("social","每月个人社保",1000),Money("fund","每月个人公积金",500),Money("special","每月专项附加扣除",2000)};multi.append(floor);
    s<<Scenario("multi-source-income","工资个税规划","工资、奖金与劳务多来源规划","qgzchmultidlg.cpp::on_pushButton_calc_clicked",multi);
    QList<SmartTaxField> annual={Money("gross","全年税前总收入",300000),Integer("months","工资发放月数",12,1,12),Money("social","每月个人社保",1000),Money("fund","每月个人公积金",500),Money("special","每月专项附加扣除",2000)};
    QList<SmartTaxField> linked=annual;linked<<Choice("linked","社保公积金是否随工资变化","固定金额|仅社保随工资变化|社保和公积金都随工资变化",{0,1,2})
        <<Money("socialMin","社保缴费基数下限")<<Money("socialMax","社保缴费基数上限")<<Number("pensionRate","养老保险个人比例（%）")<<Number("medicalRate","医疗保险个人比例（%）")<<Number("unemploymentRate","失业保险个人比例（%）")<<Money("fundMin","公积金缴费基数下限")<<Money("fundMax","公积金缴费基数上限")<<Number("fundRate","公积金个人比例（%）")<<Number("extraFundRate","补充公积金个人比例（%）");
    s<<Scenario("annual-planning","工资个税规划","年薪规划与社保联动","qgzchdlg.cpp::on_pushButton_calc_clicked",linked);
    SmartTaxScenario people=Scenario("people-planning","工资个税规划","多人领取收入规划","qgzchdrdlg.cpp::on_pushButton_calc_clicked / CalcDR",annual);
    people.recordColumns={Money("social","每月个人社保",1000),Money("fund","每月个人公积金",500),Money("special","每月专项附加扣除",2000)};
    people.description=QStringLiteral("填写同一笔年收入和 2—5 位领取人的扣除信息。上方社保、公积金及专项扣除用于单人领取的对比方案。");s<<people;
    SmartTaxScenario batch=Scenario("batch-planning","工资个税规划","批量年薪规划","qgzplchdlg.cpp::CalcGZGS",{Integer("months","全年工资发放月数（原版固定 12）",12,12,12)});
    batch.recordColumns={Money("gross","个人年收入",300000),Money("social","每月个人社保",1000),Money("fund","每月个人公积金",500),Money("special","每月专项附加扣除",2000)};
    batch.description=QStringLiteral("导入员工收入与扣除项，批量测算工资和年终奖方案；最多 200 人。");s<<batch;
    s<<Scenario("income-forms","工资个税规划","工资、劳务与两类个体户对比","qgsdbcsdlg.cpp::CalcGZ / CalcLWBC / CalcHDGTH / CalcCZGTH",
        {Money("gross","全年税前总收入",300000),Region(),Money("social","每月职工个人社保",1000),Money("fund","每月职工个人公积金",500),Money("special","每月专项附加扣除",2000),Choice("socialMode","劳务及个体户的社保公积金方式","不缴纳|个人承担全部（社保 3.5 倍、公积金 2 倍）|只承担个人部分",{0,1,2}),Choice("extraSocial","工资方案单位社保公积金","包含在收入预算内|在收入预算外额外承担",{0,1},0),Choice("laborPayment","劳务发放方式","一次性发放|按月分批发放",{0,1}),Number("assessedRate","核定个体户征收率（%）",1.5),Money("exemptAmount","核定个体户月个税免税额度",20000),Money("cost","查账个体户全年成本费用",0)});
    return s;
}

bool SmartTaxRestoration::Calculate(const QString& id,const QMap<QString,double>& input,const QList<QMap<QString,double>>& records,SmartTaxResult& r,const SocialContributionRules* socialRules,const DeductionResult* deductions)
{
    using namespace HistoricalSmartTaxDialogs;
    QMap<QString,double> v=input;
    QStringList paragraphs; QString error;
    if(id=="equity-income") {
        if(v["target"]==2 && v["investor"]!=0) { r.error=QStringLiteral("原版只允许自然人投资个人独资企业，请修改主体组合。"); return true; }
        Equity(v,paragraphs,error);
    } else if(id=="capital-assessment") Capital(v,paragraphs,error);
    else if(id=="invoice-uplift") {
        if(v["general"]==1 && v["invoiceType"]>2) { r.error=QStringLiteral("一般纳税人请选择前三项 13%、9% 或 6% 发票。"); return true; }
        if(v["burden"]>=100 || v["supplierUplift"]>=100) { r.error=QStringLiteral("本模型的税负率、毛利率及采购加点须低于 100%。"); return true; }
        InvoiceUplift(v,paragraphs,error,&r.invoiceUpliftPercent);
    } else if(id=="labor-net") LaborNet(v,paragraphs,error);
    else if(id=="personal-business") {
        if(v["assessed"]==1) v["costOrProfitRate"]=v["profitRate"];
        PersonalBusinessGross(v,paragraphs,error);
    } else if(id=="internet-labor") { Internet(v,r); return true; }
    else if(id=="retirement-age") Retirement(v,paragraphs,error);
    else if(id=="pension") Pension(v,paragraphs,error);
    else if(id=="property-sale") PropertySale(v,paragraphs,error);
    else if(id=="salary-raise") {
        if(v["bonus"]+v["raise"]*(13-v["raiseMonth"])>10000000) { r.error=QStringLiteral("原版逐档搜索的新增薪酬预算须不超过 1,000 万元。"); return true; }
        SalaryRaise(v,paragraphs,error);
    }
    else if(id=="bonus-planning" || id=="multi-source-income" || id=="income-forms") {
        const double total=id=="bonus-planning"?v["salary"]*v["months"]+v["bonus"]:v["gross"];
        if(total>5000000){r.error=QStringLiteral("原版逐档方案搜索当前支持 500 万元以内的收入。");return true;}
        if(id=="bonus-planning") BonusPlanning(v,paragraphs,error);
        else if(id=="multi-source-income") MultiSourceIncome(v,paragraphs,error);
        else {
            if(v["gross"]<=0 || v["gross"]<(v["social"]+v["fund"])*12){r.error=QStringLiteral("全年收入须大于 0，且不低于全年个人社保公积金合计。");return true;}
            if(v["assessedRate"]==0)v["assessedRate"]=1.5;
            typedef void (*Form)(const QMap<QString,double>&,QStringList&,QString&);
            const Form forms[]={FormsSalary,FormsLabor,FormsFixed,FormsBooks};
            const QStringList titles=QStringLiteral("工资与年终奖|劳务报酬|核定征收个体户|查账征收个体户").split('|');
            for(int i=0;i<4;++i){QStringList part;forms[i](v,part,error);if(!error.isEmpty())break;paragraphs<<"<h3>"+titles[i]+"</h3>";paragraphs.append(part);}
        }
    }
    else if(id=="annual-planning" || id=="people-planning") {
        if(v["gross"]>5000000){r.error=QStringLiteral("原版逐档方案搜索当前支持 500 万元以内的收入。");return true;}
        if(id=="people-planning" && (records.size()<2 || records.size()>5)){r.error=QStringLiteral("多人规划须填写 2—5 位人员。");return true;}
        if(id=="annual-planning" && v["linked"]>0 && !socialRules && (v["socialMin"]<=0 || v["socialMax"]<v["socialMin"] || v["pensionRate"]+v["medicalRate"]+v["unemploymentRate"]<=0 || (v["linked"]==2 && (v["fundMin"]<=0 || v["fundMax"]<v["fundMin"] || v["fundRate"]+v["extraFundRate"]<=0)))){r.error=QStringLiteral("社保联动请填写实际地区的基数上下限和个人缴费比例。");return true;}
        QList<QStringList> table;QMap<QString,double> adjusted;
        if(id=="annual-planning")HistoricalSmartTaxPayroll::Annual(v,records,table,paragraphs,adjusted,error,socialRules,deductions);
        else HistoricalSmartTaxPayroll::People(v,records,table,paragraphs,adjusted,error);
        Details(r,paragraphs,error);if(!r.ok)return true;
        if(id=="annual-planning" && deductions) {
            const int months=int(v.value("months"));
            Row(r,"deductionMonthlySpecial",QStringLiteral("每月专项附加扣除"),deductions->monthlySpecialCents/100.0);
            Row(r,"deductionMonthlyOther",QStringLiteral("每月其他扣除"),deductions->monthlyOtherCents/100.0);
            Row(r,"deductionAnnualCertificate",QStringLiteral("职业资格年度扣除"),deductions->annualCertificateCents/100.0);
            Row(r,"deductionAnnualMedical",QStringLiteral("大病医疗年度汇算扣除"),deductions->annualMedicalCents/100.0);
            Row(r,"deductionAnnualTotal",QStringLiteral("本方案年度扣除合计"),deductions->AnnualCents(months)/100.0);
            r.notes<<QStringLiteral("逐月项目暂按发薪 %1 个月适用；职业资格和大病医疗只计一次。大病医疗仅用于年度汇算测算，结果不是月度预扣税额。其他扣除须核对资格及工资占比。")
                .arg(months);
            r.detailHtml.prepend(QStringLiteral("<p>扣除项规则：月度专项附加 %1 元、月度其他扣除 %2 元 × %3 月；职业资格 %4 元/年、大病医疗 %5 元/年。大病医疗仅计年度汇算；月度预扣税额未在此结果中单列。</p>")
                .arg(deductions->monthlySpecialCents/100.0,0,'f',2)
                .arg(deductions->monthlyOtherCents/100.0,0,'f',2).arg(months)
                .arg(deductions->annualCertificateCents/100.0,0,'f',2)
                .arg(deductions->annualMedicalCents/100.0,0,'f',2));
        }
        if(adjusted.contains("sb"))Row(r,"adjustedSocial",QStringLiteral("规划后每月个人社保"),adjusted["sb"]);
        if(adjusted.contains("gjj"))Row(r,"adjustedFund",QStringLiteral("规划后每月个人公积金"),adjusted["gjj"]);
        if(id=="people-planning"){for(int row=4;row>=records.size();--row)table.removeAt(row);for(int row=0;row<records.size();++row)if(!r.recordNames.value(row).isEmpty())table[row][0]=r.recordNames[row];table.last()[0]=QStringLiteral("合计");}
        r.detailHtml+=TableHtml((id=="annual-planning"?QStringLiteral("提取的税前利润|企业属性|企业所得税|分红个税|税费合计|税负率"):QStringLiteral("人员|个人社保|个人公积金|专项附加扣除|月工资|年终奖|个税|税负率|税后收入|公司实际支出")).split('|'),table);return true;
    }
    else if(id=="batch-planning") {
        QList<QStringList> table;double totals[5]={};
        for(int i=0;i<records.size();++i){const auto& p=records[i];double salary=0,bonus=0,tax=0,burden=0,net=0;
            if(p["gross"]>5000000 || !HistoricalSmartTaxPayroll::Batch(p["gross"],p["social"],p["fund"],p["special"],salary,bonus,tax,burden,net)){r.error=QStringLiteral("第 %1 行收入须大于 0、不超过 500 万元，且足够支付全年个人社保公积金。").arg(i+1);return true;}
            BatchPlanningRowResult output;
            output.monthlySalary=salary;output.annualBonus=bonus;output.tax=tax;
            output.burdenPercent=burden;output.net=net;r.batchRows<<output;
            QStringList cells={r.recordNames.value(i).isEmpty()?QString::number(i+1):r.recordNames[i],MoneyText(p["gross"]),MoneyText(salary),MoneyText(bonus),MoneyText(tax),MoneyText(burden)+"%",MoneyText(net)};table<<cells;
            totals[0]+=p["gross"];totals[1]+=salary;totals[2]+=bonus;totals[3]+=tax;totals[4]+=net;
        }
        table<<QStringList{QStringLiteral("合计"),MoneyText(totals[0]),MoneyText(totals[1]),MoneyText(totals[2]),MoneyText(totals[3]),MoneyText(totals[3]/totals[0]*100)+"%",MoneyText(totals[4])};
        r.detailHtml=TableHtml(QStringLiteral("人员|年收入|月工资|年终奖|个税|税负率|税后年收入").split('|'),table);r.ok=true;return true;
    }
    else if(id=="severance") Severance(v,paragraphs,error);
    else if(id=="personal-business-net") {
        if(v["net"]<=0) { r.error=QStringLiteral("请填写大于 0 的到手金额。"); return true; }
        v["gross"]=v["net"];
        if(v["assessed"]==1) { v["costOrProfitRate"]=v["profitRate"]; PersonalBusinessAssessedNet(v,paragraphs,error); }
        else PersonalBusinessActualNet(v,paragraphs,error);
    }
    else if(id=="business-entity") {
        HistoricalSmartTaxFlows::BusinessEntity(v,paragraphs,error);
        if(!error.isEmpty()) r.error=error;
        else { r.detailHtml=EntityHtml(paragraphs); r.ok=true; }
        return true;
    }
    else if(id=="procurement") {
        if(v["withSale"]==1 && v["salePrice"]<=0) {r.error=QStringLiteral("有销售价模式请填写大于 0 的销售价格。");return true;}
        if(v["general"]==1 && v["invoiceType"]>3) {r.error=QStringLiteral("一般纳税人请选择 13%、9%、6% 或免税发票。");return true;}
        bool any=false;for(int i=2;i<9;++i)any=any || v.value("quote"+QString::number(i))>0;
        if(!any){r.error=QStringLiteral("请至少填写一种供应商报价。");return true;}
        QList<QStringList> table;int best=0;HistoricalSmartTaxFlows::Procurement(v,table,best);
        const QStringList columns=QStringLiteral("13%专票|9%专票|6%专票|3%专票|1%专票|普通发票|无发票").split('|');
        const QStringList rows=v["withSale"]==1?QStringLiteral("供应商报价|应缴增值税|应缴附加税|税前利润|企业所得税|净利润|分红个税|老板实际到手").split('|'):QStringLiteral("供应商报价|不含税成本|抵扣增值税|减少附加税|减少企业所得税|实际采购支出").split('|');
        QString html=QStringLiteral("<h3>采购方案对照（元）</h3><table width='1000' border='1' cellspacing='0' cellpadding='6'><tr><th>项目</th>");
        for(const QString& column:columns)html+="<th>"+column+"</th>";html+="</tr>";
        for(int row=0;row<rows.size();++row){html+="<tr><th>"+rows[row]+"</th>";for(int col=2;col<9;++col)html+="<td align='right'"+QString(col==best?" style='background-color:#DDF2E6'":"")+">"+table[row][col].toHtmlEscaped()+"</td>";html+="</tr>";}
        r.detailHtml=html+"</table>";r.conclusion=best?QStringLiteral("原版比较结果：%1 对应的%2最优。").arg(columns[best-2],v["withSale"]==1?QStringLiteral("老板到手"):QStringLiteral("实际采购支出")):QString();r.ok=true;return true;
    }
    else if(id=="individual-company" || id=="intermediary" || id=="boss-income") {
        const double budget=id=="boss-income"?v["profit"]:v["gross"];
        if(budget>5000000){r.error=QStringLiteral("原版逐档方案搜索当前支持 500 万元以内的收入或利润。");return true;}
        if(id=="individual-company")HistoricalSmartTaxWorkers::IndividualCompany(v,paragraphs,error);
        else if(id=="intermediary") {
            if(v["assessedRate"]==0)v["assessedRate"]=1.5;
            QStringList reportParts;
            HistoricalSmartTaxWorkers::Intermediary(v,paragraphs,error,&reportParts);
            if(error.isEmpty()) {
                QString reportError;
                r.reportHtml=IntermediaryReport::Render(reportParts,reportError);
                if(!reportError.isEmpty())r.notes<<reportError;
            }
        }
        else HistoricalSmartTaxWorkers::BossIncome(v,paragraphs,error);
    }
    else if(id=="capital-reduction") {
        for(int i=0;i<records.size();++i)if(records[i]["paid"]>records[i]["investment"]){r.error=QStringLiteral("第 %1 位股东的实缴额不能超过投资额。").arg(i+1);return true;}
        QList<QStringList> table;HistoricalSmartTaxFlows::CapitalReduction(v,records,table,error);
        if(!error.isEmpty()){r.error=error;return true;}
        for(int row=0;row<records.size();++row)if(!r.recordNames.value(row).isEmpty())table[row][2]=r.recordNames[row];
        r.capitalReductionTable=table;
        const QStringList headers=QStringLiteral("序号|身份|股东|投资额|投资比例|实缴额|实缴比例|减资额|实际到手|原版税费判断与说明").split('|');
        QString html=QStringLiteral("<h3>逐股东减资结果（元）</h3><table width='1000' border='1' cellspacing='0' cellpadding='6'><tr>");
        for(const QString& header:headers)html+="<th>"+header+"</th>";html+="</tr>";
        for(int i=0;i<table.size();++i){html+="<tr>";for(const QString& cell:table[i])html+="<td>"+cell.toHtmlEscaped().replace("\n","<br>")+"</td>";html+="</tr>";}
        r.detailHtml=html+"</table>";r.ok=true;return true;
    }
    else return false;
    Details(r,paragraphs,error);
    return true;
}

void SmartTaxRestoration::AddDetails(const QString& id,const QMap<QString,double>& input,SmartTaxResult& r)
{
    QStringList paragraphs; QString error; QMap<QString,double> v=input;
    if(id=="vehicle-rental") HistoricalSmartTaxDialogs::VehicleRental(v,paragraphs,error);
    else if(id=="loan-personal") HistoricalSmartTaxDialogs::PersonalLoan(v,paragraphs,error);
    else if(id=="loan-corporate") { v["general"]=v["vatRate"]==6?1:0; HistoricalSmartTaxDialogs::CorporateLoan(v,paragraphs,error); }
    else return;
    Details(r,paragraphs,error);
}
