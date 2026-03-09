#pragma once
#include <cmath>

class OnePoleFilter
{
public:
    void prepare(double sampleRate)
    {
        sr = sampleRate;
        z1 = 0.0f;
    }

    void setCutoff(float frequencyHz)
    {
        float w = 2.0f * static_cast<float>(M_PI) * frequencyHz / static_cast<float>(sr);
        a = w / (1.0f + w);
    }

    float processSample(float input)
    {
        z1 += a * (input - z1);
        return z1;
    }

    void reset() { z1 = 0.0f; }

private:
    double sr = 44100.0;
    float a = 0.5f;
    float z1 = 0.0f;
};
