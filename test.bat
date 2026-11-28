@echo off
rem Prelozi program a spusti testy na Windows (nahrada za "make test").
rem Spusteni: dvojklik, nebo v terminalu test.bat (v PowerShellu .\test.bat)
setlocal
cd /d "%~dp0"

rem --- preklad: gcc, kdyz je v PATH, jinak prekladac z Visual Studia ---
where gcc >nul 2>nul
if errorlevel 1 goto msvc
echo Prekladam pres gcc...
gcc -std=c99 -Wall -Wextra -Iinclude -o festival.exe src\*.c
if errorlevel 1 goto chyba_prekladu
goto testy

:msvc
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto bez_prekladace
set "VS="
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS goto bez_prekladace
echo Prekladam pres Visual Studio...
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
cl /nologo /std:c11 /W4 /D_CRT_SECURE_NO_WARNINGS /Iinclude src\*.c /Fe:festival.exe /Fo:"%TEMP%\\" >nul
if errorlevel 1 goto chyba_prekladu

rem --- testy: sh z Git for Windows ---
:testy
set "SH="
where sh >nul 2>nul && set "SH=sh"
if defined SH goto spustit
for /f "delims=" %%g in ('where git 2^>nul') do if not defined SH if exist "%%~dpg..\bin\sh.exe" set "SH=%%~dpg..\bin\sh.exe"
if not defined SH if exist "%ProgramFiles%\Git\bin\sh.exe" set "SH=%ProgramFiles%\Git\bin\sh.exe"
if not defined SH goto bez_sh

:spustit
echo.
"%SH%" tests/run.sh ./festival.exe
goto konec

:chyba_prekladu
echo Preklad selhal, testy se nespustily.
goto konec

:bez_prekladace
echo Nenasel jsem prekladac C. Nainstalujte gcc (MinGW, MSYS2) nebo Visual Studio s C++.
goto konec

:bez_sh
echo Nenasel jsem sh. Nainstalujte Git for Windows (obsahuje Git Bash).
goto konec

:konec
rem pri spusteni dvojklikem nechat okno otevrene
echo %cmdcmdline% | find /i "%~0" >nul && pause
endlocal
