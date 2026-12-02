#pragma once

// The parameter spec for Study Hello. It mirrors the tutorial's parameter table
// (chapter 2) and is the single list the JUCE layer, the tests and the render
// program read. No JUCE here.

#include <array>
#include <cstddef>
#include <string_view>

namespace hello
{
    enum class ParamId : std::size_t
    {
        gain,
        count
    };

    struct ParamSpec
    {
        ParamId id;
        std::string_view key; // stable id for host automation and saved state; never rename
        std::string_view name;
        float min;
        float max;
        float defaultValue;
        float skew; // JUCE NormalisableRange skew: 1 = linear
        std::string_view unit;
    };

    inline constexpr std::array<ParamSpec, static_cast<std::size_t> (ParamId::count)> params { {
        { ParamId::gain, "gain", "Gain", -60.0f, 12.0f, 0.0f, 1.0f, "dB" },
    } };
}
