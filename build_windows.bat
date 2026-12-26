@echo off
setlocal
echo ======================================================
echo   BASS-X2 — Windows 11 x64 VST3 & Standalone Builder
echo ======================================================
echo.

where cmake >nul 2>&1
if errorlevel 1 (
    echo [ERROR] CMake nije pronadjen. Instaliraj CMake i Visual Studio 2022 Build Tools (Desktop C++).
    pause
    exit /b 1
)

echo [1/3] Configuring CMake (Visual Studio 2022 x64)...
cmake -B build-win -G "Visual Studio 17 2022" -A x64 -DBASSX2_BUILD_TESTS=ON
if errorlevel 1 (
    echo [ERROR] CMake configure failed.
    pause
    exit /b 1
)

echo.
echo [2/3] Building BASS-X2 VST3 and Standalone (Release)...
cmake --build build-win --config Release --target BASS_X2_VST3 BASS_X2_Standalone -- /m
if errorlevel 1 (
    echo [ERROR] Build failed.
    pause
    exit /b 1
)

echo.
echo [3/3] Build complete!
echo   VST3 Plugin : %CD%\build-win\BASS_X2_artefacts\Release\VST3\BASS-X2.vst3
echo   Standalone  : %CD%\build-win\BASS_X2_artefacts\Release\Standalone\BASS-X2.exe
echo.
echo Kopiraj folder BASS-X2.vst3 u:
echo   C:\Program Files\Common Files\VST3\
echo.
pause
