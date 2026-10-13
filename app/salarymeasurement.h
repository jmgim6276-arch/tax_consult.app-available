#pragma once

#include "deductionitems.h"
#include "monthlypayroll.h"
#include "socialcontribution.h"
#include "taxcalculators.h"
#include <QtGlobal>
#include <cmath>

// Private input boundary for the three sections of the salary measurement page.
// Money is integer fen; shared tax calculators and contribution rules are unchanged.
namespace SalaryMeasurement {
struct Input {
    qint64 income=0, bonus=0, social=0, fund=0, special=0;
    bool annual=true;
    int months=12, linked=0;
    SocialContributionRules socialRules;
    DeductionSnapshot deductions;
};
struct Wage {
    bool ok=false;
    QString error, field;
    int months=12;
    qint64 gross=0, social=0, fund=0, deductions=0, taxable=0, tax=0, net=0;
    qint64 monthlySpecial=0, monthlyOther=0, annualCertificate=0;
    bool hasAnnualMedical=false;
};
struct Bonus {
    bool ok=false;
    QString error;
    qint64 gross=0, tax=0, net=0, comparisonBonus=0;
};
struct Comparison {
    bool ok=false;
    QString error, field;
    Wage wage;
    Bonus bonus;
    qint64 mergedTax=0, separateTax=0, mergedNet=0, separateNet=0;
};
inline bool Valid(qint64 cents) { return cents>=0 && cents<=100000000000LL; }

inline bool ParseMoney(const QString& text,bool wan,bool optional,qint64* cents)
{
    if(text.trimmed().isEmpty()) {
        if(optional){*cents=0;return true;}
        return false;
    }
    bool ok=false;
    const double value=text.trimmed().toDouble(&ok);
    const double fen=value*(wan?1000000.0:100.0);
    if(!ok || !std::isfinite(fen) || fen<0 || fen>100000000000.0 ||
       std::abs(fen-std::round(fen))>0.0001)return false;
    *cents=qRound64(fen);return true;
}

inline Wage CalculateWage(const Input& input)
{
    Wage result;
    const auto fail=[&](const QString& field,const QString& error){
        result.field=field;result.error=error;return result;
    };
    if(!Valid(input.income) || input.income==0)
        return fail("salary",QStringLiteral("请填写大于 0、精确到分的工资收入。"));
    if(input.months<1 || input.months>12 || input.linked<0 || input.linked>2)
        return fail("months",QStringLiteral("发薪月数须为 1—12 月，社保模式须有效。"));
    for(const auto& amount: {qMakePair(QStringLiteral("social"),input.social),
                           qMakePair(QStringLiteral("fund"),input.fund),
                           qMakePair(QStringLiteral("special"),input.special)})
        if(!Valid(amount.second))return fail(amount.first,QStringLiteral("扣除金额不能为负数或超过上限。"));
    result.months=input.annual?12:input.months;
    result.gross=input.annual?input.income:input.income*result.months;
    result.social=input.social;result.fund=input.fund;
    if(input.linked>0) {
        QString error;
        if(!input.socialRules.IsValid() || !SocialContribution::IsCurrent(input.socialRules,&error))
            return fail("social",error.isEmpty()?QStringLiteral("请确认当前地区的社保配置。"):error);
        const double monthlyYuan=input.annual?double(input.income)/1200.0:double(input.income)/100.0;
        const auto contribution=SocialContribution::Calculate(input.socialRules,monthlyYuan);
        result.social=contribution.employeeSocial;
        if(input.linked==2)result.fund=contribution.employeeHousing;
    }
    if((result.social+result.fund)*result.months>result.gross)
        return fail("salary",QStringLiteral("工资不足以承担个人社保和公积金，请核对金额或地区配置。"));
    result.monthlySpecial=input.special;
    qint64 specialTotal=input.special*result.months;
    if(input.deductions.confirmed) {
        QString error;
        if(!input.deductions.eligibilityReviewed || !DeductionItems::IsCurrent(input.deductions,&error))
            return fail("special",error.isEmpty()?QStringLiteral("请重新确认扣除项资格及规则。"):error);
        const auto detail=DeductionItems::Calculate(input.deductions.rules,input.deductions.state);
        if(!detail.ok)return fail("special",detail.error);
        if(input.special!=detail.monthlySpecialCents)
            return fail("special",QStringLiteral("专项附加金额与已确认明细不一致，请重新确认。"));
        specialTotal=detail.AnnualCents(result.months);
        result.monthlyOther=detail.monthlyOtherCents;
        result.annualCertificate=detail.annualCertificateCents;
        result.hasAnnualMedical=detail.annualMedicalCents>0;
    }
    result.deductions=500000LL*result.months+(result.social+result.fund)*result.months+specialTotal;
    result.taxable=qMax<qint64>(0,result.gross-result.deductions);
    result.tax=qRound64(GetGZGS(double(result.taxable)/100.0)*100.0);
    result.net=result.gross-(result.social+result.fund)*result.months-result.tax;
    result.ok=true;return result;
}

inline Bonus CalculateBonus(qint64 gross)
{
    Bonus result;result.gross=gross;
    if(!Valid(gross) || gross==0) {
        result.error=QStringLiteral("请填写大于 0、精确到分的年终奖金额。");return result;
    }
    result.tax=qRound64(GetNZJGS(double(gross)/100.0)*100.0);
    result.net=gross-result.tax;
    // The unchanged blind-zone intervals used by the original QGSCSDlg.
    const qint64 starts[]={3600000,14400000,30000000,42000000,66000000,96000000};
    const qint64 ends[]={3856767,16050000,31833333,44750000,70653846,112000000};
    for(int i=0;i<6;++i)if(gross>starts[i] && gross<=ends[i])result.comparisonBonus=starts[i];
    result.ok=true;return result;
}

inline Comparison CalculateComparison(const Input& input)
{
    Comparison result;result.wage=CalculateWage(input);
    if(!result.wage.ok){result.error=result.wage.error;result.field=result.wage.field;return result;}
    result.bonus=CalculateBonus(input.bonus);
    if(!result.bonus.ok){result.error=result.bonus.error;result.field="bonus";return result;}
    const qint64 taxable=qMax<qint64>(0,result.wage.gross+input.bonus-result.wage.deductions);
    result.mergedTax=qRound64(GetGZGS(double(taxable)/100.0)*100.0);
    result.separateTax=result.wage.tax+result.bonus.tax;
    const qint64 budget=result.wage.gross+input.bonus-
        (result.wage.social+result.wage.fund)*result.wage.months;
    result.mergedNet=budget-result.mergedTax;
    result.separateNet=budget-result.separateTax;
    result.ok=true;return result;
}

inline MonthlyPayroll::Result MonthlyDetails(const Wage& wage,int certificateMonth=0)
{
    if(!wage.ok){MonthlyPayroll::Result result;result.error=QStringLiteral("请先完成工资测算。");return result;}
    if(certificateMonth<0 || certificateMonth>wage.months) {
        MonthlyPayroll::Result result;result.error=QStringLiteral("证书扣除月份须在本方案发薪月份内。");return result;
    }
    MonthlyPayroll::Request request;
    // Equal wage assumptions are explicit in the dialog. The last month keeps
    // the remaining fen, so an annual income never loses cents through /12.
    const qint64 regular=wage.gross/wage.months;
    for(int index=0;index<wage.months;++index) {
        MonthlyPayroll::Month month;month.month=index+1;
        month.amount=index==wage.months-1?wage.gross-regular*index:regular;
        month.social=wage.social+wage.fund;
        month.special=wage.monthlySpecial;
        month.other=wage.monthlyOther+(certificateMonth==index+1?wage.annualCertificate:0);
        request.months<<month;
    }
    return MonthlyPayroll::Calculate(request);
}
}
