"""Create an anonymous presentation snapshot; no financial rules are invoked."""
from pathlib import Path
import base64,json,struct,zlib

def png():
    width,height=2000,900
    raw=bytearray()
    for y in range(height):
        raw.append(0)
        for x in range(width):
            color=(255,255,255)
            if (x in (160,161) and 100<y<790) or (y in (790,791) and 160<x<1850):color=(80,90,100)
            if any(left<x<left+260 and top<y<790 for left,top in ((360,500),(860,300),(1360,150))):color=(22,104,179)
            raw.extend(color)
    def chunk(kind,data):return struct.pack('>I',len(data))+kind+data+struct.pack('>I',zlib.crc32(kind+data)&0xffffffff)
    return b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',width,height,8,2,0,0,0))+chunk(b'IDAT',zlib.compress(raw))+chunk(b'IEND',b'')

def sample():
    blocks=[dict(kind='heading',level=2,text='可编辑正文与编号',number='（一）',anchor='body'),dict(kind='paragraph',text='合成测试正文 金额 0、-12.50、001234，日期 2025-12-31，时间 00:00:00，单位：元。',runs=[dict(text='合成测试正文 '),dict(text='金额 0、-12.50、001234，日期 2025-12-31，时间 00:00:00，单位：元。',bold=True)]),dict(kind='heading',level=3,text='三级项目',number='1. ',anchor='h3'),dict(kind='heading',level=4,text='四级项目',number='（1）',anchor='h4'),dict(kind='paragraph',text='风险与建议均为合成测试文字，不构成真实业务结论。'),dict(kind='image',png=base64.b64encode(png()).decode(),alt='合成图形 图片可复制 正文和表格可编辑'),dict(kind='table',rows=[[dict(text='项目',header=True),dict(text='金额',header=True)],[dict(text='合成单元格'),dict(text='12345.67')]]),dict(kind='heading',level=2,text='第二个二级项目',number='（二）',anchor='second'),dict(kind='paragraph',text='本节检查二级编号能连续、三级编号按父级重新开始。'),dict(kind='heading',level=3,text='三级重新开始',number='1. ',anchor='restart')]
    wide=[[dict(text='原行号',header=True)]+[dict(text='原列 '+str(c),header=True) for c in range(1,21)]]
    wide.extend([[dict(text=str(row))]+[dict(text=f'R{row}C{col}') for col in range(1,21)] for row in range(1,18)])
    return dict(schemaVersion=1,cover=dict(company='匿名Word兼容测试企业',fields=[dict(label='财务资料期间',value='2025年12月份'),dict(label='发票资料期间',value='2025-12-01 至 2025-12-31'),dict(label='出具日期',value='2026年10月26日')],note='本文件为匿名合成排版样本，用于核对Word与WPS的编辑、目录和宽表。'),sections=[dict(id='summary',number='一、',title='经营优势与亮点',context='合成测试内容 · 非真实财务报告',blocks=blocks),dict(id='appendix',number='二、',title='附件 上传资料与数据表',context='合成工作表 全部17行20列 保留原坐标',blocks=[dict(kind='heading',level=2,text='宽表完整展示',number='（一）',anchor='wide'),dict(kind='table',rows=wide)])])

if __name__=='__main__':
    import sys
    output=Path(sys.argv[1]);output.parent.mkdir(parents=True,exist_ok=True)
    with output.open('x',encoding='utf8') as f:json.dump(sample(),f,ensure_ascii=False)
