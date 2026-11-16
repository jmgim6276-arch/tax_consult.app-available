# Pending reference state — 2026-11-16

Task: https://github.com/jmgim6276-arch/caishui-suiyue/issues/146
Base/rollback: ff76dcde86686b576fd5865d621e8e816004e8a7 (PR205 draft; depends PR204/203/202/201).
Checkpoint: `checkpoint/20261116-social-reference-state`.

Historical schema1 recordings remain on disk unchanged. Records without completed review no longer prefill actual bases or rates. Each contribution side distinguishes pending, percentage (including explicit zero) and not applicable. Missing items disable confirmation and clear the calculation preview. The calculator rejects incomplete inputs; callers using IsCurrent receive an actionable error. Customers may explicitly complete actual values, which remain distinct from policy validation. Local defaults schema3 persist applicability and validate before replacement; older schemas are retained and require manual review. Source details disclose the historical recording and unverified scope; this is not complete official provenance.

## Executed evidence

- Native Qt `build/social-actual-bases/reference-native.txt`:10 passed,0 failed, including pending-reference input, zero/not-applicable distinction, save/load and accepted calculation.
- `reference150.txt` and `reference300.txt`:10 passed each. Captures reference150/social-150.png and reference300/social-300.png inspected; state controls and actions visible. Synthetic English region labels intentionally exceed production names. Logical-area injection is not physical monitor or final production visual acceptance.
- Full account/business build exit0. Isolated native integration receipt `build/customer-v2-verification/774f8e13dc78/receipt.json`:100 passed,0 failed, two content downloads, isolated server stopped; no customer files or production DB.
- Independent Standards and Spec reviews: no P1/P2 within this stage.
- Workflow and diff checks passed. PR205 remote head and peeled tag verified ff76dcd; PR-triggered CI query returned no runs, not passed.

## Remaining scope

Official per-component provenance, schema2 compatibility and backend validation, fourteen actual entry-point acceptance, fixed/combined contribution models and rounding, report guidance/remarks, repeat-launch activation and complete packaging remain open. No newly verified official policy data has been published. Research web calls returned no readable content; candidate URLs cannot support numerical policy claims.

Runtime unchanged0.4.8.1112/source133ce194645c2f6ecfda2b5c85c5433d593bc432/manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc. No new package/main merge/deployment. No new workflow rule. Next: submit stage, then schema compatibility/provenance and call-site regression.
