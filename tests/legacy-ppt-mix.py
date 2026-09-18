"""Exercise mixed-color packaging against five real original-style sample decks."""
import pathlib
import posixpath
import runpy
import sys
import xml.etree.ElementTree as ET
import zipfile

ROOT = pathlib.Path(__file__).resolve().parents[1]
mix = runpy.run_path(str(ROOT / "app/legacy-ppt/mixpresentations.py"))["mix"]
read_deck = runpy.run_path(str(ROOT / "tests/legacy-ppt-package.py"))["read_deck"]


def related(owner):
    return posixpath.join(posixpath.dirname(owner), "_rels", posixpath.basename(owner) + ".rels")


def target(owner, reference):
    return posixpath.normpath(reference.lstrip("/") if reference.startswith("/")
                             else posixpath.join(posixpath.dirname(owner), reference))


def assert_original_graph(source, actual, source_part, actual_part, visited):
    if (source_part, actual_part) in visited:
        return
    visited.add((source_part, actual_part))
    # Selected slide text, geometry, styles, chart images, themes, masters and
    # embedded files must retain their exact source bytes, not just their names.
    assert source.read(source_part) == actual.read(actual_part), "Changed original slide/resource"
    source_rel, actual_rel = related(source_part), related(actual_part)
    if source_rel not in source.namelist():
        assert actual_rel not in actual.namelist()
        return
    left = {r.attrib["Id"]: r.attrib for r in ET.fromstring(source.read(source_rel))}
    right = {r.attrib["Id"]: r.attrib for r in ET.fromstring(actual.read(actual_rel))}
    assert left.keys() == right.keys(), "Lost resource relationship"
    for key, original in left.items():
        copied = right[key]
        assert original["Type"] == copied["Type"]
        assert original.get("TargetMode") == copied.get("TargetMode")
        if original.get("TargetMode") == "External":
            assert original["Target"] == copied["Target"]
        else:
            assert_original_graph(source, actual, target(source_part, original["Target"]),
                                  target(actual_part, copied["Target"]), visited)


matrix, output = map(pathlib.Path, sys.argv[1:3])
output.mkdir(parents=True, exist_ok=True)
for kind in ("financial", "tax"):
    sources = [matrix / ("theme-%d" % index) / (kind + ".pptx") for index in range(6, 11)]
    result = output / (kind + ".pptx")
    mix(sources, result)
    _, actual_slides, _, _ = read_deck(result)  # also checks all package relationships
    original_slides = [read_deck(source)[1] for source in sources]
    assert all(len(slides) == len(actual_slides) for slides in original_slides)
    assert len({s[0] for s in actual_slides}) == len(actual_slides), "Duplicate slide IDs"
    styles = set()
    with zipfile.ZipFile(result) as actual:
        for index, (_, actual_part, actual_text) in enumerate(actual_slides):
            style = index % 5
            styles.add(style)
            _, source_part, source_text = original_slides[style][index]
            assert actual_text == source_text, "Page content/order changed"
            with zipfile.ZipFile(sources[style]) as source:
                assert_original_graph(source, actual, source_part, actual_part, set())
    assert styles == set(range(5)), "Not all five palettes were mixed"
    print("PASS %s: %d pages, all five palettes, original page/resource bytes and relationships" %
          (kind, len(actual_slides)))
