#include "LiveAudioEngine.h"

#include <algorithm>

namespace
{
juce::StringArray collectDevices(bool wantsInput)
{
    juce::OwnedArray<juce::AudioIODeviceType> types;
    juce::AudioDeviceManager tempManager;
    tempManager.createAudioDeviceTypes(types);

    juce::StringArray names;
    for (auto* type : types)
    {
        type->scanForDevices();
        names.addArray(type->getDeviceNames(wantsInput));
    }
    names.removeDuplicates(false);
    return names;
}
} // namespace

LiveAudioEngine::LiveAudioEngine()
{
    const auto initError = deviceManager.initialiseWithDefaultDevices(2, 2);
    if (initError.isNotEmpty())
    {
        lastError = initError;
    }
}

LiveAudioEngine::~LiveAudioEngine()
{
    stop();
}

juce::StringArray LiveAudioEngine::getInputDevices() const
{
    return collectDevices(true);
}

juce::StringArray LiveAudioEngine::getOutputDevices() const
{
    return collectDevices(false);
}

bool LiveAudioEngine::selectDevices(const juce::String& inputDeviceName, const juce::String& outputDeviceName)
{
    juce::AudioDeviceManager::AudioDeviceSetup setup;
    deviceManager.getAudioDeviceSetup(setup);

    setup.inputDeviceName = inputDeviceName;
    setup.outputDeviceName = outputDeviceName;
    setup.sampleRate = 48000.0;
    setup.bufferSize = 64;

    setup.useDefaultInputChannels = false;
    setup.useDefaultOutputChannels = false;
    setup.inputChannels.clear();
    setup.outputChannels.clear();
    setup.inputChannels.setBit(0);
    setup.inputChannels.setBit(1);
    setup.outputChannels.setBit(0);
    setup.outputChannels.setBit(1);

    const auto err = deviceManager.setAudioDeviceSetup(setup, true);
    const bool ok = err.isEmpty();
    if (!ok)
    {
        const juce::ScopedLock lock(stateLock);
        lastError = err;
    }
    return ok;
}

bool LiveAudioEngine::start()
{
    if (running)
    {
        return true;
    }
    deviceManager.addAudioCallback(this);
    running = true;
    return true;
}

void LiveAudioEngine::stop()
{
    if (!running)
    {
        return;
    }
    deviceManager.removeAudioCallback(this);
    running = false;
}

bool LiveAudioEngine::isRunning() const noexcept
{
    return running;
}

EngineParameters& LiveAudioEngine::parameters() noexcept
{
    return params;
}

AnalysisSnapshot LiveAudioEngine::getLatestAnalysis() const
{
    const juce::ScopedLock lock(stateLock);
    return latestAnalysis;
}

juce::String LiveAudioEngine::getDetectedKeyLabel() const
{
    return autoTune.getDetectedKeyLabel();
}

juce::String LiveAudioEngine::getLastError() const
{
    const juce::ScopedLock lock(stateLock);
    return lastError;
}

void LiveAudioEngine::audioDeviceAboutToStart(juce::AudioIODevice* device)
{
    if (device == nullptr)
    {
        return;
    }

    currentSampleRate = std::max(32000.0, device->getCurrentSampleRate());
    const auto block = std::max(32, device->getCurrentBufferSizeSamples());

    monoBuffer.setSize(1, block, false, true, true);
    stereoBuffer.setSize(2, block, false, true, true);

    autoTune.prepare(currentSampleRate, block);

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = currentSampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(block);
    spec.numChannels = 2;

    warm.prepare(spec);
    air.prepare(spec);
    harmony.prepare(currentSampleRate, block);
    delay.prepare(spec);
    reverb.prepare(spec);
}

void LiveAudioEngine::audioDeviceStopped()
{
    monoBuffer.setSize(1, 0);
    stereoBuffer.setSize(2, 0);
    autoTune.reset();
    warm.reset();
    air.reset();
    harmony.reset();
    delay.reset();
}

void LiveAudioEngine::audioDeviceIOCallbackWithContext(const float* const* inputChannelData,
                                                       int numInputChannels,
                                                       float* const* outputChannelData,
                                                       int numOutputChannels,
                                                       int numSamples,
                                                       const juce::AudioIODeviceCallbackContext&)
{
    for (int out = 0; out < numOutputChannels; ++out)
    {
        if (auto* ch = outputChannelData[out])
        {
            juce::FloatVectorOperations::clear(ch, numSamples);
        }
    }

    if (numSamples <= 0 || numOutputChannels <= 0)
    {
        return;
    }

    monoBuffer.setSize(1, numSamples, false, false, true);
    stereoBuffer.setSize(2, numSamples, false, false, true);

    auto* mono = monoBuffer.getWritePointer(0);
    const float micGain = params.micVolume.load();

    if (numInputChannels <= 0 || inputChannelData[0] == nullptr)
    {
        juce::FloatVectorOperations::clear(mono, numSamples);
    }
    else
    {
        auto* in = inputChannelData[0];
        for (int i = 0; i < numSamples; ++i)
        {
            mono[i] = in[i] * micGain;
        }
    }

    auto snapshot = autoTune.process(monoBuffer, params);

    auto* left = stereoBuffer.getWritePointer(0);
    auto* right = stereoBuffer.getWritePointer(1);
    auto* processedMono = monoBuffer.getReadPointer(0);
    for (int i = 0; i < numSamples; ++i)
    {
        left[i] = processedMono[i];
        right[i] = processedMono[i];
    }

    harmony.process(stereoBuffer, params.harmonyMode.load(), snapshot.keyRoot, snapshot.keyMinor);

    if (params.warmEnabled.load())
    {
        warm.process(stereoBuffer, 0.75f);
    }
    if (params.airEnabled.load())
    {
        air.process(stereoBuffer, 0.7f);
    }

    juce::dsp::Reverb::Parameters reverbParams;
    const float reverbValue = juce::jlimit(0.0f, 1.0f, params.reverbAmount.load() / 100.0f);
    reverbParams.roomSize = 0.25f + 0.65f * reverbValue;
    reverbParams.damping = 0.35f;
    reverbParams.wetLevel = reverbValue * 0.4f;
    reverbParams.dryLevel = 1.0f - reverbValue * 0.15f;
    reverbParams.width = 1.0f;
    reverb.setParameters(reverbParams);

    juce::dsp::AudioBlock<float> block(stereoBuffer);
    reverb.process(juce::dsp::ProcessContextReplacing<float>(block));
    delay.process(stereoBuffer, params.delayAmount.load() / 100.0f, snapshot.detectedBpm);

    if (!params.monitorEnabled.load())
    {
        stereoBuffer.clear();
    }

    stereoBuffer.applyGain(params.masterVolume.load());

    for (int out = 0; out < numOutputChannels; ++out)
    {
        auto* dst = outputChannelData[out];
        if (dst == nullptr)
        {
            continue;
        }
        const auto* src = stereoBuffer.getReadPointer(std::min(out, 1));
        juce::FloatVectorOperations::copy(dst, src, numSamples);
    }

    const juce::ScopedLock lock(stateLock);
    latestAnalysis = snapshot;
}

