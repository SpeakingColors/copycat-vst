cmake_minimum_required(VERSION 3.22)
project(copycat VERSION 0.2.2 LANGUAGES C CXX)

include(FetchContent)
FetchContent_Declare(juce GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.16-security GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(juce)
FetchContent_Declare(cat_ui GIT_REPOSITORY https://github.com/SpeakingColors/cat-ui GIT_TAG 70a235c3f3f776b9c88fdafc9f8453554aae7de2)
FetchContent_MakeAvailable(cat_ui)

juce_add_binary_data(S87Fonts HEADER_NAME S87Fonts.h NAMESPACE s87fonts SOURCES assets/fonts/BarlowCondensed-SemiBold.ttf assets/fonts/BarlowCondensed-Bold.ttf assets/fonts/JetBrainsMono-Regular.ttf)
set_target_properties(S87Fonts PROPERTIES POSITION_INDEPENDENT_CODE ON)
juce_add_plugin(Copycat
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/packaging/icon/copycat-512.png" ICON_SMALL "${CMAKE_CURRENT_SOURCE_DIR}/packaging/icon/copycat-256.png"
    COMPANY_NAME "Studio 87"
    PLUGIN_MANUFACTURER_CODE Spco
    PLUGIN_CODE Cpct
    FORMATS VST3 Standalone
    PRODUCT_NAME "Copycat"
    IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE)
target_sources(Copycat PRIVATE src/Plugins.cpp src/copycat/Copycat.cpp src/copycat/CopycatEditor.cpp)
target_include_directories(Copycat PRIVATE src)
target_compile_definitions(Copycat PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(Copycat PRIVATE S87Fonts cat_ui juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
