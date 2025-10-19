/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "GUI/Components/EditWindow.h"
#include "GUI/Components/PresetBrowser.h"
#include "GUI/LookAndFeel/L6LookAndFeel.h"

//==============================================================================
L6NovaAudioProcessorEditor::L6NovaAudioProcessorEditor (L6NovaAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Set up the look and feel
    lookAndFeel = std::make_unique<L6LookAndFeel>();
    setLookAndFeel(lookAndFeel.get());
    
    // Create main components
    presetBrowser = std::make_unique<L6PresetBrowser>(audioProcessor.getPresetManager());
    editWindow = std::make_unique<L6EditWindow>(audioProcessor.getPresetManager());
    
    // Add components to the editor
    addAndMakeVisible(*presetBrowser);
    addAndMakeVisible(*editWindow);
    
    // Set up listeners
    presetBrowser->addListener(this);
    editWindow->addListener(this);
    
    // Load default preset
    loadDefaultPreset();
    
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (1200, 800);
    
    // Start the timer for UI updates
    startTimerHz(30);
}

L6NovaAudioProcessorEditor::~L6NovaAudioProcessorEditor()
{
    stopTimer();
    presetBrowser->removeListener(this);
    editWindow->removeListener(this);
    setLookAndFeel(nullptr);
}

//==============================================================================
void L6NovaAudioProcessorEditor::paint (juce::Graphics& g)
{
    // Fill the background with the look and feel background color
    g.fillAll(lookAndFeel->findColour(juce::ResizableWindow::backgroundColourId));
    
    // Draw wood panel background
    lookAndFeel->drawWoodPanel(g, getLocalBounds());
    
    // Draw blue accent border
    lookAndFeel->drawBlueAccent(g, getLocalBounds());
    
    // Draw the title
    g.setColour(lookAndFeel->findColour(juce::Label::textColourId));
    g.setFont(juce::Font(24.0f, juce::Font::bold));
    g.drawText("L6 Nova", getLocalBounds().removeFromTop(40), juce::Justification::centred);
}

void L6NovaAudioProcessorEditor::resized()
{
    // Define margins and spacing
    const int margin = 10;
    const int sectionSpacing = 10;
    
    auto bounds = getLocalBounds().reduced(margin);
    auto topArea = bounds.removeFromTop(40);
    
    // Layout preset browser at the top
    auto browserArea = bounds.removeFromTop(150);
    presetBrowser->setBounds(browserArea);
    
    // Layout edit window in the remaining space
    editWindow->setBounds(bounds.reduced(sectionSpacing));
}

void L6NovaAudioProcessorEditor::timerCallback()
{
    // Update any dynamic UI elements here
    repaint();
}

// PresetBrowser::Listener implementation
void L6NovaAudioProcessorEditor::presetSelected(const L6PresetManager::Preset& preset)
{
    // Load the selected preset
    loadPreset(preset);
    
    // Update the edit window
    editWindow->updateFromPreset(preset);
    
    // Update the processor parameters
    updateProcessorFromPreset(preset);
}

void L6NovaAudioProcessorEditor::presetSaveRequested(const juce::String& name)
{
    // Save current state as a preset
    L6PresetManager::Preset newPreset;
    newPreset.name = name;
    
    // Get current parameters from processor
    saveCurrentStateToPreset(newPreset);
    
    // Save to preset manager
    audioProcessor.getPresetManager().savePreset(newPreset);
    
    // Refresh preset browser
    presetBrowser->refreshPresets();
}

void L6NovaAudioProcessorEditor::presetDeleteRequested(const juce::String& name)
{
    // Delete preset from preset manager
    audioProcessor.getPresetManager().deletePreset(name);
    
    // Refresh preset browser
    presetBrowser->refreshPresets();
}

// EditWindow::Listener implementation
void L6NovaAudioProcessorEditor::parameterChanged(const juce::String& paramId, float value)
{
    // Update processor parameter
    if (audioProcessor.parameters.getParameter(paramId) != nullptr)
    {
        audioProcessor.parameters.getParameter(paramId)->setValueNotifyingHost(
            audioProcessor.parameters.getParameter(paramId)->convertTo0to1(value));
    }
    
    // Update preset browser if current preset has been modified
    presetBrowser->setCurrentPresetModified(true);
}

void L6NovaAudioProcessorEditor::presetChanged(const L6PresetManager::Preset& preset)
{
    // Handle preset change from edit window
    loadPreset(preset);
    updateProcessorFromPreset(preset);
    presetBrowser->setCurrentPreset(preset);
}

void L6NovaAudioProcessorEditor::loadDefaultPreset()
{
    // Try to load "Blue Static" as the default preset
    if (audioProcessor.getPresetManager().loadPreset("Blue Static"))
    {
        auto preset = audioProcessor.getPresetManager().getCurrentPreset();
        editWindow->updateFromPreset(preset);
        presetBrowser->setCurrentPreset(preset);
    }
    else
    {
        // If default preset not found, create an init preset
        L6PresetManager::Preset initPreset;
        initPreset.name = "Init";
        
        // Set default parameters
        initPreset.parameters.setProperty("osc1Wave", 1.0f); // Saw
        initPreset.parameters.setProperty("osc1Pitch", 0.0f);
        initPreset.parameters.setProperty("osc1Fine", 0.0f);
        initPreset.parameters.setProperty("osc1Pw", 0.5f);
        
        initPreset.parameters.setProperty("osc2Wave", 1.0f); // Saw
        initPreset.parameters.setProperty("osc2Pitch", 0.0f);
        initPreset.parameters.setProperty("osc2Fine", 0.0f);
        initPreset.parameters.setProperty("osc2Pw", 0.5f);
        
        initPreset.parameters.setProperty("filter1Type", 1.0f); // LP24
        initPreset.parameters.setProperty("filter1Freq", 800.0f);
        initPreset.parameters.setProperty("filter1Res", 0.3f);
        initPreset.parameters.setProperty("filter1Keytrack", 0.5f);
        initPreset.parameters.setProperty("filter1EnvAmount", 0.3f);
        
        initPreset.parameters.setProperty("filter2Type", 3.0f); // BP12
        initPreset.parameters.setProperty("filter2Freq", 2000.0f);
        initPreset.parameters.setProperty("filter2Res", 0.2f);
        initPreset.parameters.setProperty("filter2Keytrack", 0.5f);
        initPreset.parameters.setProperty("filter2EnvAmount", 0.4f);
        
        initPreset.parameters.setProperty("ampEnvAttack", 50.0f);
        initPreset.parameters.setProperty("ampEnvDecay", 200.0f);
        initPreset.parameters.setProperty("ampEnvSustain", 0.7f);
        initPreset.parameters.setProperty("ampEnvRelease", 800.0f);
        
        initPreset.parameters.setProperty("filterEnvAttack", 100.0f);
        initPreset.parameters.setProperty("filterEnvDecay", 300.0f);
        initPreset.parameters.setProperty("filterEnvSustain", 0.5f);
        initPreset.parameters.setProperty("filterEnvRelease", 500.0f);
        initPreset.parameters.setProperty("filterEnvAmount", 0.4f);
        
        initPreset.parameters.setProperty("lfo1Shape", 1.0f); // Sine
        initPreset.parameters.setProperty("lfo1Rate", 0.3f);
        initPreset.parameters.setProperty("lfo1Sync", 0.0f); // Off
        initPreset.parameters.setProperty("lfo1Phase", 0.0f);
        
        initPreset.parameters.setProperty("lfo2Shape", 3.0f); // Triangle
        initPreset.parameters.setProperty("lfo2Rate", 2.1f);
        initPreset.parameters.setProperty("lfo2Sync", 0.0f); // Off
        initPreset.parameters.setProperty("lfo2Phase", 45.0f);
        
        initPreset.parameters.setProperty("voiceGlide", 0.0f);
        initPreset.parameters.setProperty("voiceUnisonCount", 1.0f);
        initPreset.parameters.setProperty("voiceUnisonDetune", 0.2f);
        initPreset.parameters.setProperty("voiceStereoSpread", 0.3f);
        
        initPreset.parameters.setProperty("outGain", -6.0f);
        
        // Load the init preset
        audioProcessor.getPresetManager().setCurrentPreset(initPreset);
        editWindow->updateFromPreset(initPreset);
        presetBrowser->setCurrentPreset(initPreset);
        
        // Update processor parameters
        updateProcessorFromPreset(initPreset);
    }
}

void L6NovaAudioProcessorEditor::loadPreset(const L6PresetManager::Preset& preset)
{
    // Set the current preset in the preset manager
    audioProcessor.getPresetManager().setCurrentPreset(preset);
    
    // Update processor parameters
    updateProcessorFromPreset(preset);
}

void L6NovaAudioProcessorEditor::updateProcessorFromPreset(const L6PresetManager::Preset& preset)
{
    // Update all processor parameters from preset
    for (auto& param : preset.parameters)
    {
        auto* processorParam = audioProcessor.parameters.getParameter(param.name.toString());
        if (processorParam != nullptr)
        {
            processorParam->setValueNotifyingHost(
                processorParam->convertTo0to1(static_cast<float>(param.value)));
        }
    }
}

void L6NovaAudioProcessorEditor::saveCurrentStateToPreset(L6PresetManager::Preset& preset)
{
    // Save current processor parameters to preset
    auto& params = preset.parameters;
    
    for (auto* param : audioProcessor.parameters.getParameters())
    {
        auto* p = dynamic_cast<juce::AudioParameterFloat*>(param);
        if (p != nullptr)
        {
            params.setProperty(p->paramID, p->get());
        }
    }
}