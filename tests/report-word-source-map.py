"""Prove the finite, approved text transformations between frozen collector versions.

This is a migration oracle for the accepted anonymous reference, not a normalizer
for arbitrary business numbers. Full text and original block indices stay in the
private output; the committed evidence contains only identities and counts.
"""
from pathlib import Path
import argparse
import hashlib
import json
import re

p = argparse.ArgumentParser()
p.add_argument("old", type=Path)
p.add_argument("new", type=Path)
p.add_argument("output", type=Path)
a = p.parse_args()
old = json.loads(a.old.read_text(encoding="utf8"))
new = json.loads(a.new.read_text(encoding="utf8"))
assert [s["id"] for s in old["sections"]] == [s["id"] for s in new["sections"]]
mapping = []
changes = {}
final_markers = new["audit"]["presentationMarkers"]
assert final_markers in (13, 43), "Unknown frozen-reference normalization scope"
complete = final_markers == 43
badge_indices = (11,14,17,20,23,37,42,50,62,81,101,110,113,125,134,143,153,166,194,208,222,250,258,270,286,294,302,315,331,343,375,392,402,404,422,432,442,459,467,501)
if not complete:
    badge_indices = badge_indices[:10]
for before, after in zip(old["sections"], new["sections"]):
    sid = before["id"]
    left = [(i, b) for i, b in enumerate(before["blocks"]) if b["kind"] in ("paragraph", "heading")]
    right = [(i, b) for i, b in enumerate(after["blocks"]) if b["kind"] in ("paragraph", "heading")]
    cursor = 0
    badges = 0
    merged_next = set()
    for pos, (index, block) in enumerate(left):
        if sid == "financial" and pos in (1, 2) or index in merged_next:
            continue
        reason = "identical"
        consumed = [index]
        text = block["text"]
        kind = block["kind"]
        level = block.get("level")
        if sid == "financial" and pos == 0:
            assert all(b["kind"] == "paragraph" for _, b in left[:3])
            text = " · ".join(b["text"] for _, b in left[:3])
            consumed = [i for i, _ in left[:3]]
            reason = "three-header-paragraphs-merged"
        elif sid == "closure" and index in badge_indices:
            # Every removed marker must lead directly to a corresponding source
            # heading. Other ordinary numeric paragraphs cannot be discarded.
            assert kind == "paragraph" and text in ("1", "2", "3", "4", "5")
            assert badges < len(badge_indices) and pos + 1 < len(left)
            assert left[pos + 1][1]["kind"] == "heading"
            if badges < 10:
                assert int(text) == badges % 5 + 1
            badges += 1
            mapping.append(dict(section=sid, oldBlocks=[index], oldText=text,
                                newBlocks=[], reason="decorative-badge-replaced-by-native-numbering"))
            changes["standalone-badge"] = changes.get("standalone-badge", 0) + 1
            continue
        elif complete and sid == "tax" and index in (18, 20, 27, 29):
            following_index, following = left[pos + 1]
            assert kind == following["kind"] == "paragraph" and text in ("1", "2")
            text = text + ". " + following["text"]
            consumed.append(following_index)
            merged_next.add(following_index)
            reason = "business-list-number-and-original-paragraph-joined"
        elif sid == "financial" and kind == "paragraph" and re.match(r"^1\.[12]\.[123]、", text):
            assert block.get("runs", [{}])[0].get("bold") is True
            text = re.sub(r"^1\.[12]\.[123]、", "", text)
            kind, level = "heading", 4
            reason = "financial-bold-subheading-promoted"
        elif kind == "heading" and sid in ("financial", "closure"):
            lookahead = r"分配|[^\d\s年月日元万亿%％倍分/]" if complete else r"[^\d\s年月日元万亿%％倍分/]"
            stripped = re.sub(r"^\d+\.\d+(?:[、.．]\s*|\s+(?=" + lookahead + r"))", "", text)
            if stripped != text:
                text, reason = stripped, "old-heading-counter-replaced-by-native-numbering"
            elif sid == "closure" and re.match(r"^[123] (资产变现|剩余68,000\.00元|盈余公积)", text):
                text = text[2:]
                reason = "inline-badge-replaced-by-native-numbering"
        elif sid == "tax" and kind == "paragraph" and re.fullmatch(r"0%行业范围: (20%~40%|2%左右|10%~30%)100%", text):
            text = "0% | " + text[2:-4] + " | 100%"
            reason = "range-separators-added"
        target_index, target = right[cursor]
        assert (target["kind"], target["text"], target.get("level")) == (kind, text, level), (sid, index, reason)
        mapping.append(dict(section=sid, oldBlocks=consumed,
                            oldText=[before["blocks"][i]["text"] for i in consumed],
                            newBlocks=[target_index], newText=target["text"], reason=reason))
        changes[reason] = changes.get(reason, 0) + 1
        cursor += 1
    assert cursor == len(right), sid
    if sid == "closure":
        assert badges == len(badge_indices)
assert changes["financial-bold-subheading-promoted"] == 5
assert changes["three-header-paragraphs-merged"] == 1
assert changes["standalone-badge"] == len(badge_indices)
assert changes["inline-badge-replaced-by-native-numbering"] == 3
assert changes["range-separators-added"] == 3
assert changes.get("business-list-number-and-original-paragraph-joined", 0) == (4 if complete else 0)
def counts(snapshot):
    result = {k: sum(b["kind"] == k for s in snapshot["sections"] for b in s["blocks"])
              for k in ("paragraph", "heading")}
    result["heading"] += len(snapshot["sections"])  # Native chapter headings.
    return result
record = dict(passed=True, oldSha256=hashlib.sha256(a.old.read_bytes()).hexdigest(),
              newSha256=hashlib.sha256(a.new.read_bytes()).hexdigest(),
              before=counts(old), after=counts(new), transformations=changes,
              explanation=f"513→{counts(new)['paragraph']} paragraphs: 5 promoted headings, {len(badge_indices)} standalone badges, 3→1 header merge, {4 if complete else 0} business-list joins preserving numbers. 284→289 headings: 5 promotions. Every other source text maps exactly, except explicit numbering/range presentation changes.",
              mapping=mapping)
with a.output.open("x", encoding="utf8") as stream:
    json.dump(record, stream, ensure_ascii=False, indent=2)
print(json.dumps({k:v for k,v in record.items() if k != "mapping"}, ensure_ascii=False))
