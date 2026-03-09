#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

class SectionComponent : public juce::Component
{
public:
    explicit SectionComponent(const juce::String& title);
    void paint(juce::Graphics& g) override;
    void resized() override;

    juce::Rectangle<int> getContentArea() const;

private:
    juce::String sectionTitle;
    static constexpr int titleHeight = 20;
    static constexpr int padding = 4;
};
