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

    // Estado UNICO das rodas pitch/mod (last-writer-wins): interface e
    // MIDI escrevem no mesmo lugar; o processBlock so le e aplica ao
    // motor (nunca reaplica valor velho por cima do controlador).
    mrm::WheelState wheels;
    // Nomes legados mantidos para o editor: sao REFERENCIAS para os
    // atomics de `wheels`, nao estados separados. O editor escreve neles
    // ao arrastar as rodas e deve refletir o valor na tela via timer
    // (setValue sem notificacao, sem escrever de volta) para a roda
    // acompanhar o controlador MIDI.
    std::atomic<float>& uiPitchBend;  // -1..1, = wheels.pitchBend
    std::atomic<float>& uiModWheel;   // 0..1, = wheels.modWheel
    // Lampada OVERLOAD: envelope do drive do external input, normalizado
    // (1,0 = limiar de acendimento; ver Engine.h kOverloadThreshold).
    std::atomic<float> overloadLevel{0.0f};

    // --- MIDI Learn / Settings (v0.7.4) ---
    // Mapa CC -> parametro (um CC por parametro; atribuir um CC ja
    // usado move a atribuicao). CCs reservados (64 sustain, 120/121/
    // 123) nao sao aprendiveis. O mapa vive no estado da DAW
    // (propriedade "midiCcMap"), nao nos presets.
    void beginMidiLearn(const juce::String& paramId);
    void cancelMidiLearn();
    juce::String midiLearnTargetId() const;
    int ccForParam(const juce::String& paramId) const;   // -1 = sem CC
    void setCcForParam(const juce::String& paramId, int cc);  // cc<0 limpa
    void flushMidiMapToState();
    static bool isReservedCc(int cc) {
        return cc == 64 || cc == 120 || cc == 121 || cc == 123;
    }

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    mrm::Params readParams();
    float getFloat(const char* id) const;
    bool getBool(const char* id) const;
    int getChoice(const char* id) const;

    int paramIndexForId(const juce::String& id) const;
    bool applyMidiCc(int cc, int value);
    std::vector<juce::String> midiParamIds;
    static constexpr int kMaxMidiParams = 96;
    std::atomic<int> ccByParam[kMaxMidiParams];
    std::atomic<int> midiLearnIndex{-1};
    std::atomic<bool> midiMapDirty{false};

    mrm::Engine engine;
    double currentSampleRate = 48000.0;
    std::vector<float> monoBuffer;
    std::vector<float> extBuffer;  // entrada externa (mono) capturada

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MrMProcessor)
};
