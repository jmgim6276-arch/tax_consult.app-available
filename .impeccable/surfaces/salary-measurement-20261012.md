# Salary measurement / annual input correction

- Mode: Operate; platform: Windows native Qt 5.9 Widgets, MinGW 5.3 i686.
- Scope: Issue #56 salary page and five annual-planning field tails only. Shared ownership confirmed by slick-emu in issuecomment-6116691855.
- Visual authority: user's original three-section screenshots for arrangement; existing unified blue/white theme explicitly selected by user. Preserve app shell and surrounding navigation.
- Task: calculate wage and bonus independently and compare combined taxation on one page; reuse current social/deduction dialogs. Align all numeric field ends whether an edit icon exists. Annual manual fund is optional; no visible social/fund hints.
- Palette: header #164B82, page #EDF4FB, forms #FFFFFF, primary #1768B3, result #103D6B; native controls and real library resources.
- States: annual/monthly wage, manual/social/both modes, confirmation/cancel, independent/combined results, invalid inputs, affected-result invalidation, retained drafts after switching.
- Verification: native functional and geometry tests passed; no screenshot verification yet (shared budget 0/2 for salary and annual). Capture entry covers 1248x828 and 1360x860 in one batch.
- Pending: new inline-output sample at screenshot 2026-10-12 102337.png was unavailable. Final result copy/order/line breaks and visual acceptance remain unverified. Do not infer export or delivery-path changes from that request.
- Next: receive sample, adjust only private result formatter, inspect one batched capture and obtain finish-reviewer findings before corrections.
