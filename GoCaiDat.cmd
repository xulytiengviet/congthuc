@echo off
cd /d "%~dp0"
call npm.cmd run stop
echo Close the Cong Thuc HTTPS window. See README.md for certificate cleanup.
pause
