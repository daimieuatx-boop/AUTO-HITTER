#include "MainWindow.h"
#include "MainComponent.h"

MainWindow::MainWindow(const juce::String& name)
    : juce::DocumentWindow(name,
                           juce::Colours::black,
                           juce::DocumentWindow::allButtons,
                           true)
{
    setUsingNativeTitleBar(true);
    setResizable(true, true);

    setContentOwned(new MainComponent(), true);

    centreWithSize(540, 760);
    setVisible(true);
}

MainWindow::~MainWindow()
{
    clearContentComponent();
}

void MainWindow::closeButtonPressed()
{
    juce::JUCEApplication::getInstance()->systemRequestedQuit();
}

