#pragma once

#include <JuceHeader.h>

// Forward declarations
class L6PresetManager;
class L6LibraryImporter;

//==============================================================================
class L6Sound : public juce::SynthesiserSound
{
public:
    bool appliesToNote (int midiNoteNumber) override;
    bool appliesToChannel (int midiChannel) override;
};

//==============================================================================
class L6Voice : public juce::SynthesiserVoice
{
public:
    L6Voice();
    
    bool canPlaySound (juce::SynthesiserSound* sound) override;
    void startNote (int midiNoteNumber, float velocity,
                    juce::SynthesiserSound* sound, int currentPitchWheelPosition) override;
    void stopNote (float velocity, bool allowTailOff) override;
    void pitchWheelMoved (int newPitchWheelValue) override;
    void controllerMoved (int controllerNumber, int newControllerValue) override;
    void renderNextBlock (juce::AudioBuffer<float>& outputBuffer, int startSample, int numSamples) override;
    void renderNextBlock (juce::AudioBuffer<double>& outputBuffer, int startSample, int numSamples) override;

private:
    // Oscillators
    juce::dsp::Oscillator<float> osc1;
    juce::dsp::Oscillator<float> osc2;
    juce::dsp::Oscillator<float> subOsc;
    
    // LFO
    juce::dsp::Oscillator<float> lfo;
    
    // Envelopes
    juce::ADSR ampEnv;
    juce::ADSR filterEnv;
    
    // Filter
    juce::dsp::StateVariableFilter::Filter<float> filter;
    
    // Random number generator for noise
    juce::Random random;
    
    // Current note level
    float level;
};

//==============================================================================
class L6NovaAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    L6NovaAudioProcessor();
    ~L6NovaAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==============================================================================
    bool hasEditor() const override;
    juce::AudioProcessorEditor* createEditor() override;
    
    //==============================================================================
    // Preset management
    L6PresetManager& getPresetManager() { return *presetManager; }

private:
    // Preset management
    std::unique_ptr<L6PresetManager> presetManager;
    void initializeDefaultPresets();
    void loadDefaultPresets();
    
    // Synthesizer
    juce::Synthesiser synth;
    
    // Filters
    juce::dsp::StateVariableFilter::Filter<float> filter[2];
    
    // Parameters
    juce::AudioParameterFloat* masterVolume;
    juce::AudioParameterFloat* filter1Freq;
    juce::AudioParameterFloat* filter1Res;
    juce::AudioParameterChoice* filter1Type;
    juce::AudioParameterFloat* filter2Freq;
    juce::AudioParameterFloat* filter2Res;
    juce::AudioParameterChoice* filter2Type;
    juce::AudioParameterChoice* filterRouting;
    juce::AudioParameterFloat* filterSeriesMix;
    
    // Oscillator parameters
    juce::AudioParameterFloat* osc1Pitch;
    juce::AudioParameterFloat* osc1PitchFine;
    juce::AudioParameterFloat* osc1PitchOctave;
    juce::AudioParameterFloat* osc1Pw;
    juce::AudioParameterChoice* osc1Wave;
    
    juce::AudioParameterFloat* osc2Pitch;
    juce::AudioParameterFloat* osc2PitchFine;
    juce::AudioParameterFloat* osc2PitchOctave;
    juce::AudioParameterFloat* osc2Pw;
    juce::AudioParameterChoice* osc2Wave;
    
    juce::AudioParameterFloat* oscMix;
    juce::AudioParameterBool* oscSync;
    juce::AudioParameterFloat* oscRingMod;
    
    // Amp envelope parameters
    juce::AudioParameterFloat* ampEnvAttack;
    juce::AudioParameterFloat* ampEnvDecay;
    juce::AudioParameterFloat* ampEnvSustain;
    juce::AudioParameterFloat* ampEnvRelease;
    
    // Filter envelope parameters
    juce::AudioParameterFloat* filterEnvAttack;
    juce::AudioParameterFloat* filterEnvDecay;
    juce::AudioParameterFloat* filterEnvSustain;
    juce::AudioParameterFloat* filterEnvRelease;
    juce::AudioParameterFloat* filterEnvAmount;
    
    // LFO parameters
    juce::AudioParameterChoice* lfo1Shape;
    juce::AudioParameterFloat* lfo1Rate;
    juce::AudioParameterChoice* lfo1Sync;
    juce::AudioParameterFloat* lfo1Phase;
    juce::AudioParameterChoice* lfo2Shape;
    juce::AudioParameterFloat* lfo2Rate;
    juce::AudioParameterChoice* lfo2Sync;
    juce::AudioParameterFloat* lfo2Phase;
    
    // Voice parameters
    juce::AudioParameterFloat* voiceGlide;
    juce::AudioParameterFloat* voiceUnisonCount;
    juce::AudioParameterFloat* voiceUnisonDetune;
    juce::AudioParameterFloat* voiceStereoSpread;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (L6NovaAudioProcessor)
};

// This creates a new instance of the plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();