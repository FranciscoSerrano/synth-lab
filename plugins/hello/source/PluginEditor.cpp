#include "PluginEditor.h"

PluginEditor::PluginEditor (PluginProcessor& p)
    : AudioProcessorEditor (&p), generic (p)
{
    addAndMakeVisible (generic);
    addAndMakeVisible (inspectButton);

    inspectButton.onClick = [this] {
        if (! inspector)
        {
            inspector = std::make_unique<melatonin::Inspector> (*this);
            inspector->onClose = [this]() { inspector.reset(); };
        }
        inspector->setVisible (true);
    };

    setSize (400, 200);
}

void PluginEditor::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
}

void PluginEditor::resized()
{
    auto area = getLocalBounds().reduced (8);
    inspectButton.setBounds (area.removeFromBottom (32).withSizeKeepingCentre (140, 28));
    generic.setBounds (area);
}
