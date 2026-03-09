#pragma once
#include <juce_dsp/juce_dsp.h>
#include <juce_audio_basics/juce_audio_basics.h>

class EQ
{
public:
    void prepare(double sampleRate, int samplesPerBlock);
    void updateParameters(float lowGain, float lowFreq, float midGain, float midFreq,
                          float midQ, float highGain, float highFreq);
    void process(juce::AudioBuffer<float>& buffer);

private:
    double sr = 44100.0;

    using Filter = juce::dsp::IIR::Filter<float>;
    using Coefficients = juce::dsp::IIR::Coefficients<float>;

    // Per-channel filters (stereo = 2 channels)
    Filter lowFilterL, lowFilterR;
    Filter midFilterL, midFilterR;
    Filter highFilterL, highFilterR;
};
