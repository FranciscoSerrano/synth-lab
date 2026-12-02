// quantize: what bit depth does to a sound. A decaying 220 Hz tone (like a plucked
// note) rendered at full float precision, then rounded to 8 and 4 bits with no dither.
// Listen to the tail: as the note gets quieter, fewer steps are left to describe it and
// the error turns into a buzzy distortion that follows the pitch.
//
//   cmake --build --preset dev --target play_quantize   (plays float, 8-bit, 4-bit)

#include "study.h"
#include "wav_writer.h"

#include <cmath>
#include <cstdio>
#include <vector>

namespace
{
    constexpr std::uint32_t sampleRate = 48000;

    std::vector<float> pluck()
    {
        constexpr double seconds = 1.5;
        constexpr auto frames = static_cast<std::size_t> (seconds * sampleRate);
        std::vector<float> out (frames);
        for (std::size_t n = 0; n < frames; ++n)
        {
            const double t = static_cast<double> (n) / sampleRate;
            const double envelope = std::exp (-t * 3.0); // falls ~39 dB over 1.5 s
            out[n] = static_cast<float> (0.5 * envelope * std::sin (study::twoPi * 220.0 * t));
        }
        return out;
    }

    // Round to the nearest of 2^bits levels across [-1, 1). This is the whole of "bit depth".
    std::vector<float> quantize (std::vector<float> x, int bits)
    {
        const double steps = std::pow (2.0, bits - 1); // levels on each side of zero
        for (auto& s : x)
            s = static_cast<float> (std::round (s * steps) / steps);
        return x;
    }
}

int main (int argc, char** argv)
{
    const std::string path = argc > 1 ? argv[1] : "quantize.wav";

    const auto clean = pluck();
    const auto eight = quantize (clean, 8);
    const auto four = quantize (clean, 4);

    study::writeWav (study::variantPath (path, "float"), clean, 1, sampleRate);
    study::writeWav (study::variantPath (path, "8bit"), eight, 1, sampleRate);
    study::writeWav (study::variantPath (path, "4bit"), four, 1, sampleRate);

    std::vector<float> all;
    for (const auto* clip : { &clean, &eight, &four })
        study::appendWithGap (all, *clip, sampleRate / 2);
    study::writeWav (path, all, 1, sampleRate);

    std::printf ("wrote %s (float, 8-bit, 4-bit) and its 3 variants\n", path.c_str());
    return 0;
}
