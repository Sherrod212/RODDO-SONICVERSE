
#include "PluginEditor.h"

RoddoSonicverseAudioProcessorEditor::
RoddoSonicverseAudioProcessorEditor(
    RoddoSonicverseAudioProcessor& processor)
    : AudioProcessorEditor(&processor),
      audioProcessor(processor)
{
    setSize(1100, 720);

    auto styleButton = [](juce::TextButton& button)
    {
        button.setColour(
            juce::TextButton::buttonColourId,
            juce::Colour(0xff181818));

        button.setColour(
            juce::TextButton::textColourOffId,
            juce::Colours::white);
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

    keySelector.addItem("C", 1);
    keySelector.addItem("D", 2);
    keySelector.addItem("E", 3);
    keySelector.addItem("F", 4);
    keySelector.addItem("G", 5);
    keySelector.addItem("A", 6);
    keySelector.addItem("B", 7);
    keySelector.setSelectedId(1);

    bpmControl.setRange(40.0, 240.0, 1.0);
    bpmControl.setValue(120.0);
    bpmControl.setTextBoxStyle(
        juce::Slider::TextBoxBelow, false, 70, 25);
}

void RoddoSonicverseAudioProcessorEditor::paint(
    juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff080808));

    g.setColour(juce::Colour(0xffff2020));
    g.drawRect(getLocalBounds(), 3);

    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(32.0f, juce::Font::bold));
    g.drawText("RODDO SONICVERSE",
        30, 20, 650, 55,
        juce::Justification::centredLeft);

    g.setColour(juce::Colour(0xffff2020));
    g.drawLine(25.0f, 85.0f, 1075.0f, 85.0f, 3.0f);

    g.setColour(juce::Colours::white);
    g.setFont(18.0f);
    g.drawText("NEXT GENERATION SYNTHESIZER",
        30, 100, 500, 30,
        juce::Justification::centredLeft);

    g.setColour(juce::Colour(0xff191919));
    g.fillRoundedRectangle(
        25.0f, 155.0f, 1050.0f, 450.0f, 12.0f);

    g.setColour(juce::Colour(0xffff2020));
    g.drawRoundedRectangle(
        25.0f, 155.0f, 1050.0f, 450.0f, 12.0f, 2.0f);

    g.setColour(juce::Colours::white);
    g.setFont(20.0f);
    g.drawText("SYNTH ENGINE",
        45, 170, 300, 30,
        juce::Justification::centredLeft);

    g.setColour(juce::Colour(0xffff2020));
    g.drawLine(45.0f, 215.0f, 1050.0f, 215.0f, 2.0f);

    g.setColour(juce::Colours::grey);
    g.setFont(15.0f);
    g.drawText("BROWSER     PATCH     ARPEGGIATOR     EFFECTS",
        45, 570, 700, 25,
        juce::Justification::centredLeft);

    g.setColour(juce::Colours::white);
    g.setFont(13.0f);
    g.drawText("RODDO ENTERPRISES",
        800, 650, 250, 25,
        juce::Justification::centredRight);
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
