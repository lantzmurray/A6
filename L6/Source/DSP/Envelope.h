#pragma once

#include <JuceHeader.h>

class L6Envelope
{
public:
    enum EnvelopeStage
    {
        Idle = 0,
        Attack,
        Decay,
        Sustain,
        Release
    };
    
    enum CurveType
    {
        Linear = 0,
        Exponential,
        Logarithmic
    };
    
    L6Envelope();
    
    void setSampleRate(double sampleRate);
    void setAttackTime(float timeInSeconds);
    void setDecayTime(float timeInSeconds);
    void setSustainLevel(float level); // 0.0 to 1.0
    void setReleaseTime(float timeInSeconds);
    void setCurveType(CurveType curveType);
    
    void noteOn();
    void noteOff();
    
    float getNextValue();
    bool isActive() const;
    void reset();
    
    // For modulation
    float getCurrentValue() const { return currentValue; }
    EnvelopeStage getCurrentStage() const { return currentStage; }
    
private:
    double sampleRate;
    float attackTime;
    float decayTime;
    float sustainLevel;
    float releaseTime;
    CurveType curveType;
    
    EnvelopeStage currentStage;
    float currentValue;
    float targetValue;
    float rateMultiplier;
    
    float calculateRate(float timeInSeconds);
    float applyCurve(float input);
    void advanceStage();
};