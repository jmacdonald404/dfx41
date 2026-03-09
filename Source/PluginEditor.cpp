#include "PluginEditor.h"

DFX41AudioProcessorEditor::DFX41AudioProcessorEditor(DFX41AudioProcessor& p)
    : AudioProcessorEditor(&p),
      processorRef(p),
      eqLowGain("Lo Gain"), eqLowFreq("Lo Freq"), eqMidGain("Mid Gain"), eqMidFreq("Mid Freq"),
      eqMidQ("Mid Q"), eqHighGain("Hi Gain"), eqHighFreq("Hi Freq"), eqWidthKnob("Width"),
      chorusRate("Rate"), chorusDepth("Depth"), chorusMixKnob("Mix"), chorusWidthKnob("Width"),
      delayTime("Time"), delayFeedback("Feedback"), delayModRate("Mod Rate"), delayModDepth("Mod Depth"),
      delayFilterKnob("Filter"), delayMixKnob("Mix"), delayWidthKnob("Width"),
      reverbDecay("Decay"), reverbSize("Size"), reverbDamping("Damping"),
      reverbModRate("Mod Rate"), reverbModDepth("Mod Depth"),
      reverbShimmerKnob("Shimmer"), reverbPreDelayKnob("Pre-dly"), reverbMixKnob("Mix"), reverbWidthKnob("Width")
{
    setLookAndFeel(&lookAndFeel);
    setSize(720, 620);

    auto& apvts = processorRef.apvts;

    // EQ
    auto addKnob = [this](RotaryKnob& knob, SectionComponent& section) {
        section.addAndMakeVisible(knob);
    };

    addKnob(eqLowGain, eqSection);   addKnob(eqLowFreq, eqSection);
    addKnob(eqMidGain, eqSection);   addKnob(eqMidFreq, eqSection);
    addKnob(eqMidQ, eqSection);      addKnob(eqHighGain, eqSection);
    addKnob(eqHighFreq, eqSection);  addKnob(eqWidthKnob, eqSection);

    eqLowGainAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::eqLowGain, eqLowGain.slider);
    eqLowFreqAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::eqLowFreq, eqLowFreq.slider);
    eqMidGainAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::eqMidGain, eqMidGain.slider);
    eqMidFreqAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::eqMidFreq, eqMidFreq.slider);
    eqMidQAtt     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::eqMidQ, eqMidQ.slider);
    eqHighGainAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::eqHighGain, eqHighGain.slider);
    eqHighFreqAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::eqHighFreq, eqHighFreq.slider);
    eqWidthAtt    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::eqWidth, eqWidthKnob.slider);

    // Chorus
    addKnob(chorusRate, chorusSection);  addKnob(chorusDepth, chorusSection);
    addKnob(chorusMixKnob, chorusSection);  addKnob(chorusWidthKnob, chorusSection);
    chorusSection.addAndMakeVisible(chorusModeBox);
    chorusModeBox.addItemList(juce::StringArray { "I", "II", "I+II" }, 1);

    chorusModeAtt  = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, ParamIDs::chorusMode, chorusModeBox);
    chorusRateAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::chorusRate, chorusRate.slider);
    chorusDepthAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::chorusDepth, chorusDepth.slider);
    chorusMixAtt   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::chorusMix, chorusMixKnob.slider);
    chorusWidthAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::chorusWidth, chorusWidthKnob.slider);

    // Delay
    addKnob(delayTime, delaySection);     addKnob(delayFeedback, delaySection);
    addKnob(delayModRate, delaySection);   addKnob(delayModDepth, delaySection);
    addKnob(delayFilterKnob, delaySection); addKnob(delayMixKnob, delaySection);
    addKnob(delayWidthKnob, delaySection);

    delayTimeAtt     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::delayTime, delayTime.slider);
    delayFeedbackAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::delayFeedback, delayFeedback.slider);
    delayModRateAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::delayModRate, delayModRate.slider);
    delayModDepthAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::delayModDepth, delayModDepth.slider);
    delayFilterAtt   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::delayFilter, delayFilterKnob.slider);
    delayMixAtt      = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::delayMix, delayMixKnob.slider);
    delayWidthAtt    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::delayWidth, delayWidthKnob.slider);

    // Reverb
    addKnob(reverbDecay, reverbSection);    addKnob(reverbSize, reverbSection);
    addKnob(reverbDamping, reverbSection);  addKnob(reverbPreDelayKnob, reverbSection);
    addKnob(reverbModRate, reverbSection);  addKnob(reverbModDepth, reverbSection);
    addKnob(reverbShimmerKnob, reverbSection); addKnob(reverbMixKnob, reverbSection);
    addKnob(reverbWidthKnob, reverbSection);
    reverbSection.addAndMakeVisible(reverbFreezeBtn);
    reverbSection.addAndMakeVisible(reverbShimmerPitchBox);
    reverbShimmerPitchBox.addItemList(juce::StringArray { "+5th", "+Oct" }, 1);
    reverbFreezeBtn.setClickingTogglesState(true);

    reverbDecayAtt    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::reverbDecay, reverbDecay.slider);
    reverbSizeAtt     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::reverbSize, reverbSize.slider);
    reverbDampingAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::reverbDamping, reverbDamping.slider);
    reverbModRateAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::reverbModRate, reverbModRate.slider);
    reverbModDepthAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::reverbModDepth, reverbModDepth.slider);
    reverbShimmerAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::reverbShimmer, reverbShimmerKnob.slider);
    reverbPreDelayAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::reverbPreDelay, reverbPreDelayKnob.slider);
    reverbMixAtt      = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::reverbMix, reverbMixKnob.slider);
    reverbWidthAtt    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, ParamIDs::reverbWidth, reverbWidthKnob.slider);
    reverbFreezeAtt   = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apvts, ParamIDs::reverbFreeze, reverbFreezeBtn);
    reverbShimmerPitchAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, ParamIDs::reverbShimmerPitch, reverbShimmerPitchBox);

    addAndMakeVisible(eqSection);
    addAndMakeVisible(chorusSection);
    addAndMakeVisible(delaySection);
    addAndMakeVisible(reverbSection);
}

DFX41AudioProcessorEditor::~DFX41AudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

void DFX41AudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff1a1a2e));

    g.setColour(juce::Colour(0xffeaeaea));
    g.setFont(juce::FontOptions(22.0f));
    g.drawText("DFX41", getLocalBounds().removeFromTop(36), juce::Justification::centred);
}

void DFX41AudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(8);
    area.removeFromTop(36); // Title

    const int sectionGap = 4;
    const int eqH = 120, chorusH = 90, delayH = 90, reverbH = 140;

    eqSection.setBounds(area.removeFromTop(eqH));      area.removeFromTop(sectionGap);
    chorusSection.setBounds(area.removeFromTop(chorusH)); area.removeFromTop(sectionGap);
    delaySection.setBounds(area.removeFromTop(delayH));   area.removeFromTop(sectionGap);
    reverbSection.setBounds(area.removeFromTop(reverbH));

    // Layout knobs within each section
    const int knobW = 70, knobH = 70;

    // EQ: 2 rows
    {
        auto b = eqSection.getContentArea();
        auto row1 = b.removeFromTop(knobH);
        eqLowGain.setBounds(row1.removeFromLeft(knobW));
        eqLowFreq.setBounds(row1.removeFromLeft(knobW));
        eqMidGain.setBounds(row1.removeFromLeft(knobW));
        eqMidFreq.setBounds(row1.removeFromLeft(knobW));
        row1.removeFromLeft(knobW); // spacer
        row1.removeFromLeft(knobW);
        row1.removeFromLeft(knobW);
        eqWidthKnob.setBounds(row1.removeFromRight(knobW));

        // re-get for row2
        b = eqSection.getContentArea();
        b.removeFromTop(knobH);
        auto row2 = b.removeFromTop(knobH);
        eqMidQ.setBounds(row2.removeFromLeft(knobW));
        eqHighGain.setBounds(row2.removeFromLeft(knobW));
        eqHighFreq.setBounds(row2.removeFromLeft(knobW));
    }

    // Chorus: 1 row
    {
        auto b = chorusSection.getContentArea();
        auto row = b.removeFromTop(knobH);
        chorusModeBox.setBounds(row.removeFromLeft(knobW).reduced(5, 20));
        chorusRate.setBounds(row.removeFromLeft(knobW));
        chorusDepth.setBounds(row.removeFromLeft(knobW));
        chorusMixKnob.setBounds(row.removeFromLeft(knobW));
        chorusWidthKnob.setBounds(row.removeFromRight(knobW));
    }

    // Delay: 1 row
    {
        auto b = delaySection.getContentArea();
        auto row = b.removeFromTop(knobH);
        delayTime.setBounds(row.removeFromLeft(knobW));
        delayFeedback.setBounds(row.removeFromLeft(knobW));
        delayModRate.setBounds(row.removeFromLeft(knobW));
        delayModDepth.setBounds(row.removeFromLeft(knobW));
        delayFilterKnob.setBounds(row.removeFromLeft(knobW));
        delayMixKnob.setBounds(row.removeFromLeft(knobW));
        delayWidthKnob.setBounds(row.removeFromRight(knobW));
    }

    // Reverb: 2 rows
    {
        auto b = reverbSection.getContentArea();
        auto row1 = b.removeFromTop(knobH);
        reverbDecay.setBounds(row1.removeFromLeft(knobW));
        reverbSize.setBounds(row1.removeFromLeft(knobW));
        reverbDamping.setBounds(row1.removeFromLeft(knobW));
        reverbPreDelayKnob.setBounds(row1.removeFromLeft(knobW));
        reverbWidthKnob.setBounds(row1.removeFromRight(knobW));

        auto row2 = b.removeFromTop(knobH);
        reverbModRate.setBounds(row2.removeFromLeft(knobW));
        reverbModDepth.setBounds(row2.removeFromLeft(knobW));
        reverbShimmerKnob.setBounds(row2.removeFromLeft(knobW));
        reverbShimmerPitchBox.setBounds(row2.removeFromLeft(knobW).reduced(5, 20));
        reverbMixKnob.setBounds(row2.removeFromLeft(knobW));
        reverbFreezeBtn.setBounds(row2.removeFromLeft(knobW).reduced(5, 20));
    }
}
