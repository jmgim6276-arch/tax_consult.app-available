#include "monthlypayroll.h"
#include "taxcalculators.h"
#include <QtGlobal>

namespace MonthlyPayroll {
namespace {
const qint64 maximum=100000000000LL; // One input amount: at most 1 billion yuan.
bool Valid(qint64 value) { return value>=0 && value<=maximum; }
qint64 AnnualTax(qint64 taxable)
{
    if (taxable<=0) return 0;
    int rate=0,deduction=0;
    GetGZSL_KCS(double(taxable)/100,rate,deduction);
    // Half-up to fen, using integer arithmetic for this independently rebuilt flow.
    return (taxable*rate+50)/100-qint64(deduction)*100;
}
Row Forward(const Totals& before,const Month& month,qint64 gross,qint64 basic)
{
    Row row; row.month=month.month; row.gross=gross; row.basic=basic;
    row.taxable=qMax<qint64>(0,before.gross+gross-before.exempt-month.exempt-basic
        -before.social-month.social-before.special-month.special-before.other-month.other);
    row.tax=qMax<qint64>(0,AnnualTax(row.taxable)-before.relief-month.relief-before.paid);
    row.net=gross-month.social-row.tax;
    row.cumulativePaid=before.paid+row.tax;
    return row;
}
}
Result Calculate(const Request& request)
{
    Result result;
    auto fail=[&](const QString& text) { result.error=text; result.rows.clear(); return result; };
    if(request.year<2019 || request.year>2026 || request.entryMonth<1 || request.entryMonth>12
        || request.deductionMode<0 || request.deductionMode>2 || request.months.isEmpty() || request.months.size()>12)
        return fail(QStringLiteral("请填写 2019—2026 年、有效任职月份和 1—12 行月度数据。"));
    Totals state=request.prior;
    for(qint64 value:{state.gross,state.exempt,state.social,state.special,state.other,state.relief,state.paid})
        if(!Valid(value)) return fail(QStringLiteral("前期累计金额不能为负数或超出上限。"));
    if(state.exempt>state.gross) return fail(QStringLiteral("前期累计免税收入不能超过累计收入。"));
    const int first=request.months.first().month;
    if(first<request.entryMonth || first>12) return fail(QStringLiteral("起算月份不能早于本单位任职月份。"));
    if(first==request.entryMonth && (state.gross || state.exempt || state.social || state.special || state.other || state.relief || state.paid))
        return fail(QStringLiteral("本单位任职首月不能填写本单位前期累计金额。"));
    if(request.deductionMode==1 && (request.year<2020 || (request.year==2020 && first<7)))
        return fail(QStringLiteral("当年首次取得工资优惠自 2020 年 7 月起适用。"));
    if(request.deductionMode==2 && (request.year<2021 || request.entryMonth!=1))
        return fail(QStringLiteral("全年 6 万元减除费用模式须自 2021 年起、当年 1 月仍在原单位任职，并核对其他资格。"));
    for(int index=0;index<request.months.size();++index) {
        const Month& month=request.months[index];
        if(month.month!=first+index || month.month>12)
            return fail(QStringLiteral("月份须在同一年内连续升序，不能重复或缺月；无发放月份请明确填零。"));
        for(qint64 value:{month.amount,month.exempt,month.social,month.special,month.other,month.relief})
            if(!Valid(value)) return fail(QStringLiteral("第 %1 行金额不能为负数或超出上限。").arg(index+1));
        const qint64 basic=request.deductionMode==2?6000000LL:
            qint64(request.deductionMode==1?month.month:month.month-request.entryMonth+1)*500000;
        qint64 gross=month.amount;
        if(month.netToGross) {
            qint64 low=month.exempt,high=maximum;
            if(Forward(state,month,high,basic).net<month.amount)
                return fail(QStringLiteral("第 %1 行到手金额倒算超过税前收入上限。").arg(index+1));
            while(low<high) {
                const qint64 middle=low+(high-low)/2;
                if(Forward(state,month,middle,basic).net<month.amount) low=middle+1;
                else high=middle;
            }
            gross=low;
        }
        if(month.exempt>gross) return fail(QStringLiteral("第 %1 行免税收入不能超过税前收入。").arg(index+1));
        const Row row=Forward(state,month,gross,basic);
        if(month.netToGross && row.net!=month.amount)
            return fail(QStringLiteral("第 %1 行无法在分精度下满足到手目标与免税收入约束。").arg(index+1));
        state.gross+=gross; state.exempt+=month.exempt; state.social+=month.social;
        state.special+=month.special; state.other+=month.other; state.relief+=month.relief;
        state.paid=row.cumulativePaid;
        result.rows.append(row);
    }
    result.ok=true; result.totals=state; return result;
}
}
