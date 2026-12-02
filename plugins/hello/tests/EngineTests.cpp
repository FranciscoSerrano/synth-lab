// Engine tests: no JUCE needed to exercise the engine itself. These are the
// first of ticket 10's standard set (finite output, determinism); later engines add
// tail decay, DC and aliasing checks.

#include "Engine.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <random>
#include <vector>

namespace
{
    std::vector<float> render (float gainDb, unsigned seed)
    {
        hello::Engine engine;
        engine.setParam (hello::ParamId::gain, gainDb);
        engine.prepare (48000.0, 64);

        std::mt19937 rng (seed);
        std::uniform_real_distribution<float> noise (-1.0f, 1.0f);
        std::vector<float> left (4800), right (4800);
        for (std::size_t i = 0; i < left.size(); ++i)
            left[i] = right[i] = noise (rng);

        engine.process (left.data(), right.data(), static_cast<int> (left.size()));
        return left;
    }
}

TEST_CASE ("Output stays finite across the parameter range", "[engine]")
{
    const auto& spec = hello::params[0];
    for (float db = spec.min; db <= spec.max; db += 6.0f)
        for (float sample : render (db, 1))
            REQUIRE (std::isfinite (sample));
}

TEST_CASE ("Same input gives the same output", "[engine]")
{
    CHECK (render (-6.0f, 7) == render (-6.0f, 7));
}

TEST_CASE ("Gain smoothing settles on the target", "[engine]")
{
    hello::Engine engine;
    engine.prepare (48000.0, 64);
    engine.setParam (hello::ParamId::gain, -20.0f);

    std::vector<float> left (4800, 1.0f), right (4800, 1.0f); // 100 ms = 10 time constants
    engine.process (left.data(), right.data(), static_cast<int> (left.size()));

    CHECK (left.front() > 0.5f); // no instant jump
    CHECK (left.back() == Catch::Approx (0.1f).margin (1e-4));
}

// Real-time rule (Concepts note 02): hosts may call process() with any block size up
// to the one given to prepare(), including 1 and sizes that change every call. The
// output must not depend on how the audio was chopped into blocks.
TEST_CASE ("Output does not depend on block size", "[engine][realtime]")
{
    auto renderInBlocks = [] (std::initializer_list<int> pattern) {
        hello::Engine engine;
        engine.prepare (48000.0, 512);
        engine.setParam (hello::ParamId::gain, -12.0f);

        std::vector<float> left (4800, 1.0f), right (4800, 1.0f);
        int start = 0;
        while (start < static_cast<int> (left.size()))
            for (int size : pattern)
            {
                const int n = std::min (size, static_cast<int> (left.size()) - start);
                if (n <= 0)
                    break;
                engine.process (left.data() + start, right.data() + start, n);
                start += n;
            }
        return left;
    };

    const auto reference = renderInBlocks ({ 512 });
    CHECK (renderInBlocks ({ 1 }) == reference);
    CHECK (renderInBlocks ({ 7, 64, 1, 300 }) == reference);
}
