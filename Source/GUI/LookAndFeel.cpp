#include "LookAndFeel.h"

DFX41LookAndFeel::DFX41LookAndFeel()
{
    setColour(juce::Slider::thumbColourId,           juce::Colour(accentColour));
    setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(accentColour));
    setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(dimColour));
    setColour(juce::Label::textColourId,              juce::Colour(textColour));
    setColour(juce::ComboBox::backgroundColourId,     juce::Colour(sectionBg));
    setColour(juce::ComboBox::textColourId,           juce::Colour(textColour));
    setColour(juce::ComboBox::outlineColourId,        juce::Colour(dimColour));
    setColour(juce::PopupMenu::backgroundColourId,    juce::Colour(bgColour));
    setColour(juce::PopupMenu::textColourId,          juce::Colour(textColour));
    setColour(juce::PopupMenu::highlightedBackgroundColourId, juce::Colour(accentColour));
    setColour(juce::TextButton::buttonColourId,       juce::Colour(sectionBg));
    setColour(juce::TextButton::buttonOnColourId,     juce::Colour(accentColour));
    setColour(juce::TextButton::textColourOffId,      juce::Colour(textColour));
    setColour(juce::TextButton::textColourOnId,       juce::Colour(bgColour));
}

void DFX41LookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                         juce::Slider&)
{
    auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat().reduced(4.0f);
    auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;
    auto centreX = bounds.getCentreX();
    auto centreY = bounds.getCentreY();
    auto arcRadius = radius - 4.0f;

    // Background arc
    juce::Path bgArc;
    bgArc.addCentredArc(centreX, centreY, arcRadius, arcRadius, 0.0f,
                         rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(juce::Colour(dimColour));
    g.strokePath(bgArc, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved,
                                              juce::PathStrokeType::rounded));

    // Value arc
    auto toAngle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
    juce::Path valueArc;
    valueArc.addCentredArc(centreX, centreY, arcRadius, arcRadius, 0.0f,
                            rotaryStartAngle, toAngle, true);
    g.setColour(juce::Colour(accentColour));
    g.strokePath(valueArc, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved,
                                                 juce::PathStrokeType::rounded));

    // Thumb dot
    auto thumbRadius = 4.0f;
    juce::Point<float> thumbPoint(
        centreX + (arcRadius - 2.0f) * std::cos(toAngle - juce::MathConstants<float>::halfPi),
        centreY + (arcRadius - 2.0f) * std::sin(toAngle - juce::MathConstants<float>::halfPi));

    g.setColour(juce::Colour(textColour));
    g.fillEllipse(juce::Rectangle<float>(thumbRadius * 2.0f, thumbRadius * 2.0f)
                      .withCentre(thumbPoint));
}

void DFX41LookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                              const juce::Colour&,
                                              bool shouldDrawButtonAsHighlighted,
                                              bool)
{
    auto bounds = button.getLocalBounds().toFloat().reduced(1.0f);
    auto baseColour = button.getToggleState() ? juce::Colour(accentColour) : juce::Colour(sectionBg);

    if (shouldDrawButtonAsHighlighted)
        baseColour = baseColour.brighter(0.1f);

    g.setColour(baseColour);
    g.fillRoundedRectangle(bounds, 4.0f);

    g.setColour(juce::Colour(dimColour));
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
}

void DFX41LookAndFeel::drawComboBox(juce::Graphics& g, int width, int height, bool,
                                     int, int, int, int, juce::ComboBox&)
{
    auto bounds = juce::Rectangle<int>(0, 0, width, height).toFloat().reduced(1.0f);
    g.setColour(juce::Colour(sectionBg));
    g.fillRoundedRectangle(bounds, 4.0f);
    g.setColour(juce::Colour(dimColour));
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
}
