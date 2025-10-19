# Installing C++ Development Tools for L6 Nova

This guide covers installing the necessary C++ development tools to build the L6 Nova synthesizer.

## Option 1: Visual Studio (Recommended for Windows)

### Installation Steps
1. Download Visual Studio 2019 or 2022 from https://visualstudio.microsoft.com/
2. Run the installer
3. Select "Desktop development with C++" workload
4. Ensure these components are included:
   - MSVC v142 - C++ x64/x86 build tools
   - Windows 10 SDK (latest version)
   - CMake tools for Visual Studio

### Verification
Open "Developer Command Prompt for VS" and run:
```
cl
cmake --version
```

## Option 2: MinGW/MSYS2 (Alternative)

### Installation Steps

#### 1. Download MSYS2
- Go to https://www.msys2.org/
- Download the installer (x86_64)
- Run the installer and accept defaults

#### 2. Update MSYS2 Packages
Open MSYS2 MinGW 64-bit shell and run:
```bash
pacman -Syu
pacman -Su
```

#### 3. Install Development Tools
In MSYS2 MinGW 64-bit shell:
```bash
pacman -S mingw-w64-x86_64-gcc
pacman -S mingw-w64-x86_64-cmake
pacman -S mingw-w64-x86_64-make
pacman -S git
```

#### 4. Add to PATH
Add `C:\msys64\mingw64\bin` to your Windows PATH:
1. Press Windows key + R
2. Type "sysdm.cpl" and press Enter
3. Go to Advanced tab → Environment Variables
4. Find "Path" in System variables → Edit
5. Add New → `C:\msys64\mingw64\bin`
6. Click OK on all windows

#### 5. Restart Command Prompt
Close and reopen Command Prompt to refresh PATH

### Verification
Open new Command Prompt and run:
```
gcc --version
cmake --version
mingw32-make --version
```

## Option 3: Visual Studio Code + MinGW

### Installation Steps

#### 1. Install Visual Studio Code
- Download from https://code.visualstudio.com/
- Install the C/C++ extension

#### 2. Install MinGW (follow Option 2)
- Install MSYS2 and MinGW as described above
- Add MinGW to PATH

#### 3. Configure VS Code
- Open VS Code
- Install C/C++ extension
- Create `.vscode/c_cpp_properties.json`:
```json
{
    "configurations": [
        {
            "name": "Win32",
            "includePath": [
                "${workspaceFolder}/**",
                "C:/msys64/mingw64/include/**"
            ],
            "defines": [],
            "compilerPath": "C:/msys64/mingw64/bin/gcc.exe",
            "cStandard": "c17",
            "cppStandard": "c++17",
            "intelliSenseMode": "windows-gcc-x64"
        }
    ],
    "version": 4
}
```

## Building L6 Nova After Installation

### With Visual Studio
```batch
build.bat
```

### With MinGW
```batch
build_mingw.bat
```

### With VS Code Terminal
1. Open VS Code in L6 directory
2. Open terminal (Ctrl+`)
3. Run:
```bash
# For MinGW
./build_mingw.bat

# Or for Visual Studio (if available)
./build.bat
```

## Troubleshooting

### "gcc is not recognized"
- Verify MinGW is installed correctly
- Check that MinGW bin directory is in PATH
- Restart Command Prompt after adding to PATH

### "cmake is not recognized"
- Verify CMake is installed
- Check that CMake bin directory is in PATH
- For MinGW, ensure cmake-mingw is installed

### "make is not recognized"
- MinGW uses `mingw32-make` instead of `make`
- Create a batch file `make.bat` containing:
```batch
@mingw32-make %*
```

### Git Issues
- Verify Git is installed
- Check Git is in PATH
- Initialize JUCE submodules:
```bash
git submodule update --init --recursive
```

### JUCE Submodule Issues
If JUCE submodule is missing:
```bash
git submodule add https://github.com/juce-framework/JUCE.git
git submodule update --init --recursive
```

## Recommended Setup

For most Windows users, **Visual Studio 2019/2022** is recommended because:
- Better integration with Windows
- More reliable CMake support
- Better debugging tools
- Official JUCE support

MinGW/MSYS2 is a good alternative if:
- You prefer open-source tools
- Visual Studio is too large
- You're already familiar with GCC toolchain

## Next Steps

After installing C++ tools:

1. Verify installation with the commands above
2. Clone or update JUCE submodules
3. Run the appropriate build script
4. Test the generated executables

For more help, see BUILD_INSTRUCTIONS.md or create an issue in the project repository.