"""Read-only OOXML inventory. Extract only into the supplied private build directory."""
import argparse
import hashlib
import json
import posixpath
import re
import zipfile
from pathlib import Path
import xml.etree.ElementTree as ET

NS = {'p': 'http://schemas.openxmlformats.org/presentationml/2006/main',
      'a': 'http://schemas.openxmlformats.org/drawingml/2006/main',
      'r': 'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
THEMES = ['commercial', 'dark', 'red', 'green', 'white']

def sha(data):
    return hashlib.sha256(data).hexdigest()

def xml(package, name):
    return ET.fromstring(package.read(name))

def rels(package, part):
    directory, name = posixpath.split(part)
    target = posixpath.join(directory, '_rels', name + '.rels')
    if target not in package.namelist():
        return {}
    return {r.get('Id'): (r.get('Type').split('/')[-1],
            posixpath.normpath(posixpath.join(directory, r.get('Target'))))
            for r in xml(package, target) if r.get('TargetMode') != 'External'}

def related(package, part, kind):
    return next((v[1] for v in rels(package, part).values() if v[0] == kind), None)

def geometry(shape):
    transform = shape.find('p:spPr/a:xfrm', NS)
    if transform is None:
        transform = shape.find('p:xfrm', NS)
    if transform is None:
        return None
    off, ext = transform.find('a:off', NS), transform.find('a:ext', NS)
    if off is None or ext is None:
        return None
    return [round(int(v) / 12700, 3) for v in
            [off.get('x'), off.get('y'), ext.get('cx'), ext.get('cy')]]

def shapes(root):
    output = []
    def visit(parent, grouped=False):
        for shape in parent:
            kind = shape.tag.split('}')[-1]
            if kind == 'grpSp':
                visit(shape, True)
                continue
            if kind not in ('sp', 'pic', 'graphicFrame', 'cxnSp'):
                continue
            nv = shape.find('.//p:cNvPr', NS)
            ph = shape.find('.//p:ph', NS)
            table = shape.find('.//a:tbl', NS)
            text = ''.join(n.text or '' for n in shape.findall('.//a:t', NS))
            markers = [n.text for n in shape.findall('.//a:t', NS)
                       if n.text and re.fullmatch(r'\d{1,3}(?:-\d{1,3})*', n.text.strip())]
            output.append({'id': nv.get('id') if nv is not None else '?',
                           'name': nv.get('name') if nv is not None else '',
                           'kind': kind, 'rect_pt': geometry(shape), 'grouped': grouped,
                           'placeholder': None if ph is None else
                               {'idx': ph.get('idx', '0'), 'type': ph.get('type', 'obj')},
                           'table': None if table is None else
                               [len(table.findall('a:tr', NS)), len(table.findall('a:tblGrid/a:gridCol', NS))],
                           'chart': shape.find('.//{http://schemas.openxmlformats.org/drawingml/2006/chart}chart') is not None,
                           'numeric_markers': markers,
                           'text_hash': sha(text.encode()),
                           'xml_hash': sha(ET.tostring(shape))})
    tree = root.find('p:cSld/p:spTree', NS)
    if tree is not None:
        visit(tree)
    return output

def theme_info(root):
    colors = {}
    scheme = root.find('a:themeElements/a:clrScheme', NS)
    for item in scheme:
        color = list(item)[0]
        colors[item.tag.split('}')[-1]] = dict(color.attrib)
    fonts = {}
    for kind in ('majorFont', 'minorFont'):
        scheme = root.find('a:themeElements/a:fontScheme/a:' + kind, NS)
        fonts[kind] = {item.tag.split('}')[-1] if item.get('script') is None else item.get('script'):
                       item.get('typeface', '') for item in scheme}
    return {'name': root.get('name'), 'colors': colors, 'fonts': fonts}

def inventory(file, out):
    with zipfile.ZipFile(file) as package:
        assert package.testzip() is None, file.name
        # Check containment before extracting archive entries.
        destination = (out / file.stem).resolve()
        for name in package.namelist():
            target = (destination / name).resolve()
            if not target.is_relative_to(destination):
                raise ValueError('Unsafe archive entry')
        package.extractall(destination)
        presentation = xml(package, 'ppt/presentation.xml')
        relations = rels(package, 'ppt/presentation.xml')
        size = presentation.find('p:sldSz', NS)
        result = {'name': file.name, 'sha256': sha(file.read_bytes()),
                  'size_pt': [int(size.get(k)) / 12700 for k in ('cx', 'cy')],
                  'themes': {}, 'masters': {}, 'layouts': {}, 'slides': []}
        for name in package.namelist():
            if re.fullmatch(r'ppt/theme/theme\d+.xml', name):
                result['themes'][name] = theme_info(xml(package, name))
        for index, slide in enumerate(presentation.findall('p:sldIdLst/p:sldId', NS)):
            part = relations[slide.get('{'+NS['r']+'}id')][1]
            layout = related(package, part, 'slideLayout')
            master = related(package, layout, 'slideMaster')
            for target, container in [(layout, 'layouts'), (master, 'masters')]:
                if target not in result[container]:
                    root = xml(package, target)
                    cs = root.find('p:cSld', NS)
                    result[container][target] = {'name': cs.get('name', '') if cs is not None else '',
                        'type': root.get('type', ''), 'shapes': shapes(root), 'theme': related(package, target, 'theme'),
                        'xml_hash': sha(package.read(target))}
            result['slides'].append({'page': index+1, 'part': part, 'slide_id': slide.get('id'),
                'layout': layout, 'master': master, 'shapes': shapes(xml(package, part)),
                'xml_hash': sha(package.read(part))})
        return result

def active_source(text):
    # Ignore literal #if 0 blocks while retaining line numbers. Other branches are inventoried.
    stack, output = [], []
    for line in text.splitlines():
        match = re.match(r'\s*#if\s+([01])\s*$', line)
        if match:
            stack.append(match[1] == '1')
        elif re.match(r'\s*#else\b', line) and stack:
            stack[-1] = not stack[-1]
        elif re.match(r'\s*#endif\b', line) and stack:
            stack.pop()
        output.append(line if all(stack) else '')
    return '\n'.join(output)

def source_inventory(file):
    raw = file.read_text(encoding='utf-8-sig')
    text = active_source(raw)
    starts = list(re.finditer(r'^\w[^\n]*?\b(CWTJ_\w+)::(\w+)\s*\(', text, re.M))
    functions = []
    for i, match in enumerate(starts):
        body = text[match.start():starts[i+1].start() if i+1 < len(starts) else len(text)]
        name = match[2]
        if not name.startswith('Gen'):
            continue
        operations = []
        for call in re.finditer(r'CWTJ_Base_ppt::(ReplaceText(?:AndSetSize)?|InsertPng|InsertTableFun|DeletePage)\(', body):
            # Balance C++ parentheses, respecting quoted strings.
            start = call.end(); depth = 1; quoted = False; escape = False; end = start
            while end < len(body) and depth:
                ch = body[end]
                if escape: escape = False
                elif ch == '\\' and quoted: escape = True
                elif ch == '"': quoted = not quoted
                elif not quoted and ch == '(': depth += 1
                elif not quoted and ch == ')': depth -= 1
                end += 1
            operations.append({'kind': call[1], 'args': re.sub(r'\s+', ' ', body[start:end-1]),
                               'line': text[:match.start()+call.start()].count('\n')+1})
        lines = body.splitlines()
        functions.append({'name': name, 'line': text[:match.start()].count('\n')+1,
            'slides0': sorted(set(int(x) for x in re.findall(r'prs\.slides\[(\d+)\]', body))),
            'deletes0': sorted(set(int(x) for x in re.findall(r'vecDeletePage.push_back\((\d+)\)', body))),
            'operations': operations,
            'map_lines': [line.strip() for line in lines if re.search(r'replace_\w+\s*=\s*\{', line)],
            'tables': [line.strip() for line in lines if 'insert_table_data(prs,' in line],
            'png_paths': sorted(set(re.findall(r'([A-Za-z0-9_]+\.png)', body)))})
    return {'name': file.name, 'sha256': sha(file.read_bytes()), 'functions': functions}

def cell(value):
    return str(value).replace('|', '\\|').replace('\n', ' ')

def table(headers, rows):
    return '\n'.join(['| '+' | '.join(headers)+' |', '| '+' | '.join(['---']*len(headers))+' |']+
                     ['| '+' | '.join(cell(v) for v in row)+' |' for row in rows])+'\n'

def shape_label(s):
    return f"{s['id']}:{s['name']}"

def placeholders(items):
    return '; '.join(f"{s['id']}/{s['placeholder']['idx']}:{s['placeholder']['type']}" for s in items if s['placeholder']) or '无'

def markdown(decks, sources):
    out = ['## 逐模板 OOXML 结构', '', '页码按 `presentation.xml` 的显示顺序（1 起算）；代码页索引从 0 起算。坐标为 pt，1 pt = 12,700 EMU。`shapeId/idx:type` 区分对象 ID 与占位符 idx；缺省 idx=0、type=obj。未声明几何时标记继承，不能补零。分组内坐标属于该组坐标系。', '']
    out += [table(['文件', '页数', '页面 pt', '实际引用母版/布局', '图表/表格/图片对象', 'SHA-256'], [
        [d['name'], len(d['slides']), d['size_pt'], f"{len(d['masters'])}/{len(d['layouts'])}",
         '/'.join(str(sum(bool(s[k]) if k!='kind' else s[k]=='pic' for p in d['slides'] for s in p['shapes'])) for k in ['chart','table','kind']), d['sha256']] for d in decks])]
    for d in decks:
        out += [f"### {d['name']}", '', '**母版与布局目录**', '']
        out += [table(['part', '名称 / 类型', '占位符 shapeId/idx:type', '主题关系'],
            [[part, info['name'] or '未命名', placeholders(info['shapes']), info['theme'] or '通过母版继承'] for part, info in d['masters'].items()]+
            [[part, (info['name'] or '未命名')+' / '+info['type'], placeholders(info['shapes']), info['theme'] or '通过母版继承'] for part, info in d['layouts'].items()])]
        out += ['**逐页结构**', '']
        rows=[]
        for p in d['slides']:
            charts=[s for s in p['shapes'] if s['chart'] or s['placeholder'] and s['placeholder']['type']=='chart']
            tables=[s for s in p['shapes'] if s['table']]
            markers=[s['id']+':'+','.join(s['numeric_markers']) for s in p['shapes'] if s['numeric_markers']]
            rows.append([p['page'], p['part'].split('/')[-1], p['layout'].split('/')[-1]+' → '+p['master'].split('/')[-1],
                placeholders(p['shapes']), '; '.join(shape_label(s)+' '+str(s['rect_pt'] or '继承') for s in charts) or '无（生成时另插 PNG）',
                '; '.join(f"{shape_label(s)} {s['table'][0]}×{s['table'][1]} @ {s['rect_pt']}" for s in tables) or '无', '; '.join(markers) or '无'])
        out += [table(['页', 'slide part', '布局 → 母版', '页面占位符', 'chart 对象/位置(x,y,w,h)', '实际表格 行×列 / pt', '候选短数字键 shapeId:文本（需对照代码）'], rows)]
        out += ['**theme1.xml 颜色**', '', table(['角色', '定义'], [[k,json.dumps(v,ensure_ascii=False)] for k,v in d['themes']['ppt/theme/theme1.xml']['colors'].items()])]
        out += ['**字体方案（含东亚脚本）**', '', table(['主题 part', '方案', '字体映射'], [[part,kind,'; '.join(f'{k}={v or "空（按脚本/运行时继承）"}' for k,v in fonts.items())] for part,info in d['themes'].items() for kind,fonts in info['fonts'].items()])]
    out += ['## 五主题结构差异（分别与 commercial 比较）', '', '形状几何签名只比较有序形状类型、坐标、占位符类型/idx、表格维度与 chart 标记；文本签名比较实际文字的哈希。均排除颜色，不把“XML 不同”直接当成布局不同。', '']
    rows=[]
    for group in ('cw','sw'):
        base=next(d for d in decks if d['name']==group+'_commercial.pptx')
        def signature(p, text=False):
            return [s['text_hash'] if text else [s['kind'],s['rect_pt'],s['placeholder'],s['table'],s['chart'],s['grouped']] for s in p['shapes']]
        for d in decks:
            if not d['name'].startswith(group+'_') or d is base: continue
            geometry_diff=[i+1 for i,(a,b) in enumerate(zip(base['slides'],d['slides'])) if signature(a)!=signature(b)]
            text_diff=[i+1 for i,(a,b) in enumerate(zip(base['slides'],d['slides'])) if signature(a,True)!=signature(b,True)]
            rows.append([d['name'],len(d['slides']),','.join(map(str,geometry_diff)) or '无', ','.join(map(str,text_diff)) or '无'])
    out += [table(['文件', '页数', '形状/位置/表格结构有差异的页', '文字/形状顺序有差异的页'],rows)]
    for source in sources:
        out += [f"## {source['name']} 函数与页码", '', f"原始文件 SHA-256：`{source['sha256']}`。下表为静态调用清单，条件分支的页集合不表示每次全部保留。无直接页索引的 `_png` 函数只产图，须结合后面的 InsertPng 参数映射；变量页码明确保留表达式。", '']
        out += [table(['函数 / 源码行', '直接页索引 → 显示页', '候选删除索引', '生成图片文件'],[[f"{f['name']} :{f['line']}", ','.join(f'{p}→{p+1}' for p in f['slides0']) or '无直接索引/动态传入', ','.join(map(str,f['deletes0'])) or '无', ','.join(f['png_paths']) or '—'] for f in source['functions']])]
        out += ['### 文本、图片及表格调用', '']
        for f in source['functions']:
            if not (f['operations'] or f['tables']): continue
            out += [f"#### {f['name']}（原文件 :{f['line']}）", '']
            out += [table(['调用', '原文件行', '参数（原表达式）'],[[op['kind'],op['line'],'`'+op['args']+'`'] for op in f['operations']])]
            if f['map_lines']:
                out += ['文本映射定义（保留动态键表达式，值为代码表达式，非客户数据）：', '', '```cpp', *f['map_lines'], '```', '']
            if f['tables']:
                out += ['表格数据调用：', '', '```cpp', *f['tables'], '```', '']
    return '\n'.join(out)

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--templates',type=Path,required=True)
    parser.add_argument('--source',type=Path,required=True)
    parser.add_argument('--build',type=Path,required=True)
    parser.add_argument('--markdown',type=Path,required=True)
    args=parser.parse_args();args.build.mkdir(parents=True,exist_ok=True)
    decks=[inventory(args.templates/(family+'_'+theme+'.pptx'),args.build/'unpacked') for family in ('cw','sw') for theme in THEMES]
    sources=[source_inventory(args.source/name) for name in ('cwtjdccwppt.cpp','cwtjdcswppt.cpp')]
    (args.build/'inventory.json').write_text(json.dumps({'decks':decks,'sources':sources},ensure_ascii=False,indent=2),encoding='utf-8')
    # Preserve the human-reviewed conclusions above the generated inventory.
    prefix = args.markdown.read_text(encoding='utf-8').split('## 逐模板 OOXML 结构')[0] if args.markdown.exists() else ''
    args.markdown.write_text(prefix+markdown(decks,sources),encoding='utf-8')
    print(json.dumps([{'name':d['name'],'slides':len(d['slides']),'masters':len(d['masters']),'layouts':len(d['layouts']),
        'placeholders':sum(s['placeholder'] is not None for p in d['slides'] for s in p['shapes']),
        'charts':sum(s['chart'] for p in d['slides'] for s in p['shapes'])} for d in decks],indent=2))

if __name__=='__main__':
    main()
