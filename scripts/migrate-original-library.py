"""Import the owner's original document library without reading account data.

Original Office bytes are preserved; misleading .xml/.zip Office extensions are
corrected in the output name only. Article source ZIPs are retained, but an
article is marked readable only when an exported HTML or PDF file is supplied.
"""
import argparse
import hashlib
import json
from pathlib import Path, PurePosixPath
import re
import sqlite3
import zipfile


TEMPLATE_NAMES = {
    'bmxy': '保密协议书', 'ddspd': '员工调动审批单', 'glryjxkh': '管理人员考核表',
    'grcns': '个人承诺函', 'gwjbxzfa': '岗位级别薪资方案', 'gzzdqrb': '规章制度确认表',
    'jcldhttzs': '终止劳动合同通知书', 'jjht': '居间合同', 'jkht': '借款合同',
    'jsryjxkh': '技术人员考核表', 'jxkhglbf': '绩效考核管理办法', 'jyxzxy': '竞业限制协议',
    'kpjdht': '开票加点销售合同', 'ldht': '劳动合同（算税填充模板）', 'ldhtys': '劳动合同范本',
    'lqtzs': '新员工录用通知书', 'lwht': '劳务合同', 'msjlb': '面试记录表',
    'rzdjb': '入职登记表', 'singlesj': '收据', 'xsht': '销售合同',
    'xsryjxkh': '业务人员考核表', 'xsryxzglbf': '销售人员薪资绩效管理办法',
    'xzryjxkh': '普通职员考核表', 'xzzdjxzbz': '薪资制度及薪资标准',
    'ygsc': '员工手册', 'ypdjb': '应聘登记表', 'zcht': '租车协议',
    'zfht': '租房合同', 'zztj': '录用转正条件确认函',
    'gzplcl': '批量工资规划原表', 'gzzycs': '逐月工资测算原表（仅模板）',
    'jz': '企业减资原表', 'gk': '建筑业挂靠原表', 'lwbc': '劳务报酬原表',
    'fpdc': '发票导出原表', 'fpdzdmx': '电子发票单明细原表', 'fpdzmxs': '电子发票多明细原表',
    'fplsdmx': '发票联式单明细原表', 'fplsmxs': '发票联式多明细原表',
    'mailset': '邮件设置原版说明', 'spzsbg': '商品知识报告原表',
}
for direction, label in [('h', '横版'), ('v', '竖版')]:
    TEMPLATE_NAMES['bxd_' + direction] = '费用报销单（' + label + '）'
    for count in range(1, 11):
        TEMPLATE_NAMES[f'bxd_{direction}_mx_{count}'] = f'费用报销明细单（{label}，{count}行）'

TEMPLATE_SCENARIOS = {
    'ldht': ['salary', 'annual-planning', 'batch-planning', 'multi-source-income', 'people-planning', 'income-forms'],
    'jcldhttzs': ['severance'], 'gzplcl': ['batch-planning', 'people-planning'],
    'gzzycs': ['salary'], 'lwbc': ['labor', 'labor-settlement', 'labor-net', 'internet-labor'],
    'lwht': ['labor', 'labor-settlement', 'labor-net', 'personal-business', 'personal-business-net', 'internet-labor'],
    'jkht': ['loan-personal', 'loan-corporate'], 'jjht': ['intermediary'],
    'kpjdht': ['invoice-uplift'], 'xsht': ['invoice-general', 'invoice-small', 'procurement', 'personal-business'],
    'zfht': ['property-rental'], 'singlesj': ['property-rental', 'personal-business'],
    'zcht': ['vehicle-rental'], 'gk': ['affiliation'], 'jz': ['capital-reduction'],
}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def office_extension(data, fallback):
    import io
    if data.startswith(b'PK\x03\x04'):
        with zipfile.ZipFile(io.BytesIO(data)) as archive:
            names = set(archive.namelist())
            if 'word/document.xml' in names:
                return 'docx'
            if 'xl/workbook.xml' in names:
                return 'xlsx'
            if 'ppt/presentation.xml' in names:
                return 'pptx'
    return fallback.lower().lstrip('.')


def safe_member(member):
    name = member.filename
    if not member.flag_bits & 0x800:
        try:
            name = name.encode('cp437').decode('gb18030')
        except (UnicodeError, LookupError):
            pass
    path = PurePosixPath(name.replace('\\', '/'))
    if path.is_absolute() or '..' in path.parts or ':' in str(path) or (member.external_attr >> 16) & 0o170000 == 0o120000:
        raise ValueError('Unsafe archive path')
    if member.file_size > 128 * 1024 * 1024:
        raise ValueError('Archive member exceeds document limit')
    return path


def migrate(source, downloads, output, decoded=None):
    output.mkdir(parents=True, exist_ok=True)
    if (output / 'index.json').exists():
        raise ValueError('Output already has an index; use a new output directory to preserve the prior package')
    connection = sqlite3.connect((source / 'bsyycw.db').as_uri() + '?mode=ro', uri=True)
    articles = connection.execute('select name,no,subno,filename from cswk').fetchall()
    supplements = dict(connection.execute('select name,describe from htxx').fetchall())
    versions = dict(connection.execute("select name,version from data_version where name in ('cswk','htxx')").fetchall())
    connection.close()
    entries, files, exclusions = [], {}, []

    def write(relative, data):
        target = output / relative
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(data)
        files[relative] = digest(data)

    def entry(path, title, group, category, original, scenarios=None, note='', preview=''):
        item = {'id': 'doc-' + digest(original.encode('utf-8'))[:16], 'title': title,
                'collection': 'contracts', 'group': group, 'category': category,
                'path': path, 'format': Path(path).suffix[1:].upper(), 'status': 'ready',
                'source': original, 'sha256': files[path], 'preview': preview,
                'scenarios': scenarios or [], 'note': note}
        entries.append(item)

    contract_root = source / 'htxx'
    for original in sorted(contract_root.rglob('*')):
        if not original.is_file():
            continue
        relative = original.relative_to(contract_root)
        if original.name.startswith('~$'):
            exclusions.append({'source': 'htxx/' + relative.as_posix(), 'reason': 'Office owner temporary file'})
            continue
        destination = 'contracts/' + relative.as_posix()
        write(destination, original.read_bytes())
        if original.suffix.lower() in ('.png', '.jpg', '.jpeg'):
            continue
        category = relative.parts[0] if len(relative.parts) > 1 else '其他资料'
        match = re.match(r'【([^】]+)】(.*)', category)
        group = match.group(1) if match else '其他资料'
        preview_path = original.with_suffix('.png')
        preview = 'contracts/' + preview_path.relative_to(contract_root).as_posix() if preview_path.exists() else ''
        title = supplements.get(original.stem, original.stem) if original.suffix.lower() == '.zip' else original.stem
        entry(destination, title, group, category, 'htxx/' + relative.as_posix(), preview=preview)

        # Preserve each original bundle and make its documents individually reachable.
        if original.suffix.lower() == '.zip':
            with zipfile.ZipFile(original) as archive:
                if archive.testzip() is not None:
                    raise ValueError('Damaged source archive: ' + str(relative))
                for member in archive.infolist():
                    if member.is_dir():
                        continue
                    member_path = safe_member(member)
                    if member_path.name.startswith('~$'):
                        continue
                    data = archive.read(member)
                    extracted = 'supplements/' + original.stem + '/' + str(member_path)
                    write(extracted, data)
                    if member_path.suffix.lower() in ('.png', '.jpg', '.jpeg'):
                        continue
                    entry(extracted, member_path.stem, '补充资料', title,
                          'htxx/' + relative.as_posix() + '::' + member.filename,
                          note='收录于“' + title + '”原版资料包')

    for original in sorted((source / 'hts').iterdir()):
        if not original.is_file() or original.name.startswith('~$'):
            continue
        data = original.read_bytes()
        extension = office_extension(data, original.suffix)
        title = TEMPLATE_NAMES.get(original.stem, original.stem)
        destination = 'templates/' + title + '.' + extension
        write(destination, data)
        note = '原版表格，按文件原有口径填写。' if extension in ('xls', 'xlsx') else '原版模板，可打开或另存为副本。'
        if original.suffix == '.zip':
            note = '原版合同填充模板；保留原占位字段，当前不自动代填。'
        if original.stem == 'gzzycs':
            note = '仅保留原始表格；逐月专用计算源码仍缺失。'
        entry(destination, title, '原版模板', '原版合同与报表模板', 'hts/' + original.name,
              TEMPLATE_SCENARIOS.get(original.stem, []), note)

    categories = {str(number): name for name, number, subnumber, filename in articles if str(subnumber) == '0'}
    for title, number, subnumber, filename in articles:
        if str(subnumber) == '0':
            continue
        archive = downloads / (filename + '.zip')
        if not archive.exists():
            raise ValueError('Missing article source package: ' + filename)
        raw_path = 'original-articles/' + archive.name
        write(raw_path, archive.read_bytes())
        html_path = 'articles/' + filename + '/index.html'
        item = {'id': 'article-' + filename, 'title': title, 'collection': 'articles',
                'group': '财税文库', 'category': categories[str(number)], 'format': 'HTML',
                'path': html_path, 'status': 'source-required', 'sourcePackage': raw_path,
                'sourceFilename': filename, 'sourceSha256': files[raw_path],
                'order': int(number) * 1000 + int(subnumber),
                'note': '已保存原版资料包；正文需原软件导出后接入。'}
        exported = decoded / filename if decoded else None
        if exported and (exported / 'index.html').is_file():
            for file in exported.rglob('*'):
                if file.is_file():
                    write('articles/' + filename + '/' + file.relative_to(exported).as_posix(), file.read_bytes())
            item.update(status='ready', sha256=files[html_path], note='原版文章，按原文口径阅读。')
        elif exported and (exported / 'index.pdf').is_file():
            data = (exported / 'index.pdf').read_bytes()
            if not data.startswith(b'%PDF-'):
                raise ValueError('Article export is not a PDF: ' + filename)
            pdf_path = 'articles/' + filename + '/index.pdf'
            write(pdf_path, data)
            item.update(path=pdf_path, format='PDF', status='ready', sha256=files[pdf_path],
                        note='原软件导出的 PDF 正文；通过本机 PDF 阅读器打开，文字和图片保留原样。')
        entries.append(item)

    related = {
        'salary': ['【合同协议】劳务劳动合同'], 'bonus': ['【制度】企业薪酬管理'],
        'salary-bonus': ['【制度】企业薪酬管理'], 'allocation': ['【制度】企业薪酬管理'],
        'annual-planning': ['【制度】企业薪酬管理'], 'bonus-planning': ['【制度】企业薪酬管理'],
        'batch-planning': ['【制度】企业薪酬管理'], 'salary-raise': ['【制度】企业薪酬管理'],
        'boss-income': ['【制度】企业薪酬管理'], 'multi-source-income': ['【合同协议】劳务劳动合同'],
        'people-planning': ['【制度】企业薪酬管理'], 'income-forms': ['【制度】企业薪酬管理'],
        'severance': ['【制度】离职管理制度'],
        'equity-structure': ['【股权】股权设计方案', '【股权】股权分配方案'],
        'equity-income': ['【股权】股权转让方案'], 'dividend': ['【股权】股权分配方案'],
        'business-entity': ['【资料】个人独资企业相关资料'],
        'capital-assessment': ['【股权】投资入股协议及各行业加盟合同'],
        'capital-reduction': ['【合同协议】企业注销减资流程协议'],
        'company-closure': ['【合同协议】企业注销减资流程协议'],
        'intermediary': ['【合同协议】居间费协议'], 'invoice-uplift': ['【合同协议】购销合同'],
        'invoice-general': ['【合同协议】购销合同'], 'invoice-small': ['【合同协议】购销合同'],
        'procurement': ['【合同协议】采购合同'], 'loan-personal': ['【合同协议】借款协议'],
        'loan-corporate': ['【合同协议】借款协议'], 'affiliation': ['【合同协议】建设工程合同'],
        'property-rental': ['【合同协议】租房合同'], 'vehicle-rental': ['【合同协议】买卖车、租车、二手车协议'],
        'vehicle-purchase': ['【合同协议】买卖车、租车、二手车协议'],
        'vehicle-sale': ['【合同协议】买卖车、租车、二手车协议'],
    }
    for scenario in ['labor', 'labor-settlement', 'labor-net', 'internet-labor', 'personal-business', 'personal-business-net']:
        related[scenario] = ['【合同协议】劳务劳动合同']
    known_categories = {item['category'] for item in entries if item['collection'] == 'contracts'}
    assert all(category in known_categories for values in related.values() for category in values)
    manifest = {'schemaVersion': 1, 'sourceProduct': '岁月财税专家 v2.99', 'sourceVersions': versions,
                'entries': entries, 'relatedCategories': related, 'files': files, 'exclusions': exclusions}
    (output / 'index.json').write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    print(json.dumps({'entries': len(entries), 'files': len(files),
                      'contractsAndTemplates': sum(x['collection'] == 'contracts' for x in entries),
                      'articleTitles': sum(x['collection'] == 'articles' for x in entries),
                      'readableArticles': sum(x['collection'] == 'articles' and x['status'] == 'ready' for x in entries)}, ensure_ascii=False))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source-dir', required=True, type=Path)
    parser.add_argument('--articles-dir', required=True, type=Path)
    parser.add_argument('--decoded-articles-dir', type=Path)
    parser.add_argument('--output', required=True, type=Path)
    args = parser.parse_args()
    migrate(args.source_dir.resolve(), args.articles_dir.resolve(), args.output.resolve(), args.decoded_articles_dir)
