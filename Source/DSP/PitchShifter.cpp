#include "PitchShifter.h"

void PitchShifter::prepare(double sampleRate, int /*maxBlockSize*/)
{
    sr = sampleRate;
    grainSize = static_cast<int>(grainSizeMs * sampleRate / 1000.0);

    // Buffer large enough for grain processing
    int bufSize = grainSize * 4;
    bufferL.resize(static_cast<size_t>(bufSize), 0.0f);
    bufferR.resize(static_cast<size_t>(bufSize), 0.0f);
    writePos = 0;

    // Initialize grains with staggered phases
    for (int g = 0; g < numGrains; ++g)
    {
        float startPhase = static_cast<float>(g) / static_cast<float>(numGrains);
        grainsL[g].phase = startPhase;
        grainsL[g].readPos = 0.0f;
        grainsR[g].phase = startPhase;
        grainsR[g].readPos = 0.0f;
    }
}

void PitchShifter::setPitchSemitones(float semitones)
{
    pitchRatio = std::pow(2.0f, semitones / 12.0f);
}

float PitchShifter::hannWindow(float phase) const
{
    return 0.5f * (1.0f - std::cos(2.0f * static_cast<float>(M_PI) * phase));
}

void PitchShifter::processSample(float inputL, float inputR, float& outL, float& outR)
{
    int bufSize = static_cast<int>(bufferL.size());

    // Write input to circular buffer
    bufferL[static_cast<size_t>(writePos)] = inputL;
    bufferR[static_cast<size_t>(writePos)] = inputR;

    outL = 0.0f;
    outR = 0.0f;

    float phaseInc = 1.0f / static_cast<float>(grainSize);

    for (int g = 0; g < numGrains; ++g)
    {
        float window = hannWindow(grainsL[g].phase);

        // Read position in buffer (going backward from write position)
        float readOffset = grainsL[g].phase * static_cast<float>(grainSize) * pitchRatio;
        int readIdx = (writePos - static_cast<int>(readOffset) + bufSize * 2) % bufSize;

        outL += bufferL[static_cast<size_t>(readIdx)] * window;
        outR += bufferR[static_cast<size_t>(readIdx)] * window;

        // Advance grain phase
        grainsL[g].phase += phaseInc;
        grainsR[g].phase += phaseInc;

        if (grainsL[g].phase >= 1.0f)
        {
            grainsL[g].phase -= 1.0f;
            grainsR[g].phase -= 1.0f;
        }
    }

    writePos = (writePos + 1) % bufSize;
}
