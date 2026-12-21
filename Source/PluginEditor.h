#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class RoddoSonicverseAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit RoddoSonicverseAudioProcessorEditor(RoddoSonicverseAudioProcessor& processor);
    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    enum class Page { browser, patch, arp, fx };
    void selectPage(Page page);
    void updateTabButtonColours();

    RoddoSonicverseAudioProcessor& audioProcessor;
    Page currentPage = Page::patch;
    juce::TextButton browserButton { "BROWSER" };
    juce::TextButton patchButton { "PATCH" };
    juce::TextButton arpButton { "ARP" };
    juce::TextButton fxButton { "FX" };
    juce::TextButton bypassButton { "BYPASS" };
    juce::ComboBox keySelector;
    juce::Slider bpmControl;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RoddoSonicverseAudioProcessorEditor)
};
