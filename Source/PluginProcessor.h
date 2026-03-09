#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "Parameters.h"
#include "DSP/EQ.h"
#include "DSP/JunoChorus.h"
#include "DSP/PCM41Delay.h"
#include "DSP/FDNReverb.h"
#include "DSP/StereoWidth.h"

class DFX41AudioProcessor : public juce::AudioProcessor
{
public:
    DFX41AudioProcessor();
    ~DFX41AudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override;

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

private:
    EQ eq;
    JunoChorus chorus;
    PCM41Delay delay;
    FDNReverb reverb;

    StereoWidth eqWidth, chorusWidth, delayWidth, reverbWidth;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DFX41AudioProcessor)
};
