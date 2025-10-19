/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Presets/PresetManager.h"
#include "Presets/LibraryImporter.h"

//==============================================================================
L6NovaAudioProcessor::L6NovaAudioProcessor()
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
{
    // Initialize preset manager
    presetManager = std::make_unique<L6PresetManager>();
    presetManager->initialize();
    
    // Import default library presets
    initializeDefaultPresets();
    
    // Initialize parameters
    addParameter(osc1Wave = new juce::AudioParameterChoice("osc1Wave", "Oscillator 1 Waveform", 
                                                          juce::StringArray{"Saw", "Square", "Sine", "Triangle", "Noise"}, 0));
    
    // Oscillator 1 parameters
    addParameter(osc1Pitch = new juce::AudioParameterFloat("osc1Pitch", "Oscillator 1 Pitch", 
                                                         juce::NormalisableRange<float>(-24.0f, 24.0f), 0.0f));
    
    addParameter(osc1PitchFine = new juce::AudioParameterFloat("osc1PitchFine", "Oscillator 1 Fine Pitch", 
                                                              juce::NormalisableRange<float>(-1.0f, 1.0f), 0.0f));
    
    addParameter(osc1PitchOctave = new juce::AudioParameterFloat("osc1PitchOctave", "Oscillator 1 Octave", 
                                                               juce::NormalisableRange<float>(-3.0f, 3.0f), 0.0f));
    
    addParameter(osc1Pw = new juce::AudioParameterFloat("osc1Pw", "Oscillator 1 Pulse Width", 
                                                       juce::NormalisableRange<float>(0.0f, 1.0f), 0.5f));
    
    addParameter(osc2Pitch = new juce::AudioParameterFloat("osc2Pitch", "Oscillator 2 Pitch", 
                                                         juce::NormalisableRange<float>(-24.0f, 24.0f), 0.0f));
    
    addParameter(osc2PitchFine = new juce::AudioParameterFloat("osc2PitchFine", "Oscillator 2 Fine Pitch", 
                                                              juce::NormalisableRange<float>(-1.0f, 1.0f), 0.0f));
    
    addParameter(osc2PitchOctave = new juce::AudioParameterFloat("osc2PitchOctave", "Oscillator 2 Octave", 
                                                               juce::NormalisableRange<float>(-3.0f, 3.0f), 0.0f));
    
    addParameter(osc2Wave = new juce::AudioParameterChoice("osc2Wave", "Oscillator 2 Waveform", 
                                                          juce::StringArray{"Saw", "Square", "Sine", "Triangle", "Noise"}, 0));
    
    addParameter(osc2Pw = new juce::AudioParameterFloat("osc2Pw", "Oscillator 2 Pulse Width", 
                                                       juce::NormalisableRange<float>(0.0f, 1.0f), 0.5f));
    
    addParameter(oscMix = new juce::AudioParameterFloat("oscMix", "Oscillator Mix", 
                                                       juce::NormalisableRange<float>(0.0f, 1.0f), 0.5f));
    
    addParameter(oscSync = new juce::AudioParameterBool("oscSync", "Oscillator Sync", false));
    
    addParameter(oscRingMod = new juce::AudioParameterFloat("oscRingMod", "Ring Modulation", 
                                                          juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    
    addParameter(filter1Freq = new juce::AudioParameterFloat("filter1Freq", "Filter 1 Frequency", 
                                                            juce::NormalisableRange<float>(20.0f, 20000.0f, 0.1f, 0.3f), 1000.0f));
    
    addParameter(filter1Res = new juce::AudioParameterFloat("filter1Res", "Filter 1 Resonance", 
                                                           juce::NormalisableRange<float>(0.0f, 1.0f), 0.1f));
    
    addParameter(filter1Type = new juce::AudioParameterChoice("filter1Type", "Filter 1 Type", 
                                                             juce::StringArray{"LP24", "HP24", "BP12", "Notch", "Multimode"}, 0));
    
    addParameter(filter2Freq = new juce::AudioParameterFloat("filter2Freq", "Filter 2 Frequency", 
                                                            juce::NormalisableRange<float>(20.0f, 20000.0f, 0.1f, 0.3f), 2000.0f));
    
    addParameter(filter2Res = new juce::AudioParameterFloat("filter2Res", "Filter 2 Resonance", 
                                                           juce::NormalisableRange<float>(0.0f, 1.0f), 0.2f));
    
    addParameter(filter2Type = new juce::AudioParameterChoice("filter2Type", "Filter 2 Type", 
                                                             juce::StringArray{"LP24", "HP24", "BP12", "Notch", "Multimode"}, 2));
    
    addParameter(filterRouting = new juce::AudioParameterChoice("filterRouting", "Filter Routing", 
                                                              juce::StringArray{"Parallel", "Series"}, 0));
    
    addParameter(filterSeriesMix = new juce::AudioParameterFloat("filterSeriesMix", "Filter Series Mix", 
                                                                 juce::NormalisableRange<float>(0.0f, 1.0f), 0.5f));
    
    addParameter(ampEnvAttack = new juce::AudioParameterFloat("ampEnvAttack", "Amplifier Envelope Attack", 
                                                             juce::NormalisableRange<float>(0.1f, 10000.0f, 0.1f, 0.3f), 50.0f));
    
    addParameter(ampEnvDecay = new juce::AudioParameterFloat("ampEnvDecay", "Amplifier Envelope Decay", 
                                                            juce::NormalisableRange<float>(0.1f, 10000.0f, 0.1f, 0.3f), 200.0f));
    
    addParameter(ampEnvSustain = new juce::AudioParameterFloat("ampEnvSustain", "Amplifier Envelope Sustain", 
                                                              juce::NormalisableRange<float>(0.0f, 1.0f), 0.7f));
    
    addParameter(ampEnvRelease = new juce::AudioParameterFloat("ampEnvRelease", "Amplifier Envelope Release", 
                                                              juce::NormalisableRange<float>(0.1f, 10000.0f, 0.1f, 0.3f), 800.0f));
    
    addParameter(filterEnvAttack = new juce::AudioParameterFloat("filterEnvAttack", "Filter Envelope Attack", 
                                                                juce::NormalisableRange<float>(0.1f, 10000.0f, 0.1f, 0.3f), 100.0f));
    
    addParameter(filterEnvDecay = new juce::AudioParameterFloat("filterEnvDecay", "Filter Envelope Decay", 
                                                               juce::NormalisableRange<float>(0.1f, 10000.0f, 0.1f, 0.3f), 300.0f));
    
    addParameter(filterEnvSustain = new juce::AudioParameterFloat("filterEnvSustain", "Filter Envelope Sustain", 
                                                                 juce::NormalisableRange<float>(0.0f, 1.0f), 0.5f));
    
    addParameter(filterEnvRelease = new juce::AudioParameterFloat("filterEnvRelease", "Filter Envelope Release", 
                                                                 juce::NormalisableRange<float>(0.1f, 10000.0f, 0.1f, 0.3f), 500.0f));
    
    addParameter(filterEnvAmount = new juce::AudioParameterFloat("filterEnvAmount", "Filter Envelope Amount", 
                                                                 juce::NormalisableRange<float>(-1.0f, 1.0f), 0.4f));
    
    addParameter(lfo1Shape = new juce::AudioParameterChoice("lfo1Shape", "LFO 1 Shape", 
                                                            juce::StringArray{"Sine", "Triangle", "Saw", "Square", "Sample&Hold", "Random"}, 0));
    
    addParameter(lfo1Rate = new juce::AudioParameterFloat("lfo1Rate", "LFO 1 Rate", 
                                                         juce::NormalisableRange<float>(0.05f, 30.0f, 0.01f, 0.3f), 0.3f));
    
    addParameter(lfo1Sync = new juce::AudioParameterChoice("lfo1Sync", "LFO 1 Sync", 
                                                          juce::StringArray{"Off", "Beat", "Bar", "Eighth", "Quarter", "Half", "Whole"}, 0));
    
    addParameter(lfo1Phase = new juce::AudioParameterFloat("lfo1Phase", "LFO 1 Phase", 
                                                          juce::NormalisableRange<float>(0.0f, 360.0f), 0.0f));
    
    addParameter(lfo2Shape = new juce::AudioParameterChoice("lfo2Shape", "LFO 2 Shape", 
                                                            juce::StringArray{"Sine", "Triangle", "Saw", "Square", "Sample&Hold", "Random"}, 1));
    
    addParameter(lfo2Rate = new juce::AudioParameterFloat("lfo2Rate", "LFO 2 Rate", 
                                                         juce::NormalisableRange<float>(0.05f, 30.0f, 0.01f, 0.3f), 2.1f));
    
    addParameter(lfo2Sync = new juce::AudioParameterChoice("lfo2Sync", "LFO 2 Sync", 
                                                          juce::StringArray{"Off", "Beat", "Bar", "Eighth", "Quarter", "Half", "Whole"}, 0));
    
    addParameter(lfo2Phase = new juce::AudioParameterFloat("lfo2Phase", "LFO 2 Phase", 
                                                          juce::NormalisableRange<float>(0.0f, 360.0f), 45.0f));
    
    addParameter(voiceGlide = new juce::AudioParameterFloat("voiceGlide", "Glide", 
                                                           juce::NormalisableRange<float>(0.0f, 5000.0f), 0.0f));
    
    addParameter(voiceUnisonCount = new juce::AudioParameterFloat("voiceUnisonCount", "Unison Count", 
                                                               juce::NormalisableRange<float>(1.0f, 16.0f, 1.0f), 1.0f));
    
    addParameter(voiceUnisonDetune = new juce::AudioParameterFloat("voiceUnisonDetune", "Unison Detune", 
                                                                juce::NormalisableRange<float>(0.0f, 1.0f), 0.2f));
    
    addParameter(voiceStereoSpread = new juce::AudioParameterFloat("voiceStereoSpread", "Stereo Spread", 
                                                                  juce::NormalisableRange<float>(0.0f, 1.0f), 0.3f));
    
    addParameter(masterVolume = new juce::AudioParameterFloat("masterVolume", "Master Volume", 
                                                             juce::NormalisableRange<float>(-60.0f, 12.0f), -6.0f));
    
    // Initialize synthesizer
    synth.setCurrentPlaybackSampleRate(getSampleRate());
    
    for (int i = 0; i < 16; ++i)
    {
        synth.addVoice(new L6Voice());
    }
    
    synth.addSound(new L6Sound());
}

L6NovaAudioProcessor::~L6NovaAudioProcessor()
{
}

void L6NovaAudioProcessor::initializeDefaultPresets()
{
    // Try to load library presets on first run
    static bool presetsInitialized = false;
    
    if (!presetsInitialized)
    {
        // Check if we have any presets already
        if (presetManager->getPresetCount() == 0)
        {
            // Import library presets
            L6LibraryImporter importer(*presetManager);
            auto result = importer.importAllLibraries();
            
            // If library import failed, at least load the default presets
            if (result.successfulImports == 0)
            {
                loadDefaultPresets();
            }
        }
        
        presetsInitialized = true;
    }
}

void L6NovaAudioProcessor::loadDefaultPresets()
{
    // Load default presets from the DefaultPresets directory
    juce::File defaultPresetsDir = juce::File::getCurrentWorkingDirectory()
                                   .getChildFile("Source")
                                   .getChildFile("Presets")
                                   .getChildFile("DefaultPresets");
    
    if (defaultPresetsDir.exists())
    {
        juce::Array<juce::File> presetFiles;
        defaultPresetsDir.findChildFiles(presetFiles, juce::File::findFiles, false, "*.a6n");
        
        for (const auto& file : presetFiles)
        {
            presetManager->loadPresetFromFile(file);
        }
    }
}

//==============================================================================
const juce::String L6NovaAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool L6NovaAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool L6NovaAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool L6NovaAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double L6NovaAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int L6NovaAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int L6NovaAudioProcessor::getCurrentProgram()
{
    return 0;
}

void L6NovaAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String L6NovaAudioProcessor::getProgramName (int index)
{
    return {};
}

void L6NovaAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void L6NovaAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
    synth.setCurrentPlaybackSampleRate(sampleRate);
    
    // Initialize filters
    for (int channel = 0; channel < getTotalNumOutputChannels(); ++channel)
    {
        filter[channel].reset(sampleRate, filter1Freq->get());
        filter[channel].setResonance(filter1Res->get());
    }
}

void L6NovaAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool L6NovaAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void L6NovaAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear any output channels that don't contain input data
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Process MIDI messages
    synth.renderNextBlock(buffer, midiMessages, 0, buffer.getNumSamples());
    
    // Apply filters
    for (int channel = 0; channel < totalNumOutputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer (channel);
        
        // Update filter parameters
        filter[channel].setCutoffFrequencyHz(filter1Freq->get());
        filter[channel].setResonance(filter1Res->get());
        
        // Apply filter
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
            channelData[sample] = filter[channel].processSingleSampleRaw(channelData[sample]);
    }
    
    // Apply master volume
    buffer.applyGain(juce::Decibels::decibelsToGain(masterVolume->get()));
}

//==============================================================================
bool L6NovaAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* L6NovaAudioProcessor::createEditor()
{
    return new L6NovaAudioProcessorEditor (*this);
}

//==============================================================================
void L6NovaAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // Save plugin state
    juce::MemoryOutputStream stream(destData, true);
    
    for (auto* param : getParameters())
    {
        if (auto* p = dynamic_cast<juce::AudioParameterFloat*>(param))
            stream.writeFloat(p->get());
        else if (auto* p = dynamic_cast<juce::AudioParameterChoice*>(param))
            stream.writeInt(p->getIndex());
        else if (auto* p = dynamic_cast<juce::AudioParameterBool*>(param))
            stream.writeBool(p->get());
    }
}

void L6NovaAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // Restore plugin state
    juce::MemoryInputStream stream(data, static_cast<size_t>(sizeInBytes), false);
    
    for (auto* param : getParameters())
    {
        if (auto* p = dynamic_cast<juce::AudioParameterFloat*>(param))
            p->setValueNotifyingHost(stream.readFloat());
        else if (auto* p = dynamic_cast<juce::AudioParameterChoice*>(param))
            p->setValueNotifyingHost(stream.readInt());
        else if (auto* p = dynamic_cast<juce::AudioParameterBool*>(param))
            p->setValueNotifyingHost(stream.readBool());
    }
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new L6NovaAudioProcessor();
}

// L6Voice implementation
L6Voice::L6Voice()
{
    // Initialize oscillators
    osc1.initialise([](float x) { return std::sin(x); });
    osc2.initialise([](float x) { return std::sin(x); });
    subOsc.initialise([](float x) { return std::sin(x); });
}

bool L6Voice::canPlaySound(juce::SynthesiserSound* sound)
{
    return dynamic_cast<L6Sound*>(sound) != nullptr;
}

void L6Voice::startNote(int midiNoteNumber, float velocity, 
                       juce::SynthesiserSound* sound, int currentPitchWheelPosition)
{
    // Calculate frequency from MIDI note number
    auto frequency = juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber);
    
    // Set oscillator frequencies
    osc1.setFrequency(frequency);
    osc2.setFrequency(frequency);
    subOsc.setFrequency(frequency / 2.0f); // Sub-oscillator at one octave lower
    
    // Start envelopes
    ampEnv.noteOn();
    filterEnv.noteOn();
    
    level = velocity;
}

void L6Voice::stopNote(float velocity, bool allowTailOff)
{
    ampEnv.noteOff();
    filterEnv.noteOff();
}

void L6Voice::renderNextBlock(juce::AudioBuffer<float>& outputBuffer, 
                              int startSample, int numSamples)
{
    if (!ampEnv.isActive())
        return;
    
    auto* processor = dynamic_cast<L6NovaAudioProcessor*>(&getAudioProcessor());
    if (processor == nullptr) return;
    
    // Get current parameter values
    auto osc1WaveValue = processor->osc1Wave->getIndex();
    auto osc1PitchValue = processor->osc1Pitch->get();
    auto osc1PitchFineValue = processor->osc1PitchFine->get();
    auto osc1PitchOctaveValue = processor->osc1PitchOctave->get();
    auto osc1PwValue = processor->osc1Pw->get();
    auto osc2WaveValue = processor->osc2Wave->getIndex();
    auto osc2PitchValue = processor->osc2Pitch->get();
    auto osc2PitchFineValue = processor->osc2PitchFine->get();
    auto osc2PitchOctaveValue = processor->osc2PitchOctave->get();
    auto osc2PwValue = processor->osc2Pw->get();
    auto oscMixValue = processor->oscMix->get();
    auto filter1FreqValue = processor->filter1Freq->get();
    auto filter1ResValue = processor->filter1Res->get();
    auto filter1TypeValue = processor->filter1Type->getIndex();
    auto ampEnvAttackValue = processor->ampEnvAttack->get();
    auto ampEnvDecayValue = processor->ampEnvDecay->get();
    auto ampEnvSustainValue = processor->ampEnvSustain->get();
    auto ampEnvReleaseValue = processor->ampEnvRelease->get();
    auto filterEnvAttackValue = processor->filterEnvAttack->get();
    auto filterEnvDecayValue = processor->filterEnvDecay->get();
    auto filterEnvSustainValue = processor->filterEnvSustain->get();
    auto filterEnvReleaseValue = processor->filterEnvRelease->get();
    auto filterEnvAmountValue = processor->filterEnvAmount->get();
    auto lfo1ShapeValue = processor->lfo1Shape->getIndex();
    auto lfo1RateValue = processor->lfo1Rate->get();
    auto lfo2ShapeValue = processor->lfo2Shape->getIndex();
    auto lfo2RateValue = processor->lfo2Rate->get();
    
    // Set oscillator waveform based on parameter
    switch (osc1WaveValue)
    {
        case 0: // Saw
            osc1.initialise([](float x) { return x / juce::MathConstants<float>::pi; });
            break;
        case 1: // Square
            osc1.initialise([osc1PwValue](float x) { return (x < osc1PwValue * juce::MathConstants<float>::twoPi) ? 1.0f : -1.0f; });
            break;
        case 2: // Sine
            osc1.initialise([](float x) { return std::sin(x); });
            break;
        case 3: // Triangle
            osc1.initialise([](float x) { return 2.0f * std::asin(std::sin(x)) / juce::MathConstants<float>::pi; });
            break;
        case 4: // Noise
            osc1.initialise([](float x) { return (random.nextFloat() * 2.0f) - 1.0f; });
            break;
    }
    
    // Update LFO
    lfo.setFrequency(lfo1RateValue);
    
    // Update envelopes
    ampEnv.setParameters({ampEnvAttackValue, ampEnvDecayValue, ampEnvSustainValue, ampEnvReleaseValue});
    filterEnv.setParameters({filterEnvAttackValue, filterEnvDecayValue, filterEnvSustainValue, filterEnvReleaseValue});
    
    // Initialize filter with current parameters
    filter.reset(getSampleRate(), filter1FreqValue);
    filter.setResonance(filter1ResValue);
    
    for (int sample = 0; sample < numSamples; ++sample)
    {
        // Calculate LFO value
        auto lfoValue = lfo.processSample(0.0f) * 0.5f;
        
        // Calculate filter envelope value
        auto filterEnvValue = filterEnv.getNextValue();
        
        // Calculate filter cutoff with envelope and LFO modulation
        auto filterFreq = filter1FreqValue;
        
        // Apply filter envelope modulation
        if (filterEnvAmountValue > 0.0f) {
            filterFreq *= (1.0f + filterEnvAmountValue * filterEnvValue);
        }
        
        // Apply LFO modulation
        filterFreq *= (1.0f + lfoValue);
        filterFreq = juce::jlimit(20.0f, 20000.0f, filterFreq); // Clamp to valid range
        
        // Update filter cutoff frequency
        filter.setCutoffFrequencyHz(filterFreq);
        
        // Get sample from oscillators
        auto osc1Sample = osc1.processSample(0.0f);
        auto osc2Sample = osc2.processSample(0.0f);
        auto subOscSample = subOsc.processSample(0.0f);
        
        // Mix oscillators (simple implementation)
        auto currentSample = (osc1Sample + osc2Sample * 0.5f + subOscSample * 0.25f) * level;
        
        // Apply filter to the mixed signal
        currentSample = filter.processSingleSampleRaw(currentSample);
        
        // Apply filter envelope
        currentSample *= ampEnv.getNextValue();
        
        // Write to output buffer
        for (int channel = 0; channel < outputBuffer.getNumChannels(); ++channel)
            outputBuffer.addSample(channel, startSample + sample, currentSample);
    }
}

void L6Voice::pitchWheelMoved(int newPitchWheelValue)
{
    // Implementation for pitch wheel
}

void L6Voice::controllerMoved(int controllerNumber, int newControllerValue)
{
    // Implementation for MIDI controllers
}