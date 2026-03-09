#pragma once
#include <juce_audio_basics/juce_audio_basics.h>

class StereoWidth
{
public:
    // width: 0.0 = mono, 1.0 = normal, 2.0 = wide
    void process(juce::AudioBuffer<float>& buffer, float width)
    {
        if (buffer.getNumChannels() < 2)
            return;

        auto* left = buffer.getWritePointer(0);
        auto* right = buffer.getWritePointer(1);
        const int numSamples = buffer.getNumSamples();

        for (int i = 0; i < numSamples; ++i)
        {
            float mid  = (left[i] + right[i]) * 0.5f;
            float side = (left[i] - right[i]) * 0.5f;

            side *= width;

            left[i]  = mid + side;
            right[i] = mid - side;
        }
    }
};
