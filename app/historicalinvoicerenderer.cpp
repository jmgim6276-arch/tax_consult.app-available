#include "historicalinvoicerenderer.h"
#include "historicalinvoicesource.h"
#include "historicalhtmlrenderer.h"
#include <QRegularExpression>
#include "invoicereportrenderer.h"
#include <QSaveFile>
#include <QDir>
namespace {
bool WriteOriginalHtml(const QString& path,const QString& html,QString& error) {
    QSaveFile file(path);
    if(!file.open(QIODevice::WriteOnly) || file.write(html.toUtf8())<0 || !file.commit()) {
        error=QStringLiteral("无法保存原版进销项报告");return false;
    }
    return true;
}

std::vector<JXX_FP_INFO> OriginalRecords(const QVector<InvoiceRecord>& records) {
    std::vector<JXX_FP_INFO> result;
    for(const InvoiceRecord& r:records) {
        JXX_FP_INFO v;
        v.strFPDM=r.invoiceCode;v.strFPHM=r.invoiceNumber;v.strSDHM=r.digitalNumber;
        v.strXFSBH=r.sellerTaxId;v.strXFMC=r.sellerName;v.strGFSBH=r.buyerTaxId;v.strGFMC=r.buyerName;
        v.strKPRQ=r.issueDate;v.strSSFLBM=r.taxClassCode;v.strTDYWLX=r.businessType;
        v.strSPMC=r.productName;v.strGGXH=r.specification;v.strDW=r.unit;
        v.strCount=r.rawQuantity;v.strDJ=r.rawUnitPrice;v.strSL=r.rawTaxRate;
        v.strJE=QString::number(r.amount,'g',17);v.strSE=QString::number(r.taxAmount,'g',17);
        v.strJSHJ=QString::number(r.totalAmount,'g',17);
        v.strFPLY=r.source;v.strFPPZ=r.invoiceType;v.strFPZT=r.status;
        v.strZSFP=r.positive;v.strFXDJ=r.riskLevel;v.strKPR=r.issuer;v.strBZ=r.remarks;
        result.push_back(v);
    }
    return result;
}
}
bool HistoricalInvoiceRenderer::BuildSpecification(QString spec,const QString& templ,QString& html,QString& error) {
    // The original invoice source repeats a scalar for each month. Expand just
    // these two known expressions; retain the shared chart parser unchanged.
    const auto months=QRegularExpression(QStringLiteral("sfl_categories\\s*=\\s*\\[([^\\]]*)\\]")).match(spec);
    for(const QString& name:{QString("UPPER_LIMIT"),QString("LOWER_LIMIT")}) {
        const QString expression=QStringLiteral("[%1] * len(sfl_categories)").arg(name);
        if(!spec.contains(expression))continue;
        if(!months.hasMatch()){error=QStringLiteral("原票据税负图月份定义缺失");return false;}
        const QString values=months.captured(1).trimmed();
        const int count=values.isEmpty()?0:values.count(',')+1;
        QStringList repeated;for(int i=0;i<count;++i)repeated<<name;
        spec.replace(expression,"["+repeated.join(",")+"]");
    }
    spec.replace(QRegularExpression(QStringLiteral("(^|\\n)([ \\t]*)grid_sfl\\.add\\(")),QStringLiteral("\\1\\2grid_sfl = grid_sfl.add("));
    return HistoricalHtmlRenderer::Build(spec,templ,etheme_lively,html,error);
}
bool HistoricalInvoiceRenderer::Build(const InvoiceAnalysisResult& result,ENUM_CWTJ_HY industry,QString& html,QString& error) {
    auto purchase=OriginalRecords(result.purchaseRecords),sales=OriginalRecords(result.salesRecords);
    QString spec,templ;
    if(purchase.empty()&&sales.empty()){error=QStringLiteral("没有可分析的发票记录");return false;}
    return HistoricalInvoiceSource::GenerateReport(sales,purchase,industry,spec,templ,error)
        && BuildSpecification(spec,templ,html,error);
}

bool InvoiceReportRenderer::RenderOriginal(const InvoiceAnalysisResult& result,ENUM_CWTJ_HY industry,
                                         QString& outputDirectory,QString& errorMessage,const QString& outputRoot)
{
    outputDirectory.clear();
    QString html;
    if(!HistoricalInvoiceRenderer::Build(result,industry,html,errorMessage))return false;
    QString runDirectory;
    if(!Render(result,runDirectory,errorMessage,outputRoot))return false;
    if(!HistoricalHtmlRenderer::WriteAssets(runDirectory,errorMessage)
            || !WriteOriginalHtml(QDir(runDirectory).filePath(QStringLiteral("发票分析报告.html")),html,errorMessage))
    {
        QDir(runDirectory).removeRecursively();
        return false;
    }
    outputDirectory=runDirectory;
    return true;
}
