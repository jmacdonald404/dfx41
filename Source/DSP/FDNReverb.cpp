#include "FDNReverb.h"
#include <cmath>

void FDNReverb::prepare(double sampleRate, int samplesPerBlock)
{
    sr = sampleRate;

    // Scale delay lengths by sample rate ratio
    float srRatio = static_cast<float>(sampleRate / 44100.0);

    for (int i = 0; i < numLines; ++i)
    {
        int maxLen = static_cast<int>(static_cast<float>(baseDelays[i]) * srRatio * 2.5f) + 16;
        lines[i].prepare(maxLen);

        dampingFilters[i].prepare(sampleRate);

        modLFOs[i].prepare(sampleRate);
        modLFOs[i].setShape(LFO::Shape::Sine);
        modLFOs[i].setPhase(static_cast<double>(i) / static_cast<double>(numLines));
    }

    // Pre-delay: up to 200ms
    int maxPreDelay = static_cast<int>(0.2 * sampleRate) + 4;
    preDelayL.prepare(maxPreDelay);
    preDelayR.prepare(maxPreDelay);

    pitchShifter.prepare(sampleRate, samplesPerBlock);

    lineState.fill(0.0f);
}

void FDNReverb::updateParameters(float decay, float size, float damping, float modRate,
                                  float modDepth, float shimmer, int shimmerPitch,
                                  float preDelayMs, bool freeze, float mix)
{
    currentSize = size;
    currentDamping = damping;
    currentModDepth = modDepth;
    currentShimmer = shimmer;
    currentMix = mix;
    currentPreDelay = preDelayMs;
    currentFreeze = freeze;

    // Compute feedback gain from decay time
    // Using the average delay length to compute T60
    float avgDelayMs = 0.0f;
    for (int i = 0; i < numLines; ++i)
        avgDelayMs += static_cast<float>(baseDelays[i]);
    avgDelayMs = avgDelayMs / static_cast<float>(numLines) / 44.1f * size;

    if (freeze)
    {
        feedbackGain = 1.0f;
    }
    else
    {
        // feedback = 10^(-3 * avgDelay / (T60 * sr))
        // Simplified: gain per loop iteration for desired decay time
        float loopTimeS = avgDelayMs / 1000.0f;
        if (decay > 0.0f && loopTimeS > 0.0f)
            feedbackGain = std::pow(10.0f, -3.0f * loopTimeS / decay);
        else
            feedbackGain = 0.0f;

        feedbackGain = std::min(feedbackGain, 0.999f);
    }

    // Update damping filters
    float dampFreq = 20000.0f * (1.0f - damping * 0.9f); // 0% damping = wide open, 100% = very dark
    for (int i = 0; i < numLines; ++i)
    {
        dampingFilters[i].setCutoff(dampFreq);
        modLFOs[i].setFrequency(modRate);
    }

    // Pitch shifter: +7 semitones (fifth) or +12 (octave)
    pitchShifter.setPitchSemitones(shimmerPitch == 0 ? 7.0f : 12.0f);
}

void FDNReverb::hadamardTransform(std::array<float, numLines>& data)
{
    // In-place 8-point Fast Hadamard Transform
    // 3 butterfly stages for N=8
    const float norm = 1.0f / std::sqrt(static_cast<float>(numLines));

    // Stage 1: pairs (0,1), (2,3), (4,5), (6,7)
    for (int i = 0; i < numLines; i += 2)
    {
        float a = data[static_cast<size_t>(i)];
        float b = data[static_cast<size_t>(i + 1)];
        data[static_cast<size_t>(i)]     = a + b;
        data[static_cast<size_t>(i + 1)] = a - b;
    }

    // Stage 2: pairs (0,2), (1,3), (4,6), (5,7)
    for (int i = 0; i < numLines; i += 4)
    {
        for (int j = 0; j < 2; ++j)
        {
            float a = data[static_cast<size_t>(i + j)];
            float b = data[static_cast<size_t>(i + j + 2)];
            data[static_cast<size_t>(i + j)]     = a + b;
            data[static_cast<size_t>(i + j + 2)] = a - b;
        }
    }

    // Stage 3: pairs (0,4), (1,5), (2,6), (3,7)
    for (int j = 0; j < 4; ++j)
    {
        float a = data[static_cast<size_t>(j)];
        float b = data[static_cast<size_t>(j + 4)];
        data[static_cast<size_t>(j)]     = a + b;
        data[static_cast<size_t>(j + 4)] = a - b;
    }

    // Normalize for energy preservation
    for (int i = 0; i < numLines; ++i)
        data[static_cast<size_t>(i)] *= norm;
}

void FDNReverb::process(juce::AudioBuffer<float>& buffer)
{
    if (buffer.getNumChannels() < 2) return;

    auto* left  = buffer.getWritePointer(0);
    auto* right = buffer.getWritePointer(1);
    const int numSamples = buffer.getNumSamples();

    float srRatio = static_cast<float>(sr / 44100.0);
    float preDelaySamples = currentPreDelay * static_cast<float>(sr) / 1000.0f;
    float modAmount = currentModDepth * 3.0f; // Max ±3 samples modulation

    for (int i = 0; i < numSamples; ++i)
    {
        float inL = left[i];
        float inR = right[i];

        // Pre-delay
        preDelayL.pushSample(inL);
        preDelayR.pushSample(inR);
        float pdL = preDelayL.readSample(std::max(1.0f, preDelaySamples));
        float pdR = preDelayR.readSample(std::max(1.0f, preDelaySamples));

        float input = (pdL + pdR) * 0.5f;

        // Read from delay lines
        std::array<float, numLines> outputs;
        for (int n = 0; n < numLines; ++n)
        {
            float baseDelay = static_cast<float>(baseDelays[n]) * srRatio * currentSize;
            float modOffset = modLFOs[n].tick() * modAmount;
            float readDelay = std::max(1.0f, baseDelay + modOffset);
            outputs[static_cast<size_t>(n)] = lines[n].readSample(readDelay);
        }

        // Apply damping
        for (int n = 0; n < numLines; ++n)
            outputs[static_cast<size_t>(n)] = dampingFilters[n].processSample(outputs[static_cast<size_t>(n)]);

        // Hadamard mixing
        hadamardTransform(outputs);

        // Apply feedback gain
        for (int n = 0; n < numLines; ++n)
            outputs[static_cast<size_t>(n)] *= feedbackGain;

        // Shimmer: pitch shift the summed output and mix into feedback
        if (currentShimmer > 0.001f)
        {
            float sumL = 0.0f, sumR = 0.0f;
            for (int n = 0; n < numLines / 2; ++n)
                sumL += outputs[static_cast<size_t>(n)];
            for (int n = numLines / 2; n < numLines; ++n)
                sumR += outputs[static_cast<size_t>(n)];

            float shiftedL, shiftedR;
            pitchShifter.processSample(sumL * 0.25f, sumR * 0.25f, shiftedL, shiftedR);

            // Blend shimmer into first/second half of outputs
            for (int n = 0; n < numLines / 2; ++n)
                outputs[static_cast<size_t>(n)] += shiftedL * currentShimmer * 0.5f;
            for (int n = numLines / 2; n < numLines; ++n)
                outputs[static_cast<size_t>(n)] += shiftedR * currentShimmer * 0.5f;
        }

        // Feed back into delay lines (with or without new input)
        float inputGain = currentFreeze ? 0.0f : 1.0f;
        for (int n = 0; n < numLines; ++n)
            lines[n].pushSample(outputs[static_cast<size_t>(n)] + input * inputGain / static_cast<float>(numLines));

        // Output: sum of delay line outputs, split for stereo
        float outL = 0.0f, outR = 0.0f;
        for (int n = 0; n < numLines; ++n)
        {
            if (n % 2 == 0)
                outL += outputs[static_cast<size_t>(n)];
            else
                outR += outputs[static_cast<size_t>(n)];
        }
        outL *= 0.25f; // 4 lines per channel
        outR *= 0.25f;

        // Dry/wet mix
        left[i]  = inL * (1.0f - currentMix) + outL * currentMix;
        right[i] = inR * (1.0f - currentMix) + outR * currentMix;
    }
}
