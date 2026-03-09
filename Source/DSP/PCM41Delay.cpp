#include "PCM41Delay.h"

void PCM41Delay::prepare(double sampleRate, int /*samplesPerBlock*/)
{
    sr = sampleRate;
    int maxDelaySamples = static_cast<int>(maxDelayMs * static_cast<float>(sr) / 1000.0f) + 4;
    delayL.prepare(maxDelaySamples);
    delayR.prepare(maxDelaySamples);

    lfoL.prepare(sampleRate);
    lfoR.prepare(sampleRate);
    lfoL.setShape(LFO::Shape::Sine);
    lfoR.setShape(LFO::Shape::Sine);
    lfoR.setPhase(0.25); // Slight stereo offset

    feedbackFilterL.prepare(sampleRate);
    feedbackFilterR.prepare(sampleRate);

    feedbackSampleL = 0.0f;
    feedbackSampleR = 0.0f;
}

void PCM41Delay::updateParameters(float timeMs, float feedback, float modRate,
                                   float modDepth, float filterFreq, float mix)
{
    currentTimeMs = timeMs;
    currentFeedback = feedback;
    currentModDepth = modDepth;
    currentMix = mix;

    lfoL.setFrequency(modRate);
    lfoR.setFrequency(modRate);

    feedbackFilterL.setCutoff(filterFreq);
    feedbackFilterR.setCutoff(filterFreq);
}

void PCM41Delay::process(juce::AudioBuffer<float>& buffer)
{
    if (buffer.getNumChannels() < 2) return;

    auto* left  = buffer.getWritePointer(0);
    auto* right = buffer.getWritePointer(1);
    const int numSamples = buffer.getNumSamples();

    float delaySamples = currentTimeMs * static_cast<float>(sr) / 1000.0f;
    float modAmountSamples = currentModDepth * maxModMs * static_cast<float>(sr) / 1000.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        float inL = left[i];
        float inR = right[i];

        // Push input + feedback into delay line
        delayL.pushSample(inL + feedbackSampleL);
        delayR.pushSample(inR + feedbackSampleR);

        // Modulated read position
        float lfoValL = lfoL.tick();
        float lfoValR = lfoR.tick();

        float readTimeSamplesL = delaySamples + lfoValL * modAmountSamples;
        float readTimeSamplesR = delaySamples + lfoValR * modAmountSamples;

        readTimeSamplesL = std::max(1.0f, readTimeSamplesL);
        readTimeSamplesR = std::max(1.0f, readTimeSamplesR);

        // Cubic interpolation for smooth modulation (PCM 41 character)
        float wetL = delayL.readCubic(readTimeSamplesL);
        float wetR = delayR.readCubic(readTimeSamplesR);

        // Feedback with low-pass filter (darkening repeats)
        feedbackSampleL = feedbackFilterL.processSample(wetL * currentFeedback);
        feedbackSampleR = feedbackFilterR.processSample(wetR * currentFeedback);

        // Dry/wet mix
        left[i]  = inL * (1.0f - currentMix) + wetL * currentMix;
        right[i] = inR * (1.0f - currentMix) + wetR * currentMix;
    }
}
