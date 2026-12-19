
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
            juce::Colour(0xff191919));

        button.setColour(
            juce::TextButton::textColourOffId,
            juce::Colours::white);

        button.setColour(
            juce::TextButton::buttonOnColourId,
            juce::Colour(0xffa90020));
    };

    addAndMakeVisible(browserButton);
    addAndMakeVisible(patchButton);
    addAndMakeVisible(arpButton);
    addAndMakeVisible(fxButton);
    addAndMakeVisible(bypassButton);

    styleButton(browserButton);
    styleButton(patchButton);
    styleButton(arpButton);
    styleButton(fxButton);
    styleButton(bypassButton);

    bypassButton.setClickingTogglesState(true);

    addAndMakeVisible(keySelector);

    keySelector.addItem("C MINOR", 1);
    keySelector.addItem("D MINOR", 2);
    keySelector.addItem("F MINOR", 3);
    keySelector.addItem("G MINOR", 4);
    keySelector.addItem("A MINOR", 5);
    keySelector.setSelectedId(1);

    addAndMakeVisible(bpmControl);

    bpmControl.setSliderStyle(
        juce::Slider::RotaryHorizontalVerticalDrag);

    bpmControl.setTextBoxStyle(
        juce::Slider::TextBoxBelow,
        false, 65, 20);

    bpmControl.setRange(40, 240, 1);
    bpmControl.setValue(140);

    bpmControl.setColour(
        juce::Slider::rotarySliderFillColourId,
        juce::Colour(0xffff1744));

    bpmControl.setColour(
        juce::Slider::thumbColourId,
        juce::Colours::white);
}

void RoddoSonicverseAudioProcessorEditor::paint(
    juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff080808));

    g.setColour(juce::Colour(0xff171717));
    g.fillRoundedRectangle(
        getLocalBounds().toFloat().reduced(8), 12);

    g.setColour(juce::Colour(0xffff1744));
    g.drawRoundedRectangle(
        getLocalBounds().toFloat().reduced(8), 12, 2);

    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(30.0f, juce::Font::bold));

    g.drawText(
        "RODDO SONICVERSE",
        25, 15, 550, 45,
        juce::Justification::centredLeft);

    g.setColour(juce::Colour(0xffff1744));
    g.fillRect(25, 65, getWidth() - 50, 2);

    g.setColour(juce::Colour(0xff111111));
    g.fillRoundedRectangle(
        25.0f, 100.0f,
        (float)getWidth() - 50.0f, 300.0f, 12.0f);

    g.setColour(juce::Colour(0xffff1744));
    g.drawRoundedRectangle(
        25.0f, 100.0f,
        (float)getWidth() - 50.0f, 300.0f, 12.0f, 1.5f);

    g.setColour(juce::Colour(0xffff1744));

    for (int i = 0; i < 24; ++i)
    {
        float x = 65.0f + i * 40.0f;
        float height = 35.0f +
            std::abs(std::sin(i * 0.7f)) * 100.0f;

        g.drawLine(
            x, 250.0f - height / 2.0f,
            x, 250.0f + height / 2.0f,
            2.0f);
    }

    g.setColour(juce::Colours::white);
    g.setFont(16.0f);

    g.drawText(
        "SOUND DESIGN  |  KEY VIEW  |  SPECTRUM",
        45, 110, 450, 25,
        juce::Justification::centredLeft);

    g.drawText(
        "MASTER CONTROL",
        35, 425, 250, 25,
        juce::Justification::centredLeft);

    g.drawText(
        "KEY",
        720, 425, 80, 25,
        juce::Justification::centred);

    g.drawText(
        "BPM",
        880, 425, 80, 25,
        juce::Justification::centred);
}

void RoddoSonicverseAudioProcessorEditor::resized()
{
    browserButton.setBounds(25, 75, 110, 30);
    patchButton.setBounds(140, 75, 90, 30);
    arpButton.setBounds(235, 75, 75, 30);
    fxButton.setBounds(315, 75, 75, 30);
    bypassButton.setBounds(950, 75, 120, 30);

    keySelector.setBounds(700, 460, 120, 35);
    bpmControl.setBounds(850, 450, 120, 120);
}
