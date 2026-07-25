#pragma once

#include "../model/AppState.h"
#include "KeyDetector.h"
#include "PitchDetectorYIN.h"

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_core/juce_core.h>
#include <vector>

class AutoTuneProcessor
{
public:
    void prepare(double sampleRate, int maxBlockSize);
    void reset();

    AnalysisSnapshot process(juce::AudioBuffer<float>& monoBuffer, const EngineParameters& params);
    juce::String getDetectedKeyLabel() const;

private:
    float quantizeSemitoneDelta(float pitchHz, int keyRoot, bool keyMinor) const;
    void updateRhythmAndSection(const float* samples, int numSamples, float rms, AnalysisSnapshot& snapshot);
    GenreProfile inferGenre(float pitchHz, float rms, float zcr) const;

    PitchDetectorYIN pitchDetector;
    KeyDetector keyDetector;

    AnalysisSnapshot currentSnapshot;
    juce::CriticalSection snapshotLock;

    double sr = 48000.0;
    int maxBlock = 512;

    float smoothedShiftSemitone = 0.0f;
    float pitchReadIndex = 0.0f;
    int pitchWriteIndex = 0;
    std::vector<float> pitchDelayLine;

    double globalTimeSeconds = 0.0;
    float lastOnsetTime = 0.0f;
    float lastRms = 0.0f;
    float lastStablePitchHz = 0.0f;
    int blocksWithoutPitch = 0;

    std::vector<float> analysisRingBuffer;
    std::vector<float> analysisScratchBuffer;
    int analysisWindowSamples = 1024;
    int analysisWriteIndex = 0;
    int analysisFillCount = 0;
    int pitchDetectBlockCountdown = 0;
};

