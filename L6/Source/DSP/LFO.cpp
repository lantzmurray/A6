#include "LFO.h"

L6LFO::L6LFO()
    : sampleRate(44100.0), currentWaveform(Sine), rateHz(1.0f), syncMode(Off),
      phaseDegrees(0.0f), currentPhase(0.0f), keyReset(false), tempo(120.0f),
      timeSignatureNumerator(4), timeSignatureDenominator(4), lastValue(0.0f)
{
}

void L6LFO::setSampleRate(double newSampleRate)
{
    sampleRate = newSampleRate;
}

void L6LFO::setWaveform(Waveform waveform)
{
    currentWaveform = waveform;
}

void L6LFO::setRate(float newRateHz)
{
    rateHz = juce::jlimit(0.05f, 30.0f, newRateHz);
}

void L6LFO::setSyncMode(SyncMode newSyncMode)
{
    syncMode = newSyncMode;
}

void L6LFO::setPhase(float newPhaseDegrees)
{
    phaseDegrees = newPhaseDegrees;
    currentPhase = phaseDegrees / 360.0f;
}

void L6LFO::setKeyReset(bool shouldReset)
{
    keyReset = shouldReset;
}

float L6LFO::getNextValue()
{
    // Calculate the actual rate based on sync mode
    float actualRate = (syncMode == Off) ? rateHz : calculateSyncRate();
    
    // Increment phase
    float phaseIncrement = actualRate / static_cast<float>(sampleRate);
    currentPhase += phaseIncrement;
    
    // Wrap phase if needed
    if (currentPhase >= 1.0f)
        currentPhase -= 1.0f;
    
    // Generate waveform value
    return generateWaveform(currentPhase);
}

void L6LFO::reset()
{
    currentPhase = phaseDegrees / 360.0f;
    lastValue = 0.0f;
}

void L6LFO::resetPhase()
{
    currentPhase = 0.0f;
}

void L6LFO::setTempo(float bpm)
{
    tempo = bpm;
}

void L6LFO::setTimeSignature(int numerator, int denominator)
{
    timeSignatureNumerator = numerator;
    timeSignatureDenominator = denominator;
}

float L6LFO::generateWaveform(float phase)
{
    float value = 0.0f;
    
    switch (currentWaveform)
    {
        case Sine:
            value = std::sin(phase * juce::MathConstants<float>::twoPi);
            break;
            
        case Triangle:
            if (phase < 0.25f)
                value = phase * 4.0f;
            else if (phase < 0.75f)
                value = 1.0f - ((phase - 0.25f) * 4.0f);
            else
                value = (phase - 0.75f) * 4.0f - 1.0f;
            break;
            
        case Saw:
            value = (phase * 2.0f) - 1.0f;
            break;
            
        case Square:
            value = (phase < 0.5f) ? 1.0f : -1.0f;
            break;
            
        case SampleAndHold:
            // Generate new random value at the start of each cycle
            if (phase < (1.0f / static_cast<float>(sampleRate)) * rateHz)
                lastValue = (random.nextFloat() * 2.0f) - 1.0f;
            value = lastValue;
            break;
            
        case Random:
            // Generate new random value every sample
            value = (random.nextFloat() * 2.0f) - 1.0f;
            break;
    }
    
    return value;
}

float L6LFO::calculateSyncRate()
{
    if (syncMode == Off)
        return rateHz;
    
    // Calculate note duration in seconds
    float beatDuration = 60.0f / tempo; // Duration of one beat in seconds
    float barDuration = beatDuration * timeSignatureNumerator; // Duration of a bar in seconds
    
    switch (syncMode)
    {
        case Beat:
            return 1.0f / beatDuration;
            
        case Bar:
            return 1.0f / barDuration;
            
        case Eighth:
            return 2.0f / beatDuration;
            
        case Quarter:
            return 1.0f / beatDuration;
            
        case Half:
            return 0.5f / beatDuration;
            
        case Whole:
            return 0.25f / beatDuration;
            
        default:
            return rateHz;
    }
}