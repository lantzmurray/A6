cmake_minimum_required(VERSION 3.15)
project(L6Nova VERSION 1.0.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add JUCE as a submodule
add_subdirectory(JUCE)

# Define our plugin type
list(APPEND PLUGIN_TYPES
    VST3
    Standalone
)

# Add our main target
juce_add_plugin(L6Nova
    PRODUCT_NAME "L6 Nova"
    COMPANY_NAME "L6 Audio"
    FORMATS VST3 Standalone
    PLUGIN_MANUFACTURER_CODE L6au
    PLUGIN_CODE L6N0
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_CHARACTERISTIC_SYNTH
    VST3_COPY_DIR "C:/Program Files/Common Files/VST3"  # Windows
)

# Add source files
target_sources(L6Nova
    PRIVATE
        Source/Main.cpp
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
        Source/PluginEditor.cpp
        Source/PluginEditor.h
        Source/DSP/Oscillator.cpp
        Source/DSP/Oscillator.h
        Source/DSP/Filter.cpp
        Source/DSP/Filter.h
        Source/DSP/Envelope.cpp
        Source/DSP/Envelope.h
        Source/DSP/LFO.cpp
        Source/DSP/LFO.h
        Source/DSP/ModMatrix.cpp
        Source/DSP/ModMatrix.h
        Source/DSP/Voice.cpp
        Source/DSP/Voice.h
        Source/GUI/LookAndFeel/L6LookAndFeel.cpp
        Source/GUI/LookAndFeel/L6LookAndFeel.h
        Source/GUI/Components/EditWindow.cpp
        Source/GUI/Components/EditWindow.h
        Source/GUI/Components/PresetBrowser.cpp
        Source/GUI/Components/PresetBrowser.h
        Source/Presets/PresetManager.h
        Source/Presets/SysExImporter.cpp
        Source/Presets/SysExImporter.h
        Source/Presets/SysExMapping.cpp
        Source/Presets/SysExMapping.h
        Source/Presets/LibraryImporter.cpp
        Source/Presets/LibraryImporter.h
        Source/Presets/A6PresetNames.h
)

# Add JUCE modules
target_link_libraries(L6Nova
    PUBLIC
        juce::juce_audio_utils
        juce::juce_dsp
    PRIVATE
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# Add compiler definitions
target_compile_definitions(L6Nova
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
    PRIVATE
        JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_MODAL_LOOPS_PERMITTED=1
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_PLUGINHOST_VST3=1
        JUCE_PLUGINHOST_AU=0
        JUCE_PLUGINHOST_ARA=0
        JUCE_PLUGINHOST_LADSPA=0
        JUCE_PLUGINHOST_LV2=0
        JUCE_PLUGINHOST_VST=0
)

# Platform-specific settings
if(WIN32)
    target_compile_definitions(L6Nova PUBLIC _WIN32_WINNT=0x0601)
endif()

# Add include directories
target_include_directories(L6Nova
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Source
)

# Set up resources
if(MSVC)
    set_property(TARGET L6Nova PROPERTY VS_DEBUGGER_WORKING_DIRECTORY $<TARGET_FILE_DIR:L6Nova>)
endif()

# Add test application (optional)
option(BUILD_TESTS "Build test applications" OFF)

if(BUILD_TESTS)
    # Add SysEx test application
    add_executable(SysExTest
        Source/Tests/SysExTest.cpp
        Source/Presets/SysExImporter.cpp
        Source/Presets/SysExMapping.cpp
        Source/Presets/PresetManager.h
        Source/Presets/A6PresetNames.h
    )
    
    target_link_libraries(SysExTest
        PRIVATE
            juce::juce_recommended_config_flags
            juce::juce_recommended_lto_flags
            juce::juce_recommended_warning_flags
    )
    
    target_compile_definitions(SysExTest
        PRIVATE
            JUCE_WEB_BROWSER=0
            JUCE_USE_CURL=0
            JUCE_VST3_CAN_REPLACE_VST2=0
    )
    
    if(WIN32)
        target_compile_definitions(SysExTest PUBLIC _WIN32_WINNT=0x0601)
    endif()
    
    target_include_directories(SysExTest
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/Source
    )
    
    # Set output directory for test app
    set_target_properties(SysExTest PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/dist
    )
endif()

# Add library importer tool (optional)
option(BUILD_LIBRARY_IMPORTER "Build library importer tool" OFF)

if(BUILD_LIBRARY_IMPORTER)
    # Add library importer tool
    add_executable(LibraryImporterTool
        Source/Tools/LibraryImporterTool.cpp
        Source/Presets/LibraryImporter.cpp
        Source/Presets/SysExImporter.cpp
        Source/Presets/SysExMapping.cpp
        Source/Presets/PresetManager.h
        Source/Presets/A6PresetNames.h
    )
    
    target_link_libraries(LibraryImporterTool
        PRIVATE
            juce::juce_recommended_config_flags
            juce::juce_recommended_lto_flags
            juce::juce_recommended_warning_flags
    )
    
    target_compile_definitions(LibraryImporterTool
        PRIVATE
            JUCE_WEB_BROWSER=0
            JUCE_USE_CURL=0
            JUCE_VST3_CAN_REPLACE_VST2=0
    )
    
    if(WIN32)
        target_compile_definitions(LibraryImporterTool PUBLIC _WIN32_WINNT=0x0601)
    endif()
    
    target_include_directories(LibraryImporterTool
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/Source
    )
    
    # Set output directory for tool
    set_target_properties(LibraryImporterTool PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/dist
    )
endif()

# Custom target to copy default presets to build directory
add_custom_target(copy_default_presets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/Source/Presets/DefaultPresets
        ${CMAKE_BINARY_DIR}/dist/DefaultPresets
    COMMENT "Copying default presets to build directory"
)

# Make sure the default presets directory exists
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/dist/DefaultPresets)

# Add dependency
add_dependencies(L6Nova copy_default_presets)