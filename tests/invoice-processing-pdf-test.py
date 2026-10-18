"""Real PDFium merge/N-up roundtrip with synthetic PDFs and source hash checks."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import tempfile


def pdf(path, texts):
    objects = [b"<< /Type /Catalog /Pages 2 0 R >>", b"",
               b"<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>"]
    kids = []
    for text in texts:
        page_id = len(objects) + 1
        content_id = page_id + 1
        kids.append(f"{page_id} 0 R")
        objects.append((f"<< /Type /Page /Parent 2 0 R /MediaBox [0 0 595 842] "
                        f"/Resources << /Font << /F1 3 0 R >> >> /Contents {content_id} 0 R >>").encode())
        stream = f"BT /F1 12 Tf 50 700 Td ({text}) Tj ET".encode()
        objects.append(f"<< /Length {len(stream)} >>\nstream\n".encode() + stream + b"\nendstream")
    objects[1] = f"<< /Type /Pages /Kids [{' '.join(kids)}] /Count {len(kids)} >>".encode()
    data = bytearray(b"%PDF-1.4\n")
    offsets = [0]
    for index, body in enumerate(objects, 1):
        offsets.append(len(data))
        data += f"{index} 0 obj\n".encode() + body + b"\nendobj\n"
    xref = len(data)
    data += f"xref\n0 {len(offsets)}\n0000000000 65535 f \n".encode()
    data += b"".join(f"{offset:010} 00000 n \n".encode() for offset in offsets[1:])
    data += f"trailer\n<< /Size {len(offsets)} /Root 1 0 R >>\nstartxref\n{xref}\n%%EOF".encode()
    path.write_bytes(data)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--worker", required=True, type=Path)
    parser.add_argument("--pdf-parser", required=True, type=Path)
    parser.add_argument("--pdfium", required=True, type=Path)
    parser.add_argument("--qt-bin", required=True, type=Path)
    parser.add_argument("--mingw-bin", required=True, type=Path)
    parser.add_argument("--evidence", required=True, type=Path)
    args = parser.parse_args()
    env = dict(os.environ, SYY_PDFIUM_PATH=str(args.pdfium.resolve()))
    env["PATH"] = str(args.qt_bin) + os.pathsep + str(args.mingw_bin) + os.pathsep + env["PATH"]
    args.evidence.mkdir(parents=True, exist_ok=True)
    results = []
    def call(request):
        request.update(schemaVersion=1, requestId="synthetic-invoice-batch")
        run = subprocess.run([str(args.worker.resolve())], input=json.dumps(request).encode(),
                             env=env, capture_output=True, timeout=20)
        result = json.loads(run.stdout)
        assert result["requestId"] == request["requestId"]
        assert run.returncode == (0 if result["ok"] else 1), (run.returncode, result)
        return result
    with tempfile.TemporaryDirectory(prefix="invoice-pdf-test-") as temporary:
        root = Path(temporary)
        a, b = root / "synthetic-a.pdf", root / "synthetic-b.pdf"
        pdf(a, ["Invoice A 12345.67", "Invoice A page 2"])
        pdf(b, ["Invoice B -25.50"])
        original = {p: hashlib.sha256(p.read_bytes()).hexdigest() for p in (a, b)}
        inputs = [str(a), str(b)]
        info = call(dict(operation="inspect", inputs=inputs))
        assert info["ok"] and info["pages"] == 3 and [i["pages"] for i in info["files"]] == [2, 1]
        results.append("PASS: inspect actual multi-page PDF files")
        for nup, landscape in [(1, False), (2, False), (2, True), (4, False), (4, True)]:
            output = args.evidence.resolve() / f"merge-{nup}-{int(landscape)}.pdf"
            assert not output.exists(), "Use a new evidence directory; do not overwrite earlier evidence"
            result = call(dict(operation="merge", inputs=inputs, output=str(output),
                               pagesPerSheet=nup, landscape=landscape))
            assert result["ok"] and result["pages"] == (3 + nup - 1) // nup, result
            parsed = subprocess.run([str(args.pdf_parser.resolve())],
                input=json.dumps(dict(schemaVersion=1, requestId="readback", path=str(output))).encode(),
                env=env, capture_output=True, timeout=20)
            content = json.loads(parsed.stdout)
            assert parsed.returncode == 0, content
            serialized = json.dumps(content)
            assert "12345.67" in serialized and "-25.50" in serialized and "page 2" in serialized, content
            results.append(f"PASS: {nup}-up landscape={landscape}, source text/amounts preserved")
        bad = root / "broken.pdf"
        bad.write_bytes(b"broken")
        ofd = root / "unsupported.ofd"
        ofd.write_bytes(b"unsupported")
        for name, paths, per_page in [("duplicate", [str(a), str(a)], 1),
                                      ("corrupt", [str(a), str(bad)], 1),
                                      ("OFD", [str(ofd)], 1),
                                      ("invalid-layout", inputs, 3)]:
            output = root / f"{name}.pdf"
            response = call(dict(operation="merge", inputs=paths, output=str(output), pagesPerSheet=per_page))
            assert not response["ok"] and not output.exists()
            results.append(f"PASS: {name} rejected without partial output")
        assert not call(dict(operation="merge", inputs=inputs, output=str(a)))["ok"]
        assert not call(dict(operation="merge", inputs=inputs, output=str(root / "missing" / "out.pdf")))["ok"]
        assert all(hashlib.sha256(p.read_bytes()).hexdigest() == digest for p, digest in original.items())
        results.append("PASS: existing output/unwritable directory rejected; all input hashes unchanged")
    (args.evidence / "results.json").write_text(json.dumps(results, indent=2), encoding="utf-8")
    print("\n".join(results))


if __name__ == "__main__":
    main()
