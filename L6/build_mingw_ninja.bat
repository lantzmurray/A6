@echo off
echo Building L6 Nova VST3 and Standalone with MinGW (Ninja)...
echo.

REM Check if MinGW is available
where gcc >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo MinGW not found! Please install MinGW or MSYS2 with mingw-w64.
    echo.
    echo To install MinGW:
    echo 1. Download MSYS2 from https://www.msys2.org/
    echo 2. Run MSYS2 and install mingw-w64 toolchain:
    echo    pacman -Syu
    echo    pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja
    echo 3. Add C:\msys64\mingw64\bin to your PATH
    pause
    exit /b 1
)

echo Found MinGW compiler
gcc --version
echo.

REM Check if Ninja is available
where ninja >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo Ninja not found! Please install Ninja build system.
    echo.
    echo To install Ninja with MSYS2:
    echo    pacman -S mingw-w64-x86_64-ninja
    echo.
    echo Or download from: https://github.com/ninja-build/ninja/releases
    pause
    exit /b 1
)

echo Found Ninja build system
ninja --version
echo.

REM Clean build directory if it exists
if exist build (
    echo Cleaning existing build directory...
    rmdir /s /q build
)

REM Create fresh build directory
echo Creating build directory...
mkdir build
cd build

REM Configure with CMake using Ninja
echo Configuring project with MinGW and Ninja...
cmake .. -G "Ninja" -DBUILD_TESTS=OFF -DBUILD_LIBRARY_IMPORTER=OFF
if %ERRORLEVEL% neq 0 (
    echo CMake configuration failed!
    echo.
    echo Possible solutions:
    echo 1. Make sure MinGW and Ninja are in your PATH
    echo 2. Check that JUCE submodule is initialized:
    echo    git submodule update --init --recursive
    echo 3. Try running from MSYS2 MinGW 64-bit shell
    echo 4. Run diagnose_mingw.bat for detailed troubleshooting
    pause
    exit /b 1
)

REM Build the project
echo Building project...
cmake --build . --config Release
if %ERRORLEVEL% neq 0 (
    echo Build failed!
    echo.
    echo Check the error messages above for details.
    pause
    exit /b 1
)

echo.
echo Build completed successfully!
echo VST3 plugin and standalone executable should be in:
echo %CD%\artifacts\VST3\Release
echo %CD%\artifacts\Standalone\Release

REM Copy to dist folder for easy access
echo.
echo Copying to dist folder...
if not exist ..\dist mkdir ..\dist
copy /Y artifacts\VST3\Release\L6Nova.vst3 ..\dist\
copy /Y artifacts\Standalone\Release\L6Nova.exe ..\dist\
copy /Y artifacts\Standalone\Release\L6Nova.pdb ..\dist\

REM Copy default presets
echo Copying default presets...
if not exist ..\dist\DefaultPresets mkdir ..\dist\DefaultPresets
xcopy /Y /E ..\Source\Presets\DefaultPresets ..\dist\DefaultPresets\

echo.
echo All done! Check the dist folder for the executables.
echo.
echo To test:
echo 1. Run L6Nova.exe (standalone)
echo 2. Load L6Nova.vst3 in your DAW
echo.
pause