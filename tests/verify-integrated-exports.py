import json
import sys
import xml.etree.ElementTree as element_tree
import zipfile
from hashlib import sha256
from pathlib import Path


def verify(record_path):
    record = json.loads(Path(record_path).read_text(encoding="utf-8-sig"))
    assert record["status"] == "passed"
    assert {(report["type"], report["format"]) for report in record["reports"]} == {
        ("financial", "html"), ("financial", "pptx"), ("tax", "html"), ("tax", "pptx")
    }
    results = []
    for report in record["reports"]:
        report_path = Path(report["path"])
        content = report_path.read_bytes()
        assert len(content) > 1024
        result = {"type": report["type"], "format": report["format"],
                  "bytes": len(content), "sha256": sha256(content).hexdigest()}
        if report["format"] == "html":
            assert "<html" in content.decode("utf-8-sig").lower()
        else:
            with zipfile.ZipFile(report_path) as archive:
                assert archive.testzip() is None
                presentation = element_tree.fromstring(archive.read("ppt/presentation.xml"))
                relations = element_tree.fromstring(archive.read("ppt/_rels/presentation.xml.rels"))
                by_id = {relation.attrib["Id"]: relation.attrib["Target"] for relation in relations}
                slides = presentation.find("{http://schemas.openxmlformats.org/presentationml/2006/main}sldIdLst")
                targets = [by_id[slide.attrib["{http://schemas.openxmlformats.org/officeDocument/2006/relationships}id"]]
                           for slide in slides]
                assert len(targets) >= 5
                for index, target in enumerate(targets):
                    style = index % 5
                    assert (f"mixed-{style}/" in target) if style else ("mixed-" not in target)
                    assert f"ppt/{target}" in archive.namelist()
                for filename in archive.namelist():
                    if filename.endswith((".xml", ".rels")):
                        element_tree.fromstring(archive.read(filename))
                result.update(slides=len(targets), zipXmlValid=True, fiveStylesCycledByPage=True)
        results.append(result)
    return {"status": "passed", "reports": results}


if __name__ == "__main__":
    result = verify(sys.argv[1])
    output = json.dumps(result, ensure_ascii=False, indent=2)
    if len(sys.argv) > 2:
        Path(sys.argv[2]).write_text(output, encoding="utf-8")
    print(output)
