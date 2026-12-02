// zipper: why parameters need smoothing. A 110 Hz sine whose gain is "turned" from
// -40 dB to 0 dB and back over 2 s, the way a host delivers a knob move: one new value
// per 256-sample block. Three ways to apply it:
//
//   step     jump to the new value at each block start      -> zipper noise
//   ramp     ramp linearly across each block (MI's stmlib ParameterInterpolator)
//   onepole  per-sample one-pole lowpass toward the target  (stmlib's ONE_POLE)
//
//   cmake --build --preset dev --target play_zipper   (plays step, ramp, onepole)

#include "study.h"
#include "wav_writer.h"

#include <cmath>
#include <cstdio>
#include <vector>

namespace
{
    constexpr std::uint32_t sampleRate = 48000;
    constexpr std::size_t block = 256;
    constexpr std::size_t frames = 2 * sampleRate;

    // The host's view: the knob position (in dB) once per block, a triangle -40 -> 0 -> -40.
    float knobDb (std::size_t blockIndex)
    {
        const double t = static_cast<double> (blockIndex * block) / frames; // 0..1
        const double tri = t < 0.5 ? 2.0 * t : 2.0 - 2.0 * t;
        return static_cast<float> (-40.0 + 40.0 * tri);
    }

    enum class Mode
    {
        step,
        ramp,
        onepole
    };

    std::vector<float> render (Mode mode)
    {
        std::vector<float> out (frames);
        float gain = study::dbToGain (knobDb (0));
        const float coefficient = 1.0f - std::exp (-1.0f / (0.005f * sampleRate)); // 5 ms time constant

        for (std::size_t b = 0; b * block < frames; ++b)
        {
            const float target = study::dbToGain (knobDb (b));
            const float increment = (target - gain) / static_cast<float> (block);

            for (std::size_t i = 0; i < block; ++i)
            {
                const std::size_t n = b * block + i;
                switch (mode)
                {
                    case Mode::step:
                        gain = target;
                        break;
                    case Mode::ramp:
                        gain += increment;
                        break;
                    case Mode::onepole:
                        gain += coefficient * (target - gain);
                        break;
                }
                const double t = static_cast<double> (n) / sampleRate;
                out[n] = static_cast<float> (gain * 0.5 * std::sin (study::twoPi * 110.0 * t));
            }
        }
        return out;
    }
}

int main (int argc, char** argv)
{
    const std::string path = argc > 1 ? argv[1] : "zipper.wav";

    const auto step = render (Mode::step);
    const auto ramp = render (Mode::ramp);
    const auto onepole = render (Mode::onepole);

    study::writeWav (study::variantPath (path, "step"), step, 1, sampleRate);
    study::writeWav (study::variantPath (path, "ramp"), ramp, 1, sampleRate);
    study::writeWav (study::variantPath (path, "onepole"), onepole, 1, sampleRate);

    std::vector<float> all;
    for (const auto* clip : { &step, &ramp, &onepole })
        study::appendWithGap (all, *clip, sampleRate / 2);
    study::writeWav (path, all, 1, sampleRate);

    std::printf ("wrote %s (step, ramp, onepole) and its 3 variants\n", path.c_str());
    return 0;
}
