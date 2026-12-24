"""Invoice-specific XLSX output using the existing packaged XlsxWriter runtime."""
from pathlib import Path
from invoicebatch_model import InvoiceIssue,HEAD,ITEM,DIGITAL,decimal,validate_records

def export_excel(records,path,options):
    import xlsxwriter
    validate_records(records)
    selected={kind:options.get(kind, [k for k,_ in HEAD+ITEM] if kind=='traditional' else DIGITAL+[k for k,_ in ITEM]) for kind in ('traditional','digital')}
    legal={k for k,_ in HEAD+ITEM}
    # Item amount/tax use distinct keys in the settings contract.
    legal.update('item_'+k for k,_ in ITEM)
    selected={kind:set(options.get(kind,[k for k,_ in HEAD]+['item_'+k for k,_ in ITEM] if kind=='traditional' else DIGITAL+['item_'+k for k,_ in ITEM])) for kind in selected}
    if any(not v.issubset(legal) for v in selected.values()):raise InvoiceIssue('导出字段设置无效')
    custom=options.get('custom',[])
    if len(custom)>5:raise InvoiceIssue('自定义列最多5个')
    names=set()
    for col in custom:
        name=str(col.get('name','')).strip()
        if not name or name in names:raise InvoiceIssue('自定义列名不能为空或重复')
        names.add(name)
        width=col.get('width','')
        if str(width).strip() and (decimal(width) is None or not 2<=decimal(width)<=80):raise InvoiceIssue('列宽须为2至80或留空')
    count=max([len(r.get('items',[])) for r in records]+[1]) if options.get('allItems',True) else 1
    if count>200:raise InvoiceIssue('单条记录商品超过200项，请缩小批次')
    columns=[('field',k,label,None) for k,label in HEAD if any(k in fields for fields in selected.values())]
    columns += [('item',k,label+'_'+str(i+1),i) for i in range(count) for k,label in ITEM if any('item_'+k in fields for fields in selected.values())]
    extras=[('custom',str(i),col['name'],None) for i,col in enumerate(custom)]
    columns=(extras+columns) if options.get('customBefore',False) else (columns+extras)
    columns=[('serial','','序号',None)]+columns+[('source','','来源文件',None),('warnings','','核对提示',None),('review','','人工核对',None)]
    with xlsxwriter.Workbook(str(path),{'strings_to_formulas':False,'strings_to_urls':False}) as book:
        sheet=book.add_worksheet('发票明细')
        title=book.add_format({'bold':True,'bg_color':'#DCEAF7','border':1,'text_wrap':True,'valign':'vcenter'})
        text=book.add_format({'num_format':'@','border':1,'valign':'top','text_wrap':True})
        money=book.add_format({'num_format':'0.00','border':1,'valign':'top'})
        number=book.add_format({'num_format':'0.############','border':1,'valign':'top'})
        warn=book.add_format({'num_format':'@','border':1,'text_wrap':True,'font_color':'#9C3300','bg_color':'#FFF4E5'})
        for c,(_,_,label,_) in enumerate(columns):sheet.write_string(0,c,label,title);sheet.set_column(c,c,18)
        sheet.set_row(0,32);sheet.freeze_panes(1,1);sheet.autofilter(0,0,len(records),len(columns)-1)
        for n,r in enumerate(records,1):
            for c,(typ,key,label,item_index) in enumerate(columns):
                value='';numeric=False
                if typ=='serial':value=n;numeric=True
                elif typ=='field' and key in selected[r['kind']]:value=r['fields'].get(key,'');numeric=key in ('amount','tax','total')
                elif typ=='item' and 'item_'+key in selected[r['kind']] and item_index<len(r.get('items',[])):value=r['items'][item_index].get(key,'');numeric=key in ('amount','tax','quantity','price')
                elif typ=='custom':
                    col=custom[int(key)];value=str(col.get('value',''));sheet.set_column(c,c,float(col['width']) if str(col.get('width','')).strip() else min(50,max(12,len(col['name'])*2+2)))
                elif typ=='source':value=Path(r.get('path','')).name
                elif typ=='warnings':value='；'.join(r.get('warnings',[]));sheet.set_column(c,c,40)
                elif typ=='review':value='已人工核对' if r.get('reviewed') else '未人工核对'
                amount=decimal(value) if numeric else None
                if amount is not None and abs(amount)<10**12:sheet.write_number(n,c,float(amount),number if typ=='serial' or key in ('quantity','price') else money)
                else:sheet.write_string(n,c,str(value),warn if typ=='warnings' and value else text)
            for c,(typ,key,_,_) in enumerate(columns):
                if typ=='field' and key in r.get('evidence',{}):
                    ev=r['evidence'][key];sheet.write_comment(n,c,'来源第%s页；原文：%s\n初始识别：%s\n本次采用：%s'%(ev.get('page','?'),ev.get('text',''),r.get('originalFields',{}).get(key,''),r['fields'].get(key,'')))
        sheet.set_landscape();sheet.fit_to_pages(1,0);sheet.repeat_rows(0);sheet.set_paper(9)
        audit=book.add_worksheet('商品修改追溯')
        labels=['导入记录','来源文件','商品标识','状态','来源页','来源位置Y','字段','初始识别','本次采用']
        for c,label in enumerate(labels):audit.write_string(0,c,label,title);audit.set_column(c,c,18 if c<7 else 35)
        audit.freeze_panes(1,0);row=1
        for n,r in enumerate(records,1):
            original={item['id']:item for item in r.get('originalItems',[]) if item.get('id')}
            current={item['id']:item for item in r.get('items',[]) if item.get('id')}
            for identity in dict.fromkeys(list(original)+list(current)):
                old=original.get(identity,{});new=current.get(identity,{});source=old.get('source',new.get('source',{}))
                state='新增' if not old else '删除' if not new else '修改' if any(old.get(k,'')!=new.get(k,'') for k,_ in ITEM) else '保留'
                for key,label in ITEM:
                    values=[str(n),Path(r.get('path','')).name,identity,state,str(source.get('page','')),str(source.get('y','')),label,old.get(key,''),new.get(key,'')]
                    for c,value in enumerate(values):audit.write_string(row,c,str(value),text)
                    row+=1
        audit.autofilter(0,0,max(1,row-1),8)
