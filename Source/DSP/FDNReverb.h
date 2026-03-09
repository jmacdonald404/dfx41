#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <array>
#include "DelayLine.h"
#include "LFO.h"
#include "OnePoleFilter.h"
#include "PitchShifter.h"

class FDNReverb
{
public:
    void prepare(double sampleRate, int samplesPerBlock);
    void updateParameters(float decay, float size, float damping, float modRate,
                          float modDepth, float shimmer, int shimmerPitch,
                          float preDelayMs, bool freeze, float mix);
    void process(juce::AudioBuffer<float>& buffer);

private:
    double sr = 44100.0;

    static constexpr int numLines = 8;

    // Base delay lengths in samples at 44100Hz (all prime)
    static constexpr int baseDelays[numLines] = { 743, 907, 1061, 1229, 1381, 1543, 1709, 1877 };

    std::array<DelayLine, numLines> lines;
    std::array<OnePoleFilter, numLines> dampingFilters;
    std::array<LFO, numLines> modLFOs;

    DelayLine preDelayL, preDelayR;
    PitchShifter pitchShifter;

    float feedbackGain = 0.0f;
    float currentSize = 0.5f;
    float currentDamping = 0.4f;
    float currentModDepth = 0.3f;
    float currentShimmer = 0.0f;
    float currentMix = 0.35f;
    float currentPreDelay = 20.0f;
    bool currentFreeze = false;

    std::array<float, numLines> lineState {};

    // Fast Hadamard Transform (in-place, 8-point)
    void hadamardTransform(std::array<float, numLines>& data);
};
