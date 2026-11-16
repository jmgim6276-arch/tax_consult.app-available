# Actual contribution bases checkpoint — 2026-11-16

Task: https://github.com/jmgim6276-arch/caishui-suiyue/issues/146

Base/rollback: e87a37578cc7da5df37f9a4a7b777bf46fe6e540 (PR204, depends on PR203/202/201).
Checkpoint: `checkpoint/20261116-social-actual-bases`.

## Delivered source behavior

Actual social/housing bases are distinct from reference limits. The shared dialog edits both amounts in yuan/month, recalculates immediately, rejects invalid/negative/non-finite/excess-precision values, and asks before accepting values outside the reference range. Explicit values are not clamped or overwritten by a later salary calculation. Old salary-based calculations keep their reference clamp, including very large finite wages.

Local defaults include actual amounts, rates and source version/fingerprint. All fields are validated before replacing a draft. Legacy defaults without actual bases are retained but not silently imported. Dirty region/default replacement asks first; cancellation leaves the caller's accepted snapshot unchanged.

Annual workspace, legacy annual dialog and the smart-tax engine pass actual bases to existing salary optimization boundaries. Retirement contribution input receives the actual base. Other shared-calculator consumers inherit the explicit-base selection. This is source integration, not a claim that all fourteen entry points were exercised.

## Executed evidence

- `build/social-actual-bases/ui-native-test2.txt`: 9 passed, 0 failed (7 methods plus initialization/cleanup). Model boundaries, rounding, salary independence, local-default round trip, rejected dirty switch, empty input, range confirmation, reopening and cancellation.
- `build/social-actual-bases/scale150.txt`, `scale300.txt`: each 9 passed, 0 failed with native Windows Qt, `QT_SCALE_FACTOR=1.5/3` and injected logical available areas corresponding to 3840x2160. Screenshot batches in `capture150/` and `capture300/`; the 300% view scrolls to the action controls. Synthetic reference data and long synthetic region labels intentionally differ from production. These are not a physical monitor/Windows Settings acceptance matrix or a full-product visual signoff.
- Full account/business build exit0; native isolated integration `build/customer-v2-verification/3ae5fd033f4a/receipt.json`: 100 passed, 0 failed, exit0, two content downloads, request boundaries clean; no customer files or production database.
- Independent spec review found no P1/P2 within this limited checkpoint. Standards review identified a high-wage legacy regression; fixed by clamping in double yuan before integer conversion, with tests for 1000000.01, 1e9 and maximum finite double. Reviewer closed the finding.
- Retained failures: initial standalone test launches lacked the Qt platform plugin path; only those owned test processes were stopped. Initial UI test answered a QMessageBox through `done()` rather than its actual button, so the round-trip test failed. Corrected test clicks the real standard button; `ui-native-test.txt` remains failure evidence.

## Remaining implementation and delivery

Reference provenance, pending/unknown versus zero/not-applicable, policy/schema compatibility, fourteen actual call-site regressions, final production-content visuals, report upload guidance/remarks, repeat-launch activation and complete packaging remain open. Old reference data is not certified by this checkpoint. No new policy data has been published.

Delivered runtime remains 0.4.8.1112, source133ce194645c2f6ecfda2b5c85c5433d593bc432, manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc. No new installer, deployment or main merge. Previous cache PR204 remote head and peeled tag match e87a375; its CI run43871434615 failed. Current-stage CI is pending submission; never recorded as passed.

No new workflow rule. Next: submit this checkpoint, then implement explicit unknown/reference provenance and policy compatibility.
