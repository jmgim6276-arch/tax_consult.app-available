# Verified login content snapshots

Issue: https://github.com/jmgim6276-arch/caishui-suiyue/issues/146

## Behavior

The online login remains required. Private content synchronization may fall back to a complete locally verified manifest belonging to that same origin/account and exact module set. Public support content has a separate selection. Both manifest and payload hashes, byte limits and application schemas are checked; unavailable or expired entries remain unavailable. A successful manifest observation replaces the account's pointer before downloads, so a newly withdrawn or unavailable payload cannot revive an older complete manifest later. Module changes overwrite the same pointer and require the recorded permissions to match, including A-to-B-to-A transitions.

The selected date is fixed for the session and shared by directory, social and deduction consumers. Snapshot identity covers date and complete entry metadata, including withdrawals and effective dates. A cached selection shows its version; no verified cache leaves the workspace open with a visible notice and disables managed reference fallback. Manual inputs and unrelated business remain accessible. Existing historical files and manifest archives are retained. Explicit401/403 never accepts cached content for that request.

## Evidence

- Qt5.9/MinGW full account/business verification build passed, `build/account-full-stage-a/cache-flow-build.log`.
- Final isolated native Windows integration `build/customer-v2-verification/84e18e1f15ed/receipt.json`:100 passed,0 failed,exit0. Includes cached503 fallback, missing-cache blocking, and the actual production login/workspace lifecycle with the first private manifest deliberately unavailable. The visible workspace notice is asserted. JSON field allowlist, no-financial-marker and two content downloads passed; no production database/customer files used.
- `build/content-cache/final-test.log`:10 passed including setup/cleanup; eight test methods cover corrupt manifests/payloads, scope separation, module A-to-B-to-A, withdrawal/new missing payload, actual hardcoded-reference consumers, and the social date consumer. Earlier fixture-path failure retained in `build/content-cache/test.log`; replaced the path-dependent fixture with synthetic data.
- Independent Standards/Spec review found and closed three gaps: old hardcoded fallback consumers, module-scope pointer resurrection and the social real-date check. Final inspection found no further blockers. Public-key and verified-session guards are included in the final native run.
- Visual150%/300%, policy data, fourteen social callers, report upload guidance, activation and complete installer remain pending. CI is separate; no local pass establishes CI success.

## Identity and recovery

Checkpoint `checkpoint/20261116-content-cache`; base/rollback89dd09009eb1becf18cec2c0e4714a7ed9153369. Dependent source PR targets PR203's branch. Delivered runtime unchanged:0.4.8.1112/source133ce194645c2f6ecfda2b5c85c5433d593bc432/manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc. No live backend or installer publication. Next: verify remote tag/head then social actual-base configuration and reference provenance.
