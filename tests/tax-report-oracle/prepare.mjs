import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';

const root=path.resolve(import.meta.dirname,'../..');
const archive=path.resolve(process.argv[2]||'');
const out=path.resolve(process.argv[3]||path.join(root,'build/tax-paired'));
const hashes={
 'cwtjdcsw.cpp':'2f92fb8888cf457cc895a2d374f2db0d259d599b37189deae3c0f58258b46591',
 'cwtjdcsw.h':'f7ad3f97581cc357c6d73973ee26d34ca61c5169c8cde95e3a4c606b40403dcf'
};
if(!process.argv[2])throw Error('Pass the directory containing the supplied archived cwtjdcsw.cpp/.h');
for(const [file,expected] of Object.entries(hashes)){
 const actual=crypto.createHash('sha256').update(fs.readFileSync(path.join(archive,file))).digest('hex');
 if(actual!==expected)throw Error('Unapproved archive hash: '+file);
}
fs.mkdirSync(out,{recursive:true});
const read=file=>fs.readFileSync(file,'utf8').replaceAll('\r\n','\n');
const save=(name,text)=>{const file=path.join(out,name);if(!fs.existsSync(file)||fs.readFileSync(file,'utf8')!==text)fs.writeFileSync(file,text);};
const clock='std::chrono::system_clock::now().time_since_epoch().count()';
const header=read(path.join(archive,'cwtjdcsw.h')).replaceAll('CWTJ_DC_SW','ArchivedTaxSource').replaceAll('CWTJDCSW_H','ARCHIVEDTAXSOURCE_H');
save('archivedtaxsource.h',header);
let archived=read(path.join(archive,'cwtjdcsw.cpp'))
 .replaceAll('CWTJ_DC_SW','ArchivedTaxSource').replace('"cwtjdcsw.h"','"archivedtaxsource.h"')
 .replace('"func.h"','"analysishelpers.h"');
// Select the ordinary-account section shuffle. The privileged account ID is
// neither part of the fixture nor copied into the generated source.
archived=archived.replace(/extern QString g_strUserNo;[^\n]*/,'').replace(/if\s*\(g_strUserNo\s*!=\s*"[^"]*"\)/g,'if (true)');
if(archived.includes('g_strUserNo'))throw Error('Unrecognized account-dependent source boundary');
// Independently transcribed from func.cpp::GetCutZeroDouble. Do not derive this
// reference formatting helper from the candidate tax source.
const helper=`using LegacyAnalysisHelpers::CutDoubleStringTailZero;
static QString GetCutZeroDouble(double value) {
 QString text; text.sprintf("%.2f",value); CutDoubleStringTailZero(text);
 return text=="-0"?QStringLiteral("0"):text;
}
`;
archived=archived.replace('#include "swtjzb.h"','#include "swtjzb.h"\n'+helper);
save('archivedtaxsource.cpp','unsigned OracleSeed();\n'+archived.replaceAll(clock,'OracleSeed()'));
const native=read(path.join(root,'app/historicaltaxsource.cpp')).replaceAll(clock,'OracleSeed()');
const returnBoundary=native.indexOf('    return true;');
if(returnBoundary<0)throw Error('Missing native source capture boundary');
save('controlled-native.cpp','#include <QString>\nunsigned OracleSeed();\nvoid OracleCapture(const QString&,const QString&);\n'
 +native.slice(0,returnBoundary)+'    OracleCapture(strPyPath,strHtmlPath);\n'+native.slice(returnBoundary));
for(const [file,cls] of [['cwtjbase.cpp','CWTJ_Base'],['cwtjms.cpp','CWTJ_MS'],['cwtjzb.cpp','CWTJ_ZB'],['swtjzb.cpp','SWTJ_ZB']]){
 const source=read(path.join(root,file)),start=source.indexOf('int '+cls+'::GetRandomInt(int nMax)'),end=source.indexOf('\n}',start)+2;
 if(start<0||end<2)throw Error('Missing random boundary: '+file);
 let controlled='int OracleInt(int);\n'+source.slice(0,start)+'int '+cls+'::GetRandomInt(int nMax) { return OracleInt(nMax); }'+source.slice(end);
 if(file==='swtjzb.cpp') {
  // Observe actual rule branches in the test copy; do not force findings.
  controlled='void OracleEnum(int);\n'+controlled.replace(/(vec(?:SFLZB|SRCBFY)_FX\.push_back\((eswfx_\w+)\);)/g,'$1 OracleEnum($2);');
 }
 save('controlled-'+file,controlled);
}
save('main.cpp',read(path.join(import.meta.dirname,'paired.cpp')));
const relative=path.relative(out,root).replaceAll('\\','/');
save('tax-paired.pro',`QT += core gui widgets
TEMPLATE = app
TARGET = tax-paired
CONFIG += console c++11
INCLUDEPATH += "${relative}" "${relative}/app"
SOURCES += main.cpp archivedtaxsource.cpp controlled-native.cpp controlled-cwtjbase.cpp controlled-cwtjms.cpp controlled-cwtjzb.cpp controlled-swtjzb.cpp "${relative}/analysishelpers.cpp" "${relative}/app/historicalchartcompiler.cpp" "${relative}/app/historicalhtmlrenderer.cpp" "${relative}/app/historicaltaxrenderer.cpp"
RESOURCES += "${relative}/app/historical-report-resources.qrc"
win32-g++ { QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8 }
`);
save('source-manifest.json',JSON.stringify({issue:13,archiveHashes:hashes,cases:240,scenarios:['positive','negative-income','zero-revenue','annual-negative-balances','equivalent-wan-yuan'],seeds:8,themes:6,randomControl:'test copies only'},null,2));
console.log('Prepared 240 same-input/parameter/theme/random-choice archive comparisons.');
