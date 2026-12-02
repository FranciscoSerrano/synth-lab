#include "Engine.h"

#include <cmath>

namespace hello
{
    void Engine::prepare (double sampleRate, int /*maxBlockSize*/)
    {
        constexpr double smoothingSeconds = 0.010;
        smoothing_ = static_cast<float> (std::exp (-1.0 / (smoothingSeconds * sampleRate)));
        gain_ = targetGain_;
    }

    void Engine::setParam (ParamId id, float value)
    {
        switch (id)
        {
            case ParamId::gain:
                targetGain_ = std::pow (10.0f, value / 20.0f);
                break;
            case ParamId::count:
                break;
        }
    }

    void Engine::process (float* left, float* right, int numSamples)
    {
        for (int i = 0; i < numSamples; ++i)
        {
            gain_ = targetGain_ + smoothing_ * (gain_ - targetGain_);
            left[i] *= gain_;
            right[i] *= gain_;
        }
    }
}
