#pragma once
#include <vector>
#include <cmath>
#include <algorithm>

class DelayLine
{
public:
    void prepare(int maxSamples)
    {
        buffer.resize(static_cast<size_t>(maxSamples + 4), 0.0f); // +4 for interpolation headroom
        writePos = 0;
        std::fill(buffer.begin(), buffer.end(), 0.0f);
    }

    void pushSample(float sample)
    {
        buffer[static_cast<size_t>(writePos)] = sample;
        writePos = (writePos + 1) % static_cast<int>(buffer.size());
    }

    // Linear interpolation read
    float readSample(float delaySamples) const
    {
        float readPos = static_cast<float>(writePos) - delaySamples;
        if (readPos < 0.0f)
            readPos += static_cast<float>(buffer.size());

        int idx0 = static_cast<int>(readPos);
        float frac = readPos - static_cast<float>(idx0);
        int idx1 = (idx0 + 1) % static_cast<int>(buffer.size());

        return buffer[static_cast<size_t>(idx0)] * (1.0f - frac) + buffer[static_cast<size_t>(idx1)] * frac;
    }

    // Cubic Hermite interpolation read (smoother for modulated delays)
    float readCubic(float delaySamples) const
    {
        float readPos = static_cast<float>(writePos) - delaySamples;
        if (readPos < 0.0f)
            readPos += static_cast<float>(buffer.size());

        int idx1 = static_cast<int>(readPos);
        float frac = readPos - static_cast<float>(idx1);

        int size = static_cast<int>(buffer.size());
        int idx0 = (idx1 - 1 + size) % size;
        int idx2 = (idx1 + 1) % size;
        int idx3 = (idx1 + 2) % size;

        float y0 = buffer[static_cast<size_t>(idx0)];
        float y1 = buffer[static_cast<size_t>(idx1)];
        float y2 = buffer[static_cast<size_t>(idx2)];
        float y3 = buffer[static_cast<size_t>(idx3)];

        // Hermite interpolation
        float c0 = y1;
        float c1 = 0.5f * (y2 - y0);
        float c2 = y0 - 2.5f * y1 + 2.0f * y2 - 0.5f * y3;
        float c3 = 0.5f * (y3 - y0) + 1.5f * (y1 - y2);

        return ((c3 * frac + c2) * frac + c1) * frac + c0;
    }

    void clear()
    {
        std::fill(buffer.begin(), buffer.end(), 0.0f);
    }

private:
    std::vector<float> buffer;
    int writePos = 0;
};
