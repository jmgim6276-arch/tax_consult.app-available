"""Preserve supplied files and prepare an isolated, original-source oracle.

No account/library implementations are replaced: the empty headers below are
unused includes. Only the oracle's output path is redirected into its own folder.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
HASHES = {
    'cwtjgq.h': '506fc6db48114ae41aafb0df847a9a4bceb8578e96efa423da7b3aa6a080d915',
    'cwtjgq.cpp': '3d50a1c0d82217ea89342c62d2bd114dbe7c803f38025f1dfa08b37ad4d2a52e',
    'cwtjzx.h': 'f12d4c5354ba6de2655b0e93d208c7409e15c66a1ca208c5d51c280195fbe430',
    'cwtjzx.cpp': '37972976ecb6003c92c0afe61d860e1999544de93aed02c4b3c1b1b096129018',
}

def function(text, name):
    match = re.search(r'^(?:QString|void|int|double|bool|vector<QString>) +' + re.escape(name) + r'\s*\(', text, re.M)
    assert match, name
    start = text.index('{', match.start())
    depth = 0
    for token in re.finditer(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|//[^\n]*|/\*[\s\S]*?\*/|[{}]', text[start:]):
        if token[0] == '{': depth += 1
        elif token[0] == '}':
            depth -= 1
            if depth == 0: return text[match.start():start+token.end()]
    raise ValueError(name)

def write(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding='utf-8', newline='\n')

def prepare(source, output):
    original = output / 'original'
    oracle = output / 'oracle'
    original.mkdir(parents=True, exist_ok=True)
    oracle.mkdir(parents=True, exist_ok=True)
    for name, digest in HASHES.items():
        data = (source/name).read_bytes()
        assert hashlib.sha256(data).hexdigest() == digest, name + ' source changed'
        for folder in [original, oracle]: (folder/name).write_bytes(data)
    write(output/'source-manifest.json', json.dumps(HASHES, indent=2))
    # The original base and broad utility archive were already supplied locally.
    base_bytes=(source/'cwtjbase.cpp').read_bytes()
    utility_bytes=(ROOT/'build/tax-calculation-inspection-20260908/source/func.cpp').read_bytes()
    assert hashlib.sha256(base_bytes).hexdigest()=='764d850ff3615277de629c165a4684cec24204961c508ca0ec1df66b36b15f28'
    assert hashlib.sha256(utility_bytes).hexdigest()=='392a2d8db994e2be7e308ebb7d4c041a569e39d130267a90d3acfb03662e140e'
    base=base_bytes.decode('utf-8-sig').replace('\r\n','\n')
    utility=utility_bytes.decode('utf-8-sig').replace('\r\n','\n')
    names = ['GetCutZeroDouble', 'CutDoubleStringTailZero', 'transformDouble14int',
             'transformNumber1dot1', 'findMinNumberWithSameDigits', 'findNumberWithSameFirstDigit']
    helpers = '\n\n'.join(function(utility, n) for n in names)
    decls = '\n'.join(function(utility, n).split('{', 1)[0].strip() + ';' for n in names)
    decls = decls.replace('/*=1.1*/', '=1.1').replace('/*=1*/', '=1')
    write(oracle/'func.h', '#pragma once\n#include <QString>\n' + decls)
    write(oracle/'helpers.cpp', '#include "func.h"\n#include <cmath>\n' + helpers)
    base_names = ['GetBFB', 'GetLocaleDouble', 'GetGQHtml', 'GetZXHtml', 'GetZXTableHtml',
                  'GetRandom10ColorStr', 'GetRandom11ColorStr', 'GetRandomInt']
    bodies = [function(base, 'CWTJ_Base::'+n) for n in base_names]
    declarations = '\n'.join('static ' + b.split('{',1)[0].strip().replace('CWTJ_Base::','') + ';' for b in bodies)
    enums = (ROOT/'cwtjbase.h').read_text(encoding='utf8')
    enums = enums[enums.index('enum ENUM_CWBB_QYLX'):enums.index('enum ENUM_Report_Theme')]
    write(oracle/'cwtjbase.h', '#pragma once\n#include <QStringList>\n#include <QDateTime>\n#include <vector>\n#include <set>\nusing namespace std;\n' + enums + '\nclass CWTJ_Base { public:\n' + declarations + '\nstatic void GetFilePath(QString,QString&,int=0);\n};\n')
    write(oracle/'base.cpp', '#include "cwtjbase.h"\n#include "func.h"\n#include <QLocale>\n#include <QCoreApplication>\n#include <random>\n#include <chrono>\n' + '\n\n'.join(bodies) + '\nvoid CWTJ_Base::GetFilePath(QString n,QString& p,int) { p=QCoreApplication::applicationDirPath()+"/"+n+".py"; }\n')
    tls = (ROOT/'tlsset.h').read_text(encoding='utf8')
    begin = tls.index('enum ENUM_GD_TYPE')
    end = tls.index('}COLLIDES_IMAGE_INFO;', begin)+len('}COLLIDES_IMAGE_INFO;')
    types = tls[begin:end]
    write(oracle/'tlsset.h', '#pragma once\n#include <QPointF>\n' + types)
    for n in ['cwtjms.h', 'cwtjzb.h']: write(oracle/n, '// Unused original include; no declared or called symbols.\n')
    return original, helpers, decls, types

def adapt(original, helpers, declarations, types):
    app = ROOT/'app'
    write(app/'historicalsmarttaxsupport.h', '#ifndef HISTORICALSMARTTAXSUPPORT_H\n#define HISTORICALSMARTTAXSUPPORT_H\n#include <QString>\n#include <QPointF>\nnamespace HistoricalSmartTaxSupport {\n' + types + '\n' + declarations + '\n}\n#endif\n')
    write(app/'historicalsmarttaxsupport.cpp', '// Extracted original func.cpp helpers; no business algorithm changes.\n#include "historicalsmarttaxsupport.h"\n#include <cmath>\nnamespace HistoricalSmartTaxSupport {\n' + helpers + '\n}\n')
    for old, new, cls in [('cwtjgq','historicalequitysource','HistoricalEquitySource'), ('cwtjzx','historicalclosuresource','HistoricalClosureSource')]:
        oldcls = 'CWTJ_GQ' if old=='cwtjgq' else 'CWTJ_ZX'
        header=(original/(old+'.h')).read_text(encoding='utf8')
        header=header.replace(old.upper(),new.upper()).replace(oldcls,cls)
        header=header.replace('#include "tlsset.h"', '#include "historicalsmarttaxsupport.h"\nusing namespace HistoricalSmartTaxSupport;')
        # Disabled drafts after the include guard are evidence, not build inputs.
        if '\n#if 0' in header: header=header[:header.index('\n#if 0')]
        write(app/(new+'.h'), header)
        source=(original/(old+'.cpp')).read_text(encoding='utf8')
        source=source.replace(old+'.h',new+'.h').replace(oldcls,cls)
        source=source.replace('#include "cwtjms.h"\n','').replace('#include "cwtjzb.h"\n','')
        source=source.replace('#include "func.h"', '#include "historicalsmarttaxsupport.h"\nusing namespace HistoricalSmartTaxSupport;')
        start=source.index('    vector<QString> vecLastContent, vecAllChart, vecAllScript;')
        end=source.index('    vecAllLine.push_back("<!DOCTYPE html>");', start)
        source=source[:start]+'    vector<QString> vecAllChart, vecAllScript, vecAllLine;\n'+source[end:]
        start=source.index('    for (QString str : vecAllChart)')
        end=source.index('\n}\n',start)
        source=source[:start]+'''    // Return notation and template by value; never write or execute Python.
    vecAllLine.push_back("    </div>");
    for (const QString& str : vecAllScript) vecAllLine.push_back(str);
    vecAllLine.push_back("</body>");
    vecAllLine.push_back("</html>");
    QStringList charts, lines;
    for (const QString& str : vecAllChart) charts << str;
    for (const QString& str : vecAllLine) lines << str;
    strPyPath=charts.join("\\n");
    strHtmlPath=lines.join("\\n");
    return true;'''+source[end:]
        write(app/(new+'.cpp'), '// Adapted from supplied '+old+'.cpp; report branches and wording preserved.\n'+source)

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('source',type=Path)
    parser.add_argument('--output',type=Path,default=ROOT/'build/smart-tax-reports')
    parser.add_argument('--adapt',action='store_true')
    args=parser.parse_args()
    prepared=prepare(args.source,args.output)
    if args.adapt: adapt(*prepared)
    print('Original bytes preserved; isolated oracle prepared' + ('; adapted sources generated' if args.adapt else ''))
