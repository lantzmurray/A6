#pragma once

#include <JuceHeader.h>

class L6PresetManager
{
public:
    struct Preset
    {
        juce::String name;
        juce::String author;
        juce::String description;
        juce::StringArray tags;
        juce::var parameters;
        juce::File file;
        bool isFavorite;
        juce::Time lastModified;
        
        Preset() : isFavorite(false) {}
    };
    
    L6PresetManager();
    
    // Preset loading/saving
    bool loadPreset(const juce::File& presetFile);
    bool savePreset(const Preset& preset, const juce::File& presetFile);
    bool deletePreset(const juce::File& presetFile);
    
    // Preset management
    int getNumPresets() const;
    Preset getPreset(int index) const;
    Preset getCurrentPreset() const;
    void setCurrentPreset(int index);
    
    // Preset searching/filtering
    juce::Array<Preset> searchPresets(const juce::String& query) const;
    juce::Array<Preset> getPresetsByTag(const juce::String& tag) const;
    juce::Array<Preset> getFavoritePresets() const;
    juce::Array<Preset> getRecentPresets() const;
    
    // Library management
    void refreshLibrary();
    void addPresetFolder(const juce::File& folder);
    void removePresetFolder(const juce::File& folder);
    juce::Array<juce::File> getPresetFolders() const;
    
    // Factory presets
    void loadFactoryPresets();
    
    // Recent presets
    void addToRecent(const Preset& preset);
    
    // Favorites
    void toggleFavorite(const Preset& preset);
    bool isFavorite(const Preset& preset) const;
    
    // Metadata
    juce::String getPresetFormat() const { return "a6n"; }
    juce::String getPresetFileExtension() const { return ".a6n"; }
    
    // Import/Export
    bool importPreset(const juce::File& sourceFile);
    bool exportPreset(const Preset& preset, const juce::File& destinationFile);
    
private:
    juce::Array<Preset> presets;
    juce::Array<juce::File> presetFolders;
    juce::Array<Preset> recentPresets;
    juce::Array<Preset> favoritePresets;
    
    int currentPresetIndex;
    static const int maxRecentPresets = 10;
    
    // File operations
    bool parsePresetFile(const juce::File& file, Preset& preset);
    bool writePresetFile(const Preset& preset, const juce::File& file);
    
    // Library scanning
    void scanPresetFolder(const juce::File& folder);
    bool isValidPresetFile(const juce::File& file) const;
    
    // Metadata management
    void updatePresetMetadata(Preset& preset);
    void saveMetadata();
    void loadMetadata();
};