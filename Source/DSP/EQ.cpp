#include "EQ.h"

void EQ::prepare(double sampleRate, int /*samplesPerBlock*/)
{
    sr = sampleRate;
    lowFilterL.reset();  lowFilterR.reset();
    midFilterL.reset();  midFilterR.reset();
    highFilterL.reset(); highFilterR.reset();
}

void EQ::updateParameters(float lowGain, float lowFreq, float midGain, float midFreq,
                           float midQ, float highGain, float highFreq)
{
    auto lowCoeffs = Coefficients::makeLowShelf(sr, lowFreq, 0.707f,
        juce::Decibels::decibelsToGain(lowGain));
    *lowFilterL.coefficients = *lowCoeffs;
    *lowFilterR.coefficients = *lowCoeffs;

    auto midCoeffs = Coefficients::makePeakFilter(sr, midFreq, midQ,
        juce::Decibels::decibelsToGain(midGain));
    *midFilterL.coefficients = *midCoeffs;
    *midFilterR.coefficients = *midCoeffs;

    auto highCoeffs = Coefficients::makeHighShelf(sr, highFreq, 0.707f,
        juce::Decibels::decibelsToGain(highGain));
    *highFilterL.coefficients = *highCoeffs;
    *highFilterR.coefficients = *highCoeffs;
}

void EQ::process(juce::AudioBuffer<float>& buffer)
{
    const int numSamples = buffer.getNumSamples();

    if (buffer.getNumChannels() >= 2)
    {
        auto* left = buffer.getWritePointer(0);
        auto* right = buffer.getWritePointer(1);

        for (int i = 0; i < numSamples; ++i)
        {
            left[i]  = lowFilterL.processSample(left[i]);
            left[i]  = midFilterL.processSample(left[i]);
            left[i]  = highFilterL.processSample(left[i]);

            right[i] = lowFilterR.processSample(right[i]);
            right[i] = midFilterR.processSample(right[i]);
            right[i] = highFilterR.processSample(right[i]);
        }
    }
}
