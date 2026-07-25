#pragma once

#include "../dsp/AutoTuneProcessor.h"
#include "../dsp/ColorProcessors.h"
#include "../model/AppState.h"

#include <juce_audio_devices/juce_audio_devices.h>
#include <juce_dsp/juce_dsp.h>

class LiveAudioEngine final : private juce::AudioIODeviceCallback
{
public:
    LiveAudioEngine();
    ~LiveAudioEngine() override;

    juce::StringArray getInputDevices() const;
    juce::StringArray getOutputDevices() const;

    bool selectDevices(const juce::String& inputDeviceName, const juce::String& outputDeviceName);

    bool start();
    void stop();
    bool isRunning() const noexcept;

    EngineParameters& parameters() noexcept;
    AnalysisSnapshot getLatestAnalysis() const;
    juce::String getDetectedKeyLabel() const;
    juce::String getLastError() const;
    juce::String getAudioStatusLabel() const;
    juce::AudioDeviceManager& deviceManagerRef() noexcept;

private:
    void audioDeviceAboutToStart(juce::AudioIODevice* device) override;
    void audioDeviceStopped() override;
    void audioDeviceIOCallbackWithContext(const float* const* inputChannelData,
                                          int numInputChannels,
                                          float* const* outputChannelData,
                                          int numOutputChannels,
                                          int numSamples,
                                          const juce::AudioIODeviceCallbackContext& context) override;

    juce::AudioDeviceManager deviceManager;
    EngineParameters params;

    AutoTuneProcessor autoTune;
    WarmProcessor warm;
    AirProcessor air;
    HarmonyProcessor harmony;
    DelayProcessor delay;
    juce::dsp::Reverb reverb;

    juce::AudioBuffer<float> monoBuffer;
    juce::AudioBuffer<float> stereoBuffer;

    mutable juce::CriticalSection stateLock;
    AnalysisSnapshot latestAnalysis;
    juce::String lastError;
    juce::String currentDeviceType;
    bool running = false;
    double currentSampleRate = 48000.0;
    int currentBufferSize = 64;
};

