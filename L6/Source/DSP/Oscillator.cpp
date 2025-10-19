#include "Oscillator.h"

L6Oscillator::L6Oscillator()
    : sampleRate(44100.0), frequency(440.0f), pulseWidth(0.5f), 
      currentWaveform(Saw), syncEnabled(false), syncSource(nullptr), phase(0.0f)
{
    updatePhaseIncrement();
}

void L6Oscillator::setSampleRate(double newSampleRate)
{
    sampleRate = newSampleRate;
    updatePhaseIncrement();
}

void L6Oscillator::setFrequency(float newFrequency)
{
    frequency = newFrequency;
    updatePhaseIncrement();
}

void L6Oscillator::setWaveform(Waveform waveform)
{
    currentWaveform = waveform;
}

void L6Oscillator::setPulseWidth(float newPulseWidth)
{
    pulseWidth = juce::jlimit(0.05f, 0.95f, newPulseWidth);
}

void L6Oscillator::setSync(bool syncEnabled, L6Oscillator* syncSource)
{
    this->syncEnabled = syncEnabled;
    this->syncSource = syncSource;
}

float L6Oscillator::getNextSample()
{
    if (syncEnabled && syncSource != nullptr)
    {
        // Reset phase when sync source resets
        if (syncSource->phase < syncSource->phaseIncrement && 
            phase >= phaseIncrement)
        {
            phase = 0.0f;
        }
    }
    
    float sample = 0.0f;
    
    switch (currentWaveform)
    {
        case Saw:
            sample = generateSaw(phase);
            break;
        case Square:
            sample = generateSquare(phase);
            break;
        case Sine:
            sample = generateSine(phase);
            break;
        case Triangle:
            sample = generateTriangle(phase);
            break;
        case Noise:
            sample = generateNoise();
            break;
    }
    
    // Advance phase
    phase += phaseIncrement;
    if (phase >= 1.0f)
        phase -= 1.0f;
    
    return sample;
}

void L6Oscillator::reset()
{
    phase = 0.0f;
}

void L6Oscillator::updatePhaseIncrement()
{
    phaseIncrement = static_cast<float>(frequency / sampleRate);
}

float L6Oscillator::generateSaw(float phase)
{
    return (phase * 2.0f) - 1.0f;
}

float L6Oscillator::generateSquare(float phase)
{
    return (phase < pulseWidth) ? 1.0f : -1.0f;
}

float L6Oscillator::generateSine(float phase)
{
    return std::sin(phase * juce::MathConstants<float>::twoPi);
}

float L6Oscillator::generateTriangle(float phase)
{
    if (phase < 0.5f)
        return (phase * 4.0f) - 1.0f;
    else
        return 1.0f - ((phase - 0.5f) * 4.0f);
}

float L6Oscillator::generateNoise()
{
    return (random.nextFloat() * 2.0f) - 1.0f;
}