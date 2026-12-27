#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include "Engine.h"

class MrMProcessor : public juce::AudioProcessor {
public:
    MrMProcessor();
    ~MrMProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Mr. M"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 10.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Default"; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;
    juce::MidiKeyboardState keyboardState;

    // Rodas da interface (pitch/mod), lidas na thread de audio.
    std::atomic<float> uiPitchBend{0.0f};  // -1..1
    std::atomic<float> uiModWheel{0.0f};   // 0..1
    // Lampada OVERLOAD: envelope do drive do external input, normalizado
    // (1,0 = limiar de acendimento; ver Engine.h kOverloadThreshold).
    std::atomic<float> overloadLevel{0.0f};

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    mrm::Params readParams();
    float getFloat(const char* id) const;
    bool getBool(const char* id) const;
    int getChoice(const char* id) const;

    mrm::Engine engine;
    double currentSampleRate = 48000.0;
    std::vector<float> monoBuffer;
    std::vector<float> extBuffer;  // entrada externa (mono) capturada

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MrMProcessor)
};
