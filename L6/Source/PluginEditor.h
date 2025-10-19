/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

// Forward declarations
class L6LookAndFeel;
class L6PresetBrowser;
class L6EditWindow;

//==============================================================================
/**
 */
class L6NovaAudioProcessorEditor  : public juce::AudioProcessorEditor,
                                   private juce::Timer,
                                   public L6PresetBrowser::Listener,
                                   public L6EditWindow::Listener
{
public:
    L6NovaAudioProcessorEditor (L6NovaAudioProcessor&);
    ~L6NovaAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    L6NovaAudioProcessor& audioProcessor;
    
    // Main GUI components
    std::unique_ptr<L6LookAndFeel> lookAndFeel;
    std::unique_ptr<L6PresetBrowser> presetBrowser;
    std::unique_ptr<L6EditWindow> editWindow;
    
    // Timer callback for updating the UI
    void timerCallback() override;
    
    // Preset management methods
    void loadDefaultPreset();
    void loadPreset(const L6PresetManager::Preset& preset);
    void updateProcessorFromPreset(const L6PresetManager::Preset& preset);
    void saveCurrentStateToPreset(L6PresetManager::Preset& preset);
    
    // L6PresetBrowser::Listener implementation
    void presetSelected(const L6PresetManager::Preset& preset) override;
    void presetSaveRequested(const juce::String& name) override;
    void presetDeleteRequested(const juce::String& name) override;
    
    // L6EditWindow::Listener implementation
    void parameterChanged(const juce::String& paramId, float value) override;
    void presetChanged(const L6PresetManager::Preset& preset) override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (L6NovaAudioProcessorEditor)
};