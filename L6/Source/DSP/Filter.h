#pragma once

#include <JuceHeader.h>

class L6Filter
{
public:
    enum FilterType
    {
        LowPass = 0,
        HighPass,
        BandPass,
        Notch,
        LadderLP24,  // Ladder-style low pass 24dB
        MultiModeBP12 // Multimode band pass 12dB
    };
    
    L6Filter();
    
    void setSampleRate(double sampleRate);
    void setFilterType(FilterType type);
    void setCutoffFrequency(float frequency);
    void setResonance(float resonance);
    void setKeytrack(float keytrackAmount); // 0.0 to 1.0
    void setEnvelopeAmount(float amount); // -1.0 to 1.0
    
    float processSample(float input);
    void reset();
    
    // For ladder filter emulation
    void setDrive(float driveAmount);
    
private:
    double sampleRate;
    FilterType currentType;
    float cutoffFrequency;
    float resonance;
    float keytrackAmount;
    float envelopeAmount;
    float driveAmount;
    
    // State variable filter components
    float low, high, band, notch;
    float frequencyRad;
    float damping;
    
    // Ladder filter components
    float ladderStages[4];
    float ladderFeedback;
    
    void updateCoefficients();
    float processLadder(float input);
    float processStateVariable(float input);
};