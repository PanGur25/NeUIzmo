@echo off
rem Builds and runs the test of the example with MSVC. It opens no window; AddressSanitizer watches the memory.
setlocal
cd /d "%~dp0.."

if defined VSCMD_VER goto :compile
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS echo MSVC not found & exit /b 1
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1

:compile
if not exist build\test mkdir build\test
set "WZ=libs\winzigizmo\src"
cl /nologo /std:c11 /Zi /O1 /W3 /utf-8 /fsanitize=address /D_CRT_SECURE_NO_WARNINGS ^
    /Isrc /Ilibs\neuklear /Ilibs\winzigizmo\include /Fobuild\test\ /Fdbuild\test\ /Febuild\test\test_example.exe ^
    debug\test_example.c %WZ%\*.c %WZ%\math\*.c %WZ%\handles\*.c %WZ%\interaction\*.c %WZ%\draw\*.c || exit /b 1
build\test\test_example.exe
