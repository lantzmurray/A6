#include "SysExMapping.h"
#include "A6PresetNames.h"

L6SysExMapping::L6SysExMapping()
{
    initializeMappings();
}

bool L6SysExMapping::mapA6ToInternal(int a6ParamId, int rawValue, juce::var& presetData)
{
    // Find the mapping for this parameter
    const ParameterMapping* mapping = findMappingByA6Id(a6ParamId);
    if (!mapping)
        return false; // Unknown parameter
    
    // Convert the raw value to internal format
    float value;
    if (mapping->isEnum)
    {
        // For enum parameters, use the value directly as an index
        if (rawValue >= 0 && rawValue < mapping->enumValues.size())
            value = static_cast<float>(rawValue);
        else
            value = 0.0f; // Default to first option
    }
    else
    {
        // For continuous parameters, map from raw range to internal range
        value = mapLinearValue(rawValue, 0, 127, mapping->minValue, mapping->maxValue);
    }
    
    // Set the value in the preset data
    setNestedProperty(presetData, mapping->internalPath, value);
    
    return true;
}

bool L6SysExMapping::mapInternalToA6(const juce::String& internalPath, float value, int& a6ParamId, int& rawValue)
{
    // Find the mapping for this internal path
    const ParameterMapping* mapping = findMappingByInternalPath(internalPath);
    if (!mapping)
        return false; // Unknown parameter
    
    a6ParamId = static_cast<int>(mapping->a6ParamId);
    
    // Convert from internal range to raw range
    if (mapping->isEnum)
    {
        // For enum parameters, use the value directly as an index
        rawValue = juce::jlimit(0, static_cast<int>(mapping->enumValues.size() - 1), static_cast<int>(value));
    }
    else
    {
        // For continuous parameters, map from internal range to raw range
        rawValue = mapToRawValue(value, mapping->minValue, mapping->maxValue, 0, 127);
    }
    
    return true;
}

bool L6SysExMapping::mapProgramName(const juce::MemoryBlock& nameData, juce::var& presetData)
{
    if (nameData.getSize() < 18)
        return false;
    
    const unsigned char* data = static_cast<const unsigned char*>(nameData.getData());
    
    // Program name is at bytes 2-17 (16 characters)
    juce::String name;
    for (int i = 0; i < 16; ++i)
    {
        char c = static_cast<char>(data[2 + i]);
        if (c >= 32 && c <= 126) // Printable ASCII
            name += c;
        else
            name += " ";
    }
    
    name = name.trim();
    
    // Validate the name against known A6 preset names
    if (A6PresetNames::isValidPresetName(name))
    {
        // Use the validated name
    }
    else
    {
        // If not found in the preset list, try to clean up the name
        name = name.removeCharacters("[]{}()<>").trim();
        
        // If still empty, use a default name
        if (name.isEmpty())
            name = "Imported Preset";
    }
    
    // Set in meta data
    if (presetData.isObject())
    {
        juce::DynamicObject* obj = presetData.getDynamicObject();
        if (obj->hasProperty("meta"))
        {
            juce::var meta = obj->getProperty("meta");
            if (meta.isObject())
            {
                meta.getDynamicObject()->setProperty("name", name);
                return true;
            }
        }
    }
    
    return false;
}

juce::String L6SysExMapping::getParameterDescription(int a6ParamId)
{
    const ParameterMapping* mapping = findMappingByA6Id(a6ParamId);
    if (mapping)
        return mapping->description;
    
    return "Unknown Parameter";
}

bool L6SysExMapping::isEnumParameter(int a6ParamId)
{
    const ParameterMapping* mapping = findMappingByA6Id(a6ParamId);
    return mapping ? mapping->isEnum : false;
}

juce::StringArray L6SysExMapping::getEnumValues(int a6ParamId)
{
    const ParameterMapping* mapping = findMappingByA6Id(a6ParamId);
    if (mapping)
        return mapping->enumValues;
    
    return juce::StringArray();
}

bool L6SysExMapping::isValidA6Parameter(int a6ParamId)
{
    return findMappingByA6Id(a6ParamId) != nullptr;
}

bool L6SysExMapping::isValidValue(int a6ParamId, int rawValue)
{
    if (!isValidA6Parameter(a6ParamId))
        return false;
    
    // Raw values should be in the range 0-127
    return rawValue >= 0 && rawValue <= 127;
}

void L6SysExMapping::initializeMappings()
{
    // Clear existing mappings
    parameterMappings.clear();
    
    // Oscillator 1 mappings
    addMapping(A6_OSC1_WAVE, "osc1.wave", 0.0f, 4.0f, true, 
               juce::StringArray("saw", "square", "sine", "triangle", "noise"));
    
    addMapping(A6_OSC1_FREQ_COARSE, "osc1.pitch", -60.0f, 60.0f, false);
    addMapping(A6_OSC1_FREQ_FINE, "osc1.pitchFine", -100.0f, 100.0f, false);
    addMapping(A6_OSC1_PULSE_WIDTH, "osc1.pw", 0.05f, 0.95f, false);
    addMapping(A6_OSC1_LEVEL, "osc1.level", -144.0f, 12.0f, false);
    
    // Oscillator 2 mappings
    addMapping(A6_OSC2_WAVE, "osc2.wave", 0.0f, 4.0f, true, 
               juce::StringArray("saw", "square", "sine", "triangle", "noise"));
    
    addMapping(A6_OSC2_FREQ_COARSE, "osc2.pitch", -60.0f, 60.0f, false);
    addMapping(A6_OSC2_FREQ_FINE, "osc2.pitchFine", -100.0f, 100.0f, false);
    addMapping(A6_OSC2_PULSE_WIDTH, "osc2.pw", 0.05f, 0.95f, false);
    addMapping(A6_OSC2_LEVEL, "osc2.level", -144.0f, 12.0f, false);
    
    // Mixer mappings
    addMapping(A6_MIX_OSC1_OSC2_BALANCE, "mixer.oscMix", 0.0f, 1.0f, false);
    addMapping(A6_MIX_SUB_LEVEL, "mixer.subLevel", -144.0f, 12.0f, false);
    addMapping(A6_MIX_NOISE_LEVEL, "mixer.noiseLevel", -144.0f, 12.0f, false);
    addMapping(A6_MIX_RING_MOD, "mixer.ringMod", 0.0f, 1.0f, false);
    
    // Filter A mappings
    addMapping(A6_FILTA_MODE, "filtA.mode", 0.0f, 4.0f, true, 
               juce::StringArray("lp24", "hp24", "bp12", "notch", "multimode"));
    
    addMapping(A6_FILTA_CUTOFF, "filtA.cutoff_Hz", 20.0f, 20000.0f, false);
    addMapping(A6_FILTA_RESONANCE, "filtA.resonance_norm", 0.0f, 0.99f, false);
    addMapping(A6_FILTA_KEYTRACK, "filtA.keytrack_norm", 0.0f, 1.0f, false);
    addMapping(A6_FILTA_ENV_AMOUNT, "filtA.envAmount", -1.0f, 1.0f, false);
    
    // Filter B mappings
    addMapping(A6_FILTB_MODE, "filtB.mode", 0.0f, 4.0f, true, 
               juce::StringArray("lp24", "hp24", "bp12", "notch", "multimode"));
    
    addMapping(A6_FILTB_CUTOFF, "filtB.cutoff_Hz", 20.0f, 20000.0f, false);
    addMapping(A6_FILTB_RESONANCE, "filtB.resonance_norm", 0.0f, 0.99f, false);
    addMapping(A6_FILTB_KEYTRACK, "filtB.keytrack_norm", 0.0f, 1.0f, false);
    addMapping(A6_FILTB_ENV_AMOUNT, "filtB.envAmount", -1.0f, 1.0f, false);
    
    // Routing mappings
    addMapping(A6_ROUTE_PREFILT_BALANCE, "routing.prefilt.route_AB", 0.0f, 1.0f, false);
    addMapping(A6_ROUTE_FILTER_MODE, "routing.filter.routing_mode", 0.0f, 1.0f, true, 
               juce::StringArray("parallel", "series"));
    addMapping(A6_ROUTE_FILTER_MIX, "routing.filter.series_mix", 0.0f, 1.0f, false);
    
    // Envelope 1 (Amp) mappings
    addMapping(A6_ENV_AMP_ATTACK, "env_amp.attack_ms", 0.1f, 10000.0f, false);
    addMapping(A6_ENV_AMP_DECAY, "env_amp.decay_ms", 0.1f, 10000.0f, false);
    addMapping(A6_ENV_AMP_SUSTAIN, "env_amp.sustain", 0.0f, 1.0f, false);
    addMapping(A6_ENV_AMP_RELEASE, "env_amp.release_ms", 0.1f, 10000.0f, false);
    
    // Envelope 2 (Filter) mappings
    addMapping(A6_ENV_FILTER_ATTACK, "env_filt.attack_ms", 0.1f, 10000.0f, false);
    addMapping(A6_ENV_FILTER_DECAY, "env_filt.decay_ms", 0.1f, 10000.0f, false);
    addMapping(A6_ENV_FILTER_SUSTAIN, "env_filt.sustain", 0.0f, 1.0f, false);
    addMapping(A6_ENV_FILTER_RELEASE, "env_filt.release_ms", 0.1f, 10000.0f, false);
    addMapping(A6_ENV_FILTER_AMOUNT, "env_filt.amount_norm", -1.0f, 1.0f, false);
    
    // LFO 1 mappings
    addMapping(A6_LFO1_SHAPE, "lfo1.shape", 0.0f, 5.0f, true, 
               juce::StringArray("sine", "triangle", "saw", "square", "sampleandhold", "random"));
    
    addMapping(A6_LFO1_RATE, "lfo1.rate_Hz", 0.05f, 30.0f, false);
    addMapping(A6_LFO1_SYNC, "lfo1.sync_div", 0.0f, 6.0f, true, 
               juce::StringArray("off", "beat", "bar", "eighth", "quarter", "half", "whole"));
    
    addMapping(A6_LFO1_PHASE, "lfo1.phase_deg", 0.0f, 360.0f, false);
    
    // LFO 2 mappings
    addMapping(A6_LFO2_SHAPE, "lfo2.shape", 0.0f, 5.0f, true, 
               juce::StringArray("sine", "triangle", "saw", "square", "sampleandhold", "random"));
    
    addMapping(A6_LFO2_RATE, "lfo2.rate_Hz", 0.05f, 30.0f, false);
    addMapping(A6_LFO2_SYNC, "lfo2.sync_div", 0.0f, 6.0f, true, 
               juce::StringArray("off", "beat", "bar", "eighth", "quarter", "half", "whole"));
    
    addMapping(A6_LFO2_PHASE, "lfo2.phase_deg", 0.0f, 360.0f, false);
    
    // Voice mappings
    addMapping(A6_VOICE_GLIDE, "voice.glide_ms", 0.0f, 5000.0f, false);
    addMapping(A6_VOICE_UNISON_COUNT, "voice.unison_count", 1.0f, 16.0f, false);
    addMapping(A6_VOICE_UNISON_DETUNE, "voice.unison_detune_norm", 0.0f, 1.0f, false);
    addMapping(A6_VOICE_STEREO_SPREAD, "voice.stereo_spread_norm", 0.0f, 1.0f, false);
    
    // Output mappings
    addMapping(A6_OUTPUT_GAIN, "out.gain_dB", -60.0f, 12.0f, false);
}

void L6SysExMapping::addMapping(A6ParameterId a6ParamId, const juce::String& internalPath, 
                               float minValue, float maxValue, bool isEnum, 
                               const juce::StringArray& enumValues, const juce::String& description)
{
    ParameterMapping mapping;
    mapping.a6ParamId = a6ParamId;
    mapping.internalPath = internalPath;
    mapping.minValue = minValue;
    mapping.maxValue = maxValue;
    mapping.isEnum = isEnum;
    mapping.enumValues = enumValues;
    mapping.description = description;
    
    parameterMappings.add(mapping);
}

float L6SysExMapping::mapLinearValue(int rawValue, int rawMin, int rawMax, float min, float max)
{
    if (rawMax <= rawMin)
        return min;
    
    float normalized = static_cast<float>(rawValue - rawMin) / static_cast<float>(rawMax - rawMin);
    return min + normalized * (max - min);
}

float L6SysExMapping::mapExponentialValue(int rawValue, int rawMin, int rawMax, float min, float max)
{
    if (rawMax <= rawMin || min <= 0.0f || max <= 0.0f)
        return min;
    
    float normalized = static_cast<float>(rawValue - rawMin) / static_cast<float>(rawMax - rawMin);
    
    // Logarithmic mapping
    float logMin = std::log(min);
    float logMax = std::log(max);
    float logValue = logMin + normalized * (logMax - logMin);
    
    return std::exp(logValue);
}

int L6SysExMapping::mapToRawValue(float value, float min, float max, int rawMin, int rawMax)
{
    if (max <= min)
        return rawMin;
    
    float normalized = juce::jlimit(0.0f, 1.0f, (value - min) / (max - min));
    return rawMin + static_cast<int>(normalized * (rawMax - rawMin));
}

int L6SysExMapping::mapToRawExponentialValue(float value, float min, float max, int rawMin, int rawMax)
{
    if (max <= min || min <= 0.0f || max <= 0.0f)
        return rawMin;
    
    // Logarithmic mapping
    float logMin = std::log(min);
    float logMax = std::log(max);
    float logValue = std::log(juce::jlimit(min, max, value));
    
    float normalized = juce::jlimit(0.0f, 1.0f, (logValue - logMin) / (logMax - logMin));
    return rawMin + static_cast<int>(normalized * (rawMax - rawMin));
}

const L6SysExMapping::ParameterMapping* L6SysExMapping::findMappingByA6Id(int a6ParamId) const
{
    for (const auto& mapping : parameterMappings)
    {
        if (mapping.a6ParamId == a6ParamId)
            return &mapping;
    }
    
    return nullptr;
}

const L6SysExMapping::ParameterMapping* L6SysExMapping::findMappingByInternalPath(const juce::String& path) const
{
    for (const auto& mapping : parameterMappings)
    {
        if (mapping.internalPath == path)
            return &mapping;
    }
    
    return nullptr;
}

void L6SysExMapping::setNestedProperty(juce::var& obj, const juce::String& path, float value)
{
    // Parse the path (e.g., "osc1.wave" or "filtA.cutoff_Hz")
    juce::StringArray parts;
    parts.addTokens(path, ".", "");
    
    if (parts.size() == 0)
        return;
    
    // Navigate through the object structure
    juce::var current = obj;
    juce::DynamicObject* currentObj = current.getDynamicObject();
    
    // Create nested objects if they don't exist
    for (int i = 0; i < parts.size() - 1; ++i)
    {
        if (!currentObj->hasProperty(parts[i]))
        {
            currentObj->setProperty(parts[i], juce::var(new juce::DynamicObject()));
        }
        
        current = currentObj->getProperty(parts[i]);
        currentObj = current.getDynamicObject();
        
        if (!currentObj)
            break;
    }
    
    // Set the final property
    if (currentObj)
    {
        currentObj->setProperty(parts[parts.size() - 1], value);
    }
}