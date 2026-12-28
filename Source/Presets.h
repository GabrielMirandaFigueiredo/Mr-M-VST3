#pragma once

// Presets do Mr. M (v0.7.1): banco de fabrica embutido
// (FactoryPresets.h, gerado de docs/presets-fabrica.json) + presets do
// usuario em arquivo JSON na pasta de dados do usuario, persistindo
// entre sessoes e entre DAW/standalone (mesma pasta nos dois).
//
// Formato do arquivo do usuario/exportado (.mrmpreset ou .json):
//   {"format":"MrM Preset","version":1,"name":"...","category":"User",
//    "description":"...","params":{"cutoff":900.0,"on1":true,...}}
// params = IDs do APVTS com valor desnormalizado (choice = indice,
// bool = true/false ou 0/1). ID desconhecido na importacao e ignorado;
// parametro ausente mantem o valor atual (arquivo parcial nao quebra).
// Rodas pitch/mod NAO sao parametros e nao entram no preset: ficam onde
// o musico deixou (presets com vibrato pedem subir a MOD. na descricao).
//
// O estado da DAW continua salvando os parametros (APVTS) como antes;
// o nome do preset atual e o tamanho da janela vao como propriedades
// do ValueTree de estado (ver PluginEditor.cpp), sem quebrar estado
// antigo (propriedade ausente = padrao).

#include <juce_audio_processors/juce_audio_processors.h>
#include "FactoryPresets.h"
#include "JsonMini.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace mrm::presets {

// Settings globais (v0.7.4): nunca entram nem saem de preset.
inline bool isSettingsId(const std::string& id) {
    static const char* ids[] = {"pitchBendRange", "velocityOn",
        "velocityCurve", "masterTune", "quality", "outputGain"};
    for (auto* s : ids) if (id == s) return true;
    return false;
}

struct Preset {
    juce::String name;
    juce::String category;     // "Bass"/"Lead"/"Keys/Pads"/"FX"/"User"
    juce::String reference;    // fabrica: referencia sonora; usuario: vazio
    juce::String description;
    std::map<std::string, double> params;  // id -> valor desnormalizado
    bool isUser = false;
    juce::File file;           // so preset do usuario
};

inline std::vector<Preset> factoryPresets() {
    std::vector<Preset> out;
    out.reserve(factory::kCount);
    for (const auto& f : factory::kPresets) {
        Preset p;
        p.name = juce::String::fromUTF8(f.name);
        p.category = juce::String::fromUTF8(f.category);
        p.reference = juce::String::fromUTF8(f.reference);
        p.description = juce::String::fromUTF8(f.description);
        for (int i = 0; i < 48; ++i)
            p.params[f.paramIds[i]] = f.paramValues[i];
        // Banco v2 ja traz reverbMix (mola) por preset; legado
        // "volumePhones" (se um dia voltar) NAO vira reverb. Preset
        // sem reverbMix carrega com 0 = bypass exato, sem herdar o
        // reverb que estivesse aberto.
        p.params.erase("volumePhones");
        if (p.params.find("reverbMix") == p.params.end())
            p.params["reverbMix"] = 0.0;
        p.isUser = false;
        out.push_back(std::move(p));
    }
    return out;
}

// Pasta dos presets do usuario:
//   Windows: %APPDATA%\MrM\Presets
//   macOS:   ~/Library/Application Support/MrM/Presets
//   Linux:   ~/.config/MrM/Presets
inline juce::File userPresetsDirectory() {
    return juce::File::getSpecialLocation(
               juce::File::userApplicationDataDirectory)
        .getChildFile("MrM")
        .getChildFile("Presets");
}

inline juce::String presetToJson(const Preset& preset) {
    std::string out = "{\n  \"format\": \"MrM Preset\",\n  \"version\": 1,\n";
    out += "  \"name\": " + json::escape(preset.name.toStdString()) + ",\n";
    out += "  \"category\": "
         + json::escape(preset.category.isEmpty() ? "User"
                                                  : preset.category.toStdString())
         + ",\n";
    if (preset.description.isNotEmpty())
        out += "  \"description\": "
             + json::escape(preset.description.toStdString()) + ",\n";
    out += "  \"params\": {";
    bool first = true;
    char buf[64];
    for (const auto& [id, value] : preset.params) {
        out += first ? "\n" : ",\n";
        first = false;
        std::snprintf(buf, sizeof(buf), "%.10g", value);
        out += "    " + json::escape(id) + ": " + buf;
    }
    out += "\n  }\n}\n";
    return juce::String::fromUTF8(out.c_str());
}

// Parse de um preset (arquivo do usuario ou importado). Aceita tambem o
// objeto de um preset do banco de fabrica (mesma forma). Sem "params"
// valido -> nullopt. Valores bool viram 0/1.
inline std::optional<Preset> presetFromJson(const juce::String& text) {
    json::Value root;
    if (!json::parse(text.toStdString(), root) || !root.isObject())
        return std::nullopt;
    const auto* params = root.find("params");
    if (params == nullptr || !params->isObject() || params->object.empty())
        return std::nullopt;
    Preset p;
    p.name = juce::String::fromUTF8(root.getString("name", "Sem nome").c_str());
    if (p.name.trim().isEmpty()) p.name = "Sem nome";
    p.category = juce::String::fromUTF8(root.getString("category", "User").c_str());
    p.reference = juce::String::fromUTF8(root.getString("reference").c_str());
    p.description = juce::String::fromUTF8(root.getString("description").c_str());
    for (const auto& [id, value] : params->object) {
        if (isSettingsId(id)) continue;
        if (value.isNumber() && std::isfinite(value.number))
            p.params[id] = value.number;
        else if (value.isBool())
            p.params[id] = value.boolean ? 1.0 : 0.0;
        // outro tipo: ignora aquele parametro, nao o preset inteiro
    }
    if (p.params.empty()) return std::nullopt;
    // Ciclo 5: preset antigo (sem reverbMix, talvez com o legado
    // volumePhones alto) carrega com reverb 0 -- nunca herda o reverb
    // aberto nem converte o phones em reverb audivel.
    p.params.erase("volumePhones");
    if (p.params.find("reverbMix") == p.params.end())
        p.params["reverbMix"] = 0.0;
    return p;
}

inline std::vector<Preset> loadUserPresets(const juce::File& directory) {
    std::vector<Preset> out;
    if (!directory.isDirectory()) return out;
    juce::Array<juce::File> files;
    directory.findChildFiles(files, juce::File::findFiles, false,
                             "*.mrmpreset;*.json");
    files.sort();
    for (const auto& f : files) {
        if (auto p = presetFromJson(f.loadFileAsString())) {
            p->isUser = true;
            p->category = "User";
            p->file = f;
            out.push_back(std::move(*p));
        }
        // arquivo invalido na pasta: ignorado, nao quebra a lista
    }
    std::sort(out.begin(), out.end(), [](const Preset& a, const Preset& b) {
        return a.name.compareIgnoreCase(b.name) < 0;
    });
    return out;
}

inline juce::File fileForUserPreset(const juce::File& directory,
                                    const juce::String& name) {
    auto legal = juce::File::createLegalFileName(name.trim());
    if (legal.isEmpty()) legal = "Preset";
    return directory.getChildFile(legal + ".mrmpreset");
}

// Salva (criando a pasta). Mesmo nome = sobrescreve o arquivo daquele
// preset. Devolve o arquivo escrito, ou File() em erro.
inline juce::File saveUserPreset(const juce::File& directory, Preset preset) {
    if (directory.createDirectory().failed()) return {};
    preset.isUser = true;
    preset.category = "User";
    auto file = fileForUserPreset(directory, preset.name);
    if (!file.replaceWithText(presetToJson(preset))) return {};
    return file;
}

inline bool deleteUserPreset(const Preset& preset) {
    return preset.isUser && preset.file.existsAsFile()
           && preset.file.deleteFile();
}

// Captura os parametros atuais (todos os do APVTS) como preset.
inline Preset captureCurrent(juce::AudioProcessorValueTreeState& apvts,
                             const juce::String& name) {
    Preset p;
    p.name = name;
    p.category = "User";
    p.isUser = true;
    // Settings globais (v0.7.4) nao entram no preset: pitch range,
    // velocity, master tune, qualidade e output gain sao do musico,
    // nao do timbre. (unisonDetune/velocity amount/drift/legato ja
    // entravam antes e continuam entrando.)
    for (auto* param : apvts.processor.getParameters()) {
        if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*>(param)) {
            if (!isSettingsId(ranged->paramID.toStdString()))
                p.params[ranged->paramID.toStdString()] =
                    ranged->convertFrom0to1(ranged->getValue());
        }
    }
    return p;
}

// Aplica o preset notificando o host (automacao ve o salto, como em
// qualquer troca de preset). Nota ativa nao trava: o motor le os
// parametros a cada bloco, sem reset de vozes. ID desconhecido e
// ignorado; valor fora da faixa e limitado pela conversao do parametro.
inline void applyPreset(juce::AudioProcessorValueTreeState& apvts,
                        const Preset& preset) {
    for (const auto& [id, value] : preset.params) {
        if (isSettingsId(id)) continue;
        if (auto* param = apvts.getParameter(id))
            param->setValueNotifyingHost(param->convertTo0to1((float)value));
    }
    // Rede de seguranca (ciclo 5): preset montado sem reverbMix (ex.:
    // antigo) nao pode herdar o reverb aberto; volumePhones legado e
    // ID desconhecido aqui e ja foi ignorado no laco acima.
    if (preset.params.find("reverbMix") == preset.params.end())
        if (auto* param = apvts.getParameter("reverbMix"))
            param->setValueNotifyingHost(param->convertTo0to1(0.0f));
}

// Linha de base p/ detectar "modificado" (nome com *): valores
// normalizados esperados de cada parametro do preset.
inline std::map<std::string, float> baselineNormalised(
    juce::AudioProcessorValueTreeState& apvts, const Preset& preset) {
    std::map<std::string, float> base;
    for (const auto& [id, value] : preset.params)
        if (auto* param = apvts.getParameter(id))
            base[id] = param->convertTo0to1((float)value);
    return base;
}

inline std::map<std::string, float> currentNormalised(
    juce::AudioProcessorValueTreeState& apvts) {
    std::map<std::string, float> cur;
    for (auto* param : apvts.processor.getParameters())
        if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*>(param))
            cur[ranged->paramID.toStdString()] = ranged->getValue();
    return cur;
}

// Modificado = algum parametro da linha de base fora da tolerancia
// (normalizada; bool/choice mudam muito mais que isso num clique).
inline bool isModified(const std::map<std::string, float>& baseline,
                       const std::map<std::string, float>& current,
                       float tolerance = 0.0015f) {
    for (const auto& [id, expected] : baseline) {
        auto it = current.find(id);
        if (it == current.end()) continue;
        if (std::abs(it->second - expected) > tolerance) return true;
    }
    return false;
}

// Nome exibido na barra: "Categoria · Nome" (+ "*" se modificado).
inline juce::String displayName(const Preset& preset, bool modified) {
    juce::String text = preset.category.isNotEmpty()
                            ? preset.category + juce::String::fromUTF8(" · ")
                                  + preset.name
                            : preset.name;
    if (modified) text += "*";
    return text;
}

}  // namespace mrm::presets
