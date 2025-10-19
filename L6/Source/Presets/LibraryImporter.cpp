#include "LibraryImporter.h"

L6LibraryImporter::L6LibraryImporter(L6PresetManager& pm)
    : presetManager(pm)
{
}

L6LibraryImporter::~L6LibraryImporter()
{
}

L6LibraryImporter::ImportResult L6LibraryImporter::importAllLibraries()
{
    ImportResult result;
    
    // Get all available categories
    juce::StringArray categories = getAvailableCategories();
    
    // Import each category
    for (const auto& category : categories)
    {
        result.warnings.add("Importing category: " + category);
        
        ImportResult categoryResult = importCategory(category);
        
        result.totalFiles += categoryResult.totalFiles;
        result.successfulImports += categoryResult.successfulImports;
        result.failedImports += categoryResult.failedImports;
        
        result.errors.addArray(categoryResult.errors);
        result.warnings.addArray(categoryResult.warnings);
        result.importedPresets.addArray(categoryResult.importedPresets);
    }
    
    return result;
}

L6LibraryImporter::ImportResult L6LibraryImporter::importLibraryFile(const juce::File& libraryFile)
{
    ImportResult result;
    result.totalFiles = 1;
    
    if (!libraryFile.exists())
    {
        result.errors.add("File does not exist: " + libraryFile.getFullPathName());
        result.failedImports = 1;
        return result;
    }
    
    juce::String extension = libraryFile.getFileExtension().toUpperCase();
    
    if (extension == ".SYX")
    {
        if (processSysexFile(libraryFile, result))
        {
            result.successfulImports = 1;
        }
        else
        {
            result.failedImports = 1;
        }
    }
    else if (extension == ".MID")
    {
        if (processMidiFile(libraryFile, result))
        {
            result.successfulImports = 1;
        }
        else
        {
            result.failedImports = 1;
        }
    }
    else if (extension == ".LIB")
    {
        if (processLibFile(libraryFile, result))
        {
            result.successfulImports = 1;
        }
        else
        {
            result.failedImports = 1;
        }
    }
    else
    {
        result.errors.add("Unsupported file type: " + extension);
        result.failedImports = 1;
    }
    
    return result;
}

L6LibraryImporter::ImportResult L6LibraryImporter::importCategory(const juce::String& categoryName)
{
    ImportResult result;
    
    // Process SYX files
    juce::Array<juce::File> syxFiles = findFilesInCategory(categoryName, ".SYX");
    processBatch(syxFiles, categoryName, ".SYX", result);
    
    // Process MID files
    juce::Array<juce::File> midFiles = findFilesInCategory(categoryName, ".MID");
    processBatch(midFiles, categoryName, ".MID", result);
    
    // Process LIB files
    juce::Array<juce::File> libFiles = findFilesInCategory(categoryName, ".LIB");
    processBatch(libFiles, categoryName, ".LIB", result);
    
    return result;
}

juce::StringArray L6LibraryImporter::getAvailableCategories()
{
    juce::StringArray categories;
    
    // Based on the file structure in Reference/Libraries
    categories.add("01 Acoustics");
    categories.add("02 Arps");
    categories.add("03 Basses");
    categories.add("04 Drums");
    categories.add("05 FX");
    categories.add("06 Keys");
    categories.add("07 Leads");
    categories.add("08 Misc");
    categories.add("09 Pads");
    
    return categories;
}

bool L6LibraryImporter::processLibFile(const juce::File& libFile, ImportResult& result)
{
    // LIB files are likely librarian files that contain multiple presets
    // For now, we'll treat them as single files, but this could be expanded
    result.warnings.add("LIB file processing not fully implemented: " + libFile.getFileName());
    
    // Try to read as a binary file and see if it contains SysEx data
    juce::MemoryBlock fileData;
    if (!libFile.loadFileAsData(fileData))
    {
        result.errors.add("Failed to read LIB file: " + libFile.getFileName());
        return false;
    }
    
    // Look for SysEx headers in the file
    const unsigned char* data = static_cast<const unsigned char*>(fileData.getData());
    const size_t dataSize = fileData.getSize();
    
    bool foundSysEx = false;
    for (size_t i = 0; i < dataSize - 5; ++i)
    {
        if (data[i] == 0xF0 && data[i+1] == 0x00 && data[i+2] == 0x00 && 
            data[i+3] == 0x0E && data[i+4] == 0x1D)
        {
            foundSysEx = true;
            break;
        }
    }
    
    if (foundSysEx)
    {
        // Treat as a SysEx file
        return processSysexFile(libFile, result);
    }
    
    result.errors.add("LIB file does not contain recognizable SysEx data: " + libFile.getFileName());
    return false;
}

bool L6LibraryImporter::processMidiFile(const juce::File& midiFile, ImportResult& result)
{
    // MIDI files might contain SysEx data or program change messages
    // For now, we'll just note that we found a MIDI file
    result.warnings.add("MIDI file processing not implemented: " + midiFile.getFileName());
    return true;
}

bool L6LibraryImporter::processSysexFile(const juce::File& sysexFile, ImportResult& result)
{
    // Use the SysExImporter to process the file
    L6SysExImporter importer;
    L6SysExImporter::ImportReport sysexResult;
    
    L6SysExImporter::ImportResult importResult = importer.importSysExFile(sysexFile, sysexResult);
    
    if (importResult == L6SysExImporter::Success)
    {
        // Add the imported presets to our result
        for (const auto& presetName : sysexResult.importedNames)
        {
            result.importedPresets.add(presetName);
        }
        
        result.warnings.addArray(sysexResult.warnings);
        return true;
    }
    else
    {
        result.errors.addArray(sysexResult.errors);
        return false;
    }
}

juce::File L6LibraryImporter::getLibrariesDirectory()
{
    // Get the path to the Reference/Libraries directory
    juce::File currentDir = juce::File::getCurrentWorkingDirectory();
    
    // Navigate from build directory to Reference/Libraries
    juce::File librariesDir = currentDir.getParentDirectory().getChildFile("Reference").getChildFile("Libraries");
    
    if (!librariesDir.exists())
    {
        // Try alternative paths
        librariesDir = currentDir.getChildFile("..").getChildFile("..").getChildFile("Reference").getChildFile("Libraries");
    }
    
    return librariesDir;
}

juce::Array<juce::File> L6LibraryImporter::findFilesInCategory(const juce::String& categoryName, const juce::String& extension)
{
    juce::Array<juce::File> files;
    
    juce::File librariesDir = getLibrariesDirectory();
    
    if (!librariesDir.exists())
    {
        return files;
    }
    
    // Check in the main directory
    juce::Array<juce::File> mainFiles;
    librariesDir.findChildFiles(mainFiles, juce::File::findFiles, false, "*" + extension);
    
    for (const auto& file : mainFiles)
    {
        if (file.getFileName().startsWith(categoryName))
        {
            files.add(file);
        }
    }
    
    // Check in subdirectories
    juce::Array<juce::File> subDirs;
    librariesDir.findChildFiles(subDirs, juce::File::findDirectories, false);
    
    for (const auto& subDir : subDirs)
    {
        juce::Array<juce::File> subFiles;
        subDir.findChildFiles(subFiles, juce::File::findFiles, false, "*" + extension);
        
        for (const auto& file : subFiles)
        {
            if (file.getFileName().startsWith(categoryName))
            {
                files.add(file);
            }
        }
    }
    
    return files;
}

juce::String L6LibraryImporter::extractPresetNameFromFilename(const juce::String& filename)
{
    // Extract name from filename like "01 Acoustics A (42).SYX"
    juce::String name = filename;
    
    // Remove extension
    if (name.contains("."))
    {
        name = name.upToLastOccurrenceOf(".", false);
    }
    
    // Remove category prefix and count
    if (name.startsWith("01 ") || name.startsWith("02 ") || name.startsWith("03 ") ||
        name.startsWith("04 ") || name.startsWith("05 ") || name.startsWith("06 ") ||
        name.startsWith("07 ") || name.startsWith("08 ") || name.startsWith("09 "))
    {
        name = name.substring(3);
    }
    
    // Remove parenthetical count
    if (name.contains("(") && name.contains(")"))
    {
        int start = name.indexOf("(");
        int end = name.indexOf(")") + 1;
        name = name.substring(0, start) + name.substring(end);
    }
    
    // Trim whitespace
    return name.trim();
}

juce::String L6LibraryImporter::generateCategoryPath(const juce::String& categoryName)
{
    // Convert category name to path
    return categoryName.toLowerCase().replace(" ", "_");
}

bool L6LibraryImporter::createPresetFromSysexData(const juce::MemoryBlock& sysexData, 
                                                    const juce::String& presetName,
                                                    const juce::String& category,
                                                    ImportResult& result)
{
    // Create a temporary file for the SysEx data
    juce::File tempFile = juce::File::createTempFile(".syx");
    tempFile.appendData(sysexData.getData(), sysexData.getSize());
    
    // Import the SysEx file
    L6SysExImporter importer;
    L6SysExImporter::ImportReport sysexResult;
    
    L6SysExImporter::ImportResult importResult = importer.importSysExFile(tempFile, sysexResult);
    
    // Clean up temp file
    tempFile.deleteFile();
    
    if (importResult == L6SysExImporter::Success)
    {
        // Add the imported presets to our result
        for (const auto& importedName : sysexResult.importedNames)
        {
            result.importedPresets.add(category + "/" + importedName);
        }
        
        result.warnings.addArray(sysexResult.warnings);
        return true;
    }
    else
    {
        result.errors.addArray(sysexResult.errors);
        return false;
    }
}

void L6LibraryImporter::processBatch(const juce::Array<juce::File>& files, 
                                     const juce::String& category,
                                     const juce::String& extension,
                                     ImportResult& result)
{
    for (const auto& file : files)
    {
        result.totalFiles++;
        
        juce::String presetName = extractPresetNameFromFilename(file.getFileName());
        
        if (extension == ".SYX")
        {
            if (processSysexFile(file, result))
            {
                result.successfulImports++;
                result.importedPresets.add(category + "/" + presetName);
            }
            else
            {
                result.failedImports++;
            }
        }
        else if (extension == ".MID")
        {
            if (processMidiFile(file, result))
            {
                result.successfulImports++;
                result.importedPresets.add(category + "/" + presetName);
            }
            else
            {
                result.failedImports++;
            }
        }
        else if (extension == ".LIB")
        {
            if (processLibFile(file, result))
            {
                result.successfulImports++;
                result.importedPresets.add(category + "/" + presetName);
            }
            else
            {
                result.failedImports++;
            }
        }
    }
}