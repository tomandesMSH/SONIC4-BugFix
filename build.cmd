@echo off
rem Builds build\dinput8.dll (32-bit). Needs Visual Studio with the C++ x86 tools.
setlocal
cd /d "%~dp0"
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do set VS=%%i
call "%VS%\VC\Auxiliary\Build\vcvars32.bat" >nul || exit /b 1
if not exist build mkdir build
cl /nologo /std:c++17 /O2 /W3 /EHsc /MT /utf-8 /LD src\main.cpp /Fo:build\ /Fe:build\dinput8.dll /link /DEF:src\dinput8.def /MAP:build\dinput8.map /IMPLIB:build\dinput8.lib user32.lib || exit /b 1
copy /y S4PhysicsFix.ini build\ >nul
echo OK: build\dinput8.dll
