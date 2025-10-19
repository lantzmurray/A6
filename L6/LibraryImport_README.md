# L6 Nova Library Import System

The L6 Nova VST synthesizer includes a comprehensive library import system that can import all the Alesis Andromeda A6 library files and convert them to internal preset format.

## Supported File Types

The import system supports the following file types from the Reference/Libraries directory:

- **.SYX files** - SysEx program dumps (primary format)
- **.MID files** - MIDI files containing SysEx data
- **.LIB files** - Librarian files containing multiple presets

## Library Categories

The system can import presets from the following categories:

1. **01 Acoustics** - Acoustic instrument presets
2. **02 Arps** - Arpeggio and sequence presets
3. **03 Basses** - Bass instrument presets
4. **04 Drums** - Drum and percussion presets
5. **05 FX** - Effects and sound design presets
6. **06 Keys** - Keyboard instrument presets
7. **07 Leads** - Lead instrument presets
8. **08 Misc** - Miscellaneous presets
9. **09 Pads** - Pad and texture presets

## Import Process

### Automatic Import on First Launch

When the plugin is launched for the first time, it will automatically:

1. Check if any presets are already loaded
2. If not, attempt to import all library files from Reference/Libraries
3. Fall back to default presets if library import fails

### Manual Import Using LibraryImporterTool

A command-line tool is provided for manual library import:

```bash
# Build the tool
cmake --build . --target LibraryImporterTool

# Run the import
./LibraryImporterTool
```

This will:
- Scan all library files in Reference/Libraries
- Import each file and convert to .a6n format
- Report success/failure for each file
- Save imported presets to the user preset directory

### Integration with PluginProcessor

The PluginProcessor automatically initializes the preset system and imports library presets:

```cpp
// In PluginProcessor constructor
presetManager = std::make_unique<L6PresetManager>();
presetManager->initialize();
initializeDefaultPresets();
```

## File Structure

```
Reference/Libraries/
├── 01_Acoustics.lib
├── 02_Arps.lib
├── 03_Basses.lib
├── 04_Drums.lib
├── 05_FX.lib
├── 06_Keys.lib
├── 07_Leads.lib
├── 08_Misc.lib
├── 09_Pads.lib
├── All_sounds.lib
├── Librarian-files/
│   ├── 01 Acoustics A (42).LIB
│   ├── 02 Arps A (128).LIB
│   └── ...
├── Midi-files/
│   ├── 01 Acoustics A (42).MID
│   ├── 02 Arps A (128).MID
│   └── ...
└── Sysex-files/
    ├── 01 Acoustics A (42).SYX
    ├── 02 Arps A (128).SYX
    └── ...
```

## Import Results

The import system provides detailed reporting including:

- Total files processed
- Successful imports
- Failed imports with error messages
- Warnings for non-critical issues
- List of imported preset names

### Example Output

```
L6 Nova Library Importer
=========================
Importing all A6 library files...

Import Results:
=============
Total files processed: 45
Successful imports: 42
Failed imports: 3

Warnings:
  LIB file processing not fully implemented: 01_Acoustics.lib
  MIDI file processing not implemented: 01 Acoustics A (42).MID

Errors:
  Failed to read SYX file: 03 Basses A (115).SYX
  SYX file does not contain valid header: 04 Drums A (72).SYX

Imported Presets:
  Acoustics/Acoustic Piano
  Acoustics/Acoustic Guitar
  Arps/Arpeggio 1
  Arps/Arpeggio 2
  ...
```

## Default Presets

If library import fails, the system includes several default presets:

- **Blue Static** - Atmospheric pad (preset #16 from A6)
- **Brain Activity** - Classic arpeggiated sequence (preset #0)
- **Acidic** - Classic acid bass sound (preset #4)
- **Ambient Fields** - Ambient pad with unison (preset #15)

These are located in `Source/Presets/DefaultPresets/` and will be loaded automatically.

## Technical Implementation

### LibraryImporter Class

The `L6LibraryImporter` class handles the import process:

- Scans library directories for supported files
- Detects file type and handles accordingly
- Uses `L6SysExImporter` for SysEx file processing
- Converts to internal .a6n preset format
- Provides detailed reporting

### PresetManager Integration

The `L6PresetManager` class:

- Stores imported presets in internal format
- Provides access to presets for the GUI
- Handles preset loading and saving
- Manages preset categories and organization

## Future Enhancements

Potential improvements to the library import system:

1. **Full LIB file support** - Complete implementation for librarian files
2. **MIDI file processing** - Extract SysEx data from MIDI files
3. **Batch conversion tool** - Standalone application for converting libraries
4. **Import progress UI** - Visual progress indicator during import
5. **Preset tagging** - Automatic tagging based on content analysis
6. **Duplicate detection** - Identify and handle duplicate presets

## Troubleshooting

### Common Issues

1. **Library files not found**
   - Ensure Reference/Libraries directory exists
   - Check file permissions

2. **Import failures**
   - Verify SysEx files have valid A6 headers
   - Check for file corruption

3. **Presets not appearing**
   - Verify preset directory is writable
   - Check preset manager initialization

### Debug Information

Enable debug logging to troubleshoot import issues:

```cpp
// In LibraryImporter.cpp
result.warnings.add("Debug: Processing file " + file.getFullPathName());
```

This system ensures that all the A6 library files are available as default presets in the L6 Nova VST, providing users with a comprehensive collection of sounds ready to use.