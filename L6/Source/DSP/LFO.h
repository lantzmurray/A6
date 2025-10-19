#pragma once

#include <JuceHeader.h>

class L6LFO
{
public:
    enum Waveform
    {
        Sine = 0,
        Triangle,
        Saw,
        Square,
        SampleAndHold,
        Random
    };
    
    enum SyncMode
    {
        Off = 0,
        Beat,
        Bar,
        Eighth,
        Quarter,
        Half,
        Whole
    };
    
    L6LFO();
    
    void setSampleRate(double sampleRate);
    void setWaveform(Waveform waveform);
    void setRate(float rateHz);
    void setSyncMode(SyncMode syncMode);
    void setPhase(float phaseDegrees);
    void setKeyReset(bool shouldReset);
    
    float getNextValue();
    void reset();
    void resetPhase();
    
    // For tempo sync
    void setTempo(float bpm);
    void setTimeSignature(int numerator, int denominator);
    
private:
    double sampleRate;
    Waveform currentWaveform;
    float rateHz;
    SyncMode syncMode;
    float phaseDegrees;
    float currentPhase;
    bool keyReset;
    
    // Tempo sync parameters
    float tempo;
    int timeSignatureNumerator;
    int timeSignatureDenominator;
    
    // Sample and hold
    float lastValue;
    juce::Random random;
    
    float generateWaveform(float phase);
    float calculateSyncRate();
};