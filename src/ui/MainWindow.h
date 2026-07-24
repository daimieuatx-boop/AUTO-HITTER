#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
class MainWindow final : public juce::DocumentWindow
{
public:
    explicit MainWindow(const juce::String& name);
    ~MainWindow() override;

    void closeButtonPressed() override;

};

