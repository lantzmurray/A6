#include "EditWindow.h"
#include "../LookAndFeel/L6LookAndFeel.h"

L6EditWindow::L6EditWindow(L6PresetManager& pm)
    : presetManager(pm)
{
    setupLookAndFeel();
    
    // Create tabbed component
    tabbedComponent = std::make_unique<juce::TabbedComponent>(juce::TabbedButtonBar::TabsAtTop);
    addAndMakeVisible(*tabbedComponent);
    
    // Setup all tabs
    setupOscillatorTab();
    setupMixerTab();
    setupFilterTab();
    setupEnvelopeTab();
    setupLFOTab();
    setupModulationTab();
    setupEffectsTab();
    setupVoiceTab();
    setupOutputTab();
    
    // Set initial tab
    tabbedComponent->setCurrentTabIndex(0);
    
    setSize(900, 600);
}

L6EditWindow::~L6EditWindow()
{
    detachComponents();
}

void L6EditWindow::paint(juce::Graphics& g)
{
    g.fillAll(lookAndFeel->findColour(juce::ResizableWindow::backgroundColourId));
    
    // Draw wood panel background
    lookAndFeel->drawWoodPanel(g, getLocalBounds());
    
    // Draw blue accent border
    lookAndFeel->drawBlueAccent(g, getLocalBounds());
}

void L6EditWindow::resized()
{
    auto bounds = getLocalBounds().reduced(10);
    tabbedComponent->setBounds(bounds);
}

void L6EditWindow::updateFromPreset(const L6PresetManager::Preset& preset)
{
    currentPreset = preset;
    
    // Update all UI components with preset values
    // This would be implemented to read from preset.parameters and update UI
}

void L6EditWindow::updateParameter(const juce::String& paramId, float value)
{
    // Update specific UI component based on parameter ID
    // This would be implemented to find the relevant UI component and update it
}

void L6EditWindow::addListener(Listener* listener)
{
    listeners.addIfNotAlreadyThere(listener);
}

void L6EditWindow::removeListener(Listener* listener)
{
    listeners.removeAllInstancesOf(listener);
}

void L6EditWindow::selectTab(int tabIndex)
{
    if (tabbedComponent && tabIndex >= 0 && tabIndex < tabbedComponent->getNumTabs())
    {
        tabbedComponent->setCurrentTabIndex(tabIndex);
    }
}

void L6EditWindow::setupLookAndFeel()
{
    lookAndFeel = std::make_unique<L6LookAndFeel>();
    setLookAndFeel(lookAndFeel.get());
}

void L6EditWindow::setupOscillatorTab()
{
    oscTab = std::make_unique<juce::Component>();
    
    // Oscillator 1 controls
    osc1WaveSelect = lookAndFeel->createComboBox("osc1Wave");
    osc1WaveSelect->addItem("Saw", 1);
    osc1WaveSelect->addItem("Square", 2);
    osc1WaveSelect->addItem("Sine", 3);
    osc1WaveSelect->addItem("Triangle", 4);
    osc1WaveSelect->addItem("Noise", 5);
    osc1WaveSelect->setSelectedId(1);
    osc1WaveSelect->addListener(this);
    
    osc1Pitch = lookAndFeel->createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow);
    osc1Pitch->setRange(-60.0, 60.0, 1.0);
    osc1Pitch->setValue(0.0);
    osc1Pitch->setTextBoxIsEditable(true);
    osc1Pitch->addListener(this);
    
    osc1Fine = lookAndFeel->createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow);
    osc1Fine->setRange(-100.0, 100.0, 0.1);
    osc1Fine->setValue(0.0);
    osc1Fine->setTextBoxIsEditable(true);
    osc1Fine->addListener(this);
    
    osc1PulseWidth = lookAndFeel->createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow);
    osc1PulseWidth->setRange(0.05, 0.95, 0.01);
    osc1PulseWidth->setValue(0.5);
    osc1PulseWidth->setTextBoxIsEditable(true);
    osc1PulseWidth->addListener(this);
    
    // Oscillator 2 controls
    osc2WaveSelect = lookAndFeel->createComboBox("osc2Wave");
    osc2WaveSelect->addItem("Saw", 1);
    osc2WaveSelect->addItem("Square", 2);
    osc2WaveSelect->addItem("Sine", 3);
    osc2WaveSelect->addItem("Triangle", 4);
    osc2WaveSelect->addItem("Noise", 5);
    osc2WaveSelect->setSelectedId(1);
    osc2WaveSelect->addListener(this);
    
    osc2Pitch = lookAndFeel->createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow);
    osc2Pitch->setRange(-60.0, 60.0, 1.0);
    osc2Pitch->setValue(0.0);
    osc2Pitch->setTextBoxIsEditable(true);
    osc2Pitch->addListener(this);
    
    osc2Fine = lookAndFeel->createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow);
    osc2Fine->setRange(-100.0, 100.0, 0.1);
    osc2Fine->setValue(0.0);
    osc2Fine->setTextBoxIsEditable(true);
    osc2Fine->addListener(this);
    
    osc2PulseWidth = lookAndFeel->createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow);
    osc2PulseWidth->setRange(0.05, 0.95, 0.01);
    osc2PulseWidth->setValue(0.5);
    osc2PulseWidth->setTextBoxIsEditable(true);
    osc2PulseWidth->addListener(this);
    
    // Sync control
    oscSync = lookAndFeel->createToggleButton("Sync");
    oscSync->addListener(this);
    
    // Add components to oscillator tab
    oscTab->addAndMakeVisible(*osc1WaveSelect);
    oscTab->addAndMakeVisible(*osc1Pitch);
    oscTab->addAndMakeVisible(*osc1Fine);
    oscTab->addAndMakeVisible(*osc1PulseWidth);
    oscTab->addAndMakeVisible(*osc2WaveSelect);
    oscTab->addAndMakeVisible(*osc2Pitch);
    oscTab->addAndMakeVisible(*osc2Fine);
    oscTab->addAndMakeVisible(*osc2PulseWidth);
    oscTab->addAndMakeVisible(*oscSync);
    
    // Layout oscillator tab
    oscTab->setBounds(0, 0, 900, 600);
    int x = 20;
    int y = 20;
    int width = 200;
    int height = 30;
    int spacing = 40;
    
    // Oscillator 1
    osc1WaveSelect->setBounds(x, y, width, height);
    y += spacing;
    osc1Pitch->setBounds(x, y, width, height);
    y += spacing;
    osc1Fine->setBounds(x, y, width, height);
    y += spacing;
    osc1PulseWidth->setBounds(x, y, width, height);
    y += spacing + 20;
    
    // Oscillator 2
    osc2WaveSelect->setBounds(x, y, width, height);
    y += spacing;
    osc2Pitch->setBounds(x, y, width, height);
    y += spacing;
    osc2Fine->setBounds(x, y, width, height);
    y += spacing;
    osc2PulseWidth->setBounds(x, y, width, height);
    y += spacing + 20;
    
    // Sync
    oscSync->setBounds(x, y, width, height);
    
    // Add tab to tabbed component
    tabbedComponent->addTab("Oscillators", juce::Colours::transparent, oscTab.get(), false);
}

void L6EditWindow::setupMixerTab()
{
    mixerTab = std::make_unique<juce::Component>();
    
    // Create mixer controls
    osc1Level = lookAndFeel->createSlider(juce::Slider::LinearVertical, juce::Slider::TextBoxBelow);
    osc1Level->setRange(-144.0, 12.0, 0.1);
    osc1Level->setValue(0.0);
    osc1Level->setTextBoxIsEditable(true);
    osc1Level->addListener(this);
    
    osc2Level = lookAndFeel->createSlider(juce::Slider::LinearVertical, juce::Slider::TextBoxBelow);
    osc2Level->setRange(-144.0, 12.0, 0.1);
    osc2Level->setValue(0.0);
    osc2Level->setTextBoxIsEditable(true);
    osc2Level->addListener(this);
    
    subLevel = lookAndFeel->createSlider(juce::Slider::LinearVertical, juce::Slider::TextBoxBelow);
    subLevel->setRange(-144.0, 12.0, 0.1);
    subLevel->setValue(-144.0);
    subLevel->setTextBoxIsEditable(true);
    subLevel->addListener(this);
    
    noiseLevel = lookAndFeel->createSlider(juce::Slider::LinearVertical, juce::Slider::TextBoxBelow);
    noiseLevel->setRange(-144.0, 12.0, 0.1);
    noiseLevel->setValue(-60.0);
    noiseLevel->setTextBoxIsEditable(true);
    noiseLevel->addListener(this);
    
    oscMix = lookLookAndFeel->createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow);
    oscMix->setRange(0.0, 1.0, 0.01);
    oscMix->setValue(0.5);
    oscMix->setTextBoxIsEditable(true);
    oscMix->addListener(this);
    
    ringMod = lookAndFeel->createToggleButton("Ring Mod");
    ringMod->addListener(this);
    
    // Add components to mixer tab
    mixerTab->addAndMakeVisible(*osc1Level);
    mixerTab->addAndMakeVisible(*osc2Level);
    mixerTab->addAndMakeVisible(*subLevel);
    mixerTab->addAndMakeVisible(*noiseLevel);
    mixerTab->addAndMakeVisible(*oscMix);
    mixerTab->addAndMakeVisible(*ringMod);
    
    // Layout mixer tab
    mixerTab->setBounds(0, 0, 900, 600);
    int sliderWidth = 60;
    int sliderHeight = 200;
    int x = 50;
    int y = 50;
    int spacing = 80;
    
    osc1Level->setBounds(x, y, sliderWidth, sliderHeight);
    x += spacing;
    osc2Level->setBounds(x, y, sliderWidth, sliderHeight);
    x += spacing;
    subLevel->setBounds(x, y, sliderWidth, sliderHeight);
    x += spacing;
    noiseLevel->setBounds(x, y, sliderWidth, sliderHeight);
    
    // OSC mix and ring mod
    oscMix->setBounds(50, y + sliderHeight + 50, 300, 30);
    ringMod->setBounds(50, y + sliderHeight + 100, 100, 30);
    
    // Add tab to tabbed component
    tabbedComponent->addTab("Mixer", juce::Colours::transparent, mixerTab.get(), false);
}

void L6EditWindow::setupFilterTab()
{
    filterTab = std::make_unique<juce::Component>();
    
    // Filter 1 controls
    filter1Type = lookAndFeel->createComboBox("filter1Type");
    filter1Type->addItem("LP24", 1);
    filter1Type->addItem("HP24", 2);
    filter1Type->addItem("BP12", 3);
    filter1Type->addItem("Notch", 4);
    filter1Type->addItem("Multimode", 5);
    filter1Type->setSelectedId(1);
    filter1Type->addListener(this);
    
    filter1Cutoff = lookAndFeel->createSlider(juce::Slider::Rotary, juce::Slider::TextBoxBelow);
    filter1Cutoff->setRange(20.0, 20000.0, 1.0);
    filter1Cutoff->setValue(800.0);
    filter1Cutoff->setTextBoxIsEditable(true);
    filter1Cutoff->addListener(this);
    
    filter1Resonance = lookAndFeel->createSlider(juce::Slider::Rotary, juce::Slider::TextBoxBelow);
    filter1Resonance->setRange(0.0, 0.99, 0.01);
    filter1Resonance->setValue(0.3);
    filter1Resonance->setTextBoxIsEditable(true);
    filter1Resonance->addListener(this);
    
    filter1Keytrack = lookAndFeel->createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow);
    filter1Keytrack->setRange(0.0, 1.0, 0.01);
    filter1Keytrack->setValue(0.5);
    filter1Keytrack->setTextBoxIsEditable(true);
    filter1Keytrack->addListener(this);
    
    filter1EnvAmount = lookAndFeel->createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow);
    filter1EnvAmount->setRange(-1.0, 1.0, 0.01);
    filter1EnvAmount->setValue(0.3);
    filter1EnvAmount->setTextBoxIsEditable(true);
    filter1EnvAmount->addListener(this);
    
    // Filter 2 controls
    filter2Type = lookAndFeel->createComboBox("filter2Type");
    filter2Type->addItem("LP24", 1);
    filter2Type->addItem("HP24", 2);
    filter2Type->addItem("BP12", 3);
    filter2Type->addItem("Notch", 4);
    filter2Type->addItem("Multimode", 5);
    filter2Type->setSelectedId(1);
    filter2Type->addListener(this);
    
    filter2Cutoff = lookAndFeel->createSlider(juce::Slider::Rotary, juce::Slider::TextBoxBelow);
    filter2Cutoff->setRange(20.0, 20000.0, 1.0);
    filter2Cutoff->setValue(2000.0);
    filter2Cutoff->setTextBoxIsEditable(true);
    filter2Cutoff->addListener(this);
    
    filter2Resonance = lookLookAndFeel->createSlider(juce::Slider::Rotary, juce::Slider::TextBoxBelow);
    filter2Resonance->setRange(0.0, 0.99, 0.01);
    filter2Resonance->setValue(0.2);
    filter2Resonance->setTextBoxIsEditable(true);
    filter2Resonance->addListener(this);
    
    filter2Keytrack = lookAndFeel->createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow);
    filter2Keytrack->setRange(0.0, 1.0, 0.01);
    filter2Keytrack->setValue(0.5);
    filter2Keytrack->setTextBoxIsEditable(true);
    filter2Keytrack->addListener(this);
    
    filter2EnvAmount = lookLookAndFeel->createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow);
    filter2EnvAmount->setRange(-1.0, 1.0, 0.01);
    filter2EnvAmount->setValue(0.4);
    filter2EnvAmount->setTextBoxIsEditable(true);
    filter2EnvAmount->addListener(this);
    
    // Routing controls
    filterRouting = lookLookAndFeel->createComboBox("filterRouting");
    filterRouting->addItem("Parallel", 1);
    filterRouting->addItem("Series", 2);
    filterRouting->setSelectedId(1);
    filterRouting->addListener(this);
    
    filterSeriesMix = lookAndFeel->createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow);
    filterSeriesMix->setRange(0.0, 1.0, 0.01);
    filterSeriesMix->setValue(0.5);
    filterSeriesMix->setTextBoxIsEditable(true);
    filterSeriesMix->addListener(this);
    
    // Add components to filter tab
    filterTab->addAndMakeVisible(*filter1Type);
    filterTab->addAndMakeVisible(*filter1Cutoff);
    filterTab->addAndMakeVisible(*filter1Resonance);
    filterTab->addAndMakeVisible(*filter1Keytrack);
    filterTab->addAndMakeVisible(*filter1EnvAmount);
    filterTab->addAndMakeVisible(*filter2Type);
    filterTab->addAndMakeVisible(*filter2Cutoff);
    filterTab->addAndMakeVisible(*filter2Resonance);
    filterTab->addAndMakeVisible(*filter2Keytrack);
    filterTab->addAndMakeVisible(*filter2EnvAmount);
    filterTab->addAndMakeVisible(*filterRouting);
    filterTab->addAndMakeVisible(*filterSeriesMix);
    
    // Layout filter tab
    filterTab->setBounds(0, 0, 900, 600);
    int x = 20;
    int y = 20;
    int knobSize = 60;
    int spacing = 20;
    
    // Filter 1
    filter1Type->setBounds(x, y, 120, 25);
    y += 30;
    filter1Cutoff->setBounds(x, y, knobSize, knobSize);
    x += knobSize + spacing;
    filter1Resonance->setBounds(x, y, knobSize, knobSize);
    x += knobSize + spacing;
    filter1Keytrack->setBounds(x, y, knobSize, knobSize);
    x += knobSize + spacing;
    filter1EnvAmount->setBounds(x, y, knobSize, knobSize);
    
    // Filter 2
    x = 20;
    y += knobSize + spacing + 20;
    filter2Type->setBounds(x, y, 120, 25);
    y += 30;
    filter2Cutoff->setBounds(x, y, knobSize, knobSize);
    x += knobSize + spacing;
    filter2Resonance->setBounds(x, y, knobSize, knobSize);
    x += knobSize + spacing;
    filter2Keytrack->setBounds(x, y, knobSize, knobSize);
    x += knobSize + spacing;
    filter2EnvAmount->setBounds(x, y, knobSize, knobSize);
    
    // Routing
    x = 20;
    y += knobSize + spacing + 20;
    filterRouting->setBounds(x, y, 120, 25);
    y += 30;
    filterSeriesMix->setBounds(x, y, 200, 25);
    
    // Add tab to tabbed component
    tabbedComponent->addTab("Filters", juce::Colours::transparent, filterTab.get(), false);
}

void L6EditWindow::setupEnvelopeTab()
{
    // Setup envelope tab (implementation similar to above tabs)
    envTab = std::make_unique<juce::Component>();
    
    // Create envelope controls
    // ... (similar to above tabs)
    
    // Add tab to tabbed component
    tabbedComponent->addTab("Envelopes", juce::Colours::transparent, envTab.get(), false);
}

void L6EditWindow::setupLFOTab()
{
    // Setup LFO tab (implementation similar to above tabs)
    lfoTab = std::make_unique<juce::Component>();
    
    // Create LFO controls
    // ... (similar to above tabs)
    
    // Add tab to tabbed component
    tabbedComponent->addTab("LFOs", juce::Colours::transparent, lfoTab.get(), false);
}

void L6EditWindow::setupModulationTab()
{
    // Setup modulation tab
    modTab = std::make_unique<juce::Component>();
    
    // Create modulation matrix table
    // ... (implementation)
    
    // Add tab to tabbed component
    tabbedComponent->addTab("Modulation", juce::Colours::transparent, modTab.get(), false);
}

void L6EditWindow::setupEffectsTab()
{
    // Setup effects tab
    fxTab = std::make_unique<juce::Component>();
    
    // Create effects controls
    // ... (implementation)
    
    // Add tab to tabbed component
    tabbedComponent->addTab("Effects", juce::Colours::transparent, fxTab.get(), false);
}

void L6EditWindow::setupVoiceTab()
{
    // Setup voice tab
    voiceTab = std::make_unique<juce::Component>();
    
    // Create voice controls
    // ... (implementation)
    
    // Add tab to tabbed component
    tabbedComponent->addTab("Voice", juce::Colours::transparent, voiceTab.get(), false);
}

void L6EditWindow::setupOutputTab()
{
    // Setup output tab
    outputTab = std::make_unique<juce::Component>();
    
    // Create output controls
    outputGain = lookAndFeel->createSlider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow);
    outputGain->setRange(-60.0, 12.0, 0.1);
    outputGain->setValue(-6.0);
    outputGain->setTextBoxIsEditable(true);
    outputGain->addListener(this);
    
    presetName = std::make_unique<juce::Label>("presetName", "Init Preset");
    presetName->setFont(lookAndFeel->getLabelFont(*presetName));
    presetName->setColour(juce::Label::textColourId, lookAndFeel->findColour(juce::Label::textColourId));
    
    // Add components to output tab
    outputTab->addAndMakeVisible(*outputGain);
    outputTab->addAndMakeVisible(*presetName);
    
    // Layout output tab
    outputTab->setBounds(0, 0, 900, 600);
    outputGain->setBounds(50, 100, 300, 30);
    presetName->setBounds(50, 50, 300, 30);
    
    // Add tab to tabbed component
    tabbedComponent->addTab("Output", juce::Colours::transparent, outputTab.get(), false);
}

void L6EditWindow::attachComponents()
{
    // Attach listeners and update from current preset
    // ... (implementation)
}

void L6EditWindow::detachComponents()
{
    // Remove all listeners
    // ... (implementation)
}

void L6EditWindow::createTab(juce::String name, std::unique_ptr<juce::Component>& component)
{
    tabbedComponent->addTab(name, juce::Colours::transparent, component.get(), false);
}

void L6EditWindow::buttonClicked(juce::Button* button)
{
    // Handle button clicks
    updateParameterFromUI(button->getName(), button->getToggleState() ? 1.0f : 0.0f);
}

void L6EditWindow::sliderValueChanged(juce::Slider* slider)
{
    // Handle slider value changes
    updateParameterFromUI(slider->getName(), static_cast<float>(slider->getValue()));
}

void L6EditWindow::comboBoxChanged(juce::ComboBox* comboBox)
{
    // Handle combo box changes
    updateParameterFromUI(comboBox->getName(), static_cast<float>(comboBox->getSelectedId()));
}

void L6EditWindow::tabBarClicked(int newTabIndex)
{
    // Handle tab changes
    juce::ignoreUnused(newTabIndex);
}

void L6EditWindow::updateParameterFromUI(juce::String paramId, float value)
{
    // Notify listeners of parameter change
    for (auto* listener : listeners)
    {
        listener->parameterChanged(paramId, value);
    }
    
    // Update current preset (in a real implementation, this would update the actual preset data)
    // currentPreset.parameters.setProperty(paramId, value);
}

float L6EditWindow::getParameterValue(const juce::String& paramId) const
{
    // Get parameter value from current preset
    // return currentPreset.parameters.getProperty(paramId, 0.0f);
    return 0.0f; // Placeholder
}