"""Write a fresh synthetic, selectable CJK PDF. No font file or original PDF is copied."""
import hashlib
import importlib.util
import json
from pathlib import Path


def write_pdf(path, pages):
    objects = []
    def add(raw):
        objects.append(raw)
        return len(objects)
    def stream(data):
        return b"<< /Length " + str(len(data)).encode() + b" >>\nstream\n" + data + b"\nendstream"
    add(b"<< /Type /Catalog /Pages 2 0 R >>")
    add(b"")
    chars = sorted({char for segments in pages for row in segments for char in row["text"]})
    maps = []
    for offset in range(0, len(chars), 80):
        group = chars[offset:offset + 80]
        pairs = ["<%04X> <%04X>" % (ord(char), ord(char)) for char in group]
        maps.append(f"{len(pairs)} beginbfchar\n" + "\n".join(pairs) + "\nendbfchar\n")
    cmap = ("/CIDInit /ProcSet findresource begin\n12 dict begin\nbegincmap\n"
            "/CIDSystemInfo << /Registry (Adobe) /Ordering (UCS) /Supplement 0 >> def\n"
            "/CMapName /GateUnicode def\n/CMapType 2 def\n"
            "1 begincodespacerange\n<0000> <FFFF>\nendcodespacerange\n"
            + "".join(maps) + "endcmap\nCMapName currentdict /CMap defineresource pop\nend\nend").encode()
    add(stream(cmap))
    add(b"<< /Type /Font /Subtype /Type0 /BaseFont /STSong-Light /Encoding /Identity-H "
        b"/DescendantFonts [5 0 R] /ToUnicode 3 0 R >>")
    add(b"<< /Type /Font /Subtype /CIDFontType0 /BaseFont /STSong-Light /DW 1000 "
        b"/CIDSystemInfo << /Registry (Adobe) /Ordering (GB1) /Supplement 4 >> >>")
    ids = []
    for segments in pages:
        commands = []
        for row in segments:
            text = row['text']
            font_size = max(1, row['top'] - row['bottom'])
            scale = (row['right'] - row['left']) * 100 / (len(text) * font_size)
            commands.append(f"BT /F {font_size:g} Tf {scale:g} Tz 1 0 0 1 {row['left']:g} {row['bottom']:g} Tm <{text.encode('utf-16be').hex()}> Tj ET")
        content = add(stream("\n".join(commands).encode("ascii")))
        ids.append(add(f"<< /Type /Page /Parent 2 0 R /MediaBox [0 0 700 850] /Resources << /Font << /F 4 0 R >> >> /Contents {content} 0 R >>".encode()))
    objects[1] = ("<< /Type /Pages /Count %d /Kids [%s] >>" % (len(ids), " ".join(f"{i} 0 R" for i in ids))).encode()
    buf = bytearray(b"%PDF-1.4\n"); offsets = [0]
    for i, obj in enumerate(objects, 1):
        offsets.append(len(buf)); buf.extend(f"{i} 0 obj\n".encode() + obj + b"\nendobj\n")
    start = len(buf)
    buf.extend(f"xref\n0 {len(offsets)}\n0000000000 65535 f \n".encode())
    for pos in offsets[1:]:
        buf.extend(f"{pos:010d} 00000 n \n".encode())
    buf.extend(f"trailer\n<< /Size {len(offsets)} /Root 1 0 R >>\nstartxref\n{start}\n%%EOF\n".encode())
    path.write_bytes(buf)


def physical_cases(runner, folder, fixture_worker, probe):
    """Exercise the real parser DLL/process rather than the synthetic segment seam alone."""
    import subprocess
    from .report_tools import MissingTool
    env = runner.environment(32)[0]
    runtime = Path(runner.config.get("runtime", ""))
    parser_dir = runtime / "runtime/native64"
    parser = (parser_dir if parser_dir.is_dir() else runtime) / "pdf-parser.exe"
    if not parser.is_file():
        raise MissingTool("Configure a real product runtime containing pdf-parser.exe")
    spec = importlib.util.spec_from_file_location("gate_report_batch", runner.repo / "app/report-center-batch.py")
    batch = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(batch)
    batch.configure_invoice_policy(json.loads((runner.repo / "tests/fixtures/invoice-header-policy.json").read_bytes()))
    env["SYY_PDF_PARSER_PATH"] = str(parser)
    request = json.dumps({"path": "synthetic-quarter.pdf", "requestId": "gate"}).encode()
    data = subprocess.run([str(fixture_worker)], input=request, capture_output=True, env=env,
                          cwd=folder, timeout=15, check=True, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    main = [p["segments"] for p in json.loads(data.stdout)["document"]["pages"]]
    for seg in main[1]:
        if seg["text"] == "利润表":
            seg["text"] = "利 润 表"
    appendix = []
    for (text, x, y) in [("利润表",130,805),("项目",40,700),("第一季度",110,700),("第二季度",200,700),
                          ("第三季度",300,700),("第四季度",400,700),("本年累计",500,700),
                          ("营业收入",40,650),("营业成本",40,620),("净利润",40,600)]:
        appendix.append(dict(text=text,left=x,right=x+len(text)*9,bottom=y,top=y+9))
    result = {"parserSha256": hashlib.sha256(parser.read_bytes()).hexdigest()}
    for label, pages, expected in (("two",main,True),("matrix-first",[main[0],appendix,main[1]],True),
                                    ("matrix-only",[main[0],appendix],False)):
        path = folder / ("generated-" + label + ".pdf")
        write_pdf(path, pages)
        state = json.loads(runner.execute([probe,path],env=env))
        result[label] = state
        if state["pages"] != len(pages) or state["parsed"] != expected or (expected and
                not (state.get("incomeOracle") and state.get("balanceOracle"))):
            raise AssertionError(f"Real {label} PDF mismatches independent row/value oracle: {state}")
        staged = batch.inspect_staged(batch.stage([str(path)], folder), runtime)
        plan = batch.selection_plan(staged["files"], analysis_roles=["balance", "profit"])
        state["rolesSelected"] = all(plan["selected"].get(role) == [0] for role in ("balance", "profit"))
        state["planReady"] = plan["ready"]
        if expected and not (state["rolesSelected"] and state["planReady"]):
            raise AssertionError(f"Recognized report failed the report center selection contract: {label}")
    for label, pages in (("balance", [main[0]]), ("income", [main[1]])):
        write_pdf(folder / (label + ".pdf"), pages)
    for names, ok in [(("balance",), False), (("income",), False), (("balance", "income"), True),
                      (("income", "balance"), True), (("balance", "balance"), False), (("income", "income"), False)]:
        files = [folder / (name + ".pdf") for name in names]
        state = json.loads(runner.execute([probe, *files], env=env))
        result["split-" + "-".join(names)] = state
        if state["pages"] != len(names) or state["parsed"] != ok or (ok and
                not (state.get("incomeOracle") and state.get("balanceOracle"))):
            raise AssertionError(f"Split PDF selection mismatch: {names} {state}")
    # Compact monthly export: pages and income columns reversed, equity
    # captions stacked on up to three baselines, and a later print date.
    compact = compact_monthly(main)
    path = folder / 'compact-monthly.pdf'
    write_pdf(path, compact)
    state = json.loads(runner.execute([probe,path],env=env))
    data = batch.inspect_staged(batch.stage([str(path)], folder), runtime)
    info = data['files'][0]['inspection']
    plan = batch.selection_plan(data['files'], analysis_roles=['balance', 'profit'])
    state['periodOnly'] = info.get('period') == '2031-03-31'
    state['issuer'] = info.get('companies') == ['合成测试有限公司']
    state['planReady'] = plan['ready'] and all(plan['selected'].get(k) == [0] for k in ('balance','profit'))
    result['compact-monthly'] = state
    if state['pages'] != 2 or not all(state.get(k) for k in (
            'parsed','incomeOracle','balanceOracle','compactColumns','equityOracle','periodOnly','issuer','planReady')):
        raise AssertionError(f'Compact monthly fixture mismatch: {state}')
    return result


def compact_monthly(main):
    def cell(text, x, y):
        return dict(text=text, left=x, right=x+8*len(text), bottom=y, top=y+8)
    pages = []
    for idx in (1, 0):
        page = [cell('利润表' if idx else '资产负债表', 240, 815),
                cell('2031-03' if idx else '2031-03-31', 230, 798),
                cell('核算单位：合成测试有限公司', 55, 780),cell('单位：元', 500, 780)]
        for item in main[idx]:
            text, x, y = item['text'], item['left'], item['bottom']
            if y > 760:
                continue
            if not idx and y == 740 - 16 * 12:
                y -= 10  # The final printed row is taller than the single-line rows.
                item = dict(item, bottom=y, top=y+8)
            if idx and text in ('本月金额','本年累计金额'):
                page.append(dict(item, text='本年累计金额' if x < 510 else '本月金额'))
            elif idx and 448 < x < 510 and text == '-100.00':
                page.append(dict(item, text='-250.00'))
            elif not idx and text == '实收资本':
                page.extend([cell('实收资本（或股本', 320, y+5), cell('）', 315, y-5)])
            elif not idx and text == '所有者权益（或股东权益）合计':
                page.extend([cell('所有者权益', 328, y+5), cell('（或股东权益）合计', 315, y-5)])
            elif not idx and text == '负债和所有者权益（或股东权益）总':
                page.extend([cell('负债和所', 344, y+10),cell('有者权益（或股东权', 314, y),
                             cell('益）总计', 314, y-10)])
            elif not idx and text == '计':
                continue
            else:
                page.append(item)
        page.append(cell('打印日期：2031-04-03', 450, 480))
        pages.append(page)
    return pages
