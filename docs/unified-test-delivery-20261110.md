# Unified test delivery 0.4.4.1110

Tasks: [Issue125](https://github.com/jmgim6276-arch/caishui-suiyue/issues/125), [Issue126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126). [Draft PR195](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/195). User requested a complete runnable package and an EXE to share for testing. This is that test delivery, not a production-readiness or real-email claim.

## Fixed identities

- Product source: `d77f2a893cc3be9cf738193d44806ab34943737c`, `checkpoint/20261110-unified-test-version`.
- Complete directory: `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261110_unified_test_02`.
- Manifest SHA256: `6ad8582e8d837ccac5fb5862b694ec149a6b19a460bf88482a7e9eb116ddde0d`, 5792 declared files.
- Main EXE SHA256: `160bafd5f7f828b7c7f453c3e1fa49a2f8362dd1211f04c17ec9fb25b0ce8df8`.
- Native launcher SHA256: `cc5cba55c53335caed41bdbec3652f489dff6cdadc0171b00c73e80cd56ee4e8`.
- Desktop delivery directory: `C:/Users/22865/Desktop/Caishui-Test-0.4.4.1110`.
- `Caishui-Test-0.4.4.1110.zip`: 326023411 bytes, SHA256 `a4c846a7ea93e0a75a611056bb24175dbddd391157305019aed74e106a053e53`.
- `Caishui-Test-0.4.4.1110-Setup.exe`: 255734999 bytes, SHA256 `01b568a644853cb7d90fac5e2edb3f762b071c282924fc7ff75a8248f1669df1`; installer PE version 0.4.4.1110.

The desktop shortcut starts the complete 02 directory for local testing. Share the ZIP or Setup, not that machine-specific shortcut. ZIP includes the complete directory; after extraction, run its native root launcher. The installer was generated successfully but not installed/uninstalled in this session, preserving existing installations and registry state. Clean-machine testing remains open.

## Included behavior and limits

Server status at final handoff: backend owner reports follow-up release `15ba0efdd19a149fbe5becd879bba70521ae5483` and one successful connection-only SMTP verification (revision3 ready). Original approved/probe/send=false policy restored; zero batches, attempts and grants. No real email delivery occurred. The sealed package's serviceCommit43ad486 records the earlier assembly-time backend snapshot, not a restriction on this separately updated compatible service; no package bytes were rewritten after verification.

Desktop source f2f1714 through accepted baseline ef561, report source a13096c, and customer payslip source 8f34189 are assembled together. The new invoice/OFD chain is excluded, preserving the user's deferred scope. Customers use ordinary accounts on `https://scm.uf-tree.com`; no local backend, SMTP credentials, admin account, or setup scripts are distributed. The server module was deployed separately; configuration/permissions/dispatch and controlled real delivery are separate. Mail sending is not enabled or validated by this package. Strict account Check revision can clear imported payslip input; this known limitation remains.

## Actual validation

Production HTTPS `business_engine account_client` Release-O2 build and native launcher build exited 0 with Qt5.9/MinGW5.3 i686. No local-rehearsal/test entry or float-store override. Main and launcher PE versions match 0.4.4.1110. The pinned 5570-file parent and selected 221 payslip dependencies were checked before assembly; changes are the EXE, launcher, guide and one anonymous payslip sample. The expected file list was saved before copying and checked after copying. Recipe: [fixed assembly source](../packaging/unified-1110-recipe.py), SHA256 `ff81c6c929746d94087af27a9bd60dfaa2e497265eed05fc60700b8615a90809`.

Complete 02 before/after verification passed all 5792 declared files against the same independently supplied source/manifest/EXE identities. Minimal Windows PATH launcher/main health checks returned 0; mismatched version returned 21. Package Python3.8 ran the source worker suite: 13 passed. This does not mean worker source was extracted from the EXE. Integrated source checks: report batch25, account boundary6, workflow11; native Windows panel34 and report choice6; report cache7 with actual package reader. No new screenshot files or SMTP sends. Native tests use dedicated fixtures/helpers, not an authenticated production-EXE end-to-end session. Whole-report equivalence and visual/Office/other-PC acceptance are not claimed.

ZIP extraction bytes were checked for every declared file plus exact manifest, with no extra members. Installer generation uses only manifest-listed files; compiler exit0 and final payload recheck passed. Both distributions therefore contain the same declared payload. The actual installer installation/uninstallation was not run.

Evidence directory: `C:/Users/22865/Documents/paseo/artifacts/unified-delivery-1110`, including assembly.json, expected-files.json, before02.json, runtime02.json, after02.json, worker-runtime.txt, panel-corrected.json/txt, report-choice-corrected.txt and zip02.json. Other original logs remain beside this directory.

## Preserved failures and limitations

Initial native runner omitted plugin/fixture environment; offscreen panel crashed and report-choice failed, then a Windows attempt without fixtures timed out. No product code was changed to hide these failures. Corrected native runs with the original declared fixture/runtime environment passed 34/6. The first report-cache invocation lacked openpyxl; the corrected import path passed7.

That corrected host Python3.11 cache test omitted `-B` and wrote 179 extra pyc files to candidate01. All declared file hashes remained unchanged. The first ZIP was rejected because of extras and retained externally as `initial-cache-evidence.zip`. Candidate01 and its extra files remain intact. Candidate02 copies only the independently fixed manifest entries and exact original manifest, with identical declared bytes and no extras; the manifest was not recalculated to legitimize drift. `cache-copy-receipt.json` records excluded paths. Final ZIP checks every member. Installer was always built from the manifest whitelist, excluding extra caches.

Source d77 CI42799334656/job129772531208 is failure, with no steps or logs provided by the connector; cause unknown, not a pass. Final documentation-head CI is checked separately. The prior client Spec automatic review rejection remains unresolved and was not retried through another reviewer; local tests do not replace that review. No new workflow rule is introduced.

## Rollback and next step

Keep all prior packages, branches and evidence. Full runtime rollback is `Caishui_20261106_window_assets_01`, source f2f1714850ebefc38d116ca4663088e8a36e5c38, manifest446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9. No main merge or cleanup occurred. Next is user testing of this fixed ZIP/Setup and separately authorized server-side email readiness; never promise real delivery from package success alone.
