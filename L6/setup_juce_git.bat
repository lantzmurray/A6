@echo off
echo ========================================
echo JUCE Setup via Git for L6 Nova
echo ========================================
echo.

echo This script will clone JUCE framework using git
echo since the download method failed.
echo.

REM Check if git is available
where git >nul 2>&1
if %ERRORLEVEL% neq 0 (
    echo ERROR: Git not found in PATH!
    echo.
    echo Please install Git from https://git-scm.com/
    echo Or use the manual download method described in BUILD_INSTRUCTIONS.md
    pause
    exit /b 1
)

echo Found Git:
git --version
echo.

REM Check if JUCE directory already exists
if exist JUCE (
    echo JUCE directory already exists.
    echo Removing existing JUCE directory...
    rmdir /s /q JUCE
)

echo.
echo [1] Cloning JUCE framework from GitHub...
echo This may take a few minutes...

REM Clone JUCE repository
git clone --depth 1 --branch 7.0.8 https://github.com/juce-framework/JUCE.git
if %ERRORLEVEL% neq 0 (
    echo.
    echo ERROR: Failed to clone JUCE repository!
    echo.
    echo Possible solutions:
    echo 1. Check your internet connection
    echo 2. Try again: git clone --depth 1 https://github.com/juce-framework/JUCE.git
    echo 3. Manually download JUCE from https://juce.com/get-juce
    pause
    exit /b 1
)

echo.
echo [2] Verifying JUCE installation...
if exist JUCE\CMakeLists.txt (
    echo ✓ JUCE successfully cloned!
    echo ✓ CMakeLists.txt found in JUCE directory
) else (
    echo ✗ JUCE installation verification failed!
    echo CMakeLists.txt not found in JUCE directory
    pause
    exit /b 1
)

if exist JUCE\modules (
    echo ✓ JUCE modules directory found
) else (
    echo ✗ JUCE modules directory missing!
    pause
    exit /b 1
)

echo.
echo [3] Checking JUCE version...
if exist JUCE\JUCE_VERSION.txt (
    echo JUCE version:
    type JUCE\JUCE_VERSION.txt
) else (
    echo JUCE version information not found, but installation appears successful
)

echo.
echo ========================================
echo SUCCESS: JUCE setup completed!
echo ========================================
echo.
echo JUCE framework is now ready for building.
echo You can now run:
echo   build_mingw_ninja.bat  (for MinGW build)
echo   build.bat              (for Visual Studio build)
echo.
pause