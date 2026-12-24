@echo off
rem Builds the example, build\neuizmo.exe, with MSVC. Everything it needs is in this folder.
setlocal
cd /d "%~dp0"

if defined VSCMD_VER goto :compile
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS echo MSVC not found & exit /b 1
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1

:compile
if not exist build\obj mkdir build\obj
if not exist build\styles mkdir build\styles
copy /y libs\neuklear\styles\renaissance.nks build\styles\ >nul || exit /b 1

set "WZ=libs\winzigizmo\src"
cl /nologo /std:c11 /O2 /W3 /utf-8 /D_CRT_SECURE_NO_WARNINGS ^
    /Isrc /Ilibs\neuklear /Ilibs\winzigizmo\include /Fobuild\obj\ /Febuild\neuizmo.exe ^
    example\main.c %WZ%\*.c %WZ%\math\*.c %WZ%\handles\*.c %WZ%\interaction\*.c %WZ%\draw\*.c || exit /b 1

echo OK: build\neuizmo.exe
