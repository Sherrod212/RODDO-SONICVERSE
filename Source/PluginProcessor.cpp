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
    explicit SonicverseVoice(RoddoSonicverseAudioProcessor& p) : processor(p)
    {
        adsr.setSampleRate(44100.0);
    }
    bool canPlaySound(juce::SynthesiserSound* s) override { return dynamic_cast<SonicverseSound*>(s) != nullptr; }
    void startNote(int note, float velocity, juce::SynthesiserSound*, int) override
    {
        midiNote = note;
        phase = phase2 = 0.0;
        velocityLevel = velocity;
        releasing = false;
        updateEnvelope();
        adsr.noteOn();
    }
    void stopNote(float, bool allowTailOff) override
    {
        if (allowTailOff) { adsr.noteOff(); releasing = true; }
        else { adsr.reset(); clearCurrentNote(); }
    }
    void pitchWheelMoved(int) override {}
    void controllerMoved(int, int) override {}
    void renderNextBlock(juce::AudioBuffer<float>& out, int start, int count) override
    {
        if (!isVoiceActive()) return;
        auto* wave = processor.parameters.getRawParameterValue("WAVE");
        auto* mix = processor.parameters.getRawParameterValue("MIX");
        auto* detune = processor.parameters.getRawParameterValue("DETUNE");
        auto* cutoff = processor.parameters.getRawParameterValue("CUTOFF");
        auto* resonance = processor.parameters.getRawParameterValue("RESONANCE");
        auto* gain = processor.parameters.getRawParameterValue("GAIN");
        const int shape = wave ? (int)wave->load() : 0;
        const float blend = mix ? mix->load() : 0.5f;
        const double cents = detune ? detune->load() : 0.0;
        const double freq = juce::MidiMessage::getMidiNoteInHertz(midiNote);
        const double inc1 = juce::MathConstants<double>::twoPi * freq / getSampleRate();
        const double inc2 = juce::MathConstants<double>::twoPi * freq * std::pow(2.0, cents / 1200.0) / getSampleRate();
        const double cutoffHz = cutoff ? cutoff->load() : 12000.0;
        const double rc = 1.0 / (juce::MathConstants<double>::twoPi * juce::jlimit(30.0, 18000.0, cutoffHz));
        const double dt = 1.0 / getSampleRate();
        const float alpha = (float)(dt / (rc + dt));
        const float resonanceAmount = resonance ? resonance->load() : 0.0f;
        const float master = gain ? gain->load() : 0.7f;
        while (count-- > 0 && isVoiceActive())
        {
            const float a = oscillator(phase, shape);
            const float b = oscillator(phase2, shape);
            phase += inc1; phase2 += inc2;
            if (phase >= juce::MathConstants<double>::twoPi) phase -= juce::MathConstants<double>::twoPi;
            if (phase2 >= juce::MathConstants<double>::twoPi) phase2 -= juce::MathConstants<double>::twoPi;
            float sample = (a * (1.0f - blend) + b * blend) * velocityLevel * master * adsr.getNextSample();
            const float previous = filterState;
            filterState += alpha * (sample - filterState);
            sample = filterState + (filterState - previous) * resonanceAmount * 0.35f;
            for (int ch = 0; ch < out.getNumChannels(); ++ch) out.addSample(ch, start, sample);
            ++start;
        }
        if (!adsr.isActive()) { clearCurrentNote(); filterState = 0.0f; }
    }
    void setCurrentPlaybackSampleRate(double sr) override { SynthesiserVoice::setCurrentPlaybackSampleRate(sr); adsr.setSampleRate(sr); }
private:
    static float oscillator(double p, int shape)
    {
        const float saw = (float)(2.0 * (p / juce::MathConstants<double>::twoPi) - 1.0);
        switch (shape) {
            case 1: return p < juce::MathConstants<double>::pi ? 1.0f : -1.0f;
            case 2: return saw;
            case 3: return std::sin(p) >= 0.0 ? 1.0f : -1.0f;
            default: return (float)std::sin(p);
        }
    }
    void updateEnvelope()
    {
        juce::ADSR::Parameters p;
        p.attack = processor.parameters.getRawParameterValue("ATTACK")->load();
        p.decay = processor.parameters.getRawParameterValue("DECAY")->load();
        p.sustain = processor.parameters.getRawParameterValue("SUSTAIN")->load();
        p.release = processor.parameters.getRawParameterValue("RELEASE")->load();
        adsr.setParameters(p);
    }
    RoddoSonicverseAudioProcessor& processor;
    juce::ADSR adsr;
    int midiNote = 60;
    double phase = 0.0, phase2 = 0.0;
    float velocityLevel = 0.0f, filterState = 0.0f;
    bool releasing = false;
};
}

juce::AudioProcessorValueTreeState::ParameterLayout RoddoSonicverseAudioProcessor::createParameterLayout()
{
    using P = juce::AudioParameterFloat;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    p.push_back(std::make_unique<juce::AudioParameterChoice>("WAVE", "Waveform", juce::StringArray{"Sine", "Square", "Saw", "Pulse"}, 2));
    p.push_back(std::make_unique<P>("MIX", "Oscillator Mix", 0.5f, juce::NormalisableRange<float>(0.0f, 1.0f), 0.5f));
    p.push_back(std::make_unique<P>("DETUNE", "Detune", juce::NormalisableRange<float>(-30.0f, 30.0f), 6.0f));
    p.push_back(std::make_unique<P>("CUTOFF", "Filter Cutoff", juce::NormalisableRange<float>(30.0f, 18000.0f, 1.0f, 0.35f), 12000.0f));
    p.push_back(std::make_unique<P>("RESONANCE", "Resonance", 0.0f, 0.95f, 0.12f));
    p.push_back(std::make_unique<P>("ATTACK", "Attack", 0.001f, 5.0f, 0.001f, 0.35f, 0.02f));
    p.push_back(std::make_unique<P>("DECAY", "Decay", 0.01f, 5.0f, 0.001f, 0.35f, 0.35f));
    p.push_back(std::make_unique<P>("SUSTAIN", "Sustain", 0.0f, 1.0f, 0.8f));
    p.push_back(std::make_unique<P>("RELEASE", "Release", 0.01f, 8.0f, 0.001f, 0.35f, 0.45f));
    p.push_back(std::make_unique<P>("GAIN", "Master", 0.0f, 1.0f, 0.7f));
    return { p.begin(), p.end() };
}

RoddoSonicverseAudioProcessor::RoddoSonicverseAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "SONICVERSE_STATE", createParameterLayout())
{
    synthesiser.addSound(new SonicverseSound());
    for (int i = 0; i < 16; ++i) synthesiser.addVoice(new SonicverseVoice(*this));
}
void RoddoSonicverseAudioProcessor::prepareToPlay(double sr, int) { synthesiser.setCurrentPlaybackSampleRate(sr); }
void RoddoSonicverseAudioProcessor::releaseResources() {}
void RoddoSonicverseAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    synthesiser.renderNextBlock(buffer, midi, 0, buffer.getNumSamples());
}
juce::AudioProcessorEditor* RoddoSonicverseAudioProcessor::createEditor() { return new RoddoSonicverseAudioProcessorEditor(*this); }
void RoddoSonicverseAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, dest);
}
void RoddoSonicverseAudioProcessor::setStateInformation(const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, size));
    if (xml && xml->hasTagName(parameters.state.getType())) parameters.replaceState(juce::ValueTree::fromXml(*xml));
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new RoddoSonicverseAudioProcessor(); }
