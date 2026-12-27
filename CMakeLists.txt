cmake_minimum_required(VERSION 3.22)
project(MrM VERSION 0.7.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()
if(MSVC)
    # Runtime embutido: o .vst3 funciona sem instalar o VC++ Redistributable.
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

include(FetchContent)
FetchContent_Declare(
    JUCE
    URL https://github.com/juce-framework/JUCE/archive/refs/tags/8.0.9.tar.gz)
FetchContent_MakeAvailable(JUCE)

if(APPLE)
    set(MRM_FORMATS VST3 AU Standalone)
else()
    set(MRM_FORMATS VST3 Standalone)
endif()

juce_add_plugin(MrM
    COMPANY_NAME "Gabriel"
    PLUGIN_MANUFACTURER_CODE Gabr
    PLUGIN_CODE Mnmg
    FORMATS ${MRM_FORMATS}
    PRODUCT_NAME "Mr. M"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    VST3_CATEGORIES "Instrument|Synth"
    COPY_PLUGIN_AFTER_BUILD FALSE)

juce_generate_juce_header(MrM)

target_sources(MrM PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
    Source/Engine.h)

target_compile_definitions(MrM PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(MrM
    PRIVATE juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)

# Ferramentas sem JUCE: testes do motor e renderizacao de demos em WAV.
option(MRM_BUILD_TOOLS "Build engine tests and demo renderer" ON)
if(MRM_BUILD_TOOLS)
    enable_testing()
    add_executable(engine_test tests/engine_test.cpp)
    target_include_directories(engine_test PRIVATE Source)
    add_test(NAME engine COMMAND engine_test)

    add_executable(render_demo tools/render_demo.cpp)
    target_include_directories(render_demo PRIVATE Source)

    add_executable(snapshot tools/snapshot.cpp
        Source/PluginProcessor.cpp Source/PluginEditor.cpp)
    target_link_libraries(snapshot PRIVATE juce::juce_audio_utils)
    target_compile_definitions(snapshot PRIVATE
        JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_STANDALONE_APPLICATION=1)
endif()
