
cmake_minimum_required(VERSION 3.22)

project(RODDO_SONICVERSE VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
)

FetchContent_MakeAvailable(JUCE)

juce_add_plugin(RODDO_SONICVERSE
    COMPANY_NAME "Roddo Enterprises"
    PLUGIN_MANUFACTURER_CODE Rodd
    PLUGIN_CODE Rdsx
    FORMATS VST3
    PRODUCT_NAME "RODDO SONICVERSE"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
)
juce_generate_juce_header(RODDO_SONICVERSE)
target_sources(RODDO_SONICVERSE PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_link_libraries(RODDO_SONICVERSE PRIVATE
    juce::juce_audio_utils
)
