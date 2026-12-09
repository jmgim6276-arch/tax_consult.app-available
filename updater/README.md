# Independent Windows updater — Issue #10

Work item: https://github.com/jmgim6276-arch/caishui-suiyue/issues/10

This phase-A implementation addresses the existing installer's inability to receive
new application/runtime/template/library versions without another installer.
The Qt application stays local. It starts a background staging process and displays
its result. The next desktop launch verifies the staged files, runs the new Qt/PPT
startup probe, and switches the active release atomically. A failed/interrupted probe
retains the previous release. The updater contains no customer-file upload function.

## Boundaries

- `manifest.rs`: Ed25519 envelope validation, inventory limits, Windows-safe paths,
  SHA-256 checks and reparse-point rejection.
- `source.rs`: HTTPS-only transport with normal Windows certificate verification,
  no redirects, bounded reads, partial-file resume and hash-addressed blobs.
- `lib.rs`: file locks, staging, activation, recovery, launcher and conservative
  removal of authenticated assets during uninstall.
- `publisher.rs`: offline development/publishing executable. It only packages the
  approved `package-manifest.json` inventory and checks every input hash.
- `app/updateclient.*`: asynchronous status UI, app-held Windows shared lock,
  startup probe. It does not implement network/crypto/replacement code.

The `local-source` compile-time feature supports an isolated, signed on-disk feed.
The production binary rejects `local:` and plaintext HTTP. Never distribute the
local rehearsal as a server-connected production release.

## Build

Use Rust stable GNU for Windows x64 and LLVM's `llvm-dlltool.exe`. No compiler is
needed on customers' computers. Dependencies are locked in `Cargo.lock`.

```powershell
powershell -ExecutionPolicy Bypass -File scripts/build-updater.ps1 -LlvmBin <LLVM-bin> -LocalPreview -Test
powershell -ExecutionPolicy Bypass -File scripts/build-updater.ps1 -LlvmBin <LLVM-bin> -LocalPreview
powershell -ExecutionPolicy Bypass -File scripts/build-updater.ps1 -LlvmBin <LLVM-bin> -Test
powershell -ExecutionPolicy Bypass -File scripts/build-updater.ps1 -LlvmBin <LLVM-bin>
```

`Launcher.exe` is the only updater executable in the client installer. The offline
`update-publisher.exe` and signing secret must stay with the publisher. `keygen`
requires new files; use a private signing directory outside the repo and restrict
its access. Do not use the deterministic unit-test key for any release.

## Release protocol

The signed envelope has `key_id`, base64 `payload`, and base64 `signature`; verify
the exact payload bytes before JSON parsing. The payload declares product, channel,
Windows x64 platform, monotonically increasing sequence, immutable release ID,
display version, updater protocol minimum, expiry and every file's path/size/hash.
Blobs live at `blobs/<sha256>`. Upload blobs first and publish `feed.json` last.
There are no executable commands or arbitrary download URLs in the manifest.

Unchanged files are copied from the active release only after checking their hash.
They are not hard-linked. The entire staged version must exist before activation.
The download cache and inactive versions are separate from the active directory.
Two exclusive/shared locks prevent activation while a launcher or directly started
Qt app is running; normal analysis/export can continue while a release downloads.

```text
install/
  Launcher.exe              stable desktop shortcut target
  update-config.json        product/channel/feed/pinned public keys
  versions/preview-1/       whole curated program, runtime and official assets
  versions/preview-2/       next complete release
  manifests/<release>.json  authenticated inventories
  state/current.json        active/previous/staged/pending/highest sequence
  state/*.lock              cross-process Windows locks
  downloads/<hash>.part     bounded, resumable official downloads
```

Atomic state replacement uses `MoveFileExW(REPLACE_EXISTING | WRITE_THROUGH)`.
Before probing a candidate, persist `pending`. On recovery, reject that candidate
and retain the original active release. A manual rollback keeps the highest seen
sequence so stale manifests cannot silently reinstall a known failed release.
To republish old good bytes, issue a new release ID and higher sequence.

CLI: `Launcher.exe [--root <installation>] stage|status|apply|rollback|launch`.
`stage` checks and downloads, `apply` refuses while an app is running, `launch`
applies before starting the app. No command executes an arbitrary manifest-provided
shell script. Normal first launch does not require the server to be reachable.

## Offline patch publisher

The operator can invoke the pinned account-service checkout's `deploy/produce-release-patches.py`
through `update-publisher patches <absolute-python> <absolute-script> <options>`. Use
`--help` for the signed input format, 3–5 recent stable (1–5 test) predecessor directories and signer options.
Install the server requirements and bsdiff4 1.2.6 in the dedicated offline Python environment.
Test seeds are accepted only on the test channel. The stable signer receives the key ID and
payload bytes and returns a 64-byte Ed25519 signature; the publisher consumes no stable seed.
Keep the installer's signed manifest and receipt together with their corresponding blob pool.

## Remaining production work

This is not the finished 30,000-account service. Production HTTPS/CDN deployment,
account authorization, rollout cohorts, updater/bootstrap self-upgrade, signing-key
rotation, Authenticode signing, operational monitoring and clean Windows validation
remain separate work in the implementation plan. The current stable root launcher
does not replace itself. Initial and retained versions consume extra disk; automatic
retention/garbage collection is deliberately not enabled yet.

App startup probes initialize Qt and import the actual bundled PPT dependencies;
they are not equivalent to all financial/report regression cases. Use
`--verify-install` with the synthetic workbook for full financial/tax HTML/PPTX
checks. No financial rules or equity-report behavior are changed by this module.
