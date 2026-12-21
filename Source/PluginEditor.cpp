#include "PluginEditor.h"

namespace
{
const juce::Colour background (0xff07080b);
const juce::Colour surface    (0xff14171d);
const juce::Colour surface2   (0xff20242c);
const juce::Colour red        (0xffff1744);
const juce::Colour silver     (0xffd7dbe2);
const juce::Colour muted      (0xff89909b);
}

RoddoSonicverseAudioProcessorEditor::
RoddoSonicverseAudioProcessorEditor(RoddoSonicverseAudioProcessor& processor)
    : AudioProcessorEditor(&processor), audioProcessor(processor)
{
    setSize(1100, 720);
    setResizable(true, true);
    setResizeLimits(900, 620, 1600, 1000);

    auto styleButton = [](juce::TextButton& b)
    {
        b.setColour(juce::TextButton::buttonColourId, surface2);
        b.setColour(juce::TextButton::buttonOnColourId, red);
        b.setColour(juce::TextButton::textColourOffId, silver);
        b.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
        b.setClickingTogglesState(true);
    };

    for (auto* b : { &browserButton, &patchButton, &arpButton, &fxButton, &bypassButton })
    {
        addAndMakeVisible(*b);
        styleButton(*b);
    }
    browserButton.setToggleState(true, juce::dontSendNotification);

    addAndMakeVisible(keySelector);
    const juce::StringArray keys { "C MIN", "C# MIN", "D MIN", "D# MIN", "E MIN", "F MIN",
                                   "F# MIN", "G MIN", "G# MIN", "A MIN", "A# MIN", "B MIN" };
    for (int i = 0; i < keys.size(); ++i)
        keySelector.addItem(keys[i], i + 1);
    keySelector.setSelectedId(1);
    keySelector.setColour(juce::ComboBox::backgroundColourId, surface2);
    keySelector.setColour(juce::ComboBox::textColourId, silver);
    keySelector.setColour(juce::ComboBox::outlineColourId, red);

    addAndMakeVisible(bpmControl);
    bpmControl.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    bpmControl.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 55, 18);
    bpmControl.setRange(40.0, 240.0, 1.0);
    bpmControl.setValue(140.0);
    bpmControl.setColour(juce::Slider::rotarySliderFillColourId, red);
    bpmControl.setColour(juce::Slider::thumbColourId, silver);
    bpmControl.setColour(juce::Slider::textBoxTextColourId, silver);
    bpmControl.setColour(juce::Slider::textBoxBackgroundColourId, surface2);
}

void RoddoSonicverseAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(background);
    auto outer = getLocalBounds().toFloat().reduced(8.0f);
    g.setColour(surface);
    g.fillRoundedRectangle(outer, 12.0f);
    g.setColour(red);
    g.drawRoundedRectangle(outer, 12.0f, 1.5f);

    // Branded header
    g.setColour(silver);
    g.setFont(juce::Font(juce::FontOptions(28.0f).withStyle("Bold")));
    g.drawText("RODDO", 25, 13, 135, 38, juce::Justification::centredLeft);
    g.setColour(red);
    g.drawText("SONICVERSE", 158, 13, 260, 38, juce::Justification::centredLeft);
    g.setColour(muted);
    g.setFont(juce::Font(10.0f, juce::Font::bold));
    g.drawText("VIRTUAL INSTRUMENT  /  STUDIO EDITION", 28, 48, 360, 16,
               juce::Justification::centredLeft);
    g.setColour(red);
    g.fillRect(24, 69, getWidth() - 48, 2);

    auto card = [&g](float x, float y, float w, float h, const juce::String& name)
    {
        g.setColour(juce::Colour(0xff101318));
        g.fillRoundedRectangle(x, y, w, h, 7.0f);
        g.setColour(juce::Colour(0xff343943));
        g.drawRoundedRectangle(x, y, w, h, 7.0f, 1.0f);
        g.setColour(red);
        g.fillRect(x + 10.0f, y + 10.0f, 3.0f, 15.0f);
        g.setColour(silver);
        g.setFont(juce::Font(11.0f, juce::Font::bold));
        g.drawText(name, (int)x + 20, (int)y + 7, (int)w - 28, 21,
                   juce::Justification::centredLeft);
    };

    const float top = 112.0f;
    const float bottom = (float)getHeight() - 145.0f;
    const float centerX = 238.0f;
    const float centerW = (float)getWidth() - 488.0f;
    const float rightX = (float)getWidth() - 238.0f;

    card(22.0f, top, 204.0f, bottom - top, "SOUND BROWSER");
    card(centerX, top, centerW, bottom - top, "SONIC ENGINE  /  LIVE VIEW");
    card(rightX, top, 216.0f, bottom - top, "PRESETS + FX");

    // Sound categories
    const juce::StringArray categories { "ALL SOUNDS", "808 & BASS", "KEYS", "LEADS",
        "PADS", "PLUCKS", "STRINGS", "DRUM KITS", "CINEMATIC" };
    int y = 151;
    for (int i = 0; i < categories.size(); ++i)
    {
        g.setColour(i == 0 ? juce::Colour(0xff3a101b) : surface2);
        g.fillRoundedRectangle(33.0f, (float)y, 181.0f, 29.0f, 4.0f);
        g.setColour(i == 0 ? red : silver);
        g.setFont(juce::Font(10.0f));
        g.drawText(categories[i], 44, y, 160, 29, juce::Justification::centredLeft);
        y += 36;
    }
    g.setColour(muted);
    g.setFont(juce::Font(8.5f));
    g.drawText("SOUND LIBRARY PREVIEW", 34, (int)bottom - 20, 180, 14, juce::Justification::centredLeft);

    // Central spectrum display
    const float sx = centerX + 12.0f, sy = 151.0f;
    const float sw = centerW - 24.0f, sh = bottom - top - 52.0f;
    g.setColour(juce::Colour(0xff090b0f));
    g.fillRoundedRectangle(sx, sy, sw, sh, 5.0f);
    g.setColour(juce::Colour(0xff292e37));
    for (int i = 1; i < 9; ++i)
        g.drawHorizontalLine((int)(sy + sh * i / 9.0f), sx, sx + sw);
    for (int i = 1; i < 12; ++i)
        g.drawVerticalLine((int)(sx + sw * i / 12.0f), sy, sy + sh);
    g.setColour(muted);
    g.setFont(juce::Font(9.0f));
    g.drawText("SPECTRUM  /  KEY VIEW", (int)sx + 10, (int)sy + 8, 190, 16,
               juce::Justification::centredLeft);

    juce::Path trace;
    for (int i = 0; i <= 160; ++i)
    {
        const float x = sx + 10.0f + (sw - 20.0f) * i / 160.0f;
        const float wave = std::sin(i * 0.16f) * 20.0f
                         + std::sin(i * 0.047f) * 31.0f
                         + std::sin(i * 0.39f) * 7.0f;
        const float yy = sy + sh * 0.49f + wave;
        if (i == 0) trace.startNewSubPath(x, yy); else trace.lineTo(x, yy);
    }
    g.setColour(red.withAlpha(0.18f));
    g.strokePath(trace, juce::PathStrokeType(8.0f));
    g.setColour(red);
    g.strokePath(trace, juce::PathStrokeType(2.0f));

    const juce::StringArray layerNames { "LAYER 1  ANALOG", "LAYER 2  WAVETABLE", "LAYER 3  SAMPLE" };
    const float layerY = sy + sh - 38.0f;
    for (int i = 0; i < layerNames.size(); ++i)
    {
        float x = sx + 7.0f + i * (sw - 14.0f) / 3.0f;
        float w = (sw - 20.0f) / 3.0f;
        g.setColour(i == 0 ? juce::Colour(0xff3a101b) : surface2);
        g.fillRoundedRectangle(x, layerY, w, 25.0f, 4.0f);
        g.setColour(i == 0 ? red : muted);
        g.setFont(juce::Font(8.0f, juce::Font::bold));
        g.drawText(layerNames[i], (int)x, (int)layerY, (int)w, 25,
                   juce::Justification::centred);
    }

    // Preset browser and effect rack
    const juce::StringArray presets { "MIDNIGHT KEYS", "808 MONSTER", "VELVET PLUCK",
        "DARK MATTER", "ATLANTA LEAD", "CINEMA PAD", "RODDO CLASSIC" };
    y = 151;
    for (int i = 0; i < presets.size(); ++i)
    {
        g.setColour(i == 0 ? juce::Colour(0xff3a101b) : surface2);
        g.fillRoundedRectangle(rightX + 8.0f, (float)y, 200.0f, 29.0f, 4.0f);
        g.setColour(i == 0 ? red : silver);
        g.setFont(juce::Font(9.0f));
        g.drawText(presets[i], (int)rightX + 17, y, 185, 29, juce::Justification::centredLeft);
        y += 35;
    }
    g.setColour(red);
    g.drawLine(rightX + 8.0f, (float)y + 3.0f, rightX + 208.0f, (float)y + 3.0f, 1.0f);
    g.setColour(silver);
    g.setFont(juce::Font(10.0f, juce::Font::bold));
    g.drawText("FX RACK", (int)rightX + 8, y + 10, 190, 20, juce::Justification::centredLeft);
    g.setColour(muted);
    g.setFont(juce::Font(9.0f));
    g.drawText("FILTER   DRIVE   DELAY", (int)rightX + 8, y + 34, 195, 17,
               juce::Justification::centredLeft);
    g.drawText("REVERB   CHORUS   LIMITER", (int)rightX + 8, y + 54, 195, 17,
               juce::Justification::centredLeft);

    // Drum pads and piano strip
    const float lowerY = bottom + 13.0f;
    card(22.0f, lowerY, 420.0f, 105.0f, "DRUM MACHINE  /  16 PADS");
    for (int i = 0; i < 16; ++i)
    {
        const int col = i % 8, row = i / 8;
        const float px = 33.0f + col * 50.0f;
        const float py = lowerY + 35.0f + row * 31.0f;
        const bool accent = (i % 4 == 0);
        g.setColour(accent ? juce::Colour(0xff42101d) : surface2);
        g.fillRoundedRectangle(px, py, 43.0f, 25.0f, 3.0f);
        g.setColour(accent ? red : muted);
        g.setFont(juce::Font(8.0f, juce::Font::bold));
        g.drawText(juce::String(i + 1), (int)px, (int)py, 43, 25, juce::Justification::centred);
    }

    card(455.0f, lowerY, (float)getWidth() - 477.0f, 105.0f, "PIANO  /  MIDI PERFORMANCE");
    const float keyX = 469.0f, keyY = lowerY + 39.0f;
    const float keyW = ((float)getWidth() - 510.0f) / 24.0f;
    for (int i = 0; i < 24; ++i)
    {
        g.setColour(juce::Colour(0xffd8dbe0));
        g.fillRect(keyX + i * keyW, keyY, keyW - 1.0f, 50.0f);
        g.setColour(juce::Colour(0xff30343c));
        g.drawRect(keyX + i * keyW, keyY, keyW - 1.0f, 50.0f, 1.0f);
        const int note = i % 12;
        if (note == 1 || note == 3 || note == 6 || note == 8 || note == 10)
        {
            g.setColour(juce::Colour(0xff17191e));
            g.fillRect(keyX + i * keyW - keyW * 0.27f, keyY, keyW * 0.54f, 29.0f);
        }
    }

    g.setColour(muted);
    g.setFont(juce::Font(9.0f));
    g.drawText("RODDO ENTERPRISES", getWidth() - 190, getHeight() - 22, 160, 12,
               juce::Justification::centredRight);
}

void RoddoSonicverseAudioProcessorEditor::resized()
{
    browserButton.setBounds(24, 78, 105, 27);
    patchButton.setBounds(134, 78, 90, 27);
    arpButton.setBounds(229, 78, 88, 27);
    fxButton.setBounds(322, 78, 72, 27);
    keySelector.setBounds(getWidth() - 365, 78, 110, 27);
    bpmControl.setBounds(getWidth() - 245, 72, 82, 58);
    bypassButton.setBounds(getWidth() - 145, 78, 120, 27);
}
