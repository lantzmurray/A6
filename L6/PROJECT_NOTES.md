# L6 Nova VST Project Notes

## Project Overview
L6 Nova is a JUCE-based VST3/Standalone softsynth inspired by the Alesis Andromeda A6. It can import actual A6 presets and banks while using a Diva-like workflow and UI with a blue/grey + dark wood theme.

## Current Implementation Status

### ✅ Completed Components

#### Core Framework
- **Main.cpp**: Entry point for both VST3 plugin and standalone application
- **PluginProcessor.h/cpp**: Basic audio processor structure with parameter management
- **PluginEditor.h/cpp**: Basic GUI editor with custom look and feel

#### DSP Classes
- **Oscillator.h/cpp**: Multi-waveform oscillator with sync capability
  - Waveforms: Saw, Square, Sine, Triangle, Noise
  - Pulse width control
  - Hard sync between oscillators
  
- **Filter.h/cpp**: Multi-mode filter implementation
  - Types: Low Pass, High Pass, Band Pass, Notch
  - Ladder-style 24dB low pass (emulating Andromeda)
  - Multimode 12dB band pass
  - Key tracking and envelope amount
  
- **Envelope.h/cpp**: ADSR envelope with multiple curve types
  - Linear, Exponential, Logarithmic curves
  - Attack, Decay, Sustain, Release stages
  
- **LFO.h/cpp**: Low-frequency oscillator with tempo sync
  - Waveforms: Sine, Triangle, Saw, Square, Sample & Hold, Random
  - Tempo sync modes: Off, Beat, Bar, Eighth, Quarter, Half, Whole
  - Phase control and key reset
  
- **Voice.h/cpp**: Complete voice implementation using all DSP components
  - Dual oscillators + sub oscillator
  - Dual filters with series/parallel routing
  - Amp and filter envelopes
  - Dual LFOs
  - Basic modulation matrix
  
- **ModMatrix.h/cpp**: 32-slot modulation matrix
  - Sources: LFOs, Envelopes, Velocity, Aftertouch, etc.
  - Destinations: Osc parameters, Filter parameters, etc.
  - Depth control and bipolar modulation

#### Preset Management
- **PresetManager.h**: Preset management system structure
  - Preset loading/saving
  - Search and filtering by tags
  - Favorite presets
  - Recent presets
  
- **SysExImporter.h**: A6 SysEx import system structure
  - Program and Mix dump parsing
  - Checksum validation
  - Import reporting
  
- **SysExMapping.h**: Parameter mapping between A6 and internal format
  - Complete parameter ID definitions
  - Value scaling and conversion
  - Enum parameter handling

#### GUI Components
- **PresetBrowser.h**: Preset browser interface structure
  - Search and filtering
  - Tag management
  - Import/export functionality

### 🔄 In Progress

#### Parameter Management
- Basic parameter structure in PluginProcessor but needs APVTS integration
- Parameter IDs need to be standardized with DSP components
- GUI controls need to be connected to parameters

#### Voice Management
- Voice class implemented but not integrated with PluginProcessor
- Voice allocation and management needs to be completed

### ❌ Not Yet Implemented

#### SysEx Import/Export
- SysEx parsing implementation
- Parameter mapping tables
- Import/export UI

#### GUI Components
- EditWindow for detailed parameter editing
- ConfigWindow for settings
- ScopesWindow for visualization
- Components.cpp for shared UI elements

#### Utility Classes
- UndoManager.cpp
- AudioUtils.cpp
- ParameterLock.cpp
- ABCompare.cpp

#### Effects
- FXBus.cpp for effects processing

#### Binary Data
- BinaryData.cpp for embedded resources

## Known Issues

1. **JUCE Integration**: The project references JUCE headers but JUCE is not included as a submodule
2. **Parameter System**: Current parameter system uses basic AudioParameter objects but needs to be converted to APVTS
3. **Voice Integration**: Voice class is implemented but not connected to the synthesizer in PluginProcessor
4. **GUI Layout**: Basic GUI layout exists but needs to be expanded to include all parameters

## Next Steps for Builder

1. **Set up JUCE**: Add JUCE as a git submodule or include it in the project
2. **Complete Parameter System**: Implement APVTS and connect all parameters
3. **Integrate Voice Class**: Replace the basic voice implementation with the new L6Voice class
4. **Implement SysEx Import**: Complete the SysEx parsing and mapping implementation
5. **Expand GUI**: Add remaining GUI components and connect them to parameters
6. **Add Effects**: Implement the FX bus and effects processing
7. **Complete Preset System**: Implement the full preset management system
8. **Testing**: Test audio processing, preset loading, and SysEx import

## File Structure

```
L6/
├── CMakeLists.txt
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
│   │   ├── SysExImporter.h
│   │   └── SysExMapping.h
│   └── GUI/
│       └── Components/
│           └── PresetBrowser.h
└── build/
```

## Design Notes

- The DSP classes are designed to be modular and independent
- The modulation matrix allows for complex routing of modulation sources
- The preset system is designed to handle both internal presets and imported A6 presets
- The GUI is designed with a blue/grey + dark wood theme to match the Andromeda aesthetic
- The parameter system follows the A6 parameter structure as closely as possible while maintaining flexibility

## Reference Materials

All reference materials are located in the `Reference/` folder, including:
- A6 documentation and manuals
- SysEx file examples
- Parameter mapping tables
- UI design references
- System architecture documentation

## Testing Strategy

1. Test each DSP class individually
2. Test voice rendering with various parameter settings
3. Test preset loading and saving
4. Test SysEx import with known A6 files
5. Test GUI responsiveness and parameter updates
6. Test audio quality and performance

This project provides a solid foundation for a professional-quality VST synthesizer that can faithfully recreate the Alesis Andromeda A6 experience while adding modern features and workflow improvements.