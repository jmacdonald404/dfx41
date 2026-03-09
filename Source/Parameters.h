#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

namespace ParamIDs
{
    // EQ
    inline constexpr auto eqLowGain   = "eqLowGain";
    inline constexpr auto eqLowFreq   = "eqLowFreq";
    inline constexpr auto eqMidGain   = "eqMidGain";
    inline constexpr auto eqMidFreq   = "eqMidFreq";
    inline constexpr auto eqMidQ      = "eqMidQ";
    inline constexpr auto eqHighGain  = "eqHighGain";
    inline constexpr auto eqHighFreq  = "eqHighFreq";
    inline constexpr auto eqWidth     = "eqWidth";

    // Chorus
    inline constexpr auto chorusMode  = "chorusMode";
    inline constexpr auto chorusRate  = "chorusRate";
    inline constexpr auto chorusDepth = "chorusDepth";
    inline constexpr auto chorusMix   = "chorusMix";
    inline constexpr auto chorusWidth = "chorusWidth";

    // Delay
    inline constexpr auto delayTime     = "delayTime";
    inline constexpr auto delayFeedback = "delayFeedback";
    inline constexpr auto delayModRate  = "delayModRate";
    inline constexpr auto delayModDepth = "delayModDepth";
    inline constexpr auto delayFilter   = "delayFilter";
    inline constexpr auto delayMix      = "delayMix";
    inline constexpr auto delayWidth    = "delayWidth";

    // Reverb
    inline constexpr auto reverbDecay       = "reverbDecay";
    inline constexpr auto reverbSize        = "reverbSize";
    inline constexpr auto reverbDamping     = "reverbDamping";
    inline constexpr auto reverbModRate     = "reverbModRate";
    inline constexpr auto reverbModDepth    = "reverbModDepth";
    inline constexpr auto reverbShimmer     = "reverbShimmer";
    inline constexpr auto reverbShimmerPitch = "reverbShimmerPitch";
    inline constexpr auto reverbPreDelay    = "reverbPreDelay";
    inline constexpr auto reverbFreeze      = "reverbFreeze";
    inline constexpr auto reverbMix         = "reverbMix";
    inline constexpr auto reverbWidth       = "reverbWidth";
}

inline juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // EQ Parameters
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::eqLowGain, 1 }, "EQ Low Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f, juce::AudioParameterFloatAttributes().withLabel("dB")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::eqLowFreq, 1 }, "EQ Low Freq",
        juce::NormalisableRange<float>(20.0f, 500.0f, 1.0f, 0.3f), 100.0f, juce::AudioParameterFloatAttributes().withLabel("Hz")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::eqMidGain, 1 }, "EQ Mid Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f, juce::AudioParameterFloatAttributes().withLabel("dB")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::eqMidFreq, 1 }, "EQ Mid Freq",
        juce::NormalisableRange<float>(200.0f, 8000.0f, 1.0f, 0.3f), 1000.0f, juce::AudioParameterFloatAttributes().withLabel("Hz")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::eqMidQ, 1 }, "EQ Mid Q",
        juce::NormalisableRange<float>(0.1f, 10.0f, 0.01f, 0.5f), 1.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::eqHighGain, 1 }, "EQ High Gain",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f, juce::AudioParameterFloatAttributes().withLabel("dB")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::eqHighFreq, 1 }, "EQ High Freq",
        juce::NormalisableRange<float>(2000.0f, 20000.0f, 1.0f, 0.3f), 8000.0f, juce::AudioParameterFloatAttributes().withLabel("Hz")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::eqWidth, 1 }, "EQ Stereo Width",
        juce::NormalisableRange<float>(0.0f, 200.0f, 1.0f), 100.0f, juce::AudioParameterFloatAttributes().withLabel("%")));

    // Chorus Parameters
    layout.add(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { ParamIDs::chorusMode, 1 }, "Chorus Mode",
        juce::StringArray { "I", "II", "I+II" }, 2));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::chorusRate, 1 }, "Chorus Rate",
        juce::NormalisableRange<float>(0.1f, 5.0f, 0.01f, 0.5f), 0.5f, juce::AudioParameterFloatAttributes().withLabel("Hz")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::chorusDepth, 1 }, "Chorus Depth",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 50.0f, juce::AudioParameterFloatAttributes().withLabel("%")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::chorusMix, 1 }, "Chorus Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 50.0f, juce::AudioParameterFloatAttributes().withLabel("%")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::chorusWidth, 1 }, "Chorus Stereo Width",
        juce::NormalisableRange<float>(0.0f, 200.0f, 1.0f), 100.0f, juce::AudioParameterFloatAttributes().withLabel("%")));

    // Delay Parameters
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::delayTime, 1 }, "Delay Time",
        juce::NormalisableRange<float>(1.0f, 2000.0f, 0.1f, 0.3f), 300.0f, juce::AudioParameterFloatAttributes().withLabel("ms")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::delayFeedback, 1 }, "Delay Feedback",
        juce::NormalisableRange<float>(0.0f, 95.0f, 0.1f), 30.0f, juce::AudioParameterFloatAttributes().withLabel("%")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::delayModRate, 1 }, "Delay Mod Rate",
        juce::NormalisableRange<float>(0.05f, 10.0f, 0.01f, 0.4f), 0.5f, juce::AudioParameterFloatAttributes().withLabel("Hz")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::delayModDepth, 1 }, "Delay Mod Depth",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 15.0f, juce::AudioParameterFloatAttributes().withLabel("%")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::delayFilter, 1 }, "Delay Filter",
        juce::NormalisableRange<float>(200.0f, 16000.0f, 1.0f, 0.3f), 4000.0f, juce::AudioParameterFloatAttributes().withLabel("Hz")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::delayMix, 1 }, "Delay Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 50.0f, juce::AudioParameterFloatAttributes().withLabel("%")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::delayWidth, 1 }, "Delay Stereo Width",
        juce::NormalisableRange<float>(0.0f, 200.0f, 1.0f), 100.0f, juce::AudioParameterFloatAttributes().withLabel("%")));

    // Reverb Parameters
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::reverbDecay, 1 }, "Reverb Decay",
        juce::NormalisableRange<float>(0.1f, 30.0f, 0.1f, 0.3f), 3.0f, juce::AudioParameterFloatAttributes().withLabel("s")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::reverbSize, 1 }, "Reverb Size",
        juce::NormalisableRange<float>(10.0f, 100.0f, 1.0f), 50.0f, juce::AudioParameterFloatAttributes().withLabel("%")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::reverbDamping, 1 }, "Reverb Damping",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 40.0f, juce::AudioParameterFloatAttributes().withLabel("%")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::reverbModRate, 1 }, "Reverb Mod Rate",
        juce::NormalisableRange<float>(0.1f, 5.0f, 0.01f, 0.5f), 1.0f, juce::AudioParameterFloatAttributes().withLabel("Hz")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::reverbModDepth, 1 }, "Reverb Mod Depth",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 30.0f, juce::AudioParameterFloatAttributes().withLabel("%")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::reverbShimmer, 1 }, "Reverb Shimmer",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 0.0f, juce::AudioParameterFloatAttributes().withLabel("%")));
    layout.add(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { ParamIDs::reverbShimmerPitch, 1 }, "Shimmer Pitch",
        juce::StringArray { "+5th", "+Oct" }, 1));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::reverbPreDelay, 1 }, "Reverb Pre-delay",
        juce::NormalisableRange<float>(0.0f, 200.0f, 1.0f), 20.0f, juce::AudioParameterFloatAttributes().withLabel("ms")));
    layout.add(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID { ParamIDs::reverbFreeze, 1 }, "Reverb Freeze", false));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::reverbMix, 1 }, "Reverb Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 35.0f, juce::AudioParameterFloatAttributes().withLabel("%")));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { ParamIDs::reverbWidth, 1 }, "Reverb Stereo Width",
        juce::NormalisableRange<float>(0.0f, 200.0f, 1.0f), 100.0f, juce::AudioParameterFloatAttributes().withLabel("%")));

    return layout;
}
