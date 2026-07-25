#include "MainComponent.h"

#include <array>
#include <juce_audio_utils/juce_audio_utils.h>

namespace
{
void styleKnob(juce::Slider& slider, const double min, const double max, const double value)
{
    slider.setSliderStyle(juce::Slider::LinearHorizontal);
    slider.setRange(min, max, 1.0);
    slider.setValue(value);
    slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 64, 24);
}
} // namespace

MainComponent::MainComponent()
{
    setOpaque(true);

    settingsButton.setButtonText("SETTINGS");
    settingsButton.onClick = [this]
    {
        auto* selector = new juce::AudioDeviceSelectorComponent(engine.deviceManagerRef(),
                                                                 1, 2, 1, 2,
                                                                 true, true, true, false);
        juce::DialogWindow::LaunchOptions options;
        options.content.setOwned(selector);
        options.dialogTitle = "Audio Settings";
        options.dialogBackgroundColour = juce::Colour::fromRGB(25, 27, 38);
        options.componentToCentreAround = this;
        options.escapeKeyTriggersCloseButton = true;
        options.useNativeTitleBar = true;
        options.resizable = false;
        options.launchAsync();

        refreshDeviceLists();
        statusLabel.setText("Audio settings updated. " + engine.getAudioStatusLabel(),
                            juce::dontSendNotification);
    };
    addAndMakeVisible(settingsButton);

    titleLabel.setText("AUTO TUNE LIVE", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(24.0f, juce::Font::bold));
    titleLabel.setJustificationType(juce::Justification::centred);
    titleLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(titleLabel);

    micLabel.setText("MIC", juce::dontSendNotification);
    micLabel.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.9f));
    addAndMakeVisible(micLabel);
    addAndMakeVisible(micBox);

    outputLabel.setText("OUTPUT", juce::dontSendNotification);
    outputLabel.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.9f));
    addAndMakeVisible(outputLabel);
    addAndMakeVisible(outputBox);

    keyTitle.setText("AUTO DETECT KEY", juce::dontSendNotification);
    keyTitle.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.9f));
    addAndMakeVisible(keyTitle);

    keyValue.setText("Detecting...", juce::dontSendNotification);
    keyValue.setFont(juce::Font(28.0f, juce::Font::bold));
    keyValue.setColour(juce::Label::textColourId, juce::Colours::deepskyblue);
    keyValue.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(keyValue);

    juce::String creatorText = "Tool do LANG VIET HOANG t";
    creatorText += juce::String::charToString(static_cast<juce::juce_wchar>(0x1EA1));
    creatorText += "o";
    creatorLabel.setText(creatorText, juce::dontSendNotification);
    creatorLabel.setJustificationType(juce::Justification::centred);
    creatorLabel.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.72f));
    creatorLabel.setFont(juce::Font(12.0f, juce::Font::plain));
    addAndMakeVisible(creatorLabel);

    startButton.setButtonText("START");
    startButton.setColour(juce::TextButton::buttonColourId, juce::Colour::fromRGB(0, 142, 255));
    startButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    startButton.onClick = [this]
    {
        if (!started)
        {
            const auto inText = micBox.getText();
            const auto outText = outputBox.getText();
            if (!engine.selectDevices(inText, outText))
            {
                statusLabel.setText("Device error: " + engine.getLastError(), juce::dontSendNotification);
                return;
            }
            started = engine.start();
            statusLabel.setText("Live started. " + engine.getAudioStatusLabel()
                                + " | If tone sounds dry, turn OFF Direct Monitor on Scarlett.",
                                juce::dontSendNotification);
            startButton.setButtonText("STOP");
            startButton.setColour(juce::TextButton::buttonColourId, juce::Colour::fromRGB(255, 74, 74));
        }
        else
        {
            engine.stop();
            started = false;
            statusLabel.setText("Engine stopped. Press START to process mic with autotune. "
                                + engine.getAudioStatusLabel(),
                                juce::dontSendNotification);
            startButton.setButtonText("START");
            startButton.setColour(juce::TextButton::buttonColourId, juce::Colour::fromRGB(0, 142, 255));
        }
    };
    addAndMakeVisible(startButton);

    tuneLabel.setText("Tune Strength", juce::dontSendNotification);
    tuneLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(tuneLabel);
    styleKnob(tuneSlider, 0.0, 100.0, 98.0);
    addAndMakeVisible(tuneSlider);

    warmToggle.setButtonText("Warm");
    warmToggle.setClickingTogglesState(true);
    addAndMakeVisible(warmToggle);

    airToggle.setButtonText("Air");
    airToggle.setClickingTogglesState(true);
    addAndMakeVisible(airToggle);

    harmonyLabel.setText("Harmony", juce::dontSendNotification);
    harmonyLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(harmonyLabel);
    harmonyBox.addItem("OFF", 1);
    harmonyBox.addItem("2 Voice", 2);
    harmonyBox.addItem("3 Voice", 3);
    harmonyBox.setSelectedId(1, juce::dontSendNotification);
    addAndMakeVisible(harmonyBox);

    reverbLabel.setText("Reverb", juce::dontSendNotification);
    reverbLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(reverbLabel);
    styleKnob(reverbSlider, 0.0, 100.0, 32.0);
    addAndMakeVisible(reverbSlider);

    delayLabel.setText("Delay", juce::dontSendNotification);
    delayLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(delayLabel);
    styleKnob(delaySlider, 0.0, 100.0, 22.0);
    addAndMakeVisible(delaySlider);

    monitorToggle.setButtonText("Monitor");
    monitorToggle.setClickingTogglesState(true);
    monitorToggle.setToggleState(true, juce::dontSendNotification);
    addAndMakeVisible(monitorToggle);

    micVolLabel.setText("Mic Volume", juce::dontSendNotification);
    micVolLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(micVolLabel);
    styleKnob(micVolumeSlider, 0.0, 120.0, 100.0);
    addAndMakeVisible(micVolumeSlider);

    musicVolLabel.setText("Music Volume", juce::dontSendNotification);
    musicVolLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(musicVolLabel);
    styleKnob(musicVolumeSlider, 0.0, 120.0, 80.0);
    addAndMakeVisible(musicVolumeSlider);

    masterVolLabel.setText("Master Volume", juce::dontSendNotification);
    masterVolLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(masterVolLabel);
    styleKnob(masterVolumeSlider, 0.0, 120.0, 90.0);
    addAndMakeVisible(masterVolumeSlider);

    statusLabel.setText("Ready. Select devices and press START.", juce::dontSendNotification);
    statusLabel.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.85f));
    addAndMakeVisible(statusLabel);

    auto& p = engine.parameters();
    warmToggle.setToggleState(p.warmEnabled.load(), juce::dontSendNotification);
    airToggle.setToggleState(p.airEnabled.load(), juce::dontSendNotification);
    monitorToggle.setToggleState(p.monitorEnabled.load(), juce::dontSendNotification);

    tuneSlider.setValue(p.tuneStrength.load(), juce::dontSendNotification);
    reverbSlider.setValue(p.reverbAmount.load(), juce::dontSendNotification);
    delaySlider.setValue(p.delayAmount.load(), juce::dontSendNotification);
    micVolumeSlider.setValue(p.micVolume.load() * 100.0f, juce::dontSendNotification);
    musicVolumeSlider.setValue(p.musicVolume.load() * 100.0f, juce::dontSendNotification);
    masterVolumeSlider.setValue(p.masterVolume.load() * 100.0f, juce::dontSendNotification);

    refreshDeviceLists();
    bindUiToEngine();
    startTimerHz(8);
}

MainComponent::~MainComponent()
{
    engine.stop();
}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour::fromRGB(13, 16, 24));

    juce::ColourGradient bg(juce::Colour::fromRGB(18, 22, 34), 0.0f, 0.0f,
                            juce::Colour::fromRGB(9, 11, 18), 0.0f, static_cast<float>(getHeight()), false);
    g.setGradientFill(bg);
    g.fillRect(getLocalBounds());

    auto card = getLocalBounds().reduced(14);
    g.setColour(juce::Colour::fromRGBA(255, 255, 255, 26));
    g.fillRoundedRectangle(card.toFloat(), 18.0f);
    g.setColour(juce::Colour::fromRGBA(255, 255, 255, 40));
    g.drawRoundedRectangle(card.toFloat(), 18.0f, 1.0f);
}

void MainComponent::resized()
{
    auto area = getLocalBounds().reduced(24);
    auto topRow = area.removeFromTop(34);
    settingsButton.setBounds(topRow.removeFromRight(120).reduced(0, 1));
    titleLabel.setBounds(topRow);
    area.removeFromTop(8);

    const auto rowHeight = 28;
    const auto controlHeight = 30;

    micLabel.setBounds(area.removeFromTop(rowHeight));
    micBox.setBounds(area.removeFromTop(controlHeight));
    area.removeFromTop(8);

    outputLabel.setBounds(area.removeFromTop(rowHeight));
    outputBox.setBounds(area.removeFromTop(controlHeight));
    area.removeFromTop(10);

    keyTitle.setBounds(area.removeFromTop(rowHeight));
    keyValue.setBounds(area.removeFromTop(42));
    creatorLabel.setBounds(area.removeFromTop(20));
    area.removeFromTop(8);

    startButton.setBounds(area.removeFromTop(56));
    area.removeFromTop(12);

    tuneLabel.setBounds(area.removeFromTop(rowHeight));
    tuneSlider.setBounds(area.removeFromTop(36));
    area.removeFromTop(6);

    auto togglesRow = area.removeFromTop(34);
    warmToggle.setBounds(togglesRow.removeFromLeft(togglesRow.getWidth() / 2).reduced(0, 2));
    airToggle.setBounds(togglesRow.reduced(0, 2));
    area.removeFromTop(8);

    harmonyLabel.setBounds(area.removeFromTop(rowHeight));
    harmonyBox.setBounds(area.removeFromTop(controlHeight));
    area.removeFromTop(6);

    reverbLabel.setBounds(area.removeFromTop(rowHeight));
    reverbSlider.setBounds(area.removeFromTop(34));
    area.removeFromTop(4);

    delayLabel.setBounds(area.removeFromTop(rowHeight));
    delaySlider.setBounds(area.removeFromTop(34));
    area.removeFromTop(4);

    monitorToggle.setBounds(area.removeFromTop(30));
    area.removeFromTop(6);

    micVolLabel.setBounds(area.removeFromTop(rowHeight));
    micVolumeSlider.setBounds(area.removeFromTop(32));
    musicVolLabel.setBounds(area.removeFromTop(rowHeight));
    musicVolumeSlider.setBounds(area.removeFromTop(32));
    masterVolLabel.setBounds(area.removeFromTop(rowHeight));
    masterVolumeSlider.setBounds(area.removeFromTop(32));
    area.removeFromTop(8);

    statusLabel.setBounds(area.removeFromTop(52));
}

void MainComponent::timerCallback()
{
    if (!started)
    {
        statusLabel.setText("Ready. Select devices and press START. " + engine.getAudioStatusLabel(),
                            juce::dontSendNotification);
        return;
    }

    auto snapshot = engine.getLatestAnalysis();

    keyValue.setText(engine.getDetectedKeyLabel(), juce::dontSendNotification);

    const auto bpmText = snapshot.detectedBpm > 0.0f ? juce::String(snapshot.detectedBpm, 1) : " -- ";
    const auto pitchText = snapshot.detectedPitchHz > 0.0f ? juce::String(snapshot.detectedPitchHz, 1) + " Hz" : " -- ";
    statusLabel.setText(engine.getAudioStatusLabel()
                        + " | Profile: " + profileToText(snapshot.profile)
                        + " | Section: " + sectionToText(snapshot.section)
                        + " | BPM: " + bpmText
                        + " | Pitch: " + pitchText,
                        juce::dontSendNotification);
}

void MainComponent::refreshDeviceLists()
{
    micBox.clear();
    outputBox.clear();

    const auto ins = engine.getInputDevices();
    const auto outs = engine.getOutputDevices();

    int idx = 1;
    for (const auto& in : ins)
    {
        micBox.addItem(in, idx++);
    }
    idx = 1;
    for (const auto& out : outs)
    {
        outputBox.addItem(out, idx++);
    }

    if (micBox.getNumItems() > 0)
    {
        const int preferred = ins.indexOf("Focusrite USB ASIO");
        micBox.setSelectedItemIndex(preferred >= 0 ? preferred : 0, juce::dontSendNotification);
    }
    if (outputBox.getNumItems() > 0)
    {
        const int preferred = outs.indexOf("Focusrite USB ASIO");
        outputBox.setSelectedItemIndex(preferred >= 0 ? preferred : 0, juce::dontSendNotification);
    }
}

void MainComponent::bindUiToEngine()
{
    auto& p = engine.parameters();

    tuneSlider.onValueChange = [&p, this]
    {
        p.tuneStrength.store(static_cast<float>(tuneSlider.getValue()));
    };
    warmToggle.onClick = [&p, this]
    {
        p.warmEnabled.store(warmToggle.getToggleState());
    };
    airToggle.onClick = [&p, this]
    {
        p.airEnabled.store(airToggle.getToggleState());
    };
    harmonyBox.onChange = [&p, this]
    {
        switch (harmonyBox.getSelectedId())
        {
            case 2: p.harmonyMode.store(HarmonyMode::twoVoice); break;
            case 3: p.harmonyMode.store(HarmonyMode::threeVoice); break;
            case 1:
            default: p.harmonyMode.store(HarmonyMode::off); break;
        }
    };
    reverbSlider.onValueChange = [&p, this]
    {
        p.reverbAmount.store(static_cast<float>(reverbSlider.getValue()));
    };
    delaySlider.onValueChange = [&p, this]
    {
        p.delayAmount.store(static_cast<float>(delaySlider.getValue()));
    };
    monitorToggle.onClick = [&p, this]
    {
        p.monitorEnabled.store(monitorToggle.getToggleState());
    };
    micVolumeSlider.onValueChange = [&p, this]
    {
        p.micVolume.store(static_cast<float>(micVolumeSlider.getValue() / 100.0));
    };
    musicVolumeSlider.onValueChange = [&p, this]
    {
        p.musicVolume.store(static_cast<float>(musicVolumeSlider.getValue() / 100.0));
    };
    masterVolumeSlider.onValueChange = [&p, this]
    {
        p.masterVolume.store(static_cast<float>(masterVolumeSlider.getValue() / 100.0));
    };

    tuneSlider.onValueChange();
    harmonyBox.onChange();
    reverbSlider.onValueChange();
    delaySlider.onValueChange();
    monitorToggle.onClick();
    micVolumeSlider.onValueChange();
    musicVolumeSlider.onValueChange();
    masterVolumeSlider.onValueChange();
}

juce::String MainComponent::profileToText(const GenreProfile profile) const
{
    switch (profile)
    {
        case GenreProfile::rapTrap: return "Rap Trap";
        case GenreProfile::pop: return "Pop";
        case GenreProfile::ballad: return "Ballad";
        case GenreProfile::hyperpop: return "Hyperpop";
        case GenreProfile::edm: return "EDM";
        case GenreProfile::unknown:
        default: return "Adaptive";
    }
}

juce::String MainComponent::sectionToText(const VocalSection section) const
{
    switch (section)
    {
        case VocalSection::verse: return "Verse";
        case VocalSection::hook: return "Hook";
        case VocalSection::unknown:
        default: return "Unknown";
    }
}

