---
version: 1
slug: "salary-measurement-20261012"
primary_target: "app/salarymeasurementpanel.h"
related_targets: ["app/salarymeasurement.h", "app/smarttaxworkspace.cpp", "tests/salary-measurement-test.cpp", "tests/smart-tax-test.cpp"]
---

# Salary measurement / annual input correction

- Mode: Operate; platform: Windows native Qt 5.9 Widgets, MinGW 5.3 i686.
- Scope: Issue #56 salary page and five annual-planning field tails only. Shared ownership confirmed by slick-emu in issuecomment-6116691855.
- Visual authority: user's original three-section screenshots for arrangement; existing unified blue/white theme explicitly selected by user. Preserve app shell and surrounding navigation.
- Task: calculate wage and bonus independently and compare combined taxation on one page; reuse current social/deduction dialogs. Align all numeric field ends whether an edit icon exists. Annual manual fund is optional; no visible social/fund hints.
- Palette: header #164B82, page #EDF4FB, forms #FFFFFF, primary #1768B3, result #103D6B; native controls and real library resources.
- States: annual/monthly wage, manual/social/both modes, confirmation/cancel, independent/combined results, invalid inputs, affected-result invalidation, retained drafts after switching.
- Reference located: screenshot 2026-10-12 102337.png exists under Screenshots/年终奖规划, not the initially quoted root path. Its wage inputs are cropped; do not guess parameters or assert exact wage-number equivalence.
- Formatter: three lines for each result; combined tax/net, separately taxed sum with equation/net, cheaper choice and saving; equal results explicitly state equality. Preserve the unified theme rather than original green text.
- Verification: native component 51 pass, affected main-window slots 6 pass; two 14-frame batches at 1248x828 and 1360x860. Round1 failed one stale-layout capture (1360 empty state); capture now waits after reset, with restoration geometry assertions. Budget 2/2; final finish verdict in evidence.
- Limits: test-program Qt captures, no deployed EXE or user acceptance; accepted full _02 runtime unchanged, no new candidate package. No further automatic capture rounds.
- Next: review source and evidence in Draft PR105, then confirm module acceptance and any candidate-package scope with integration owner.
