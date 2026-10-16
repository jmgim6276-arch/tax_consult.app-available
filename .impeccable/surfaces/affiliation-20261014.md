# Affiliation / Issue85

Mode: refinement, desktop Qt Widgets. Audience: existing Chinese finance users.
Task: reproduce the supplied original 24-field two-column arrangement in the existing blue-white identity, keep arithmetic/defaults, fixed ten-thousand-yuan display/input, full results visible without scrolling.
Source: user requirements SHA256 1cf994ed7a78d6ad6a2422573d08ada92c0245913bbeb6eec6cc89a57707592f; original source-help qgkdlg; image2 layout only (not dark theme or example defaults).
Viewports: actual main-window minimum1248×828, plus1360×860. Font: Microsoft YaHei UI, body14px. Content constraints: original labels, full numerical values, selectable results, no question-mark controls.
Interaction: calculate/error/reset confirmation/cancel/help playback/reduced motion; ten-thousand-yuan input→existing engine's native TenThousandYuan conversion→yuan-precision result displayed as ten-thousand-yuan; rates remain percentage points; revision invalidation.
Visual budget: 0/2 rounds used at source freeze. Native GUI serialized by coordinator; no capture before unique batch ACK. Plan one batched round of empty/result/large/error in both sizes plus original-help dialog.
Mechanical review: context read once; craft floor and layout reference read; layout detector empty finding list (not native visual evidence). Functional core and static checks passed; Qt geometry/visual pending.
Review: self-review only; no other Agent launched. Preserve other surfaces and their historical budgets.
