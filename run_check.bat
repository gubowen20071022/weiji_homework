@echo off
cd /d %~dp0
echo [INFO] Running mixed_demo.exe ...
if not exist mixed_demo.exe (
  echo [ERROR] mixed_demo.exe not found.
  pause
  exit /b 1
)

mixed_demo.exe
set ERR=%ERRORLEVEL%
echo.
echo [INFO] ExitCode=%ERR%
echo [HINT] If you saw popup like "api-ms-win-crt-*.dll missing", install VC++ 2015-2022 Redistributable (x64).
echo [HINT] If you saw "This app can't run on your PC", your system may be 32-bit and needs x86 build toolchain.
pause
