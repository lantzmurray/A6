#include "../Presets/SysExImporter.h"
#include <iostream>

// Simple test function to verify SysEx import functionality
bool testSysExImport(const juce::File& sysexFile)
{
    std::cout << "Testing SysEx file: " << sysexFile.getFullPathName().toStdString() << std::endl;
    
    L6SysExImporter importer;
    L6SysExImporter::ImportReport report;
    
    L6SysExImporter::ImportResult result = importer.importSysExFile(sysexFile, report);
    
    std::cout << "Import result: " << result << std::endl;
    std::cout << "Total programs: " << report.totalPrograms << std::endl;
    std::cout << "Successful imports: " << report.successfulImports << std::endl;
    std::cout << "Skipped programs: " << report.skippedPrograms << std::endl;
    
    if (report.warnings.size() > 0)
    {
        std::cout << "Warnings:" << std::endl;
        for (const auto& warning : report.warnings)
        {
            std::cout << "  " << warning.toStdString() << std::endl;
        }
    }
    
    if (report.errors.size() > 0)
    {
        std::cout << "Errors:" << std::endl;
        for (const auto& error : report.errors)
        {
            std::cout << "  " << error.toStdString() << std::endl;
        }
    }
    
    if (report.importedNames.size() > 0)
    {
        std::cout << "Imported presets:" << std::endl;
        for (const auto& name : report.importedNames)
        {
            std::cout << "  " << name.toStdString() << std::endl;
        }
    }
    
    std::cout << std::endl;
    
    return result == L6SysExImporter::Success;
}

int main(int argc, char* argv[])
{
    // Initialize JUCE
    juce::MessageManager::getInstance();
    
    std::cout << "L6 Nova SysEx Import Test" << std::endl;
    std::cout << "=========================" << std::endl;
    
    // Test files in the reference folder
    juce::File referenceFolder("../../Reference/a6syxv14001");
    
    if (!referenceFolder.exists())
    {
        std::cerr << "Reference folder not found: " << referenceFolder.getFullPathName().toStdString() << std::endl;
        return 1;
    }
    
    // Find all .syx files
    juce::Array<juce::File> syxFiles;
    referenceFolder.findChildFiles(syxFiles, juce::File::findFiles, false, "*.syx");
    
    if (syxFiles.isEmpty())
    {
        std::cerr << "No .syx files found in reference folder" << std::endl;
        return 1;
    }
    
    std::cout << "Found " << syxFiles.size() << " SysEx files to test:" << std::endl << std::endl;
    
    int successCount = 0;
    int totalCount = syxFiles.size();
    
    // Test each file
    for (const auto& file : syxFiles)
    {
        if (testSysExImport(file))
        {
            successCount++;
        }
    }
    
    std::cout << "Test Results:" << std::endl;
    std::cout << "=============" << std::endl;
    std::cout << "Total files tested: " << totalCount << std::endl;
    std::cout << "Successful imports: " << successCount << std::endl;
    std::cout << "Failed imports: " << (totalCount - successCount) << std::endl;
    
    if (successCount == totalCount)
    {
        std::cout << "All tests passed!" << std::endl;
        return 0;
    }
    else
    {
        std::cout << "Some tests failed." << std::endl;
        return 1;
    }
}