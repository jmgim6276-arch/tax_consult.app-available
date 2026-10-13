@echo off
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -File "%~dp0Test-CustomerInstaller.ps1"
set "VERIFY_EXIT=%ERRORLEVEL%"
echo.
pause
exit /b %VERIFY_EXIT%
