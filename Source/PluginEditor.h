#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "GUI/LookAndFeel.h"
#include "GUI/RotaryKnob.h"
#include "GUI/SectionComponent.h"

class DFX41AudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit DFX41AudioProcessorEditor(DFX41AudioProcessor&);
    ~DFX41AudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    DFX41AudioProcessor& processorRef;
    DFX41LookAndFeel lookAndFeel;

    // EQ Section
    SectionComponent eqSection { "EQ" };
    RotaryKnob eqLowGain, eqLowFreq, eqMidGain, eqMidFreq, eqMidQ, eqHighGain, eqHighFreq, eqWidthKnob;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>
        eqLowGainAtt, eqLowFreqAtt, eqMidGainAtt, eqMidFreqAtt, eqMidQAtt, eqHighGainAtt, eqHighFreqAtt, eqWidthAtt;

    // Chorus Section
    SectionComponent chorusSection { "CHORUS" };
    RotaryKnob chorusRate, chorusDepth, chorusMixKnob, chorusWidthKnob;
    juce::ComboBox chorusModeBox;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>
        chorusRateAtt, chorusDepthAtt, chorusMixAtt, chorusWidthAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> chorusModeAtt;

    // Delay Section
    SectionComponent delaySection { "DELAY" };
    RotaryKnob delayTime, delayFeedback, delayModRate, delayModDepth, delayFilterKnob, delayMixKnob, delayWidthKnob;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>
        delayTimeAtt, delayFeedbackAtt, delayModRateAtt, delayModDepthAtt, delayFilterAtt, delayMixAtt, delayWidthAtt;

    // Reverb Section
    SectionComponent reverbSection { "REVERB" };
    RotaryKnob reverbDecay, reverbSize, reverbDamping, reverbModRate, reverbModDepth;
    RotaryKnob reverbShimmerKnob, reverbPreDelayKnob, reverbMixKnob, reverbWidthKnob;
    juce::TextButton reverbFreezeBtn { "FREEZE" };
    juce::ComboBox reverbShimmerPitchBox;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>
        reverbDecayAtt, reverbSizeAtt, reverbDampingAtt, reverbModRateAtt, reverbModDepthAtt,
        reverbShimmerAtt, reverbPreDelayAtt, reverbMixAtt, reverbWidthAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> reverbFreezeAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> reverbShimmerPitchAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DFX41AudioProcessorEditor)
};
