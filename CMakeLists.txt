cmake_minimum_required(VERSION 3.22)
project(DFX41 VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(JUCE)

juce_add_plugin(DFX41
    COMPANY_NAME "DFX"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    PLUGIN_MANUFACTURER_CODE Dfx4
    PLUGIN_CODE Dx41
    FORMATS VST3 Standalone
    PRODUCT_NAME "DFX41"
    COPY_PLUGIN_AFTER_BUILD FALSE
)

target_sources(DFX41 PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/DSP/EQ.cpp
    Source/DSP/JunoChorus.cpp
    Source/DSP/PCM41Delay.cpp
    Source/DSP/FDNReverb.cpp
    Source/DSP/PitchShifter.cpp
    Source/GUI/LookAndFeel.cpp
    Source/GUI/RotaryKnob.cpp
    Source/GUI/SectionComponent.cpp
)

target_include_directories(DFX41 PRIVATE Source)

target_compile_definitions(DFX41 PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
)

target_link_libraries(DFX41
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
