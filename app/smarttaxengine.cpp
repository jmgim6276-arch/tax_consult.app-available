#include "smarttaxengine.h"
#include "contentcatalog.h"
#include "historicaltaxcalculations.h"
#include "smarttaxreports.h"
#include "smarttaxrestoration.h"
#include "monthlypayrolladapter.h"
#include <QDate>

#include <QtGlobal>
#include <cmath>
#include <limits>

namespace {
using namespace HistoricalTaxCalculations;
const double amountLimit = 1000000000.0;

SmartTaxField Money(const char* id, const char* label, const char* hint = "", bool optional = false)
{
    SmartTaxField f;
    f.id = id; f.label = QString::fromUtf8(label); f.hint = QString::fromUtf8(hint);
    f.kind = SmartTaxField::Money; f.minimum = 0; f.maximum = amountLimit;
    f.defaultValue = 0; f.hasDefault = optional;
    return f;
}

SmartTaxField Number(const char* id, const char* label, double minimum, double maximum, double value)
{
    SmartTaxField f = Money(id, label, "", true);
    f.kind = SmartTaxField::Number; f.minimum = minimum; f.maximum = maximum; f.defaultValue = value;
    return f;
}

SmartTaxField Choice(const char* id, const char* label, const char* options,
                     QList<double> values, double selected = 0)
{
    SmartTaxField f = Number(id, label, 0, 100, selected);
    f.kind = SmartTaxField::Choice;
    f.options = QString::fromUtf8(options).split('|'); f.optionValues = values;
    return f;
}

QList<SmartTaxField> SalaryFields()
{
    return {Money("salary", "税前月平均工资"), Number("months", "发放月数", 1, 12, 12),
        Money("social", "每月个人社保", "个人实际承担金额", true),
        Money("fund", "每月个人公积金", "个人实际承担金额", true),
        Money("special", "每月专项附加扣除", "符合条件的扣除合计", true)};
}

SmartTaxField Region()
{
    return Choice("region", "所在地区", "市区|县城、镇|其他地区", {0, 1, 2});
}

SmartTaxField OutputRate()
{
    return Choice("outputRate", "销项增值税税率", "13%|9%|6%", {13,9,6}, 13);
}

SmartTaxField InputRate()
{
    return Choice("inputRate", "进项增值税税率", "13%|9%|6%", {13,9,6}, 13);
}

SmartTaxField Enterprise()
{
    return Choice("incomeRate", "企业所得税口径", "一般企业 25%|符合条件的高新企业 15%|符合条件的小型微利企业 5%", {25,15,5}, 25);
}

SmartTaxScenario Scenario(const char* id, const char* category, const char* title,
                          const char* description, const char* basis, const char* source,
                          QList<SmartTaxField> fields)
{
    SmartTaxScenario s;
    s.id=id; s.category=QString::fromUtf8(category); s.title=QString::fromUtf8(title);
    s.description=QString::fromUtf8(description); s.basis=QString::fromUtf8(basis);
    s.source=QString::fromUtf8(source); s.fields=fields;
    return s;
}

void Row(SmartTaxResult& result, const char* id, const char* label, double value,
         const char* explanation = "", bool percent = false)
{
    SmartTaxRow row;
    row.id=id; row.label=QString::fromUtf8(label); row.value=value;
    row.explanation=QString::fromUtf8(explanation); row.percent=percent;
    result.rows.append(row);
}

SmartTaxResult Error(SmartTaxResult result, const char* field, const char* message)
{
    result.ok=false; result.rows.clear(); result.errorField=field;
    result.error=QString::fromUtf8(message); return result;
}

double OrdinaryBusinessTax(double taxable)
{
    int rate=0, deduction=0;
    GetGTHSL_KCS(taxable, rate, deduction);
    return qMax(0.0, taxable*rate/100.0-deduction);
}
}

QList<SmartTaxScenario> SmartTaxEngine::Scenarios()
{
    QList<SmartTaxScenario> result;
    const char* salaryBasis = "居民个人工资薪金；按所选月数累计减除每月 5,000 元及输入扣除。结果为累计税额，非本月补扣额。";
    result << Scenario("salary", "工资与奖金", "工资个税", "计算工资累计个税、到手收入与平均税负。", salaryBasis,
                       "qgscsdlg.cpp::on_pushButton_gz_clicked / func.cpp::GetGZGS", SalaryFields());
    result << Scenario("bonus", "工资与奖金", "年终奖单独计税", "查看一次性奖金税额及税率跳档影响。",
        "居民个人符合全年一次性奖金条件的收入；2023 年第 30 号公告政策延续至 2027 年底。一个纳税年度内只能使用一次。",
        "qgscsdlg.cpp::on_pushButton_nzj_clicked / func.cpp::GetNZJGS", {Money("bonus", "全年一次性奖金")});
    QList<SmartTaxField> comparison=SalaryFields(); comparison << Money("bonus", "全年一次性奖金");
    result << Scenario("salary-bonus", "工资与奖金", "工资与年终奖比较", "用同一组收入比较合并计税和单独计税。", salaryBasis,
        "qgscsdlg.cpp::on_pushButton_hbjs_clicked", comparison);
    SmartTaxField allocationGross=Money("gross", "全年工资奖金总预算"); allocationGross.maximum=amountLimit;
    result << Scenario("allocation", "工资与奖金", "工资奖金分配", "按原版 50 元月工资步长搜索税额较低的分配方案。",
        "全年扣除总额须包括基本减除费用、专项扣除及专项附加扣除；原版离散搜索不保证任意金额下的全局最优。单次预算上限 10 亿元。",
        "func.cpp::GetMingsGZNZJ / GetGZOptgs", {allocationGross,
        Money("deductions", "全年扣除总额", "包含基本减除费用、社保、公积金等全部适用扣除"), Number("months", "工资发放月数", 1, 12, 12)});
    result << Scenario("labor", "个人收入", "劳务报酬预缴", "分项计算单次劳务报酬的增值税、附加税和预缴个税。",
        "按原版 2026-02-18 的单次自然人劳务口径；不含互联网平台按月累计预扣。费用减除按 800 元或收入的 20%；年度汇算另算。",
        "func.cpp::GetLWBC_yjse", {Money("gross", "单次含税劳务收入"), Region(),
        Choice("surchargeFactor", "附加税减免", "符合减半条件|不享受减半", {0.5,1}, 0.5)});
    result << Scenario("labor-settlement", "个人收入", "工资劳务汇算测算（原版）", "按原版模型比较工资、单次劳务预缴额与汇算测算额。",
        "原版把劳务预扣应纳税所得额并入综合所得，仅用于核对旧版结果；与法定年度劳务收入额口径可能不同，不能作为申报汇算税额。输入劳务为一次收入，工资为全年收入。",
        "qlwbcdlg.cpp::on_pushButton_hsqj_clicked", {Money("gross", "单次含税劳务收入"), Money("salaryAnnual", "全年工资收入", "", true),
        Money("social", "每月个人社保", "", true), Money("fund", "每月个人公积金", "", true),
        Money("special", "每月专项附加扣除", "", true), Region()});
    SmartTaxField payments=Number("payments","等额发放笔数（原版对照）",1,100,1);payments.integer=true;
    result << Scenario("labor-payments","个人收入","劳务等额多笔预缴（原版）","按原版先以总金额除笔数，再计算各笔税费并汇总。",
        "仅对照原版等额多笔计算；各笔是否属于独立一次劳务应按业务事实与规定核对，不能通过拆分同一劳务改变按次认定。本结果为旧版预缴口径，不代表年度汇算。",
        "qlwbcdlg.cpp::on_pushButton_dcjs_clicked",{Money("gross","等额多笔含税劳务总额"),payments,Region(),Choice("surchargeFactor","附加税减免","符合减半条件|不享受减半",{0.5,1},0.5)});
    QList<SmartTaxField> loan={Money("principal", "借款本金"), Number("annualRate", "约定年利率（%）", 0, 100, 4),
        Number("months", "利息支付周期（月）", 1, 12, 12),
        Choice("chargeInterest","是否实际收取利息","不收取利息|收取约定利息",{0,1},1),
        Choice("capitalPaid","借款企业注册资本","已全部实缴|存在未实缴出资",{1,0},1),
        Money("unpaidCapital","尚未实缴出资金额","已全部实缴时不参与计算",true),
        Number("lpr","同期 LPR（%）",0,100,0)};
    loan.last().hint=QStringLiteral("按本次借款适用时点填写；0 表示尚未提供，只计算已知税费并说明扣除额度不可用。");
    QList<SmartTaxField> personalLoan=loan; personalLoan << Region();
    result << Scenario("loan-personal", "个人收入", "个人借款利息", "测算个人借款给企业，一次收取利息对应的税费。",
        "保留原版个人收息及无偿借款分支；输入同期 LPR 后同时计算未实缴出资影响和借款企业利息扣除额度。",
        "qjklxdlg.cpp::on_pushButton_calc_gr_clicked", personalLoan);
    loan << Choice("vatRate", "出借企业纳税口径", "一般纳税人 6%|小规模纳税人 1%", {6,1}, 6);
    result << Scenario("loan-corporate", "经营所得", "企业借款利息增值税", "计算企业借款利息及其增值税。",
        "保留原版企业收息、无偿借款视同收入及借款方扣除说明；同期 LPR 由本次参数提供。原版小规模固定按 1%，未自动应用普票季度免税。",
        "qjklxdlg.cpp::on_pushButton_calc_qy_clicked", loan);
    SmartTaxField taxable=Money("taxable", "全年应纳税所得额", "已经减除成本、费用和适用扣除；亏损可输入负数");
    taxable.minimum=-amountLimit;
    result << Scenario("business-income", "经营所得", "经营所得个税", "按年度应纳税所得额计算经营所得税。",
        "个体工商户选择减半时，200 万元以内部分减半，未叠加其他个税减免；适用期为 2023—2027 年。个人独资及合伙企业投资者选择一般经营所得。",
        "func.cpp::GetCZGTH_GS / qgthdlg.cpp::on_pushButton_calcczzs_clicked", {taxable,
        Choice("individual", "经营主体口径", "个体工商户：200 万以内减半|一般经营所得：不享受该减半", {1,0}, 1)});
    QList<SmartTaxField> individualFields={Money("gross", "测算期间含税总收入"), Region(),
        Choice("quarters", "测算截至季度", "第一季度|第二季度|第三季度|第四季度（全年）", {1,2,3,4}, 4),
        Choice("timing", "收入取得方式", "同一季度集中取得|原版跨季度累计模型", {0,1})};
    const char* individualBasis="沿用原版小规模普通发票模型。跨季度选项假定前面季度按每季 30 万元享受免税，实际各期收入分布会影响增值税；此累计估算不能代替分期申报。核定参数须来自实际核定结果。";
    QList<SmartTaxField> assessedProfit=individualFields; assessedProfit << Number("profitRate", "核定应税所得率（%）", 0, 100, 10);
    result << Scenario("individual-profit", "经营所得", "个体户核定应税所得率", "按核定应税所得率计算增值税、附加税及经营所得税。", individualBasis,
        "qgthdlg.cpp::on_pushButton_calchdlrl_clicked", assessedProfit);
    QList<SmartTaxField> assessedRate=individualFields; assessedRate << Number("levyRate", "核定附征率（%）", 0, 100, 1);
    result << Scenario("individual-levy", "经营所得", "个体户核定附征率", "按核定附征率计算原版模型下的各项税费。", individualBasis,
        "qgthdlg.cpp::on_pushButton_calchdfzl_clicked", assessedRate);
    QList<SmartTaxField> fixed=individualFields;
    fixed << Money("assessedMonthly", "每月核定额度", "核定与免征额度至少填写一项", true)
        << Money("exemptMonthly", "每月个税免征额度", "核定与免征额度至少填写一项", true)
        << Number("levyRate", "核定个税税率（%）", 0, 100, 1);
    result << Scenario("individual-fixed", "经营所得", "个体户定期定额", "根据月核定额度和免征额度计算原版税费。", individualBasis,
        "qgthdlg.cpp::on_pushButton_calcdqde_clicked", fixed);
    QList<SmartTaxField> books=individualFields;
    books << Money("cost", "测算期间成本费用", "", true)
        << Choice("individual", "经营主体", "个体工商户：200 万以内减半|一般经营所得：不享受该减半", {1,0}, 1)
        << Choice("deduct", "经营所得扣除项", "不计入个人扣除|计入下列个人扣除", {0,1})
        << Money("social", "每月个人社保", "", true) << Money("fund", "每月个人公积金", "", true)
        << Money("special", "每月专项附加扣除", "", true);
    result << Scenario("individual-books", "经营所得", "个体户查账征收", "根据收入、成本及个人扣除计算原版经营税费。", individualBasis,
        "qgthdlg.cpp::on_pushButton_calcczzs_clicked", books);
    result << Scenario("corporate-income", "经营所得", "企业所得税", "对已确认的应纳税所得额测算所得税及税后余额。",
        "输入为税务调整后的年度应纳税所得额；企业资质需已满足所选优惠条件。小型微利企业按 5% 有效税率，年度应纳税所得额不得超过 300 万元。",
        "qkpjsdlg.cpp::Calc（所得税分支）", {taxable, Enterprise()});
    result << Scenario("dividend", "个人收入", "个人股东分红", "测算个人股东取得非上市公司现金分红的个税。",
        "按个人利息、股息、红利所得 20% 测算；不适用于上市公司差别化政策、法人股东或特殊免税情形。",
        "qgqdlg.cpp（个人股东分红分支）", {Money("gross", "个人取得的税前分红")});
    QList<SmartTaxField> vehicle={Money("gross", "车辆含税价格"),
        Choice("general", "纳税人类型", "一般纳税人|小规模纳税人", {1,0}, 1), Enterprise(), Region()};
    QList<SmartTaxField> purchase=vehicle;
    purchase << Choice("newCar", "车辆类型", "新车|二手车", {1,0}, 1)
        << Choice("specialInvoice", "购车发票", "专用发票|普通发票", {1,0}, 1)
        << Number("years", "超过500万时折旧年限", 1, 100, 4)
        << Money("residual", "折旧期满预计残值", "计税基础不超过500万元时，此项不参与计算", true)
        << Money("annualVehicleCosts","全年养车报销费用","保险、保养、维修、油电、过路停车等；原版汇总将该费用与抵税项相加，费用本身不等于税额",true);
    result << Scenario("vehicle-purchase", "房屋与车辆", "公司购车抵税测算", "计算原版模型下的进项抵扣和所得税影响。",
        "一般纳税人购买新车并取得专票按 13% 抵扣；原版二手车分支不抵扣。计税基础不超过 500 万元采用一次性扣除，超过则按输入年限折旧。抵税效果还取决于实际应纳税额和适用资格。",
        "qmmcdlg.cpp::on_pushButton_calc_mr_clicked", purchase);
    QList<SmartTaxField> sale=vehicle;
    sale << Money("residual", "车辆账面净值", "卖出时的剩余账面价值", true)
        << Choice("credited", "一般纳税人购入时抵扣", "已抵扣|未抵扣（原版简易计税）", {1,0}, 1)
        << Choice("invoiceType", "小规模销项发票口径", "3%普票减按2%|1%普票|3%专票|1%专票", {0,1,2,3});
    result << Scenario("vehicle-sale", "房屋与车辆", "公司售车税费测算", "计算车辆转让的增值税、附加税与所得税。",
        "沿用原版已抵扣/未抵扣及小规模发票分支；未抵扣并不当然符合简易计税条件。小规模普票未自动减免季度免税额，所得税基数未扣附加税。",
        "qmmcdlg.cpp::on_pushButton_calc_mc_clicked", sale);
    result << Scenario("vehicle-rental", "房屋与车辆", "个人租车给公司", "已签租车协议时，按财产租赁所得测算个人税费。",
        "保留原版实际启用分支：签协议按租赁测算；未签协议的内部员工按全年工资比较；外部人员显示原版补签说明。原低金额收据算式仍计算印花税。",
        "qzcdlg.cpp::on_pushButton_calc_clicked（全部启用分支）", {Money("rent", "含税月租金"),
        Number("months", "租金支付周期（月）", 1, 12, 1), Region(),
        Choice("agreement","是否签订租车协议","未签订|已签订",{0,1},1),
        Choice("employee","车主是否为内部员工","外部人员|内部员工",{0,1}),
        Money("salary","车主每月工资","未签协议的内部员工分支使用",true),
        Money("social","每月个人社保","未签协议的内部员工分支使用",true),
        Money("fund","每月个人公积金","未签协议的内部员工分支使用",true),
        Money("special","每月专项附加扣除","未签协议的内部员工分支使用",true)});
    result << Scenario("property-rental", "房屋与车辆", "个人出租房屋", "按住宅类型、税费承担方式和个税征收口径计算租金税费。",
        "沿用原版 2026 年租房模型：住宅增值税 1.5%、非住宅 3%，普票输入月租金不超过 10 万元免增值税；各税费基数及倒算边界按原版处理。收据选项仅在月租金低于 1,010 元时按月测算。",
        "qzfdlg.cpp::on_pushButton_calc_clicked / ReCaclSL", {Money("rent", "约定月租金"),
        Number("months", "租金支付周期（月）", 1, 12, 1), Region(),
        Choice("residential", "房屋类型", "住宅|非住宅", {1,0}, 1),
        Choice("ordinaryInvoice", "发票类型", "普通发票|专用发票", {1,0}, 1),
        Choice("landlordPays", "约定租金与税费", "含税租金：房东承担税费|净收租金：承租方承担税费", {1,0}, 1),
        Choice("assessed", "个人所得税口径", "据实征收|核定征收", {0,1}),
        Number("levyRate", "核定个税税率（%）", 0, 100, 2),
        Choice("receipt", "低金额收据模式", "不采用|按原版低金额收据模式", {0,1})});
    result << Scenario("vat-cost", "开票与税负", "增值税税负倒算成本", "由含税销售收入和目标税负推算进项税额及含税成本。",
        "一般纳税人的数学倒算；税负率以不含税销售收入为分母，不代表允许新增或虚构进项发票。",
        "qsfldsdlg.cpp::on_pushButton_calc1_clicked", {Money("gross", "含税销售收入"), OutputRate(), InputRate(),
        Number("burden", "目标增值税税负率（%）", 0, 100, 3)});
    result << Scenario("income-cost", "开票与税负", "所得税税负倒算成本", "由目标所得税税负推算对应的成本费用金额。",
        "采用原版收入、成本和所得税率的数学关系；不包含纳税调整及其他税费。优惠资质须自行确认。",
        "qsfldsdlg.cpp::on_pushButton_calc2_clicked", {Money("gross", "含税销售收入"), OutputRate(), InputRate(), Enterprise(),
        Number("burden", "目标所得税税负率（%）", 0, 100, 1)});
    result << Scenario("vat-sales", "开票与税负", "由进项倒算销售额", "由已有进项税额与目标税负推算销售额。",
        "数学倒算，目标税负率须小于销项税率；计算不构成开票额度或开票依据。",
        "qsflkzdlg.cpp::on_pushButton_calc1_clicked", {Money("credit", "已有进项税额"), OutputRate(),
        Number("burden", "目标增值税税负率（%）", 0, 100, 3)});
    result << Scenario("vat-credit", "开票与税负", "由销售额倒算进项", "由不含税销售额和目标税负推算所需进项税额。",
        "数学倒算，实际抵扣仍以真实交易及合规凭证为准。",
        "qsflkzdlg.cpp::on_pushButton_calc2_clicked", {Money("sales", "不含税销售额"), OutputRate(),
        Number("burden", "目标增值税税负率（%）", 0, 100, 3)});
    QList<SmartTaxField> invoice = {Money("gross", "销售开票含税金额"), Money("cost", "采购成本含税金额", "", true),
        Money("expenses", "其他入账费用", "原版不考虑费用对应的进项抵扣", true), Enterprise(), Region()};
    QList<SmartTaxField> general=invoice;
    general << OutputRate() << Choice("inputType", "采购凭证及进项口径",
        "13%专票|9%专票|6%专票|3%专票|1%专票|不抵扣|农产品免税发票 9%|农产品3%专票按9%抵扣", {0,1,2,3,4,5,6,7});
    const char* invoiceBasis="按原版单笔开票模型，含买卖合同印花税和税后利润全部分红的个税；印花税沿用含税价基数，未考虑教育费附加的额外减免。需按实际合同与申报口径复核。";
    result << Scenario("invoice-general", "开票与税负", "一般纳税人开票测算", "分项显示销项、进项、附加税、所得税及分红税。", invoiceBasis,
        "qkpjsdlg.cpp::Calc（一般纳税人分支）", general);
    invoice << Choice("invoiceType", "销项发票口径", "普票：季度未超30万元|普票：季度已超30万元|3%专票|1%专票", {0,1,2,3});
    result << Scenario("invoice-small", "开票与税负", "小规模纳税人开票测算", "按所选发票类型计算单笔收入的税费。", invoiceBasis,
        "qkpjsdlg.cpp::Calc（小规模纳税人分支）", invoice);
    result << Scenario("affiliation", "开票与税负", "工程合同费用测算", "按原版挂靠费模型计算合同扣款、成本与余款。",
        "纯数学测算；原版固定使用市区 12% 附加率、双份买卖合同印花税率和 25% 所得税率倒算利润，须确认适用交易口径。",
        "qgkdlg.cpp::on_pushButton_calc_clicked", {Money("gross", "合同含税金额"),
        Choice("outputRate", "合同增值税税率", "13%|9%|6%|5%|3%|1%", {13,9,6,5,3,1}, 9),
        Number("feeRate", "合同管理费比例（%）", 0, 100, 3), Number("burden", "增值税税负率（%）", 0, 100, 3),
        Number("incomeBurden", "所得税税负率（%）", 0, 100, 1), Money("other", "其他税费", "", true)});
    result << Scenario("equity-structure", "股权与注销", "股权设计分析", "填写股东身份与持股比例，生成原版股权结构、控制权及股东身份分析报告。",
        "分析一层直接持股关系，最多 10 位股东，比例合计须为 100%。保留原版判断及建议，不等同于公司章程或个案法律意见。",
        "cwtjgq.cpp::GenerateReport / qgqsjdlg.cpp::on_pushButton_assess_clicked",
        {Choice("targetType", "被投资主体", "有限公司|合伙企业", {0,1})});
    QList<SmartTaxField> closure={
        Choice("taxpayer", "增值税纳税人类型", "小规模纳税人|一般纳税人", {0,1}),
        Choice("enterprise", "企业所得税口径", "符合条件的小型微利企业|符合条件的高新技术企业|一般企业", {0,1,2}), Region()};
    const char* keys[]={"cash","receivables","inventory","fixedAssets","intangibles","otherReceivables","shortLoans","longLoans",
        "payables","payroll","taxPayable","otherPayables","capital","capitalReserve","surplusReserve","retainedProfit","totalAssets","totalLiabilities"};
    const char* labels[]={"货币资金","应收账款","存货","固定资产","无形资产","其他应收款","短期借款","长期借款","应付账款",
        "应付职工薪酬","应交税费","其他应付款","实收资本","资本公积","盈余公积","未分配利润","资产合计","负债合计"};
    for(int i=0;i<18;++i) {
        SmartTaxField f=Money(keys[i],labels[i],"注销时点的期末余额，单位元、精确到分；单科目最大 10 亿元",i<16);
        if(i==1 || i==5 || i==8 || i==10 || i==11 || i==15) f.minimum=-f.maximum;
        closure<<f;
    }
    result << Scenario("company-closure", "股权与注销", "企业注销清账分析", "填写注销时点的资产负债余额，按科目生成原版清账方案与税额示例。",
        "金额按元传入原版报告。处置价格、回收比例等部分参数是原版构造的示例，各方案税额不能相加为最终应缴税额。原版要求资产、负债合计均大于 0；支持手工录入或从财报核对期末余额后回填。",
        "cwtjzx.cpp::GenerateReport / qzxnewdlg.cpp::on_pushButton_calc_clicked",closure);
    result.append(SmartTaxRestoration::Scenarios());
    result.append(MonthlyPayrollAdapter::Scenario());
    return result;
}

SmartTaxResult SmartTaxEngine::Calculate(const SmartTaxRequest& request)
{
    SmartTaxResult r;
    SmartTaxScenario scenario;
    for (const SmartTaxScenario& candidate : Scenarios())
        if (candidate.id==request.scenarioId) { scenario=candidate; break; }
    if (scenario.id.isEmpty()) return Error(r,"", "未找到此计算场景。");
    r.title=scenario.title; r.basis=scenario.basis; r.source=scenario.source;
    const QString contentVersion=ContentCatalog::VersionId();
    if(!contentVersion.isEmpty())r.source+=QStringLiteral("；后台资料版本：")+contentVersion;
    if (request.unit!=SmartTaxRequest::Yuan && request.unit!=SmartTaxRequest::TenThousandYuan)
        return Error(r,"", "金额单位无效，请选择元或万元。");
    QMap<QString,double> v;
    for (const SmartTaxField& f : scenario.fields) {
        if (!request.values.contains(f.id)) { r.errorField=f.id; r.error=QStringLiteral("请填写%1。").arg(f.label); return r; }
        double value=request.values.value(f.id);
        if (f.kind==SmartTaxField::Money && request.unit==SmartTaxRequest::TenThousandYuan) value*=10000;
        if(f.kind==SmartTaxField::Money && std::isfinite(value) && std::abs(value*100-std::round(value*100))>0.0001) {
            r.errorField=f.id; r.error=QStringLiteral("%1请精确到分：元最多 2 位小数，万元最多 6 位小数。").arg(f.label); return r;
        }
        bool valid=std::isfinite(value) && value>=f.minimum && value<=f.maximum;
        if (f.kind==SmartTaxField::Choice) valid=std::isfinite(value) && f.optionValues.contains(value);
        if (f.id=="months" || f.integer) valid=valid && value==std::floor(value);
        if (valid && f.kind==SmartTaxField::Date) { const int n=int(value); valid=value==n && QDate(n/10000,n/100%100,n%100).isValid(); }
        if (!valid) { r.errorField=f.id; r.error=QStringLiteral("%1超出允许范围或选项无效。%2").arg(f.label,
            f.kind==SmartTaxField::Money ? QStringLiteral("允许 %1 至 %2 元。").arg(f.minimum,0,'f',2).arg(f.maximum,0,'f',2) : f.hint); return r; }
        v.insert(f.id,value);
    }
    r.inputsInYuan=v;
    if(!scenario.recordColumns.isEmpty()) {
        if(!request.recordNames.isEmpty() && request.recordNames.size()!=request.records.size()){r.error=QStringLiteral("人员或股东名称数量与数据行不一致。");return r;}
        for(const QString& name:request.recordNames)if(name.size()>100){r.error=QStringLiteral("人员或股东名称最多 100 个字符。");return r;}
        r.recordNames=request.recordNames;
        const int limit=scenario.id=="batch-planning"?RecordLimit(scenario.id):100;
        if(request.records.isEmpty() || request.records.size()>limit) {r.error=QStringLiteral("请填写 1 至 %1 行完整数据。").arg(limit);return r;}
        for(int i=0;i<request.records.size();++i) {
            QMap<QString,double> record;
            for(const SmartTaxField& f:scenario.recordColumns) {
                double value=request.records[i].value(f.id,std::numeric_limits<double>::quiet_NaN());
                if(f.kind==SmartTaxField::Money && request.unit==SmartTaxRequest::TenThousandYuan)value*=10000;
                bool valid=std::isfinite(value) && value>=f.minimum && value<=f.maximum;
                if(f.kind==SmartTaxField::Choice)valid=std::isfinite(value) && f.optionValues.contains(value);
                if(f.integer)valid=valid && value==std::floor(value);
                if(f.kind==SmartTaxField::Money)valid=valid && std::abs(value*100-std::round(value*100))<0.0001;
                if(!valid){r.error=QStringLiteral("第 %1 行“%2”无效；金额须在允许范围内并精确到分。").arg(i+1).arg(f.label);return r;}
                record[f.id]=value;
            }
            r.recordsInYuan<<record;
        }
    }
    const QString id=scenario.id;
    if(id=="annual-planning" && request.requireSocialConfirmation &&
       (v.value("linked")==0 || !request.hasSocialRules))
        return Error(r,"linked","请先选择一种社保缴费模式，并在社保配置窗口点“确定”。");
    if(id=="monthly-payroll") { MonthlyPayrollAdapter::Calculate(v,r.recordsInYuan,r);return r; }
    if(id=="equity-structure" || id=="company-closure") return SmartTaxReports::Generate(request,r);
    const SocialContributionRules* socialRules=nullptr;
    if(id=="annual-planning" && v.value("linked")>0 && request.hasSocialRules) {
        QString error;
        if(!request.socialRules.IsValid() || !SocialContribution::IsCurrent(request.socialRules,&error)) {
            r.errorField=QStringLiteral("social");
            r.error=error.isEmpty()?QStringLiteral("社保地区配置无效，请重新确认。"):error;
            return r;
        }
        socialRules=&request.socialRules;
        r.contributionRegion=socialRules->regionName;
        r.contributionVersion=socialRules->version;
        const SocialContributionResult preview=SocialContribution::Calculate(*socialRules,0);
        v["socialMin"]=(socialRules->useActualBases?socialRules->actualSocialBase:socialRules->socialMin);v["socialMax"]=(socialRules->useActualBases?socialRules->actualSocialBase:socialRules->socialMax);
        v["pensionRate"]=socialRules->rates[0].employee;
        v["medicalRate"]=socialRules->rates[1].employee;
        v["unemploymentRate"]=socialRules->rates[2].employee;
        v["social"]=preview.employeeSocial/100.0;
        if(v.value("linked")==2) {
            v["fundMin"]=(socialRules->useActualBases?socialRules->actualHousingBase:socialRules->housingMin);v["fundMax"]=(socialRules->useActualBases?socialRules->actualHousingBase:socialRules->housingMax);
            v["fundRate"]=socialRules->rates[5].employee;
            v["extraFundRate"]=socialRules->rates[6].employee;
            v["fund"]=preview.employeeHousing/100.0;
        }
        r.inputsInYuan=v;
    }
    DeductionResult deductionResult;
    const DeductionResult* deductions=nullptr;
    if(id=="annual-planning" && request.deductions.confirmed) {
        QString error;
        if(!request.deductions.eligibilityReviewed)
            return Error(r,"special","扣除项资格尚未复核，请重新打开扣除项窗口确认。");
        if(!DeductionItems::IsCurrent(request.deductions,&error)){r.errorField="special";r.error=error;return r;}
        deductionResult=DeductionItems::Calculate(request.deductions.rules,request.deductions.state);
        if(!deductionResult.ok){r.errorField="special";r.error=deductionResult.error;return r;}
        if(std::abs(v.value("special")-deductionResult.monthlySpecialCents/100.0)>0.000001)
            return Error(r,"special","专项附加字段与已确认明细不一致，请重新打开扣除项窗口。");
        deductions=&deductionResult;r.deductionVersion=request.deductions.rules.version;
    }
    if(SmartTaxRestoration::Calculate(id,v,r.recordsInYuan,r,socialRules,deductions)) return r;
    if (id=="salary" || id=="salary-bonus") {
        const double months=v["months"], gross=v["salary"]*months;
        const double paid=(v["social"]+v["fund"])*months;
        if (v["salary"]<v["social"]+v["fund"]) return Error(r,"salary","月工资不足以负担个人社保和公积金。");
        const double deductions=5000*months+paid+v["special"]*months;
        const double taxable=qMax(0.0,gross-deductions), salaryTax=GetGZGS(taxable);
        Row(r,"gross","工资总收入",gross,"税前月平均工资 × 发放月数");
        Row(r,"deductions","累计扣除总额",deductions,"基本减除费用 + 社保 + 公积金 + 专项附加扣除");
        Row(r,"taxable","工资应纳税所得额",taxable,"工资总收入 − 累计扣除总额，最低为零");
        Row(r,"salaryTax","工资累计个税",salaryTax);
        if (id=="salary") {
            Row(r,"tax","累计个税",salaryTax); Row(r,"net","累计到手收入",gross-paid-salaryTax);
            Row(r,"monthlyTax","平均每月个税",salaryTax/months);
            Row(r,"monthlyNet","平均每月到手",(gross-paid-salaryTax)/months);
            Row(r,"burden","工资税负率",gross>0 ? salaryTax/gross*100 : 0,"累计个税 ÷ 工资总收入",true);
        } else {
            const double bonusTax=GetNZJGS(v["bonus"]), separate=salaryTax+bonusTax;
            const double merged=GetGZGS(gross+v["bonus"]-deductions), best=qMin(separate,merged);
            Row(r,"bonusTax","年终奖单独个税",bonusTax);
            Row(r,"separate","分别计税合计",separate,"工资个税 + 年终奖单独个税");
            Row(r,"merged","合并计税合计",merged,"工资与奖金合并后，减除累计扣除总额");
            Row(r,"tax","两种方式中较低税额",best);
            Row(r,"difference","两种方式税额差",std::abs(merged-separate));
            Row(r,"net","较低税额对应到手",gross+v["bonus"]-paid-best);
            r.conclusion=QString::number(merged,'f',2)==QString::number(separate,'f',2) ? QStringLiteral("两种方式税额相同（精确到分）") :
                (merged<separate ? QStringLiteral("本组参数下，合并计税税额较低") : QStringLiteral("本组参数下，单独计税税额较低"));
        }
    } else if (id=="bonus") {
        const double gross=v["bonus"], tax=GetNZJGS(gross);
        Row(r,"tax","年终奖个税",tax); Row(r,"net","税后奖金",gross-tax);
        Row(r,"burden","税负率",gross>0 ? tax/gross*100 : 0,"年终奖个税 ÷ 奖金",true);
        const double starts[]={36000,144000,300000,420000,660000,960000};
        const double ends[]={38567.67,160500,318333.33,447500,706538.46,1120000};
        for(int i=0;i<6;++i) if(gross>starts[i] && gross<=ends[i]) {
            r.notes << QStringLiteral("处于原版标记的税率跳档区间。奖金 %1 元时，税后金额为 %2 元；当前税后金额为 %3 元。")
                .arg(starts[i],0,'f',2).arg(starts[i]-GetNZJGS(starts[i]),0,'f',2).arg(gross-tax,0,'f',2);
        }
    } else if (id=="allocation") {
        double salary=0,bonus=0,tax=0,salaryTax=0;
        bool merged=GetMingsGZNZJ(v["gross"],v["deductions"],int(v["months"]),salary,bonus,tax,salaryTax);
        if (std::abs(salary*v["months"]+bonus-v["gross"])>0.005 || bonus<0)
            return Error(r,"gross","原版 50 元取整搜索无法在此预算下形成收支一致的方案。请使用“工资与年终奖比较”输入实际发放金额。");
        Row(r,"salary","候选月工资",salary); Row(r,"bonus","候选年终奖",bonus);
        Row(r,"allocated","工资奖金分配总额",salary*v["months"]+bonus);
        Row(r,"tax","搜索得到的较低个税",tax);
        Row(r,"afterTax","扣税后预算余额",v["gross"]-tax,"尚未减去个人实际缴纳的社保、公积金");
        r.conclusion=merged ? QStringLiteral("候选方案采用合并计税") : QStringLiteral("候选方案采用单独计税");
        r.notes << QStringLiteral("按原版每月工资 50 元步长选取首次税额较低方案；未计入未输入的收入、扣除和优惠。");
    } else if (id=="labor" || id=="labor-payments") {
        double taxable=0,expense=0,vat=0,surcharge=0,tax=0;
        const double payments=id=="labor-payments"?v["payments"]:1;
        if(id=="labor-payments" && v["gross"]<=0)return Error(r,"gross","请填写大于 0 的劳务总额。");
        GetLWBC_yjse(v["gross"]/payments,int(v["region"]),taxable,expense,vat,surcharge,tax,v["surchargeFactor"]);
        if(id=="labor-payments") {
            Row(r,"perGross","每笔含税金额",v["gross"]/payments);Row(r,"perVat","每笔增值税",vat);
            Row(r,"perSurcharge","每笔附加税",surcharge);Row(r,"perIncomeTax","每笔预缴个税",tax);
            Row(r,"perTaxable","每笔预扣应纳税所得额",taxable);Row(r,"perExpense","每笔预扣费用减除额",expense);
            vat*=payments;surcharge*=payments;tax*=payments;taxable*=payments;expense*=payments;
        }
        Row(r,"vat","增值税",vat); Row(r,"surcharge","附加税",surcharge);
        Row(r,"expense","预扣费用减除额",expense,"原版固定 800 元或不含增值税收入的 20%");
        Row(r,"taxable","预扣应纳税所得额",taxable); Row(r,"incomeTax","预缴个税",tax);
        Row(r,"tax","预缴税费合计",vat+surcharge+tax); Row(r,"net","预缴后到手",v["gross"]-vat-surcharge-tax);
        r.notes << QStringLiteral("此处个税为预缴额，不能代替居民个人年度综合所得汇算结果。");
    } else if (id=="labor-settlement") {
        const double paid=(v["social"]+v["fund"])*12, salary=v["salaryAnnual"];
        if(salary>0 && salary<paid) return Error(r,"salaryAnnual","全年工资不足以负担全年个人社保和公积金。");
        double taxable=0,expense=0,vat=0,surcharge=0,prepaid=0;
        GetLWBC_yjse(v["gross"],int(v["region"]),taxable,expense,vat,surcharge,prepaid);
        double deduction=60000+paid+v["special"]*12;
        double salaryTax=GetGZGS(salary-deduction), combined=GetGZGS(salary+taxable-deduction);
        Row(r,"vat","劳务增值税",vat); Row(r,"surcharge","劳务附加税",surcharge);
        Row(r,"laborPrepaid","劳务预缴个税",prepaid); Row(r,"salaryPrepaid","工资预缴个税测算",salaryTax);
        Row(r,"taxable","合并所得额（原版）",salary+taxable-deduction);
        Row(r,"incomeTax","合并个税（原版）",combined);
        Row(r,"difference","补退个税差额（正补负退）",combined-prepaid-salaryTax);
        Row(r,"tax","最终税费合计（原版）",vat+surcharge+combined);
        Row(r,"net","到手收入（原版）",salary+v["gross"]-vat-surcharge-combined-paid);
        r.notes << scenario.basis;
    } else if (id=="loan-personal" || id=="loan-corporate") {
        const bool charged=v["chargeInterest"]==1 && v["annualRate"]>0;
        v["chargeInterest"]=charged?1:0;
        double interest=charged?v["principal"]*v["annualRate"]/100/12*v["months"]:0;
        Row(r,"interest","每周期实际含税利息",interest,"实际计息时：借款本金 × 年利率 ÷ 12 × 支付周期月数");
        if(id=="loan-personal") {
            double taxable=0,expense=0,vat=0,surcharge=0,ignored=0;
            GetLWBC_yjse(interest,int(v["region"]),taxable,expense,vat,surcharge,ignored);
            double tax=(interest-vat-surcharge)*0.2;
            Row(r,"vat","增值税",vat); Row(r,"surcharge","附加税",surcharge); Row(r,"incomeTax","利息个人所得税",tax);
            Row(r,"tax","利息税费合计",vat+surcharge+tax); Row(r,"net","税后利息",interest-vat-surcharge-tax);
        } else {
            if(!charged && v["lpr"]<=0) {
                r.notes<<QStringLiteral("本次为无偿借款且尚未提供同期 LPR，视同利息及对应增值税暂不能确定。");
            } else {
            if(!charged) {
                interest=v["principal"]*v["lpr"]/100;
                Row(r,"deemedInterest","无偿借款全年视同利息（原版）",interest,"原版按本金 × 同期 LPR；不是实际收款");
            }
            double vat=interest/(1+v["vatRate"]/100)*v["vatRate"]/100;
            Row(r,"vat","利息增值税（原版）",vat); Row(r,"excludingVat","不含增值税利息",interest-vat);
            }
        }
        if(charged && v["lpr"]>0) {
            const double principal=qMax(0.0,v["principal"]-(v["capitalPaid"]==0?v["unpaidCapital"]:0));
            Row(r,"deductibleInterest","借款企业利息税前扣除额度（原版）",principal*qMin(v["annualRate"],v["lpr"])/100/12*v["months"],
                "可扣除本金 × 约定利率与同期 LPR 较低值 ÷ 12 × 周期月数");
        }
    } else if (id.startsWith("individual-")) {
        double gross=v["gross"], quarters=v["quarters"], vat=0;
        if(v["timing"]==0) { if(gross/1.01>=300000) vat=gross/1.01*0.01; }
        else if(gross/1.01>=300000*quarters) vat=(gross/1.01-300000*(quarters-1))*0.01;
        const double rates[]={0.12,0.1,0.06}; double surcharge=vat*rates[int(v["region"])]*0.5;
        double taxable=0, tax=0, cost=0;
        if(id=="individual-profit") {
            taxable=(gross-vat)*v["profitRate"]/100; tax=GetCZGTH_GS(taxable);
        } else if(id=="individual-levy") {
            taxable=gross-vat; tax=taxable*v["levyRate"]/100*0.5;
            if(taxable>2000000) tax+=(taxable-2000000)*v["levyRate"]/100*0.5;
        } else if(id=="individual-fixed") {
            double assessed=v["assessedMonthly"], exempt=v["exemptMonthly"];
            if(assessed==0 && exempt==0) return Error(r,"assessedMonthly","核定额度和免征额度请至少输入一项。");
            if(assessed==0) assessed=exempt;
            if(exempt==0) exempt=assessed;
            double months=v["timing"]==0 ? 3 : quarters*3;
            assessed*=months; exempt*=months;
            if(gross-vat>exempt) {
                taxable=(gross-vat<=assessed ? assessed : gross-vat)-exempt;
                tax=taxable*v["levyRate"]/100*0.5;
                if(taxable>2000000) tax+=(taxable-2000000)*v["levyRate"]/100*0.5;
            }
            Row(r,"assessed","期间核定额度",assessed); Row(r,"exempt","期间个税免征额度",exempt);
        } else {
            cost=v["cost"]; taxable=gross-vat-surcharge-cost;
            if(v["deduct"]==1) taxable-=(5000+v["social"]+v["fund"]+v["special"])*quarters*3;
            tax=v["individual"]==1 ? GetCZGTH_GS(taxable) : OrdinaryBusinessTax(taxable);
        }
        Row(r,"vat","增值税（原版累计模型）",vat); Row(r,"surcharge","附加税",surcharge);
        Row(r,"taxable","个税计税基数（原版）",taxable); Row(r,"incomeTax","经营所得税",tax);
        Row(r,"tax","税费合计",vat+surcharge+tax);
        Row(r,"balance","税费及实际输入成本后余额",gross-vat-surcharge-tax-cost,"未扣未输入的实际成本及个人社保、公积金支出");
        if(id=="individual-profit" || id=="individual-levy")
            r.notes << QStringLiteral("原版计算基数仅减增值税，未减附加税；余额未减实际经营成本。");
    } else if (id=="business-income") {
        double ordinary=OrdinaryBusinessTax(v["taxable"]);
        double tax=v["individual"]==1 ? GetCZGTH_GS(v["taxable"]) : ordinary;
        Row(r,"taxable","应纳税所得额",qMax(0.0,v["taxable"])); Row(r,"ordinary","减免前经营所得税",ordinary);
        Row(r,"relief","本项减免税额",ordinary-tax); Row(r,"tax","应纳经营所得税",tax);
    } else if (id=="corporate-income") {
        if(v["incomeRate"]==5 && v["taxable"]>3000000) return Error(r,"taxable","年度应纳税所得额超过 300 万元，不能采用小型微利企业口径。");
        const double tax=qMax(0.0,v["taxable"])*v["incomeRate"]/100;
        Row(r,"tax","企业所得税",tax,"正的应纳税所得额 × 所选有效税率");
        Row(r,"balance","所得额减税后余额",v["taxable"]-tax,"不是会计净利润或股东可分配利润");
    } else if (id=="vehicle-rental") {
        if(v["agreement"]==0) {
            if(v["employee"]==1) {
                if(v["salary"]<=0) return Error(r,"salary","请填写内部员工在本公司的月工资。");
                const double deduction=(5000+v["social"]+v["fund"]+v["special"])*12;
                const double before=GetGZGS(v["salary"]*12-deduction),after=GetGZGS((v["salary"]+v["rent"])*12-deduction);
                Row(r,"beforeTax","原工资全年个税",before); Row(r,"afterTax","并入租金后全年个税",after);
                Row(r,"tax","租金并入工资增加的全年个税",after-before);
                Row(r,"net","全年租金到手",v["rent"]*12-(after-before));
                Row(r,"burden","租金增量税负率",v["rent"]>0?(after-before)/(v["rent"]*12)*100:0,"增加的年个税 ÷ 全年租金",true);
            } else r.conclusion=QStringLiteral("原版要求外部车主先补签租车协议，再按租赁所得测算。");
        } else {
        double gross=v["rent"]*v["months"], taxable=0,expense=0,vat=0,surcharge=0,ignored=0;
        GetLWBC_yjse(gross,int(v["region"]),taxable,expense,vat,surcharge,ignored);
        double stamp=(gross-vat)*0.001/2;
        double income=(gross-vat<4000 || qFuzzyCompare(gross-vat,4000.0)) ?
            (gross-vat-surcharge-stamp-800)*0.2 : (gross-vat-surcharge-stamp)*0.8*0.2;
        income=qMax(0.0,income);
        Row(r,"gross","每期含税租金",gross); Row(r,"vat","增值税",vat); Row(r,"surcharge","附加税",surcharge);
        Row(r,"stamp","印花税（原版）",stamp); Row(r,"incomeTax","财产租赁个税",income);
        Row(r,"tax","税费合计",vat+surcharge+stamp+income); Row(r,"net","每期到手租金",gross-vat-surcharge-stamp-income);
        }
    } else if (id=="property-rental") {
        double rent=v["rent"], months=v["months"], gross=rent*months;
        // These were double members on the original dialog. Preserve their
        // 64-bit storage boundaries on the 32-bit x87 build.
        volatile double vat=0,surcharge=0,property=0,stamp=0,income=0;
        const bool home=v["residential"]==1, landlord=v["landlordPays"]==1, assessed=v["assessed"]==1;
        const bool receipt=v["receipt"]==1 && rent<1010;
        const double propertyRate=home ? 0.04 : 0.12, incomeRate=home ? 0.1 : 0.2;
        const double cityRates[]={0.07,0.05,0.01}, allRates[]={0.12,0.1,0.06}; int region=int(v["region"]);
        if(receipt) {
            gross=rent; property=rent*propertyRate/2;
            if(rent>800) income=qMax(0.0,(rent-800-property)*incomeRate);
            r.notes << QStringLiteral("本结果按一个月列示，沿用原版收据模式；支付周期及税费承担选项不参与该分支。");
        } else {
            if(assessed && v["levyRate"]<=0) return Error(r,"levyRate","核定征收时请填写实际适用的正税率。");
            double basis=landlord ? rent*months : 1, actual=0;
            // Keep literal divisors: x87's extended precision for (1 + rate)
            // changes the original 100,000-yuan branch at net rent 90,111.70.
            if(v["ordinaryInvoice"]==0 || rent>100000) {
                if(home) vat=basis/1.015*0.015;
                else vat=basis/1.03*0.03;
            }
            surcharge=vat*(basis-vat<=100000 ? cityRates[region] : allRates[region])/2;
            property=(basis-vat)*propertyRate/2;
            if(!home) stamp=(basis-vat)*0.001/2;
            auto recalculate=[&]() {
                if(home) vat=1.0/1.015*0.015;
                else vat=1.0/1.03*0.03;
                surcharge=vat*allRates[region]/2;
                property=(1-vat)*propertyRate/2;
                if(!home) stamp=(1-vat)*0.001/2;
                if(assessed) income=(1-vat)*v["levyRate"]/100;
            };
            if(assessed) {
                income=(basis-vat)*v["levyRate"]/100;
                if(!landlord) {
                    double remaining=basis-vat-surcharge-property-stamp-income;
                    if(remaining<=0) return Error(r,"levyRate","此税率组合无法倒算出正的含税租金。");
                    actual=rent*months/remaining;
                    if(actual*(1-vat)>100000) {
                        recalculate(); remaining=basis-vat-surcharge-property-stamp-income;
                        if(remaining<=0) return Error(r,"levyRate","此税率组合无法倒算出正的含税租金。");
                        actual=rent*months/remaining;
                    }
                    vat*=actual; surcharge*=actual; property*=actual; stamp*=actual; income*=actual;
                }
            } else if(!landlord) {
                double remaining=basis-vat-surcharge-property-stamp;
                actual=(rent*months-800*incomeRate)/((1-incomeRate)*remaining);
                if(actual-vat*actual<=800) actual=rent*months/remaining;
                if(actual-vat*actual<4000 || qFuzzyCompare(actual-vat*actual,4000.0)) {
                    vat*=actual; surcharge*=actual; property*=actual; stamp*=actual;
                    income=(actual-vat-surcharge-property-stamp-800)*incomeRate;
                } else {
                    actual=rent*months/((1-0.8*incomeRate)*remaining);
                    if(actual*(1-vat)>100000) { recalculate(); remaining=basis-vat-surcharge-property-stamp;
                        actual=rent*months/((1-0.8*incomeRate)*remaining); }
                    vat*=actual; surcharge*=actual; property*=actual; stamp*=actual;
                    income=(actual-vat-surcharge-property-stamp)*0.8*incomeRate;
                }
            } else {
                income=(basis-vat<4000 || qFuzzyCompare(basis-vat,4000.0)) ?
                    (basis-vat-surcharge-property-stamp-800)*incomeRate : (basis-vat-surcharge-property-stamp)*0.8*incomeRate;
            }
            if(income<0) income=0;
            if(!landlord) gross=actual;
        }
        double total=vat+surcharge+property+stamp+income;
        Row(r,"gross","本次含税租金（原版）",gross); Row(r,"vat","增值税",vat); Row(r,"surcharge","附加税",surcharge);
        Row(r,"property","房产税",property); Row(r,"stamp","印花税",stamp); Row(r,"incomeTax","个人所得税",income);
        Row(r,"tax","税费合计",total); Row(r,"net","房东税后租金",gross-total);
    } else if (id=="vehicle-purchase" || id=="vehicle-sale") {
        double gross=v["gross"], vat=0, surcharge=0, income=0;
        const double rates[]={0.12,0.1,0.06};
        if(id=="vehicle-purchase") {
            if(v["general"]==1 && v["newCar"]==1 && v["specialInvoice"]==1) {
                vat=gross/1.13*0.13;
                surcharge=vat*rates[int(v["region"])]*(v["incomeRate"]==5 ? 0.5 : 1);
            }
            double basis=gross-vat, deduction=basis;
            if(basis>5000000) {
                if(v["years"]!=std::floor(v["years"])) return Error(r,"years","折旧年限请填写整数。");
                if(v["residual"]>=basis) return Error(r,"residual","预计残值必须低于扣除可抵进项税后的购车价格。");
                deduction=(basis-v["residual"])/v["years"];
            }
            income=deduction*v["incomeRate"]/100;
            Row(r,"credit","可抵进项税额（原版）",vat); Row(r,"surchargeReduction","附加税影响测算",surcharge);
            Row(r,"basis","购车计税基础",basis); Row(r,"deduction","本次所得税扣除基数",deduction);
            Row(r,"incomeReduction","所得税影响测算",income);
            Row(r,"annualVehicleCosts","全年养车报销费用",v["annualVehicleCosts"],"费用入账金额，本身不等于节省的税额");
            Row(r,"totalTaxReduction","原三项抵税影响合计",vat+surcharge+income);
            Row(r,"legacyCombinedBenefit","原版整体抵汇总（含报销费用）",vat+surcharge+income+v["annualVehicleCosts"],"保留原版相加方式；该值混合抵税测算与费用报销，不是税额合计");
            if(gross>0) Row(r,"legacyDiscount","原版剩余支出比例（%）",(gross-vat-surcharge-income-v["annualVehicleCosts"])/gross*100,"原版折扣表达对应的比例",true);
            r.conclusion=basis>5000000 ? QStringLiteral("按年折旧口径，所得税影响为每年测算值") : QStringLiteral("原版采用一次性税前扣除口径");
        } else {
            bool general=v["general"]==1;
            if(general) vat=v["credited"]==1 ? gross/1.13*0.13 : gross/1.03*0.02;
            else if(v["invoiceType"]==0) vat=gross/1.03*0.02;
            else if(v["invoiceType"]==2) vat=gross/1.03*0.03;
            else vat=gross/1.01*0.01;
            surcharge=vat*rates[int(v["region"])]*(!general || v["incomeRate"]==5 ? 0.5 : 1);
            income=qMax(0.0,gross-vat-v["residual"])*v["incomeRate"]/100;
            Row(r,"vat","增值税（原版）",vat); Row(r,"surcharge","附加税",surcharge);
            Row(r,"incomeTax","所得税影响测算",income); Row(r,"tax","税费合计（原版）",vat+surcharge+income);
            if(!general && (v["invoiceType"]==0 || v["invoiceType"]==1) && gross-vat<=300000)
                r.notes << QStringLiteral("原版提示此普票情形可能享受季度免税，但其计算值没有减免；请结合季度全部销售额核实。");
        }
    } else if (id=="dividend") {
        Row(r,"tax","分红个人所得税",v["gross"]*0.2,"税前分红 × 20%");
        Row(r,"net","税后分红",v["gross"]*0.8);
    } else if (id=="vat-cost" || id=="vat-sales" || id=="vat-credit" || id=="income-cost") {
        const double output=v["outputRate"]/100, burden=v["burden"]/100;
        if (id!="income-cost" && burden>=output) return Error(r,"burden","目标增值税税负率必须小于销项增值税税率。");
        if (id=="income-cost" && v["burden"]>v["incomeRate"]) return Error(r,"burden","目标所得税税负率不能高于所选所得税有效税率。");
        if (id=="vat-cost") {
            double sales=v["gross"]/(1+output), credit=sales*(output-burden);
            Row(r,"sales","不含税销售额",sales); Row(r,"outputVat","销项税额",sales*output);
            Row(r,"credit","对应进项税额",credit); Row(r,"vat","对应应纳增值税",sales*burden);
            Row(r,"cost","对应含税成本",credit*(1+v["inputRate"]/100)/(v["inputRate"]/100));
        } else if (id=="income-cost") {
            double sales=v["gross"]/(1+output), cost=sales*(1-v["burden"]/v["incomeRate"]);
            Row(r,"sales","不含税销售额",sales); Row(r,"costExcludingVat","对应不含税成本费用",cost);
            Row(r,"cost","对应含税成本费用",cost*(1+v["inputRate"]/100));
            Row(r,"tax","对应所得税",sales*burden);
        } else if (id=="vat-sales") {
            double sales=v["credit"]/(output-burden);
            Row(r,"sales","对应不含税销售额",sales,"进项税额 ÷（销项税率 − 税负率）");
            Row(r,"gross","对应价税合计",sales*(1+output)); Row(r,"vat","对应增值税",sales*burden);
        } else {
            Row(r,"credit","对应进项税额",v["sales"]*(output-burden)); Row(r,"vat","对应增值税",v["sales"]*burden);
        }
    } else if (id=="invoice-general" || id=="invoice-small") {
        const bool small=id=="invoice-small", micro=v["incomeRate"]==5;
        const double gross=v["gross"], cost=v["cost"], expenses=v["expenses"];
        if (small && gross>5000000) return Error(r,"gross","小规模开票测算的含税金额上限为 500 万元，请核实纳税人身份并选择相应的开票模型。");
        double vat=0, output=0, input=0;
        if(small) {
            int type=int(v["invoiceType"]);
            if (type==2) vat=gross/1.03*0.03;
            else if(type!=0 || gross/1.01>=300000) vat=gross/1.01*0.01;
        } else {
            output=gross/(1+v["outputRate"]/100)*v["outputRate"]/100;
            const double rates[]={0.13,0.09,0.06,0.03,0.01}; int type=int(v["inputType"]);
            if(type<5) input=cost/(1+rates[type])*rates[type];
            else if(type==6) input=cost*0.09;
            else if(type==7) input=cost/1.03*0.09;
            vat=output-input;
        }
        const double rates[]={0.12,0.1,0.06};
        double surcharge=qMax(0.0,vat)*rates[int(v["region"])]*(small||micro ? 0.5 : 1);
        double stamp=(gross+cost)*0.0003*(small||micro ? 0.5 : 1);
        double taxable=small ? gross-vat-surcharge-stamp-cost-expenses : gross-output-surcharge-stamp-(cost-input)-expenses;
        if(micro && taxable>3000000) return Error(r,"incomeRate","本笔测算所得额已超过 300 万元，请核实小型微利企业条件并重新选择企业口径。");
        double income=qMax(0.0,taxable)*v["incomeRate"]/100;
        double dividend=qMax(0.0,taxable-income)*0.2;
        double total=vat+surcharge+stamp+income+dividend;
        if(!small) { Row(r,"outputVat","销项税额",output); Row(r,"credit","进项税额",input); }
        Row(r,"vat","增值税净额（原版）",vat,"销项减进项；负数为进项超过销项的差额");
        Row(r,"surcharge","附加税",surcharge); Row(r,"stamp","印花税（原版含税基数）",stamp);
        Row(r,"taxable","测算应纳税所得额",taxable); Row(r,"incomeTax","企业所得税",income);
        Row(r,"dividendTax","全部分红的个人所得税",dividend);
        Row(r,"tax","税额净差合计（原版）",total);
        Row(r,"net","扣税及成本后余额（原版）",gross-total-cost-expenses);
        if(vat<0) r.notes << QStringLiteral("原版把负的增值税差额计入合计和到手金额；此差额不代表当期现金退税，上述余额不能直接作为可支付现金。");
        if(small && v["invoiceType"]==0) r.notes << QStringLiteral("季度其他销售额须通过发票口径选项反映；本场景仅使用输入金额进行原版边界判断。");
    } else if (id=="affiliation") {
        double sales=v["gross"]/(1+v["outputRate"]/100), output=sales*v["outputRate"]/100;
        double fee=v["gross"]*v["feeRate"]/100, vat=sales*v["burden"]/100;
        double surcharge=vat*0.12, income=sales*v["incomeBurden"]/100, stamp=sales*0.0003*2;
        double deduction=fee+vat+surcharge+income+stamp+v["other"], credit=output-vat;
        double profit=income/0.25, cost=sales-profit-surcharge-stamp;
        Row(r,"sales","不含税合同金额",sales); Row(r,"outputVat","销项税额",output);
        Row(r,"fee","合同管理费",fee); Row(r,"vat","增值税",vat); Row(r,"surcharge","附加税",surcharge);
        Row(r,"incomeTax","所得税",income); Row(r,"stamp","印花税",stamp);
        Row(r,"deduction","合计扣款",deduction); Row(r,"credit","对应进项税额",credit);
        Row(r,"profit","倒算利润",profit); Row(r,"costExcludingVat","不含税成本",cost);
        Row(r,"cost","含税成本",cost+credit); Row(r,"net","合同扣款后余款",v["gross"]-deduction);
        Row(r,"difference","余款与含税成本差额",v["gross"]-deduction-cost-credit);
        if(v["gross"]>0) {
            Row(r,"feeRatio","合计扣款占合同含税价（%）",deduction/v["gross"]*100,"合计扣款 ÷ 合同含税金额",true);
            Row(r,"creditRatio","进项税占合同含税价（%）",credit/v["gross"]*100,"进项税 ÷ 合同含税金额",true);
            Row(r,"costRatio","含税成本占合同含税价（%）",(cost+credit)/v["gross"]*100,"含税成本 ÷ 合同含税金额",true);
        }
    } else return Error(r,"", "此场景尚未接入计算。");
    for(const SmartTaxRow& row : r.rows)
        if(!std::isfinite(row.value)) return Error(r,"", "计算结果超出数值范围，请检查输入。");
    r.ok=true;
    SmartTaxRestoration::AddDetails(id,v,r);
    if(r.conclusion.isEmpty()) r.conclusion=QStringLiteral("计算完成");
    return r;
}

int SmartTaxEngine::RecordLimit(const QString& scenarioId)
{
    if(scenarioId=="batch-planning")return 200;
    if(scenarioId=="monthly-payroll")return 12;
    if(scenarioId=="people-planning")return 5;
    return 100;
}
