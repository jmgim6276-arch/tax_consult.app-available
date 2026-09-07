# Working Agreement

## Read first

- Read `CONTEXT.md` when a task changes financial-statement terms, tax-risk rules, thresholds, or report wording.
- Read `docs/codebase-overview.md` before moving files, changing dependencies, or separating modules.
- Read `docs/original-report-restoration-plan.md` before changing report appearance, themes, or output formats; use `docs/report-parity.md` to select the applicable evidence and tests.
- Read `docs/secrets-setup.md` before introducing parser credentials, account tokens, private-update access, or signing secrets.
- Use GitHub Issues as the source of truth for planned work.

## Change workflow

1. Link each change to a GitHub issue and state the observable failure or intended outcome.
2. For tax-rule changes, record the rule source, effective date, affected industries and enterprise types, calculation examples, and expected risk level in the issue.
3. Add characterization tests around current behavior before restructuring parsing or risk-analysis code.
4. Keep parsing, financial data, tax decisions, and report rendering distinguishable in new code.
5. Preserve Chinese source text and existing source-file byte encoding. Keep formatting changes limited to touched logic.

## Verification

- Distinguish the independently buildable `app/` UI shell from the incomplete full product. Use `app/README.md` for the shell command and `docs/build-windows.md` for full-product blockers.
- Report static checks as static checks; report compilation or runtime success only after running the corresponding command.
- State report parity separately for each report type and format. Require a same-input/same-parameter oracle and follow the verified scope in `docs/report-parity.md`.
- Exercise parser changes with anonymized Excel/PDF fixtures covering annual and quarterly periods, missing sheets, reordered rows, negative values, and unit differences.
- Exercise tax-rule changes at the lower bound, exact boundary, upper bound, zero, negative values, and yuan/ten-thousand-yuan units.

## Sensitive data

- Treat commercial license strings, taxpayer identifiers, company names, invoice data, and report samples as sensitive.
- Keep credentials outside committed source and redact sensitive values from GitHub Issues, fixtures, logs, and screenshots.

## Agent skills

### Issue tracker

Work is tracked in GitHub Issues for `jmgim6276-arch/caishui-suiyue`. See `docs/agents/issue-tracker.md`.

### Domain docs

This repository uses a single-context domain layout. See `docs/agents/domain.md`.
