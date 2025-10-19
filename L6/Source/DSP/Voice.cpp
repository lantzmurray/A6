#include "Voice.h"

L6Voice::L6Voice()
    : currentNote(0.0f), velocity(0.0f), isActive(false), pitchBend(0.0f)
{
    // Initialize modulation slots
    for (int i = 0; i < numModSlots; ++i)
    {
        modSlots[i].source = ModulationSlot::None;
        modSlots[i].destination = ModulationSlot::None;
        modSlots[i].depth = 0.0f;
        modSlots[i].isEnabled = false;
    }
    
    // Set up some default modulations
    modSlots[0].source = ModulationSlot::LFO1;
    modSlots[0].destination = ModulationSlot::FilterCutoff;
    modSlots[0].depth = 0.25f;
    modSlots[0].isEnabled = true;
    
    modSlots[1].source = ModulationSlot::Velocity;
    modSlots[1].destination = ModulationSlot::FilterCutoff;
    modSlots[1].depth = 0.5f;
    modSlots[1].isEnabled = true;
    
    // Initialize default parameters
    params.osc1Wave = L6Oscillator::Saw;
    params.osc1Pitch = 0.0f;
    params.osc1PitchFine = 0.0f;
    params.osc1PitchOctave = 0.0f;
    params.osc1Pw = 0.5f;
    
    params.osc2Wave = L6Oscillator::Saw;
    params.osc2Pitch = 0.0f;
    params.osc2PitchFine = 0.0f;
    params.osc2PitchOctave = 0.0f;
    params.osc2Pw = 0.5f;
    
    params.oscMix = 0.5f;
    params.oscSync = false;
    params.ringMod = false;
    params.subLevel = -144.0f; // Muted
    params.noiseLevel = -144.0f; // Muted
    
    params.filterAType = L6Filter::LadderLP24;
    params.filterACutoff = 1000.0f;
    params.filterAResonance = 0.1f;
    params.filterAKeytrack = 0.5f;
    
    params.filterBType = L6Filter::MultiModeBP12;
    params.filterBCutoff = 1500.0f;
    params.filterBResonance = 0.1f;
    params.filterBKeytrack = 0.5f;
    
    params.prefiltRouteAB = 0.5f;
    params.filterSeries = true;
    params.filterSeriesMix = 0.5f;
    
    params.ampEnvAttack = 0.01f;
    params.ampEnvDecay = 0.5f;
    params.ampEnvSustain = 0.7f;
    params.ampEnvRelease = 0.5f;
    params.ampEnvCurve = L6Envelope::Exponential;
    
    params.filterEnvAttack = 0.01f;
    params.filterEnvDecay = 0.5f;
    params.filterEnvSustain = 0.6f;
    params.filterEnvRelease = 0.5f;
    params.filterEnvAmount = 0.5f;
    params.filterEnvCurve = L6Envelope::Exponential;
    
    params.lfo1Wave = L6LFO::Sine;
    params.lfo1Rate = 1.2f;
    params.lfo1Sync = L6LFO::Off;
    params.lfo1Phase = 0.0f;
    params.lfo1KeyReset = false;
    
    params.lfo2Wave = L6LFO::Triangle;
    params.lfo2Rate = 0.8f;
    params.lfo2Sync = L6LFO::Off;
    params.lfo2Phase = 0.0f;
    params.lfo2KeyReset = false;
    
    params.glideMs = 0.0f;
    params.unisonCount = 1;
    params.unisonDetune = 0.2f;
    params.stereoSpread = 0.3f;
    
    params.gainDb = -6.0f;
}

bool L6Voice::canPlaySound(juce::SynthesiserSound* sound)
{
    return true; // We'll implement sound checking later
}

void L6Voice::startNote(int midiNoteNumber, float velocity, 
                       juce::SynthesiserSound* sound, int currentPitchWheelPosition)
{
    currentNote = static_cast<float>(midiNoteNumber);
    this->velocity = velocity;
    isActive = true;
    
    // Calculate pitch bend
    pitchBend = static_cast<float>(currentPitchWheelPosition - 8192) / 8192.0f;
    
    // Set oscillator frequencies
    float osc1Freq = calculatePitchForNote(currentNote + params.osc1Pitch, 
                                          params.osc1PitchFine, params.osc1PitchOctave);
    float osc2Freq = calculatePitchForNote(currentNote + params.osc2Pitch, 
                                          params.osc2PitchFine, params.osc2PitchOctave);
    float subFreq = calculatePitchForNote(currentNote - 12.0f, 0.0f, 0.0f); // One octave down
    
    osc1.setFrequency(osc1Freq);
    osc2.setFrequency(osc2Freq);
    subOsc.setFrequency(subFreq);
    
    // Set oscillator waveforms
    osc1.setWaveform(params.osc1Wave);
    osc2.setWaveform(params.osc2Wave);
    subOsc.setWaveform(L6Oscillator::Sine);
    
    // Set oscillator parameters
    osc1.setPulseWidth(params.osc1Pw);
    osc2.setPulseWidth(params.osc2Pw);
    
    // Set up oscillator sync if enabled
    if (params.oscSync)
    {
        osc2.setSync(true, &osc1);
    }
    
    // Set filter parameters
    filterA.setFilterType(params.filterAType);
    filterA.setCutoffFrequency(params.filterACutoff);
    filterA.setResonance(params.filterAResonance);
    filterA.setKeytrack(params.filterAKeytrack);
    
    filterB.setFilterType(params.filterBType);
    filterB.setCutoffFrequency(params.filterBCutoff);
    filterB.setResonance(params.filterBResonance);
    filterB.setKeytrack(params.filterBKeytrack);
    
    // Set envelope parameters
    ampEnvelope.setAttackTime(params.ampEnvAttack);
    ampEnvelope.setDecayTime(params.ampEnvDecay);
    ampEnvelope.setSustainLevel(params.ampEnvSustain);
    ampEnvelope.setReleaseTime(params.ampEnvRelease);
    ampEnvelope.setCurveType(params.ampEnvCurve);
    
    filterEnvelope.setAttackTime(params.filterEnvAttack);
    filterEnvelope.setDecayTime(params.filterEnvDecay);
    filterEnvelope.setSustainLevel(params.filterEnvSustain);
    filterEnvelope.setReleaseTime(params.filterEnvRelease);
    filterEnvelope.setCurveType(params.filterEnvCurve);
    
    // Set LFO parameters
    lfo1.setWaveform(params.lfo1Wave);
    lfo1.setRate(params.lfo1Rate);
    lfo1.setSyncMode(params.lfo1Sync);
    lfo1.setPhase(params.lfo1Phase);
    lfo1.setKeyReset(params.lfo1KeyReset);
    
    lfo2.setWaveform(params.lfo2Wave);
    lfo2.setRate(params.lfo2Rate);
    lfo2.setSyncMode(params.lfo2Sync);
    lfo2.setPhase(params.lfo2Phase);
    lfo2.setKeyReset(params.lfo2KeyReset);
    
    // Start envelopes
    ampEnvelope.noteOn();
    filterEnvelope.noteOn();
    
    // Reset LFOs if key reset is enabled
    if (params.lfo1KeyReset)
        lfo1.resetPhase();
    if (params.lfo2KeyReset)
        lfo2.resetPhase();
}

void L6Voice::stopNote(float velocity, bool allowTailOff)
{
    ampEnvelope.noteOff();
    filterEnvelope.noteOff();
}

void L6Voice::pitchWheelMoved(int newPitchWheelValue)
{
    pitchBend = static_cast<float>(newPitchWheelValue - 8192) / 8192.0f;
}

void L6Voice::controllerMoved(int controllerNumber, int newControllerValue)
{
    // Handle MIDI controllers
}

void L6Voice::renderNextBlock(juce::AudioBuffer<float>& outputBuffer, 
                             int startSample, int numSamples)
{
    if (!isActive && !ampEnvelope.isActive())
        return;
    
    for (int sample = 0; sample < numSamples; ++sample)
    {
        // Get LFO values
        float lfo1Value = lfo1.getNextValue();
        float lfo2Value = lfo2.getNextValue();
        
        // Get envelope values
        float ampEnvValue = ampEnvelope.getNextValue();
        float filterEnvValue = filterEnvelope.getNextValue();
        
        // Calculate modulated filter cutoff
        float filterACutoffMod = params.filterACutoff;
        float filterBCutoffMod = params.filterBCutoff;
        
        // Apply filter envelope modulation
        if (params.filterEnvAmount != 0.0f)
        {
            float envMod = params.filterEnvAmount * filterEnvValue * 10000.0f; // Scale up for audible effect
            filterACutoffMod += envMod;
            filterBCutoffMod += envMod;
        }
        
        // Apply LFO1 to filter cutoff (modulation slot 0)
        if (modSlots[0].isEnabled && modSlots[0].source == ModulationSlot::LFO1 && 
            modSlots[0].destination == ModulationSlot::FilterCutoff)
        {
            float lfoMod = lfo1Value * modSlots[0].depth * 5000.0f; // Scale for audible effect
            filterACutoffMod += lfoMod;
            filterBCutoffMod += lfoMod;
        }
        
        // Apply velocity to filter cutoff (modulation slot 1)
        if (modSlots[1].isEnabled && modSlots[1].source == ModulationSlot::Velocity && 
            modSlots[1].destination == ModulationSlot::FilterCutoff)
        {
            float velMod = this->velocity * modSlots[1].depth * 5000.0f; // Scale for audible effect
            filterACutoffMod += velMod;
            filterBCutoffMod += velMod;
        }
        
        // Clamp filter cutoffs
        filterACutoffMod = juce::jlimit(20.0f, 20000.0f, filterACutoffMod);
        filterBCutoffMod = juce::jlimit(20.0f, 20000.0f, filterBCutoffMod);
        
        // Update filter cutoffs
        filterA.setCutoffFrequency(filterACutoffMod);
        filterB.setCutoffFrequency(filterBCutoffMod);
        
        // Get oscillator samples
        float osc1Sample = osc1.getNextSample();
        float osc2Sample = osc2.getNextSample();
        float subOscSample = subOsc.getNextSample();
        
        // Mix oscillators
        float mixedOsc = (osc1Sample * (1.0f - params.oscMix)) + (osc2Sample * params.oscMix);
        
        // Apply ring modulation if enabled
        if (params.ringMod)
        {
            mixedOsc = mixedOsc * osc1Sample * osc2Sample;
        }
        
        // Add sub oscillator
        float subGain = juce::Decibels::decibelsToGain(params.subLevel);
        mixedOsc += subOscSample * subGain;
        
        // Apply filters
        float filteredSample;
        
        if (isFilterSeries())
        {
            // Series filter routing
            filteredSample = filterA.processSample(mixedOsc);
            filteredSample = filterB.processSample(filteredSample);
        }
        else
        {
            // Parallel filter routing
            float filterAOut = filterA.processSample(mixedOsc);
            float filterBOut = filterB.processSample(mixedOsc);
            filteredSample = (filterAOut * (1.0f - params.filterSeriesMix)) + 
                            (filterBOut * params.filterSeriesMix);
        }
        
        // Apply amplitude envelope
        filteredSample *= ampEnvValue;
        
        // Apply velocity
        filteredSample *= this->velocity;
        
        // Apply output gain
        float outputGain = juce::Decibels::decibelsToGain(params.gainDb);
        filteredSample *= outputGain;
        
        // Write to output buffer
        for (int channel = 0; channel < outputBuffer.getNumChannels(); ++channel)
        {
            outputBuffer.addSample(channel, startSample + sample, filteredSample);
        }
    }
    
    // Check if voice should be deactivated
    if (!ampEnvelope.isActive())
    {
        isActive = false;
        clearCurrentNote();
    }
}

void L6Voice::setSampleRate(double sampleRate)
{
    osc1.setSampleRate(sampleRate);
    osc2.setSampleRate(sampleRate);
    subOsc.setSampleRate(sampleRate);
    filterA.setSampleRate(sampleRate);
    filterB.setSampleRate(sampleRate);
    ampEnvelope.setSampleRate(sampleRate);
    filterEnvelope.setSampleRate(sampleRate);
    lfo1.setSampleRate(sampleRate);
    lfo2.setSampleRate(sampleRate);
}

void L6Voice::updateParameters()
{
    // This would be called to update parameters from the processor
    // Implementation depends on how we structure the parameter system
}

float L6Voice::calculateModulation(ModulationSlot::Source source, float samplePos)
{
    switch (source)
    {
        case ModulationSlot::LFO1:
            return lfo1.getNextValue();
        case ModulationSlot::LFO2:
            return lfo2.getNextValue();
        case ModulationSlot::Velocity:
            return velocity;
        case ModulationSlot::Aftertouch:
            return 0.0f; // Not implemented yet
        case ModulationSlot::ModWheel:
            return 0.0f; // Not implemented yet
        default:
            return 0.0f;
    }
}

void L6Voice::applyModulation()
{
    // Apply modulations based on the modulation matrix
    for (int i = 0; i < numModSlots; ++i)
    {
        if (!modSlots[i].isEnabled)
            continue;
        
        float modValue = calculateModulation(modSlots[i].source, 0.0f) * modSlots[i].depth;
        
        switch (modSlots[i].destination)
        {
            case ModulationSlot::Osc1Pitch:
                // Apply to oscillator 1 pitch
                break;
            case ModulationSlot::Osc2Pitch:
                // Apply to oscillator 2 pitch
                break;
            case ModulationSlot::FilterCutoff:
                // Apply to filter cutoff
                break;
            case ModulationSlot::FilterResonance:
                // Apply to filter resonance
                break;
            default:
                break;
        }
    }
}

float L6Voice::calculatePitchForNote(float note, float fine, float octave)
{
    float midiPitch = note + (octave * 12.0f) + fine;
    return juce::MidiMessage::getMidiNoteInHertz(midiPitch);
}