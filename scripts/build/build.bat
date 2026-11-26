@echo off
rem One build entry: resolve repo from script location, configure shared preset, then build the selected config.
rem Optional run launches the GUI only after success. Build does not install or publish a package.
setlocal EnableExtensions
cd /d "%~dp0..\.."
set "CONFIG=%~1"
set "DO_RUN=%~2"
if "%CONFIG%"=="" set "CONFIG=Debug"
if /I "%CONFIG%"=="run" (
    set "CONFIG=Debug"
    set "DO_RUN=run"
)
set "PRESET="
if /I "%CONFIG%"=="Debug" set "PRESET=debug"
if /I "%CONFIG%"=="Release" set "PRESET=release"
if not defined PRESET (
    echo Usage: build.bat [Debug^|Release^|run] [run]
    exit /b 2
)
rem Prefer PATH, then discover VS-bundled CMake via vswhere; never assume a developer-specific install drive.
set "CMAKE=cmake"
where cmake >nul 2>nul
if not errorlevel 1 goto :have_cmake
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto :no_cmake
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSPATH=%%i"
set "CMAKE=%VSPATH%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
if not exist "%CMAKE%" goto :no_cmake
:have_cmake
rem Configure before build so changed CMake inputs and generated template copies are current.
"%CMAKE%" --preset vs2022-x64
if errorlevel 1 exit /b 1
"%CMAKE%" --build --preset %PRESET% --parallel
if errorlevel 1 exit /b 1
echo Build succeeded: %CD%\build\vs\bin\%CONFIG%\CredLedger.exe
if /I "%DO_RUN%"=="run" start "" "build\vs\bin\%CONFIG%\CredLedger.exe"
exit /b 0
:no_cmake
echo CMake not found. Install Visual Studio 2022 C++ tools or add CMake to PATH.
exit /b 1
