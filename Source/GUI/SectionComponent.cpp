#include "SectionComponent.h"

SectionComponent::SectionComponent(const juce::String& title)
    : sectionTitle(title)
{
}

void SectionComponent::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    // Section background
    g.setColour(juce::Colour(0xff222244));
    g.fillRoundedRectangle(bounds, 4.0f);

    // Section border
    g.setColour(juce::Colour(0xff444466));
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

    // Title
    g.setColour(juce::Colour(0xff4cc9f0));
    g.setFont(juce::FontOptions(12.0f));
    g.drawText(sectionTitle, bounds.removeFromTop(static_cast<float>(titleHeight)).reduced(8.0f, 0.0f),
               juce::Justification::centredLeft);
}

void SectionComponent::resized()
{
}

juce::Rectangle<int> SectionComponent::getContentArea() const
{
    return getLocalBounds().reduced(padding).withTrimmedTop(titleHeight);
}
