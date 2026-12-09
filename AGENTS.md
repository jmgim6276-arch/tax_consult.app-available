# Working Agreement

## Read first

- For every desktop change, package and release, invoke `shuicanmou-regression-gate` from `.agents/skills/shuicanmou-regression-gate/SKILL.md`. Follow `docs/historical-regression.md` for clone registration, full rerun, and delivery evidence. Report failed and blocked items separately.

- Read `docs/current-version.md` before choosing a worktree/base, building a delivery, opening a PR, resuming work or rolling back; compare its checkpoint with Git and the actual package manifest.
- Read `docs/module-development-workflow.md` before starting a module task, coordinating shared files or integrating module PRs; use its linked task template and acceptance checklist.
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
6. Before the next independent feature, commit each completed, verified change separately, push it, and create or update its corresponding PR. This includes documentation and rule changes; the user's standing authorization covers these commits, pushes and PR submissions.
7. Before reporting completion, verify the remote PR head matches the delivered commit and report the PR URL, commit SHA and actual check status. If submission fails, report the blocker; a local commit or source archive alone is not a submitted PR.
8. Mark every new commit with a checkpoint tag, base/runtime/rollback references and a next-step hint, including documentation-only commits. Follow `docs/agents/issue-tracker.md` before starting or closing a stage; update `docs/current-version.md` and verify the remote tag and PR head before handoff. Current versions are internal development only; customer distribution requires an explicit change of scope.
9. At task startup and handoff, run `python scripts/check-development-workflow.py`. For a complete package, run the pinned identity/file check before and after runtime verification as described in `docs/module-development-workflow.md`.
10. When a retrospective changes the working process, follow `docs/module-development-workflow.md#流程改进的落实与生效`: update its authoritative instruction or executable check, record evidence and adoption status in the task, then submit the checkpoint/PR.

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
