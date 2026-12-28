#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"
#include "Presets.h"
#include "UpdateChecker.h"
#include <atomic>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

class PanelLookAndFeel : public juce::LookAndFeel_V4 {
public:
    PanelLookAndFeel();
    void drawRotarySlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPosProportional, float rotaryStartAngle,
                          float rotaryEndAngle, juce::Slider&) override;
    void drawButtonBackground(juce::Graphics&, juce::Button&, const juce::Colour&,
                              bool, bool) override;
    void drawButtonText(juce::Graphics&, juce::TextButton&, bool, bool) override;
    juce::Font getTextButtonFont(juce::TextButton&, int) override;
    void drawLinearSlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPos, float minSliderPos, float maxSliderPos,
                          juce::Slider::SliderStyle, juce::Slider&) override;
};

// Slider do painel com hit-test no CORPO da peca, nao nos bounds do
// sprite (ciclo 2 do 3D, defeito do Tito): knob = disco do corpo
// (bounds sao o quadro do filmstrip, D/0,62, com sombra no alfa ao
// redor); roda = faixa da fenda (bounds mais largos que a face).
// Sem isso, o centro do DECAY caia na roda MOD e a borda do CUTOFF
// caia no rocker vizinho.
class PanelSlider : public juce::Slider {
public:
    bool hitTest(int x, int y) override;
    void mouseDown(const juce::MouseEvent&) override;
    std::function<void(juce::Component&)> onRightClick;  // MIDI Learn
    bool disc = false;  // knob rotativo (disco); false = roda (fenda)
};

// Teclado transparente sobre as teclas renderizadas do fundo: so
// highlight de tecla pressionada/hover. Bounds comecam no topo das
// pretas; a faixa de feltro acima das brancas (whiteTopInset) so
// aceita clique nas pretas -- clicar no feltro nao toca branca.
class DetailedKeyboard : public juce::MidiKeyboardComponent {
public:
    using juce::MidiKeyboardComponent::MidiKeyboardComponent;
    void drawWhiteNote(int, juce::Graphics&, juce::Rectangle<float>, bool, bool,
                       juce::Colour, juce::Colour) override;
    void drawBlackNote(int, juce::Graphics&, juce::Rectangle<float>, bool, bool,
                       juce::Colour) override;
    bool hitTest(int x, int y) override;
    bool mouseDownOnKey(int midiNoteNumber, const juce::MouseEvent&) override;
    bool mouseDraggedToKey(int midiNoteNumber, const juce::MouseEvent&) override;
    // Topo visivel das teclas abaixo do topo dos bounds (feltro),
    // em px logicos do painel: fundo 486 (bounds) -> 508 (teclas).
    static constexpr float whiteTopInset = 24.0f;
};

// Rocker do painel vintage (gangorra, ciclo 5): sem ponto
// indicador; o estado e a ponta levantada + crista deslocada +
// vao/sombra sob ela. Cor = codigo do original (laranja=
// modulacao, azul=audio, branco=performance, preto=power).
class PanelSwitch : public juce::ToggleButton {
public:
    explicit PanelSwitch(juce::Colour c) : colour(c) {}
    void paintButton(juce::Graphics&, bool, bool) override;
    void mouseDown(const juce::MouseEvent&) override;
    std::function<void(juce::Component&)> onRightClick;  // MIDI Learn
    // Clique so no corpo (~48x24 / 24x48), nao no quadro 90x42 do
    // sprite (ciclo 2 do 3D, defeito do Tito).
    bool hitTest(int x, int y) override;
    bool vertical = false;  // OSC.3 CONTROL, WHITE/PINK e POWER
    // Sprite 3D (Vera): 0=laranja, 1=azul, 2=branco, 3=preto.
    int spriteColour = 0;
    // Gangorra ciclo 5 (Dora §12.3): a ponta levantada aponta p/
    // o rotulo da posicao selecionada. Frame 0 = primeira ponta
    // levantada (esquerda/superior), frame 1 = segunda (direita/
    // inferior). A convencao padrao do vertical e ligado = frame
    // 0 (superior); invertRaised troca p/ ligado = frame 1
    // (inferior): WHITE/PINK (PINK embaixo) e, desde o ciclo 5,
    // OSC.3 CONTROL e POWER ("ON" serigrafado embaixo).
    bool invertRaised = false;
private:
    juce::Colour colour;
};

// Superficie logica fixa (canvas 1280x796 = barra de presets 36 +
// painel 1280x760). O editor escala esta superficie inteira com
// AffineTransform: desenho vetorial/texto nitidos em qualquer tamanho
// e hit-testing correto (o JUCE aplica a transformacao inversa aos
// eventos). paint() e delegado ao editor (barra / painel).
class LogicalSurface : public juce::Component {
public:
    std::function<void(juce::Graphics&)> onPaint;
    void paint(juce::Graphics& g) override {
        if (onPaint) onPaint(g);
    }
};

class MrMEditor : public juce::AudioProcessorEditor,
                       private juce::AudioProcessorValueTreeState::Listener,
                       private juce::Timer {
public:
    explicit MrMEditor(MrMProcessor&);
    ~MrMEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
    void openSettings() { showSettings(); }  // snapshot/teste

    // Geometria logica e faixa de escala da janela. v0.7.2 candidata
    // (local, aguardando aprovacao): barra 36 + cena 824 com o gabinete
    // em perspectiva simulada mais forte (tampo, laterais que alargam
    // p/ a frente, labio frontal espesso, luz quente) ao redor do
    // painel logico 1280x760, que entra escalado a 0,925 e deslocado --
    // controles e hitboxes retangulares continuam alinhados ao desenho
    // (sem warp de perspectiva, que borraria a serigrafia e exigiria
    // remapear cada evento; a perspectiva vive no gabinete/teclado).
    static constexpr int kLogicalWidth = 1280;
    static constexpr int kBarHeight = 36;
    static constexpr int kPanelHeight = 760;
    static constexpr int kLogicalHeight = 860;  // barra + cena
    static constexpr int kPanelX = 48;
    static constexpr int kPanelY = 70;
    static constexpr double kPanelScale = 1184.0 / 1280.0;
    static constexpr double kMinScale = 0.65;
    static constexpr double kMaxScale = 1.6;

private:
    struct Knob {
        juce::String id;
        PanelSlider slider;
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
    void layoutPanel();   // posicoes logicas 1280x760 (inalteradas)
    void layoutBar();     // posicoes logicas da barra de presets
    void paintScene(juce::Graphics&);  // barra + fundo 3D (assets/fundo.jpg)
    void paintPanel(juce::Graphics&);
    void timerCallback() override;
    void refreshSegmented();
    void parameterChanged(const juce::String& id, float newValue) override;
    void handlePendingParameterChanges();

    // --- presets ---
    void refreshPresetLists();        // fabrica (embutido) + usuario (pasta)
    std::vector<mrm::presets::Preset> allPresets() const;
    int currentPresetIndex(const std::vector<mrm::presets::Preset>& all) const;
    void loadPreset(const mrm::presets::Preset& preset);
    void stepPreset(int direction);
    void showPresetMenu();
    void savePresetDialog();
    void deletePresetDialog();
    void exportPreset();
    void importPreset();
    void updatePresetBar();           // nome (+*), botoes habilitados
    void refreshModifiedState();      // compara com a linha de base
    void restorePresetIdentity();     // nome salvo no estado da DAW

    // --- Settings / MIDI Learn / doacao (v0.7.4) ---
    void showSettings();
    void hideSettings();
    void showDonateMenu();
    void showMidiLearnMenu(const juce::String& paramId, juce::Component& target);

    // --- check for updates (so no clique; sem background) ---
    void checkForUpdates();
    void showUpdateDialog(const mrm::update::Release& release);
    void downloadAndLaunchInstaller(const mrm::update::Asset& asset,
                                    const juce::String& tag);
    void showInfoDialog(const juce::String& title, const juce::String& message);

    MrMProcessor& processor;
    PanelLookAndFeel lookAndFeel;
    // canvas (barra+painel logicos, escalado) > panel (1280x760).
    // Declarados antes dos controles: os controles sao filhos do panel
    // e se desanexam sozinhos na destruicao.
    LogicalSurface canvas;
    LogicalSurface panel;  // transparente: so serigrafia sobre o fundo 3D
    std::vector<std::unique_ptr<Knob>> knobs;
    std::vector<std::unique_ptr<Switch>> switches;
    std::map<juce::String, Knob*> knobById;
    std::map<juce::String, Switch*> switchById;
    std::vector<KnobPlacement> placements;

    juce::TextButton modeButtons[3];
    juce::Label modeLabel;
    Knob* reverbKnob = nullptr;  // ciclo 5: era o VOLUME do PHONES
    Knob* mainVolumeKnob = nullptr;
    PanelSlider pitchWheel, modWheel;
    juce::Label pitchLabel, modLabel;
    DetailedKeyboard keyboard;

    // Barra de presets / updates.
    juce::TextButton prevPresetButton, nextPresetButton, presetNameButton;
    juce::TextButton savePresetButton, deletePresetButton;
    juce::TextButton exportPresetButton, importPresetButton;
    juce::TextButton settingsButton, donateButton;
    juce::TextButton updateButton;
    std::unique_ptr<juce::Component> settingsPanel;

    std::vector<mrm::presets::Preset> factoryPresetList;
    std::vector<mrm::presets::Preset> userPresetList;
    juce::String currentPresetName{"Init"};
    juce::String currentPresetCategory;
    bool currentPresetIsUser = false;
    bool currentPresetModified = false;
    std::map<std::string, float> presetBaseline;  // normalizados esperados

    // Coalescencia de parameterChanged (pode vir de outra thread):
    // bits 1=mode, 2=power, 4=qualquer (modificado). Um unico callAsync
    // pendente por vez -- nada de repaint da janela inteira por parametro.
    std::atomic<int> pendingParamFlags{0};
    std::atomic<bool> paramCallbackQueued{false};
    // Timer: so repinta a lente OVERLOAD quando o estado muda.
    bool lastOverloadLit = false;
    int lastOverloadGlowBucket = -1;

    std::unique_ptr<juce::FileChooser> fileChooser;
    std::atomic<bool> updateBusy{false};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MrMEditor)
};
