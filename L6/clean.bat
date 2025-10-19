@echo off
echo Cleaning L6 Nova build files...
echo.

REM Remove build directory
if exist build (
    echo Removing build directory...
    rmdir /s /q build
    echo Build directory removed.
) else (
    echo Build directory does not exist.
)

REM Remove dist directory
if exist dist (
    echo Removing dist directory...
    rmdir /s /q dist
    echo Dist directory removed.
) else (
    echo Dist directory does not exist.
)

REM Remove CMake cache files
if exist CMakeCache.txt (
    echo Removing CMakeCache.txt...
    del CMakeCache.txt
)

if exist CMakeFiles (
    echo Removing CMakeFiles directory...
    rmdir /s /q CMakeFiles
)

echo.
echo Clean completed!
echo You can now run build.bat for a fresh build.
pause