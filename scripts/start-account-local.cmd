@echo off
setlocal
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0start-backend-local.ps1" -NoBrowser
if errorlevel 1 exit /b 1
if not exist "%~dp0..\build\desktop-phone-preview-final-20260918\app\caishui-ui-shell.exe" (
  echo Local account preview is not staged. See docs/phone-account-20260918.md.
  pause
  exit /b 2
)
start "" "%~dp0..\build\desktop-phone-preview-final-20260918\app\caishui-ui-shell.exe"
