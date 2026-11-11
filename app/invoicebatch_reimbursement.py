"""Reimbursement cover and attachments from the same selected record snapshot."""
import json,os,subprocess,math,unicodedata
from pathlib import Path
from decimal import Decimal
from xml.sax.saxutils import escape
from invoicebatch_model import decimal,validate_records

def prepare(records,options):
    validate_records(records)
    for index,r in enumerate(records,1):
        value=decimal(r['fields'].get('total',''))
        if r.get('requiresSplit') or value is None or value!=value.quantize(Decimal('.01')):
            source=Path(r.get('path','')).name
            if r.get('requiresSplit'):raise ValueError('第%d项（%s）包含多个票号，请拆分后重新导入。'%(index,source))
            raise ValueError('第%d项（%s）缺少有效的两位小数价税合计，请在“修正识别信息”中填写该金额后重新生成。'%(index,source))
    total=sum((decimal(r['fields']['total']) for r in records),Decimal(0))
    if abs(total)>=Decimal('1e12'):raise ValueError('报销金额超过本次导出范围')
    approved=str(options.get('approved','')).strip()
    if approved and (decimal(approved) is None or decimal(approved)!=decimal(approved).quantize(Decimal('.01'))):raise ValueError('核定金额须为两位小数金额或留空')
    if any(len(str(v))>500 for v in options.values()):raise ValueError('报销信息过长，请限制每项500字以内')
    if len(str(options.get('company','')))>32:raise ValueError('公司名称超过32字，请使用可显示的公司简称')
    return total

def export_reimbursement(records,root,options,request):
    total=prepare(records,options);root=Path(root)
    output_format=options.get('format','xlsx')
    if output_format not in ('xlsx','pdf'):raise ValueError('报销单格式无效')
    if output_format=='xlsx':
        target=root/'费用报销单.xlsx'
        export_cover_excel(records,target,options,total)
        return dict(outputs=[target.name],open=target.name,total=format(total,'.2f'),recordCount=len(records))
    from reportlab.pdfgen import canvas
    from reportlab.pdfbase import pdfmetrics
    from reportlab.pdfbase.ttfonts import TTFont
    from reportlab.lib.styles import ParagraphStyle
    from reportlab.platypus import Paragraph,Table,TableStyle
    from reportlab.lib import colors
    from pypdf import PdfReader,PdfWriter
    font=Path(os.environ.get('WINDIR','C:/Windows'))/'Fonts/simsun.ttc'
    if not font.is_file():raise ValueError('缺少宋体字体，无法生成完整中文报销单')
    pdfmetrics.registerFont(TTFont('InvoiceSong',str(font),subfontIndex=0))
    width,height=(842,595) if options.get('landscape') else (595,842)
    blue=colors.HexColor('#0755BB');line=colors.HexColor('#86B9EE')
    style=ParagraphStyle('cell',fontName='InvoiceSong',fontSize=9,leading=12,wordWrap='CJK')
    def p(value):return Paragraph(escape(str(value)).replace('\n','<br/>'),style)
    def table(c,data,widths,x,top,heights=None,spans=()):
        t=Table([[p(v) for v in row] for row in data],colWidths=widths,rowHeights=heights)
        commands=[('GRID',(0,0),(-1,-1),.5,line),('VALIGN',(0,0),(-1,-1),'MIDDLE'),('LEFTPADDING',(0,0),(-1,-1),5),('RIGHTPADDING',(0,0),(-1,-1),5),('TOPPADDING',(0,0),(-1,-1),5),('BOTTOMPADDING',(0,0),(-1,-1),5)]
        commands.extend(('SPAN',a,b) for a,b in spans);t.setStyle(TableStyle(commands));_,h=t.wrap(width-70,height)
        if h>top-25:raise ValueError('报销文字超出版面，请缩短事由或项目名称')
        t.drawOn(c,x,top-h);return top-h
    cover=root/'cover.tmp.pdf';c=canvas.Canvas(str(cover),pagesize=(width,height));c.setTitle('费用报销单')
    per_page=10 if height>width else 4;groups=[records[i:i+per_page] for i in range(0,len(records),per_page)]
    unique=len({(r['fields'].get('code',''),r['fields'].get('number','')) for r in records if r['fields'].get('number')})
    attachment_pages=0
    for r in records:
        reader=PdfReader(r['path']);attachment_pages+=len(reader.pages)
        if reader.is_encrypted or attachment_pages>200:raise ValueError('附件加密或超过200页')
    for page,group in enumerate(groups,1):
        c.setFillColor(blue);c.setFont('InvoiceSong',16);c.drawCentredString(width/2,height-36,str(options.get('company','')))
        c.setFillColor(colors.black);c.setFont('InvoiceSong',13);c.drawCentredString(width/2,height-60,'费 用 报 销 单')
        c.setFont('InvoiceSong',9);c.drawRightString(width-35,height-60,str(options.get('date','')))
        top=table(c,[['报销人',options.get('person',''),'报销部门',options.get('department','')],['申请报销金额',format(total,'.2f')+' 元','核定报销金额',options.get('approved','')],['收款方开户银行',options.get('bank',''),'收款方银行账号',options.get('account','')],['报销事由',options.get('reason',''),'','']],[(width-70)/4]*4,35,height-72,spans=[((1,3),(3,3))])
        data=[['报销项目','发票号码','价税合计（元）']]
        for r in group:
            summary='、'.join(i.get('name','') for i in r.get('items',[])) if options.get('summaries',True) else ''
            data.append([summary,r['fields'].get('number',''),format(decimal(r['fields']['total']),'.2f')])
        for _ in range(per_page-len(group)):data.append(['','',''])
        data.append(['本页报销金额汇总','',format(sum((decimal(r['fields']['total']) for r in group),Decimal(0)),'.2f')])
        top=table(c,data,[(width-70)*.25,(width-70)*.49,(width-70)*.26],35,top-10,spans=[((0,len(data)-1),(1,len(data)-1))])
        top=table(c,[['审 批 项','','',''],['领导审批','','分管领导',''],['总经理','','财务部','']],[(width-70)/4]*4,35,top-10,heights=[22,42,42],spans=[((0,0),(3,0))])
        c.setFont('InvoiceSong',8);c.drawString(35,top-15,'导入记录 %d 条；有票号的唯一票 %d 张；原始附票 %d 页；封面 %d/%d'%(len(records),unique,attachment_pages,page,len(groups)))
        c.drawString(35,top-28,'重复票及购方不一致默认计入。金额来自本次核对结果，审批栏供人工填写。')
        c.showPage()
    c.save()
    attached=root/'attachments.tmp.pdf'
    call=dict(schemaVersion=1,requestId=request['requestId'],operation='merge',inputs=[r['path'] for r in records],expectedHashes=[r['sha256'] for r in records],output=str(attached),pagesPerSheet=4,landscape=bool(options.get('landscape')),allowDuplicates=True,smartCrop=bool(options.get('smartCrop',True)))
    result=subprocess.run([request['pdfWorker']],input=json.dumps(call,ensure_ascii=False).encode('utf8'),capture_output=True,timeout=90,creationflags=0x08000000 if os.name=='nt' else 0)
    answer=json.loads(result.stdout)
    if result.returncode or not answer.get('ok'):raise ValueError('附票合成失败，未发布报销单')
    target=root/'费用报销单.pdf';writer=PdfWriter()
    writer.append(str(cover));writer.append(str(attached));writer.write(str(target));writer.close()
    check=PdfReader(str(target))
    if len(check.pages)!=len(groups)+(attachment_pages+3)//4:raise ValueError('报销单页数校验失败')
    cover.unlink();attached.unlink();outputs=[target.name]
    if options.get('excelCover'):
        export_cover_excel(records,root/'报销封面.xlsx',options,total);outputs.append('报销封面.xlsx')
    return dict(outputs=outputs,open=target.name,total=format(total,'.2f'),recordCount=len(records),uniqueInvoices=unique,attachmentPages=attachment_pages)

def export_cover_excel(records,path,options,total):
    """One printable sheet; each 15-row page follows the supplied two-column form."""
    if not options.get('landscape',True):
        return export_portrait_excel(records,path,options,total)
    import xlsxwriter
    widths=[292,2891,658,402,512,2742,1828,3876,2489,914,2596,2891,768,402,402,2742,1865,4059,2489,914,2011]
    heights=[34,21,30,32,13,30,33,33,33,33,33,30,13,26,85]
    def text_height(value,left,right,font=12):
        # Merged cells do not auto-fit in Excel. Reserve conservative wrapped
        # line height, including explicit newlines, rather than clip the text.
        capacity=max(1,sum(widths[left:right+1])/256*.82*11/font)
        lines=sum(max(1,math.ceil(sum(2 if unicodedata.east_asian_width(c) in 'WF' else 1 for c in line)/capacity)) for line in str(value).split('\n'))
        return lines*(font+4)+4
    base_heights=list(heights)
    for row,left,right,value in [(2,5,6,options.get('person','')),(2,8,10,options.get('department','')),(3,5,6,options.get('bank','')),(3,8,10,options.get('account','')),(3,15,20,options.get('reason',''))]:
        base_heights[row]=max(base_heights[row],text_height(value,left,right))
    groups=[];page_heights=[];group=[];current=list(base_heights)
    if sum(current)>540:raise ValueError('报销信息超出版面，请缩短报销事由、部门或银行名称后重新生成。')
    for index in range(0,len(records),2):
        pair=records[index:index+2]
        needed=max([33]+[text_height('、'.join(i.get('name','') for i in r.get('items',[])),1,4,11) for r in pair]) if options.get('summaries',True) else 33
        if sum(base_heights)+needed-33>540:raise ValueError('第%d项附近的发票概要过长，请取消“显示每张发票概要”后重新生成；票据和金额仍全部计入。'%(index+1))
        if len(group)==10 or sum(current)+needed-33>540:
            groups.append(group);page_heights.append(current);group=[];current=list(base_heights)
        current[6+len(group)//2]=needed;group.extend(pair)
    if group:groups.append(group);page_heights.append(current)
    with xlsxwriter.Workbook(str(path),{'strings_to_formulas':False,'strings_to_urls':False}) as book:
        sheet=book.add_worksheet('报销单')
        common={'font_name':'楷体','font_size':12,'valign':'vcenter','align':'center','text_wrap':True,'border':1,'border_color':'#5B7690'}
        text=book.add_format(common)
        title=book.add_format({'font_name':'楷体','font_size':18,'align':'center','valign':'vcenter','font_color':'#174F80'})
        heading=book.add_format({'font_name':'楷体','font_size':16,'align':'center','valign':'vcenter'})
        label=book.add_format(dict(common,font_size=14,bg_color='#EDF4FA'))
        detail=book.add_format(dict(common,font_name='微软雅黑',font_size=11,num_format='@'))
        money=book.add_format(dict(common,font_name='微软雅黑',font_size=11,num_format='0.00'))
        amount=book.add_format(dict(common,num_format='0.00"元"'))
        blank=book.add_format({'font_name':'楷体','font_size':12,'valign':'vcenter'})
        for col,width in enumerate(widths):sheet.set_column(col,col,width/256)
        for page,group in enumerate(groups):
            start=page*15
            for row,height in enumerate(page_heights[page]):sheet.set_row(start+row,height)
            def merge(row,left,right,value='',fmt=text):
                if left==right:sheet.write(start+row,left,value,fmt)
                else:sheet.merge_range(start+row,left,start+row,right,value,fmt)
            merge(0,1,20,str(options.get('company','')),title)
            merge(1,5,17,'费 用 报 销 单',heading);merge(1,18,20,str(options.get('date','')),blank)
            for left,right,value in [(1,4,'报销人'),(5,6,options.get('person','')),(7,7,'报销部门'),(8,10,options.get('department','')),(11,14,'申请报销金额'),(17,17,'核定报销金额')]:merge(2,left,right,str(value))
            merge(2,15,16,float(total),amount)
            approved=options.get('approved','');merge(2,18,20,float(decimal(approved)) if str(approved).strip() else '',money)
            for left,right,value in [(1,4,'收款方\n开户银行'),(5,6,options.get('bank','')),(7,7,'收款方\n银行账号'),(8,10,options.get('account','')),(11,14,'报销事由'),(15,20,options.get('reason',''))]:merge(3,left,right,str(value))
            merge(4,1,10,'',blank);merge(4,11,20,'',blank)
            for offset in (0,10):
                for left,right,value in [(1,4,'报销项目'),(5,7,'发票号码'),(8,10,'价税合计')]:merge(5,left+offset,right+offset,value,label)
            for slot in range(10):
                row=6+slot//2;offset=10*(slot%2)
                r=group[slot] if slot<len(group) else None
                summary='、'.join(i.get('name','') for i in r.get('items',[])) if r and options.get('summaries',True) else ''
                merge(row,1+offset,4+offset,summary,detail)
                merge(row,5+offset,7+offset,r['fields'].get('number','') if r else '',detail)
                merge(row,8+offset,10+offset,float(decimal(r['fields']['total'])) if r else '',money)
                if r:
                    comment='来源：'+Path(r.get('path','')).name+'\n'+'；'.join(r.get('warnings',[]))
                    sheet.write_comment(start+row,8+offset,comment)
            merge(11,1,14,'本 页 报 销 金 额 汇 总',label)
            merge(11,15,20,float(sum((decimal(r['fields']['total']) for r in group),Decimal(0))),money)
            merge(12,1,10,'',blank);merge(12,11,20,'',blank)
            merge(13,1,20,'审 批 项',label)
            for left,right,value in [(1,4,'领导审批'),(5,6,''),(7,7,'分管领导'),(8,10,''),(11,14,'总经理'),(15,16,''),(17,17,'财务部'),(18,20,'')]:merge(14,left,right,value,detail)
        sheet.set_paper(9)
        if options.get('landscape',True):sheet.set_landscape()
        else:sheet.set_portrait()
        sheet.set_margins(.2,.2,.25,.25);sheet.fit_to_pages(1,0)
        sheet.print_area(0,1,len(groups)*15-1,20)
        sheet.set_h_pagebreaks([15*i for i in range(1,len(groups))])
        sheet.hide_gridlines(2)


def export_portrait_excel(records,path,options,total):
    """Portrait form: ten single-column invoice slots and two approval rows."""
    import xlsxwriter
    widths=[292,2891,768,402,2048,2742,3145,6034,2489,914,182,475,2377,1097,292]
    base=[34,21,30,30,30,30,13,30]+[33]*10+[30,13,26,85,85]
    def height(value,left,right,font=12):
        capacity=max(1,sum(widths[left:right+1])/256*.82*11/font)
        return sum(max(1,math.ceil(sum(2 if unicodedata.east_asian_width(c) in 'WF' else 1 for c in line)/capacity)) for line in str(value).split('\n'))*(font+4)+4
    for row,left,right,key in [(2,5,6,'person'),(2,8,12,'department'),(4,5,6,'bank'),(4,8,12,'account'),(5,5,12,'reason')]:base[row]=max(base[row],height(options.get(key,''),left,right))
    limit=800
    fixed_height=sum(base)-sum(base[8:18])
    if fixed_height+33>limit:raise ValueError('报销信息超出版面，请缩短报销事由、部门或银行名称后重新生成。')
    groups=[];heights=[];group=[];row_heights=[]
    def finish_page():
        current=list(base)
        for slot,needed in enumerate(row_heights):current[8+slot]=needed
        # Empty template slots may yield space to wrapped invoice text. Only
        # occupied rows consume the pagination budget; never drop a record.
        empty=10-len(group)
        blank_slots=min(empty,max(0,int((limit-fixed_height-sum(row_heights))//33)))
        for slot in range(len(group),10):current[8+slot]=33 if slot-len(group)<blank_slots else 0
        groups.append(list(group));heights.append(current)
    for index,r in enumerate(records):
        summary='、'.join(i.get('name','') for i in r.get('items',[])) if options.get('summaries',True) else ''
        needed=max(33,height(summary,1,4,11))
        if fixed_height+needed>limit:raise ValueError('第%d项的发票概要过长，请取消“显示每张发票概要”后重新生成；票据和金额仍全部计入。'%(index+1))
        if len(group)==10 or fixed_height+sum(row_heights)+needed>limit:
            finish_page();group=[];row_heights=[]
        row_heights.append(needed);group.append(r)
    if group:finish_page()
    with xlsxwriter.Workbook(str(path),{'strings_to_formulas':False,'strings_to_urls':False}) as book:
        sheet=book.add_worksheet('报销单')
        common={'font_name':'楷体','font_size':12,'valign':'vcenter','align':'center','text_wrap':True,'border':1,'border_color':'#5B7690'}
        text=book.add_format(common);label=book.add_format(dict(common,font_size=14,bg_color='#EDF4FA'))
        detail=book.add_format(dict(common,font_name='微软雅黑',font_size=11,num_format='@'))
        money=book.add_format(dict(common,font_name='微软雅黑',font_size=11,num_format='0.00'))
        amount=book.add_format(dict(common,num_format='0.00"元"'))
        title=book.add_format({'font_name':'楷体','font_size':18,'align':'center','valign':'vcenter','font_color':'#174F80'})
        heading=book.add_format({'font_name':'楷体','font_size':16,'align':'center','valign':'vcenter'})
        blank=book.add_format({'font_name':'楷体','font_size':12,'valign':'vcenter'})
        for col,width in enumerate(widths):sheet.set_column(col,col,width/256)
        for page,group in enumerate(groups):
            start=page*23
            for row,h in enumerate(heights[page]):sheet.set_row(start+row,h)
            def merge(row,left,right,value='',fmt=text):
                if left==right:sheet.write(start+row,left,value,fmt)
                else:sheet.merge_range(start+row,left,start+row,right,value,fmt)
            merge(0,1,12,str(options.get('company','')),title)
            merge(1,5,7,'费 用 报 销 单',heading);merge(1,8,12,str(options.get('date','')),blank)
            for row,left_label,left_value,right_label,right_value in [(2,'报销人',options.get('person',''),'报销部门',options.get('department','')),(3,'申请报销金额',float(total),'核定报销金额',float(decimal(options['approved'])) if str(options.get('approved','')).strip() else ''),(4,'收款方\n开户银行',options.get('bank',''),'收款方\n银行账号',options.get('account',''))]:
                merge(row,1,4,left_label);merge(row,5,6,left_value,amount if row==3 else text);merge(row,7,7,right_label);merge(row,8,12,right_value,money if row==3 else text)
            merge(5,1,4,'报销事由');merge(5,5,12,str(options.get('reason','')))
            merge(6,1,12,'',blank)
            for left,right,value in [(1,4,'报销项目'),(5,7,'发票号码'),(8,12,'价税合计')]:merge(7,left,right,value,label)
            for slot in range(10):
                r=group[slot] if slot<len(group) else None;row=8+slot
                summary='、'.join(i.get('name','') for i in r.get('items',[])) if r and options.get('summaries',True) else ''
                merge(row,1,4,summary,detail);merge(row,5,7,r['fields'].get('number','') if r else '',detail)
                merge(row,8,12,float(decimal(r['fields']['total'])) if r else '',money)
                if r:sheet.write_comment(start+row,8,'来源：'+Path(r.get('path','')).name+'\n'+'；'.join(r.get('warnings',[])))
            merge(18,1,7,'本 页 报 销 金 额 汇 总',label);merge(18,8,12,float(sum((decimal(r['fields']['total']) for r in group),Decimal(0))),money)
            merge(19,1,12,'',blank);merge(20,1,12,'审 批 项',label)
            for row,left,right in [(21,'领导审批','分管领导'),(22,'总经理','财务部')]:
                merge(row,1,4,left,detail);merge(row,5,6,'',detail);merge(row,7,7,right,detail);merge(row,8,12,'',detail)
        sheet.set_paper(9);sheet.set_portrait();sheet.set_margins(.2,.2,.25,.25);sheet.fit_to_pages(1,0)
        sheet.print_area(0,1,len(groups)*23-1,12);sheet.set_h_pagebreaks([23*i for i in range(1,len(groups))]);sheet.hide_gridlines(2)
