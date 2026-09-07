# Issue tracker: GitHub

Issues and specifications remain in `jmgim6276-arch/caishui-suiyue`; `jmgim6276-arch/tax_consult.app-available` receives the stage source snapshot. Historical issue numbers in project documents refer to the former repository. Use the `gh` CLI with `--repo jmgim6276-arch/caishui-suiyue` for issue operations from either checkout.

## Conventions

- **Create an issue**: `gh issue create --title "..." --body "..."`. Use a here-string or body file for multiline descriptions.
- **Read an issue**: `gh issue view <number> --comments`, including its labels.
- **List issues**: `gh issue list --state open --json number,title,body,labels,comments` with appropriate label and state filters.
- **Comment on an issue**: `gh issue comment <number> --body "..."`.
- **Apply or remove labels**: `gh issue edit <number> --add-label "..."` or `--remove-label "..."`.
- **Close an issue**: `gh issue close <number> --comment "..."`.

Verify the remote with `git remote -v`, but retain the explicit issue repository above when working from the snapshot clone.

## Pull requests as a triage surface

**PRs as a request surface: no.**

GitHub shares one number space across issues and pull requests. Resolve an ambiguous `#<number>` with `gh pr view <number>` and fall back to `gh issue view <number>`.

## Skill operations

- When a skill says "publish to the issue tracker", create a GitHub issue.
- When a skill says "fetch the relevant ticket", run `gh issue view <number> --comments`.
