# Auto Tune LIVE - Architecture

## 1. Product Goal

One-click live vocal tuner for users without music theory knowledge:

1. Select Mic
2. Select Output
3. Press Start
4. Sing

Everything else is adaptive and automatic.

## 2. Runtime Topology

```text
Audio Driver (ASIO/WASAPI)
        |
        v
LiveAudioEngine (AudioIODeviceCallback)
        |
        +--> AutoTuneProcessor (mono analysis + correction)
        |       |- PitchDetectorYIN
        |       |- KeyDetector
        |       |- Genre + section inference
        |       `- Pitch correction core (streamed resampling shifter)
        |
        +--> HarmonyProcessor (2/3 voice style layer)
        +--> WarmProcessor (EQ + compression + saturation)
        +--> AirProcessor (high-shelf + stereo widening)
        +--> Reverb + Delay
        |
        v
Stereo Output
```

## 3. UI Layer

`MainComponent` exposes only high-level controls:

- Devices (Mic / Output)
- Start/Stop
- Tune Strength
- Warm / Air / Harmony
- Reverb / Delay
- Monitor
- Mic / Music / Master

No advanced engineering parameters are exposed.

## 4. Adaptive AI Strategy (Realtime Heuristics)

The current implementation performs lightweight online inference:

- Voice range hint from detected pitch
- Rap/singing hint from zero-crossing + energy
- Genre profile from pitch/energy/noise pattern
- BPM hint from transient spacing
- Verse/Hook segmentation from energy envelope
- Key/scales from rolling pitch-class histogram

These signals drive dynamic correction aggressiveness to mimic modern trap/pop live tuning behavior.

## 5. Low-Latency Principles

- 48kHz + 64 samples target setup
- No dynamic memory allocation in critical callback loops
- Small, bounded DSP stages
- Simple lock usage only for snapshot handoff to UI

## 6. Upgrade Path to Studio Grade

1. Replace pitch shifter core with high-quality PSOLA or phase-vocoder with formant preservation.
2. Add optional CREPE ONNX runtime path for robust pitch confidence.
3. Add robust key-change tracking with HMM/Kalman smoothing.
4. Add offline/online benchmark suite (CPU, latency, artifact score).
5. Add supervised profile classifier trained on genre-tagged stems.

