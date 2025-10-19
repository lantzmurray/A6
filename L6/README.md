# L6 Nova VST Synthesizer

L6 Nova is a JUCE-based VST3/Standalone softsynth inspired by the Alesis Andromeda A6. It can import actual A6 presets and banks while using a Diva-like workflow and UI with a blue/grey + dark wood theme.

## Features

- Dual oscillators with sync and ring modulation
- Dual filters with series/parallel routing
- Amp and filter envelopes with multiple curves
- Dual LFOs with tempo sync
- Comprehensive modulation matrix
- A6 SysEx import/export capability
- Professional GUI design matching the Andromeda aesthetic

## Building the Project

### Prerequisites

- CMake 3.15 or higher
- C++17 compatible compiler
- JUCE 7.0 or higher (not included as submodule)

### Build Steps

1. Clone the repository:
   ```
   git clone https://github.com/yourusername/L6-VST.git
   cd L6-VST
   ```

2. Create a build directory:
   ```
   mkdir build
   cd build
   ```

3. Configure with CMake:
   ```
   cmake ..
   ```

4. Build the project:
   ```
   cmake --build .
   ```

### Known Issues

- JUCE is not included as a submodule and needs to be set up separately
- Some parameter references in PluginProcessor.cpp need to be updated to match the new DSP classes

## Testing SysEx Import

The project includes a test application to verify that A6 SysEx files can be imported correctly.

### Running the Test

1. Build the SysExTest executable:
   ```
   cmake --build . --target SysExTest
   ```

2. Run the test:
   ```
   ./SysExTest
   ```

The test will attempt to import all .syx files in the `Reference/a6syxv14001` directory and report the results.

### Expected Test Files

The reference folder should contain the following SysEx files:
- A6_PRST1_1.4001.syx
- A6_PRST2_1.4001.syx
- A6_PRSTmix_1.4001.syx
- A6_USER_1.4001.syx
- A6_USERmix_1.4001.syx

### Import Process

The SysEx import process works as follows:

1. **File Validation**: Checks if the file is a valid A6 SysEx file
2. **Data Unpacking**: Unpacks the 7-bit MIDI data to 8-bit A6 data
3. **Parameter Mapping**: Maps A6 parameters to internal format
4. **Preset Generation**: Creates internal .a6n preset files
5. **Report Generation**: Creates a detailed import report

### Import Results

Successful imports will create .a6n preset files in an "Imported" subdirectory with the same names as the original A6 programs. The test will output a report showing:

- Total programs found
- Successfully imported programs
- Any warnings or errors
- Names of imported presets

## Project Structure

```
L6/
├── CMakeLists.txt
├── README.md
├── PROJECT_NOTES.md
├── Source/
│   ├── Main.cpp
│   ├── PluginProcessor.h/cpp
│   ├── PluginEditor.h/cpp
│   ├── DSP/
│   │   ├── Oscillator.h/cpp
│   │   ├── Filter.h/cpp
│   │   ├── Envelope.h/cpp
│   │   ├── LFO.h/cpp
│   │   ├── Voice.h/cpp
│   │   └── ModMatrix.h/cpp
│   ├── Presets/
│   │   ├── PresetManager.h
│   │   ├── SysExImporter.h/cpp
│   │   └── SysExMapping.h/cpp
│   ├── GUI/
│   │   └── Components/
│   │       └── PresetBrowser.h
│   └── Tests/
│       └── SysExTest.cpp
├── Reference/
│   ├── a6syx.pdf
│   ├── a6syxv14001/
│   │   ├── A6_PRST1_1.4001.syx
│   │   ├── A6_PRST2_1.4001.syx
│   │   ├── A6_PRSTmix_1.4001.syx
│   │   ├── A6_USER_1.4001.syx
│   │   └── A6_USERmix_1.4001.syx
│   └── Docs/
└── build/
```

## Next Steps for Development

1. **Set up JUCE**: Add JUCE as a git submodule or include it in the project
2. **Complete Parameter System**: Implement APVTS and connect all parameters
3. **Integrate Voice Class**: Replace the basic voice implementation with the new L6Voice class
4. **Expand GUI**: Add remaining GUI components and connect them to parameters
5. **Add Effects**: Implement the FX bus and effects processing
6. **Complete Preset System**: Implement the full preset management system
7. **Testing**: Test audio processing, preset loading, and SysEx import

## License

This project is for personal use only and is not intended for commercial distribution.

## Acknowledgments

- Alesis for the Andromeda A6 synthesizer inspiration
- JUCE team for the excellent audio framework
- Diva for UI/UX workflow inspiration