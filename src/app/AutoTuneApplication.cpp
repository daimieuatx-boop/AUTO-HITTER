#include "AutoTuneApplication.h"
#include "../ui/MainWindow.h"

const juce::String AutoTuneApplication::getApplicationName()
{
    return "Auto Tune LIVE";
}

const juce::String AutoTuneApplication::getApplicationVersion()
{
    return "0.1.0";
}

bool AutoTuneApplication::moreThanOneInstanceAllowed()
{
    return true;
}

void AutoTuneApplication::initialise(const juce::String&)
{
    mainWindow = std::make_unique<MainWindow>(getApplicationName());
}

void AutoTuneApplication::shutdown()
{
    mainWindow.reset();
}

void AutoTuneApplication::systemRequestedQuit()
{
    quit();
}

void AutoTuneApplication::anotherInstanceStarted(const juce::String&)
{
}

