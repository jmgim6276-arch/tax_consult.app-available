"""Local invoice records. Monetary values remain decimal strings, never guessed."""
import re
from decimal import Decimal, InvalidOperation

class InvoiceIssue(ValueError):
    """An authored user message. Never build it from library errors or source paths."""


HEAD = [
 ('code','发票代码'),('number','发票号码'),('date','开票日期'),('check','校验码'),('machine','机器编号'),
 ('buyer','购买方名称'),('buyerId','购买方税号'),('buyerAddress','购买方地址电话'),('buyerBank','购买方开户行及账号'),
 ('seller','销售方名称'),('sellerId','销售方税号'),('sellerAddress','销售方地址电话'),('sellerBank','销售方开户行及账号'),
 ('password','密码区'),('remarks','备注'),('payee','收款人'),('reviewer','复核'),('issuer','开票人'),
 ('amount','合计金额'),('tax','合计税额'),('total','价税合计')]
FIELD_LABELS = dict(HEAD)
ITEM = [('name','项目名称'),('spec','规格型号'),('unit','单位'),('quantity','数量'),('price','单价'),('amount','金额'),('rate','税率'),('tax','税额')]
DIGITAL = ['number','date','buyer','buyerId','seller','sellerId','remarks','issuer','amount','tax','total']
MONEY = re.compile(r'[-+]?\d+(?:\.\d+)?')

def compact(value):
    return re.sub(r'\s+', '', str(value)).replace('：',':').replace('￥','¥')

def decimal(value):
    text=compact(value).replace('，',',')
    text=re.sub(r'^(?:CNY|RMB|¥)','',text,flags=re.I)
    if text.endswith('元'):text=text[:-1]
    negative=text.startswith(('(','（')) and text.endswith((')','）'))
    if negative:text=text[1:-1]
    if not re.fullmatch(r'[-+]?(?:\d+|[1-9]\d{0,2}(?:,\d{3})+)(?:\.\d+)?',text):return None
    if negative and text.startswith(('-','+')):return None
    text=('-' if negative else '')+text.replace(',','')
    try:
        number=Decimal(text)
        return number if number.is_finite() and abs(number)<Decimal('1e15') else None
    except InvalidOperation: return None

def rows_of(page):
    rows=[]
    for segment in sorted(page.get('segments',[]),key=lambda s:(-s['bottom'],s['left'])):
        if not str(segment.get('text','')).strip(): continue
        found=next((r for r in rows if abs(r['y']-segment['bottom'])<3.2),None)
        if found is None:
            found={'y':segment['bottom'],'cells':[]}; rows.append(found)
        found['cells'].append(segment)
    for row in rows:
        row['cells'].sort(key=lambda s:s['left'])
        row['text']=' '.join(s['text'] for s in row['cells'])
        row['compact']=compact(row['text'])
    return sorted(rows,key=lambda r:-r['y'])

def value_after(text,label):
    match=re.search(label+r'\s*[:：]?\s*(.+)',text)
    return match.group(1).strip() if match else ''

def parse_document(document):
    fields={key:'' for key,_ in HEAD}; items=[]; evidence={}; notes=[]; numbers=set()
    pages=document.get('pages',[])
    raw=[]; kind='digital'
    def put(key,value,page,row):
        value=str(value).strip()
        if not value:return
        if fields[key] and fields[key]!=value:
            message = '字段跨页冲突：' + FIELD_LABELS[key]
            if message not in notes: notes.append(message)
            return
        fields[key]=value; evidence[key]={'page':page,'y':row['y'],'text':row['text']}
    for page in pages:
        page_no=page.get('number',1); rows=rows_of(page); raw.append(page.get('text',''))
        alltext='\n'.join(r['compact'] for r in rows)
        if '发票代码' in alltext or '校验码' in alltext:kind='traditional'
        for row in rows:
            t=row['compact']
            for match in re.finditer(r'发票号码[:]?([0-9]{8,20})(?![0-9])',t):
                numbers.add(match.group(1));put('number',match.group(1),page_no,row)
            for key,label,pattern in [('code','发票代码',r'\d{10,12}'),('check','校验码',r'\d{6,20}'),('machine','机器编号',r'\d+')]:
                m=re.search(label+r':?('+pattern+r')',t)
                if m:put(key,m.group(1),page_no,row)
            m=re.search(r'开票日期:?(\d{4})[年/-](\d{1,2})[月/-](\d{1,2})日?',t)
            if m:put('date','%s-%02d-%02d'%(m[1],int(m[2]),int(m[3])),page_no,row)
            for key,label in [('issuer','开票人'),('reviewer','复核'),('payee','收款人')]:
                m=re.search(label+r'(?:人)?:([^:;；]+?)(?=收款人:|复核(?:人)?:|开票人:|[;；]|$)',t)
                if m:put(key,m[1],page_no,row)
            # Digital invoices place buyer and seller side by side; traditional
            # invoices stack two party blocks. Preserve the source positions.
            name_cells=[s for s in row['cells'] if re.search(r'名\s*称\s*[:：]',s['text'])]
            for s in name_cells:
                party=('buyer' if s['left']<page.get('width',595)/2 else 'seller') if kind=='digital' else ('buyer' if not fields['buyer'] else 'seller')
                half=[c for c in row['cells'] if (c['left']<page.get('width',595)/2)==(s['left']<page.get('width',595)/2)]
                text=''.join(c['text'] for c in half)
                name=value_after(text,r'名\s*称')
                name=re.split(r'统一社会|纳税人|税号',name)[0].strip()
                if name:put(party,name,page_no,row)
            if '识别号' in t or '信用代码' in t:
                halves=[row['cells']] if kind=='traditional' else [[c for c in row['cells'] if c['left']<page.get('width',595)/2],[c for c in row['cells'] if c['left']>=page.get('width',595)/2]]
                for n,half in enumerate(halves):
                    text=compact(''.join(c['text'] for c in half)); m=re.search(r'(?:识别号|信用代码):?([A-Z0-9]{15,20})(?![A-Z0-9])',text)
                    if m:put(('buyerId' if not fields['buyerId'] else 'sellerId') if kind=='traditional' else ('buyerId' if n==0 else 'sellerId'),m[1],page_no,row)
            if '价税合计' in t:
                m=re.search(r'小写[)）]?:?(.+)$',t)
                if m:
                    amount=decimal(m[1])
                    if amount is not None:put('total',format(amount,'f'),page_no,row)
                    else:notes.append('价税合计格式不明确，请按原票核对')
            elif re.match(r'^合计',t):
                values=re.findall(r'¥([^¥]+)',t)
                amounts=[decimal(v) for v in values]
                if len(amounts)==2 and all(v is not None for v in amounts):
                    put('amount',format(amounts[0],'f'),page_no,row);put('tax',format(amounts[1],'f'),page_no,row)
                else:notes.append('合计金额或税额格式不明确，请按原票核对')
        # Digital remarks occupy the area between the total and issuer. The
        # vertical 备 / 注 label is separate from its content in text objects.
        total_row=next((r for r in rows if '价税合计' in r['compact']),None)
        issuer_row=next((r for r in rows if '开票人' in r['compact']),None)
        if kind=='digital' and total_row and issuer_row:
            region=[r for r in rows if issuer_row['y']<r['y']<total_row['y']]
            labels=[c for r in region for c in r['cells'] if compact(c['text']) in ('备','注','备注')]
            if labels:
                # Only the left-aligned label column defines the margin;
                # identical glyphs inside the body are ordinary remark text.
                left=min(c['left'] for c in labels)
                labels=[c for c in labels if abs(c['left']-left)<8]
                label_text={compact(c['text']) for c in labels}
                if not ('备注' in label_text or {'备','注'}<=label_text):labels=[]
            if labels:
                edge=max(c['right'] for c in labels)
                content=[' '.join(c['text'].strip() for c in r['cells'] if c['left']>edge+2) for r in region]
                remarks='\n'.join(t for t in content if t)
                if remarks:put('remarks',remarks,page_no,region[0])
        # Locate a genuine item header and assign columns geometrically, so
        # split numeric glyphs and empty discount quantity/price stay in place.
        header=next((r for r in rows if ('项目名称' in r['compact'] or '货物或应税劳务' in r['compact']) and '金额' in r['compact'] and '税额' in r['compact']),None)
        if header:
            columns=[]
            aliases={'项目名称':'name','货物或应税劳务、服务名称':'name','货物或应税劳务名称':'name','规格型号':'spec','单位':'unit','数量':'quantity','单价':'price','金额':'amount','税率':'rate','税率/征收率':'rate','税额':'tax'}
            # PDF text objects may contain one glyph each (e.g. 单 + 位).
            # Match consecutive fragments only against known complete labels;
            # their combined extent retains the actual column position.
            cells=header['cells']; index=0
            while index<len(cells):
                label=''; match=None
                for end in range(index,len(cells)):
                    label+=compact(cells[end]['text'])
                    if label in aliases:match=(end,aliases[label])
                    if not any(alias.startswith(label) for alias in aliases):break
                if match:
                    end,key=match
                    columns.append((key,(cells[index]['left']+cells[end]['right'])/2))
                    index=end+1
                else:index+=1
            if len(columns)>=4:
                columns.sort(key=lambda c:c[1]); bounds=[(columns[i][1]+columns[i+1][1])/2 for i in range(len(columns)-1)]
                for row in rows:
                    if row['y']>=header['y']-3:continue
                    if re.match(r'^合计',row['compact']) or '价税合计' in row['compact']:break
                    values={key:'' for key,_ in ITEM}
                    fragments=[]
                    for cell in row['cells']:
                        column=lambda c:sum((c['left']+c['right'])/2>b for b in bounds)
                        same_column=fragments and column(fragments[-1])==column(cell)
                        # A touching underscore can finish the name across a
                        # geometric boundary. Signs and decimal punctuation
                        # must stay in their assigned numeric columns.
                        name_suffix=fragments and columns[column(fragments[-1])][0]=='name' and re.fullmatch(r'_+',cell['text'])
                        if fragments and (same_column or name_suffix) and 0<=cell['left']-fragments[-1]['right']<2:
                            fragments[-1]['text']+=cell['text'];fragments[-1]['right']=cell['right']
                        else:fragments.append(dict(cell))
                    for cell in fragments:
                        x=(cell['left']+cell['right'])/2; col=sum(x>b for b in bounds)
                        values[columns[col][0]]+=cell['text']
                    values={k:compact(v) for k,v in values.items()}
                    if values['name'] and any(values[k] for k in ('amount','tax','quantity','price')):
                        values['id']='p%d-item%d'%(page_no,len(items)+1);values['source']={'page':page_no,'y':row['y']};items.append(values)
                    elif values['name'] and items and not any(values[k] for k in ('amount','tax','quantity','price','rate')):
                        items[-1]['name']+=values['name']
        else:notes.append('第%d页未识别商品表，需核对'%page_no)
    if len(numbers)>1:
        notes.append('同一文件包含多个票号，请拆分后重新导入');fields['total']='';fields['amount']='';fields['tax']=''
    return dict(kind=kind,fields=fields,items=items,evidence=evidence,rawText='\n'.join(raw),notes=notes,requiresSplit=len(numbers)>1,reviewed=False)

def validate_records(records):
    seen={}; buyers={r.get('fields',{}).get('buyerId') or r.get('fields',{}).get('buyer') for r in records};buyers.discard('')
    for index,r in enumerate(records):
        fields=r.get('fields',{}); warnings=list(r.get('notes',[]))
        for key,label in HEAD:
            if key in ('number','date','buyer','seller','amount','tax','total') and not fields.get(key):warnings.append('待核对：'+label)
        money=[decimal(fields.get(k,'')) for k in ('amount','tax','total')]
        if all(v is not None for v in money) and money[0]+money[1]!=money[2]:warnings.append('金额加税额不等于价税合计')
        for key in ('amount','tax','total'):
            if fields.get(key) and decimal(fields[key]) is None:warnings.append('金额格式异常：'+FIELD_LABELS[key])
        number=fields.get('number',''); identity=(fields.get('code',''),number)
        if number and identity in seen:warnings.append('与第%d条票号重复，默认计入'%(seen[identity]+1))
        elif number:seen[identity]=index
        if len(buyers)>1:warnings.append('本批次购方信息不一致，默认计入')
        if money[2] is not None and money[2]<0:warnings.append('红字发票')
        amounts=[decimal(item.get('amount','')) for item in r.get('items',[])]
        if amounts and all(a is not None for a in amounts) and money[0] is not None and sum(amounts)!=money[0]:warnings.append('商品金额合计与票头金额不一致')
        r['warnings']=list(dict.fromkeys(warnings))
    return records
