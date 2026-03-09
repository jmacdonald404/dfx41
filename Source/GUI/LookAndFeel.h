#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

class DFX41LookAndFeel : public juce::LookAndFeel_V4
{
public:
    DFX41LookAndFeel();

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider& slider) override;

    void drawButtonBackground(juce::Graphics& g, juce::Button& button,
                              const juce::Colour& backgroundColour,
                              bool shouldDrawButtonAsHighlighted,
                              bool shouldDrawButtonAsDown) override;

    void drawComboBox(juce::Graphics& g, int width, int height, bool isButtonDown,
                      int buttonX, int buttonY, int buttonW, int buttonH,
                      juce::ComboBox& box) override;

    static constexpr auto bgColour      = 0xff1a1a2e;
    static constexpr auto textColour    = 0xffeaeaea;
    static constexpr auto accentColour  = 0xff4cc9f0;
    static constexpr auto dimColour     = 0xff444466;
    static constexpr auto sectionBg     = 0xff222244;
};
