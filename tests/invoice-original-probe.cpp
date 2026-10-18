#include "historicalinvoicesource.h"
#include "historicalhtmlrenderer.h"
#include "historicalinvoicerenderer.h"
#include "businessworkbookreader.h"
#include <QApplication>
#include <QFile>
#include <QDir>
#include <QDebug>
static bool Read(const QString& path,std::vector<JXX_FP_INFO>& rows) {
    auto reader=CreateDefaultFinancialWorkbookReader();FinancialWorkbook workbook;QString error;
    if(!reader->Read(path,workbook,error))return false;
    auto* sheet=workbook.SheetAt(0);
    for(int row=1;row<sheet->lastRow();++row){
        JXX_FP_INFO v;
        QString* fields[]={&v.strFPDM,&v.strFPHM,&v.strSDHM,&v.strXFSBH,&v.strXFMC,&v.strGFSBH,&v.strGFMC,&v.strKPRQ,&v.strSSFLBM,&v.strTDYWLX,&v.strSPMC,&v.strGGXH,&v.strDW,&v.strCount,&v.strDJ,&v.strJE,&v.strSL,&v.strSE,&v.strJSHJ,&v.strFPLY,&v.strFPPZ,&v.strFPZT,&v.strZSFP,&v.strFXDJ,&v.strKPR,&v.strBZ};
        for(int col=0;col<26;++col)*fields[col]=sheet->readText(row,col+1).trimmed();
        if(!v.strFPHM.isEmpty()||!v.strSDHM.isEmpty())rows.push_back(v);
    }
    return true;
}
int main(int argc,char**argv){
    QApplication app(argc,argv);if(argc!=4 && argc!=5)return 2;
    std::vector<JXX_FP_INFO> purchase,sales;QString spec,templ,html,error;
    if(!Read(QString::fromLocal8Bit(argv[1]),purchase)||!Read(QString::fromLocal8Bit(argv[2]),sales))return 3;
    const ENUM_CWTJ_HY industry=argc==5 && QString::fromLocal8Bit(argv[4])=="software-internet" ? ehy_RJ_HLW : ehy_ZZY;
    if(!HistoricalInvoiceSource::GenerateReport(sales,purchase,industry,spec,templ,error))return 4;
    const QDir out(QString::fromLocal8Bit(argv[3]));QDir().mkpath(out.path());
    for(const auto pair : {qMakePair(QString("spec.txt"),spec),qMakePair(QString("template.txt"),templ)}){QFile f(out.filePath(pair.first));f.open(QIODevice::WriteOnly);f.write(pair.second.toUtf8());}
    if(!HistoricalInvoiceRenderer::BuildSpecification(spec,templ,html,error)){qCritical()<<error;return 5;}
    QFile f(out.filePath("original.html"));f.open(QIODevice::WriteOnly);f.write(html.toUtf8());
    qInfo("PASS: original invoice source -> existing offline renderer; purchases=%d sales=%d",int(purchase.size()),int(sales.size()));
    return 0;
}
