#pragma once

#include <JuceHeader.h>

class L6ModMatrix
{
public:
    enum ModSource
    {
        None = 0,
        LFO1,
        LFO2,
        Envelope1,
        Envelope2,
        Velocity,
        Aftertouch,
        ModWheel,
        PitchBend,
        KeyTrack,
        Random,
        NumSources
    };
    
    enum ModDestination
    {
        NoDest = 0,
        Osc1Pitch,
        Osc1PulseWidth,
        Osc2Pitch,
        Osc2PulseWidth,
        Osc1Level,
        Osc2Level,
        NoiseLevel,
        Filter1Freq,
        Filter1Res,
        Filter2Freq,
        Filter2Res,
        Filter1EnvAmount,
        Filter2EnvAmount,
        Pan,
        LFO1Rate,
        LFO2Rate,
        LFO1Amount,
        LFO2Amount,
        AmpEnvAttack,
        AmpEnvDecay,
        AmpEnvSustain,
        AmpEnvRelease,
        FilterEnvAttack,
        FilterEnvDecay,
        FilterEnvSustain,
        FilterEnvRelease,
        NumDestinations
    };
    
    struct ModulationSlot
    {
        ModSource source;
        ModDestination destination;
        float depth;
        bool enabled;
        
        ModulationSlot() : source(None), destination(NoDest), depth(0.0f), enabled(false) {}
    };
    
    L6ModMatrix();
    
    // Slot management
    void setSlot(int slotIndex, ModSource source, ModDestination destination, float depth, bool enabled);
    ModulationSlot getSlot(int slotIndex) const;
    void clearSlot(int slotIndex);
    void clearAllSlots();
    
    // Source value management
    void setSourceValue(ModSource source, float value);
    float getSourceValue(ModSource source) const;
    
    // Destination value calculation
    float getModulatedValue(ModDestination destination, float baseValue) const;
    
    // Processing
    void process();
    
    // Preset management
    juce::var getState() const;
    void setState(const juce::var& state);
    
private:
    static const int numSlots = 32;
    ModulationSlot slots[numSlots];
    
    // Current source values
    std::atomic<float> sourceValues[NumSources];
    
    // Destination accumulators
    float destinationAccumulators[NumDestinations];
    
    // Helper methods
    float applyModulation(ModDestination destination, float baseValue) const;
    float getSourceValueSafe(ModSource source) const;
};