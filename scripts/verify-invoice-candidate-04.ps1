$ErrorActionPreference='Stop'
$taskRoot='C:/Users/10255/.codex/worktrees/caishui-invoice-uplift-20261014'
$python='C:/Users/10255/AppData/Local/hermes/hermes-agent/venv/Scripts/python.exe'
$candidate='C:/Users/10255/Documents/财税分析工具验收/开票加点测算_内部候选_20261014_04'
$evidence="$taskRoot/build/invoice-uplift-evidence/package-candidate-04"
$manifestHash='61382b74dd2396bd1ceb1696543177e234bb2bc85e080eed89b5b67e75177c7b'
$exeHash='e1ead5a0c7f715bf9de94a9825e7094666f36c53a329792a91d3284c533ffaa7'
$actual=(Get-FileHash -LiteralPath "$candidate/manifest.json" -Algorithm SHA256).Hash.ToLower()
if($actual -ne $manifestHash){throw "Candidate manifest identity changed: $actual"}
$actual=(Get-FileHash -LiteralPath "$candidate/program/caishui-ui-shell.exe" -Algorithm SHA256).Hash.ToLower()
if($actual -ne $exeHash){throw "Candidate executable identity changed: $actual"}
if(Test-Path -LiteralPath $evidence){throw 'Evidence output already exists; preserve it and use a new verification folder'}
& $python "$taskRoot/tests/verify-smart-tax-internal.py" --package $candidate --workbook "$candidate/匿名示例.xlsx" --evidence $evidence --platform windows
if($LASTEXITCODE -ne 0){exit $LASTEXITCODE}
& $python "$taskRoot/tests/verify-integrated-exports.py" "$evidence/reports.json" "$evidence/exports.json"
if($LASTEXITCODE -ne 0){exit $LASTEXITCODE}
& $python "$taskRoot/build/probe-invoice-startup.py" "$candidate/program/caishui-ui-shell.exe" "$evidence/startup.json"
exit $LASTEXITCODE
