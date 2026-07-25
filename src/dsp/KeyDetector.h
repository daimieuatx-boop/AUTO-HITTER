#pragma once

#include "../model/AppState.h"

#include <array>

class KeyDetector
{
public:
    void reset();
    void pushPitch(float pitchHz);
    AnalysisSnapshot estimateKey(const AnalysisSnapshot& previous) const;

private:
    std::array<float, 12> pitchClassHistogram {};
};

