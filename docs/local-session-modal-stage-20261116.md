# 2026-11-16 Local session and social modal stage

Issue: https://github.com/jmgim6276-arch/caishui-suiyue/issues/146

This stage implements the login-session and modal-lifecycle portion of the Desktop implementation specification. The social policy dataset, custom contribution bases, report upload guidance, single-instance activation and final packaging remain unfinished.

## Behavior

A fresh online login grants a fixed module scope for the current process session. Idle time, entitlement expiry and online request denial do not revoke that local grant. Explicit logout revokes it; the next login is verified online. Feedback and payroll still use separately expiring online credentials. My account offers password reauthentication for the same account; failure preserves local work and account switching requires logout. Reauthentication cannot replace the frozen module scope or bind a different account ID.

The social contribution modal rejects its draft when its parent becomes disabled. Workspace closure rejects owned modal dialogs before destruction. Annual planning checks the authorization revision again after the modal returns. Local logout also completes when credential persistence fails.

## Evidence and limits

- Full Qt 5.9/MinGW business-engine/account verification build passed.
- Native Windows isolated backend integration: `build/customer-v2-verification/4e7763778007/receipt.json`, 96 passed, zero failed, exit 0. Two content download URLs observed; JSON allowlist and no-financial-marker checks passed. Backend source `67de7e3b871228a5521d7bda3c9776248d46d253`. No production database or customer files used.
- Social modal regression: `build/social-modal-lifecycle/test.log`, four cases passed (disabled, hidden, closed parent and normal cancellation). Disabled-parent regression had failed three times against the old source in the preserved external diagnosis evidence.
- Authorization component test: six assertions passed in the earlier stage; full native integration additionally covers local entry, same-account online reauthentication, failed reauthentication, expiry, explicit logout and disabled-account denial on next login.
- Offscreen full lifecycle test crashed at the first workspace logout; gdb observed SIGSEGV in Qt QMessageBox. Preserved receipts `1e101311ffbe`, `575dc991803c`, `985b31fb3199` are failures, not passes. Native Windows run passed on the same candidate. This observation does not establish the cause of the user's original incident.
- The initial basic test executable passed 77 checks but lacked content download coverage: its aggregate receipt remains failed. An earlier run lacked a compiler runtime DLL and did not execute checks.
- 150%/300% display acceptance and final installer testing are pending. GitHub CI is not established by local tests.

## Identity and next step

Checkpoint: `checkpoint/20261116-local-session-modal`.
Base and source rollback: `e5e404e80cf4952a1d7fc1ca9912f517ae01e40a`.
Delivered runtime remains 0.4.8.1112/source `133ce194645c2f6ecfda2b5c85c5433d593bc432`, manifest `8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc`. No new package or live deployment is claimed.
Next: independent review, resolve findings, then verified cached-content fallback and the remaining implementation specification. Preserve prior packages and all failed evidence.


## Review correction checkpoint

`checkpoint/20261116-local-session-reviewfix`, base/rollback `6cbf91167c50baa2897667758a039804a4c6ed56`; delivered runtime unchanged as above. Standards and specification reviewers found an online-context hole: a failed session fetch after password login could retain an unverified cloud token. All failed session responses now clear cloud credentials while preserving the frozen local grant. The specification review also moved local-session entry before private content synchronization so a nested download loop cannot extend the pre-session heartbeat window. Both reviewers rechecked and closed their findings.

Fault regressions first failed twice (`be51ce0610de`), then passed. Full native regression receipts `56e4b7bb11e7` and `806f8bbc3db4` each retain97 passes/1 failure: the lifecycle scenario hit the real30-attempt/15-minute IP login budget shared with earlier scenarios. Read-only inspection confirmed attempts30; the latter log locates the timeout before workspace construction. The independent UI lifecycle suite now uses a separate synthetic loopback source in the isolated WSGI wrapper, retaining production IP/phone throttles unchanged. No failed assertions were removed.

Final native receipt `build/customer-v2-verification/7a403237fc8d/receipt.json`:98 passes,0 failures,exit0, two content downloads and three read-only payroll status requests; request allowlist and no-financial-marker checks passed. Full Qt build and workflow check passed. Display150%/300%, cached fallback and final packaging remain pending. Next: push both checkpoints and submit the draft dependent PR, then implement cached content. No live deployment or package replacement.
