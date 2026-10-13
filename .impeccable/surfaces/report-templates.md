# Report template controls

Mode: Operate. Scope: the financial report workspace's existing action area.

## Direction contract

THESIS: Make each report format's original styles selectable at generation time.

OWN-WORLD: Inherit the existing Qt Widgets white/gray/blue interface, native combo boxes, spacing, focus and disabled states.

STORY: Choose financial and tax HTML themes, independently choose financial and tax PPTX templates, then generate the current report.

FIRST VIEWPORT: Keep the existing HTML controls in the first row; add two PPTX controls directly below, with the generate button at the right.

FORM: A narrow extension of the existing surface; no concept roll or replacement visual identity. Each PPTX control offers five fixed templates (commercial, dark, red, green and white) plus 彩色（混合）. The user defines mixed color as different pages using these palettes; cycle them in that order and retain each selected original slide and its resources.

INTERACTION: Read initial PPT defaults from configuration, persist independent preferences, snapshot all choices with the request, reject stale validation and disable choices during generation. Unconfigured generic builds retain their existing controls.
