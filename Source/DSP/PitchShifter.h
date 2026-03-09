#pragma once
#include <cmath>
#include <vector>
#include <algorithm>

class PitchShifter
{
public:
    void prepare(double sampleRate, int maxBlockSize);
    void setPitchSemitones(float semitones);
    void processSample(float inputL, float inputR, float& outL, float& outR);

private:
    double sr = 44100.0;

    // Grain parameters
    static constexpr int numGrains = 2;
    static constexpr float grainSizeMs = 60.0f; // Grain window size

    struct Grain
    {
        float readPos = 0.0f;
        float phase = 0.0f;   // 0..1 window phase
    };

    Grain grainsL[numGrains], grainsR[numGrains];
    std::vector<float> bufferL, bufferR;
    int writePos = 0;
    int grainSize = 2646; // In samples
    float pitchRatio = 2.0f; // Default: octave up

    float hannWindow(float phase) const;
};
