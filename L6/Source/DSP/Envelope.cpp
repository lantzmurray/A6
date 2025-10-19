#include "Envelope.h"

L6Envelope::L6Envelope()
    : sampleRate(44100.0), attackTime(0.01f), decayTime(0.5f), 
      sustainLevel(0.7f), releaseTime(0.5f), curveType(Exponential),
      currentStage(Idle), currentValue(0.0f), targetValue(0.0f), rateMultiplier(0.0f)
{
}

void L6Envelope::setSampleRate(double newSampleRate)
{
    sampleRate = newSampleRate;
}

void L6Envelope::setAttackTime(float timeInSeconds)
{
    attackTime = juce::jmax(0.001f, timeInSeconds);
}

void L6Envelope::setDecayTime(float timeInSeconds)
{
    decayTime = juce::jmax(0.001f, timeInSeconds);
}

void L6Envelope::setSustainLevel(float level)
{
    sustainLevel = juce::jlimit(0.0f, 1.0f, level);
}

void L6Envelope::setReleaseTime(float timeInSeconds)
{
    releaseTime = juce::jmax(0.001f, timeInSeconds);
}

void L6Envelope::setCurveType(CurveType newCurveType)
{
    curveType = newCurveType;
}

void L6Envelope::noteOn()
{
    currentStage = Attack;
    targetValue = 1.0f;
    rateMultiplier = calculateRate(attackTime);
    
    if (rateMultiplier >= 1.0f)
    {
        // Instant attack
        currentValue = 1.0f;
        advanceStage();
    }
}

void L6Envelope::noteOff()
{
    if (currentStage != Idle)
    {
        currentStage = Release;
        targetValue = 0.0f;
        rateMultiplier = calculateRate(releaseTime);
        
        if (rateMultiplier >= 1.0f)
        {
            // Instant release
            currentValue = 0.0f;
            currentStage = Idle;
        }
    }
}

float L6Envelope::getNextValue()
{
    if (currentStage == Idle)
        return 0.0f;
    
    // Calculate the next value based on current stage
    switch (currentStage)
    {
        case Attack:
            currentValue += rateMultiplier * (targetValue - currentValue);
            if (currentValue >= 0.99f)
                advanceStage();
            break;
            
        case Decay:
            currentValue -= rateMultiplier * (currentValue - targetValue);
            if (currentValue <= targetValue + 0.01f)
                advanceStage();
            break;
            
        case Sustain:
            currentValue = sustainLevel;
            break;
            
        case Release:
            currentValue -= rateMultiplier * currentValue;
            if (currentValue <= 0.01f)
            {
                currentValue = 0.0f;
                currentStage = Idle;
            }
            break;
            
        default:
            break;
    }
    
    return applyCurve(currentValue);
}

bool L6Envelope::isActive() const
{
    return currentStage != Idle;
}

void L6Envelope::reset()
{
    currentStage = Idle;
    currentValue = 0.0f;
    targetValue = 0.0f;
    rateMultiplier = 0.0f;
}

float L6Envelope::calculateRate(float timeInSeconds)
{
    if (timeInSeconds <= 0.001f)
        return 1.0f;
    
    // Calculate the rate multiplier based on sample rate and time
    return 1.0f - std::exp(-1.0f / (timeInSeconds * static_cast<float>(sampleRate)));
}

float L6Envelope::applyCurve(float input)
{
    switch (curveType)
    {
        case Linear:
            return input;
            
        case Exponential:
            // Apply exponential curve
            return input * input;
            
        case Logarithmic:
            // Apply logarithmic curve
            return std::sqrt(input);
            
        default:
            return input;
    }
}

void L6Envelope::advanceStage()
{
    switch (currentStage)
    {
        case Attack:
            currentStage = Decay;
            targetValue = sustainLevel;
            rateMultiplier = calculateRate(decayTime);
            break;
            
        case Decay:
            currentStage = Sustain;
            currentValue = sustainLevel;
            break;
            
        case Release:
            currentStage = Idle;
            currentValue = 0.0f;
            break;
            
        default:
            break;
    }
}