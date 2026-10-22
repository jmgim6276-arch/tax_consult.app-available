"""Check local links in active handoff documents; no network or product execution."""
import argparse
import json
from pathlib import Path
import re
import sys
import unicodedata
from urllib.parse import unquote

ACTIVE_DOCS = (
    "AGENTS.md", "README.md", "PRODUCT.md", "app/README.md",
    "docs/current-version.md", "docs/module-development-workflow.md",
    "docs/module-task-template.md", "docs/agents/issue-tracker.md",
    ".github/pull_request_template.md",
)


def without_fences(text):
    lines, fence = [], None
    for line in text.splitlines():
        match = re.match(r"^\s*(`{3,}|~{3,})", line)
        if match:
            marker = match.group(1)
            if fence is None:
                fence = marker
            elif marker[0] == fence[0] and len(marker) >= len(fence):
                fence = None
            continue
        if fence is None:
            lines.append(line)
    return "\n".join(lines)


def heading_ids(text):
    result, seen = set(), {}
    for heading in re.findall(r"^#{1,6}\s+(.+?)\s*#*\s*$", without_fences(text), re.M):
        heading = re.sub(r"\[([^\]]+)\]\([^)]*\)", r"\1", heading)
        heading = re.sub(r"<[^>]+>", "", heading).lower()
        slug = "".join(c for c in heading if c in " -_" or unicodedata.category(c)[0] in "LN")
        slug = slug.replace(" ", "-")
        count = seen.get(slug, 0)
        seen[slug] = count + 1
        result.add(slug if count == 0 else slug + "-" + str(count))
    result.update(re.findall(r'<a\s+(?:id|name)=["\x27]([^"\x27]+)', text))
    return result


def check_documents(root, paths):
    root = Path(root).resolve()
    errors, external_local = [], []
    links = anchors = 0
    for name in paths:
        path = (root / name).resolve()
        try:
            path.relative_to(root)
        except ValueError:
            errors.append({"file": name, "error": "document-outside-repository"})
            continue
        try:
            text = path.read_text(encoding="utf-8-sig")
        except (OSError, UnicodeError):
            errors.append({"file": name, "error": "missing-or-invalid-utf8-document"})
            continue
        active = without_fences(text)
        targets = re.findall(r"\[[^\]\n]*\]\(([^)\n]+)\)", active)
        if name == "AGENTS.md":
            for pointer in re.findall(r"`([^`\n]+)`", active):
                if re.fullmatch(r"[^\s]+\.(?:md|py|ps1)(?:#[^\s]+)?", pointer):
                    targets.append(pointer)
                elif re.fullmatch(r"python scripts/[^\s]+\.py", pointer):
                    targets.append(pointer.split(" ", 1)[1])
        for target in targets:
            target = re.sub(r'\s+["\x27].*["\x27]$', "", target.strip()).strip("<>")
            if re.match(r"^(?:https?://|mailto:|app://|plugin://)", target):
                continue
            if re.match(r"^/?[A-Za-z]:[/\\]|^file:", target):
                external_local.append({"file": name, "target": target})
                continue
            relative, _, fragment = unquote(target).partition("#")
            links += 1
            destination = (path.parent / relative).resolve() if relative else path
            try:
                destination.relative_to(root)
            except ValueError:
                errors.append({"file": name, "target": target, "error": "link-outside-repository"})
                continue
            if not destination.exists():
                errors.append({"file": name, "target": target, "error": "missing-target"})
            elif fragment and destination.suffix.lower() == ".md":
                anchors += 1
                try:
                    found = fragment in heading_ids(destination.read_text(encoding="utf-8-sig"))
                except (OSError, UnicodeError):
                    found = False
                if not found:
                    errors.append({"file": name, "target": target, "error": "missing-anchor"})
    return {"scope": "local Markdown links and heading anchors; external URLs and machine paths are not verified",
            "documents": len(paths), "localLinks": links, "anchors": anchors,
            "externalMachinePaths": external_local, "errors": errors, "passed": not errors}


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repo", type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument("paths", nargs="*", help="Repository-relative documents; defaults to active entry points")
    args = parser.parse_args()
    result = check_documents(args.repo, args.paths or ACTIVE_DOCS)
    print(json.dumps(result, ensure_ascii=False, indent=2))
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
