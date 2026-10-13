# 逐月测算：按人本期工资同屏表

- Mode: Operate. Platform: existing Windows Qt Widgets desktop; this local surface keeps the committed blue/white visual identity. This is a layout and workflow restoration from user screenshots, not a new visual world or comp/seed-roll project.
- Issue: https://github.com/jmgim6276-arch/caishui-suiyue/issues/61
- User references: `C:/Users/10255/Pictures/Screenshots/屏幕截图 2026-10-12 183633.png` and `屏幕截图 2026-10-12 183723.png`; selected tab is 逐月测算. The original dark reference governs structure and functions; the user explicitly requires existing blue/white colors.
- Confirmed answers: use prior-period cumulative data; current-period basic deduction adds5000yuan, capped at60000yuan for the year. Accept previous/next pagination with all employee data retained and all records exported. These are recorded in Issue61 comment6122909474.
- Scope approval: integration comment6122828977, later catalogNavigationAndCapture-only extension6123189139. Fixed source ancestor7edebbdf11e39ccaeedd9b5c21eea6f7b161d0b9. No year-planning linked month-table or other module redesign.

## Direction contract

- THESIS: import prior employee totals, review period deductions, enter gross or target net wage, calculate and export the complete employee set from one stable page.
- OWN-WORLD: preserve Qt native editing and the existing blue/white palette; complete visible amounts, full two-line headers, editable input versus calculated-cell tint, keyboard focus and explicit row/column errors.
- STORY: four instructions → import/clear-gross/clear-net → 12-column table → count or totals plus pager → calculate/Excel-export/clear-all → state feedback. Results live in the same table.
- FIRST VIEWPORT: empty state displays no invented employee; imported and calculated states keep all functional regions in view at1248×828 and1360×860. Default and125%Qt scale are captured in one batched visual round. All visible page/table scroll ranges must be0; pagination is a user-approved adaptation for larger datasets.
- FORM: one table, restrained spacing, readable right-aligned two-decimal money; wrapping full labels and long names rather than hiding fields. No extra result-card layout. The incumbent DESIGN.md remains the authority; no concept-roll seed or image plates apply to this refinement.

## Evidence and visual budget

- Round1 captures: `.impeccable/review/monthly-payroll/round-1/default/` and `scale125/`, each containing `empty-1248.png`, `result-1248.png`, `empty-1360.png`, `result-1360.png`, `employees-200-invalidated.png`, `long-name-max-money-1248.png`.
- Mechanical detector before capture: private panel `.cpp/.h`, layout scope, output `[]`; this does not validate native geometry or functionality.
- Parent owns capture; reviewer reads these exact existing images and source, never captures new ones. At most one material-fix batch and a second shared capture/review round remain.
- No new visual assertions for other modules, no full original-function equivalence, no cleanWindows/production-account claims, no customer release. Actual Windows native test geometry and functionality are distinct from visual and user acceptance.
