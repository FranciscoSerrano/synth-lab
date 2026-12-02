// hello_sine: the smallest study program. Two seconds of a 440 Hz sine at -12 dBFS,
// with 10 ms linear fades so the start and end don't click.
//
//   cmake --build --preset dev --target play_hello_sine

#include "wav_writer.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <numbers>
#include <vector>

int main (int argc, char** argv)
{
    const char* path = argc > 1 ? argv[1] : "hello_sine.wav";

    constexpr std::uint32_t sampleRate = 48000;
    constexpr double frequency = 440.0;
    constexpr double seconds = 2.0;
    constexpr double fadeSeconds = 0.010;
    const double gain = std::pow (10.0, -12.0 / 20.0);

    constexpr auto frames = static_cast<std::size_t> (seconds * sampleRate);
    constexpr auto fadeFrames = static_cast<std::size_t> (fadeSeconds * sampleRate);
    std::vector<float> samples (frames);

    // Phase accumulator in cycles (0..1), the same shape every oscillator later in the curriculum uses.
    double phase = 0.0;
    const double increment = frequency / sampleRate;

    for (std::size_t n = 0; n < frames; ++n)
    {
        const std::size_t edge = std::min (n, frames - 1 - n);
        const double fade = edge < fadeFrames ? static_cast<double> (edge) / fadeFrames : 1.0;

        samples[n] = static_cast<float> (gain * fade * std::sin (2.0 * std::numbers::pi * phase));

        phase += increment;
        phase -= std::floor (phase);
    }

    study::writeWav (path, samples, 1, sampleRate);
    std::printf ("wrote %s (%zu frames, %u Hz)\n", path, frames, sampleRate);
    return 0;
}
