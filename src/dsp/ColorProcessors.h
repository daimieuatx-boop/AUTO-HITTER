#pragma once

#include "../model/AppState.h"

#include <juce_dsp/juce_dsp.h>

class WarmProcessor
{
public:
    void prepare(const juce::dsp::ProcessSpec& spec);
    void process(juce::AudioBuffer<float>& buffer, float amount01);
    void reset();

private:
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> lowShelf;
    juce::dsp::Compressor<float> compressor;
    juce::dsp::WaveShaper<float> saturator;
    juce::AudioBuffer<float> wetBuffer;
};

class AirProcessor
{
public:
    void prepare(const juce::dsp::ProcessSpec& spec);
    void process(juce::AudioBuffer<float>& buffer, float amount01);
    void reset();

private:
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> highShelf;
    juce::dsp::DelayLine<float> stereoDelay { 256 };
    juce::AudioBuffer<float> wetBuffer;
    float phase = 0.0f;
};

class DelayProcessor
{
public:
    void prepare(const juce::dsp::ProcessSpec& spec);
    void process(juce::AudioBuffer<float>& buffer, float amount01, float bpmHint);
    void reset();

private:
    juce::dsp::DelayLine<float> leftDelay { 48000 };
    juce::dsp::DelayLine<float> rightDelay { 48000 };
    double sampleRate = 48000.0;
    float feedbackStateL = 0.0f;
    float feedbackStateR = 0.0f;
};

class HarmonyProcessor
{
public:
    void prepare(double sampleRate, int maxBlockSize);
    void process(juce::AudioBuffer<float>& buffer, HarmonyMode mode, int keyRoot, bool keyMinor);
    void reset();

private:
    juce::AudioBuffer<float> scratch;
    juce::SmoothedValue<float> blend;
};

