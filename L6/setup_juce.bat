@echo off
echo ========================================
echo JUCE Setup for L6 Nova
echo ========================================
echo.

echo This script will download and set up JUCE framework
echo since the project is not a git repository.
echo.

REM Check if JUCE directory already exists
if exist JUCE (
    echo JUCE directory already exists.
    echo Removing existing JUCE directory...
    rmdir /s /q JUCE
)

echo.
echo [1] Downloading JUCE framework...
echo This may take a few minutes...

REM Create a temporary directory for download
if not exist temp_download mkdir temp_download

REM Download JUCE using curl (available in Windows 10+)
echo Downloading JUCE 7.0.8...
curl -L -o temp_download/JUCE-7.0.8.zip "https://github.com/juce-framework/JUCE/releases/download/7.0.8/JUCE-7.0.8.zip"
if %ERRORLEVEL% neq 0 (
    echo.
    echo ERROR: Failed to download JUCE!
    echo.
    echo Alternative solutions:
    echo 1. Manually download JUCE from https://juce.com/get-juce
    echo 2. Extract to JUCE directory in this folder
    echo 3. Initialize git repository and add JUCE as submodule
    echo.
    pause
    exit /b 1
)

echo.
echo [2] Extracting JUCE...

REM Extract using Windows built-in tar (Windows 10+)
tar -xf temp_download/JUCE-7.0.8.zip -C temp_download
if %ERRORLEVEL% neq 0 (
    echo ERROR: Failed to extract JUCE archive!
    echo Trying alternative extraction method...
    
    REM Try using PowerShell as fallback
    powershell -Command "Expand-Archive -Path 'temp_download\JUCE-7.0.8.zip' -DestinationPath 'temp_download' -Force"
    if %ERRORLEVEL% neq 0 (
        echo ERROR: Both extraction methods failed!
        echo Please extract JUCE manually.
        pause
        exit /b 1
    )
)

echo.
echo [3] Setting up JUCE directory...

REM Move JUCE to the expected location
move temp_download\JUCE-7.0.8 JUCE
if %ERRORLEVEL% neq 0 (
    echo ERROR: Failed to move JUCE directory!
    pause
    exit /b 1
)

echo.
echo [4] Cleaning up temporary files...
rmdir /s /q temp_download

echo.
echo [5] Verifying JUCE installation...
if exist JUCE\CMakeLists.txt (
    echo ✓ JUCE successfully installed!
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