#include "PluginEditor.h"

RoddoSonicverseAudioProcessorEditor::RoddoSonicverseAudioProcessorEditor(RoddoSonicverseAudioProcessor& processor)
    : AudioProcessorEditor(&processor), audioProcessor(processor)
{
    setSize(1100, 720);
    auto styleButton = [](juce::TextButton& button)
    {
        button.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff181818));
        button.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
        button.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    };

    addAndMakeVisible(browserButton);
    addAndMakeVisible(patchButton);
    addAndMakeVisible(arpButton);
    addAndMakeVisible(fxButton);
    addAndMakeVisible(bypassButton);
    addAndMakeVisible(keySelector);
    addAndMakeVisible(bpmControl);

    styleButton(browserButton);
    styleButton(patchButton);
    styleButton(arpButton);
    styleButton(fxButton);
    styleButton(bypassButton);

    browserButton.onClick = [this] { selectPage(Page::browser); };
    patchButton.onClick = [this] { selectPage(Page::patch); };
    arpButton.onClick = [this] { selectPage(Page::arp); };
    fxButton.onClick = [this] { selectPage(Page::fx); };

    keySelector.addItem("C", 1);
    keySelector.addItem("D", 2);
    keySelector.addItem("E", 3);
    keySelector.addItem("F", 4);
    keySelector.addItem("G", 5);
    keySelector.addItem("A", 6);
    keySelector.addItem("B", 7);
    keySelector.setSelectedId(1);
    keySelector.onChange = [this] { repaint(); };

    bpmControl.setRange(40.0, 240.0, 1.0);
    bpmControl.setValue(120.0);
    bpmControl.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 25);
    bpmControl.onValueChange = [this] { repaint(); };
    updateTabButtonColours();
}

void RoddoSonicverseAudioProcessorEditor::selectPage(Page page)
{
    currentPage = page;
    updateTabButtonColours();
    repaint();
}

void RoddoSonicverseAudioProcessorEditor::updateTabButtonColours()
{
    const auto active = juce::Colour(0xffb51f24);
    const auto idle = juce::Colour(0xff181818);
    browserButton.setColour(juce::TextButton::buttonColourId, currentPage == Page::browser ? active : idle);
    patchButton.setColour(juce::TextButton::buttonColourId, currentPage == Page::patch ? active : idle);
    arpButton.setColour(juce::TextButton::buttonColourId, currentPage == Page::arp ? active : idle);
    fxButton.setColour(juce::TextButton::buttonColourId, currentPage == Page::fx ? active : idle);
}

void RoddoSonicverseAudioProcessorEditor::paint(juce::Graphics& g)
{
    const auto red = juce::Colour(0xffff2020);
    g.fillAll(juce::Colour(0xff080808));
    g.setColour(red);
    g.drawRect(getLocalBounds(), 3);
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(32.0f, juce::Font::bold));
    g.drawText("RODDO SONICVERSE", 30, 20, 650, 55, juce::Justification::centredLeft);
    g.setColour(red);
    g.drawLine(25.0f, 85.0f, 1075.0f, 85.0f, 3.0f);
    g.setColour(juce::Colours::white);
    g.setFont(18.0f);
    g.drawText("NEXT GENERATION SYNTHESIZER", 30, 100, 500, 30, juce::Justification::centredLeft);

    g.setColour(juce::Colour(0xff191919));
    g.fillRoundedRectangle(25.0f, 155.0f, 1050.0f, 450.0f, 12.0f);
    g.setColour(red);
    g.drawRoundedRectangle(25.0f, 155.0f, 1050.0f, 450.0f, 12.0f, 2.0f);
    g.setColour(juce::Colours::white);
    g.setFont(20.0f);
    g.drawText("SYNTH ENGINE", 45, 170, 300, 30, juce::Justification::centredLeft);
    g.setColour(red);
    g.drawLine(45.0f, 215.0f, 1050.0f, 215.0f, 2.0f);

    juce::String title;
    juce::String description;
    switch (currentPage)
    {
        case Page::browser:
            title = "PRESET BROWSER";
            description = "Preset library is not connected in this build yet.";
            break;
        case Page::patch:
            title = "PATCH EDITOR";
            description = "MIDI input drives the built-in oscillator. Advanced patch controls are still in development.";
            break;
        case Page::arp:
            title = "ARPEGGIATOR";
            description = "Arpeggiator controls are not implemented in this build yet.";
            break;
        case Page::fx:
            title = "EFFECTS";
            description = "Effects processing is not implemented in this build yet.";
            break;
    }

    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(24.0f, juce::Font::bold));
    g.drawText(title, 55, 245, 900, 40, juce::Justification::centredLeft);
    g.setFont(juce::Font(16.0f));
    g.setColour(juce::Colour(0xffc8c8c8));
    g.drawFittedText(description, 55, 300, 930, 55, juce::Justification::topLeft, 2);
    g.setColour(juce::Colours::grey);
    g.setFont(14.0f);
    g.drawText("KEY: " + keySelector.getText() + "     TEMPO: " + juce::String((int) bpmControl.getValue()) + " BPM",
               55, 545, 600, 25, juce::Justification::centredLeft);
    g.setColour(juce::Colours::white);
    g.setFont(13.0f);
    g.drawText("RODDO ENTERPRISES", 800, 650, 250, 25, juce::Justification::centredRight);
}

void RoddoSonicverseAudioProcessorEditor::resized()
{
    browserButton.setBounds(45, 115, 120, 30);
    patchButton.setBounds(180, 115, 120, 30);
    arpButton.setBounds(315, 115, 120, 30);
    fxButton.setBounds(450, 115, 120, 30);
    bypassButton.setBounds(900, 115, 130, 30);
    keySelector.setBounds(650, 115, 100, 30);
    bpmControl.setBounds(770, 110, 100, 50);
}
