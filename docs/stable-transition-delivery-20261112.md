# Stable transition delivery 0.4.8.1112

User authorized update-service deployment and a transition installer after accepting the admin display. Backend deployed runtime 67de7e3b871228a5521d7bda3c9776248d46d253, tree5152ed1a7a4e4b8cc674c6860d431a0db097cef6. Existing payroll code/policy, accepted-mail baseline8 and two active timers preserved. No new SMTP, Setup upload or publication. Admin entry: https://scm.uf-tree.com/admin/clientupdates/release/ (login required). Both test/stable feeds return204, nonexistent download404. Admin publication remains a separate operator action.

## Fixed identities

- Client source `133ce194645c2f6ecfda2b5c85c5433d593bc432`, source checkpoint `checkpoint/20261112-stable-transition-source`, Qt5.9/MinGW5.3 Release with formal HTTPS/account_client/business_engine.
- Assembly source91b231b2a98c0a82715c1572b640dfb146541af3; installer source `5b9be424670040836586b2ae9cd1d914fb55c7dd`; final documentation checkpoint `checkpoint/20261112-stable-transition-delivery`. PR202 is draft stacked on PR201, not main.
- Package `Caishui_20261112_stable_transition_01`,6399 files; manifest SHA256 `8b23fcc8bb923c660887cbb2f5a573d95c8840e62a7061198c805d17b09c4bbc`. Parent complete0.4.7.1111 manifestcdcb7f3089ec72623e6960a166f948f83345ae85cf68d22f591ac5b2a1075c25. Only main, launcher, update configuration and package guide replaced; report/invoice/OFD/payslip dependencies preserved.
- Main SHA128b84cb6a6faa7b79f27b98b4b1834db1a7b3c8b2a8f9167bd5b2b330beaf08; launcher e3b75ec66e3003ad0cdb127e8667bb6d8e6da55444d32ca0ef5412caba1e53a9. Recipe `packaging/stable-transition-1112-recipe.py` SHA dad6db3e4a30f7a28d8b7bb2fede365a1c40bd0f00e2971cdce5adc2927dec4d.
- Desktop `Caishui-0.4.8.1112/Caishui-0.4.8.1112-Setup.exe`: 312313800 bytes, SHA256 `18ac4bcf4ace9e1345d01e5103171ebb475542dad0ec98f6eb6af40518846d3b`.
- Desktop `Caishui-0.4.8.1112/Caishui-0.4.8.1112.zip`: 386665931 bytes, SHA256 `d9ded865fcd82d3840284109f3283d6914f9cc20c19524f208f4d6fdd50a6dc3`,6400 verified archive members including manifest.

## Verification and limits

Full main/launcher builds and NSIS exit0. Stable installer edition and uninstall display-name correction reviewed with zero remaining Spec/Standards findings. PE version0.4.8.1112, all6399 payload hashes/sizes before and after runtime, final no-extra check, ZIP all members passed. Launcher/main health0, wrong-version21, packaged Python worker15 and independent invoice/OFD reader18 passed. Update protocol44 and workflow11 passed; historical display/other module tests are inherited evidence, not rerun claims.

Default-TLS HTTPS test/stable204 and unknown download404 passed. Actual native WinHTTP204 passed; actual UpdateClient first reported temporary unavailability without transport detail, then unchanged product with a read-only observer received204 and correctly displayed no published release. First failure retained; cause not proven, no invented product fix. Local evidence: `paseo/artifacts/stable-transition-live-1112`, `stable-transition-delivery-1112-01`, `stable-transition-readers-1112-01`, `client-updates-20261112`.

Deployment first hit systemd200/CHDIR (new root directory0700); rolled back before migration, corrected0755, created a fresh backup and deployed successfully. Earlier validation failures remain recorded. Backup `/root/scm-backup-updates-20261112-67de7e3`; owner rollback `python3 /root/scm-deploy-runtime-67de7e3.py rollback` restores old service/site/timers without overwriting live DB/audit. Old release a7bba0c retained.

No actual installation/uninstallation, clean-Windows or new real4K/150%/300%/IME matrix performed. User accepted previous complete0.4.7 and admin display; this is not new0.4.8 real-machine acceptance. Installer unsigned. Source CI43166990860 failed; final documentation CI checked separately, never infer green. Backend PR145 source remains separate from deployed runtime integration; PR142 first regression remains unresolved. No main merge, deletion or installer publication.

## Operation and recovery

Manually install this transition once (old empty-feed packages cannot discover it). Later administrator uploads an EXE with version/channel/source/notes, saves a draft, then explicitly confirms publication. Client checks and offers a browser download; user exits and installs, no silent replacement. Current release count0. Operator values are provided in Desktop `后台发布填写信息.txt`; no fabricated release UUID.

Documentation rollback `5b9be424670040836586b2ae9cd1d914fb55c7dd`; runtime rollback entire preserved0.4.7.1111 package/source7f2d94f8c2ed3497b58a71f517a51d0a53abc287, not an EXE swap. Preserve all old packages/branches/evidence. Next: user tests exact transition installer and performs intended admin upload/publication; future packages increment version. No new workflow rule.
