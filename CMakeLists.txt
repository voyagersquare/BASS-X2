cmake_minimum_required(VERSION 3.22)

project(BASS_X2 VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Ensure static CRT on Windows for rock-solid zero-dependency Windows 11 VST3 deployment
if (MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

include(FetchContent)

option(BASSX2_BUILD_TESTS "Build headless DSP and UI verification tool" ON)

# Fetch JUCE 8.0.9 (supports VST3 SDK natively with zero external setup)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.9
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(JUCE)

# Embed all Blender-rendered 3D hardware UI assets directly inside the VST3 binary
juce_add_binary_data(BassX2Assets
    NAMESPACE BassX2Assets
    SOURCES
        assets/ui/bg_panel.png
        assets/ui/knob_large_strip.png
        assets/ui/knob_medium_strip.png
        assets/ui/knob_fx_strip.png
        assets/ui/toggle_off.png
        assets/ui/toggle_on.png
        assets/ui/pad_sat_off.png
        assets/ui/pad_sat_on.png
        assets/ui/pad_dist_off.png
        assets/ui/pad_dist_on.png
        assets/ui/pad_chorus_off.png
        assets/ui/pad_chorus_on.png
        assets/ui/pad_phaser_off.png
        assets/ui/pad_phaser_on.png
)

set_target_properties(BassX2Assets PROPERTIES POSITION_INDEPENDENT_CODE TRUE)

juce_add_plugin(BASS_X2
    COMPANY_NAME               "VoyagerSquare Audio"
    COMPANY_WEBSITE            "https://github.com/voyagersquare/BASS-X2"
    PLUGIN_MANUFACTURER_CODE   "VsqA"
    PLUGIN_CODE                "BsX2"
    IS_SYNTH                   TRUE
    NEEDS_MIDI_INPUT           TRUE
    NEEDS_MIDI_OUTPUT          FALSE
    IS_MIDI_EFFECT             FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD    FALSE
    PRODUCT_NAME               "BASS-X2"
    VST3_CATEGORIES            "Instrument" "Synth" "Bass"
    FORMATS                    VST3 Standalone
)

target_sources(BASS_X2
    PRIVATE
        src/PluginProcessor.cpp
        src/PluginEditor.cpp
        src/presets/FactoryPresets.cpp
)

target_include_directories(BASS_X2
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_definitions(BASS_X2
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_REPORT_APP_USAGE=0
        JUCE_MODAL_LOOPS_PERMITTED=0
        DONT_SET_USING_JUCE_NAMESPACE=1
)

target_link_libraries(BASS_X2
    PRIVATE
        BassX2Assets
        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_dsp
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

if (BASSX2_BUILD_TESTS)
    juce_add_console_app(VerifyBassX2 PRODUCT_NAME "VerifyBassX2")
    target_sources(VerifyBassX2
        PRIVATE
            tests/VerifyBassX2.cpp
            src/PluginProcessor.cpp
            src/PluginEditor.cpp
            src/presets/FactoryPresets.cpp
    )
    target_include_directories(VerifyBassX2 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_compile_definitions(VerifyBassX2
        PRIVATE
            JUCE_WEB_BROWSER=0
            JUCE_USE_CURL=0
            JUCE_VST3_CAN_REPLACE_VST2=0
            JUCE_DISPLAY_SPLASH_SCREEN=0
            JUCE_REPORT_APP_USAGE=0
            DONT_SET_USING_JUCE_NAMESPACE=1
    )
    target_link_libraries(VerifyBassX2
        PRIVATE
            BassX2Assets
            juce::juce_audio_utils
            juce::juce_audio_processors
            juce::juce_dsp
            juce::juce_gui_extra
            juce::juce_recommended_config_flags
    )
endif()
