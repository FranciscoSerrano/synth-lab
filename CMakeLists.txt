cmake_minimum_required(VERSION 3.25)

# Apple Silicon, this Mac only. Set before project(), like pamplejuce's PamplejuceMacOS.cmake.
set(CMAKE_OSX_ARCHITECTURES arm64 CACHE STRING "" FORCE)
set(CMAKE_OSX_DEPLOYMENT_TARGET "15.0" CACHE STRING "" FORCE)

list(APPEND CMAKE_MODULE_PATH
    "${CMAKE_CURRENT_SOURCE_DIR}/external/cmake-includes"
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(PamplejuceVersion) # reads ./VERSION into CURRENT_VERSION
include(CPM)
include(JUCEDefaults)

project(synth-lab VERSION ${CURRENT_VERSION} LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SYNTHLAB_PLUGINS "Configure the JUCE plugins (slower first configure)" ON)

# Defines pamplejuce_* functions and fetches Catch2 once for every test target.
include(PamplejuceFunctions)

set(SYNTHLAB_RENDER_DIR "${CMAKE_BINARY_DIR}/renders")
add_subdirectory(study)

if (SYNTHLAB_PLUGINS)
    add_subdirectory(external/JUCE)
    add_subdirectory(external/melatonin_inspector)
    include(SynthLabPlugin)
    add_subdirectory(plugins)
endif ()
