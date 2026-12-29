@echo off
setlocal
cd /d "%~dp0"
where npm.cmd >nul 2>&1 || (echo Install Node.js LTS from https://nodejs.org/ first. & pause & exit /b 1)
echo Local Office test setup. Installs npm dependencies and requests a localhost development certificate.
echo This registers the add-in for testing. Use GoCaiDat.cmd to stop debugging.
choice /C YN /M "Continue"
if errorlevel 2 exit /b 1
call npm.cmd install || goto fail
start "Cong Thuc HTTPS" cmd /k "node server.cjs"
echo Wait for Ready in the server window, then return here.
pause
curl.exe --fail --silent --show-error https://localhost:3434/pane.html >nul || goto fail
call npm.cmd run sideload || goto fail
exit /b 0
:fail
echo Setup failed. Check Node.js, the certificate, port 3434 and Office settings.
pause
exit /b 1
