#pragma once

// Logica pura (sem JUCE, sem rede) do "Check for Updates": comparacao de
// versoes, parsing da resposta da API do GitHub, escolha do asset do
// sistema e validacao da URL de download. A rede em si (thread, timeout,
// download com progresso, lancar instalador) vive no editor; aqui fica
// tudo que da p/ testar com fixture local (tests/editor_test.cpp).
//
// Seguranca: so aceita download de
// https://github.com/GabrielMirandaFigueiredo/Mr-M-VST3/releases/download/...
// e o editor so baixa/executa apos confirmacao explicita do usuario.
// Nao ha check automatico em background: so no clique do botao.

#include "JsonMini.h"
#include <cctype>
#include <optional>
#include <string>
#include <vector>

namespace mrm::update {

inline constexpr const char* kLatestReleaseApiUrl =
    "https://api.github.com/repos/GabrielMirandaFigueiredo/Mr-M-VST3/releases/latest";
inline constexpr const char* kDownloadUrlPrefix =
    "https://github.com/GabrielMirandaFigueiredo/Mr-M-VST3/releases/download/";

struct Version {
    int major = 0, minor = 0, patch = 0;
    bool valid = false;
};

// Aceita "v0.7.1", "0.7.1", "0.8" (= 0.8.0), sufixo "-rc1"/"+build"
// ignorado na comparacao. Qualquer outra coisa -> valid=false.
inline Version parseVersion(const std::string& text) {
    Version v;
    size_t i = 0;
    while (i < text.size() && std::isspace((unsigned char)text[i])) ++i;
    if (i < text.size() && (text[i] == 'v' || text[i] == 'V')) ++i;
    int parts[3] = {0, 0, 0};
    int count = 0;
    while (count < 3) {
        if (i >= text.size() || !std::isdigit((unsigned char)text[i]))
            return v;  // invalida
        long n = 0;
        while (i < text.size() && std::isdigit((unsigned char)text[i])) {
            n = n * 10 + (text[i] - '0');
            if (n > 100000) return v;
            ++i;
        }
        parts[count++] = (int)n;
        if (i < text.size() && text[i] == '.') { ++i; continue; }
        break;
    }
    // Depois dos numeros so pode vir sufixo (-..., +...) ou espaco.
    if (i < text.size() && text[i] != '-' && text[i] != '+'
        && !std::isspace((unsigned char)text[i]))
        return v;
    v.major = parts[0];
    v.minor = parts[1];
    v.patch = parts[2];
    v.valid = true;
    return v;
}

// -1 / 0 / +1. Versao invalida compara como menor que qualquer valida.
inline int compareVersions(const Version& a, const Version& b) {
    if (a.valid != b.valid) return a.valid ? 1 : -1;
    if (!a.valid) return 0;
    if (a.major != b.major) return a.major < b.major ? -1 : 1;
    if (a.minor != b.minor) return a.minor < b.minor ? -1 : 1;
    if (a.patch != b.patch) return a.patch < b.patch ? -1 : 1;
    return 0;
}

inline bool isUpdateAvailable(const std::string& currentVersion,
                              const std::string& latestTag) {
    auto current = parseVersion(currentVersion);
    auto latest = parseVersion(latestTag);
    return current.valid && latest.valid
           && compareVersions(latest, current) > 0;
}

enum class Platform { Windows, MacOS, Linux, Unknown };

inline const char* assetNameFor(Platform platform) {
    switch (platform) {
        case Platform::Windows: return "Mr-M-Windows-Installer.exe";
        case Platform::MacOS:   return "Mr-M-macOS.pkg";
        case Platform::Linux:   return "Mr-M-Linux.deb";
        default:                return "";
    }
}

struct Asset {
    std::string name;
    std::string downloadUrl;  // browser_download_url
    long long sizeBytes = 0;
};

struct Release {
    std::string tag;       // ex.: "v0.8.0"
    std::string name;      // titulo da release
    std::string notes;     // body (markdown)
    std::string htmlUrl;   // pagina da release
    std::vector<Asset> assets;
};

// Parse da resposta de GET /repos/.../releases/latest. JSON invalido ou
// sem tag_name -> nullopt (o editor mostra erro de rede/formato, sem crash).
inline std::optional<Release> parseLatestReleaseJson(const std::string& text) {
    json::Value root;
    if (!json::parse(text, root) || !root.isObject()) return std::nullopt;
    Release r;
    r.tag = root.getString("tag_name");
    if (r.tag.empty() || !parseVersion(r.tag).valid) return std::nullopt;
    r.name = root.getString("name");
    r.notes = root.getString("body");
    r.htmlUrl = root.getString("html_url");
    if (const auto* assets = root.find("assets");
        assets != nullptr && assets->isArray()) {
        for (const auto& a : assets->array) {
            if (!a.isObject()) continue;
            Asset asset;
            asset.name = a.getString("name");
            asset.downloadUrl = a.getString("browser_download_url");
            asset.sizeBytes = (long long)a.getNumber("size", 0.0);
            if (!asset.name.empty() && !asset.downloadUrl.empty())
                r.assets.push_back(std::move(asset));
        }
    }
    return r;
}

// So baixa do repositorio oficial, via HTTPS, caminho de release.
inline bool isAllowedDownloadUrl(const std::string& url) {
    const std::string prefix = kDownloadUrlPrefix;
    if (url.rfind(prefix, 0) != 0) return false;
    std::string rest = url.substr(prefix.size());
    // "<tag>/<arquivo>": exige os dois trechos, sem ".." nem espacos.
    auto slash = rest.find('/');
    if (slash == std::string::npos || slash == 0 || slash + 1 >= rest.size())
        return false;
    if (rest.find("..") != std::string::npos) return false;
    for (char c : rest)
        if (std::isspace((unsigned char)c) || c == '"' || c == '\'')
            return false;
    return true;
}

// Asset do sistema na release, ja validando a URL. nullopt se a release
// nao traz instalador p/ este sistema (editor avisa e oferece a pagina).
inline std::optional<Asset> chooseAsset(const Release& release, Platform platform) {
    const std::string wanted = assetNameFor(platform);
    if (wanted.empty()) return std::nullopt;
    for (const auto& a : release.assets)
        if (a.name == wanted && isAllowedDownloadUrl(a.downloadUrl))
            return a;
    return std::nullopt;
}

// Resumo das notas p/ o dialogo: primeiras linhas nao vazias, sem
// marcacao markdown basica (#, **), cortado com reticencias.
inline std::string summarizeNotes(const std::string& notes,
                                  size_t maxChars = 600, int maxLines = 8) {
    std::string out;
    int lines = 0;
    size_t pos = 0;
    while (pos <= notes.size() && lines < maxLines) {
        size_t nl = notes.find('\n', pos);
        std::string line = notes.substr(
            pos, nl == std::string::npos ? std::string::npos : nl - pos);
        pos = nl == std::string::npos ? notes.size() + 1 : nl + 1;
        // Limpa CR, espacos das pontas e marcacao inicial.
        while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
            line.pop_back();
        size_t s = line.find_first_not_of(" \t#>-*");
        if (s == std::string::npos) continue;
        line = line.substr(s);
        std::string clean;
        for (size_t i = 0; i < line.size(); ++i) {
            if (line[i] == '*' && i + 1 < line.size() && line[i + 1] == '*') {
                ++i;  // pula "**"
                continue;
            }
            if (line[i] == '`') continue;
            clean += line[i];
        }
        if (!out.empty()) out += "\n";
        out += clean;
        ++lines;
        if (out.size() > maxChars) break;
    }
    if (out.size() > maxChars) {
        out = out.substr(0, maxChars);
        auto lastSpace = out.rfind(' ');
        if (lastSpace != std::string::npos && lastSpace > maxChars / 2)
            out = out.substr(0, lastSpace);
        out += "...";
    }
    return out;
}

}  // namespace mrm::update
