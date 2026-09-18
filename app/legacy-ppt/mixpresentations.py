"""Reuse complete original slide styles, alternating the five source decks.

The user defines color mode as different pages using the existing palettes.
No chart, text, geometry, or color within a selected slide is rewritten.
"""
import json
from pathlib import Path
import posixpath
import re
import zipfile
from lxml import etree as ET

P = "http://schemas.openxmlformats.org/presentationml/2006/main"
R = "http://schemas.openxmlformats.org/officeDocument/2006/relationships"
C = "http://schemas.openxmlformats.org/package/2006/content-types"
REL = "http://schemas.openxmlformats.org/package/2006/relationships"


def xml(data):
    return ET.fromstring(data, ET.XMLParser(resolve_entities=False, no_network=True))


def serialize(node):
    return ET.tostring(node, xml_declaration=True, encoding="UTF-8", standalone=True)


def resolve(owner, target):
    result = posixpath.normpath(target.lstrip("/") if target.startswith("/")
                              else posixpath.join(posixpath.dirname(owner), target))
    if result.startswith("../"):
        raise ValueError("invalid package relationship")
    return result


def relationships(part):
    return posixpath.join(posixpath.dirname(part), "_rels", posixpath.basename(part) + ".rels")


def read_deck(path):
    with zipfile.ZipFile(path) as archive:
        if archive.testzip() is not None:
            raise ValueError("invalid source presentation")
        entries = {name: archive.read(name) for name in archive.namelist()}
    presentation = xml(entries["ppt/presentation.xml"])
    rels = xml(entries["ppt/_rels/presentation.xml.rels"])
    by_id = {rel.get("Id"): rel for rel in rels}
    slides = [resolve("ppt/presentation.xml", by_id[slide.get("{" + R + "}id")].get("Target"))
              for slide in presentation.find("{" + P + "}sldIdLst")]
    return entries, presentation, rels, slides


def mix(sources, output):
    if len(sources) != 5:
        raise ValueError("five source styles required")
    decks = [read_deck(path) for path in sources]
    entries, presentation, rels, base_slides = decks[0]
    for _, other, _, slides in decks:
        if len(slides) != len(base_slides) or not slides:
            raise ValueError("source slide order/count mismatch")
        if other.find("{" + P + "}sldSz").attrib != presentation.find("{" + P + "}sldSz").attrib:
            raise ValueError("source slide size mismatch")
    content_types = xml(entries["[Content_Types].xml"])
    default_types = {item.get("Extension"): item.get("ContentType") for item in content_types
                     if item.tag == "{" + C + "}Default"}
    copied = {}

    def copy_part(theme, part):
        key = theme, part
        if key in copied:
            return copied[key]
        source_entries = decks[theme][0]
        destination = "ppt/mixed-%d/" % theme + part
        copied[key] = destination
        entries[destination] = source_entries[part]
        source_rels = relationships(part)
        if source_rels in source_entries:
            part_rels = xml(source_entries[source_rels])
            for relation in part_rels:
                if relation.get("TargetMode") == "External":
                    continue
                target = copy_part(theme, resolve(part, relation.get("Target")))
                relation.set("Target", posixpath.relpath(target, posixpath.dirname(destination)))
            entries[relationships(destination)] = serialize(part_rels)
        return destination

    # Corresponding original templates use different slide IDs; their generators
    # fill the same logical page order. Keep the base deck's IDs and page count.
    base_relations = {relation.get("Id"): relation for relation in rels}
    for index, slide in enumerate(presentation.find("{" + P + "}sldIdLst")):
        theme = index % len(decks)
        if theme:
            target = copy_part(theme, decks[theme][3][index])
            base_relations[slide.get("{" + R + "}id")].set("Target", posixpath.relpath(target, "ppt"))

    masters = presentation.find("{" + P + "}sldMasterIdLst")
    next_master_id = max(int(master.get("id")) for master in masters) + 1
    used_ids = {relation.get("Id") for relation in rels}
    for (theme, part), destination in sorted(copied.items()):
        if re.fullmatch(r"ppt/slideMasters/[^/]+\.xml", part):
            relationship_id = "rIdMixedMaster%d" % next_master_id
            if relationship_id in used_ids:
                raise ValueError("duplicate master relationship")
            ET.SubElement(rels, "{" + REL + "}Relationship", Id=relationship_id,
                          Type=R + "/slideMaster", Target=posixpath.relpath(destination, "ppt"))
            ET.SubElement(masters, "{" + P + "}sldMasterId", id=str(next_master_id),
                          attrib={"{" + R + "}id": relationship_id})
            next_master_id += 1

    for theme, (source_entries, _, _, _) in enumerate(decks[1:], 1):
        for item in xml(source_entries["[Content_Types].xml"]):
            if item.tag == "{" + C + "}Default":
                extension, value = item.get("Extension"), item.get("ContentType")
                if extension in default_types and default_types[extension] != value:
                    raise ValueError("conflicting content type")
                if extension not in default_types:
                    ET.SubElement(content_types, "{" + C + "}Default", Extension=extension, ContentType=value)
                    default_types[extension] = value
            else:
                part = item.get("PartName").lstrip("/")
                if (theme, part) in copied:
                    ET.SubElement(content_types, "{" + C + "}Override",
                                  PartName="/" + copied[theme, part], ContentType=item.get("ContentType"))

    entries["ppt/presentation.xml"] = serialize(presentation)
    entries["ppt/_rels/presentation.xml.rels"] = serialize(rels)
    entries["[Content_Types].xml"] = serialize(content_types)
    with zipfile.ZipFile(output, "w", compression=zipfile.ZIP_DEFLATED) as archive:
        for name, content in entries.items():
            archive.writestr(name, content)


if __name__ == "__main__":
    job = json.loads(Path(__file__).with_name("mix.json").read_text(encoding="utf-8"))
    mix(job["sources"], job["output"])
