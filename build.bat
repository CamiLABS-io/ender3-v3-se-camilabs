@echo off
setlocal enabledelayedexpansion

echo ============================================================================
echo   Ender 3 V3 SE - Camilabs.io  ^|  Reproducible Build Script (Win64 C++17)
echo ============================================================================

cd /d "%~dp0"
if not exist "build" mkdir "build"

set "VCVARS="

rem 1. Auto-detect any Visual Studio or Build Tools (2026, 2022, 2019) via vswhere
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto :manual_search
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
    if exist "%%i\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%%i\VC\Auxiliary\Build\vcvars64.bat"
)

:manual_search
if not "%VCVARS%"=="" goto :build_msvc
if exist "%ProgramFiles%\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%ProgramFiles%\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
if "%VCVARS%"=="" if exist "%ProgramFiles%\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%ProgramFiles%\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
if "%VCVARS%"=="" if exist "%ProgramFiles%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%ProgramFiles%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
if "%VCVARS%"=="" if exist "%ProgramFiles%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%ProgramFiles%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
if "%VCVARS%"=="" if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%ProgramFiles(x86)%\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat"
if "%VCVARS%"=="" if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%ProgramFiles(x86)%\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
if not "%VCVARS%"=="" goto :build_msvc

rem 2. Fallback: MinGW-w64 (g++ and windres)
where g++ >nul 2>nul
if %errorlevel%==0 goto :build_mingw

echo.
echo [ERROR] No C++17 Windows compiler found - install MSVC Build Tools or MinGW-w64.
echo See LEEME.md or README.md for step-by-step instructions.
exit /b 1

:build_msvc
echo [MSVC] Initializing: "%VCVARS%"
call "%VCVARS%" >nul
echo [MSVC] Compiling icon and version resources: src\app.rc
rc /nologo /i src /fo "build\app.res" "src\app.rc"
if errorlevel 1 exit /b 1
echo [MSVC] Compiling standalone static /MT executable...
cl /nologo /O2 /EHsc /std:c++17 /MT /utf-8 /W3 /I src "src\main.cpp" "build\app.res" /Fe:"build\Ender3_Control_Center.exe" /Fo:"build\main.obj" /link /SUBSYSTEM:WINDOWS
if errorlevel 1 exit /b 1
echo.
echo [OK] Build succeeded: build\Ender3_Control_Center.exe
exit /b 0

:build_mingw
echo [MinGW] Compiling resources with windres...
windres -I src "src\app.rc" -O coff -o "build\app.res"
if errorlevel 1 exit /b 1
echo [MinGW] Compiling standalone static executable...
g++ -O2 -std=c++17 -DUNICODE -D_UNICODE -municode -mwindows -static -static-libgcc -static-libstdc++ -I src "src\main.cpp" "build\app.res" -o "build\Ender3_Control_Center.exe" -lcomctl32 -lcomdlg32 -lshell32 -lole32 -lsetupapi -lgdi32 -luser32 -ladvapi32
if errorlevel 1 exit /b 1
echo.
echo [OK] Build succeeded: build\Ender3_Control_Center.exe
exit /b 0