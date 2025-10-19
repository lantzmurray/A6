#pragma once

#include <JuceHeader.h>
#include "../../Presets/PresetManager.h"

class L6PresetBrowser : public juce::Component,
                       public juce::ListBoxModel,
                       public juce::TextEditor::Listener,
                       public juce::Button::Listener
{
public:
    class Listener
    {
    public:
        virtual ~Listener() {}
        virtual void presetSelected(const L6PresetManager::Preset& preset) = 0;
        virtual void presetDoubleClicked(const L6PresetManager::Preset& preset) = 0;
    };
    
    L6PresetBrowser(L6PresetManager& presetManager);
    ~L6PresetBrowser() override;
    
    void paint(juce::Graphics& g) override;
    void resized() override;
    void visibilityChanged() override;
    
    // ListBoxModel interface
    int getNumRows() override;
    void paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override;
    void selectedRowsChanged(int lastRowSelected) override;
    void listBoxItemDoubleClicked(int row, const juce::MouseEvent& event) override;
    juce::String getTooltipForRow(int row) override;
    
    // TextEditor::Listener interface
    void textEditorTextChanged(juce::TextEditor& editor) override;
    void textEditorReturnKeyPressed(juce::TextEditor& editor) override;
    void textEditorEscapeKeyPressed(juce::TextEditor& editor) override;
    
    // Button::Listener interface
    void buttonClicked(juce::Button* button) override;
    
    // Listener management
    void addListener(Listener* listener);
    void removeListener(Listener* listener);
    
    // Preset management
    void refreshPresetList();
    void selectPreset(int index);
    void selectPreset(const juce::String& presetName);
    
    // Display options
    void setShowFavoritesOnly(bool showOnly);
    void setFilterTag(const juce::String& tag);
    void setSearchText(const juce::String& text);
    
private:
    L6PresetManager& presetManager;
    juce::Array<Listener*> listeners;
    
    // UI Components
    juce::SearchBox searchBox;
    juce::ComboBox tagFilter;
    juce::ToggleButton favoritesButton;
    juce::TextButton importButton;
    juce::TextButton saveButton;
    juce::TextButton deleteButton;
    juce::ListBox presetList;
    
    // Display state
    juce::Array<L6PresetManager::Preset> displayedPresets;
    bool showFavoritesOnly;
    juce::String currentFilterTag;
    juce::String currentSearchText;
    
    // Methods
    void updateDisplayedPresets();
    void updateTagFilter();
    void setupUI();
    void applyFilters();
    
    // Preset operations
    void importPreset();
    void savePreset();
    void deleteSelectedPreset();
    void toggleFavoriteForSelectedPreset();
    
    // UI helpers
    void createPresetMenu(juce::PopupMenu& menu, int presetIndex);
    void showPresetDetails(const L6PresetManager::Preset& preset);
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(L6PresetBrowser)
};