#pragma once

#include <JuceHeader.h>
#include "../LookAndFeel/L6LookAndFeel.h"
#include "../../Presets/PresetManager.h"

class L6EditWindow : public juce::Component,
                     public juce::Button::Listener,
                     public juce::Slider::Listener,
                     public juce::ComboBox::Listener,
                     public juce::TabbedButtonBar::Listener
{
public:
    class Listener
    {
    public:
        virtual ~Listener() {}
        virtual void parameterChanged(const juce::String& paramId, float value) = 0;
        virtual void presetChanged(const L6PresetManager::Preset& preset) = 0;
    };
    
    L6EditWindow(L6PresetManager& presetManager);
    ~L6EditWindow() override;
    
    void paint(juce::Graphics& g) override;
    void resized() override;
    
    // Component updates
    void updateFromPreset(const L6PresetManager::Preset& preset);
    void updateParameter(const juce::String& paramId, float value);
    
    // Listener management
    void addListener(Listener* listener);
    void removeListener(Listener* listener);
    
    // Tab selection
    void selectTab(int tabIndex);
    
private:
    // UI Layout
    std::unique_ptr<juce::TabbedComponent> tabbedComponent;
    
    // Oscillator Tab
    std::unique_ptr<juce::Component> oscTab;
    std::unique_ptr<juce::ComboBox> osc1WaveSelect;
    std::unique_ptr<juce::Slider> osc1Pitch;
    std::unique_ptr<juce::Slider> osc1Fine;
    std::unique_ptr<juce::Slider> osc1PulseWidth;
    std::unique_ptr<juce::ComboBox> osc2WaveSelect;
    std::unique_ptr<juce::Slider> osc2Pitch;
    std::unique_ptr<juce::Slider> osc2Fine;
    std::unique_ptr<juce::Slider> osc2PulseWidth;
    std::unique_ptr<juce::ToggleButton> oscSync;
    
    // Mixer Tab
    std::unique_ptr<juce::Component> mixerTab;
    std::unique_ptr<juce::Slider> osc1Level;
    std::unique_ptr<juce::Slider> osc2Level;
    std::unique_ptr<juce::Slider> subLevel;
    std::unique_ptr<juce::Slider> noiseLevel;
    std::unique_ptr<juce::Slider> oscMix;
    std::unique_ptr<juce::ToggleButton> ringMod;
    
    // Filter Tab
    std::unique_ptr<juce::Component> filterTab;
    std::unique_ptr<juce::ComboBox> filter1Type;
    std::unique_ptr<juce::Slider> filter1Cutoff;
    std::unique_ptr<juce::Slider> filter1Resonance;
    std::unique_ptr<juce::Slider> filter1Keytrack;
    std::unique_ptr<juce::Slider> filter1EnvAmount;
    std::unique_ptr<juce::ComboBox> filter2Type;
    std::unique_ptr<juce::Slider> filter2Cutoff;
    std::unique_ptr<juce::Slider> filter2Resonance;
    std::unique_ptr<juce::Slider> filter2Keytrack;
    std::unique_ptr<juce::Slider> filter2EnvAmount;
    std::unique_ptr<juce::ComboBox> filterRouting;
    std::unique_ptr<juce::Slider> filterSeriesMix;
    
    // Envelope Tab
    std::unique_ptr<juce::Component> envTab;
    std::unique_ptr<juce::Slider> ampAttack;
    std::unique_ptr<juce::Slider> ampDecay;
    std::unique_ptr<juce::Slider> ampSustain;
    std::unique_ptr<juce::Slider> ampRelease;
    std::unique_ptr<juce::ComboBox> ampCurve;
    std::unique_ptr<juce::Slider> filterAttack;
    std::unique_ptr<juce::Slider> filterDecay;
    std::unique_ptr<juce::Slider> filterSustain;
    std::unique_ptr<juce::Slider> filterRelease;
    std::unique_ptr<juce::ComboBox> filterCurve;
    std::unique_ptr<juce::Slider> filterEnvAmount;
    
    // LFO Tab
    std::unique_ptr<juce::Component> lfoTab;
    std::unique_ptr<juce::ComboBox> lfo1Wave;
    std::unique_ptr<juce::Slider> lfo1Rate;
    std::unique_ptr<juce::ComboBox> lfo1Sync;
    std::unique_ptr<juce::Slider> lfo1Phase;
    std::unique_ptr<juce::ToggleButton> lfo1KeyReset;
    std::unique_ptr<juce::ComboBox> lfo2Wave;
    std::unique_ptr<juce::Slider> lfo2Rate;
    std::unique_ptr<juce::ComboBox> lfo2Sync;
    std::unique_ptr<juce::Slider> lfo2Phase;
    std::unique_ptr<juce::ToggleButton> lfo2KeyReset;
    
    // Modulation Tab
    std::unique_ptr<juce::Component> modTab;
    std::unique_ptr<juce::TableListBox> modMatrix;
    
    // Effects Tab
    std::unique_ptr<juce::Component> fxTab;
    std::unique_ptr<juce::ComboBox> fxType;
    std::unique_ptr<juce::Slider> fxMix;
    std::unique_ptr<juce::Slider> fxSend;
    
    // Voice Tab
    std::unique_ptr<juce::Component> voiceTab;
    std::unique_ptr<juce::Slider> glide;
    std::unique_ptr<juce::Slider> unisonCount;
    std::unique_ptr<juce::Slider> unisonDetune;
    std::unique_ptr<juce::Slider> stereoSpread;
    
    // Output Tab
    std::unique_ptr<juce::Component> outputTab;
    std::unique_ptr<juce::Slider> outputGain;
    std::unique_ptr<juce::Label> presetName;
    
    // Look and feel
    std::unique_ptr<L6LookAndFeel> lookAndFeel;
    
    // Data
    L6PresetManager& presetManager;
    juce::Array<Listener*> listeners;
    L6PresetManager::Preset currentPreset;
    
    // UI Setup
    void setupLookAndFeel();
    void setupOscillatorTab();
    void setupMixerTab();
    void setupFilterTab();
    void setupEnvelopeTab();
    void setupLFOTab();
    void setupModulationTab();
    void setupEffectsTab();
    void setupVoiceTab();
    void setupOutputTab();
    
    // Helper methods
    void attachComponents();
    void detachComponents();
    void createTab(juce::String name, std::unique_ptr<juce::Component>& component);
    
    // Component callbacks
    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;
    void comboBoxChanged(juce::ComboBox* comboBox) override;
    void tabBarClicked(int newTabIndex) override;
    
    // Parameter handling
    void updateParameterFromUI(juce::String paramId, float value);
    float getParameterValue(const juce::String& paramId) const;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(L6EditWindow)
};