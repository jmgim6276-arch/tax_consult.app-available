# Social entry acceptance — 2026-11-17

Issue: https://github.com/jmgim6276-arch/caishui-suiyue/issues/146

Base/rollback e7c8221e15c548738b1a6082d21075a1244ca5c0 (PR209). Checkpoint `checkpoint/20261117-social-entry-acceptance`. Test-only change; production runtime0.4.8.1112 unchanged.

## Executed evidence

`build/smart-tax-integration/entries-reviewed.txt`:19/19 native Windows Qt tests, exit0. Includes14 actual entry data rows, existing numeric/integration characterization, compact controls and drag checks, plus setup/cleanup. Tests select a nondefault synthetic Beijing region, enter9000 social/3000 housing bases and9% employee pension, confirm and verify caller fields; reopen checks region identity and values, cancel keeps values. Synthetic values are not certified policy. Annual adapters verify both min/max map to the actual base and retain pension rate; retirement checks actual contribution base; other callers verify monthly amounts. Separate calculation with50000 salary checks actual bases remain9000/3000.

| Creation site | Executed data row | Result |
|---|---|---|
| smarttaxworkspace annual | annual-planning | pass |
| smarttaxworkspace people | people-planning | pass |
| smarttaxworkspace income forms | income-forms | pass |
| smarttaxworkspace intermediary | intermediary | pass |
| smarttaxworkspace internet labor | internet-labor | pass |
| qgzchdlg | legacy-annual | pass |
| bonusplanningpanel | bonus-planning | pass |
| individualtaxpanel embedded editor | individual-books | pass |
| individualcompanypanel | individual-company | pass |
| multisourceincomepanel | multi-source-income | pass |
| personalinvoicepanel | labor-settlement | pass |
| retirementpensionpanel | pension | pass |
| salarymeasurementpanel | salary | pass |
| salaryraisepanel | salary-raise | pass |

The old bundled-recording test failed because pending data now correctly cannot calculate (`social-before.txt`). It now first asserts that requirement, then constructs a clearly synthetic reviewed temporary fixture to retain every old numerical characterization. Obsolete four read-only base controls were replaced by two actual-base selectors, with current25px geometry and containment assertions; existing row/amount/button checks remain. Dirty-region confirmation is explicitly clicked. Prior selector failures and crash logs retained (`social-fixture2.txt`, `social-fixture-diagnostic.txt`, `entries1.txt`); no product failure was hidden by deleting tests.

Standards review found no P1/P2; optional modal timeout guard added. Spec review requested nondefault region identity checks, implemented and19/19 rerun; independent reviewer confirmed P2 closed. Previous schema stage client PR209/head e7c8221 and backend PR147/head2260c67 remote heads/peeled tags verified. Their CI44002084784/44005818254 failed, cause unconfirmed. Backend PR includes deployed integration ancestors relative to main, remains draft.

## Remaining delivery gates

Policy coverage/source inventory and complete installer validation remain. Prior synthetic150%/300% component tests are not real display acceptance. No installer or main merge/live publication in this test stage. Next: fix source checkpoint, policy inventory and versioned complete package; retain old0.4.8.1112 as whole-package rollback. No new workflow rule.
