# Report upload guidance — 2026-11-16

Task: https://github.com/jmgim6276-arch/caishui-suiyue/issues/146
Base/rollback:175cfce1d030c5ec6a9402afea995bab0eed3b61 (PR206 draft, dependent PR205/204/203/202/201).
Checkpoint:`checkpoint/20261116-report-upload-guidance`.

Six material categories explain purpose, supported formats and enterprise/report-period requirements before import. Authorized users can select intended reports before materials are ready; explicit selections persist during verification and missing-material states. Generation is blocked while any selected analysis is unready. Automatic default selections remain readiness-based. Notes are optional, limited to500 Unicode code points, keyed by content hash within the local batch and absent from calculation/selection/export payloads. Supplement/reorder preserves identity, replacement clears notes and excluded references remove notes without deleting originals. Identical-content aliases deliberately share one catalog identity.

## Evidence

- Native component test build/report-upload-guidance/native3.txt:6 passed,0 failed; real anonymized workbook import/supplement verifies notes survive and catalog, selection and original file hash are unchanged. guidance2.png inspected after top alignment correction.
- Full account/business build report-intent-build.log exit0; native isolated receipt build/customer-v2-verification/dd98a2981824/receipt.json:115 checks passed,0 failed. Actual ReportCenterPage covers missing-table intent, required hints, completed-equity generation guard, cancel intent, invoice alternative and denied permissions.
- Two independent reviews found the original readiness-clears-intent P2; fixed and both closed with no new P1/P2.
- Initial lightweight integrated-page link failed because that test target did not link product dependencies. Preserved build2.log; actual-page verification moved into the already complete account/business executable. No test bypass/stub introduced.
- Design detector exit0, existing style advisories retained; visual/component evidence is not final package physical150%/300% acceptance.
- PR206 remote head/peeled tag verified175cfce; CI query returned no PR runs, not passed. This stage remote submission pending at commit.

## Scope remaining

Policy provenance/backend compatibility/14 entry-point regression, repeat-launch activation and new complete package remain pending. Runtime unchanged0.4.8.1112/source133ce194645c2f6ecfda2b5c85c5433d593bc432/manifest8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc. No main merge, production publication or customer distribution. Next: submit, then startup activation. No new workflow rule.
