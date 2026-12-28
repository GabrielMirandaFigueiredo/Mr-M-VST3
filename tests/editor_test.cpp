// Testes da frente editor (v0.7.1): presets de fabrica carregam e
// renderizam medidos (sem silencio/clipping absurdo), preset do usuario
// salva/carrega/exclui em pasta temporaria, nome modificado ("*"),
// update checker com fixture local (sem rede), janela redimensionavel
// com hit-test nas posicoes escaladas, rodas MIDI->tela, gangorra
// ciclo 5 (crista/ponta levantada apontando p/ o rotulo: horizontais,
// WHITE/PINK, OSC.3 CONTROL e POWER), knob REVERB de mola religado
// e rodas em perspectiva (centro +1,3, hit inclinado).
// Precisa de display p/ instanciar o editor: xvfb-run ./build/editor_test
#include "../Source/PluginEditor.h"
#include "../Source/PluginProcessor.h"
#include <cmath>
#include <cstdio>

using namespace juce;
namespace presets = mrm::presets;
namespace update = mrm::update;

namespace {
int failures = 0;
void check(bool ok, const String& name, double value = 0.0) {
    std::printf("%s %-58s %.4f\n", ok ? "ok  " : "FALHA",
                name.toRawUTF8(), value);
    if (!ok) ++failures;
}

Component* findById(Component& root, const String& id) {
    if (root.getComponentID() == id) return &root;
    for (auto* child : root.getChildren())
        if (auto* found = findById(*child, id)) return found;
    return nullptr;
}

MidiKeyboardComponent* findKeyboard(Component& root) {
    if (auto* kb = dynamic_cast<MidiKeyboardComponent*>(&root)) return kb;
    for (auto* child : root.getChildren())
        if (auto* found = findKeyboard(*child)) return found;
    return nullptr;
}

struct RenderStats { double peak = 0, maxWindowRms = 0; bool finite = true; };

// Renderiza 1,2 s pelo processor de verdade (nota 45, velocity 0,95,
// note-off aos 0,9 s). RMS = maior janela de 100 ms no primeiro segundo
// (presets percussivos decaem; silencio de verdade nao passa).
RenderStats renderPreset(MrMProcessor& processor, int note = 45) {
    processor.wheels.reset();
    AudioBuffer<float> buffer(2, 512);
    RenderStats stats;
    const int totalBlocks = (int)(1.2 * 48000 / 512);
    std::vector<float> samples;
    samples.reserve((size_t)totalBlocks * 512);
    for (int block = 0; block < totalBlocks; ++block) {
        MidiBuffer midi;
        if (block == 0)
            midi.addEvent(MidiMessage::noteOn(1, note, 0.95f), 0);
        if (block == (int)(0.9 * 48000 / 512))
            midi.addEvent(MidiMessage::noteOff(1, note), 0);
        buffer.clear();
        processor.processBlock(buffer, midi);
        for (int i = 0; i < 512; ++i) {
            float s = buffer.getSample(0, i);
            if (!std::isfinite(s)) stats.finite = false;
            stats.peak = jmax(stats.peak, (double)std::abs(s));
            samples.push_back(s);
        }
    }
    const int window = 4800;
    for (int start = 0; start + window < 48000; start += window / 2) {
        double acc = 0;
        for (int i = start; i < start + window; ++i)
            acc += (double)samples[(size_t)i] * samples[(size_t)i];
        stats.maxWindowRms = jmax(stats.maxWindowRms,
                                  std::sqrt(acc / window));
    }
    return stats;
}

// Posicao relativa (0..1) do pico de brilho ao longo do eixo longo
// de um rocker gangorra (ciclo 5): a crista transversal fica a
// 62-68% a partir da ponta pressionada -- pico na segunda metade
// quando a segunda ponta esta levantada (ON horizontal, PINK,
// OSC.3/POWER ligados) e na primeira quando a primeira esta
// levantada (OFF, WHITE). Medido no painel real: ~0,58-0,66 x
// ~0,24-0,32. (cx,cy) = centro do corpo no canvas 1280x860.
double rockerCrestRel(const Image& image, int cx, int cy, bool vertical) {
    double best = -1.0;
    int bestPos = 0;
    for (int d = -19; d <= 19; ++d) {
        double acc = 0.0;
        for (int o = -5; o <= 5; ++o) {
            auto c = vertical ? image.getPixelAt(cx + o, cy + d)
                              : image.getPixelAt(cx + d, cy + o);
            acc += (c.getRed() + c.getGreen() + c.getBlue()) / 3.0;
        }
        if (acc > best) { best = acc; bestPos = d; }
    }
    return (bestPos + 19) / 38.0;
}

}  // namespace

int main() {
    ScopedJuceInitialiser_GUI gui;
    MrMProcessor processor;
    processor.prepareToPlay(48000.0, 512);

    // ---------- update checker (fixture local, sem rede) ----------
    check(update::compareVersions(update::parseVersion("0.7.0"),
                                  update::parseVersion("0.7.1")) < 0,
          "update: 0.7.0 < 0.7.1");
    check(update::compareVersions(update::parseVersion("v0.7.1"),
                                  update::parseVersion("0.8.0")) < 0,
          "update: v0.7.1 < 0.8.0 (tag com v)");
    check(update::compareVersions(update::parseVersion("0.8"),
                                  update::parseVersion("0.8.0")) == 0,
          "update: 0.8 == 0.8.0");
    check(!update::parseVersion("banana").valid
              && !update::parseVersion("").valid
              && !update::parseVersion("1.2.3.4").valid,
          "update: versoes invalidas rejeitadas");
    check(update::isUpdateAvailable("0.7.1", "v0.8.0")
              && !update::isUpdateAvailable("0.7.1", "v0.7.1")
              && !update::isUpdateAvailable("0.7.1", "v0.7.0"),
          "update: isUpdateAvailable");

    const std::string fixture = R"JSON({
      "tag_name": "v0.8.0", "name": "Mr. M 0.8.0",
      "body": "## Novidades\n- **Presets** novos\n- Correcoes",
      "html_url": "https://github.com/GabrielMirandaFigueiredo/Mr-M-VST3/releases/tag/v0.8.0",
      "assets": [
        {"name": "Mr-M-Windows-Installer.exe", "size": 12345678,
         "browser_download_url": "https://github.com/GabrielMirandaFigueiredo/Mr-M-VST3/releases/download/v0.8.0/Mr-M-Windows-Installer.exe"},
        {"name": "Mr-M-macOS.pkg", "size": 12345679,
         "browser_download_url": "https://github.com/GabrielMirandaFigueiredo/Mr-M-VST3/releases/download/v0.8.0/Mr-M-macOS.pkg"},
        {"name": "Mr-M-Linux.deb", "size": 12345680,
         "browser_download_url": "https://github.com/GabrielMirandaFigueiredo/Mr-M-VST3/releases/download/v0.8.0/Mr-M-Linux.deb"},
        {"name": "evil.exe", "size": 1,
         "browser_download_url": "https://example.com/evil.exe"}
      ]})JSON";
    auto release = update::parseLatestReleaseJson(fixture);
    check(release.has_value() && release->tag == "v0.8.0"
              && release->assets.size() == 4,
          "update: fixture GitHub parseada");
    if (release.has_value()) {
        auto win = update::chooseAsset(*release, update::Platform::Windows);
        auto mac = update::chooseAsset(*release, update::Platform::MacOS);
        auto lin = update::chooseAsset(*release, update::Platform::Linux);
        check(win && win->name == "Mr-M-Windows-Installer.exe"
                  && win->sizeBytes == 12345678,
              "update: asset Windows");
        check(mac && mac->name == "Mr-M-macOS.pkg", "update: asset macOS");
        check(lin && lin->name == "Mr-M-Linux.deb", "update: asset Linux");
        auto summary = update::summarizeNotes(release->notes);
        check(summary.find("Presets") != std::string::npos
                  && summary.find("**") == std::string::npos
                  && summary.find('#') == std::string::npos,
              "update: resumo das notas sem markdown");
    }
    check(!update::isAllowedDownloadUrl(
              "http://github.com/GabrielMirandaFigueiredo/Mr-M-VST3/releases/download/v1/x.exe")
              && !update::isAllowedDownloadUrl(
                     "https://github.com/outro/repo/releases/download/v1/x.exe")
              && !update::isAllowedDownloadUrl(
                     "https://github.com/GabrielMirandaFigueiredo/Mr-M-VST3/releases/download/../x.exe")
              && update::isAllowedDownloadUrl(
                     "https://github.com/GabrielMirandaFigueiredo/Mr-M-VST3/releases/download/v0.8.0/Mr-M-Linux.deb"),
          "update: URL de download so do repo oficial HTTPS");
    // Erro de rede/formato simulado: lixo nao vira crash nem release.
    check(!update::parseLatestReleaseJson("").has_value()
              && !update::parseLatestReleaseJson("<html>404</html>").has_value()
              && !update::parseLatestReleaseJson("{\"message\":\"Not Found\"}").has_value()
              && !update::parseLatestReleaseJson(fixture.substr(0, 40)).has_value(),
          "update: resposta invalida = erro, sem crash");

    // ---------- JSON minimo ----------
    {
        mrm::json::Value v;
        bool ok = mrm::json::parse(
            "{\"a\":\"caf\\u00e9 \\ud83d\\ude00\",\"b\":[1,-2.5e2,true,null]}", v);
        check(ok && v.getString("a").size() > 6
                  && v.find("b")->array.size() == 4,
              "json: escapes, \\u e surrogate");
        check(!mrm::json::parse("{\"a\":}", v)
                  && !mrm::json::parse("[1,2", v)
                  && !mrm::json::parse("{} lixo", v),
              "json: invalido rejeitado");
    }

    // ---------- presets de fabrica: faixas + render medido ----------
    auto factory = presets::factoryPresets();
    check(factory.size() == 130, "presets: 130 de fabrica", (double)factory.size());
    {
        // Menu por categoria pressupoe categorias contiguas e nomes unicos;
        // reverbMix de fabrica tem de sobreviver (mola nao pode zerar).
        std::vector<String> seenCategories, seenNames;
        bool contiguous = true, unique = true, reverbKept = false;
        String last;
        for (const auto& preset : factory) {
            if (preset.category != last) {
                if (std::find(seenCategories.begin(), seenCategories.end(),
                              preset.category) != seenCategories.end())
                    contiguous = false;
                seenCategories.push_back(preset.category);
                last = preset.category;
            }
            if (std::find(seenNames.begin(), seenNames.end(), preset.name)
                != seenNames.end())
                unique = false;
            seenNames.push_back(preset.name);
            auto it = preset.params.find("reverbMix");
            if (it != preset.params.end() && it->second > 0.1)
                reverbKept = true;
            if (preset.params.count("volumePhones") != 0)
                unique = false;
        }
        check(contiguous && unique && reverbKept,
              "presets: categorias contiguas, nomes unicos, reverbMix preservado");
    }
    double worstPeak = 0, quietestRms = 1e9;
    String quietestName;
    for (const auto& preset : factory) {
        bool paramsOk = preset.params.size() == 48;
        for (const auto& [id, value] : preset.params) {
            auto* param = processor.apvts.getParameter(id);
            if (param == nullptr) { paramsOk = false; break; }
            auto range = param->getNormalisableRange();
            if (value < range.start - 1e-6 || value > range.end + 1e-6)
                paramsOk = false;
        }
        presets::applyPreset(processor.apvts, preset);
        auto stats = renderPreset(processor);
        worstPeak = jmax(worstPeak, stats.peak);
        if (stats.maxWindowRms < quietestRms) {
            quietestRms = stats.maxWindowRms;
            quietestName = preset.name;
        }
        std::printf("      %-24s RMSmax %.4f  pico %.3f\n",
                    preset.name.toRawUTF8(), stats.maxWindowRms, stats.peak);
        check(paramsOk && stats.finite && stats.maxWindowRms > 0.003
                  && stats.peak < 1.5,
              "preset fabrica: " + preset.name, stats.maxWindowRms);
    }
    std::printf("      mais silencioso: %s (RMS %.4f); maior pico %.3f\n",
                quietestName.toRawUTF8(), quietestRms, worstPeak);

    // Trocar de preset com nota ativa: sem NaN, sem estalo absurdo.
    {
        presets::applyPreset(processor.apvts, factory[0]);
        processor.wheels.reset();
        AudioBuffer<float> buffer(2, 512);
        double peak = 0, maxJump = 0;
        float previous = 0;
        bool finite = true;
        for (int block = 0; block < 100; ++block) {
            MidiBuffer midi;
            if (block == 0) midi.addEvent(MidiMessage::noteOn(1, 45, 0.95f), 0);
            if (block == 50)  // troca no meio da nota
                presets::applyPreset(processor.apvts, factory[20]);
            buffer.clear();
            processor.processBlock(buffer, midi);
            for (int i = 0; i < 512; ++i) {
                float s = buffer.getSample(0, i);
                if (!std::isfinite(s)) finite = false;
                peak = jmax(peak, (double)std::abs(s));
                maxJump = jmax(maxJump, (double)std::abs(s - previous));
                previous = s;
            }
        }
        check(finite && peak < 1.5 && maxJump < 1.0,
              "preset: troca com nota ativa sem travar/estalar", maxJump);
    }

    // ---------- preset do usuario: salvar/carregar/excluir ----------
    auto tempDir = File::getSpecialLocation(File::tempDirectory)
                       .getChildFile("MrM-editor-test-"
                                     + String(Time::currentTimeMillis()));
    {
        presets::applyPreset(processor.apvts, factory[0]);
        auto captured = presets::captureCurrent(
            processor.apvts, String::fromUTF8("Meu Baixo \"teste\""));
        auto file = presets::saveUserPreset(tempDir, captured);
        check(file.existsAsFile(), "usuario: salvar em pasta temp");
        auto listed = presets::loadUserPresets(tempDir);
        check(listed.size() == 1 && listed[0].isUser
                  && listed[0].name == captured.name,
              "usuario: listar (nome com aspas/acento sobrevive)");
        // Muda o som, recarrega o preset: volta ao salvo.
        processor.apvts.getParameter("cutoff")
            ->setValueNotifyingHost(0.99f);
        presets::applyPreset(processor.apvts, listed[0]);
        double cutoff = processor.apvts.getParameter("cutoff")
                            ->convertFrom0to1(
                                processor.apvts.getParameter("cutoff")
                                    ->getValue());
        check(std::abs(cutoff - 220.0) < 1.0,
              "usuario: carregar restaura parametros", cutoff);
        // Modificado: baseline do preset x mexer num knob.
        auto baseline = presets::baselineNormalised(processor.apvts, listed[0]);
        check(!presets::isModified(
                  baseline, presets::currentNormalised(processor.apvts)),
              "modificado: recem-carregado sem *");
        processor.apvts.getParameter("cutoff")
            ->setValueNotifyingHost(0.5f);
        check(presets::isModified(
                  baseline, presets::currentNormalised(processor.apvts))
                  && presets::displayName(listed[0], true).endsWith("*"),
              "modificado: mexer no knob marca Nome*");
        // Export/import = mesmo JSON.
        auto roundTrip = presets::presetFromJson(
            presets::presetToJson(captured));
        check(roundTrip.has_value()
                  && roundTrip->params.size() == captured.params.size()
                  && std::abs(roundTrip->params["cutoff"] - 220.0) < 0.01,
              "usuario: export/import JSON roundtrip");
        check(presets::deleteUserPreset(listed[0])
                  && presets::loadUserPresets(tempDir).empty(),
              "usuario: excluir apaga o arquivo");
    }
    tempDir.deleteRecursively();

    // ---------- editor: escala, hit-test, rodas, rocker, estado ----------
    processor.apvts.state.setProperty("presetName", "Funk Lantern Bass", nullptr);
    processor.apvts.state.setProperty("presetIsUser", false, nullptr);
    processor.apvts.state.setProperty("presetModified", false, nullptr);
    presets::applyPreset(processor.apvts, factory[0]);
    {
        MrMEditor editor(processor);
        editor.setVisible(true);  // host faria isso; hit-test exige visivel
        auto* nameButton = dynamic_cast<TextButton*>(
            findById(editor, "barPresetName"));
        check(nameButton != nullptr
                  && nameButton->getButtonText().contains("Funk Lantern Bass"),
              "editor: barra mostra preset do estado");
        auto* cutoff = findById(editor, "cutoff");
        check(cutoff != nullptr, "editor: knob cutoff presente");

        for (int width : {832, 1280, 2048}) {  // 0,65x / 1x / 1,6x
            int height = (int)std::round(
                (double)width * MrMEditor::kLogicalHeight
                / MrMEditor::kLogicalWidth);
            editor.setBounds(0, 0, width, height);
            editor.resized();
            auto centreInEditor = editor.getLocalPoint(
                cutoff, cutoff->getLocalBounds().getCentre().toFloat());
            auto* hit = editor.getComponentAt(
                centreInEditor.toInt());
            std::printf("      hit %dpx ponto (%.0f,%.0f) -> %s\n", width,
                        centreInEditor.x, centreInEditor.y,
                        hit != nullptr ? hit->getComponentID().toRawUTF8()
                                       : "(null)");
            check(hit == cutoff,
                  "editor: hit-test knob em " + String(width) + "px");
            auto nameCentre = editor.getLocalPoint(
                nameButton, nameButton->getLocalBounds().getCentre().toFloat());
            check(editor.getComponentAt(nameCentre.toInt()) == nameButton,
                  "editor: hit-test barra em " + String(width) + "px");
            // v0.7.2: hit-test de rocker, rodas, teclado e updates
            // nas posicoes escaladas (perspectiva so no desenho).
            for (const char* id : {"noisePink", "pitchWheel", "modWheel",
                                   "barUpdate", "filterModOn", "glideOn",
                                   "decayOn"}) {
                auto* comp = findById(editor, id);
                auto pt = editor.getLocalPoint(
                    comp, comp->getLocalBounds().getCentre().toFloat());
                check(comp != nullptr
                          && editor.getComponentAt(pt.toInt()) == comp,
                      "editor: hit-test " + String(id) + " em "
                          + String(width) + "px");
            }
            // Ciclo 2 do 3D (criterio do Tito): o centro do DECAY
            // nao pode clicar na roda MOD (coberto pelo decayOn
            // acima) e a borda esquerda do disco do CUTOFF/FILTER
            // ATTACK nao pode cair nos rockers filterModOn/
            // keyControl2. Ponto a 19 px logicos do centro do knob
            // (disco de raio 22), na altura do centro.
            for (const char* id : {"cutoff", "fAttack"}) {
                auto* knob = findById(editor, id);
                auto c = knob->getLocalBounds().getCentre().toFloat();
                auto pt = editor.getLocalPoint(
                    knob, Point<float>(c.x - 19.0f, c.y));
                check(knob != nullptr
                          && editor.getComponentAt(pt.toInt()) == knob,
                      "editor: borda esquerda " + String(id) + " em "
                          + String(width) + "px");
            }
            auto* kb = findKeyboard(editor);
            auto kbPt = editor.getLocalPoint(
                kb, Point<float>(kb->getWidth() * 0.5f,
                                 kb->getHeight() * 0.85f));
            check(kb != nullptr && editor.getComponentAt(kbPt.toInt()) == kb,
                  "editor: hit-test teclado em " + String(width) + "px");
            // Feltro acima das brancas nao e teclado (nao toca
            // branca); o topo de uma preta e.
            auto feltroPt = editor.getLocalPoint(
                kb, Point<float>(20.0f, 12.0f));
            check(editor.getComponentAt(feltroPt.toInt()) != kb,
                  "editor: feltro acima das brancas em "
                      + String(width) + "px");
            auto pretaPt = editor.getLocalPoint(
                kb, Point<float>(41.5f, 12.0f));
            check(editor.getComponentAt(pretaPt.toInt()) == kb,
                  "editor: topo da preta em " + String(width) + "px");
        }
        check((int)processor.apvts.state.getProperty("editorWidth", 0) == 2048,
              "editor: tamanho lembrado no estado");

        // Rodas: MIDI -> tela pelo timer; arrasto nao e sobrescrito.
        editor.setBounds(0, 0, 1280, MrMEditor::kLogicalHeight);
        editor.resized();
        auto* mod = dynamic_cast<Slider*>(findById(editor, "modWheel"));
        auto* pitch = dynamic_cast<Slider*>(findById(editor, "pitchWheel"));
        check(mod != nullptr && pitch != nullptr, "rodas: sliders presentes");
        processor.wheels.setModFromMidi(127);
        processor.wheels.setPitchFromMidi(16383);
        MessageManager::getInstance()->runDispatchLoopUntil(250);
        check(mod->getValue() > 0.99 && pitch->getValue() > 0.99,
              "rodas: MIDI refletido na tela", mod->getValue());
        processor.wheels.reset();
        MessageManager::getInstance()->runDispatchLoopUntil(250);
        check(std::abs(mod->getValue()) < 0.01
                  && std::abs(pitch->getValue()) < 0.01,
              "rodas: reset MIDI refletido na tela");

        // Ciclo 5: knob REVERB de mola religado (era o VOLUME do
        // PHONES decorativo); o ID legado nao existe mais no editor.
        auto* reverb = dynamic_cast<Slider*>(findById(editor, "reverbMix"));
        check(reverb != nullptr
                  && findById(editor, "volumePhones") == nullptr,
              "reverb: knob reverbMix presente, volumePhones fora");
        check(reverb != nullptr
                  && reverb->getTooltip().contains("mola"),
              "reverb: tooltip do tanque de mola");
        processor.apvts.getParameter("reverbMix")
            ->setValueNotifyingHost(0.7f);
        MessageManager::getInstance()->runDispatchLoopUntil(150);
        check(reverb != nullptr && std::abs(reverb->getValue() - 0.7) < 0.01,
              "reverb: attachment reflete o parametro",
              reverb != nullptr ? reverb->getValue() : -1.0);
        processor.apvts.getParameter("reverbMix")
            ->setValueNotifyingHost(0.0f);
        MessageManager::getInstance()->runDispatchLoopUntil(150);

        // Ciclo 5 (Otto): centros das rodas +1,3 px logico em x
        // (81,3/141,3,601 -> canvas (123,2,625,9)/(178,7,625,9) a
        // 1280px) e hit-test inclinado seguindo a cavidade:
        // centro da fenda no topo/baixo acerta a roda, 13 px fora
        // da linha inclinada nao acerta. O ponto do topo da fenda
        // MOD fica logo abaixo do corpo do DECAY (que termina em
        // y logico 542; a fenda comeca em 546) -- sem cruzamento.
        for (auto* wheel : {pitch, mod}) {
            auto c = editor.getLocalPoint(
                wheel, wheel->getLocalBounds().getCentre().toFloat());
            double expectedX = wheel == pitch ? 123.2 : 178.7;
            check(std::abs(c.x - expectedX) < 1.5
                      && std::abs(c.y - 625.9) < 1.5,
                  "rodas: centro +1,3px " + wheel->getComponentID(),
                  c.x);
            auto hitAt = [&](Point<float> local) {
                return editor.getComponentAt(
                    editor.getLocalPoint(wheel, local).toInt());
            };
            // Linha central inclinada: x = 14 - 0,070*(y-59).
            check(hitAt({17.5f, 9.0f}) == wheel
                      && hitAt({10.5f, 109.0f}) == wheel,
                  "rodas: hit na linha inclinada "
                      + wheel->getComponentID());
            check(hitAt({4.5f, 9.0f}) != wheel
                      && hitAt({23.5f, 109.0f}) != wheel,
                  "rodas: fora da faixa inclinada nao acerta "
                      + wheel->getComponentID());
        }

        // Mexer num parametro marca "*" na barra (via parameterChanged).
        processor.apvts.getParameter("emphasis")
            ->setValueNotifyingHost(0.9f);
        MessageManager::getInstance()->runDispatchLoopUntil(250);
        check(nameButton->getButtonText().endsWith("*"),
              "editor: mexer em knob marca Nome* na barra");

        // Gangorra ciclo 5 (Dora §12.3): a ponta levantada aponta
        // p/ o rotulo da posicao selecionada; a crista transversal
        // (pico de brilho no eixo longo) fica a 62-68% a partir da
        // ponta pressionada. Assinatura medida no painel real:
        // segunda ponta levantada = pico rel. ~0,58-0,66; primeira
        // levantada = ~0,24-0,32. Centros no canvas 1280x860:
        // on1 (626,175) horizontal, noisePink (753,298), osc3
        // (240,351), power (1185,309) verticais.
        auto* noisePink = dynamic_cast<PanelSwitch*>(
            findById(editor, "noisePink"));
        auto* osc3 = dynamic_cast<PanelSwitch*>(
            findById(editor, "osc3Control"));
        auto* powerSw = dynamic_cast<PanelSwitch*>(
            findById(editor, "power"));
        auto* on1 = dynamic_cast<PanelSwitch*>(findById(editor, "on1"));
        check(noisePink != nullptr && noisePink->invertRaised
                  && osc3 != nullptr && osc3->invertRaised
                  && powerSw != nullptr && powerSw->invertRaised
                  && on1 != nullptr && !on1->invertRaised,
              "gangorra: invertRaised so nos verticais ON-embaixo");
        auto renderEditor = [&] {
            Image image(Image::RGB, 1280, MrMEditor::kLogicalHeight, true);
            Graphics g(image);
            editor.paintEntireComponent(g, true);
            return image;
        };
        struct RockerCase {
            const char* id; int cx, cy; bool vertical;
            const char* onName; const char* offName;
        };
        for (auto rc : {RockerCase{"on1", 626, 175, false,
                                   "ON direita levantada", "OFF esquerda"},
                        RockerCase{"noisePink", 753, 298, true,
                                   "PINK inferior", "WHITE superior"},
                        RockerCase{"osc3Control", 240, 351, true,
                                   "ON inferior (ON embaixo)", "OFF superior"},
                        RockerCase{"power", 1185, 309, true,
                                   "ON inferior (ON embaixo)", "OFF superior"}}) {
            auto* param = processor.apvts.getParameter(rc.id);
            param->setValueNotifyingHost(1.0f);
            MessageManager::getInstance()->runDispatchLoopUntil(100);
            double crestOn = rockerCrestRel(renderEditor(), rc.cx, rc.cy,
                                            rc.vertical);
            param->setValueNotifyingHost(0.0f);
            MessageManager::getInstance()->runDispatchLoopUntil(100);
            double crestOff = rockerCrestRel(renderEditor(), rc.cx, rc.cy,
                                             rc.vertical);
            std::printf("      gangorra %-12s crista ON %.2f OFF %.2f\n",
                        rc.id, crestOn, crestOff);
            check(crestOn > 0.50 && crestOff < 0.45,
                  String("gangorra ") + rc.id + ": " + rc.onName
                      + " / " + rc.offName,
                  crestOn);
            param->setValueNotifyingHost(1.0f);  // restaura ligado
            MessageManager::getInstance()->runDispatchLoopUntil(50);
        }
        // WHITE e o estado desligado do noisePink: restaura WHITE.
        processor.apvts.getParameter("noisePink")
            ->setValueNotifyingHost(0.0f);
        MessageManager::getInstance()->runDispatchLoopUntil(50);
    }

    // --- v0.7.4: Settings, MIDI Learn, estado ---
    {
        check(processor.apvts.getParameter("pitchBendRange") != nullptr
              && processor.apvts.getParameter("quality") != nullptr
              && processor.apvts.getParameter("outputGain") != nullptr,
              "settings: parametros existem");
        // Learn: arma, CC chega no processBlock, mapeia e aplica
        processor.beginMidiLearn("cutoff");
        check(processor.midiLearnTargetId() == "cutoff", "midi learn: armado");
        AudioBuffer<float> buf(2, 64); buf.clear();
        MidiBuffer midi;
        midi.addEvent(MidiMessage::controllerEvent(1, 74, 127), 0);
        processor.processBlock(buf, midi);
        check(processor.ccForParam("cutoff") == 74, "midi learn: CC74 mapeado",
              processor.ccForParam("cutoff"));
        MidiBuffer midiApply;
        midiApply.addEvent(MidiMessage::controllerEvent(1, 74, 127), 0);
        processor.processBlock(buf, midiApply);
        check(processor.apvts.getRawParameterValue("cutoff")->load() > 15000.0f,
              "midi learn: CC aplicou no parametro",
              processor.apvts.getRawParameterValue("cutoff")->load());
        // CC reservado nao aprende
        processor.beginMidiLearn("emphasis");
        MidiBuffer midi2;
        midi2.addEvent(MidiMessage::controllerEvent(1, 64, 127), 0);
        processor.processBlock(buf, midi2);
        check(processor.ccForParam("emphasis") == -1
              && processor.midiLearnTargetId() == "emphasis",
              "midi learn: CC64 reservado recusado");
        processor.cancelMidiLearn();
        // Estado: mapa sobrevive a salvar/recarregar
        MemoryBlock state; processor.getStateInformation(state);
        MrMProcessor other; other.prepareToPlay(48000.0, 512);
        other.setStateInformation(state.getData(), (int)state.getSize());
        check(other.ccForParam("cutoff") == 74, "midi learn: mapa no estado",
              other.ccForParam("cutoff"));
        // Settings nao entram no preset capturado
        auto preset = mrm::presets::captureCurrent(processor.apvts, "Teste");
        check(preset.params.count("pitchBendRange") == 0
              && preset.params.count("quality") == 0
              && preset.params.count("cutoff") == 1,
              "settings: fora do preset");
        // Painel Settings abre e renderiza
        MrMEditor editor(processor);
        editor.setBounds(0, 0, 1280, MrMEditor::kLogicalHeight);
        editor.openSettings();
        MessageManager::getInstance()->runDispatchLoopUntil(100);
        std::function<bool(Component&)> hasSettings = [&](Component& c) {
            if (c.getComponentID() == "settingsPanel") return true;
            for (auto* child : c.getChildren())
                if (hasSettings(*child)) return true;
            return false;
        };
        check(hasSettings(editor), "settings: painel abre");
    }
    // Tamanho lembrado: novo editor abre na largura salva.
    processor.apvts.state.setProperty("editorWidth", 1024, nullptr);
    {
        MrMEditor editor(processor);
        check(editor.getWidth() == 1024,
              "editor: reabre no tamanho lembrado", editor.getWidth());
    }
    // Estado antigo sem propriedades: abre no padrao, sem quebrar.
    processor.apvts.state.removeProperty("editorWidth", nullptr);
    processor.apvts.state.removeProperty("presetName", nullptr);
    {
        MrMEditor editor(processor);
        check(editor.getWidth() == MrMEditor::kLogicalWidth,
              "editor: estado antigo abre no tamanho padrao");
    }

    std::printf(failures ? "\n%d teste(s) falharam\n"
                         : "\nTodos os testes passaram\n", failures);
    return failures ? 1 : 0;
}
