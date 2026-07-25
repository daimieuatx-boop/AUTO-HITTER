#include "AutoTuneProcessor.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace
{
constexpr std::array<int, 7> kMajorIntervals { 0, 2, 4, 5, 7, 9, 11 };
constexpr std::array<int, 7> kMinorIntervals { 0, 2, 3, 5, 7, 8, 10 };

float clamp01(const float x)
{
    return std::clamp(x, 0.0f, 1.0f);
}
} // namespace

void AutoTuneProcessor::prepare(double sampleRate, int maxBlockSize)
{
    sr = sampleRate;
    maxBlock = maxBlockSize;
    pitchDetector.prepare(sr, maxBlock);
    keyDetector.reset();

    pitchDelayLine.assign(static_cast<size_t>(std::max(4096, maxBlockSize * 16)), 0.0f);
    pitchWriteIndex = 0;
    pitchReadIndex = static_cast<float>(pitchDelayLine.size() - 1024);
    smoothedShiftSemitone = 0.0f;
    globalTimeSeconds = 0.0;
    lastOnsetTime = 0.0f;
    lastRms = 0.0f;
    lastStablePitchHz = 0.0f;
    blocksWithoutPitch = 0;

    analysisWindowSamples = std::clamp(maxBlockSize * 16, 1024, 4096);
    analysisRingBuffer.assign(static_cast<size_t>(analysisWindowSamples), 0.0f);
    analysisScratchBuffer.assign(static_cast<size_t>(analysisWindowSamples), 0.0f);
    analysisWriteIndex = 0;
    analysisFillCount = 0;
    pitchDetectBlockCountdown = 0;
}

void AutoTuneProcessor::reset()
{
    keyDetector.reset();
    std::fill(pitchDelayLine.begin(), pitchDelayLine.end(), 0.0f);
    pitchWriteIndex = 0;
    pitchReadIndex = static_cast<float>(pitchDelayLine.empty() ? 0.0f : pitchDelayLine.size() - 1024.0f);
    smoothedShiftSemitone = 0.0f;
    globalTimeSeconds = 0.0;
    lastOnsetTime = 0.0f;
    lastRms = 0.0f;
    lastStablePitchHz = 0.0f;
    blocksWithoutPitch = 0;
    std::fill(analysisRingBuffer.begin(), analysisRingBuffer.end(), 0.0f);
    std::fill(analysisScratchBuffer.begin(), analysisScratchBuffer.end(), 0.0f);
    analysisWriteIndex = 0;
    analysisFillCount = 0;
    pitchDetectBlockCountdown = 0;
}

AnalysisSnapshot AutoTuneProcessor::process(juce::AudioBuffer<float>& monoBuffer, const EngineParameters& params)
{
    auto snapshot = currentSnapshot;
    const int numSamples = monoBuffer.getNumSamples();
    auto* mono = monoBuffer.getWritePointer(0);

    float energy = 0.0f;
    float zeroCross = 0.0f;
    for (int i = 0; i < numSamples; ++i)
    {
        energy += mono[i] * mono[i];
        if (i > 0 && ((mono[i - 1] >= 0.0f) != (mono[i] >= 0.0f)))
        {
            zeroCross += 1.0f;
        }
    }
    const float rms = std::sqrt(energy / std::max(1, numSamples));
    const float zcr = zeroCross / std::max(1, numSamples);

    for (int i = 0; i < numSamples; ++i)
    {
        analysisRingBuffer[static_cast<size_t>(analysisWriteIndex)] = mono[i];
        analysisWriteIndex = (analysisWriteIndex + 1) % analysisWindowSamples;
        analysisFillCount = std::min(analysisFillCount + 1, analysisWindowSamples);
    }

    bool hasFreshPitch = false;
    if (analysisFillCount >= analysisWindowSamples)
    {
        if (--pitchDetectBlockCountdown <= 0)
        {
            const int oldestIndex = analysisWriteIndex;
            for (int i = 0; i < analysisWindowSamples; ++i)
            {
                const int idx = (oldestIndex + i) % analysisWindowSamples;
                analysisScratchBuffer[static_cast<size_t>(i)] = analysisRingBuffer[static_cast<size_t>(idx)];
            }

            if (const auto pitch = pitchDetector.detectPitchHz(analysisScratchBuffer.data(), analysisWindowSamples))
            {
                const float p = *pitch;
                if (p > 65.0f && p < 1100.0f)
                {
                    snapshot.detectedPitchHz = p;
                    lastStablePitchHz = p;
                    blocksWithoutPitch = 0;
                    hasFreshPitch = true;
                    keyDetector.pushPitch(p);
                    snapshot = keyDetector.estimateKey(snapshot);
                }
            }

            pitchDetectBlockCountdown = 2;
        }
    }

    if (!hasFreshPitch)
    {
        ++blocksWithoutPitch;
        if (rms > 0.01f && lastStablePitchHz > 0.0f && blocksWithoutPitch < 28)
        {
            snapshot.detectedPitchHz = lastStablePitchHz;
            keyDetector.pushPitch(lastStablePitchHz);
            snapshot = keyDetector.estimateKey(snapshot);
        }
        else if (rms <= 0.008f)
        {
            snapshot.detectedPitchHz = 0.0f;
        }
    }

    snapshot.profile = inferGenre(snapshot.detectedPitchHz, rms, zcr);
    snapshot.isMaleVoice = snapshot.detectedPitchHz < 165.0f || snapshot.detectedPitchHz <= 0.0f;
    snapshot.isRap = (snapshot.profile == GenreProfile::rapTrap || snapshot.profile == GenreProfile::hyperpop);
    updateRhythmAndSection(mono, numSamples, rms, snapshot);

    float styleTuneBias = 0.0f;
    switch (snapshot.profile)
    {
        case GenreProfile::rapTrap: styleTuneBias = 11.0f; break;
        case GenreProfile::hyperpop: styleTuneBias = 15.0f; break;
        case GenreProfile::edm: styleTuneBias = 13.0f; break;
        case GenreProfile::ballad: styleTuneBias = 5.0f; break;
        case GenreProfile::pop: styleTuneBias = 8.0f; break;
        case GenreProfile::unknown: styleTuneBias = 7.0f; break;
    }

    const float userStrength = clamp01(params.tuneStrength.load() / 100.0f);
    const float shapedStrength = std::pow(userStrength, 0.45f);
    const float effectiveStrength = clamp01(shapedStrength + (styleTuneBias / 100.0f));
    const float semitoneDelta = quantizeSemitoneDelta(snapshot.detectedPitchHz, snapshot.keyRoot, snapshot.keyMinor);
    const float punch = 1.08f + 0.24f * effectiveStrength;
    float targetShift = juce::jlimit(-1.4f, 1.4f, semitoneDelta * effectiveStrength * punch);

    float correctionSpeed = 0.36f + effectiveStrength * 0.58f;
    if (snapshot.section == VocalSection::hook)
    {
        correctionSpeed += 0.06f;
    }
    if (snapshot.profile == GenreProfile::pop
        || snapshot.profile == GenreProfile::ballad
        || snapshot.profile == GenreProfile::unknown)
    {
        correctionSpeed += 0.04f;
    }
    if (snapshot.isRap)
    {
        correctionSpeed += 0.05f;
    }
    if (rms < 0.012f)
    {
        targetShift *= 0.82f;
        correctionSpeed *= 0.85f;
    }

    correctionSpeed = juce::jlimit(0.2f, 0.97f, correctionSpeed);
    smoothedShiftSemitone = juce::jmap(correctionSpeed, smoothedShiftSemitone, targetShift);

    const float ratio = std::pow(2.0f, smoothedShiftSemitone / 12.0f);
    const int size = static_cast<int>(pitchDelayLine.size());
    const int baseDelay = std::clamp(static_cast<int>(sr * 0.0075), 96, size / 3); // around 7.5ms internal safety offset

    for (int i = 0; i < numSamples; ++i)
    {
        const float in = mono[i];
        pitchDelayLine[static_cast<size_t>(pitchWriteIndex)] = in;
        pitchWriteIndex = (pitchWriteIndex + 1) % size;

        const int i0 = static_cast<int>(pitchReadIndex) % size;
        const int i1 = (i0 + 1) % size;
        const float frac = pitchReadIndex - std::floor(pitchReadIndex);
        const float shifted = juce::jmap(frac, pitchDelayLine[static_cast<size_t>(i0)], pitchDelayLine[static_cast<size_t>(i1)]);
        mono[i] = shifted;

        pitchReadIndex += ratio;
        while (pitchReadIndex >= static_cast<float>(size))
        {
            pitchReadIndex -= static_cast<float>(size);
        }
        while (pitchReadIndex < 0.0f)
        {
            pitchReadIndex += static_cast<float>(size);
        }

        float distance = static_cast<float>(pitchWriteIndex) - pitchReadIndex;
        if (distance < 0.0f)
        {
            distance += static_cast<float>(size);
        }
        if (distance < static_cast<float>(baseDelay / 2) || distance > static_cast<float>(size - 32))
        {
            pitchReadIndex = static_cast<float>(pitchWriteIndex - baseDelay);
            while (pitchReadIndex < 0.0f)
            {
                pitchReadIndex += static_cast<float>(size);
            }
        }
    }

    {
        const juce::ScopedLock lock(snapshotLock);
        currentSnapshot = snapshot;
    }
    return snapshot;
}

juce::String AutoTuneProcessor::getDetectedKeyLabel() const
{
    const juce::ScopedLock lock(snapshotLock);
    const auto root = std::clamp(currentSnapshot.keyRoot, 0, 11);
    return juce::String(kNoteNames[static_cast<size_t>(root)]) + (currentSnapshot.keyMinor ? " Minor" : " Major");
}

float AutoTuneProcessor::quantizeSemitoneDelta(float pitchHz, int keyRoot, bool keyMinor) const
{
    if (!(pitchHz > 0.0f))
    {
        return 0.0f;
    }

    const auto& scale = keyMinor ? kMinorIntervals : kMajorIntervals;
    const float midi = 69.0f + 12.0f * std::log2(pitchHz / 440.0f);
    const int nearestMidi = static_cast<int>(std::lround(midi));
    float bestDistance = 99.0f;
    int bestTarget = nearestMidi;

    for (int octave = -1; octave <= 1; ++octave)
    {
        for (const int interval : scale)
        {
            const int candidate = ((nearestMidi / 12) + octave) * 12 + keyRoot + interval;
            const float dist = std::abs(static_cast<float>(candidate) - midi);
            if (dist < bestDistance)
            {
                bestDistance = dist;
                bestTarget = candidate;
            }
        }
    }

    return static_cast<float>(bestTarget) - midi;
}

void AutoTuneProcessor::updateRhythmAndSection(const float*, int numSamples, float rms, AnalysisSnapshot& snapshot)
{
    globalTimeSeconds += static_cast<double>(numSamples) / sr;

    const float timeSeconds = static_cast<float>(globalTimeSeconds);
    const float attack = rms - lastRms;
    if (attack > 0.05f && timeSeconds - lastOnsetTime > 0.16f)
    {
        const float interval = timeSeconds - lastOnsetTime;
        if (interval > 0.2f && interval < 1.2f)
        {
            snapshot.detectedBpm = juce::jlimit(70.0f, 180.0f, 60.0f / interval);
        }
        lastOnsetTime = timeSeconds;
    }
    lastRms = rms;

    if (rms > 0.085f)
    {
        snapshot.section = VocalSection::hook;
    }
    else if (rms > 0.025f)
    {
        snapshot.section = VocalSection::verse;
    }
    else
    {
        snapshot.section = VocalSection::unknown;
    }
}

GenreProfile AutoTuneProcessor::inferGenre(float pitchHz, float rms, float zcr) const
{
    if (zcr > 0.18f && rms > 0.035f)
    {
        return GenreProfile::rapTrap;
    }
    if (zcr > 0.22f && pitchHz > 180.0f)
    {
        return GenreProfile::hyperpop;
    }
    if (pitchHz > 240.0f && rms < 0.055f)
    {
        return GenreProfile::pop;
    }
    if (pitchHz < 170.0f && rms < 0.03f)
    {
        return GenreProfile::ballad;
    }
    if (rms > 0.1f)
    {
        return GenreProfile::edm;
    }
    return GenreProfile::unknown;
}

