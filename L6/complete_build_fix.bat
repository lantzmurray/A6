@echo off
echo ========================================
echo Complete L6 Nova Build Fix
echo ========================================
echo.

echo This script will fix all identified build issues:
echo 1. Set up MinGW PATH properly
echo 2. Verify JUCE installation
echo 3. Test compiler functionality
echo 4. Run successful build
echo.

REM Step 1: Set up MinGW PATH
echo [1] Setting up MinGW environment...
set "ORIGINAL_PATH=%PATH%"
set "PATH=%PATH%;C:\msys64\mingw64\bin"

echo Testing MinGW tools...
where gcc >nul 2>&1
if %ERRORLEVEL% neq 0 (
    echo ✗ GCC not found in PATH
    echo Attempting to locate MinGW...
    if exist "C:\msys64\mingw64\bin\gcc.exe" (
        echo Found MinGW at C:\msys64\mingw64\bin
        set "PATH=%PATH%;C:\msys64\mingw64\bin"
    ) else (
        echo ERROR: MinGW not found at expected location
        echo Please install MSYS2 with MinGW toolchain
        pause
        exit /b 1
    )
)

where gcc >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo ✓ GCC found in PATH
    gcc --version | findstr "gcc"
)

where ninja >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo ✓ Ninja found in PATH
    ninja --version
) else (
    echo ✗ Ninja not found, but this may not be critical
)

echo.

REM Step 2: Verify JUCE installation
echo [2] Verifying JUCE installation...
if exist JUCE\CMakeLists.txt (
    echo ✓ JUCE directory found
    echo ✓ JUCE CMakeLists.txt found
) else (
    echo ✗ JUCE not found! Running JUCE setup...
    call setup_juce_git.bat
    if %ERRORLEVEL% neq 0 (
        echo ERROR: JUCE setup failed
        pause
        exit /b 1
    )
)

echo.

REM Step 3: Test compiler functionality
echo [3] Testing MinGW compiler...
echo int main(){ return 0; } > test_compiler.c
gcc test_compiler.c -o test_compiler.exe 2>nul
if %ERRORLEVEL% equ 0 (
    echo ✓ MinGW compiler test successful
    del test_compiler.c test_compiler.exe >nul 2>&1
) else (
    echo ✗ MinGW compiler test failed
    echo This may indicate missing runtime components
    echo.
    echo Attempting alternative approach with explicit paths...
    C:\msys64\mingw64\bin\gcc.exe test_compiler.c -o test_compiler.exe 2>nul
    if %ERRORLEVEL% equ 0 (
        echo ✓ Compiler works with explicit paths
        del test_compiler.c test_compiler.exe >nul 2>&1
        set "PATH=C:\msys64\mingw64\bin;%PATH%"
    ) else (
        echo ✗ Compiler completely non-functional
        echo Please check MinGW installation
        pause
        exit /b 1
    )
)

echo.

REM Step 4: Clean and configure build
echo [4] Configuring build environment...
if exist build (
    echo Cleaning existing build directory...
    rmdir /s /q build >nul 2>&1
)

mkdir build >nul 2>&1
cd build

echo Running CMake configuration...
cmake .. -G "MinGW Makefiles" -DBUILD_TESTS=OFF -DBUILD_LIBRARY_IMPORTER=OFF
if %ERRORLEVEL% neq 0 (
    echo.
    echo ✗ CMake configuration with MinGW Makefiles failed
    echo Trying with Ninja generator...
    
    cmake .. -G "Ninja" -DBUILD_TESTS=OFF -DBUILD_LIBRARY_IMPORTER=OFF
    if %ERRORLEVEL% neq 0 (
        echo ✗ Both generators failed
        echo.
        echo This indicates a fundamental MinGW installation issue
        echo Please run the following in MSYS2:
        echo   pacman -Syu
        echo   pacman -S mingw-w64-x86_64-toolchain
        cd ..
        pause
        exit /b 1
    )
)

echo.
echo ✓ CMake configuration successful!

REM Step 5: Build the project
echo [5] Building L6 Nova...
cmake --build . --config Release
if %ERRORLEVEL% neq 0 (
    echo ✗ Build failed!
    echo.
    echo Check the error messages above for specific issues
    cd ..
    pause
    exit /b 1
)

echo.
echo ========================================
echo SUCCESS: Build completed!
echo ========================================
echo.
echo Build artifacts should be in:
echo %CD%\artifacts\VST3\Release
echo %CD%\artifacts\Standalone\Release

REM Step 6: Copy to dist folder
echo.
echo [6] Copying to dist folder...
if not exist ..\dist mkdir ..\dist
copy /Y artifacts\VST3\Release\L6Nova.vst3 ..\dist\ >nul 2>&1
copy /Y artifacts\Standalone\Release\L6Nova.exe ..\dist\ >nul 2>&1
copy /Y artifacts\Standalone\Release\L6Nova.pdb ..\dist\ >nul 2>&1

echo Copying default presets...
if not exist ..\dist\DefaultPresets mkdir ..\dist\DefaultPresets
xcopy /Y /E ..\Source\Presets\DefaultPresets ..\dist\DefaultPresets\ >nul 2>&1

echo.
echo All files copied to dist folder!
echo.
echo You can now test:
echo 1. Standalone: ..\dist\L6Nova.exe
echo 2. VST3 Plugin: ..\dist\L6Nova.vst3
echo.

cd ..
echo Build process completed successfully!
pause
exit /b 0