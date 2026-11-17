# Per-component social policy schema — 2026-11-17

Issue: https://github.com/jmgim6276-arch/caishui-suiyue/issues/146

Client base and source rollback: `46b617fbe7e8711e452202e706163ce9bb07554e`. Checkpoint: `checkpoint/20261117-social-policy-schema`. Client depends on PR208. Backend remains a separate undeployed candidate. No migration, main merge or live parameter publication.

## Contract and compatibility

Schema2 has 16 explicit components: two bases and seven employee/employer rate pairs. Pending numbers are null; verified zero differs from not applicable. Each verified component requires title, HTTPS source, authority, publication date, review date, effective dates and scope. Expired components remain traceable but are not current defaults. Client shows scrollable per-component sources. Unsupported fixed additions, combined levies and non-cent rounding cannot be published as percentage formulas. Sources must be researched independently; validation alone does not prove policy accuracy.

New clients send X-Caishui-Social-Schema: 2. Without that capability, the backend selects compatible published history; direct incompatible downloads return409. Withdrawal applies to both generations. Deploy compatible backend/client readers before publishing schema2 data. Keep prior publications and audit history. No production data changed in this stage.

## Evidence

Client native schema tests7/7 (`build/social-policy-schema/url-native.txt`), dialog10/10; full account/business build exit0 and isolated integration115/115 (`build/customer-v2-verification/8d93c40d8df8/receipt.json`). Backend contentcatalog32/32 (`build/social-policy/tests-url.txt`); redirected PowerShell command returned1 despite unittest OK, so independently reran the changed module7/7 with native exit0. This shell discrepancy is not hidden. Two independent reviews found malformed URL parsing/port mismatch; fixed and both reviewers closed P2. Original failures and logs retained.

Synthetic examples only: 1234.56 base at8% rounds to98.76; pending, explicitzero, inapplicable and expired components tested. These do not assert any real regional rate. Old complete runtime remains0.4.8.1112/source133ce194645c2f6ecfda2b5c85c5433d593bc432, manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc. Runtime rollback is the whole retained package.

## Remaining

Official policy coverage inventory, all14 entry-point regression, complete package and actual installer verification remain. Submission and current CI pending at this commit; historical CI failures are not passes. Next: submit both source checkpoints, then integration coverage and package. No new workflow rule.
