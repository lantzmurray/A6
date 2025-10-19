@echo off
echo ========================================
echo L6 Nova MinGW Build Fix Tool
echo ========================================
echo.

echo This script will fix the MinGW build issues by:
echo 1. Adding MinGW to PATH if needed
echo 2. Installing missing ninja.exe via MSYS2
echo 3. Testing the build configuration
echo.

REM Check if MinGW directory exists
if not exist "C:\msys64\mingw64\bin" (
    echo ERROR: MinGW directory not found at C:\msys64\mingw64\bin
    echo Please install MSYS2 from https://www.msys2.org/ first
    pause
    exit /b 1
)

echo [1] Checking MinGW PATH configuration...
echo %PATH% | findstr /i "C:\msys64\mingw64\bin" >nul
if %ERRORLEVEL% neq 0 (
    echo MinGW not in PATH, adding temporarily...
    set PATH=%PATH%;C:\msys64\mingw64\bin
    echo MinGW added to PATH for this session
) else (
    echo MinGW already in PATH
)

echo.
echo [2] Testing MinGW tools availability...
where gcc >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo ✓ GCC found: 
    where gcc
) else (
    echo ✗ GCC still not found after PATH fix
)

where ninja >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo ✓ Ninja found:
    where ninja
) else (
    echo ✗ Ninja not found - will install via MSYS2
    goto :install_ninja
)

goto :test_build

:install_ninja
echo.
echo [3] Installing Ninja build system via MSYS2...
echo This will open MSYS2 and install ninja automatically
echo.

REM Create a temporary script for MSYS2
echo @echo off > temp_install_ninja.bat
echo echo Installing ninja via pacman... >> temp_install_ninja.bat
echo C:\msys64\usr\bin\bash.exe -lc "pacman -S --noconfirm mingw-w64-x86_64-ninja" >> temp_install_ninja.bat
echo echo Ninja installation completed >> temp_install_ninja.bat
echo pause >> temp_install_ninja.bat

echo Running MSYS2 installation...
call temp_install_ninja.bat
del temp_install_ninja.bat

echo.
echo [4] Verifying Ninja installation...
where ninja >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo ✓ Ninja successfully installed:
    where ninja
    ninja --version
) else (
    echo ✗ Ninja installation failed or not in PATH
    echo Manual installation may be required
)

:test_build
echo.
echo [5] Testing CMake configuration with Ninja...
if exist build (
    echo Cleaning existing build directory...
    rmdir /s /q build
)

mkdir build
cd build

echo Running CMake test configuration...
cmake .. -G "Ninja" -DBUILD_TESTS=OFF -DBUILD_LIBRARY_IMPORTER=OFF
if %ERRORLEVEL% equ 0 (
    echo.
    echo ✓ CMake configuration successful!
    echo The build environment is now properly configured.
    echo.
    echo You can now run: build_mingw_ninja.bat
    cd ..
    goto :success
) else (
    echo.
    echo ✗ CMake configuration still failing
    cd ..
    goto :troubleshoot
)

:success
echo.
echo ========================================
echo SUCCESS: MinGW build environment fixed!
echo ========================================
echo.
echo Next steps:
echo 1. Run: build_mingw_ninja.bat
echo 2. Or use the original: build_mingw.bat (if ninja.exe was installed)
echo.
echo The build should now work correctly.
pause
exit /b 0

:troubleshoot
echo.
echo ========================================
echo TROUBLESHOOTING: Issues still present
echo ========================================
echo.
echo If CMake still fails, try these manual steps:
echo.
echo 1. Open MSYS2 MinGW 64-bit terminal
echo 2. Run: pacman -Syu
echo 3. Run: pacman -S mingw-w64-x86_64-toolchain
echo 4. Run: pacman -S mingw-w64-x86_64-ninja
echo 5. Close and reopen your regular command prompt
echo 6. Run: build_mingw_ninja.bat
echo.
echo Alternative: Use Visual Studio build instead
echo Run: build.bat (requires Visual Studio 2019/2022)
echo.
pause
exit /b 1