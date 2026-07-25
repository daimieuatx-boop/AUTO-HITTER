#include "LiveAudioEngine.h"

#include <algorithm>
#include <cmath>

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

float clamp01(const float x)
{
    return juce::jlimit(0.0f, 1.0f, x);
}

juce::String chooseBestDeviceType(juce::AudioDeviceManager& manager,
                                  const juce::String& inputDeviceName,
                                  const juce::String& outputDeviceName)
{
    juce::String fallbackType;
    for (auto* type : manager.getAvailableDeviceTypes())
    {
        if (type == nullptr)
        {
            continue;
        }

        type->scanForDevices();
        const auto ins = type->getDeviceNames(true);
        const auto outs = type->getDeviceNames(false);
        const bool hasIn = ins.contains(inputDeviceName);
        const bool hasOut = outs.contains(outputDeviceName);

        if (!hasIn || !hasOut)
        {
            continue;
        }

        if (fallbackType.isEmpty())
        {
            fallbackType = type->getTypeName();
        }

        if (type->getTypeName().containsIgnoreCase("asio"))
        {
            return type->getTypeName();
        }
    }
    return fallbackType;
}
} // namespace

LiveAudioEngine::LiveAudioEngine()
{
    const auto initError = deviceManager.initialiseWithDefaultDevices(2, 2);
    if (initError.isNotEmpty())
    {
        lastError = initError;
    }

    currentDeviceType = deviceManager.getCurrentAudioDeviceType();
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
    const auto preferredType = chooseBestDeviceType(deviceManager, inputDeviceName, outputDeviceName);
    if (preferredType.isNotEmpty())
    {
        deviceManager.setCurrentAudioDeviceType(preferredType, true);
    }

    juce::AudioDeviceManager::AudioDeviceSetup setup;
    deviceManager.getAudioDeviceSetup(setup);

    setup.inputDeviceName = inputDeviceName;
    setup.outputDeviceName = outputDeviceName;
    setup.sampleRate = 48000.0;
    setup.bufferSize = preferredType.containsIgnoreCase("asio") ? 32 : 64;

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
    {
        const juce::ScopedLock lock(stateLock);
        currentDeviceType = deviceManager.getCurrentAudioDeviceType();
    }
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

juce::String LiveAudioEngine::getAudioStatusLabel() const
{
    const juce::ScopedLock lock(stateLock);
    const auto backend = currentDeviceType.isNotEmpty() ? currentDeviceType : "Unknown";
    return "Backend: " + backend
        + " | SR: " + juce::String(currentSampleRate, 0)
        + " | Buffer: " + juce::String(currentBufferSize);
}

juce::AudioDeviceManager& LiveAudioEngine::deviceManagerRef() noexcept
{
    return deviceManager;
}

void LiveAudioEngine::audioDeviceAboutToStart(juce::AudioIODevice* device)
{
    if (device == nullptr)
    {
        return;
    }

    currentSampleRate = std::max(32000.0, device->getCurrentSampleRate());
    const auto block = std::max(32, device->getCurrentBufferSizeSamples());
    {
        const juce::ScopedLock lock(stateLock);
        currentBufferSize = block;
        currentDeviceType = deviceManager.getCurrentAudioDeviceType();
    }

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

    const float* in0 = (numInputChannels > 0) ? inputChannelData[0] : nullptr;
    const float* in1 = (numInputChannels > 1) ? inputChannelData[1] : nullptr;

    if (in0 == nullptr && in1 == nullptr)
    {
        juce::FloatVectorOperations::clear(mono, numSamples);
    }
    else if (in0 != nullptr && in1 != nullptr)
    {
        // Scarlett users may connect to either channel 1 or 2.
        // Choose the hotter channel each block so tuning always engages.
        float e0 = 0.0f;
        float e1 = 0.0f;
        for (int i = 0; i < numSamples; ++i)
        {
            e0 += std::abs(in0[i]);
            e1 += std::abs(in1[i]);
        }

        const float* chosen = (e1 > e0 * 1.2f) ? in1 : in0;
        for (int i = 0; i < numSamples; ++i)
        {
            mono[i] = chosen[i] * micGain;
        }
    }
    else
    {
        const float* in = (in0 != nullptr) ? in0 : in1;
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

    float warmAmount = 0.8f;
    float airAmount = 0.42f;

    switch (snapshot.profile)
    {
        case GenreProfile::rapTrap:
            warmAmount = 0.84f;
            airAmount = 0.38f;
            break;
        case GenreProfile::pop:
            warmAmount = 0.8f;
            airAmount = 0.48f;
            break;
        case GenreProfile::ballad:
            warmAmount = 0.76f;
            airAmount = 0.4f;
            break;
        case GenreProfile::hyperpop:
            warmAmount = 0.86f;
            airAmount = 0.58f;
            break;
        case GenreProfile::edm:
            warmAmount = 0.82f;
            airAmount = 0.52f;
            break;
        case GenreProfile::unknown:
            // Publicly discussed Hoa Vinh-style live tone tends to be tuned + warm + airy
            // with moderate ambience, so this is used as the adaptive baseline.
            warmAmount = 0.84f;
            airAmount = 0.43f;
            break;
    }

    if (snapshot.section == VocalSection::hook)
    {
        airAmount += 0.03f;
    }

    warmAmount = juce::jlimit(0.58f, 0.94f, warmAmount);
    airAmount = juce::jlimit(0.28f, 0.7f, airAmount);

    if (params.warmEnabled.load())
    {
        warm.process(stereoBuffer, warmAmount);
    }
    if (params.airEnabled.load())
    {
        air.process(stereoBuffer, airAmount);
    }

    const float reverbValue = clamp01(params.reverbAmount.load() / 100.0f);
    const float delayValue = clamp01(params.delayAmount.load() / 100.0f);

    juce::dsp::Reverb::Parameters reverbParams;
    reverbParams.roomSize = 0.25f + 0.65f * reverbValue;
    reverbParams.damping = 0.44f;
    reverbParams.wetLevel = reverbValue * 0.52f;
    reverbParams.dryLevel = 1.0f - reverbValue * 0.22f;
    reverbParams.width = 1.0f;
    reverb.setParameters(reverbParams);

    juce::dsp::AudioBlock<float> block(stereoBuffer);
    reverb.process(juce::dsp::ProcessContextReplacing<float>(block));
    delay.process(stereoBuffer, delayValue, snapshot.detectedBpm);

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

