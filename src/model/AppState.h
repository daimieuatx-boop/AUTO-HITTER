#pragma once

#include <array>
#include <atomic>
#include <cstdint>

enum class HarmonyMode : std::uint8_t
{
    off = 0,
    twoVoice,
    threeVoice
};

enum class GenreProfile : std::uint8_t
{
    unknown = 0,
    rapTrap,
    pop,
    ballad,
    hyperpop,
    edm
};

enum class VocalSection : std::uint8_t
{
    unknown = 0,
    verse,
    hook
};

struct AnalysisSnapshot
{
    float detectedPitchHz = 0.0f;
    float detectedBpm = 0.0f;
    bool isMaleVoice = true;
    bool isRap = false;
    GenreProfile profile = GenreProfile::unknown;
    VocalSection section = VocalSection::unknown;
    int keyRoot = 0;
    bool keyMinor = false;
    float confidence = 0.0f;
};

struct EngineParameters
{
    std::atomic<float> tuneStrength { 90.0f }; // 0..100
    std::atomic<bool> warmEnabled { false };
    std::atomic<bool> airEnabled { false };
    std::atomic<HarmonyMode> harmonyMode { HarmonyMode::off };
    std::atomic<float> reverbAmount { 22.0f }; // 0..100
    std::atomic<float> delayAmount { 15.0f }; // 0..100
    std::atomic<bool> monitorEnabled { true };
    std::atomic<float> micVolume { 1.0f }; // 0..1.2
    std::atomic<float> musicVolume { 0.8f }; // reserved for future backing track input
    std::atomic<float> masterVolume { 0.9f }; // 0..1.2
};

inline constexpr std::array<const char*, 12> kNoteNames =
{
    "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"
};

