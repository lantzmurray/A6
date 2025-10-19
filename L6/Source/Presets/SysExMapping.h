#pragma once

#include <JuceHeader.h>

class L6SysExMapping
{
public:
    // A6 Parameter IDs (simplified for example)
    enum A6ParameterId
    {
        // Oscillator 1
        A6_OSC1_WAVE = 0x00,
        A6_OSC1_FREQ_COARSE = 0x01,
        A6_OSC1_FREQ_FINE = 0x02,
        A6_OSC1_PULSE_WIDTH = 0x03,
        A6_OSC1_LEVEL = 0x04,
        
        // Oscillator 2
        A6_OSC2_WAVE = 0x05,
        A6_OSC2_FREQ_COARSE = 0x06,
        A6_OSC2_FREQ_FINE = 0x07,
        A6_OSC2_PULSE_WIDTH = 0x08,
        A6_OSC2_LEVEL = 0x09,
        
        // Mixer
        A6_MIX_OSC1_OSC2_BALANCE = 0x0A,
        A6_MIX_SUB_LEVEL = 0x0B,
        A6_MIX_NOISE_LEVEL = 0x0C,
        A6_MIX_RING_MOD = 0x0D,
        
        // Filter A
        A6_FILTA_MODE = 0x10,
        A6_FILTA_CUTOFF = 0x11,
        A6_FILTA_RESONANCE = 0x12,
        A6_FILTA_KEYTRACK = 0x13,
        A6_FILTA_ENV_AMOUNT = 0x14,
        
        // Filter B
        A6_FILTB_MODE = 0x15,
        A6_FILTB_CUTOFF = 0x16,
        A6_FILTB_RESONANCE = 0x17,
        A6_FILTB_KEYTRACK = 0x18,
        A6_FILTB_ENV_AMOUNT = 0x19,
        
        // Routing
        A6_ROUTE_PREFILT_BALANCE = 0x1A,
        A6_ROUTE_FILTER_MODE = 0x1B,
        A6_ROUTE_FILTER_MIX = 0x1C,
        
        // Envelopes
        A6_ENV_AMP_ATTACK = 0x20,
        A6_ENV_AMP_DECAY = 0x21,
        A6_ENV_AMP_SUSTAIN = 0x22,
        A6_ENV_AMP_RELEASE = 0x23,
        
        A6_ENV_FILTER_ATTACK = 0x24,
        A6_ENV_FILTER_DECAY = 0x25,
        A6_ENV_FILTER_SUSTAIN = 0x26,
        A6_ENV_FILTER_RELEASE = 0x27,
        A6_ENV_FILTER_AMOUNT = 0x28,
        
        // LFOs
        A6_LFO1_SHAPE = 0x30,
        A6_LFO1_RATE = 0x31,
        A6_LFO1_SYNC = 0x32,
        A6_LFO1_PHASE = 0x33,
        A6_LFO1_KEY_RESET = 0x34,
        
        A6_LFO2_SHAPE = 0x35,
        A6_LFO2_RATE = 0x36,
        A6_LFO2_SYNC = 0x37,
        A6_LFO2_PHASE = 0x38,
        A6_LFO2_KEY_RESET = 0x39,
        
        // Voice
        A6_VOICE_GLIDE = 0x40,
        A6_VOICE_UNISON_COUNT = 0x41,
        A6_VOICE_UNISON_DETUNE = 0x42,
        A6_VOICE_STEREO_SPREAD = 0x43,
        
        // Output
        A6_OUTPUT_GAIN = 0x50,
        
        // Program name (special case)
        A6_PROGRAM_NAME = 0x60
    };
    
    struct ParameterMapping
    {
        A6ParameterId a6ParamId;
        juce::String internalPath;  // JSON path like "osc1.wave"
        float minValue;
        float maxValue;
        bool isEnum;
        juce::StringArray enumValues;
        juce::String description;
    };
    
    L6SysExMapping();
    
    // Mapping functions
    bool mapA6ToInternal(int a6ParamId, int rawValue, juce::var& presetData);
    bool mapInternalToA6(const juce::String& internalPath, float value, int& a6ParamId, int& rawValue);
    
    // Parameter information
    juce::String getParameterDescription(int a6ParamId);
    bool isEnumParameter(int a6ParamId);
    juce::StringArray getEnumValues(int a6ParamId);
    
    // Validation
    bool isValidA6Parameter(int a6ParamId);
    bool isValidValue(int a6ParamId, int rawValue);
    
    // Special mappings
    bool mapProgramName(const juce::MemoryBlock& nameData, juce::var& presetData);
    
private:
    juce::Array<ParameterMapping> parameterMappings;
    
    // Initialize mappings
    void initializeMappings();
    
    // Helper functions
    float mapLinearValue(int rawValue, int rawMin, int rawMax, float min, float max);
    float mapExponentialValue(int rawValue, int rawMin, int rawMax, float min, float max);
    int mapToRawValue(float value, float min, float max, int rawMin, int rawMax);
    int mapToRawExponentialValue(float value, float min, float max, int rawMin, int rawMax);
    
    // Find mapping by A6 parameter ID
    const ParameterMapping* findMappingByA6Id(int a6ParamId) const;
    
    // Find mapping by internal path
    const ParameterMapping* findMappingByInternalPath(const juce::String& path) const;
};