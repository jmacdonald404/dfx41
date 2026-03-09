#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

class RotaryKnob : public juce::Component
{
public:
    explicit RotaryKnob(const juce::String& labelText = "");
    void resized() override;

    juce::Slider slider;

private:
    juce::Label label;
};
