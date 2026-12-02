#pragma once

// Helpers shared by study programs: output paths for A/B variants, and joining
// variants into one file (with silence between) so play_<name> plays them in order.

#include <cmath>
#include <cstddef>
#include <numbers>
#include <string>
#include <vector>

namespace study
{
    inline constexpr double twoPi = 2.0 * std::numbers::pi;

    // "build/renders/quantize.wav" + "8bit" -> "build/renders/quantize-8bit.wav"
    inline std::string variantPath (const std::string& base, const std::string& variant)
    {
        const auto dot = base.rfind ('.');
        const auto stem = dot == std::string::npos ? base : base.substr (0, dot);
        return stem + "-" + variant + ".wav";
    }

    inline void appendWithGap (std::vector<float>& out, const std::vector<float>& clip, std::size_t gapFrames)
    {
        out.insert (out.end(), clip.begin(), clip.end());
        out.insert (out.end(), gapFrames, 0.0f);
    }

    inline float dbToGain (double db) { return static_cast<float> (std::pow (10.0, db / 20.0)); }
}
