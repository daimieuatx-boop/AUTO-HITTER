cmake_minimum_required(VERSION 3.24)

project(AutoTuneLive
    VERSION 0.1.0
    DESCRIPTION "One-click Auto Tune LIVE app for Windows"
    LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    juce
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 7.0.12
)

FetchContent_MakeAvailable(juce)

juce_add_gui_app(AutoTuneLive
    PRODUCT_NAME "Auto Tune LIVE"
    COMPANY_NAME "Cursor Labs"
    BUNDLE_ID "com.cursorlabs.autotunelive"
)

target_sources(AutoTuneLive
    PRIVATE
        src/main.cpp
        src/app/AutoTuneApplication.cpp
        src/app/AutoTuneApplication.h
        src/ui/MainWindow.cpp
        src/ui/MainWindow.h
        src/ui/MainComponent.cpp
        src/ui/MainComponent.h
        src/audio/LiveAudioEngine.cpp
        src/audio/LiveAudioEngine.h
        src/dsp/PitchDetectorYIN.cpp
        src/dsp/PitchDetectorYIN.h
        src/dsp/KeyDetector.cpp
        src/dsp/KeyDetector.h
        src/dsp/AutoTuneProcessor.cpp
        src/dsp/AutoTuneProcessor.h
        src/dsp/ColorProcessors.cpp
        src/dsp/ColorProcessors.h
        src/model/AppState.h
)

target_compile_definitions(AutoTuneLive
    PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(AutoTuneLive
    PRIVATE
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
        juce::juce_recommended_lto_flags
)

juce_generate_juce_header(AutoTuneLive)

if (MINGW)
    # Work around MinGW/JUCE transitive include issue for memset symbols.
    target_compile_options(AutoTuneLive PRIVATE -include cstring)
endif()

