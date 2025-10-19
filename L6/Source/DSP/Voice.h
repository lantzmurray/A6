#pragma once

#include <JuceHeader.h>
#include "Oscillator.h"
#include "Filter.h"
#include "Envelope.h"
#include "LFO.h"

class L6Voice : public juce::SynthesiserVoice
{
public:
    L6Voice();
    
    bool canPlaySound(juce::SynthesiserSound* sound) override;
    void startNote(int midiNoteNumber, float velocity, 
                   juce::SynthesiserSound* sound, int currentPitchWheelPosition) override;
    void stopNote(float velocity, bool allowTailOff) override;
    void pitchWheelMoved(int newPitchWheelValue) override;
    void controllerMoved(int controllerNumber, int newControllerValue) override;
    void renderNextBlock(juce::AudioBuffer<float>& outputBuffer, 
                        int startSample, int numSamples) override;
    
    // Voice management
    void setSampleRate(double sampleRate);
    void updateParameters();
    
private:
    // DSP components
    L6Oscillator osc1;
    L6Oscillator osc2;
    L6Oscillator subOsc;
    L6Filter filterA;
    L6Filter filterB;
    L6Envelope ampEnvelope;
    L6Envelope filterEnvelope;
    L6LFO lfo1;
    L6LFO lfo2;
    
    // Voice state
    float currentNote;
    float velocity;
    bool isActive;
    
    // Pitch bend
    float pitchBend;
    
    // Modulation matrix (simplified)
    struct ModulationSlot
    {
        enum Source { LFO1, LFO2, Velocity, Aftertouch, ModWheel, None };
        enum Destination { Osc1Pitch, Osc2Pitch, FilterCutoff, FilterResonance, LFO1Rate, LFO2Rate, None };
        
        Source source;
        Destination destination;
        float depth;
        bool isEnabled;
    };
    
    static const int numModSlots = 16;
    ModulationSlot modSlots[numModSlots];
    
    // Parameter state (cached from processor)
    struct VoiceParameters
    {
        // Oscillator 1
        L6Oscillator::Waveform osc1Wave;
        float osc1Pitch;
        float osc1PitchFine;
        float osc1PitchOctave;
        float osc1Pw;
        
        // Oscillator 2
        L6Oscillator::Waveform osc2Wave;
        float osc2Pitch;
        float osc2PitchFine;
        float osc2PitchOctave;
        float osc2Pw;
        
        // Mixer
        float oscMix;
        bool oscSync;
        bool ringMod;
        float subLevel;
        float noiseLevel;
        
        // Filter A
        L6Filter::FilterType filterAType;
        float filterACutoff;
        float filterAResonance;
        float filterAKeytrack;
        
        // Filter B
        L6Filter::FilterType filterBType;
        float filterBCutoff;
        float filterBResonance;
        float filterBKeytrack;
        
        // Routing
        float prefiltRouteAB;
        bool filterSeries;
        float filterSeriesMix;
        
        // Envelopes
        float ampEnvAttack;
        float ampEnvDecay;
        float ampEnvSustain;
        float ampEnvRelease;
        L6Envelope::CurveType ampEnvCurve;
        
        float filterEnvAttack;
        float filterEnvDecay;
        float filterEnvSustain;
        float filterEnvRelease;
        float filterEnvAmount;
        L6Envelope::CurveType filterEnvCurve;
        
        // LFOs
        L6LFO::Waveform lfo1Wave;
        float lfo1Rate;
        L6LFO::SyncMode lfo1Sync;
        float lfo1Phase;
        bool lfo1KeyReset;
        
        L6LFO::Waveform lfo2Wave;
        float lfo2Rate;
        L6LFO::SyncMode lfo2Sync;
        float lfo2Phase;
        bool lfo2KeyReset;
        
        // Voice
        float glideMs;
        int unisonCount;
        float unisonDetune;
        float stereoSpread;
        
        // Output
        float gainDb;
    };
    
    VoiceParameters params;
    
    // Internal processing
    float calculateModulation(ModulationSlot::Source source, float samplePos);
    void applyModulation();
    float calculatePitchForNote(float note, float fine, float octave);
    bool isFilterSeries() const { return params.filterSeries; }
};