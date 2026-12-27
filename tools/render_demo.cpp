// Renderiza demos em WAV usando so o motor DSP (sem JUCE).
// Uso: render_demo <pasta-de-saida>
#include "Engine.h"
#include <cstdio>
#include <cstring>
#include <functional>
#include <string>
#include <vector>

using namespace mrm;

namespace {
constexpr int kSr = 48000;

bool writeWav(const std::string& path, const std::vector<float>& samples) {
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return false;
    auto put32 = [&](uint32_t v) { std::fwrite(&v, 4, 1, f); };
    auto put16 = [&](uint16_t v) { std::fwrite(&v, 2, 1, f); };
    uint32_t dataBytes = (uint32_t)samples.size() * 2 * 2;  // estereo 16-bit
    std::fwrite("RIFF", 1, 4, f); put32(36 + dataBytes);
    std::fwrite("WAVEfmt ", 1, 8, f); put32(16); put16(1); put16(2);
    put32(kSr); put32(kSr * 4); put16(4); put16(16);
    std::fwrite("data", 1, 4, f); put32(dataBytes);
    for (float s : samples) {
        int16_t v = (int16_t)std::lround(clampd(s, -1.0, 1.0) * 32767.0);
        put16((uint16_t)v); put16((uint16_t)v);
    }
    std::fclose(f);
    return true;
}

struct Event {
    double time;                 // s
    std::function<void(Engine&)> action;
};

// Toca uma sequencia de eventos e normaliza o pico para -1 dB.
std::vector<float> render(Params params, double seconds, std::vector<Event> events) {
    Engine engine;
    engine.prepare(kSr);
    engine.setParams(params);
    int total = (int)(seconds * kSr);
    std::vector<float> out((size_t)total, 0.0f);
    size_t next = 0;
    for (int i = 0; i < total; ++i) {
        double t = (double)i / kSr;
        while (next < events.size() && events[next].time <= t) {
            events[next].action(engine);
            ++next;
        }
        // Parametros podem ter sido alterados por um evento: reaplica.
        engine.setParams(params);
        out[(size_t)i] = (float)engine.processSample();
    }
    double peak = 0.0;
    for (float s : out) peak = std::max(peak, (double)std::abs(s));
    if (peak > 0.0) {
        double gain = 0.891 / peak;
        for (auto& s : out) s = (float)(s * gain);
    }
    std::printf("  pico antes da normalizacao: %.3f\n", peak);
    return out;
}

Event on(double t, int note, double vel = 0.9) {
    return {t, [note, vel](Engine& e) { e.noteOn(note, vel); }};
}
Event off(double t, int note) {
    return {t, [note](Engine& e) { e.noteOff(note); }};
}
}  // namespace

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : ".";
    auto save = [&](const char* name, const std::vector<float>& audio) {
        std::string path = dir + "/" + name;
        std::printf("%s: %s (%.1f s)\n", name, writeWav(path, audio) ? "ok" : "FALHOU",
                    (double)audio.size() / kSr);
    };

    {   // 1. Baixo funk: osc1+2 em 16', envelope de filtro curto.
        Params p;
        p.wave = {{(int)Waveform::Saw, (int)Waveform::Square, (int)Waveform::Saw}};
        p.rangeSemis = {{-12, -12, 0}};
        p.detuneCents = {{0, 4, 0}};
        p.oscLevel = {{0.9, 0.55, 0.0}};
        p.cutoffHz = 420; p.resonance = 0.45; p.contourOctaves = 3.6;
        p.filterEnv = {0.002, 0.07, 0.12, 0.07};
        p.ampEnv = {0.002, 0.09, 0.75, 0.09};
        p.extOn = true; p.extLevel = 0.18; p.keyTrack = 1.0 / 3.0;  // truque do feedback
        std::vector<Event> ev;
        const int riff[] = {36, 36, 39, 36, 41, 36, 34, 39, 36, 36, 39, 43, 41, 39, 36, 34};
        for (int i = 0; i < 16; ++i) {
            ev.push_back(on(i * 0.24, riff[i], i % 4 == 0 ? 1.0 : 0.75));
            ev.push_back(off(i * 0.24 + 0.20, riff[i]));
        }
        std::printf("Baixo funk\n");
        save("01-baixo-funk.wav", render(p, 4.4, ev));
    }

    {   // 2. Lead com glide (espirito Lucky Man): 3 serras quase em unisono.
        Params p;
        p.wave = {{(int)Waveform::Saw, (int)Waveform::Saw, (int)Waveform::Triangle}};
        p.rangeSemis = {{0, 0, -48}};            // osc3 em LO = "LFO" do original
        p.detuneCents = {{0, 5, 236}};           // osc3 livre em LO ~5,5 Hz
        p.oscLevel = {{0.75, 0.75, 0.0}};
        p.osc3Keyboard = false; p.oscModOn = true; p.modMix = 0.0;
        p.cutoffHz = 1900; p.resonance = 0.32; p.contourOctaves = 2.2;
        p.filterEnv = {0.005, 0.15, 0.5, 0.15};
        p.ampEnv = {0.01, 0.17, 0.85, 0.17};
        p.glideSeconds = 0.055;
        const int line[] = {69, 72, 76, 79, 76, 74, 72, 69};
        std::vector<Event> ev;
        ev.push_back({0.0, [](Engine& e) { e.setModWheel(0.16); }});  // vibrato
        for (int i = 0; i < 8; ++i) {
            ev.push_back(on(0.1 + i * 0.55, line[i]));
            if (i > 0) ev.push_back(off(0.1 + i * 0.55 + 0.02, line[i - 1]));
        }
        ev.push_back(off(4.7, line[7]));
        std::printf("Lead glide\n");
        save("02-lead-glide.wav", render(p, 5.4, ev));
    }

    {   // 3. Varredura de filtro com emphasis alto (o teste do ladder).
        Params p;
        p.wave = {{(int)Waveform::Saw, (int)Waveform::Saw, (int)Waveform::Saw}};
        p.rangeSemis = {{-12, 0, 0}};
        p.detuneCents = {{0, 6, 0}};
        p.oscLevel = {{0.85, 0.5, 0.0}};
        p.resonance = 0.85; p.contourOctaves = 0.0;
        p.filterEnv = {0.005, 0.17, 1.0, 0.17};
        p.ampEnv = {0.005, 0.17, 1.0, 0.13};
        // O cutoff e animado reescrevendo os params via evento nao funciona
        // (render reaplica `params`); entao a varredura vai no envelope:
        p.cutoffHz = 180; p.contourOctaves = 4.0;
        p.filterEnv = {1.6, 0.9, 0.0, 0.17};
        std::vector<Event> ev{on(0.05, 45), off(5.6, 45)};
        std::printf("Varredura de filtro\n");
        save("03-varredura-filtro.wav", render(p, 6.2, ev));
    }

    {   // 4. Detune gordo: 3 osciladores desafinados, acorde menor arpejado.
        Params p;
        p.wave = {{(int)Waveform::Saw, (int)Waveform::Saw, (int)Waveform::PulseWide}};
        p.rangeSemis = {{-12, -12, 0}};
        p.detuneCents = {{0, 11, -8}};
        p.oscLevel = {{0.8, 0.8, 0.45}};
        p.cutoffHz = 1100; p.resonance = 0.35; p.contourOctaves = 2.6;
        p.filterEnv = {0.004, 0.13, 0.35, 0.13};
        p.ampEnv = {0.004, 0.13, 0.85, 0.13};
        p.driftCents = 4.0;
        const int arp[] = {45, 48, 52, 57, 52, 48, 45, 43};
        std::vector<Event> ev;
        for (int i = 0; i < 8; ++i) {
            ev.push_back(on(i * 0.42, arp[i]));
            ev.push_back(off(i * 0.42 + 0.38, arp[i]));
        }
        std::printf("Detune gordo\n");
        save("04-detune-gordo.wav", render(p, 3.9, ev));
    }
    {   // 5. Acordes em Poly: pad com ataque lento.
        Params p;
        p.mode = 1;
        p.wave = {{(int)Waveform::Saw, (int)Waveform::TriSaw, (int)Waveform::Saw}};
        p.rangeSemis = {{-12, 0, 0}};
        p.detuneCents = {{0, 6, 0}};
        p.oscLevel = {{0.55, 0.5, 0.0}};
        p.cutoffHz = 900; p.resonance = 0.3; p.contourOctaves = 1.8;
        p.filterEnv = {0.2, 0.27, 0.45, 0.27};
        p.ampEnv = {0.2, 0.27, 0.85, 0.3};
        p.keyTrack = 1.0 / 3.0;
        const int chords[3][4] = {{45, 52, 57, 60}, {41, 48, 53, 57}, {43, 50, 55, 59}};
        std::vector<Event> ev;
        for (int c = 0; c < 3; ++c) {
            for (int n : chords[c]) {
                ev.push_back(on(0.1 + c * 1.9, n, 0.85));
                ev.push_back(off(0.1 + c * 1.9 + 1.75, n));
            }
        }
        std::printf("Acordes poly\n");
        save("05-acordes-poly.wav", render(p, 6.4, ev));
    }

    {   // 6. Lead em Unison: 4 vozes desafinadas, glide.
        Params p;
        p.mode = 2; p.unisonDetuneCents = 16.0;
        p.wave = {{(int)Waveform::Saw, (int)Waveform::Saw, (int)Waveform::Square}};
        p.rangeSemis = {{0, 0, -12}};
        p.detuneCents = {{0, 5, 0}};
        p.oscLevel = {{0.7, 0.6, 0.35}};
        p.cutoffHz = 2100; p.resonance = 0.3; p.contourOctaves = 2.0;
        p.filterEnv = {0.005, 0.15, 0.5, 0.15};
        p.ampEnv = {0.008, 0.17, 0.88, 0.17};
        p.glideSeconds = 0.05;
        const int line[] = {57, 60, 64, 69, 64, 62, 60, 57};
        std::vector<Event> ev;
        for (int i = 0; i < 8; ++i) {
            ev.push_back(on(0.1 + i * 0.55, line[i]));
            if (i > 0) ev.push_back(off(0.1 + i * 0.55 + 0.02, line[i - 1]));
        }
        ev.push_back(off(4.7, line[7]));
        std::printf("Lead unison\n");
        save("06-lead-unison.wav", render(p, 5.4, ev));
    }
    return 0;
}
