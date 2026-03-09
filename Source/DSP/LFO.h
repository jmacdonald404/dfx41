#pragma once
#include <cmath>

class LFO
{
public:
    enum class Shape { Sine, Triangle };

    void prepare(double sampleRate)
    {
        sr = sampleRate;
        phase = 0.0;
    }

    void setFrequency(float hz) { frequency = hz; }
    void setShape(Shape s) { shape = s; }

    float tick()
    {
        float out = 0.0f;

        switch (shape)
        {
            case Shape::Sine:
                out = std::sin(static_cast<float>(phase * 2.0 * M_PI));
                break;
            case Shape::Triangle:
                out = static_cast<float>(2.0 * std::fabs(2.0 * (phase - std::floor(phase + 0.5))) - 1.0);
                break;
        }

        phase += frequency / sr;
        if (phase >= 1.0)
            phase -= 1.0;

        return out;
    }

    void setPhase(double p) { phase = p; }

private:
    double sr = 44100.0;
    double phase = 0.0;
    float frequency = 1.0f;
    Shape shape = Shape::Sine;
};
