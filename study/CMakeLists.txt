# Level 2 of the loop: small command-line programs that render a WAV file.
# Each study_program(<name> ...) gets two targets:
#   <name>       the executable: ./build/study/<name> <out.wav>
#   play_<name>  builds it, renders build/renders/<name>.wav, then plays it with afplay

add_library(study_common INTERFACE)
target_include_directories(study_common INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/common")
target_compile_features(study_common INTERFACE cxx_std_23)
target_compile_options(study_common INTERFACE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)

file(MAKE_DIRECTORY "${SYNTHLAB_RENDER_DIR}")

# Also used by synthlab_add_plugin for each plugin's render program.
function(study_program name)
    add_executable(${name} ${ARGN})
    target_link_libraries(${name} PRIVATE study_common)

    set(wav "${SYNTHLAB_RENDER_DIR}/${name}.wav")
    add_custom_target(play_${name}
        COMMAND ${name} "${wav}"
        COMMAND afplay "${wav}"
        DEPENDS ${name}
        USES_TERMINAL
        VERBATIM
        COMMENT "Rendering and playing ${wav}")
endfunction()

study_program(hello_sine hello_sine/main.cpp)

# Concepts Part 0 (one folder per concept note: study/NN_<slug>/)
study_program(quantize 01_sampling/quantize.cpp)
study_program(nyquist_sweep 01_sampling/nyquist_sweep.cpp)
study_program(zipper 04_smoothing/zipper.cpp)
