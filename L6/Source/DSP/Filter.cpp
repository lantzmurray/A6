#include "Filter.h"

L6Filter::L6Filter()
    : sampleRate(44100.0), currentType(LowPass), cutoffFrequency(1000.0f), 
      resonance(0.1f), keytrackAmount(0.5f), envelopeAmount(0.0f), driveAmount(0.0f),
      low(0.0f), high(0.0f), band(0.0f), notch(0.0f), frequencyRad(0.0f), damping(0.0f),
      ladderFeedback(0.0f)
{
    for (int i = 0; i < 4; ++i)
        ladderStages[i] = 0.0f;
    
    updateCoefficients();
}

void L6Filter::setSampleRate(double newSampleRate)
{
    sampleRate = newSampleRate;
    updateCoefficients();
}

void L6Filter::setFilterType(FilterType type)
{
    currentType = type;
    updateCoefficients();
}

void L6Filter::setCutoffFrequency(float frequency)
{
    cutoffFrequency = juce::jlimit(20.0f, 20000.0f, frequency);
    updateCoefficients();
}

void L6Filter::setResonance(float newResonance)
{
    resonance = juce::jlimit(0.0f, 0.99f, newResonance);
    updateCoefficients();
}

void L6Filter::setKeytrack(float newKeytrackAmount)
{
    keytrackAmount = juce::jlimit(0.0f, 1.0f, newKeytrackAmount);
}

void L6Filter::setEnvelopeAmount(float amount)
{
    envelopeAmount = juce::jlimit(-1.0f, 1.0f, amount);
}

void L6Filter::setDrive(float newDriveAmount)
{
    driveAmount = juce::jlimit(0.0f, 1.0f, newDriveAmount);
}

float L6Filter::processSample(float input)
{
    // Apply drive if needed
    if (driveAmount > 0.0f)
    {
        input *= (1.0f + driveAmount * 2.0f);
        input = juce::jlimit(-1.0f, 1.0f, input);
    }
    
    switch (currentType)
    {
        case LowPass:
        case HighPass:
        case BandPass:
        case Notch:
            return processStateVariable(input);
            
        case LadderLP24:
        case MultiModeBP12:
            return processLadder(input);
    }
    
    return input;
}

void L6Filter::reset()
{
    low = high = band = notch = 0.0f;
    for (int i = 0; i < 4; ++i)
        ladderStages[i] = 0.0f;
    updateCoefficients();
}

void L6Filter::updateCoefficients()
{
    frequencyRad = 2.0f * juce::MathConstants<float>::pi * cutoffFrequency / static_cast<float>(sampleRate);
    damping = 1.0f - resonance;
    
    // Calculate ladder feedback based on resonance
    ladderFeedback = resonance * 4.0f;
}

float L6Filter::processLadder(float input)
{
    // Simplified ladder filter implementation
    float output = input;
    
    // Apply feedback
    output -= ladderFeedback * ladderStages[3];
    
    // Four 1-pole lowpass filters in series
    for (int i = 0; i < 4; ++i)
    {
        float g = frequencyRad;
        ladderStages[i] += g * (output - ladderStages[i]);
        output = ladderStages[i];
    }
    
    // Apply different modes
    if (currentType == MultiModeBP12)
    {
        // For bandpass, mix the original with the filtered signal
        output = input - output; // High pass component
        output = output * 0.5f + ladderStages[1] * 0.5f; // Mix with bandpass
    }
    
    return output;
}

float L6Filter::processStateVariable(float input)
{
    // State Variable Filter implementation
    float lowIn = input;
    float highIn = input;
    
    // Update the filter states
    low += frequencyRad * band;
    high = lowIn - low - damping * band;
    band = frequencyRad * high + band;
    notch = high + low;
    
    // Select output based on filter type
    switch (currentType)
    {
        case LowPass:
            return low;
        case HighPass:
            return high;
        case BandPass:
            return band;
        case Notch:
            return notch;
        default:
            return input;
    }
}