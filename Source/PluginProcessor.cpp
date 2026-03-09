#include "PluginProcessor.h"
#include "PluginEditor.h"

DFX41AudioProcessor::DFX41AudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout())
{
}

void DFX41AudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    eq.prepare(sampleRate, samplesPerBlock);
    chorus.prepare(sampleRate, samplesPerBlock);
    delay.prepare(sampleRate, samplesPerBlock);
    reverb.prepare(sampleRate, samplesPerBlock);
}

void DFX41AudioProcessor::releaseResources()
{
}

bool DFX41AudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    if (layouts.getMainInputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return true;
}

void DFX41AudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    // EQ
    eq.updateParameters(
        apvts.getRawParameterValue(ParamIDs::eqLowGain)->load(),
        apvts.getRawParameterValue(ParamIDs::eqLowFreq)->load(),
        apvts.getRawParameterValue(ParamIDs::eqMidGain)->load(),
        apvts.getRawParameterValue(ParamIDs::eqMidFreq)->load(),
        apvts.getRawParameterValue(ParamIDs::eqMidQ)->load(),
        apvts.getRawParameterValue(ParamIDs::eqHighGain)->load(),
        apvts.getRawParameterValue(ParamIDs::eqHighFreq)->load());
    eq.process(buffer);
    eqWidth.process(buffer, apvts.getRawParameterValue(ParamIDs::eqWidth)->load() / 100.0f);

    // Chorus
    chorus.updateParameters(
        static_cast<int>(apvts.getRawParameterValue(ParamIDs::chorusMode)->load()),
        apvts.getRawParameterValue(ParamIDs::chorusRate)->load(),
        apvts.getRawParameterValue(ParamIDs::chorusDepth)->load() / 100.0f,
        apvts.getRawParameterValue(ParamIDs::chorusMix)->load() / 100.0f);
    chorus.process(buffer);
    chorusWidth.process(buffer, apvts.getRawParameterValue(ParamIDs::chorusWidth)->load() / 100.0f);

    // Delay
    delay.updateParameters(
        apvts.getRawParameterValue(ParamIDs::delayTime)->load(),
        apvts.getRawParameterValue(ParamIDs::delayFeedback)->load() / 100.0f,
        apvts.getRawParameterValue(ParamIDs::delayModRate)->load(),
        apvts.getRawParameterValue(ParamIDs::delayModDepth)->load() / 100.0f,
        apvts.getRawParameterValue(ParamIDs::delayFilter)->load(),
        apvts.getRawParameterValue(ParamIDs::delayMix)->load() / 100.0f);
    delay.process(buffer);
    delayWidth.process(buffer, apvts.getRawParameterValue(ParamIDs::delayWidth)->load() / 100.0f);

    // Reverb
    reverb.updateParameters(
        apvts.getRawParameterValue(ParamIDs::reverbDecay)->load(),
        apvts.getRawParameterValue(ParamIDs::reverbSize)->load() / 100.0f,
        apvts.getRawParameterValue(ParamIDs::reverbDamping)->load() / 100.0f,
        apvts.getRawParameterValue(ParamIDs::reverbModRate)->load(),
        apvts.getRawParameterValue(ParamIDs::reverbModDepth)->load() / 100.0f,
        apvts.getRawParameterValue(ParamIDs::reverbShimmer)->load() / 100.0f,
        static_cast<int>(apvts.getRawParameterValue(ParamIDs::reverbShimmerPitch)->load()),
        apvts.getRawParameterValue(ParamIDs::reverbPreDelay)->load(),
        apvts.getRawParameterValue(ParamIDs::reverbFreeze)->load() > 0.5f,
        apvts.getRawParameterValue(ParamIDs::reverbMix)->load() / 100.0f);
    reverb.process(buffer);
    reverbWidth.process(buffer, apvts.getRawParameterValue(ParamIDs::reverbWidth)->load() / 100.0f);
}

double DFX41AudioProcessor::getTailLengthSeconds() const
{
    return 30.0; // Long tail for reverb with high decay
}

void DFX41AudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void DFX41AudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessorEditor* DFX41AudioProcessor::createEditor()
{
    return new DFX41AudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DFX41AudioProcessor();
}
