#pragma once

// Study Hello's engine: a smoothed stereo gain. Plain C++, no JUCE, so the
// plugin, the Catch2 tests and the render program all drive the same code.

#include "params.h"

namespace hello
{
    class Engine
    {
    public:
        void prepare (double sampleRate, int maxBlockSize);
        void setParam (ParamId id, float value);
        void process (float* left, float* right, int numSamples);

    private:
        float targetGain_ = 1.0f;
        float gain_ = 1.0f;
        float smoothing_ = 0.0f; // one-pole coefficient, set in prepare()
    };
}
