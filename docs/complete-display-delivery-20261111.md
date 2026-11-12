# Complete display and OFD 0.4.7.1111

User authorized a new complete customer installer including accepted invoice/OFD, report and payslip work, automatic system scaling, and larger readable text when maximizing. Normal/restore keep baseline size. No manual zoom option, backend deployment, real mail, automatic-update publication or cleanup is performed here.

Product source `7f2d94f8c2ed3497b58a71f517a51d0a53abc287`, checkpoint `checkpoint/20261111-complete-display-source`, base/source rollback `82323665dc80ee725ab12ab2d4ed6950c8568bec`; [PR201](https://github.com/jmgim6276-arch/tax_consult.app-available/pull/201) is draft targeting main. Display implementation is fixed owner product155e4f4346339d5863839796ca56ad5e705ca89b/PR200. Main already contains accepted invoice/OFD e3a4cc2 and report/payslip chains. No claim that every unaccepted agent branch is included.

## Fixed package

Directory `C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261111_complete_display_01` contains6399 payload files plus manifest. Assembly [recipe](../packaging/complete-display-1111-recipe.py) SHA256 `a754fbacbeb70c8d0451674b2b634b5232064d74649db1d5a2ea6dbeb10c4219` fixes inputs before copying, checks no extras and preserves parent. Formal HTTPS Qt5.9/MinGW5.3 business_engine/account_client Release.

| Identity | SHA256 |
| --- | --- |
| Manifest | cdcb7f3089ec72623e6960a166f948f83345ae85cf68d22f591ac5b2a1075c25 |
| Main EXE | 411137f98fd13a7d9ae5f7068b895ac19a8c0efb2befd514b893029579241358 |
| Root launcher | 8c9deedf5cbbcde6f0eabd30bb33d33d781b5465d3b7c2515f1fd93a675e3747 |
| New invoice PDF worker | b14f6c344e0edd47e60cdaa4d4a30ec41b1f70d9acb5dce1ce27a2d0336f5cc3 |
| ZIP,386665814bytes | f80702f8da31f65ad4872958ea5c92338d8d861c9785034503cd59eb6e02c42f |
| Setup,312312224bytes | 293f54864917b6f5c92805770f8611685c1ce31249aa517f1f6353991c0fab65 |

Parent daily02 manifest434c1d353a4e7d5f5abea6400e4907f2e24a7af4bf087169ca13c439d42ccbc7 provides5792 files;607 allowlisted invoice Python/OFD/JRE files added from portrait02 donor manifest87c0f0c3e7ed841e12b3ed5d70bf76085a72980327be7640ddeb5a8a104d4b76, component list23ad5176ec1b93b3f64a58e7c82e5ef977e64d036e491bd0269d694d38b56293. Modern payslip dependencies are retained, no whole old donor overlay. Main, launcher, worker and customer instructions are replaced by fixed new bytes. Licenses retained.

## Actual checks

Coordinator full build exit0. Independent pinned6399 files passed before and after runtime. Launcher/main health exit0; deliberately wrong version exit21. Package Python payslip worker15; integrated payslip panel39; invoice ordinary22/account22; independent invoice readers18 including real synthetic Chinese-page/stamp OFD conversion all passed. Tests use anonymous fixtures and no SMTP. Native panel tiny test windows emitted Qt minimum-geometry warnings; assertions passed, not proof every real screen works.

Coordinator system scale6 cases and product-object scale6 cases passed on this candidate's built objects. Host native96 and injected144/288/48/72/offscreen are separately labelled. Eight maximize/restore cycles per product case had no drift;24 cards reachable in small window, status actions not clipped; supported fonts and Chinese glyph outlines enlarged/restored. Simulations are not actual Windows150%/300% or customer4K acceptance. Initial probe link failed because an external runner retained owner path separators; failure retained in build/complete-product-probe-01; corrected driver02 links candidate objects, with unchanged product/assertions. No new screenshots.

ZIP whitelist6400 members including manifest was checked byte/hash/size and no extras. Setup NSIS compilation exit0, payload recheck passed, PE version0.4.7.1111 verified. Desktop `C:/Users/22865/Desktop/Caishui-0.4.7.1111` contains customer `Caishui-0.4.7.1111-Setup.exe`, same-byte compiler output `Caishui-Test-0.4.7.1111-Setup.exe`, ZIP and instructions. Final payload6399/no-extra check passed. Actual installation/uninstallation not run: existing D:/0.4.6.1111 installation is preserved. Clean Windows, real4K/system150%/300%, real IME, all vendor OFD documents and every report format remain unverified. See [display behavior and limits](desktop-system-display-20261111.md). Source CI43019553054/job130519007995 failed without reported steps; cause not inferred. Initial connector failure retained; no cloud pass claimed.

External evidence: `paseo/artifacts/complete-display-delivery-1111-01` (assembly,before,after,runtime,ZIP,invoice Qt), `complete-display-readers-1111-01`, `complete-display-panel-423ff197`, `complete-display-system-01`, `complete-display-product-02`, and `complete-display-build-1111.log`. Source workflow234links/12anchors passed before this document. No new process rule.

Backend daily-enabled snapshot a7bba0c5feacf81c33a47c9ca554cf32dff5367f remains independently deployed; PR142 first regression failure is still unresolved and not hidden by this client delivery. Existing old daily02 package/0.4.6.1111 installer and all failed candidates remain available for full-directory rollback. Next: finish installer receipt, verify final PR head/tag/check status, then customer test this exact version on their real screen.
