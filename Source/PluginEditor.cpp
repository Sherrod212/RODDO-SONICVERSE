#include "PluginEditor.h"

RoddoSonicverseAudioProcessorEditor::RoddoSonicverseAudioProcessorEditor(RoddoSonicverseAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(1100, 720);
    auto style = [](juce::TextButton& b) {
        b.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff191919));
        b.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
        b.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    };
    for (auto* b : { &browserButton, &patchButton, &arpButton, &fxButton }) { addAndMakeVisible(*b); style(*b); }
    browserButton.onClick = [this]{ selectPage(Page::browser); };
    patchButton.onClick = [this]{ selectPage(Page::patch); };
    arpButton.onClick = [this]{ selectPage(Page::arp); };
    fxButton.onClick = [this]{ selectPage(Page::fx); };
    for (auto note : { "C", "D", "E", "F", "G", "A", "B" }) keySelector.addItem(note, keySelector.getNumItems()+1);
    keySelector.setSelectedId(1);
    addAndMakeVisible(keySelector);
    waveformSelector.addItem("SINE", 1); waveformSelector.addItem("SQUARE", 2);
    waveformSelector.addItem("SAW", 3); waveformSelector.addItem("PULSE", 4);
    waveformSelector.setSelectedId(3);
    waveformSelector.onChange = [this] { audioProcessor.parameters.getParameter("WAVE")->setValueNotifyingHost((float)(waveformSelector.getSelectedId()-1)/3.0f); };
    addAndMakeVisible(waveformSelector);
    bpmControl.setRange(40, 240, 1); bpmControl.setValue(120);
    bpmControl.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 20);
    addAndMakeVisible(bpmControl);
    const std::array<juce::String,10> ids{"MIX","DETUNE","CUTOFF","RESONANCE","ATTACK","DECAY","SUSTAIN","RELEASE","GAIN","GAIN"};
    const std::array<juce::String,10> labels{"OSC MIX","DETUNE","CUTOFF","RESONANCE","ATTACK","DECAY","SUSTAIN","RELEASE","MASTER","OUTPUT"};
    for (int i=0;i<10;++i) {
        knobs[(size_t)i] = std::make_unique<juce::Slider>();
        knobs[(size_t)i]->setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        knobs[(size_t)i]->setTextBoxStyle(juce::Slider::TextBoxBelow, false, 62, 18);
        knobs[(size_t)i]->setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff2525));
        knobs[(size_t)i]->setColour(juce::Slider::thumbColourId, juce::Colours::white);
        addAndMakeVisible(*knobs[(size_t)i]);
        knobLabels[(size_t)i] = std::make_unique<juce::Label>();
        knobLabels[(size_t)i]->setText(labels[(size_t)i], juce::dontSendNotification);
        knobLabels[(size_t)i]->setJustificationType(juce::Justification::centred);
        knobLabels[(size_t)i]->setColour(juce::Label::textColourId, juce::Colours::white);
        addAndMakeVisible(*knobLabels[(size_t)i]);
        attachments[(size_t)i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.parameters, ids[(size_t)i], *knobs[(size_t)i]);
    }
    updateTabButtonColours();
}
void RoddoSonicverseAudioProcessorEditor::selectPage(Page p) { currentPage=p; updateTabButtonColours(); repaint(); }
void RoddoSonicverseAudioProcessorEditor::updateTabButtonColours()
{
    const auto active=juce::Colour(0xffb51f24), idle=juce::Colour(0xff191919);
    browserButton.setColour(juce::TextButton::buttonColourId,currentPage==Page::browser?active:idle);
    patchButton.setColour(juce::TextButton::buttonColourId,currentPage==Page::patch?active:idle);
    arpButton.setColour(juce::TextButton::buttonColourId,currentPage==Page::arp?active:idle);
    fxButton.setColour(juce::TextButton::buttonColourId,currentPage==Page::fx?active:idle);
}
void RoddoSonicverseAudioProcessorEditor::paint(juce::Graphics& g)
{
    const auto red=juce::Colour(0xffff2525);
    g.fillAll(juce::Colour(0xff070707));
    g.setColour(red); g.drawRect(getLocalBounds(),3);
    g.setColour(juce::Colours::white); g.setFont(juce::Font(31.0f,juce::Font::bold));
    g.drawText("RODDO SONICVERSE",28,15,600,55,juce::Justification::centredLeft);
    g.setColour(juce::Colour(0xffb8b8b8)); g.setFont(15.0f);
    g.drawText("NEXT GENERATION SYNTHESIZER  /  RODDO ENTERPRISES",30,70,700,25,juce::Justification::centredLeft);
    g.setColour(red); g.drawLine(25,102,1075,102,2);
    g.setColour(juce::Colour(0xff141414)); g.fillRoundedRectangle(20.0f,150.0f,1060.0f,535.0f,12.0f);
    g.setColour(red); g.drawRoundedRectangle(20.0f,150.0f,1060.0f,535.0f,12.0f,2.0f);
    g.setColour(juce::Colours::white); g.setFont(18.0f); g.drawText("SYNTH ENGINE",40,158,300,30,juce::Justification::centredLeft);
    g.setColour(red); g.drawLine(40,192,1060,192,2);
    g.setColour(juce::Colour(0xff242424)); g.fillRoundedRectangle(38,210,1024,205,8);
    g.setColour(red); g.drawRoundedRectangle(38,210,1024,205,8,1.5f);
    g.setColour(juce::Colours::white); g.setFont(15.0f); g.drawText("OSCILLATOR / FILTER / ENVELOPE",55,218,500,25,juce::Justification::centredLeft);
    // Stylised piano register on the left of the sound display
    for(int i=0;i<18;++i) {
        const int y=250+i*8;
        g.setColour(i%7==0?juce::Colour(0xffb51f24):juce::Colour(0xff777777));
        g.drawRect(55,y,42,7,1);
    }
    g.setColour(juce::Colour(0xff050505)); g.fillRoundedRectangle(115,248,925,150,5);
    g.setColour(juce::Colour(0xff292929));
    for(int i=0;i<24;++i) g.drawVerticalLine(120+i*38,252.0f,392.0f);
    g.setColour(juce::Colour(0xffa71920));
    juce::Path wave; wave.startNewSubPath(120,325);
    for(int x=121;x<1035;++x) wave.lineTo((float)x,325.0f+(float)std::sin(x*0.045)*25.0f);
    g.strokePath(wave,juce::PathStrokeType(2.0f));
    g.setColour(juce::Colours::white); g.setFont(14.0f);
    g.drawText("SOUND DESIGN CONTROLS",45,430,400,22,juce::Justification::centredLeft);
    g.setColour(red); g.drawLine(45,454,1050,454,1.5f);
    g.setColour(juce::Colours::grey); g.setFont(12.0f);
    g.drawText("10 LIVE SYNTH PARAMETERS  |  MIDI POLYPHONY  |  REAL-TIME OSCILLATORS",45,660,800,18,juce::Justification::centredLeft);
}
void RoddoSonicverseAudioProcessorEditor::resized()
{
    browserButton.setBounds(35,112,112,28); patchButton.setBounds(155,112,112,28);
    arpButton.setBounds(275,112,112,28); fxButton.setBounds(395,112,112,28);
    keySelector.setBounds(720,112,80,28); waveformSelector.setBounds(525,112,110,28);
    bpmControl.setBounds(830,105,100,48);
    const int x0=55, gap=101;
    for(int i=0;i<10;++i) {
        const int x=x0+i*gap;
        knobLabels[(size_t)i]->setBounds(x,475,88,20);
        knobs[(size_t)i]->setBounds(x+5,495,78,125);
    }
}
