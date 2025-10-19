#include "SysExImporter.h"
#include "SysExMapping.h"
#include <juce_core/juce_core.h>

// A6 Manufacturer ID: 0x00 0x00 0x0E
const unsigned char L6SysExImporter::a6ManufacturerId[3] = { 0x00, 0x00, 0x0E };

L6SysExImporter::L6SysExImporter()
{
    initializeParameterMappings();
}

L6SysExImporter::ImportResult L6SysExImporter::importSysExFile(const juce::File& sysexFile, ImportReport& report)
{
    if (!sysexFile.existsAsFile())
    {
        addError(report, "File does not exist");
        return InvalidFile;
    }
    
    // Read the file
    juce::MemoryBlock fileData;
    if (!sysexFile.loadFileAsData(fileData))
    {
        addError(report, "Failed to read file");
        return InvalidFile;
    }
    
    // Check if it's a valid A6 SysEx file
    if (!isValidA6SysEx(sysexFile))
    {
        addError(report, "Not a valid A6 SysEx file");
        return InvalidFile;
    }
    
    // Parse the SysEx data
    juce::MemoryInputStream inputStream(fileData, false);
    
    // Read the header
    unsigned char header[6];
    inputStream.read(header, 6);
    
    // Check manufacturer ID and family ID
    if (header[0] != 0xF0 || header[1] != 0x00 || header[2] != 0x00 || 
        header[3] != 0x0E || header[4] != 0x1D)
    {
        addError(report, "Invalid A6 SysEx header");
        return InvalidFile;
    }
    
    unsigned char opcode = header[5];
    
    // Handle different opcodes
    if (opcode == 0x00) // Program Dump
    {
        return importProgramDump(inputStream, sysexFile, report);
    }
    else if (opcode == 0x04) // Mix Dump
    {
        return importMixDump(inputStream, sysexFile, report);
    }
    else
    {
        addError(report, "Unsupported SysEx opcode: " + juce::String(opcode));
        return UnsupportedType;
    }
}

L6SysExImporter::ImportResult L6SysExImporter::importProgramDump(juce::MemoryInputStream& inputStream, 
                                                                  const juce::File& sourceFile, 
                                                                  ImportReport& report)
{
    // Read bank and program numbers
    unsigned char bankNum = inputStream.readByte();
    unsigned char progNum = inputStream.readByte();
    
    // Read the packed data
    const int packedDataSize = 2341;
    juce::MemoryBlock packedData(packedDataSize);
    inputStream.read(packedData.getData(), packedDataSize);
    
    // Read the end of exclusive byte
    unsigned char eox = inputStream.readByte();
    if (eox != 0xF7)
    {
        addError(report, "Missing End-of-Exclusive byte");
        return ParseError;
    }
    
    // Validate checksum if needed (A6 doesn't use checksums)
    
    // Unpack the data
    juce::MemoryBlock unpackedData(2048);
    if (!unpackA6Data(packedData, unpackedData))
    {
        addError(report, "Failed to unpack A6 data");
        return ParseError;
    }
    
    // Extract program name
    juce::String programName = extractProgramName(unpackedData);
    
    // Convert to internal preset format
    juce::var presetData;
    if (!convertProgramToPreset(unpackedData, presetData))
    {
        addError(report, "Failed to convert program to preset format");
        return ParseError;
    }
    
    // Generate output filename
    juce::File outputDir = sourceFile.getParentDirectory().getChildFile("Imported");
    if (!outputDir.exists())
        outputDir.createDirectory();
    
    juce::File outputFile = generatePresetFileName(programName, outputDir);
    
    // Save the preset
    if (!savePresetToFile(presetData, outputFile))
    {
        addError(report, "Failed to save preset file: " + outputFile.getFullPathName());
        return ParseError;
    }
    
    // Update report
    report.totalPrograms = 1;
    report.successfulImports = 1;
    report.importedNames.add(programName);
    
    addWarning(report, "Successfully imported program: " + programName);
    
    return Success;
}

L6SysExImporter::ImportResult L6SysExImporter::importMixDump(juce::MemoryInputStream& inputStream, 
                                                              const juce::File& sourceFile, 
                                                              ImportReport& report)
{
    // Read bank and mix numbers
    unsigned char bankNum = inputStream.readByte();
    unsigned char mixNum = inputStream.readByte();
    
    // Read the packed data
    const int packedDataSize = 1171;
    juce::MemoryBlock packedData(packedDataSize);
    inputStream.read(packedData.getData(), packedDataSize);
    
    // Read the end of exclusive byte
    unsigned char eox = inputStream.readByte();
    if (eox != 0xF7)
    {
        addError(report, "Missing End-of-Exclusive byte");
        return ParseError;
    }
    
    // Unpack the data
    juce::MemoryBlock unpackedData(1024);
    if (!unpackA6Data(packedData, unpackedData))
    {
        addError(report, "Failed to unpack A6 mix data");
        return ParseError;
    }
    
    // Extract mix name
    juce::String mixName = extractMixName(unpackedData);
    
    // Convert to internal preset format
    juce::var presetData;
    if (!convertMixToPreset(unpackedData, presetData))
    {
        addError(report, "Failed to convert mix to preset format");
        return ParseError;
    }
    
    // Generate output filename
    juce::File outputDir = sourceFile.getParentDirectory().getChildFile("Imported");
    if (!outputDir.exists())
        outputDir.createDirectory();
    
    juce::File outputFile = generatePresetFileName(mixName, outputDir);
    
    // Save the preset
    if (!savePresetToFile(presetData, outputFile))
    {
        addError(report, "Failed to save preset file: " + outputFile.getFullPathName());
        return ParseError;
    }
    
    // Update report
    report.totalPrograms = 1;
    report.successfulImports = 1;
    report.importedNames.add(mixName);
    
    addWarning(report, "Successfully imported mix: " + mixName);
    
    return Success;
}

bool L6SysExImporter::unpackA6Data(const juce::MemoryBlock& packedData, juce::MemoryBlock& unpackedData)
{
    // A6 uses 7-bit MIDI encoding for data transmission
    // 8 MIDI bytes are used to transmit each block of 7 A6 data bytes
    
    const unsigned char* packedBytes = static_cast<const unsigned char*>(packedData.getData());
    unsigned char* unpackedBytes = static_cast<unsigned char*>(unpackedData.getData());
    
    // Process each block of 8 MIDI bytes to 7 A6 bytes
    int numBlocks = packedData.getSize() / 8;
    
    for (int block = 0; block < numBlocks; ++block)
    {
        const unsigned char* midiBytes = packedBytes + (block * 8);
        unsigned char* a6Bytes = unpackedBytes + (block * 7);
        
        // Unpack according to A6 SysEx specification
        a6Bytes[0] = (midiBytes[0] & 0x7F) | ((midiBytes[1] & 0x01) << 7);
        a6Bytes[1] = ((midiBytes[1] & 0x7E) >> 1) | ((midiBytes[2] & 0x03) << 6);
        a6Bytes[2] = ((midiBytes[2] & 0x7C) >> 2) | ((midiBytes[3] & 0x07) << 5);
        a6Bytes[3] = ((midiBytes[3] & 0x78) >> 3) | ((midiBytes[4] & 0x0F) << 4);
        a6Bytes[4] = ((midiBytes[4] & 0x70) >> 4) | ((midiBytes[5] & 0x1F) << 3);
        a6Bytes[5] = ((midiBytes[5] & 0x60) >> 5) | ((midiBytes[6] & 0x3F) << 2);
        a6Bytes[6] = ((midiBytes[6] & 0x40) >> 6) | ((midiBytes[7] & 0x7F) << 1);
    }
    
    return true;
}

bool L6SysExImporter::isValidA6SysEx(const juce::File& sysexFile)
{
    if (!sysexFile.existsAsFile())
        return false;
    
    juce::MemoryBlock fileData;
    if (!sysexFile.loadFileAsData(fileData))
        return false;
    
    if (fileData.getSize() < 6)
        return false;
    
    const unsigned char* data = static_cast<const unsigned char*>(fileData.getData());
    
    // Check for A6 SysEx header: F0 00 00 0E 1D
    return data[0] == 0xF0 && 
           data[1] == 0x00 && 
           data[2] == 0x00 && 
           data[3] == 0x0E && 
           data[4] == 0x1D;
}

bool L6SysExImporter::isProgramDump(const juce::MemoryBlock& data)
{
    if (data.getSize() < 6)
        return false;
    
    const unsigned char* bytes = static_cast<const unsigned char*>(data.getData());
    return bytes[0] == 0xF0 && 
           bytes[1] == 0x00 && 
           bytes[2] == 0x00 && 
           bytes[3] == 0x0E && 
           bytes[4] == 0x1D && 
           bytes[5] == 0x00; // Program dump opcode
}

bool L6SysExImporter::isMixDump(const juce::MemoryBlock& data)
{
    if (data.getSize() < 6)
        return false;
    
    const unsigned char* bytes = static_cast<const unsigned char*>(data.getData());
    return bytes[0] == 0xF0 && 
           bytes[1] == 0x00 && 
           bytes[2] == 0x00 && 
           bytes[3] == 0x0E && 
           bytes[4] == 0x1D && 
           bytes[5] == 0x04; // Mix dump opcode
}

bool L6SysExImporter::convertProgramToPreset(const juce::MemoryBlock& programData, juce::var& presetData)
{
    // Create a DynamicObject for the preset
    juce::DynamicObject::Ptr preset = new juce::DynamicObject();
    
    // Set version
    preset->setProperty("version", "1.0");
    
    // Create meta object
    juce::DynamicObject::Ptr meta = new juce::DynamicObject();
    
    // Extract program name (bytes 2-17)
    juce::String programName = extractProgramName(programData);
    meta->setProperty("name", programName);
    
    // Set bank and slot info
    const unsigned char* data = static_cast<const unsigned char*>(programData.getData());
    meta->setProperty("bank_id", 0); // Will be set by caller
    meta->setProperty("slot_id", 0); // Will be set by caller
    
    preset->setProperty("meta", juce::var(meta));
    
    // Use the mapping system to convert parameters
    L6SysExMapping mapper;
    if (!mapper.mapA6ToInternal(programData, presetData))
    {
        return false;
    }
    
    presetData = juce::var(preset);
    return true;
}

bool L6SysExImporter::convertMixToPreset(const juce::MemoryBlock& mixData, juce::var& presetData)
{
    // Create a DynamicObject for the preset
    juce::DynamicObject::Ptr preset = new juce::DynamicObject();
    
    // Set version
    preset->setProperty("version", "1.0");
    
    // Create meta object
    juce::DynamicObject::Ptr meta = new juce::DynamicObject();
    
    // Extract mix name (bytes 2-17)
    juce::String mixName = extractMixName(mixData);
    meta->setProperty("name", mixName);
    
    // Set bank and slot info
    meta->setProperty("bank_id", 0); // Will be set by caller
    meta->setProperty("slot_id", 0); // Will be set by caller
    
    preset->setProperty("meta", juce::var(meta));
    
    // TODO: Implement mix parameter mapping
    
    presetData = juce::var(preset);
    return true;
}

juce::String L6SysExImporter::extractProgramName(const juce::MemoryBlock& programData)
{
    if (programData.getSize() < 18)
        return "Unnamed Program";
    
    const unsigned char* data = static_cast<const unsigned char*>(programData.getData());
    
    // Program name is at bytes 2-17 (16 characters)
    juce::String name;
    for (int i = 0; i < 16; ++i)
    {
        char c = static_cast<char>(data[2 + i]);
        if (c >= 32 && c <= 126) // Printable ASCII
            name += c;
        else
            name += " ";
    }
    
    return name.trim();
}

juce::String L6SysExImporter::extractMixName(const juce::MemoryBlock& mixData)
{
    if (mixData.getSize() < 18)
        return "Unnamed Mix";
    
    const unsigned char* data = static_cast<const unsigned char*>(mixData.getData());
    
    // Mix name is at bytes 2-17 (16 characters)
    juce::String name;
    for (int i = 0; i < 16; ++i)
    {
        char c = static_cast<char>(data[2 + i]);
        if (c >= 32 && c <= 126) // Printable ASCII
            name += c;
        else
            name += " ";
    }
    
    return name.trim();
}

bool L6SysExImporter::validateChecksum(const juce::MemoryBlock& data)
{
    // A6 doesn't use checksums in its SysEx format
    return true;
}

bool L6SysExImporter::savePresetToFile(const juce::var& presetData, const juce::File& outputFile)
{
    // Convert to JSON
    juce::String jsonString = juce::JSON::toString(presetData, true);
    
    // Write to file
    juce::FileOutputStream output(outputFile);
    if (output.openedOk())
    {
        output.writeText(jsonString, false, false, "\n");
        return true;
    }
    
    return false;
}

juce::File L6SysExImporter::generatePresetFileName(const juce::String& programName, const juce::File& destinationFolder)
{
    // Sanitize the name for filename
    juce::String sanitizedName = programName;
    
    // Replace invalid characters
    sanitizedName = sanitizedName.replace("<", "_")
                                 .replace(">", "_")
                                 .replace(":", "_")
                                 .replace("\"", "_")
                                 .replace("/", "_")
                                 .replace("\\", "_")
                                 .replace("|", "_")
                                 .replace("?", "_")
                                 .replace("*", "_");
    
    // Trim and limit length
    sanitizedName = sanitizedName.trim();
    if (sanitizedName.length() > 50)
        sanitizedName = sanitizedName.substring(0, 50);
    
    juce::File outputFile = destinationFolder.getChildFile(sanitizedName + ".a6n");
    
    // If file exists, append a number
    int counter = 1;
    while (outputFile.exists())
    {
        outputFile = destinationFolder.getChildFile(sanitizedName + "_" + juce::String(counter) + ".a6n");
        counter++;
    }
    
    return outputFile;
}

void L6SysExImporter::addWarning(ImportReport& report, const juce::String& warning)
{
    report.warnings.add(warning);
}

void L6SysExImporter::addError(ImportReport& report, const juce::String& error)
{
    report.errors.add(error);
}

L6SysExImporter::ImportResult L6SysExImporter::importSysExFiles(const juce::Array<juce::File>& sysexFiles, ImportReport& report)
{
    ImportResult overallResult = Success;
    
    for (const auto& file : sysexFiles)
    {
        ImportResult result = importSysExFile(file, report);
        if (result != Success)
            overallResult = result;
    }
    
    return overallResult;
}

void L6SysExImporter::initializeParameterMappings()
{
    // Initialize parameter mappings (this would be expanded with all A6 parameters)
    // This is just a placeholder for the actual implementation
}