#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include "DelayLine.h"
#include "LFO.h"
#include "OnePoleFilter.h"

class JunoChorus
{
public:
    void prepare(double sampleRate, int samplesPerBlock);
    void updateParameters(int mode, float rate, float depth, float mix);
    void process(juce::AudioBuffer<float>& buffer);

private:
    double sr = 44100.0;

    // Two voices for stereo
    DelayLine delayL, delayR;
    LFO lfoL, lfoR;
    OnePoleFilter lpL, lpR; // BBD bandwidth limiting

    float currentRate = 0.5f;
    float currentDepth = 0.5f;
    float currentMix = 0.5f;
    int currentMode = 2; // I+II

    static constexpr float delayCenterMs = 3.0f;       // Center delay in ms
    static constexpr float maxModMs = 2.5f;             // Max modulation range in ms
    static constexpr float bbdCutoff = 8000.0f;         // BBD bandwidth limit
};
