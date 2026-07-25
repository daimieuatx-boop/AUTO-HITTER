#pragma once

#include "../audio/LiveAudioEngine.h"

#include <juce_gui_basics/juce_gui_basics.h>

class MainComponent final : public juce::Component,
                            private juce::Timer
{
public:
    MainComponent();
    ~MainComponent() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    void timerCallback() override;
    void refreshDeviceLists();
    void bindUiToEngine();
    juce::String profileToText(GenreProfile profile) const;
    juce::String sectionToText(VocalSection section) const;

    LiveAudioEngine engine;

    juce::Label titleLabel;
    juce::Label micLabel;
    juce::ComboBox micBox;
    juce::Label outputLabel;
    juce::ComboBox outputBox;

    juce::Label keyTitle;
    juce::Label keyValue;
    juce::Label creatorLabel;
    juce::TextButton settingsButton;

    juce::TextButton startButton;

    juce::Label tuneLabel;
    juce::Slider tuneSlider;

    juce::ToggleButton warmToggle;
    juce::ToggleButton airToggle;

    juce::Label harmonyLabel;
    juce::ComboBox harmonyBox;

    juce::Label reverbLabel;
    juce::Slider reverbSlider;
    juce::Label delayLabel;
    juce::Slider delaySlider;
    juce::ToggleButton monitorToggle;

    juce::Label micVolLabel;
    juce::Slider micVolumeSlider;
    juce::Label musicVolLabel;
    juce::Slider musicVolumeSlider;
    juce::Label masterVolLabel;
    juce::Slider masterVolumeSlider;

    juce::Label statusLabel;
    bool started = false;
};

