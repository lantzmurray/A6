#include "../Presets/LibraryImporter.h"
#include "../Presets/PresetManager.h"
#include <iostream>

// Simple command-line tool to import all A6 library files
int main(int argc, char* argv[])
{
    // Initialize JUCE
    juce::MessageManager::getInstance();
    
    std::cout << "L6 Nova Library Importer" << std::endl;
    std::cout << "=========================" << std::endl;
    
    // Create preset manager
    L6PresetManager presetManager;
    
    // Initialize preset directories
    presetManager.initialize();
    
    // Create library importer
    L6LibraryImporter importer(presetManager);
    
    // Import all libraries
    std::cout << "Importing all A6 library files..." << std::endl << std::endl;
    
    L6LibraryImporter::ImportResult result = importer.importAllLibraries();
    
    // Display results
    std::cout << "Import Results:" << std::endl;
    std::cout << "=============" << std::endl;
    std::cout << "Total files processed: " << result.totalFiles << std::endl;
    std::cout << "Successful imports: " << result.successfulImports << std::endl;
    std::cout << "Failed imports: " << result.failedImports << std::endl;
    
    if (result.warnings.size() > 0)
    {
        std::cout << std::endl << "Warnings:" << std::endl;
        for (const auto& warning : result.warnings)
        {
            std::cout << "  " << warning.toStdString() << std::endl;
        }
    }
    
    if (result.errors.size() > 0)
    {
        std::cout << std::endl << "Errors:" << std::endl;
        for (const auto& error : result.errors)
        {
            std::cout << "  " << error.toStdString() << std::endl;
        }
    }
    
    if (result.importedPresets.size() > 0)
    {
        std::cout << std::endl << "Imported Presets:" << std::endl;
        for (const auto& preset : result.importedPresets)
        {
            std::cout << "  " << preset.toStdString() << std::endl;
        }
    }
    
    std::cout << std::endl;
    
    if (result.successfulImports > 0)
    {
        std::cout << "Library import completed successfully!" << std::endl;
        return 0;
    }
    else
    {
        std::cout << "Library import failed." << std::endl;
        return 1;
    }
}