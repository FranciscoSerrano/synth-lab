// nyquist_sweep: a pure sine whose frequency rises linearly from 1 kHz to 47 kHz over
// 5 s, sampled at 48 kHz with no protection. Up to 24 kHz (Nyquist, at 2.5 s) the
// pitch rises. Past that the samples can't tell f from 48 kHz - f, so what you hear
// turns round and falls back to 1 kHz: aliasing, with nothing but a sine wave.
// (Above ~16 kHz most adults hear little, so expect a quiet gap in the middle.)
//
//   cmake --build --preset dev --target play_nyquist_sweep

#include "study.h"
#include "wav_writer.h"

#include <cmath>
#include <cstdio>
#include <vector>

int main (int argc, char** argv)
{
    const char* path = argc > 1 ? argv[1] : "nyquist_sweep.wav";

    constexpr std::uint32_t sampleRate = 48000;
    constexpr double seconds = 5.0;
    constexpr double f0 = 1000.0;
    constexpr double f1 = 47000.0;
    constexpr auto frames = static_cast<std::size_t> (seconds * sampleRate);

    std::vector<float> out (frames);
    double phase = 0.0; // in cycles
    for (std::size_t n = 0; n < frames; ++n)
    {
        const double t = static_cast<double> (n) / frames;
        const double f = f0 + (f1 - f0) * t;
        out[n] = static_cast<float> (0.25 * std::sin (study::twoPi * phase));
        phase += f / sampleRate;
        phase -= std::floor (phase);
    }

    study::writeWav (path, out, 1, sampleRate);
    std::printf ("wrote %s\n", path);
    return 0;
}
