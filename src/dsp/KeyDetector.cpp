#include "KeyDetector.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr std::array<float, 12> kKrumhanslMajor =
{
    6.35f, 2.23f, 3.48f, 2.33f, 4.38f, 4.09f, 2.52f, 5.19f, 2.39f, 3.66f, 2.29f, 2.88f
};

constexpr std::array<float, 12> kKrumhanslMinor =
{
    6.33f, 2.68f, 3.52f, 5.38f, 2.60f, 3.53f, 2.54f, 4.75f, 3.98f, 2.69f, 3.34f, 3.17f
};

float scoreTemplate(const std::array<float, 12>& histogram, const std::array<float, 12>& profile, int root)
{
    float score = 0.0f;
    for (int i = 0; i < 12; ++i)
    {
        score += histogram[static_cast<size_t>(i)] * profile[static_cast<size_t>((i - root + 12) % 12)];
    }
    return score;
}
} // namespace

void KeyDetector::reset()
{
    pitchClassHistogram.fill(0.0f);
}

void KeyDetector::pushPitch(float pitchHz)
{
    if (pitchHz <= 0.0f || !std::isfinite(pitchHz))
    {
        return;
    }

    const float midi = 69.0f + 12.0f * std::log2(pitchHz / 440.0f);
    const int pitchClass = (static_cast<int>(std::lround(midi)) % 12 + 12) % 12;

    for (float& v : pitchClassHistogram)
    {
        v *= 0.995f;
    }

    pitchClassHistogram[static_cast<size_t>(pitchClass)] += 1.0f;
}

AnalysisSnapshot KeyDetector::estimateKey(const AnalysisSnapshot& previous) const
{
    AnalysisSnapshot output = previous;

    float bestScore = -1.0f;
    bool bestMinor = false;
    int bestRoot = output.keyRoot;

    for (int root = 0; root < 12; ++root)
    {
        const float majorScore = scoreTemplate(pitchClassHistogram, kKrumhanslMajor, root);
        if (majorScore > bestScore)
        {
            bestScore = majorScore;
            bestRoot = root;
            bestMinor = false;
        }

        const float minorScore = scoreTemplate(pitchClassHistogram, kKrumhanslMinor, root);
        if (minorScore > bestScore)
        {
            bestScore = minorScore;
            bestRoot = root;
            bestMinor = true;
        }
    }

    float energy = 0.0f;
    for (const float v : pitchClassHistogram)
    {
        energy += v;
    }

    output.keyRoot = bestRoot;
    output.keyMinor = bestMinor;
    output.confidence = std::clamp(bestScore / (energy + 1.0e-6f), 0.0f, 1.0f);
    return output;
}

