#include "monthlypayrolladapter.h"
#include "monthlypayroll.h"
#include <QSet>
#include <cmath>
namespace {
SmartTaxField Field(const char* id,const char* label,double value=0,bool money=true,int low=0,int high=1000000000)
{
    SmartTaxField f;f.id=id;f.label=QString::fromUtf8(label);f.kind=money?SmartTaxField::Money:SmartTaxField::Number;
    f.minimum=low;f.maximum=high;f.defaultValue=value;f.hasDefault=true;f.integer=!money;return f;
}
SmartTaxField Choice(const char* id,const char* label,const QStringList& options)
{
    auto f=Field(id,label,0,false,0,options.size()-1);f.kind=SmartTaxField::Choice;f.options=options;
    for(int i=0;i<options.size();++i)f.optionValues<<i;return f;
}
qint64 Fen(double value) { return qint64(std::llround(value*100)); }
QString Money(qint64 value) { return QString::number(double(value)/100,'f',2); }
}
SmartTaxScenario MonthlyPayrollAdapter::Scenario()
{
    SmartTaxScenario s;s.id="monthly-payroll";s.category=QStringLiteral("工资个税规划");s.title=QStringLiteral("逐月工资累计预扣与到手倒算");
    s.description=QStringLiteral("同一居民个人、同一单位、同一年度，按月连续填写；无发放月份明确填零。社保公积金为个人实际扣款。前期累计只填本单位起算月之前的数据，不能跨单位相加。到手倒算逐月回代到分。");
    s.source="STA-2018-61 / STA-2020-13 / STA-2020-19; independent rebuild (QGZMonthDlg source unavailable)";
    s.basis=QStringLiteral("2018年第61号：累计预扣，负余额暂不退税。2020年第13号：当年首次取得工资，是指当年首次任职前没有取得工资薪金，也未按累计预扣法预扣连续性劳务报酬；此前偶然取得的按次劳务报酬不影响资格。2020年第19号：须上年度1月至12月均在同一单位任职且由该单位申报工资薪金个税，上年工资薪金收入（含全年一次性奖金等）不超过6万元，本年1月起仍在该单位任职并取得工资，才可自1月减除全年6万元。选择优惠即确认已核对这些资格。本次为居民个人预扣测算，不含非居民、年终奖单独计税和汇算退税。金额四舍五入到分。规则核查截至2026-09-22。");
    s.fields={Field("year","纳税年度",2026,false,2019,2026),Field("entryMonth","本年度在本单位开始任职月份",1,false,1,12),
        Choice("deductionMode","减除费用口径（选择即确认符合条件）",{QStringLiteral("普通：按本单位任职月份"),QStringLiteral("符合当年首次取得工资条件"),QStringLiteral("符合全年6万元预扣优化条件")}),
        Field("priorGross","前期累计税前收入"),Field("priorExempt","前期累计免税收入"),Field("priorSocial","前期累计社保公积金个人扣除"),Field("priorSpecial","前期累计专项附加扣除"),
        Field("priorOther","前期累计其他依法扣除"),Field("priorRelief","前期累计减免税额"),Field("priorPaid","前期累计已预扣税额")};
    s.recordColumns={Field("month","月份",1,false,1,12),Choice("direction","计算方向",{QStringLiteral("税前正算"),QStringLiteral("到手倒算")}),Field("amount","本月税前或目标到手金额",10000),
        Field("exempt","本月免税收入"),Field("social","本月个人社保公积金扣款"),Field("special","本月专项附加扣除"),Field("other","本月其他依法扣除"),Field("relief","本月新增减免税额")};
    for(auto& field:s.fields)if(field.id=="deductionMode")field.hint=s.basis;
    return s;
}
void MonthlyPayrollAdapter::Calculate(const QMap<QString,double>& v,const QList<QMap<QString,double>>& records,SmartTaxResult& r)
{
    QSet<QString> names;for(const QString& name:r.recordNames)if(!name.trimmed().isEmpty())names.insert(name.trimmed());
    if(names.size()>1){r.error=QStringLiteral("逐月累计只处理同一员工，请将不同人员分开测算。");return;}
    MonthlyPayroll::Request request;request.year=int(v["year"]);request.entryMonth=int(v["entryMonth"]);request.deductionMode=int(v["deductionMode"]);
    request.prior.gross=Fen(v["priorGross"]);request.prior.exempt=Fen(v["priorExempt"]);request.prior.social=Fen(v["priorSocial"]);request.prior.special=Fen(v["priorSpecial"]);
    request.prior.other=Fen(v["priorOther"]);request.prior.relief=Fen(v["priorRelief"]);request.prior.paid=Fen(v["priorPaid"]);
    for(const auto& record:records){MonthlyPayroll::Month m;m.month=int(record["month"]);m.netToGross=record["direction"]==1;m.amount=Fen(record["amount"]);
        m.exempt=Fen(record["exempt"]);m.social=Fen(record["social"]);m.special=Fen(record["special"]);m.other=Fen(record["other"]);m.relief=Fen(record["relief"]);request.months<<m;}
    const auto calculated=MonthlyPayroll::Calculate(request);if(!calculated.ok){r.error=calculated.error;return;}
    r.detailHtml=QStringLiteral("<h3>逐月预扣结果（元）</h3><table border='1' cellpadding='6'><tr><th>月份</th><th>税前收入</th><th>到手收入</th><th>本月预扣</th><th>累计应纳税所得额</th><th>累计减除费用</th><th>累计已扣税</th></tr>");
    for(const auto& row:calculated.rows)r.detailHtml+=QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td><td>%6</td><td>%7</td></tr>")
        .arg(row.month).arg(Money(row.gross),Money(row.net),Money(row.tax),Money(row.taxable),Money(row.basic),Money(row.cumulativePaid));
    r.detailHtml+=QStringLiteral("</table><p>负的累计应补预扣余额不在本月退税；如有多缴，按年度汇算处理。社保公积金按个人实际扣款影响到手金额，专项附加等扣除不从到手金额重复扣减。</p>");
    r.detailHtml+=QStringLiteral("<p>依据：<a href='https://www.chinatax.gov.cn/chinatax/n810341/n810765/n3359382/201812/c4182700/content.html'>2018年第61号</a>；<a href='https://www.chinatax.gov.cn/chinatax/n810341/n810765/c101653/202007/c5156589/content.html'>2020年第13号</a>；<a href='https://shanghai.chinatax.gov.cn/zcfw/zcfgk/grsds/202012/t456203.html'>2020年第19号</a>。本地计算不依赖网络。</p>");
    SmartTaxRow tax;tax.id="tax";tax.label=QStringLiteral("本次各月预扣税额合计");tax.value=double(calculated.totals.paid-request.prior.paid)/100;r.rows<<tax;
    r.conclusion=QStringLiteral("已计算 %1 个月；每行按前期累计和本月数据连续计算。").arg(calculated.rows.size());r.ok=true;
}
