# L6 Nova Build Instructions

## Prerequisites

1. **Visual Studio 2019 or 2022** (with C++ development tools)
2. **CMake** (version 3.15 or later)
3. **Git** (for cloning submodules)

## Quick Build (Windows)

### Step 1: Clean Previous Build (Important!)
If you have previously built with MinGW or another generator:
```
clean.bat
```

Or manually delete the `build/` directory.

### Step 2: Run the Build Script
```
build.bat
```

The script will:
- Clean the build directory
- Auto-detect Visual Studio version
- Configure the project with CMake
- Build both VST3 and Standalone versions
- Copy executables to the `dist/` folder
- Copy default presets

### Step 3: Test the Executables
- **Standalone**: Run `dist/L6Nova.exe`
- **VST3**: Load `dist/L6Nova.vst3` in your DAW
## MinGW Build Alternative

If you don't have Visual Studio, you can use MinGW with MSYS2:

### Quick MinGW Setup
1. Download MSYS2 from https://www.msys2.org/
2. Run MSYS2 and install the complete toolchain:
   ```bash
   pacman -Syu
   pacman -S mingw-w64-x86_64-toolchain mingw-w64-x86_64-ninja
   ```
3. Add `C:\msys64\mingw64\bin` to your PATH
4. Run `build_mingw_ninja.bat` (recommended) or `build_mingw.bat`

### MinGW Build Scripts
- `build_mingw_ninja.bat` - Uses Ninja build system (faster, recommended)
- `build_mingw.bat` - Uses traditional MinGW Makefiles
- `diagnose_mingw.bat` - Diagnostic tool for MinGW issues
- `fix_mingw_build.bat` - Automatic fix for common MinGW problems


## Manual Build (Advanced)

### 1. Clean Previous Build
```
rmdir /s /q build
mkdir build
cd build
```

### 2. Configure with CMake
For Visual Studio 2019:
```
cmake .. -G "Visual Studio 16 2019" -A x64
```

For Visual Studio 2022:
```
cmake .. -G "Visual Studio 17 2022" -A x64
```

### 3. Build the Project
```
cmake --build . --config Release
```

### 4. Locate Executables
- **VST3 Plugin**: `build/artifacts/VST3/Release/L6Nova.vst3`
- **Standalone**: `build/artifacts/Standalone/Release/L6Nova.exe`

## Troubleshooting

### Common Issues and Solutions

#### 1. "Generator does not match" Error
**Problem**: Previously configured with different generator (MinGW vs Visual Studio)

**Solution**: 
```
clean.bat
build.bat
```

#### 2. "JUCE submodule not found" Error
**Problem**: JUCE submodule not initialized

**Solution**:
```
git submodule update --init --recursive
```

#### 3. "Visual Studio not found" Error
**Problem**: Visual Studio with C++ tools not installed or not found

**Solution**:
- Install Visual Studio 2019 or 2022 with "Desktop development with C++"
- Use "Developer Command Prompt for VS" to run the build
- Or run the script with admin privileges

#### 4. Build Compilation Errors
**Problem**: Source code compilation errors

**Solution**:
- Ensure all source files exist in the correct directories
- Check that JUCE is properly initialized
#### 4. "CMAKE_MAKE_PROGRAM is not set" Error (MinGW)
**Problem**: Missing mingw32-make.exe or ninja.exe

**Solution**:
- Run `fix_mingw_build.bat` to automatically fix the issue
- Or manually install: `pacman -S mingw-w64-x86_64-ninja`
- Then use `build_mingw_ninja.bat`

- Try building with Debug configuration for more details:
  ```
  cmake --build . --config Debug
  ```

#### 5. Plugin Not Loading in DAW
**Problem**: VST3 plugin not recognized by DAW

**Solution**:
- Verify plugin is in correct directory: `C:/Program Files/Common Files/VST3/L6 Audio/`
- Restart your DAW
- Check DAW's plugin scanner logs
- Try running standalone version first

#### 6. Missing Executables
**Problem**: No .exe or .vst3 files in dist folder

**Solution**:
- Check if build completed without errors
- Look in `build/artifacts/` directories
- Ensure build was done with Release configuration

### Debug Build

For debugging issues:
```
cmake --build . --config Debug
```

This will generate debug symbols and more detailed error messages.

## Build Options

### Enable Tests
```
cmake .. -G "Visual Studio 16 2019" -A x64 -DBUILD_TESTS=ON
```

### Enable Library Importer Tool
```
cmake .. -G "Visual Studio 16 2019" -A x64 -DBUILD_LIBRARY_IMPORTER=ON
```

## Verification

After successful build, verify:

1. **Standalone Application**:
   - Launch `dist/L6Nova.exe`
   - Check GUI loads correctly
   - Verify default presets are available

2. **VST3 Plugin**:
   - Load in your DAW
   - Check parameters are visible
   - Test audio output

3. **Preset System**:
   - Default presets should load automatically
   - Check Blue Static, Acidic, Brain Activity, Ambient Fields are present

## Project Structure

```
L6/
├── build.bat                    # Windows build script
├── clean.bat                    # Clean build files
├── CMakeLists.txt               # Main CMake configuration
├── BUILD_INSTRUCTIONS.md       # This file
├── Source/                      # Source code
│   ├── Main.cpp                 # Entry point
│   ├── PluginProcessor.cpp/h    # Audio processor
│   ├── PluginEditor.cpp/h       # GUI editor
│   ├── DSP/                     # DSP engine
│   ├── GUI/                     # GUI components
│   ├── Presets/                 # Preset system
│   └── Tools/                   # Utility tools
├── Reference/                   # Reference materials
│   └── Libraries/               # A6 library files
├── build/                       # Build output (temporary)
└── dist/                        # Final executables
    ├── L6Nova.exe               # Standalone executable
    ├── L6Nova.vst3              # VST3 plugin
    └── DefaultPresets/          # Default presets
```

## Development Notes

- The build system automatically detects Visual Studio 2019/2022
- All build artifacts are cleaned before each build to prevent conflicts
- Default presets are copied to the dist folder for easy access
- The build script provides detailed error messages and suggestions

## Getting Help

If you encounter issues:

1. Run `clean.bat` first to ensure a fresh build
2. Check that Visual Studio with C++ tools is installed
3. Verify JUCE submodule is initialized
4. Try building from Developer Command Prompt for VS
5. Check the error messages in the build output for specific issues

For more detailed information, see the PROJECT_NOTES.md file.