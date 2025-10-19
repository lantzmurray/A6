#include "ModMatrix.h"

L6ModMatrix::L6ModMatrix()
{
    // Initialize source values
    for (int i = 0; i < NumSources; ++i)
        sourceValues[i] = 0.0f;
    
    // Initialize destination accumulators
    for (int i = 0; i < NumDestinations; ++i)
        destinationAccumulators[i] = 0.0f;
    
    // Initialize all slots
    for (int i = 0; i < numSlots; ++i)
        slots[i] = ModulationSlot();
}

void L6ModMatrix::setSlot(int slotIndex, ModSource source, ModDestination destination, float depth, bool enabled)
{
    if (slotIndex >= 0 && slotIndex < numSlots)
    {
        slots[slotIndex].source = source;
        slots[slotIndex].destination = destination;
        slots[slotIndex].depth = depth;
        slots[slotIndex].enabled = enabled;
    }
}

L6ModMatrix::ModulationSlot L6ModMatrix::getSlot(int slotIndex) const
{
    if (slotIndex >= 0 && slotIndex < numSlots)
        return slots[slotIndex];
    
    return ModulationSlot();
}

void L6ModMatrix::clearSlot(int slotIndex)
{
    if (slotIndex >= 0 && slotIndex < numSlots)
    {
        slots[slotIndex].source = None;
        slots[slotIndex].destination = NoDest;
        slots[slotIndex].depth = 0.0f;
        slots[slotIndex].enabled = false;
    }
}

void L6ModMatrix::clearAllSlots()
{
    for (int i = 0; i < numSlots; ++i)
        clearSlot(i);
}

void L6ModMatrix::setSourceValue(ModSource source, float value)
{
    if (source >= 0 && source < NumSources)
        sourceValues[source] = value;
}

float L6ModMatrix::getSourceValue(ModSource source) const
{
    return getSourceValueSafe(source);
}

float L6ModMatrix::getModulatedValue(ModDestination destination, float baseValue) const
{
    return applyModulation(destination, baseValue);
}

void L6ModMatrix::process()
{
    // Clear destination accumulators
    for (int i = 0; i < NumDestinations; ++i)
        destinationAccumulators[i] = 0.0f;
    
    // Process all enabled slots
    for (int i = 0; i < numSlots; ++i)
    {
        if (!slots[i].enabled)
            continue;
        
        ModSource source = slots[i].source;
        ModDestination destination = slots[i].destination;
        float depth = slots[i].depth;
        
        if (source == None || destination == NoDest)
            continue;
        
        float sourceValue = getSourceValueSafe(source);
        
        // Apply source-specific scaling
        switch (source)
        {
            case Velocity:
                // Velocity is already 0-1
                break;
            case ModWheel:
            case PitchBend:
                // Convert from -1..1 to 0..1
                sourceValue = (sourceValue + 1.0f) * 0.5f;
                break;
            case LFO1:
            case LFO2:
            case Envelope1:
            case Envelope2:
            case Aftertouch:
            case KeyTrack:
                // These are already 0..1
                break;
            case Random:
                // Random is already -1..1, convert to 0..1
                sourceValue = (sourceValue + 1.0f) * 0.5f;
                break;
            default:
                break;
        }
        
        // Apply depth and accumulate
        float modulationAmount = sourceValue * depth;
        destinationAccumulators[destination] += modulationAmount;
    }
}

juce::var L6ModMatrix::getState() const
{
    juce::Array<juce::var> slotsArray;
    
    for (int i = 0; i < numSlots; ++i)
    {
        juce::DynamicObject::Ptr slotObject = new juce::DynamicObject();
        slotObject->setProperty("source", static_cast<int>(slots[i].source));
        slotObject->setProperty("destination", static_cast<int>(slots[i].destination));
        slotObject->setProperty("depth", slots[i].depth);
        slotObject->setProperty("enabled", slots[i].enabled);
        
        slotsArray.add(juce::var(slotObject));
    }
    
    juce::DynamicObject::Ptr stateObject = new juce::DynamicObject();
    stateObject->setProperty("slots", slotsArray);
    
    return juce::var(stateObject);
}

void L6ModMatrix::setState(const juce::var& state)
{
    if (!state.isObject())
        return;
    
    juce::var slotsVar = state.getProperty("slots", juce::var());
    
    if (!slotsVar.isArray())
        return;
    
    juce::Array<juce::var> slotsArray = *slotsVar.getArray();
    
    int numSlotsToLoad = juce::jmin(numSlots, slotsArray.size());
    
    for (int i = 0; i < numSlotsToLoad; ++i)
    {
        juce::var slotVar = slotsArray[i];
        
        if (!slotVar.isObject())
            continue;
        
        int source = static_cast<int>(slotVar.getProperty("source", 0));
        int destination = static_cast<int>(slotVar.getProperty("destination", 0));
        float depth = static_cast<float>(slotVar.getProperty("depth", 0.0));
        bool enabled = slotVar.getProperty("enabled", false);
        
        setSlot(i, static_cast<ModSource>(source), 
                static_cast<ModDestination>(destination), depth, enabled);
    }
}

float L6ModMatrix::applyModulation(ModDestination destination, float baseValue) const
{
    float modulationAmount = destinationAccumulators[destination];
    
    // Apply destination-specific modulation
    switch (destination)
    {
        case Osc1Pitch:
        case Osc2Pitch:
            // Pitch modulation in semitones
            return baseValue + (modulationAmount * 24.0f); // +/- 24 semitones
            
        case Osc1PulseWidth:
        case Osc2PulseWidth:
            // Pulse width modulation (normalized)
            return juce::jlimit(0.05f, 0.95f, baseValue + modulationAmount * 0.5f);
            
        case Osc1Level:
        case Osc2Level:
        case NoiseLevel:
            // Level modulation in dB
            return baseValue + (modulationAmount * 40.0f); // +/- 40dB
            
        case Filter1Freq:
        case Filter2Freq:
            // Frequency modulation - use exponential scaling
            return baseValue * std::pow(2.0f, modulationAmount * 6.0f); // +/- 6 octaves
            
        case Filter1Res:
        case Filter2Res:
            // Resonance modulation
            return juce::jlimit(0.0f, 0.99f, baseValue + modulationAmount * 0.5f);
            
        case Filter1EnvAmount:
        case Filter2EnvAmount:
            // Envelope amount modulation
            return juce::jlimit(-1.0f, 1.0f, baseValue + modulationAmount);
            
        case Pan:
            // Pan modulation
            return juce::jlimit(-1.0f, 1.0f, baseValue + modulationAmount);
            
        case LFO1Rate:
        case LFO2Rate:
            // LFO rate modulation
            return juce::jlimit(0.05f, 30.0f, baseValue * std::pow(2.0f, modulationAmount * 4.0f));
            
        case LFO1Amount:
        case LFO2Amount:
            // LFO amount modulation
            return juce::jlimit(0.0f, 1.0f, baseValue + modulationAmount);
            
        case AmpEnvAttack:
        case AmpEnvDecay:
        case AmpEnvRelease:
        case FilterEnvAttack:
        case FilterEnvDecay:
        case FilterEnvRelease:
            // Time modulation - use exponential scaling
            return baseValue * std::pow(2.0f, modulationAmount * 4.0f);
            
        case AmpEnvSustain:
        case FilterEnvSustain:
            // Sustain level modulation
            return juce::jlimit(0.0f, 1.0f, baseValue + modulationAmount);
            
        default:
            return baseValue;
    }
}

float L6ModMatrix::getSourceValueSafe(ModSource source) const
{
    if (source >= 0 && source < NumSources)
        return sourceValues[source].load();
    
    return 0.0f;
}