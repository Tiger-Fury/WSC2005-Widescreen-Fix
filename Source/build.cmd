@echo off
setlocal
for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%i"
if not defined VSROOT exit /b 1
call "%VSROOT%\VC\Auxiliary\Build\vcvars32.bat"
if errorlevel 1 exit /b 1
cd /d "%~dp0"
if not exist build mkdir build
cl /nologo /std:c++17 /O2 /MT /EHsc /DWIN32_LEAN_AND_MEAN /LD WSC2005Widescreen.cpp /Fobuild\WSC2005Widescreen.obj /link /OUT:..\WSC2005Widescreen.asi /IMPLIB:build\WSC2005Widescreen.lib /MACHINE:X86
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /O2 /MT /EHsc /DWIN32_LEAN_AND_MEAN Test.cpp /Fobuild\Test.obj /Febuild\Test.exe
if errorlevel 1 exit /b 1
build\Test.exe
exit /b %errorlevel%
