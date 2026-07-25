#include "PitchDetectorYIN.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr float kYinThreshold = 0.2f;
}

void PitchDetectorYIN::prepare(double sampleRate, int maxBlockSize)
{
    sr = sampleRate;
    analysisSize = std::clamp(maxBlockSize * 2, 1024, 4096);
    minTau = static_cast<int>(sr / 1000.0); // ~1kHz
    maxTau = std::clamp(static_cast<int>(sr / 70.0), minTau + 1, analysisSize / 2);

    scratch.resize(static_cast<size_t>(analysisSize));
    diff.resize(static_cast<size_t>(analysisSize / 2 + 1));
    cmndf.resize(static_cast<size_t>(analysisSize / 2 + 1));
}

std::optional<float> PitchDetectorYIN::detectPitchHz(const float* monoSamples, int numSamples)
{
    if (numSamples <= 0)
    {
        return std::nullopt;
    }

    if (static_cast<int>(scratch.size()) < analysisSize)
    {
        prepare(sr, std::max(analysisSize / 2, numSamples));
    }

    const int copyCount = std::min(numSamples, analysisSize);
    std::fill(scratch.begin(), scratch.end(), 0.0f);
    std::copy_n(monoSamples, copyCount, scratch.begin());

    const int half = analysisSize / 2;
    std::fill(diff.begin(), diff.end(), 0.0f);
    for (int tau = 1; tau <= half; ++tau)
    {
        double sum = 0.0;
        for (int i = 0; i < half; ++i)
        {
            const float delta = scratch[static_cast<size_t>(i)] - scratch[static_cast<size_t>(i + tau)];
            sum += static_cast<double>(delta * delta);
        }
        diff[static_cast<size_t>(tau)] = static_cast<float>(sum);
    }

    cmndf[0] = 1.0f;
    float running = 0.0f;
    for (int tau = 1; tau <= half; ++tau)
    {
        running += diff[static_cast<size_t>(tau)];
        cmndf[static_cast<size_t>(tau)] = running > 0.0f ? (diff[static_cast<size_t>(tau)] * static_cast<float>(tau) / running) : 1.0f;
    }

    int bestTau = -1;
    float bestTauValue = 1.0f;
    for (int tau = minTau; tau <= std::min(maxTau, half - 2); ++tau)
    {
        const float value = cmndf[static_cast<size_t>(tau)];
        if (value < bestTauValue)
        {
            bestTauValue = value;
            bestTau = tau;
        }

        if (value < kYinThreshold)
        {
            bestTau = tau;
            while (bestTau + 1 < half && cmndf[static_cast<size_t>(bestTau + 1)] < cmndf[static_cast<size_t>(bestTau)])
            {
                ++bestTau;
            }
            break;
        }
    }

    if (bestTau <= 0 || bestTauValue > 0.35f)
    {
        return std::nullopt;
    }

    const int left = std::max(1, bestTau - 1);
    const int center = bestTau;
    const int right = std::min(half - 1, bestTau + 1);
    const float yl = cmndf[static_cast<size_t>(left)];
    const float yc = cmndf[static_cast<size_t>(center)];
    const float yr = cmndf[static_cast<size_t>(right)];
    const float denom = (yl - 2.0f * yc + yr);
    float correction = 0.0f;
    if (std::abs(denom) > 1.0e-6f)
    {
        correction = 0.5f * (yl - yr) / denom;
    }

    const float refinedTau = static_cast<float>(bestTau) + correction;
    if (refinedTau <= 0.0f)
    {
        return std::nullopt;
    }

    return static_cast<float>(sr / refinedTau);
}

