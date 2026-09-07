# Domain Docs

How engineering skills should consume this repository's domain documentation when exploring or changing the codebase.

## Before exploring

- Read `CONTEXT.md` at the repository root.
- Read relevant ADRs under `docs/adr/` when that directory exists.
- Proceed silently when an optional document or directory does not exist. Create domain documents lazily when a term or architectural decision is actually resolved.

## Layout

This repository uses a single-context layout:

```text
/
├── CONTEXT.md
└── docs/
    └── adr/
```

## Use the glossary vocabulary

Use the canonical terms defined in `CONTEXT.md` in issues, tests, reports, and implementation discussions. Avoid synonyms that the glossary explicitly rejects.

When a required concept is absent, reconsider whether existing vocabulary already covers it. Record a new term through domain modeling only when it represents a real domain distinction.

## Flag ADR conflicts

Surface any conflict with an existing ADR explicitly instead of silently overriding the recorded decision.
