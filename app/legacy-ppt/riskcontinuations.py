"""Deferred risk continuations for the explicitly enabled legacy PPT runtime.

Keep original slide indices stable while the C++ generator fills/deletes pages.
Only publish a complete package after inserting all queued continuation pages.
"""
import copy
import io
import os
from pathlib import Path
import posixpath
import tempfile
import zipfile
import re
from lxml import etree as ET

_RP = 'http://schemas.openxmlformats.org/presentationml/2006/main'
_RA = 'http://schemas.openxmlformats.org/drawingml/2006/main'
_RR = 'http://schemas.openxmlformats.org/officeDocument/2006/relationships'
_RREL = 'http://schemas.openxmlformats.org/package/2006/relationships'
_RCT = 'http://schemas.openxmlformats.org/package/2006/content-types'


def _risk_xml(data):
    return ET.fromstring(data, ET.XMLParser(resolve_entities=False, no_network=True))


def _risk_bytes(element):
    return ET.tostring(element, xml_declaration=True, encoding='UTF-8', standalone=True)


def _risk_rels(part):
    return posixpath.join(posixpath.dirname(part), '_rels', posixpath.basename(part)+'.rels')


def _risk_target(owner, target):
    value=posixpath.normpath(target.lstrip('/') if target.startswith('/') else posixpath.join(posixpath.dirname(owner), target))
    if value.startswith('../'):raise ValueError('invalid risk package target')
    return value


def _risk_read(path):
    with zipfile.ZipFile(path) as archive:
        if archive.testzip() is not None or len(set(archive.namelist()))!=len(archive.namelist()):
            raise ValueError('invalid risk source package')
        return {name:archive.read(name) for name in archive.namelist()}


def set_tax_risk_level(slide, level):
    """Normalize only the grade in a risk heading, preserving styled runs."""
    labels = {0: '无风险', 1: '低风险', 2: '高风险'}
    if level not in labels:
        raise ValueError('invalid tax risk level')
    element = getattr(slide, '_element', slide)
    containers = list(element.iter('{'+_RP+'}sp'))
    if element.tag == '{'+_RA+'}p':
        containers = [element]
    for container in containers:
        runs = list(container.iter('{'+_RA+'}t'))
        value = ''.join(run.text or '' for run in runs)
        match = re.fullmatch(r'税务风险等级\s*[—－:：|\-]+\s*(健康|无风险|低风险|中风险|高风险)\s*', value)
        if match is None:
            continue
        start, end = match.span(1)
        replacement = labels[level]
        offset = 0
        for run in runs:
            text = run.text or ''
            left, right = max(start, offset), min(end, offset+len(text))
            if left < right:
                # Three-character grades keep their original run boundaries.
                part = replacement[left-start:right-start] if end-start == len(replacement) else (replacement if left == start else '')
                run.text = text[:left-offset] + part + text[right-offset:]
            offset += len(text)


def queue_tax_risk_pages(prs, template, first, level, two, paragraphs):
    if level not in (1,2) or len(paragraphs)<6:raise ValueError('invalid risk continuation request')
    source=getattr(prs, '_risk_source', None)
    if source is None:
        source=_risk_read(template);prs._risk_source=source
    queue=getattr(prs, '_risk_queue', [])
    if len(queue)+(len(paragraphs)-2)//4>1000:raise ValueError('too many risk continuation pages')
    risks,advice=paragraphs[:-1],paragraphs[-1]
    anchor_index=first+(2 if two else 1)+(4 if level==2 else 0)+3
    anchor=prs.slides[anchor_index].part.partname.lstrip('/')
    prepared=[]
    for start in range(0,len(risks),4):
        group=risks[start:start+4]
        selected=first+(2 if two else 1)+(4 if level==2 else 0)+len(group)-1
        slide=prs.slides[selected]
        # Capture original content before the first four-risk page is filled.
        part=slide.part.partname.lstrip('/')
        element=_risk_xml(source[part])
        set_tax_risk_level(element, level)
        values={str(i+1):text for i,text in enumerate(group)};values['suggest']=advice+'。'
        small=len(group)==1 and len(advice.encode('utf-16-le'))//2>150
        found=set()
        for run in element.iter('{'+_RA+'}r'):
            text=run.find('{'+_RA+'}t')
            if text is None:continue
            key=(text.text or '').strip()
            if key not in values:continue
            text.text=values[key];found.add(key)
            if small:
                props=run.find('{'+_RA+'}rPr')
                if props is None:props=ET.Element('{'+_RA+'}rPr');run.insert(0,props)
                props.set('sz','1100' if key=='suggest' else '1200')
        if found!=set(values):raise ValueError('missing risk template placeholders')
        prepared.append((slide,part,element))
    # Replace the existing page's XML in place; do not append/reorder slides yet.
    original=prepared[0][0]._element
    original[:]=[copy.deepcopy(child) for child in prepared[0][2]]
    original.attrib.clear();original.attrib.update(prepared[0][2].attrib)
    original.text=prepared[0][2].text
    queue.extend((anchor,part,_risk_bytes(element)) for _,part,element in prepared[1:])
    prs._risk_queue=queue


def queue_financial_detail_pages(prs, index, rows, insert_table_data):
    """Keep the original nine-row layout and continue instead of clipping."""
    if index != 6 or len(rows) <= 9 or len(rows) > 1000 or any(len(row) != 2 for row in rows):
        raise ValueError('invalid financial detail continuation')
    slide = prs.slides[index]
    part = slide.part.partname.lstrip('/')
    tree = slide.shapes._spTree
    original = copy.deepcopy(tree)
    prepared = []
    try:
        for start in range(0, len(rows), 9):
            tree[:] = [copy.deepcopy(child) for child in original]
            group = rows[start:start+9]
            if not insert_table_data(prs, index, group):
                raise ValueError('missing financial detail table')
            table = next(shape.table for shape in slide.shapes if shape.has_table)
            while len(table.rows) > len(group)+1:
                table._tbl.remove(table.rows[-1]._tr)
            for row in list(table.rows)[1:]:
                row.height = int(0.605 * 914400)
            prepared.append(_risk_bytes(slide._element))
        tree[:] = [copy.deepcopy(child) for child in _risk_xml(prepared[0]).find('{'+_RP+'}cSld/{'+_RP+'}spTree')]
        snapshot = io.BytesIO()
        prs.save(snapshot)
        snapshot.seek(0)
        source = _risk_read(snapshot)
        if not hasattr(prs, '_risk_source'):
            prs._risk_source = source
        queue = getattr(prs, '_risk_queue', [])
        if len(queue)+len(prepared)-1 > 1000:
            raise ValueError('too many financial detail pages')
        queue.extend((part, part, blob, source) for blob in prepared[1:])
        prs._risk_queue = queue
    except Exception:
        tree[:] = [copy.deepcopy(child) for child in original]
        raise


def queue_tax_asset_pages(prs, rows, insert_table_data, chart_paths=None):
    """Keep five assets per group; pair each chart with its own detail rows."""
    if not rows or len(rows)>15 or any(len(row)!=5 for row in rows):
        raise ValueError('invalid asset overview rows')
    slide=prs.slides[61];part=slide.part.partname.lstrip('/')
    tree=slide.shapes._spTree;original=copy.deepcopy(tree)
    wide=any(len(value)>8 for row in rows for value in row[1:])
    if chart_paths is not None:
        if len(chart_paths)!=(len(rows)+4)//5 or any(not Path(path).is_file() for path in chart_paths):
            raise ValueError('missing asset group chart')
        pictures=[shape for shape in slide.shapes if shape.shape_type==13]
        if len(pictures)!=1:raise ValueError('missing asset chart placement')
        left,top,height=pictures[0].left,pictures[0].top,pictures[0].height
    def chart(index):
        for shape in list(slide.shapes):
            if shape.shape_type==13:tree.remove(shape._element)
        slide.shapes.add_picture(str(chart_paths[index]),left,top,height=height)
    def layout(chart_only):
        shapes={shape.shape_id:shape for shape in slide.shapes}
        removed=(9,3,5) if chart_only else (8,6)
        if not all(key in shapes for key in removed):raise ValueError('missing asset layout shapes')
        for key in removed:tree.remove(shapes[key]._element)
        if chart_only:
            if 4 in shapes:tree.remove(shapes[4]._element)
            shapes[8].width=11477625
            for shape in slide.shapes:
                if shape.shape_type==13:shape.left=(prs.slide_width-shape.width)//2
        else:
            shapes[9].left=361950;shapes[9].width=11477625
            shapes[3].left=546100;shapes[5].left=500380
            if 4 in shapes:shapes[4].left=546100;shapes[4].width=11118215
            for shape in list(slide.shapes):
                if shape.shape_type==13:tree.remove(shape._element)
    prepared=[]
    try:
        for start in range(0,len(rows),5):
            tree[:]=[copy.deepcopy(child) for child in original]
            if chart_paths is not None:
                chart(start//5)
                if wide:
                    layout(True);prepared.append(_risk_bytes(slide._element))
                    tree[:]=[copy.deepcopy(child) for child in original]
            group=rows[start:start+5]
            if not insert_table_data(prs,61,group):raise ValueError('missing asset overview table')
            table=next(shape.table for shape in slide.shapes if shape.has_table)
            while len(table.rows)>len(group)+1:table._tbl.remove(table.rows[-1]._tr)
            if wide:
                for column,width in zip(table.columns,(2540000,2286000,2286000,2286000,1722120)):column.width=width
                layout(False)
            table.rows[0].height=table.rows[0].height # refresh graphic-frame height
            prepared.append(_risk_bytes(slide._element))
        first=original if wide and chart_paths is None else _risk_xml(prepared[0]).find('{'+_RP+'}cSld/{'+_RP+'}spTree')
        tree[:]=[copy.deepcopy(child) for child in first]
        if wide and chart_paths is None:layout(True)
        remaining=prepared if wide and chart_paths is None else prepared[1:]
        if remaining:
            queue=getattr(prs,'_risk_queue', [])
            if len(queue)+len(remaining)>1000:raise ValueError('too many continuation pages')
            snapshot=io.BytesIO();prs.save(snapshot);snapshot.seek(0);source=_risk_read(snapshot)
            if not hasattr(prs,'_risk_source'):prs._risk_source=source
            queue.extend((part,part,blob,source) for blob in remaining);prs._risk_queue=queue
    except Exception:
        tree[:]=[copy.deepcopy(child) for child in original]
        raise


def queue_tax_asset_detail_pages(prs, pages, insert_table_data):
    """Use content-measured page groups; retain every asset row and its style."""
    if (not pages or len(pages)>15 or sum(map(len,pages))>15
            or any(not page or len(page)>5 or any(len(row)!=5 for row in page) for page in pages)):
        raise ValueError('invalid asset detail pages')
    slides=[prs.slides[index] for index in (62,63,64)]
    originals=[copy.deepcopy(slide.shapes._spTree) for slide in slides]
    prepared=[]
    try:
        for index,rows in enumerate(pages):
            slot=min(index,2);slide=slides[slot];tree=slide.shapes._spTree
            tree[:]=[copy.deepcopy(child) for child in originals[slot]]
            if not insert_table_data(prs,62+slot,rows,contain_punctuation=True):
                raise ValueError('missing asset detail table')
            table=next(shape.table for shape in slide.shapes if shape.has_table)
            while len(table.rows)>len(rows)+1:table._tbl.remove(table.rows[-1]._tr)
            table.rows[0].height=table.rows[0].height
            prepared.append(_risk_bytes(slide._element))
        if len(pages)>3:
            tree=slides[2].shapes._spTree
            first=_risk_xml(prepared[2]).find('{'+_RP+'}cSld/{'+_RP+'}spTree')
            tree[:]=[copy.deepcopy(child) for child in first]
            queue=getattr(prs,'_risk_queue',[])
            if len(queue)+len(pages)-3>1000:raise ValueError('too many continuation pages')
            snapshot=io.BytesIO();prs.save(snapshot);snapshot.seek(0);source=_risk_read(snapshot)
            if not hasattr(prs,'_risk_source'):prs._risk_source=source
            part=slides[2].part.partname.lstrip('/')
            queue.extend((part,part,blob,source) for blob in prepared[3:]);prs._risk_queue=queue
    except Exception:
        for slide,original in zip(slides,originals):
            slide.shapes._spTree[:]=[copy.deepcopy(child) for child in original]
        raise


def save_tax_presentation(prs, output):
    queue=getattr(prs,'_risk_queue', [])
    if not queue:
        prs.save(output);return
    output=Path(output);temporary=[]
    try:
        handle,name=tempfile.mkstemp(prefix='.tax-risk-',suffix='.pptx',dir=str(output.parent));os.close(handle);temporary.append(name)
        prs.save(name)
        entries=_risk_read(name);source=prs._risk_source
        presentation=_risk_xml(entries['ppt/presentation.xml'])
        rels=_risk_xml(entries['ppt/_rels/presentation.xml.rels'])
        types=_risk_xml(entries['[Content_Types].xml'])
        source_types=_risk_xml(source['[Content_Types].xml'])
        overrides={n.get('PartName').lstrip('/'):n.get('ContentType') for n in source_types if n.tag=='{'+_RCT+'}Override'}
        defaults={n.get('Extension'):n.get('ContentType') for n in source_types if n.tag=='{'+_RCT+'}Default'}
        output_defaults={n.get('Extension'):n.get('ContentType') for n in types if n.tag=='{'+_RCT+'}Default'}
        by_id={r.get('Id'):_risk_target('ppt/presentation.xml',r.get('Target')) for r in rels}
        pages=presentation.find('{'+_RP+'}sldIdLst')
        anchors={by_id[p.get('{'+_RR+'}id')]:p for p in pages}
        slide_id=max(int(p.get('id')) for p in pages);used={r.get('Id') for r in rels};copied={}

        def unique(directory,extension):
            index=1
            while True:
                part=directory+'/risk-continuation-%d.%s'%(index,extension)
                if part not in entries:return part
                index+=1

        def content_type(destination,original):
            if original in overrides:
                ET.SubElement(types,'{'+_RCT+'}Override',PartName='/'+destination,ContentType=overrides[original])
            else:
                extension=original.rsplit('.',1)[-1];value=defaults[extension]
                if extension in output_defaults and output_defaults[extension]!=value:raise ValueError('conflicting risk resource type')
                if extension not in output_defaults:
                    ET.SubElement(types,'{'+_RCT+'}Default',Extension=extension,ContentType=value);output_defaults[extension]=value

        def resource(part):
            if part in copied:return copied[part]
            if _risk_rels(part) in source:raise ValueError('unsupported nested risk resource relationships')
            if part in entries and entries[part]==source[part]:return part
            destination=unique(posixpath.dirname(part),part.rsplit('.',1)[-1])
            entries[destination]=source[part];content_type(destination,part);copied[part]=destination
            return destination

        for item in queue:
            anchor,part,blob=item[:3]
            source=item[3] if len(item)==4 else prs._risk_source
            source_types=_risk_xml(source['[Content_Types].xml'])
            overrides={n.get('PartName').lstrip('/'):n.get('ContentType') for n in source_types if n.tag=='{'+_RCT+'}Override'}
            defaults={n.get('Extension'):n.get('ContentType') for n in source_types if n.tag=='{'+_RCT+'}Default'}
            copied={}
            if anchor not in anchors:raise ValueError('risk continuation anchor was deleted')
            destination=unique('ppt/slides','xml');entries[destination]=blob;content_type(destination,part)
            relations=_risk_xml(source[_risk_rels(part)])
            for relation in relations:
                kind=relation.get('Type')
                if kind not in tuple(_RR+'/'+suffix for suffix in ('slideLayout','image','tags','hyperlink')):
                    raise ValueError('unsupported risk slide relationship')
                if relation.get('TargetMode')=='External':continue
                target=_risk_target(part,relation.get('Target'))
                if kind==_RR+'/slideLayout':
                    if target not in entries:raise ValueError('missing risk slide layout')
                else:target=resource(target)
                relation.set('Target',posixpath.relpath(target,posixpath.dirname(destination)))
            entries[_risk_rels(destination)]=_risk_bytes(relations)
            index=1
            while 'rIdRisk%d'%index in used:index+=1
            rid='rIdRisk%d'%index;used.add(rid)
            ET.SubElement(rels,'{'+_RREL+'}Relationship',Id=rid,Type=_RR+'/slide',Target=posixpath.relpath(destination,'ppt'))
            slide_id+=1
            if slide_id>=2**31:raise ValueError('risk slide ID exhausted')
            entry=ET.Element('{'+_RP+'}sldId',id=str(slide_id),attrib={'{'+_RR+'}id':rid})
            pages.insert(pages.index(anchors[anchor])+1,entry);anchors[anchor]=entry
        entries['ppt/presentation.xml']=_risk_bytes(presentation)
        entries['ppt/_rels/presentation.xml.rels']=_risk_bytes(rels)
        entries['[Content_Types].xml']=_risk_bytes(types)
        handle,ready=tempfile.mkstemp(prefix='.tax-risk-ready-',suffix='.pptx',dir=str(output.parent));os.close(handle);temporary.append(ready)
        with zipfile.ZipFile(ready,'w',compression=zipfile.ZIP_DEFLATED) as archive:
            for part,blob in entries.items():archive.writestr(part,blob)
        os.replace(ready,str(output))
    finally:
        for name in temporary:
            if os.path.exists(name):os.unlink(name)
