#include "monthlyemployeepayroll.h"
#include "taxcalculators.h"
#include <QRegularExpression>
#include <QtGlobal>

namespace MonthlyEmployeePayroll {
namespace {
const qint64 maximum=100000000000LL;
bool Valid(qint64 value) {return value>=0 && value<=maximum;}
Row Forward(const Input& input,qint64 gross,BasicMode mode)
{
    Row row;row.input=input;row.gross=gross;
    row.cumulativeBasic=mode==PriorPeriodBasic?qMin<qint64>(6000000,input.basic+500000):input.basic;
    row.taxable=qMax<qint64>(0,input.priorGross+gross-row.cumulativeBasic-input.priorSocial
        -input.social-input.fund-input.priorSpecial-input.special);
    int rate=0,quick=0;GetGZSL_KCS(double(row.taxable)/100,rate,quick);
    const qint64 cumulativeTax=row.taxable>0?(row.taxable*rate+50)/100-qint64(quick)*100:0;
    row.tax=qMax<qint64>(0,cumulativeTax-input.priorPaid);
    row.net=gross-input.social-input.fund-row.tax;
    return row;
}
}
bool ParseMoney(const QString& text,qint64& value)
{
    const QString clean=text.trimmed();
    static const QRegularExpression pattern(QStringLiteral("^(0|[1-9][0-9]*)(?:\\.([0-9]{1,2}))?$"));
    const auto match=pattern.match(clean);if(!match.hasMatch())return false;
    bool ok=false;const qint64 whole=match.captured(1).toLongLong(&ok);
    if(!ok || whole>maximum/100)return false;
    const QString fraction=match.captured(2).leftJustified(2,'0');
    value=whole*100+fraction.toInt();return Valid(value);
}
QString Money(qint64 value)
{
    const bool negative=value<0;const qint64 absolute=negative?-value:value;
    return (negative?QStringLiteral("-"):QString())+QString::number(absolute/100)+"."
        +QString::number(absolute%100).rightJustified(2,'0');
}
Result Calculate(const QList<Input>& inputs,BasicMode mode)
{
    Result result;
    auto fail=[&](const QString& error){result.error=error;result.rows.clear();result.gross=result.net=result.tax=0;return result;};
    if(inputs.isEmpty() || inputs.size()>200)return fail(QStringLiteral("请导入或填写 1—200 位员工的数据。"));
    if(mode!=PriorPeriodBasic && mode!=CurrentPeriodBasic)return fail(QStringLiteral("减除费用口径无效。"));
    for(int i=0;i<inputs.size();++i) {
        const Input& input=inputs[i];
        if(input.name.trimmed().isEmpty() || input.name.size()>100)
            return fail(QStringLiteral("第 %1 行姓名须填写，且不能超过 100 个字符。").arg(i+1));
        for(qint64 value:{input.priorGross,input.basic,input.priorSocial,input.priorSpecial,input.priorPaid,
                         input.social,input.fund,input.special,input.amount})
            if(!Valid(value))return fail(QStringLiteral("第 %1 行金额须为非负数且不超过 10 亿元。").arg(i+1));
        if(input.basic>6000000)return fail(QStringLiteral("第 %1 行累计减除费用不能超过 60000 元；请核对同一纳税年度。").arg(i+1));
        qint64 gross=input.amount;
        if(input.netToGross) {
            qint64 low=0,high=maximum;
            if(Forward(input,high,mode).net<input.amount)
                return fail(QStringLiteral("第 %1 行倒算超过税前工资上限。").arg(i+1));
            while(low<high) {
                const qint64 middle=low+(high-low)/2;
                if(Forward(input,middle,mode).net<input.amount)low=middle+1;else high=middle;
            }
            gross=low;
        }
        const Row row=Forward(input,gross,mode);
        if(input.netToGross && row.net!=input.amount)
            return fail(QStringLiteral("第 %1 行到手目标不能在分精度下回代，请核对输入。").arg(i+1));
        result.rows<<row;result.gross+=row.gross;result.net+=row.net;result.tax+=row.tax;
    }
    result.ok=true;return result;
}
}
