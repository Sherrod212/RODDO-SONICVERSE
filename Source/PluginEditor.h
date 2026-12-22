#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class RoddoSonicverseAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit RoddoSonicverseAudioProcessorEditor(RoddoSonicverseAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    enum class Page { browser, patch, arp, fx };
    void selectPage(Page);
    void updateTabButtonColours();
    void setupKnob(juce::Slider&, const juce::String&);
    RoddoSonicverseAudioProcessor& audioProcessor;
    Page currentPage = Page::patch;
    juce::TextButton browserButton{"BROWSER"}, patchButton{"PATCH"}, arpButton{"ARP"}, fxButton{"FX"};
    juce::ComboBox keySelector, waveformSelector;
    juce::Slider bpmControl;
    std::array<std::unique_ptr<juce::Slider>, 10> knobs;
    std::array<std::unique_ptr<juce::Label>, 10> knobLabels;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 10> attachments;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RoddoSonicverseAudioProcessorEditor)
};
