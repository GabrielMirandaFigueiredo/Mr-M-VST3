#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"
#include <functional>
#include <map>
#include <memory>
#include <vector>

class PanelLookAndFeel : public juce::LookAndFeel_V4 {
public:
    PanelLookAndFeel();
    void drawRotarySlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPosProportional, float rotaryStartAngle,
                          float rotaryEndAngle, juce::Slider&) override;
    void drawButtonBackground(juce::Graphics&, juce::Button&, const juce::Colour&,
                              bool, bool) override;
    juce::Font getTextButtonFont(juce::TextButton&, int) override;
    void drawLinearSlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPos, float minSliderPos, float maxSliderPos,
                          juce::Slider::SliderStyle, juce::Slider&) override;
};

// Teclado com textura: marfim com veio, pretas brilhantes chanfradas.
class DetailedKeyboard : public juce::MidiKeyboardComponent {
public:
    using juce::MidiKeyboardComponent::MidiKeyboardComponent;
    void drawWhiteNote(int, juce::Graphics&, juce::Rectangle<float>, bool, bool,
                       juce::Colour, juce::Colour) override;
    void drawBlackNote(int, juce::Graphics&, juce::Rectangle<float>, bool, bool,
                       juce::Colour) override;
};

// Rocker do painel vintage: sem ponto indicador; o estado e a inclinacao
// + a emenda/degrau central. Cor = codigo do original (laranja=modulacao,
// azul=audio, branco=performance, preto=power).
class PanelSwitch : public juce::ToggleButton {
public:
    explicit PanelSwitch(juce::Colour c) : colour(c) {}
    void paintButton(juce::Graphics&, bool, bool) override;
    bool vertical = false;  // OSC.3 CONTROL, WHITE/PINK e POWER
private:
    juce::Colour colour;
};

class MrMEditor : public juce::AudioProcessorEditor,
                       private juce::AudioProcessorValueTreeState::Listener,
                       private juce::Timer {
public:
    explicit MrMEditor(MrMProcessor&);
    ~MrMEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    struct Knob {
        juce::String id;
        juce::Slider slider;
        juce::Label title;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };
    // Posicao de cada knob, para desenhar a escala serigrafada no paint().
    struct KnobPlacement { juce::String id; int cx, cy, diameter; };
    struct Switch {
        std::unique_ptr<PanelSwitch> button;
        juce::Label title;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> attachment;
    };

    Knob& addKnob(const char* id, const juce::String& label);
    void drawKnobScales(juce::Graphics&);
    Switch& addSwitch(const char* id, const juce::String& label, juce::Colour colour);
    void placeKnob(Knob&, int cx, int cy, int diameter);
    void placeSwitch(Switch&, int cx, int cy, bool vertical = false,
                     int w = 52, int h = 22);
    void timerCallback() override;
    void refreshSegmented();
    void parameterChanged(const juce::String& id, float newValue) override;

    MrMProcessor& processor;
    PanelLookAndFeel lookAndFeel;
    std::vector<std::unique_ptr<Knob>> knobs;
    std::vector<std::unique_ptr<Switch>> switches;
    std::map<juce::String, Knob*> knobById;
    std::map<juce::String, Switch*> switchById;
    std::vector<KnobPlacement> placements;

    juce::TextButton modeButtons[3];
    juce::Label modeLabel;
    Knob* phonesKnob = nullptr;
    Knob* mainVolumeKnob = nullptr;
    juce::Slider pitchWheel, modWheel;
    juce::Label pitchLabel, modLabel;
    DetailedKeyboard keyboard;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MrMEditor)
};
