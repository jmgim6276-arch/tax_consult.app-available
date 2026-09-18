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

## Pull requests and stage completion

Issues hold requirements; PRs deliver implementation and its review history. The former wording that PRs were not a request surface never exempted implementation from PR submission.

The user requires a submitted PR for every completed change stage, including documentation and rules. Use `jmgim6276-arch/tax_consult.app-available` for source PRs, normally targeting `main`; link the full issue URL in `jmgim6276-arch/caishui-suiyue` rather than assuming issue numbers identify the same work in both repositories.

1. At stage start, inspect `git status`, the active branch, remotes and existing PR. Record the starting commit. Preserve unrelated work and identify the actual development worktree; a similarly named older checkout is not evidence of current code.
2. Finish an independently verifiable change, run its applicable checks, and commit only its scoped files before beginning an unrelated feature. Include code, required tests and documentation together. Keep original encodings and exclude credentials, databases, financial files and build outputs.
3. Push the branch and create a PR, or update the existing PR for the same scope. Use a draft when acceptance remains pending and disclose the limits. Give unrelated work its own PR; for dependent work, state the dependency and base explicitly.
4. Keep completed stage commits separately identifiable. Do not squash, force-push or rewrite accepted history merely to tidy it; follow an explicit user request if history must change. PR submission by itself is not merge, deployment or customer-release authorization.
5. Verify the PR's remote head against local `HEAD`, inspect checks and report the PR URL, SHA, exact draft/open/merged state, and pending or failed checks. A failed push or missing PR leaves submission incomplete; retain the local commit and report the actual blocker instead of silently ending with only local files.

Read-only questions and runtime-only operations with no source changes need no empty commit or PR. A request to pause unfinished work does not turn it into a verified stage; preserve its state and label any draft accurately.

Use structured arguments or `--body-file` for multiline PR text. Before the final handoff, inspect:

```text
git status --short
git rev-parse HEAD
gh pr view <number> --repo jmgim6276-arch/tax_consult.app-available --json url,state,isDraft,headRefOid,statusCheckRollup
```

The PR head must match the delivered commit. Report unrelated remaining changes separately instead of including them to make the worktree appear clean. Successful source checks do not prove Windows compilation, business correctness or deployment unless those checks actually ran.

Recovery uses a specific recorded commit and its build inputs. Preserve versioned dependency locks and artifact manifests; back up database state before migrations. An old installer can restore that program, but cannot recreate missing intermediate source history. A newly submitted aggregate snapshot does not retroactively supply per-feature checkpoints.

GitHub shares one number space across issues and pull requests. Resolve an ambiguous `#<number>` with `gh pr view <number>` and fall back to `gh issue view <number>`.

## Skill operations

- When a skill says "publish to the issue tracker", create a GitHub issue.
- When a skill says "fetch the relevant ticket", run `gh issue view <number> --comments`.
