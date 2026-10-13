@echo off
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0..\scripts\start-backend-local.ps1"
if errorlevel 1 pause
