"""Reimbursement cover and attachments from the same selected record snapshot."""
import json,os,subprocess
from pathlib import Path
from decimal import Decimal
from xml.sax.saxutils import escape
from invoicebatch_model import decimal,validate_records

def prepare(records,options):
    validate_records(records)
    for r in records:
        value=decimal(r['fields'].get('total',''))
        if r.get('requiresSplit') or value is None or value!=value.quantize(Decimal('.01')):
            raise ValueError('参与票据存在缺失或无效价税合计，请先核对；同文件多票请拆分')
    total=sum((decimal(r['fields']['total']) for r in records),Decimal(0))
    if abs(total)>=Decimal('1e12'):raise ValueError('报销金额超过本次导出范围')
    approved=str(options.get('approved','')).strip()
    if approved and (decimal(approved) is None or decimal(approved)!=decimal(approved).quantize(Decimal('.01'))):raise ValueError('核定金额须为两位小数金额或留空')
    if any(len(str(v))>500 for v in options.values()):raise ValueError('报销信息过长，请限制每项500字以内')
    if len(str(options.get('company','')))>32:raise ValueError('公司名称超过32字，请使用可显示的公司简称')
    return total

def export_reimbursement(records,root,options,request):
    from reportlab.pdfgen import canvas
    from reportlab.pdfbase import pdfmetrics
    from reportlab.pdfbase.ttfonts import TTFont
    from reportlab.lib.styles import ParagraphStyle
    from reportlab.platypus import Paragraph,Table,TableStyle
    from reportlab.lib import colors
    from pypdf import PdfReader,PdfWriter
    total=prepare(records,options);root=Path(root)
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
    import xlsxwriter
    with xlsxwriter.Workbook(str(path),{'strings_to_formulas':False,'strings_to_urls':False}) as book:
        sheet=book.add_worksheet('费用报销单');text=book.add_format({'border':1,'text_wrap':True,'num_format':'@'});money=book.add_format({'border':1,'num_format':'0.00'});title=book.add_format({'bold':True,'align':'center','font_size':16})
        sheet.set_column(0,0,26);sheet.set_column(1,1,32);sheet.set_column(2,2,26);sheet.set_column(3,3,32)
        sheet.merge_range(0,0,0,3,str(options.get('company','')),title);sheet.merge_range(1,0,1,3,'费用报销单',title)
        rows=[['报销人',options.get('person',''),'报销部门',options.get('department','')],['报销日期',options.get('date',''),'申请报销金额',float(total)],['收款方开户银行',options.get('bank',''),'收款方银行账号',options.get('account','')],['报销事由',options.get('reason',''),'核定金额',options.get('approved','')]]
        for row,values in enumerate(rows,2):
            for col,value in enumerate(values):
                if isinstance(value,float):sheet.write_number(row,col,value,money)
                else:sheet.write_string(row,col,str(value),text)
        for col,label in enumerate(['报销项目','发票号码','价税合计（元）','核对提示']):sheet.write_string(7,col,label,text)
        for row,r in enumerate(records,8):
            sheet.write_string(row,0,'、'.join(i.get('name','') for i in r.get('items',[])),text);sheet.write_string(row,1,r['fields'].get('number',''),text);sheet.write_number(row,2,float(decimal(r['fields']['total'])),money);sheet.write_string(row,3,'；'.join(r.get('warnings',[])),text)
        end=8+len(records);sheet.write_string(end,1,'报销金额汇总',text);sheet.write_number(end,2,float(total),money)
        for col,label in enumerate(['领导审批','分管领导','总经理','财务部']):sheet.write_string(end+2,col,label,text);sheet.write_blank(end+3,col,None,text)
        sheet.set_row(end+3,55);sheet.set_paper(9);sheet.fit_to_pages(1,0);sheet.repeat_rows(7);sheet.set_print_scale(85)
