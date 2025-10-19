@echo off
echo Building L6 Nova VST3 and Standalone...
echo.

REM Detect Visual Studio version
set VS_VERSION=
set VS_PATH=
if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise\VC\Auxiliary\Build\vcvars64.bat" (
    set VS_VERSION=Visual Studio 16 2019
    set VS_PATH="C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\VC\Auxiliary\Build\vcvars64.bat" (
    set VS_VERSION=Visual Studio 16 2019
    set VS_PATH="C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat" (
    set VS_VERSION=Visual Studio 16 2019
    set VS_PATH="C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat" (
    set VS_VERSION=Visual Studio 17 2022
    set VS_PATH="C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat" (
    set VS_VERSION=Visual Studio 17 2022
    set VS_PATH="C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" (
    set VS_VERSION=Visual Studio 17 2022
    set VS_PATH="C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
) else (
    echo Visual Studio 2019 or 2022 not found!
    echo.
    echo Please install Visual Studio with C++ development tools.
    echo See INSTALL_CPP_TOOLS.md for installation instructions.
    echo.
    echo Alternative: Use MinGW/MSYS2
    echo Run build_mingw.bat instead if you have MinGW installed.
    echo.
    echo Quick MinGW installation:
    echo 1. Download MSYS2 from https://www.msys2.org/
    echo 2. Run MSYS2 and install: pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake
    echo 3. Add C:\msys64\mingw64\bin to your PATH
    echo 4. Run build_mingw.bat
    pause
    exit /b 1
)

echo Found %VS_VERSION%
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

REM Configure with CMake
echo Configuring project...
cmake .. -G "%VS_VERSION%" -A x64 -DBUILD_TESTS=OFF -DBUILD_LIBRARY_IMPORTER=OFF
if %ERRORLEVEL% neq 0 (
    echo CMake configuration failed!
    echo.
    echo Possible solutions:
    echo 1. Make sure Visual Studio with C++ tools is installed
    echo 2. Check that JUCE submodule is initialized:
    echo    git submodule update --init --recursive
    echo 3. Try running from Developer Command Prompt for VS
    echo 4. Alternative: Use MinGW with build_mingw.bat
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
    echo.
    echo Alternative: Try MinGW build with build_mingw.bat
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