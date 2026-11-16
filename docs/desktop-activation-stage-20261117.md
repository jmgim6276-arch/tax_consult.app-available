# Desktop startup activation — 2026-11-17

Task: https://github.com/jmgim6276-arch/caishui-suiyue/issues/146
Base/rollback:95a10f34f3fcda763cb2e33bcfb49eea6565069c (PR207 draft, dependent PR206/205/204/203/202/201).
Checkpoint:`checkpoint/20261117-desktop-activation`.

A per-Windows-user/session owned named mutex elects the first instance; a hidden native message broker forwards repeated launch intent. Active modal wins over login/workspace. Minimized roots restore, foreground is requested only at startup/login or repeated launch, and denied foreground requests flash the taskbar. An unresponsive owner produces a bounded-time prompt with retry/task-manager/cancel. No automatic process termination, lock deletion or account-login bypass. Owner exit permits the same waiting instance to retry ownership safely. The original account.lock remains an independent guard. Health-check test entry remains outside normal interactive activation.

## Executed evidence

- Native multi-process QtTest build/desktop-activation/native2.txt:6 passed,0 failed (4 scenario methods plus setup/cleanup): minimized restore, active modal priority, hung owner blocks secondary business instance, waiting secondary becomes primary after owner exits.
- Actual production main entry build production-activation-build3.log exit0; full account/business integration build activation-build2.log exit0.
- Native isolated integration receipt build/customer-v2-verification/ff8cb13cd38b/receipt.json:115 passed,0 failed; existing login lifecycle verifies no main before login, logout/relogin and close. No production DB/customer files used; isolated server stopped.
- Both independent reviews closed mutex lifetime P2 after owned/abandoned mutex recovery was added. Initial compiler failures retained (Win32 callback calling convention and missing QPushButton include); corrected builds pass.
- PR207 remote head/peeled tag95a10f3 verified; Source checks43905195700 failure, job-details transport failure, cause unconfirmed. This stage remote submission pending at commit.

## Limits and remaining work

Old delivered binaries have no activation broker: original account.lock prevents a second workspace, but this change does not claim to activate old-version windows. Physical OS foreground-denial/other-software combinations and final package display acceptance remain separate. No persistent topmost behavior. Broker acknowledgement during initial content loading creates no workspace; login presents when ready.

Runtime unchanged0.4.8.1112/source133ce194645c2f6ecfda2b5c85c5433d593bc432/manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc. Policy provenance/schema/backend compatibility,14 actual social entry points and final package remain pending. Next: submit stage, then structured policy provenance and backend compatibility. No main merge, production publication, distribution or new workflow rule.
