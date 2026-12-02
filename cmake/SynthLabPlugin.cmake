# synthlab_add_plugin: one call per tutorial plugin, so plugins/<name>/CMakeLists.txt stays short.
# It is pamplejuce's top-level CMakeLists.txt turned into a function, with the naming
# rules from the Wayfinder map: product "Study <Name>", company "Sisko", AU + Standalone.
#
#   synthlab_add_plugin(NAME Sala CODE Sala [SYNTH])
#
# Targets made (for NAME Hello):
#   StudyHello_Standalone   the app, the main debug target
#   StudyHello_AU           the AU, copied to ~/Library/Audio/Plug-Ins/Components after build
#   StudyHello_Tests        Catch2 tests from ./tests (if the folder has any .cpp)
#   hello_engine            the JUCE-free engine from ./engine (static lib, or header-only)
#   hello_render            study program from ./render/main.cpp, plus play_hello_render
# Sources are globbed from ./source, assets (if any) from ./assets. juce_dsp is
# deliberately not linked: the DSP is ours.

function(synthlab_add_plugin)
    cmake_parse_arguments(ARG "SYNTH" "NAME;CODE" "" ${ARGN})
    if (NOT ARG_NAME OR NOT ARG_CODE)
        message(FATAL_ERROR "synthlab_add_plugin needs NAME and CODE (4 chars, one uppercase)")
    endif ()

    set(target "Study${ARG_NAME}")
    set(shared "${target}_Shared")
    string(TOLOWER "${ARG_NAME}" lower)
    set(engine "${lower}_engine")
    set(dir "${CMAKE_CURRENT_SOURCE_DIR}")

    if (ARG_SYNTH)
        set(synth_args IS_SYNTH TRUE NEEDS_MIDI_INPUT TRUE)
        set(au_type kAudioUnitType_MusicDevice)
    else ()
        set(synth_args IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE)
        set(au_type kAudioUnitType_Effect)
    endif ()

    juce_add_plugin(${target}
        PRODUCT_NAME "Study ${ARG_NAME}" # no colon: it trips a JUCE assertion (ticket 03)
        COMPANY_NAME "Sisko"
        BUNDLE_ID "com.sisko.study.${lower}"
        PLUGIN_MANUFACTURER_CODE Sisk
        PLUGIN_CODE ${ARG_CODE}
        FORMATS Standalone AU
        AU_MAIN_TYPE ${au_type}
        ${synth_args}
        COPY_PLUGIN_AFTER_BUILD TRUE)

    # SharedCode pattern from pamplejuce: plugin and tests compile the same sources
    # without ODR clashes.
    add_library(${shared} INTERFACE)
    pamplejuce_shared_code_defaults(TARGET ${shared})

    file(GLOB_RECURSE sources CONFIGURE_DEPENDS "${dir}/source/*.cpp" "${dir}/source/*.h")
    target_sources(${shared} INTERFACE ${sources})
    target_include_directories(${shared} INTERFACE "${dir}/source")

    target_compile_definitions(${shared} INTERFACE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        CMAKE_BUILD_TYPE="${CMAKE_BUILD_TYPE}"
        VERSION="${CURRENT_VERSION}"
        PRODUCT_NAME_WITHOUT_VERSION="Study ${ARG_NAME}")

    target_link_libraries(${shared} INTERFACE
        melatonin_inspector
        juce_audio_utils
        juce_audio_processors
        juce_gui_basics
        juce_gui_extra
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

    # The engine: plain C++23, no JUCE (ticket 10). Shared by the plugin, its tests
    # and the render program.
    file(GLOB engine_sources CONFIGURE_DEPENDS "${dir}/engine/*.cpp")
    if (engine_sources)
        add_library(${engine} STATIC ${engine_sources})
        target_include_directories(${engine} PUBLIC "${dir}/engine")
        target_compile_features(${engine} PUBLIC cxx_std_23)
        target_compile_options(${engine} PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
        target_link_libraries(${shared} INTERFACE ${engine})
    elseif (EXISTS "${dir}/engine")
        add_library(${engine} INTERFACE)
        target_include_directories(${engine} INTERFACE "${dir}/engine")
        target_compile_features(${engine} INTERFACE cxx_std_23)
        target_link_libraries(${shared} INTERFACE ${engine})
    endif ()

    if (EXISTS "${dir}/render/main.cpp" AND TARGET ${engine})
        study_program(${lower}_render "${dir}/render/main.cpp")
        target_link_libraries(${lower}_render PRIVATE ${engine})
    endif ()

    file(GLOB asset_files "${dir}/assets/*")
    list(FILTER asset_files EXCLUDE REGEX "/\\.DS_Store$")
    if (asset_files)
        pamplejuce_add_assets(TARGET ${target}_Assets DIRECTORY "${dir}/assets")
        target_link_libraries(${shared} INTERFACE ${target}_Assets)
    endif ()

    target_link_libraries(${target} PRIVATE ${shared})

    file(GLOB test_files "${dir}/tests/*.cpp")
    if (test_files)
        pamplejuce_add_tests(
            TARGET ${target}_Tests
            DIRECTORY "${dir}/tests"
            PLUGIN_TARGET ${target}
            SHARED_CODE ${shared}
            SOURCE_INCLUDE_DIR "${dir}/source")
    endif ()
endfunction()
