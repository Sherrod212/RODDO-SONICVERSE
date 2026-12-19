
#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
class SonicverseSound : public juce::SynthesiserSound
{
public:
    bool appliesToNote(int) override { return true; }
    bool appliesToChannel(int) override { return true; }
};

class SonicverseVoice : public juce::SynthesiserVoice
{
public:
    bool canPlaySound(juce::SynthesiserSound* sound) override
    {
        return dynamic_cast<SonicverseSound*>(sound) != nullptr;
    }

    void startNote(int note, float velocity,
                   juce::SynthesiserSound*, int) override
    {
        phase = 0.0;
        level = velocity * 0.15;
        frequency = juce::MidiMessage::getMidiNoteInHertz(note);
        tail = 0.0;
        updateFrequency();
    }

    void stopNote(float, bool allowTailOff) override
    {
        if (allowTailOff)
            tail = 1.0;
        else
            clearCurrentNote();
    }

    void pitchWheelMoved(int) override {}
    void controllerMoved(int, int) override {}

    void renderNextBlock(juce::AudioBuffer<float>& output,
                         int start, int count) override
    {
        if (increment == 0.0)
            return;

        while (count-- > 0)
        {
            float sample = static_cast<float>(
                std::sin(phase) * level *
                (tail > 0.0 ? tail : 1.0));

            for (int channel = 0;
                 channel < output.getNumChannels(); ++channel)
                output.addSample(channel, start, sample);

            phase += increment;
            ++start;

            if (tail > 0.0)
            {
                tail *= 0.995;
                if (tail < 0.005)
                {
                    clearCurrentNote();
                    increment = 0.0;
                    break;
                }
            }
        }
    }

private:
    void updateFrequency()
    {
        increment = juce::MathConstants<double>::twoPi *
                    frequency / getSampleRate();
    }

    double phase = 0.0;
    double increment = 0.0;
    double frequency = 440.0;
    double level = 0.0;
    double tail = 0.0;
};
}

RoddoSonicverseAudioProcessor::RoddoSonicverseAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput(
        "Output", juce::AudioChannelSet::stereo(), true))
{
    synthesiser.addSound(new SonicverseSound());

    for (int i = 0; i < 8; ++i)
        synthesiser.addVoice(new SonicverseVoice());
}

void RoddoSonicverseAudioProcessor::prepareToPlay(
    double sampleRate, int)
{
    synthesiser.setCurrentPlaybackSampleRate(sampleRate);
}

void RoddoSonicverseAudioProcessor::releaseResources()
{
}

void RoddoSonicverseAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    synthesiser.renderNextBlock(
        buffer, midi, 0, buffer.getNumSamples());
}

juce::AudioProcessorEditor*
RoddoSonicverseAudioProcessor::createEditor()
{
    return new RoddoSonicverseAudioProcessorEditor(*this);
}

void RoddoSonicverseAudioProcessor::getStateInformation(
    juce::MemoryBlock&)
{
}

void RoddoSonicverseAudioProcessor::setStateInformation(
    const void*, int)
{
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new RoddoSonicverseAudioProcessor();
}
