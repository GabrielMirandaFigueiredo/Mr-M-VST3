// Testes da frente editor (v0.7.1): presets de fabrica carregam e
// renderizam medidos (sem silencio/clipping absurdo), preset do usuario
// salva/carrega/exclui em pasta temporaria, nome modificado ("*"),
// update checker com fixture local (sem rede), janela redimensionavel
// com hit-test nas posicoes escaladas, rodas MIDI->tela e rocker
// WHITE/PINK apontando p/ o nome certo.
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

double regionBrightness(const Image& image, Rectangle<int> area) {
    double acc = 0;
    int count = 0;
    for (int y = area.getY(); y < area.getBottom(); ++y)
        for (int x = area.getX(); x < area.getRight(); ++x) {
            auto c = image.getPixelAt(x, y);
            acc += (c.getRed() + c.getGreen() + c.getBlue()) / 3.0;
            ++count;
        }
    return count > 0 ? acc / count : 0.0;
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
    check(factory.size() == 30, "presets: 30 de fabrica", (double)factory.size());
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

        // Mexer num parametro marca "*" na barra (via parameterChanged).
        processor.apvts.getParameter("emphasis")
            ->setValueNotifyingHost(0.9f);
        MessageManager::getInstance()->runDispatchLoopUntil(250);
        check(nameButton->getButtonText().endsWith("*"),
              "editor: mexer em knob marca Nome* na barra");

        // Rocker WHITE/PINK: metade saliente (mais clara) aponta p/ o
        // nome certo. Centro no canvas: painel (34,64) escala 0,947 ->
        // (34+762*0,947, 64+246*0,947) ~= (756, 297); corpo ~15x43.
        auto* noisePink = dynamic_cast<PanelSwitch*>(
            findById(editor, "noisePink"));
        check(noisePink != nullptr && noisePink->invertRaised,
              "rocker: WHITE/PINK invertido");
        auto renderEditor = [&] {
            Image image(Image::RGB, 1280, MrMEditor::kLogicalHeight, true);
            Graphics g(image);
            editor.paintEntireComponent(g, true);
            return image;
        };
        auto* pinkParam = processor.apvts.getParameter("noisePink");
        pinkParam->setValueNotifyingHost(1.0f);  // PINK (embaixo)
        MessageManager::getInstance()->runDispatchLoopUntil(100);
        auto pinkImage = renderEditor();
        double pinkTop = regionBrightness(pinkImage, {751, 279, 10, 12});
        double pinkBottom = regionBrightness(pinkImage, {751, 303, 10, 12});
        pinkParam->setValueNotifyingHost(0.0f);  // WHITE (em cima)
        MessageManager::getInstance()->runDispatchLoopUntil(100);
        auto whiteImage = renderEditor();
        double whiteTop = regionBrightness(whiteImage, {751, 279, 10, 12});
        double whiteBottom = regionBrightness(whiteImage, {751, 303, 10, 12});
        std::printf("      rocker PINK: topo %.1f base %.1f | WHITE: topo %.1f base %.1f\n",
                    pinkTop, pinkBottom, whiteTop, whiteBottom);
        check(pinkBottom > pinkTop && whiteTop > whiteBottom,
              "rocker: saliente junto ao nome certo (WHITE/PINK)");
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
