#include "JunoChorus.h"

void JunoChorus::prepare(double sampleRate, int /*samplesPerBlock*/)
{
    sr = sampleRate;
    int maxDelaySamples = static_cast<int>((delayCenterMs + maxModMs + 1.0f) * static_cast<float>(sr) / 1000.0f);
    delayL.prepare(maxDelaySamples);
    delayR.prepare(maxDelaySamples);

    lfoL.prepare(sampleRate);
    lfoR.prepare(sampleRate);
    lfoL.setShape(LFO::Shape::Triangle);
    lfoR.setShape(LFO::Shape::Triangle);
    lfoR.setPhase(0.25); // 90 degree offset for stereo

    lpL.prepare(sampleRate);
    lpR.prepare(sampleRate);
    lpL.setCutoff(bbdCutoff);
    lpR.setCutoff(bbdCutoff);
}

void JunoChorus::updateParameters(int mode, float rate, float depth, float mix)
{
    currentMode = mode;
    currentDepth = depth;
    currentMix = mix;

    // Mode presets set rate if not manually overridden
    // Mode 0 = I:   rate=0.513, depth modifier 0.6
    // Mode 1 = II:  rate=0.413, depth modifier 0.8
    // Mode 2 = I+II: voice1 at mode I rate, voice2 at mode II rate
    switch (mode)
    {
        case 0: // Mode I
            lfoL.setFrequency(rate > 0.0f ? rate : 0.513f);
            lfoR.setFrequency(rate > 0.0f ? rate : 0.513f);
            break;
        case 1: // Mode II
            lfoL.setFrequency(rate > 0.0f ? rate : 0.413f);
            lfoR.setFrequency(rate > 0.0f ? rate : 0.413f);
            break;
        case 2: // Mode I+II
        default:
            lfoL.setFrequency(rate > 0.0f ? rate * 1.026f : 0.513f);  // Slight detuning
            lfoR.setFrequency(rate > 0.0f ? rate * 0.826f : 0.413f);
            break;
    }

    currentRate = rate;
}

void JunoChorus::process(juce::AudioBuffer<float>& buffer)
{
    if (buffer.getNumChannels() < 2) return;

    auto* left  = buffer.getWritePointer(0);
    auto* right = buffer.getWritePointer(1);
    const int numSamples = buffer.getNumSamples();

    float delayCenterSamples = delayCenterMs * static_cast<float>(sr) / 1000.0f;

    // Depth modifier per mode
    float depthMod = 1.0f;
    if (currentMode == 0) depthMod = 0.6f;
    else if (currentMode == 1) depthMod = 0.8f;
    else depthMod = 0.7f;

    float modAmountSamples = currentDepth * depthMod * maxModMs * static_cast<float>(sr) / 1000.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        float inL = left[i];
        float inR = right[i];
        float inMono = (inL + inR) * 0.5f;

        delayL.pushSample(inMono);
        delayR.pushSample(inMono);

        float lfoValL = lfoL.tick();
        float lfoValR = lfoR.tick();

        float delayTimeSamplesL = delayCenterSamples + lfoValL * modAmountSamples;
        float delayTimeSamplesR = delayCenterSamples + lfoValR * modAmountSamples;

        // Clamp to valid range
        delayTimeSamplesL = std::max(1.0f, delayTimeSamplesL);
        delayTimeSamplesR = std::max(1.0f, delayTimeSamplesR);

        float wetL = delayL.readSample(delayTimeSamplesL);
        float wetR = delayR.readSample(delayTimeSamplesR);

        // BBD bandwidth limiting
        wetL = lpL.processSample(wetL);
        wetR = lpR.processSample(wetR);

        // Mix
        left[i]  = inL * (1.0f - currentMix) + wetL * currentMix;
        right[i] = inR * (1.0f - currentMix) + wetR * currentMix;
    }
}
