@echo off
echo ========================================
echo MinGW Build Diagnosis Tool
echo ========================================
echo.

echo [1] Checking PATH environment...
echo Current PATH (MinGW-related entries):
echo %PATH% | findstr /i "mingw\|msys"
echo.

echo [2] Checking for GCC compiler...
where gcc >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo Found GCC at:
    where gcc
    gcc --version | findstr "gcc"
) else (
    echo GCC NOT FOUND in PATH
)
echo.

echo [3] Checking for G++ compiler...
where g++ >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo Found G++ at:
    where g++
) else (
    echo G++ NOT FOUND in PATH
)
echo.

echo [4] Checking for make tools...
echo Looking for mingw32-make.exe:
where mingw32-make >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo Found mingw32-make at:
    where mingw32-make
) else (
    echo mingw32-make NOT FOUND
)

echo Looking for make.exe:
where make >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo Found make at:
    where make
) else (
    echo make NOT FOUND
)

echo Looking for ninja.exe:
where ninja >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo Found ninja at:
    where ninja
) else (
    echo ninja NOT FOUND
)
echo.

echo [5] Checking MinGW installation directory...
if exist "C:\msys64\mingw64\bin" (
    echo MinGW directory exists: C:\msys64\mingw64\bin
    echo Checking for make tools in MinGW directory:
    dir "C:\msys64\mingw64\bin\*make*" /b 2>nul
    if %ERRORLEVEL% neq 0 (
        echo No make tools found in C:\msys64\mingw64\bin
    )
    echo.
    echo Checking for ninja in MinGW directory:
    dir "C:\msys64\mingw64\bin\ninja.exe" /b 2>nul
    if %ERRORLEVEL% neq 0 (
        echo ninja.exe not found in C:\msys64\mingw64\bin
    ) else (
        echo ninja.exe found in MinGW directory
    )
) else (
    echo MinGW directory NOT found: C:\msys64\mingw64\bin
)
echo.

echo [6] Checking CMake availability...
where cmake >nul 2>&1
if %ERRORLEVEL% equ 0 (
    echo Found CMake at:
    where cmake
    cmake --version | findstr "cmake"
) else (
    echo CMake NOT FOUND in PATH
)
echo.

echo [7] Diagnosis Summary:
echo ========================================
if exist "C:\msys64\mingw64\bin\gcc.exe" (
    echo ✓ GCC compiler is installed
) else (
    echo ✗ GCC compiler is missing
)

if exist "C:\msys64\mingw64\bin\mingw32-make.exe" (
    echo ✓ mingw32-make is installed
) else (
    echo ✗ mingw32-make is MISSING (this is the main issue!)
)

if exist "C:\msys64\mingw64\bin\ninja.exe" (
    echo ✓ ninja build system is available
) else (
    echo ✗ ninja build system is missing
)

if exist "C:\msys64\mingw64\bin\cmake.exe" (
    echo ✓ CMake is installed
) else (
    echo ✗ CMake is missing
)
echo.

echo [8] Recommended Solutions:
echo ========================================
echo The main issue is missing mingw32-make.exe
echo.
echo Option 1: Install missing make tool:
echo   pacman -S mingw-w64-x86_64-make
echo.
echo Option 2: Use Ninja instead (recommended):
echo   pacman -S mingw-w64-x86_64-ninja
echo   Then modify build_mingw.bat to use: -G "Ninja"
echo.
echo Option 3: Install complete MinGW toolchain:
echo   pacman -S mingw-w64-x86_64-toolchain
echo.

pause