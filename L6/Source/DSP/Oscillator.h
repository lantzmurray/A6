#pragma once

#include <JuceHeader.h>

class L6Oscillator
{
public:
    enum Waveform
    {
        Saw = 0,
        Square,
        Sine,
        Triangle,
        Noise
    };
    
    L6Oscillator();
    
    void setSampleRate(double sampleRate);
    void setFrequency(float frequency);
    void setWaveform(Waveform waveform);
    void setPulseWidth(float pulseWidth);
    void setSync(bool syncEnabled, L6Oscillator* syncSource);
    
    float getNextSample();
    void reset();
    
private:
    double sampleRate;
    float frequency;
    float pulseWidth;
    Waveform currentWaveform;
    bool syncEnabled;
    L6Oscillator* syncSource;
    
    float phase;
    float phaseIncrement;
    juce::Random random;
    
    void updatePhaseIncrement();
    float generateSaw(float phase);
    float generateSquare(float phase);
    float generateSine(float phase);
    float generateTriangle(float phase);
    float generateNoise();
};