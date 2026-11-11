# Unified payslip reference test version 0.4.5.1110

Task [Issue126](https://github.com/jmgim6276-arch/caishui-suiyue/issues/126), [Draft PR195](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/195), module [PR196](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/196). This version integrates the user-approved payslip simplification from module product58133f20c85b851462a224c2fa16abfc87f197b7, preserving other 0.4.4.1110 modules. It is not an integration of every pending agent branch.

## Identity and scope

- Unified product source `34712edb6584168c0580f47d9e1a4daa96df7d31`, checkpoint/20261110-unified-payslip-reference-source.
- Complete package `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261110_unified_reference_01`.
- 5792 files; manifest SHA256 `66c15cf0df141dd19b35601812c62a7950fe0b7d1354817b47e15c0a9a41d393`.
- Main EXE SHA256 `2e4e930ef5ea8615ff061914ca114fc60aaa901aa92296cd1cd93b810dcbcbf7`.
- Launcher SHA256 `354c9b1f455f19967409f962e3ec133df40ca502baaa8850687496a35e39ed32`.
- Desktop delivery directory `C:/Users/22865/Desktop/Caishui-Test-0.4.5.1110`.
- ZIP: 326081674 bytes; SHA256 `6dfc4b95f1190e58d827301123cb7cb62e7a2ca308d7c4a9ba8b93f1475b005c`.
- Setup: 255732091 bytes; SHA256 `f88a7e80b96f307c116e2ac8c4d680cbb1d2cdcbe1199e8b8e7b75837ce2674a`. NSIS compiler exit0 and post-build payload checks passed. Actual installation/uninstallation was not run.

The page now omits company input, variable buttons and extra independent preview/export/recovery controls, as requested. Display columns and attachment columns share one selection and ordering. The optional display name stays empty through the API when left blank; no default brand is injected. Completely empty worksheets do not block a valid XLS workbook. Sender identity is not displayed on the main page. Existing confirmation, task state, authorization and unknown-result protections remain. Real sending depends on separately controlled backend permissions; package success never authorizes a send.

## Actual verification

Both formal HTTPS account-client product and native launcher were rebuilt with Qt5.9/MinGW5.3 i686 Release-O2 and version0.4.5.1110. No local rehearsal, global float-store or SMTP secret in the package. The old complete02 manifest6ad858… and all 5792 files/no extras were verified before assembly and again afterward. Only main EXE, launcher and guide replace parent bytes. The independent expected list exists before copy; the new package was checked against it before sealing. [Historical assembly recipe](../packaging/unified-reference-1110-recipe.py), SHA2566c609708178a265dbd41cdddcf5c8b46e539dc5090bd0cbc9b26a72b6ad21988.

New-package pre/post verification passed all5792 against independently pinned source/manifest/EXE. Minimal Windows PATH root/main health exit0; wrong-version exit21. Package Python3.8 executed the current source worker suite:15 passed; worker code was not extracted from the EXE. Recompiled integrated native panel suite:36 passed/0skip, with the original anonymous fixture and actual package runtime dependencies; no captures. Tests retain Qt geometry warnings, not a visual pass. Exact ZIP members, every file hash and manifest bytes passed verification; no extra files. Evidence: `C:/Users/22865/Documents/paseo/artifacts/unified-reference-delivery-1110` and `unified-reference-panel-3ec54f52`.

Module-owner wire12/service20, raw XLS two-person/six-attachment verification and 4-image evidence remain separately attributed to58133. The initial service timing failure and subsequent unchanged reruns are preserved. No fresh visual capture was performed during unified packaging. Pixel review was limited to author and reused independent sample-review role (not fresh, not original reviewer, not blind); documenter is not a visual approval. Initial capture flow gaps and the second capture's missing outer expected-plan assertion remain disclosed; package-byte checks do not erase them. Previous business Spec automatic-review refusal was not retried or replaced.

Source34712 CI42816651739/job129831315368 is failure with no steps/log URL returned, cause unknown. Do not infer cloud success from local tests. Clean-machine testing, actual installer installation/uninstallation, authenticated production UI end-to-end and whole-report equivalence remain unverified. New invoice/OFD features remain excluded. Strict Check revision may clear imported payslip input.

## Backend and rollback

2026-11-11 acceptance update: the payslip agent relayed the user's confirmation that both mailboxes received three messages each and that the email-sending portion was accepted. Coordinator read the final redacted receipt: six SMTP accepted across three rounds, six attempts, no extra attempts; policy restored, temporary grant disabled and all children exited. Inbox receipt is user-confirmed, distinct from server evidence. This is a limited normal-client-service helper test, not a manual production-EXE end-to-end or installer acceptance. Account-use/send eligibility unification and everyday sending operations remain separate pending work; package bytes are unchanged.

SMTP connectivity, the empty-name server extension, limited six-attempt execution and customer receipts are backend-owned stages. Manifest serviceCommit15ba0ef is the previously independently verified production snapshot, clearly marked as such; later compatible server updates are recorded separately without rewriting this sealed package. Six real test emails are not counted as executed merely because the package is complete, and SMTP acceptance is distinct from inbox receipt.

The old0.4.4.1110 complete02, ZIP/Setup and all earlier evidence remain. Runtime rollback uses that complete directory, source d77f2a893cc3be9cf738193d44806ab34943737c, manifest6ad8582e8d837ccac5fb5862b694ec149a6b19a460bf88482a7e9eb116ddde0d. Source baseline74d6257184a5aec0d88497fa3b04441568ccc2c6 remains available. No main merge, cleanup, automatic production sending or new workflow rule. Next: user tests this fixed UI package; backend controlled sending and real receipt remain separately evidenced.
