@echo off
chcp 65001 >nul
setlocal
title 工资条本机内测账号
set "localBackendCode="
for /f %%G in ('git -C "C:\Users\22865\Documents\CaishuiDev\worktrees\payroll-mail-windows-local-20261110" rev-parse HEAD:account-service') do set "localBackendCode=%%G"
if not "%localBackendCode%"=="f933710aa2c84e93a4e509f5c560da39dce0e697" goto source_changed
git -C "C:\Users\22865\Documents\CaishuiDev\worktrees\payroll-mail-windows-local-20261110" diff --quiet HEAD -- account-service
if errorlevel 1 goto source_changed
if /i "%~1"=="--check" goto check_only
echo adminUser / adminPassword 用于登录邮箱配置页面。
echo customerPhone / customerPassword 用于登录工资条内测软件。
echo.
pushd "C:\Users\22865\Documents\CaishuiDev\worktrees\payroll-mail-windows-local-20261110\account-service"
"C:\Users\22865\Documents\CaishuiDev\worktrees\payroll-mail-config-20261109\build\config-venv\Scripts\python.exe" -m payrollmail.local_backend show-credentials --root "C:\Users\22865\AppData\Local\CaishuiLocalMail"
set "localViewCode=%ERRORLEVEL%"
popd
echo.
echo 按任意键关闭本窗口。
pause >nul
exit /b %localViewCode%
:check_only
pushd "C:\Users\22865\Documents\CaishuiDev\worktrees\payroll-mail-windows-local-20261110\account-service"
"C:\Users\22865\Documents\CaishuiDev\worktrees\payroll-mail-config-20261109\build\config-venv\Scripts\python.exe" -c "import django; from payrollmail import local_backend"
set "localCheckCode=%ERRORLEVEL%"
popd
exit /b %localCheckCode%
:source_changed
echo 本机后台源码版本已变化，请先联系当前任务核对版本。没有读取登录凭据。
pause
exit /b 2
