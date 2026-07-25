#include "ColorProcessors.h"

#include <algorithm>
#include <cmath>

namespace
{
float clamp01(const float x)
{
    return std::clamp(x, 0.0f, 1.0f);
}
} // namespace

void WarmProcessor::prepare(const juce::dsp::ProcessSpec& spec)
{
    lowShelf.state = juce::dsp::IIR::Coefficients<float>::makeLowShelf(spec.sampleRate, 220.0, 0.707, juce::Decibels::decibelsToGain(4.0f));
    lowShelf.prepare(spec);

    compressor.setThreshold(-20.0f);
    compressor.setRatio(4.0f);
    compressor.setAttack(3.5f);
    compressor.setRelease(95.0f);
    compressor.prepare(spec);

    saturator.functionToUse = [](const float x)
    {
        return std::tanh(x * 2.05f);
    };
    saturator.prepare(spec);
    wetBuffer.setSize(static_cast<int>(spec.numChannels), static_cast<int>(spec.maximumBlockSize), false, true, true);
}

void WarmProcessor::process(juce::AudioBuffer<float>& buffer, float amount01)
{
    const float amount = clamp01(amount01);
    if (amount <= 0.0001f)
    {
        return;
    }

    wetBuffer.setSize(buffer.getNumChannels(), buffer.getNumSamples(), false, false, true);
    wetBuffer.makeCopyOf(buffer, true);

    juce::dsp::AudioBlock<float> wetBlock(wetBuffer);
    lowShelf.process(juce::dsp::ProcessContextReplacing<float>(wetBlock));
    compressor.process(juce::dsp::ProcessContextReplacing<float>(wetBlock));
    saturator.process(juce::dsp::ProcessContextReplacing<float>(wetBlock));

    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        buffer.applyGain(ch, 0, buffer.getNumSamples(), 1.0f - amount);
        buffer.addFrom(ch, 0, wetBuffer, ch, 0, wetBuffer.getNumSamples(), amount);
    }
}

void WarmProcessor::reset()
{
    lowShelf.reset();
    compressor.reset();
    saturator.reset();
    wetBuffer.clear();
}

void AirProcessor::prepare(const juce::dsp::ProcessSpec& spec)
{
    highShelf.state = juce::dsp::IIR::Coefficients<float>::makeHighShelf(spec.sampleRate, 5200.0, 0.707, juce::Decibels::decibelsToGain(3.0f));
    highShelf.prepare(spec);
    stereoDelay.prepare(spec);
    stereoDelay.setMaximumDelayInSamples(192);
    stereoDelay.reset();
    wetBuffer.setSize(static_cast<int>(spec.numChannels), static_cast<int>(spec.maximumBlockSize), false, true, true);
    phase = 0.0f;
}

void AirProcessor::process(juce::AudioBuffer<float>& buffer, float amount01)
{
    const float amount = clamp01(amount01);
    if (amount <= 0.0001f)
    {
        return;
    }

    if (buffer.getNumChannels() < 2)
    {
        return;
    }

    wetBuffer.setSize(buffer.getNumChannels(), buffer.getNumSamples(), false, false, true);
    wetBuffer.makeCopyOf(buffer, true);

    juce::dsp::AudioBlock<float> wetBlock(wetBuffer);
    highShelf.process(juce::dsp::ProcessContextReplacing<float>(wetBlock));

    auto* right = wetBuffer.getWritePointer(1);
    for (int i = 0; i < wetBuffer.getNumSamples(); ++i)
    {
        const float depth = 6.0f + 2.0f * std::sin(phase);
        phase += 0.002f;
        if (phase > juce::MathConstants<float>::twoPi)
        {
            phase -= juce::MathConstants<float>::twoPi;
        }

        stereoDelay.pushSample(0, right[i]);
        right[i] = stereoDelay.popSample(0, depth);
    }

    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        buffer.applyGain(ch, 0, buffer.getNumSamples(), 1.0f - amount);
        buffer.addFrom(ch, 0, wetBuffer, ch, 0, wetBuffer.getNumSamples(), amount);
    }
}

void AirProcessor::reset()
{
    highShelf.reset();
    stereoDelay.reset();
    wetBuffer.clear();
}

void DelayProcessor::prepare(const juce::dsp::ProcessSpec& spec)
{
    sampleRate = spec.sampleRate;
    leftDelay.prepare(spec);
    rightDelay.prepare(spec);
    leftDelay.setMaximumDelayInSamples(static_cast<int>(sampleRate));
    rightDelay.setMaximumDelayInSamples(static_cast<int>(sampleRate));
    reset();
}

void DelayProcessor::process(juce::AudioBuffer<float>& buffer, float amount01, float bpmHint)
{
    const float amount = clamp01(amount01);
    if (amount <= 0.0001f || buffer.getNumChannels() < 2)
    {
        return;
    }

    const float bpm = (bpmHint > 1.0f) ? bpmHint : 120.0f;
    const float beatSamples = static_cast<float>((60.0 / bpm) * sampleRate);
    const float leftTime = beatSamples * 0.125f;
    const float rightTime = beatSamples * 0.1875f;
    const float feedback = 0.12f + amount * 0.55f;
    const float wetGain = 0.06f + amount * 0.45f;

    auto* left = buffer.getWritePointer(0);
    auto* right = buffer.getWritePointer(1);

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        leftDelay.pushSample(0, left[i] + feedbackStateL * feedback);
        rightDelay.pushSample(0, right[i] + feedbackStateR * feedback);

        feedbackStateL = leftDelay.popSample(0, leftTime);
        feedbackStateR = rightDelay.popSample(0, rightTime);

        left[i] += feedbackStateL * wetGain;
        right[i] += feedbackStateR * wetGain;
    }
}

void DelayProcessor::reset()
{
    leftDelay.reset();
    rightDelay.reset();
    feedbackStateL = 0.0f;
    feedbackStateR = 0.0f;
}

void HarmonyProcessor::prepare(double sampleRate, int maxBlockSize)
{
    scratch.setSize(2, maxBlockSize, false, true, true);
    blend.reset(sampleRate, 0.05);
    blend.setCurrentAndTargetValue(0.0f);
}

void HarmonyProcessor::process(juce::AudioBuffer<float>& buffer, HarmonyMode mode, int, bool)
{
    if (buffer.getNumChannels() < 2)
    {
        return;
    }

    float target = 0.0f;
    switch (mode)
    {
        case HarmonyMode::off: target = 0.0f; break;
        case HarmonyMode::twoVoice: target = 0.24f; break;
        case HarmonyMode::threeVoice: target = 0.36f; break;
    }
    blend.setTargetValue(target);

    scratch.setSize(buffer.getNumChannels(), buffer.getNumSamples(), false, false, true);
    scratch.makeCopyOf(buffer, true);

    auto* dryL = buffer.getWritePointer(0);
    auto* dryR = buffer.getWritePointer(1);
    auto* srcL = scratch.getReadPointer(0);
    auto* srcR = scratch.getReadPointer(1);

    const int delayA = 9;
    const int delayB = 17;
    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        const int readA = std::max(0, i - delayA);
        const int readB = std::max(0, i - delayB);

        const float harmonyA = 0.5f * (srcL[readA] + srcR[readA]);
        const float harmonyB = 0.5f * (srcL[readB] + srcR[readB]);
        const float wet = blend.getNextValue();

        dryL[i] = dryL[i] * (1.0f - wet) + (dryL[i] + harmonyA * 0.25f + harmonyB * 0.18f) * wet;
        dryR[i] = dryR[i] * (1.0f - wet) + (dryR[i] - harmonyA * 0.18f + harmonyB * 0.25f) * wet;
    }
}

void HarmonyProcessor::reset()
{
    scratch.clear();
    blend.setCurrentAndTargetValue(0.0f);
}

