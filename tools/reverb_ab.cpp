// Demos A/B do reverb de mola: mesma frase, mix baixo/medio/alto.
// Uso: reverb_ab <pasta> <prefixo>   (ex.: demos/reverb-ab atual)
// Sem normalizacao por arquivo: ganho fixo, comparacao honesta de nivel.
#include "Engine.h"
#include <cstdio>
#include <string>
#include <vector>

using namespace mrm;
namespace {
constexpr int kSr = 48000;

bool writeWav(const std::string& path, const std::vector<float>& s) {
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return false;
    auto put32 = [&](uint32_t v) { std::fwrite(&v, 4, 1, f); };
    auto put16 = [&](uint16_t v) { std::fwrite(&v, 2, 1, f); };
    uint32_t dataBytes = (uint32_t)s.size() * 4;
    std::fwrite("RIFF", 1, 4, f); put32(36 + dataBytes);
    std::fwrite("WAVEfmt ", 1, 8, f); put32(16); put16(1); put16(2);
    put32(kSr); put32(kSr * 4); put16(4); put16(16);
    std::fwrite("data", 1, 4, f); put32(dataBytes);
    for (float v : s) {
        int16_t q = (int16_t)std::lround(clampd(v, -1.0, 1.0) * 32767.0);
        put16((uint16_t)q); put16((uint16_t)q);
    }
    std::fclose(f);
    return true;
}

std::vector<float> render(double mix) {
    Params p;
    p.driftCents = 0.0;
    p.reverbMix = mix;
    p.wave = {{(int)Waveform::Saw, (int)Waveform::Saw, (int)Waveform::Triangle}};
    p.rangeSemis = {{0, 0, 0}};
    p.detuneCents = {{0, 5, 0}};
    p.oscLevel = {{0.75, 0.6, 0.0}};
    p.cutoffHz = 2400; p.resonance = 0.3; p.contourOctaves = 2.0;
    p.filterEnv = {0.004, 0.18, 0.45, 0.18};
    p.ampEnv = {0.005, 0.16, 0.8, 0.12};
    p.glideSeconds = 0.03;
    Engine e; e.prepare(kSr); e.setParams(p);
    // Frase: arpejo staccato (drip) + notas longas (cauda) + acorde final.
    struct Ev { double t; int note; bool on; };
    std::vector<Ev> ev;
    const int arp[] = {57, 64, 69, 76, 69, 64};
    for (int i = 0; i < 6; ++i) {
        ev.push_back({0.1 + i * 0.32, arp[i], true});
        ev.push_back({0.1 + i * 0.32 + 0.22, arp[i], false});
    }
    ev.push_back({2.2, 69, true});  ev.push_back({3.4, 69, false});
    ev.push_back({3.6, 76, true});  ev.push_back({4.4, 76, false});
    ev.push_back({4.6, 57, true});  ev.push_back({5.6, 57, false});
    const double secs = 10.0;
    std::vector<float> out((size_t)(secs * kSr));
    size_t next = 0;
    for (size_t i = 0; i < out.size(); ++i) {
        double t = (double)i / kSr;
        while (next < ev.size() && ev[next].t <= t) {
            if (ev[next].on) e.noteOn(ev[next].note, 0.9);
            else e.noteOff(ev[next].note);
            ++next;
        }
        out[i] = (float)e.processSample();
    }
    return out;
}
}  // namespace

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : ".";
    std::string prefix = argc > 2 ? argv[2] : "reverb";
    const struct { double mix; const char* tag; } mixes[] = {
        {0.0, "seco"}, {0.3, "mix30"}, {0.6, "mix60"}, {0.9, "mix90"}};
    for (auto m : mixes) {
        auto audio = render(m.mix);
        double peak = 0.0, ss = 0.0;
        for (float v : audio) {
            peak = std::max(peak, (double)std::abs(v));
            ss += (double)v * v;
        }
        // Cauda apos a ultima nota (5,6 s): RMS 6-7 s e 8-9 s.
        auto rmsWin = [&](double a, double b) {
            double s2 = 0.0; size_t n = 0;
            for (size_t i = (size_t)(a * kSr); i < (size_t)(b * kSr); ++i) {
                s2 += (double)audio[i] * audio[i]; ++n;
            }
            return std::sqrt(s2 / (double)n);
        };
        std::string path = dir + "/" + prefix + "-" + m.tag + ".wav";
        std::printf("%s: %s pico=%.3f rms=%.4f cauda6-7s=%.5f cauda8-9s=%.5f\n",
                    path.c_str(), writeWav(path, audio) ? "ok" : "FALHOU",
                    peak, std::sqrt(ss / (double)audio.size()),
                    rmsWin(6.0, 7.0), rmsWin(8.0, 9.0));
    }
    return 0;
}
