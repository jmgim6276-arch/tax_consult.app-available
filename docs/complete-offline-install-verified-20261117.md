# 0.4.9.1117 internal installer acceptance — 2026-11-17

Issue146. Runtime source a7c96ecbcb463e053b028aed03e4506ea06f3d96, checkpoint `checkpoint/20261117-complete-offline-source`. Documentation base/rollback is that source; documentation checkpoint `checkpoint/20261117-complete-offline-install-verified`. No main merge, backend deployment, official policy publication or external distribution performed.

## Artifacts

Desktop `C:/Users/22865/Desktop/Caishui-0.4.9.1117-验收` contains the exact tested installer, verified ZIP and instructions. Complete candidate `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261117_complete_offline_01` has6399 manifest files. Manifest36b7215a276a86ceb7e617975b0a52c4e895e00af16cd3e15b49eeb8df63b4f6; main efc0ead165182451640502284c510c7c368040c41c17a6609388776781e25d89; launcher a3a633b200f6879f0c21032d8048c9089bf685c11322c060c3739591f663100b.

Setup312331451bytes, SHA2565a48338c1610cfb94c643b406b57a7006d015c566f8f7bca6e5f4cb3bb162b74. ZIP386694311bytes, SHA2563ebb2fea3c9dd7df9c9e55caa6df11930719de4ac924af8064584b7645caf068,6400 members all verified. Native installer product ID CaishuiExpertAcceptance1117, visible shortcut 财税专家验收1117, so it does not overwrite original product registration or shortcut. This identity is part of the tested Setup, not a separate mock installer.

## Results and evidence

External evidence directories: `paseo/artifacts/complete-offline-1117-01` and `complete-offline-1117-setup-01`.

| Gate | Observed result |
|---|---|
| Production main and launcher build | exit0; both PE0.4.9.1117 |
| Complete package before/after runtime |6399/6399 hashes and sizes, no errors |
| Main and launcher health | exit0; wrong requested version21 |
| Packaged runtime/dependency tests | payroll15, report reader21 passed |
| Real synthetic OFD conversion/independent readers |2 passed, Chinese text/pages/stamp checked |
| Actual silent install into new isolated directory | exit0,6399 installed files verified |
| Nonempty directory | exit12, existing sentinel untouched |
| Repeated install | exit11 |
| Installed shortcut | expected target and working directory verified |
| Installed GUI | actual login window observed; Esc exits; no credentials submitted |
| Uninstall while actual installed GUI running | exit14, program/uninstaller retained |
| Normal uninstall after GUI exit | exit0; registration, shortcut, all6399 files and uninstaller removed |
| User-created report | remains with original hash after uninstall |
| Old user installation | original shortcut hash and old running process preserved |

Receipts: before.json,after-runtime.json,assembly.json; install-receipt.json,running-uninstall-guard.json,uninstall-receipt.json,zip-receipt.json,desktop-copy.json. UI automation indexed Cancel actions were rejected by the tool's cache; targeted Esc succeeded and window absence was observed. No screenshot containing remembered account identifiers was saved. Direct @oai/sky pipe unavailable; bundled CUA selected the exact new executable's window. No access to old user's active UI.

Initial direct Python test driver omitted isolated product dependency paths: openpyxl/pypdf imports failed; after matching the product's payslip-deps/invoicebatch-deps paths, payroll/report passed. OFD's independent oracle pdfplumber was installed only into build/ofd-oracle-venv, not into the package; actual converter used packaged Java/Python/native workers. Initial logs remain; runtime.json first-failure is not a final pass receipt. Source Python tests are not falsely described as extracted main-binary UI tests.

## Limits and remaining project work

Installer verification is complete on this machine. It does not prove clean Windows installation, live authenticated business workflows or full physical4K/150%/300% acceptance. Earlier component simulations remain separately recorded. The14 actual source-entry regressions and layout/drag suite19/19 are in the prior stage, not evidence of every customer screen.

Nationwide2026 official policy component verification remains incomplete. Schema2 support is implemented but backend candidate2260c67/PR147 is undeployed; unknown values remain pending and no official parameter release occurred. Preserve this distinction when testing this candidate.

PR210/head614a13c remotely verified; its CI44025295395 and prior runs failed. Source build branch/tag a7c96ec pushed; corresponding draft PR creation/query has intermittent TLS failures and must be reconciled before retry. No CI is counted as passed. Final documentation PR/head/tag/Issue146 registration still pending at this commit.

The old1112 runtime directory had one bytecode-cache drift, retained as evidence. Original1112 ZIP and every archived6399 file verified; new assembly used that immutable archive. Rollback uses the retained whole originalZIP and old installer, not the drifted directory. Test installation directories remain with synthetic user sentinels; no general cleanup. Next: complete remote closeout and policy coverage work under the existing scope. No new workflow rule.

## Remote registration closeout

Draft [PR211](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/211) verified at f94fe184b35e82d754e4d796f55e15065fba92c9, matching remote branch and peeled installer-verification tag. Runtime/source tag independently matches a7c96ecbcb463e053b028aed03e4506ea06f3d96. CI 44027053305,44026160062,44026160533 failed; cause unconfirmed. [Issue146 acceptance receipt](https://github.com/jmgim6276-arch/caishui-suiyue/issues/146#issuecomment-6939997188) records the actual results and remaining project scope without closing the parent issue.

This documentation-only closeout uses checkpoint `checkpoint/20261117-complete-offline-closeout`, base/rollback f94fe184b35e82d754e4d796f55e15065fba92c9. Runtime source, Setup/ZIP and all acceptance evidence remain unchanged. Verify its final remote head/tag after push. Installer-validation milestone is complete locally; remaining policy/display/deployment scope above is not claimed complete.
