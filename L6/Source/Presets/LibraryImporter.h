#pragma once

#include <JuceHeader.h>
#include "PresetManager.h"
#include "SysExImporter.h"

/**
 * Utility class to import the A6 library files (.LIB, .MID, .SYX)
 * and convert them to internal .a6n preset format
 */
class L6LibraryImporter
{
public:
    L6LibraryImporter(L6PresetManager& pm);
    ~L6LibraryImporter();
    
    struct ImportResult
    {
        int totalFiles = 0;
        int successfulImports = 0;
        int failedImports = 0;
        juce::StringArray errors;
        juce::StringArray warnings;
        juce::StringArray importedPresets;
    };
    
    /**
     * Import all library files from the Reference/Libraries directory
     */
    ImportResult importAllLibraries();
    
    /**
     * Import a specific library file
     */
    ImportResult importLibraryFile(const juce::File& libraryFile);
    
    /**
     * Import all files from a specific category (Acoustics, Arps, Basses, etc.)
     */
    ImportResult importCategory(const juce::String& categoryName);
    
    /**
     * Get the list of available categories
     */
    juce::StringArray getAvailableCategories();
    
private:
    L6PresetManager& presetManager;
    
    // File processing methods
    bool processLibFile(const juce::File& libFile, ImportResult& result);
    bool processMidiFile(const juce::File& midiFile, ImportResult& result);
    bool processSysexFile(const juce::File& sysexFile, ImportResult& result);
    
    // Helper methods
    juce::File getLibrariesDirectory();
    juce::Array<juce::File> findFilesInCategory(const juce::String& categoryName, const juce::String& extension);
    juce::String extractPresetNameFromFilename(const juce::String& filename);
    juce::String generateCategoryPath(const juce::String& categoryName);
    
    // Preset creation methods
    bool createPresetFromSysexData(const juce::MemoryBlock& sysexData, 
                                   const juce::String& presetName,
                                   const juce::String& category,
                                   ImportResult& result);
    
    // Batch processing
    void processBatch(const juce::Array<juce::File>& files, 
                     const juce::String& category,
                     const juce::String& extension,
                     ImportResult& result);
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(L6LibraryImporter)
};