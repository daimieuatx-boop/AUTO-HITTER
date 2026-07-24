#pragma once

#include <optional>
#include <vector>

class PitchDetectorYIN
{
public:
    void prepare(double sampleRate, int maxBlockSize);
    std::optional<float> detectPitchHz(const float* monoSamples, int numSamples);

private:
    double sr = 48000.0;
    int analysisSize = 2048;
    int minTau = 24;
    int maxTau = 1024;

    std::vector<float> scratch;
    std::vector<float> diff;
    std::vector<float> cmndf;
};

