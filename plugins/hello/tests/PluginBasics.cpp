#include <PluginProcessor.h>
#include <catch2/catch_test_macros.hpp>

TEST_CASE ("Plugin instance", "[instance]")
{
    PluginProcessor plugin;

    CHECK (plugin.getName() == "Study Hello");
    // Steinberg's VST3 validator fails plugins whose programs have no name
    CHECK (plugin.getProgramName (0).isNotEmpty());
}

TEST_CASE ("Pass-through leaves audio untouched", "[dsp]")
{
    PluginProcessor plugin;
    plugin.prepareToPlay (48000.0, 64);

    juce::AudioBuffer<float> buffer (2, 64);
    for (int ch = 0; ch < 2; ++ch)
        for (int i = 0; i < 64; ++i)
            buffer.setSample (ch, i, 0.25f);

    juce::MidiBuffer midi;
    plugin.processBlock (buffer, midi);

    CHECK (buffer.getSample (0, 63) == 0.25f);
    CHECK (buffer.getSample (1, 0) == 0.25f);
}
