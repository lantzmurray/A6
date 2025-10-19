#pragma once

#include <JuceHeader.h>

class L6SysExImporter
{
public:
    enum ImportResult
    {
        Success = 0,
        InvalidFile,
        ChecksumError,
        UnsupportedType,
        ParseError
    };
    
    struct ImportReport
    {
        int totalPrograms;
        int successfulImports;
        int skippedPrograms;
        juce::StringArray warnings;
        juce::StringArray errors;
        juce::StringArray importedNames;
        
        ImportReport() : totalPrograms(0), successfulImports(0), skippedPrograms(0) {}
    };
    
    L6SysExImporter();
    
    // Main import function
    ImportResult importSysExFile(const juce::File& sysexFile, ImportReport& report);
    
    // Batch import
    ImportResult importSysExFiles(const juce::Array<juce::File>& sysexFiles, ImportReport& report);
    
    // Validation
    bool isValidA6SysEx(const juce::File& sysexFile);
    bool isProgramDump(const juce::MemoryBlock& data);
    bool isMixDump(const juce::MemoryBlock& data);
    
    // Conversion
    bool convertProgramToPreset(const juce::MemoryBlock& programData, juce::var& presetData);
    bool convertMixToPreset(const juce::MemoryBlock& mixData, juce::var& presetData);
    
    // Checksum validation
    bool validateChecksum(const juce::MemoryBlock& data);
    
    // Name extraction
    juce::String extractProgramName(const juce::MemoryBlock& programData);
    juce::String extractMixName(const juce::MemoryBlock& mixData);
    
    // Parameter mapping
    bool mapA6ParametersToInternal(const juce::MemoryBlock& a6Data, juce::var& presetData);
    
private:
    // SysEx parsing helpers
    juce::MemoryBlock extractProgramData(const juce::MemoryBlock& sysexData, int programIndex);
    juce::MemoryBlock extractMixData(const juce::MemoryBlock& sysexData, int mixIndex);
    
    // Parameter mapping helpers
    float mapA6ParameterValue(int paramId, int rawValue);
    juce::String mapA6Waveform(int waveformValue);
    juce::String mapA6FilterType(int filterTypeValue);
    
    // File operations
    bool savePresetToFile(const juce::var& presetData, const juce::File& outputFile);
    juce::File generatePresetFileName(const juce::String& programName, const juce::File& destinationFolder);
    
    // Error reporting
    void addWarning(ImportReport& report, const juce::String& warning);
    void addError(ImportReport& report, const juce::String& error);
    
    // Constants for A6 SysEx format
    static const int sysexHeaderSize = 6;
    static const int sysexFooterSize = 2;
    static const int programDataSize = 256;
    static const int mixDataSize = 512;
    
    // A6 SysEx manufacturer ID
    static const unsigned char a6ManufacturerId[3];
    
    // A6 parameter mapping tables
    static const int numParameters = 256;
    struct ParameterMapping
    {
        int a6ParamId;
        juce::String internalName;
        float minValue;
        float maxValue;
        bool isEnum;
        juce::StringArray enumValues;
    };
    
    static ParameterMapping parameterMappings[numParameters];
    
    // Initialize parameter mappings
    void initializeParameterMappings();
};