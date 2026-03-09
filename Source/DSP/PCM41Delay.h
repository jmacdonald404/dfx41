#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include "DelayLine.h"
#include "LFO.h"
#include "OnePoleFilter.h"

class PCM41Delay
{
public:
    void prepare(double sampleRate, int samplesPerBlock);
    void updateParameters(float timeMs, float feedback, float modRate,
                          float modDepth, float filterFreq, float mix);
    void process(juce::AudioBuffer<float>& buffer);

private:
    double sr = 44100.0;

    DelayLine delayL, delayR;
    LFO lfoL, lfoR;
    OnePoleFilter feedbackFilterL, feedbackFilterR;

    float feedbackSampleL = 0.0f;
    float feedbackSampleR = 0.0f;

    float currentTimeMs = 300.0f;
    float currentFeedback = 0.3f;
    float currentModDepth = 0.15f;
    float currentMix = 0.5f;

    static constexpr float maxDelayMs = 2100.0f; // Extra headroom for modulation
    static constexpr float maxModMs = 50.0f;      // Max modulation deviation
};
