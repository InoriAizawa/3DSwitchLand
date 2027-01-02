@echo off
rem Builds 3DSwitchLand (Super Mario 3D Land for the Switch 1 or the Switch 2) on Windows, from your own copy of the game.
rem Double-click it. The work is done by tools\build-windows.ps1; "build-windows.bat --help" shows the options.
setlocal
set "NL_STARTED_IN=%CD%"
cd /d "%~dp0"
if not exist "tools\build-windows.ps1" goto packed
if not exist "repo\native\CMakeLists.txt" goto packed
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoLogo -NoProfile -ExecutionPolicy Bypass -File "tools\build-windows.ps1" %*
set RESULT=%ERRORLEVEL%
goto end

:packed
echo The rest of the project is not here. Unpack the whole ZIP first (right-click it, "Extract All..."),
echo then start build-windows.bat in the unpacked folder.
set RESULT=1

:end
echo.
if not defined NL_NO_PAUSE pause
exit /b %RESULT%
