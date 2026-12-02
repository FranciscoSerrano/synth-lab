#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
    // Builds the APVTS layout from the engine's parameter spec, so params.h stays the only list.
    juce::AudioProcessorValueTreeState::ParameterLayout makeLayout()
    {
        juce::AudioProcessorValueTreeState::ParameterLayout layout;
        for (const auto& p : hello::params)
        {
            const juce::String key (p.key.data(), p.key.size());
            const juce::String name (p.name.data(), p.name.size());
            const juce::String unit (p.unit.data(), p.unit.size());
            layout.add (std::make_unique<juce::AudioParameterFloat> (
                juce::ParameterID { key, 1 },
                name,
                juce::NormalisableRange<float> (p.min, p.max, 0.0f, p.skew),
                p.defaultValue,
                juce::AudioParameterFloatAttributes().withLabel (unit)));
        }
        return layout;
    }
}

PluginProcessor::PluginProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      state (*this, nullptr, "state", makeLayout())
{
    for (const auto& p : hello::params)
    {
        auto* value = state.getRawParameterValue (juce::String (p.key.data(), p.key.size()));
        jassert (value != nullptr);
        paramValues[static_cast<std::size_t> (p.id)] = value;
    }
}

void PluginProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    for (const auto& p : hello::params)
        engine.setParam (p.id, paramValues[static_cast<std::size_t> (p.id)]->load());
    engine.prepare (sampleRate, samplesPerBlock);
}

bool PluginProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo();
}

void PluginProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    for (const auto& p : hello::params)
        engine.setParam (p.id, paramValues[static_cast<std::size_t> (p.id)]->load (std::memory_order_relaxed));

    engine.process (buffer.getWritePointer (0), buffer.getWritePointer (1), buffer.getNumSamples());
}

juce::AudioProcessorEditor* PluginProcessor::createEditor()
{
    return new PluginEditor (*this);
}

void PluginProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = state.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void PluginProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes); xml && xml->hasTagName (state.state.getType()))
        state.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PluginProcessor();
}
