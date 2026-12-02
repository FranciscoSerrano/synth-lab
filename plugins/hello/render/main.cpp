// hello_render: drives the Study Hello engine without JUCE. A 440 Hz sine whose
// gain jumps from 0 dB to -24 dB halfway; the engine's smoothing removes the click.
//
//   cmake --build --preset dev --target play_hello_render

#include "Engine.h"
#include "wav_writer.h"

#include <cmath>
#include <cstdio>
#include <numbers>
#include <vector>

int main (int argc, char** argv)
{
    const char* path = argc > 1 ? argv[1] : "hello_render.wav";

    constexpr std::uint32_t sampleRate = 48000;
    constexpr int block = 64;
    constexpr std::size_t frames = 2 * sampleRate;

    std::vector<float> left (frames), right (frames);
    for (std::size_t n = 0; n < frames; ++n)
        left[n] = right[n] = 0.25f * static_cast<float> (std::sin (2.0 * std::numbers::pi * 440.0 * static_cast<double> (n) / sampleRate));

    hello::Engine engine;
    engine.prepare (sampleRate, block);
    engine.setParam (hello::ParamId::gain, 0.0f);

    for (std::size_t start = 0; start < frames; start += block)
    {
        if (start == frames / 2)
            engine.setParam (hello::ParamId::gain, -24.0f);
        engine.process (left.data() + start, right.data() + start, block);
    }

    std::vector<float> interleaved (2 * frames);
    for (std::size_t n = 0; n < frames; ++n)
    {
        interleaved[2 * n] = left[n];
        interleaved[2 * n + 1] = right[n];
    }

    study::writeWav (path, interleaved, 2, sampleRate);
    std::printf ("wrote %s\n", path);
    return 0;
}
