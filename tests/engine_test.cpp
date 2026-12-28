// Testes do motor DSP (sem JUCE): estabilidade, nivel, afinação, filtro.
#include "Engine.h"
#include <cstdio>
#include <vector>

using namespace mrm;

namespace {
int failures = 0;
void check(bool ok, const char* name, double value) {
    std::printf("%s %-42s %.4f\n", ok ? "ok  " : "FALHA", name, value);
    if (!ok) ++failures;
}

std::vector<float> play(Params p, int note, double seconds, double noteOffAt = -1.0) {
    Engine e;
    e.prepare(48000.0);
    e.setParams(p);
    e.noteOn(note, 0.95);
    int total = (int)(seconds * 48000);
    std::vector<float> out((size_t)total);
    for (int i = 0; i < total; ++i) {
        if (noteOffAt > 0 && i == (int)(noteOffAt * 48000)) e.noteOff(note);
        out[(size_t)i] = (float)e.processSample();
    }
    return out;
}

double rms(const std::vector<float>& v, size_t from, size_t to) {
    double acc = 0.0;
    for (size_t i = from; i < to && i < v.size(); ++i) acc += (double)v[i] * v[i];
    return std::sqrt(acc / (double)(to - from));
}
double peak(const std::vector<float>& v) {
    double p = 0.0;
    for (float s : v) p = std::max(p, (double)std::abs(s));
    return p;
}
bool allFinite(const std::vector<float>& v) {
    for (float s : v) if (!std::isfinite(s)) return false;
    return true;
}
// Frequencia media por cruzamentos ascendentes numa janela [from,to) em s.
double measureHz(const std::vector<float>& v, double from, double to) {
    size_t a = (size_t)(from * 48000), b = std::min(v.size(), (size_t)(to * 48000));
    int crossings = 0;
    for (size_t i = std::max<size_t>(a, 1); i < b; ++i)
        if (v[i - 1] < 0 && v[i] >= 0) ++crossings;
    return crossings / (to - from);
}
// Patch limpo p/ medir pitch: triangular, filtro aberto, sem drift/contour.
Params cleanPatch() {
    Params p;
    p.wave = {{(int)Waveform::Triangle, 0, 0}};
    p.rangeSemis = {{0, 0, 0}};
    p.oscLevel = {{0.9, 0.0, 0.0}};
    p.cutoffHz = 6000; p.resonance = 0.0; p.contourOctaves = 0.0;
    p.keyTrack = 0.0; p.driftCents = 0.0;
    p.ampEnv = {0.003, 0.1, 1.0, 0.015};
    p.filterEnv = {0.003, 0.1, 1.0, 0.015};
    return p;
}
}  // namespace

int main() {
    {   // Nota sustentada: finita, com nivel, sem estourar.
        Params p;
        auto audio = play(p, 45, 1.5);
        check(allFinite(audio), "saida finita (sem NaN/inf)", 0);
        check(peak(audio) < 1.2, "pico < 1.2", peak(audio));
        double r = rms(audio, 24000, 72000);
        check(r > 0.05 && r < 0.8, "RMS sustentado entre 0.05 e 0.8", r);
    }
    {   // Afinacao: triangular filtrada em La2 (110 Hz), conta cruzamentos.
        Params p;
        p.wave = {{(int)Waveform::Triangle, 0, 0}};
        p.rangeSemis = {{0, 0, 0}};
        p.oscLevel = {{0.9, 0.0, 0.0}};
        p.cutoffHz = 600; p.resonance = 0.0; p.contourOctaves = 0.0;
        p.driftCents = 0.0; p.ampEnv = {0.005, 0.2, 1.0, 0.2};
        auto audio = play(p, 45, 1.2);  // La2 = 110 Hz
        int crossings = 0;
        for (size_t i = 9601; i < audio.size(); ++i)
            if (audio[i - 1] < 0 && audio[i] >= 0) ++crossings;
        double hz = crossings / 1.0;  // janela de 1 s (0.2..1.2)
        check(std::abs(hz - 110.0) < 3.0, "afinacao La2 ~110 Hz", hz);
    }
    {   // Filtro fechado abafa; aberto deixa passar (mesma nota aguda).
        Params closed, open;
        for (auto* p : {&closed, &open}) {
            p->wave = {{(int)Waveform::Saw, 0, 0}};
            p->rangeSemis = {{0, 0, 0}};
            p->oscLevel = {{0.9, 0.0, 0.0}};
            p->resonance = 0.1; p->contourOctaves = 0.0; p->driftCents = 0.0;
            p->ampEnv = {0.005, 0.2, 1.0, 0.2};
        }
        closed.cutoffHz = 150;
        open.cutoffHz = 12000;
        double rc = rms(play(closed, 72, 1.0), 24000, 48000);
        double ro = rms(play(open, 72, 1.0), 24000, 48000);
        check(ro > rc * 2.5, "filtro aberto >> fechado (RMS)", ro / std::max(rc, 1e-9));
    }
    {   // Emphasis alto nao explode nem some.
        Params p;
        p.resonance = 1.0; p.cutoffHz = 900; p.contourOctaves = 3.0;
        auto audio = play(p, 50, 2.0);
        check(allFinite(audio) && peak(audio) < 1.2, "emphasis maximo estavel", peak(audio));
        check(rms(audio, 48000, 96000) > 0.02, "emphasis maximo audivel", rms(audio, 48000, 96000));
    }
    {   // Release: depois do note-off o som morre.
        Params p;
        p.ampEnv = {0.003, 0.3, 0.9, 0.25};
        auto audio = play(p, 45, 2.0, 0.5);
        double tail = rms(audio, 72000, 96000);
        check(tail < 0.005, "release silencia", tail);
    }
    {   // Glide: nao quebra e chega perto do alvo (RMS sustentado ok).
        Params p;
        p.glideSeconds = 0.3;
        Engine e; e.prepare(48000.0); e.setParams(p);
        e.noteOn(57, 0.9);
        std::vector<float> audio(96000);
        for (int i = 0; i < 96000; ++i) {
            if (i == 24000) e.noteOn(45, 0.9);  // mais grave assume, com glide
            audio[(size_t)i] = (float)e.processSample();
        }
        check(allFinite(audio) && peak(audio) < 1.2, "glide estavel", peak(audio));
    }
    {   // Poly: acorde de 4 notas, 4 vozes ativas, nivel maior que 1 nota.
        Params p; p.mode = 1;
        Engine e; e.prepare(48000.0); e.setParams(p);
        for (int n : {45, 48, 52, 57}) e.noteOn(n, 0.9);
        std::vector<float> audio(48000);
        for (auto& s2 : audio) s2 = (float)e.processSample();
        check(e.activeVoiceCount() == 4, "poly: 4 vozes no acorde", e.activeVoiceCount());
        check(allFinite(audio) && peak(audio) < 1.2, "poly: acorde estavel", peak(audio));
        double chordRms = rms(audio, 24000, 48000);
        check(chordRms > 0.08, "poly: acorde audivel (RMS)", chordRms);
        for (int n : {45, 48, 52}) e.noteOff(n);
        for (int i = 0; i < 48000; ++i) e.processSample();
        check(e.activeVoiceCount() == 1, "poly: sobra 1 voz apos soltar 3", e.activeVoiceCount());
    }
    {   // Unison: 4 vozes na mesma nota, mais encorpado que mono.
        Params mono, uni; uni.mode = 2; uni.unisonDetuneCents = 16.0;
        auto aMono = play(mono, 50, 1.0);
        Engine e; e.prepare(48000.0); e.setParams(uni); e.noteOn(50, 0.95);
        std::vector<float> aUni(48000);
        for (auto& s2 : aUni) s2 = (float)e.processSample();
        check(e.activeVoiceCount() == 4, "unison: 4 vozes", e.activeVoiceCount());
        check(allFinite(aUni) && peak(aUni) < 1.2, "unison: estavel", peak(aUni));
        check(rms(aUni, 24000, 48000) > rms(aMono, 24000, 48000) * 0.9,
              "unison: RMS >= mono", rms(aUni, 24000, 48000) / rms(aMono, 24000, 48000));
    }

    {   // P0: auto-oscilacao do filtro (sem entrada) no topo do Emphasis.
        auto selfOsc = [](double emphasis) {
            Params p = cleanPatch();
            p.oscLevel = {{0.0, 0.0, 0.0}};
            p.cutoffHz = 1000; p.resonance = emphasis;
            return play(p, 60, 2.0);
        };
        auto full = selfOsc(1.0);
        double rFull = rms(full, 48000, 96000);
        check(allFinite(full) && peak(full) < 1.2, "auto-osc: estavel, sem NaN", peak(full));
        check(rFull > 0.05, "auto-osc: audivel sem entrada (emph=1)", rFull);
        double hz = measureHz(full, 1.0, 2.0);
        check(std::abs(hz - 1000.0) < 180.0, "auto-osc: canta no cutoff ~1000 Hz", hz);
        check(rms(selfOsc(0.85), 48000, 96000) > 0.03,
              "auto-osc: ja canta em emphasis 0.85", rms(selfOsc(0.85), 48000, 96000));
        check(rms(selfOsc(0.65), 48000, 96000) < 0.01,
              "auto-osc: nao canta em emphasis 0.65", rms(selfOsc(0.65), 48000, 96000));
    }
    {   // P0: perda de graves com ressonancia (sem compensacao).
        auto bassRms = [](double emphasis) {
            Params p = cleanPatch();
            p.wave = {{(int)Waveform::Saw, 0, 0}};
            p.cutoffHz = 4000; p.resonance = emphasis;
            return rms(play(p, 36, 1.0), 24000, 48000);
        };
        double ratio = bassRms(0.9) / bassRms(0.0);
        check(ratio < 0.7, "graves caem com emphasis (razao RMS)", ratio);
    }
    {   // P0: mod wheel em 0 = sem modulacao; no maximo, desvio enorme.
        auto modPatch = []() {
            Params p = cleanPatch();
            p.oscModOn = true; p.modMix = 0.0;      // fonte = osc 3
            p.osc3Keyboard = false;                  // osc3 vira LFO
            p.wave[2] = (int)Waveform::Square;
            p.rangeSemis[2] = -48.0;                 // LO
            p.detuneCents[2] = -455.0;               // ~0,5 Hz
            p.oscLevel[2] = 0.0;
            return p;
        };
        auto renderMod = [&](double wheel) {
            Engine e; e.prepare(48000.0); e.setParams(modPatch());
            e.setModWheel(wheel); e.noteOn(45, 0.9);  // La2 = 110 Hz
            std::vector<float> a(48000 * 4);
            for (auto& s2 : a) s2 = (float)e.processSample();
            return a;
        };
        double hz0 = measureHz(renderMod(0.0), 0.5, 4.0);
        check(std::abs(hz0 - 110.0) < 4.0, "mod wheel 0: sem modulacao (110 Hz)", hz0);
        // Quadrada lenta: variacao total ~18 st (service manual 5.37:
        // 13-23 st pico a pico), ou seja +-9 st em torno de 110 Hz:
        // estados ~185 e ~65 Hz, media ~125 Hz.
        double hz1 = measureHz(renderMod(1.0), 0.5, 4.0);
        check(hz1 > 112.0 && hz1 < 145.0,
              "mod wheel max: ~18 st pico a pico (Hz medio)", hz1);
        // MODULATION MIX todo p/ noise tambem modula (e wheel 0 nao).
        Params pn = modPatch(); pn.modMix = 1.0;
        auto renderNoise = [&](double wheel) {
            Engine e; e.prepare(48000.0); e.setParams(pn);
            e.setModWheel(wheel); e.noteOn(45, 0.9);
            std::vector<float> a(48000);
            for (auto& s2 : a) s2 = (float)e.processSample();
            return a;
        };
        auto n0 = renderNoise(0.0), n1 = renderNoise(1.0);
        double maxDiff = 0.0;
        for (size_t i = 0; i < n0.size(); ++i)
            maxDiff = std::max(maxDiff, (double)std::abs(n0[i] - n1[i]));
        check(maxDiff > 0.05, "mod mix=noise modula com wheel no maximo", maxDiff);
    }
    {   // P0: prioridade da nota mais grave (mono).
        Params p = cleanPatch();
        Engine e; e.prepare(48000.0); e.setParams(p);
        e.noteOn(45, 0.9);                       // 110 Hz
        std::vector<float> a(48000 * 2);
        for (int i = 0; i < 96000; ++i) {
            if (i == 24000) e.noteOn(57, 0.9);   // aguda: ignorada
            if (i == 48000) e.noteOff(45);       // solta a grave: 57 assume
            a[(size_t)i] = (float)e.processSample();
        }
        double hzHeld = measureHz(a, 0.6, 0.95);
        double hzAfter = measureHz(a, 1.2, 1.9);
        check(std::abs(hzHeld - 110.0) < 4.0, "low-note priority: grave segura", hzHeld);
        check(std::abs(hzAfter - 220.0) < 6.0, "low-note priority: aguda assume ao soltar", hzAfter);
    }
    {   // P0: pitch bend +-7 semitons.
        auto bendHz = [](double semis) {
            Engine e; e.prepare(48000.0); e.setParams(cleanPatch());
            e.setPitchBend(semis); e.noteOn(45, 0.9);
            std::vector<float> a(48000);
            for (auto& s2 : a) s2 = (float)e.processSample();
            return measureHz(a, 0.3, 1.0);
        };
        check(std::abs(bendHz(7.0) - 164.8) < 5.0, "pitch bend +7 st ~164.8 Hz", bendHz(7.0));
        check(std::abs(bendHz(-7.0) - 73.4) < 3.0, "pitch bend -7 st ~73.4 Hz", bendHz(-7.0));
    }
    {   // P0: osc3 control off expande FREQUENCY p/ +-3 oitavas e sai do teclado.
        auto osc3Hz = [](double detuneCents, int note, double secs) {
            Params p = cleanPatch();
            p.oscLevel = {{0.0, 0.0, 0.9}};
            p.wave[2] = (int)Waveform::Triangle;
            p.rangeSemis[2] = 0.0;               // 8'
            p.osc3Keyboard = false;
            p.detuneCents[2] = detuneCents;
            auto a = play(p, note, secs);
            return measureHz(a, secs * 0.4, secs);
        };
        double lo = osc3Hz(-700.0, 60, 2.0);     // 43,65/8 = 5,46 Hz
        double hi = osc3Hz(700.0, 60, 1.0);      // 43,65*8 = 349 Hz
        double centerOtherNote = osc3Hz(0.0, 72, 1.0);
        check(std::abs(lo - 5.46) < 1.0, "osc3 control off: minimo ~5,5 Hz", lo);
        check(std::abs(hi - 349.0) < 12.0, "osc3 control off: maximo ~349 Hz", hi);
        check(hi / lo > 55.0, "osc3 control off: curso ~64x (6 oitavas)", hi / lo);
        check(std::abs(centerOtherNote - 43.65) < 2.0,
              "osc3 control off: ignora o teclado (43,65 Hz)", centerOtherNote);
        // LO livre no centro ~2,73 Hz (ATMD mede ~2,7; minimo 0,34 Hz =
        // cliques de ~2,9 s, dentro dos 2-5 s do service manual 5.36).
        double loCenter = kOsc3FreeBaseHz / 16.0;
        check(std::abs(loCenter - 2.73) < 0.1, "osc3 LO livre centro ~2,73 Hz", loCenter);
    }
    {   // P1: envelopes RC - attack mira 1,86x, decay/release sao tau.
        Envelope env; env.prepare(48000.0);
        env.setParams({0.1, 0.2, 0.0, 0.015});
        env.noteOn();
        double at77ms = 0.0;
        for (int i = 0; i < (int)(0.0771 * 48000); ++i) at77ms = env.process();
        check(at77ms > 0.97, "attack: pico em ~0,77x o knob (mira 1,86x)", at77ms);
        double afterDecayTau = 0.0;
        for (int i = 0; i < (int)(0.2 * 48000); ++i) afterDecayTau = env.process();
        check(std::abs(afterDecayTau - 0.368) < 0.03, "decay: tau = knob (36,8% em 1 tau)", afterDecayTau);
        Envelope rel; rel.prepare(48000.0);
        rel.setParams({0.001, 0.1, 1.0, 0.015});  // release rapido ~15 ms
        rel.noteOn();
        for (int i = 0; i < 4800; ++i) rel.process();
        rel.noteOff();
        double at15 = 0.0, at45 = 0.0;
        for (int i = 0; i < (int)(0.015 * 48000); ++i) at15 = rel.process();
        for (int i = 0; i < (int)(0.030 * 48000); ++i) at45 = rel.process();
        check(std::abs(at15 - 0.368) < 0.03, "release DECAY off: tau ~15 ms", at15);
        check(at45 < 0.07, "release DECAY off: ~5% em 45 ms", at45);
    }
    {   // P1: glide no dominio log (tau igual em pitch p/ qualquer intervalo).
        Params p = cleanPatch();
        p.glideSeconds = 0.2;
        Engine e; e.prepare(48000.0); e.setParams(p);
        e.noteOn(69, 0.9);                        // 440 Hz
        std::vector<float> a(48000 * 2);
        for (int i = 0; i < 96000; ++i) {
            if (i == 24000) e.noteOn(45, 0.9);    // desce 2 oitavas c/ glide
            a[(size_t)i] = (float)e.processSample();
        }
        // Em t=tau apos a troca, o pitch andou 63,2% do caminho em log:
        // 440 * 2^(-24*0,632/12) ~ 183 Hz. Janela curta em torno de 0,7 s.
        double hz = measureHz(a, 0.66, 0.74);
        check(hz > 150.0 && hz < 220.0, "glide log: ~183 Hz em 1 tau (2 oitavas)", hz);
        double hzEnd = measureHz(a, 1.6, 2.0);
        check(std::abs(hzEnd - 110.0) < 4.0, "glide log: chega nos 110 Hz", hzEnd);
    }
    {   // P1: reverse saw no osc3; pulsos 29%/15%.
        Oscillator o1, o3;
        o1.phase = o3.phase = 0.25;
        double triSaw = o1.process(480.0, 48000.0, (int)Waveform::TriSaw, 0);
        double revSaw = o3.process(480.0, 48000.0, (int)Waveform::TriSaw, 2);
        check(std::abs(revSaw - 0.5) < 0.02, "osc3 posicao 2 = reverse saw (+0,5)", revSaw);
        check(triSaw < -0.2, "osc1 posicao 2 = tri/saw (negativo)", triSaw);
        auto duty = [](int wave) {
            Oscillator o; o.phase = 0.0;
            int pos = 0, n = 48000;  // 48 Hz: 1000 amostras/ciclo, 48 ciclos
            for (int i = 0; i < n; ++i)
                if (o.process(48.0, 48000.0, wave, 0) > 0.0) ++pos;
            return (double)pos / n;
        };
        check(std::abs(duty((int)Waveform::PulseWide) - 0.29) < 0.02,
              "pulso largo ~29%", duty((int)Waveform::PulseWide));
        check(std::abs(duty((int)Waveform::PulseNarrow) - 0.15) < 0.02,
              "pulso estreito ~15%", duty((int)Waveform::PulseNarrow));
    }
    {   // P1: fases free-running (sem reset ao redisparar).
        Params p = cleanPatch();
        auto first = play(p, 45, 0.1);
        Engine e; e.prepare(48000.0); e.setParams(p);
        e.noteOn(45, 0.9);
        for (int i = 0; i < (int)(0.37 * 48000); ++i) e.processSample();
        e.noteOff(45);
        for (int i = 0; i < (int)(0.2 * 48000); ++i) e.processSample();
        e.noteOn(45, 0.9);
        double maxDiff = 0.0;
        for (size_t i = 0; i < first.size(); ++i)
            maxDiff = std::max(maxDiff, (double)std::abs((float)e.processSample() - first[i]));
        check(maxDiff > 0.1, "sem reset de fase no retrigger", maxDiff);
    }
    {   // P2: saturacao emergente do mixer + feedback external input estavel.
        auto levelRms = [](int nOsc) {
            Params p = cleanPatch();
            p.wave = {{(int)Waveform::Saw, (int)Waveform::Saw, (int)Waveform::Saw}};
            p.oscLevel = {{1.0, nOsc > 1 ? 1.0 : 0.0, nOsc > 2 ? 1.0 : 0.0}};
            p.cutoffHz = 12000;
            return rms(play(p, 45, 1.0), 24000, 48000);
        };
        double ratio = levelRms(3) / levelRms(1);
        check(ratio > 1.2 && ratio < 2.4,
              "mixer: 3 osc em 10/10 comprimem (nao 3x RMS)", ratio);
        Params p;
        p.extOn = true; p.extLevel = 1.0; p.resonance = 0.5; p.cutoffHz = 800;
        auto fb = play(p, 45, 3.0);
        check(allFinite(fb) && peak(fb) < 1.2, "feedback ext no maximo: estavel", peak(fb));
        check(rms(fb, 96000, 144000) > 0.03, "feedback ext no maximo: audivel", rms(fb, 96000, 144000));
    }
    {   // P1: range LO profundo (-48 st): La4 -> 27,5 Hz.
        Params p = cleanPatch();
        p.rangeSemis = {{-48.0, 0, 0}};
        auto a = play(p, 69, 1.5);
        double hz = measureHz(a, 0.5, 1.5);
        check(std::abs(hz - 27.5) < 1.5, "range LO = -48 st (27,5 Hz)", hz);
    }
    {   // Ciclo 2: entrada externa real pelo mixer/filtro, gated pela nota.
        auto extPatch = []() {
            Params p = cleanPatch();
            p.oscLevel = {{0.0, 0.0, 0.0}};   // so a fonte externa soa
            p.cutoffHz = 8000;
            p.extOn = true; p.extLevel = 0.5;
            return p;
        };
        auto renderExt = [&](Params p, bool noteHeld, double extAmp) {
            Engine e; e.prepare(48000.0); e.setParams(p);
            if (noteHeld) e.noteOn(45, 0.9);
            std::vector<float> a(48000);
            for (int i = 0; i < 48000; ++i) {
                double ext = extAmp * std::sin(2.0 * kPi * 220.0 * i / 48000.0);
                a[(size_t)i] = (float)e.processSample(ext);
            }
            return a;
        };
        auto withExt = renderExt(extPatch(), true, 0.7);
        check(allFinite(withExt) && peak(withExt) < 1.2,
              "ext input: estavel, sem NaN", peak(withExt));
        check(rms(withExt, 24000, 48000) > 0.05,
              "ext input: sinal externo audivel c/ nota segurada",
              rms(withExt, 24000, 48000));
        double hzExt = measureHz(withExt, 0.5, 1.0);
        check(std::abs(hzExt - 220.0) < 8.0, "ext input: pitch do sinal (220 Hz)", hzExt);
        // Sem tecla, o loudness contour fecha: externo nao soa sozinho.
        auto gated = renderExt(extPatch(), false, 0.7);
        check(rms(gated, 24000, 48000) < 0.005,
              "ext input: gated sem nota (VCA fechado)", rms(gated, 24000, 48000));
        // Switch do mixer desligado: externo nao entra no audio.
        Params off = extPatch(); off.extOn = false;
        auto switchedOff = renderExt(off, true, 0.7);
        check(rms(switchedOff, 24000, 48000) < 0.005,
              "ext input: switch off nao entra no mixer",
              rms(switchedOff, 24000, 48000));
        // Volume do external input controla o nivel que entra.
        Params quiet = extPatch(); quiet.extLevel = 0.1;
        double rQuiet = rms(renderExt(quiet, true, 0.7), 24000, 48000);
        double rLoud = rms(withExt, 24000, 48000);
        check(rLoud > rQuiet * 2.0, "ext input: volume controla nivel (razao)",
              rLoud / std::max(rQuiet, 1e-9));
        // Sinal externo presente substitui o feedback (nao soma os dois):
        // com oscilador ligado e ext forte, continua estavel e finito.
        Params both = extPatch();
        both.oscLevel = {{0.8, 0.0, 0.0}};
        auto mixed = renderExt(both, true, 0.9);
        check(allFinite(mixed) && peak(mixed) < 1.2,
              "ext input + osc: estavel (feedback desplugado)", peak(mixed));
    }
    {   // Ciclo 2: OVERLOAD pelo drive do external input, nao pela saida.
        auto overloadAfter = [](Params p, double extAmp, bool noteHeld) {
            Engine e; e.prepare(48000.0); e.setParams(p);
            if (noteHeld) e.noteOn(45, 0.9);
            for (int i = 0; i < 48000; ++i) {
                double ext = extAmp * std::sin(2.0 * kPi * 220.0 * i / 48000.0);
                e.processSample(ext);
            }
            return e.overloadLevel();
        };
        Params p = cleanPatch();
        p.oscLevel = {{0.0, 0.0, 0.0}};
        p.extOn = true; p.extLevel = 0.5;
        double lampOn = overloadAfter(p, 0.7, true);
        check(lampOn >= 1.0, "overload: acende c/ drive externo forte", lampOn);
        Params low = p; low.extLevel = 0.1;
        double lampOff = overloadAfter(low, 0.7, true);
        check(lampOff < 1.0, "overload: apagada c/ volume externo baixo", lampOff);
        // Lampada responde mesmo com o switch do mixer desligado (tomada
        // antes do switch, service manual 2.2.8/2.2.9).
        Params swOff = p; swOff.extOn = false;
        double lampSwOff = overloadAfter(swOff, 0.7, true);
        check(lampSwOff >= 1.0, "overload: responde c/ switch desligado", lampSwOff);
        // Saida alta sem caminho externo nao acende (era o defeito antigo).
        Params loud = cleanPatch();
        loud.oscLevel = {{1.0, 1.0, 1.0}};
        loud.extOn = false; loud.extLevel = 0.0;
        double lampLoudOut = overloadAfter(loud, 0.0, true);
        check(lampLoudOut < 0.1, "overload: saida alta sozinha nao acende", lampLoudOut);
        // Feedback no maximo (sem sinal externo) acende pelo drive.
        Params fb;
        fb.extOn = true; fb.extLevel = 1.0; fb.resonance = 0.5; fb.cutoffHz = 800;
        double lampFb = overloadAfter(fb, 0.0, true);
        check(lampFb >= 1.0, "overload: feedback forte acende", lampFb);
    }
    {   // Ciclo 2: contour maximo ~6,3 oitavas (service manual 5.17:
        // 440 Hz -> ~35 kHz com AMOUNT OF CONTOUR no maximo).
        check(std::abs(std::log2(35000.0 / 440.0) - 6.3) < 0.05,
              "contour max: 440->35k = ~6,3 oitavas", std::log2(35000.0 / 440.0));
        Params p = cleanPatch();
        p.oscLevel = {{0.0, 0.0, 0.0}};
        p.cutoffHz = 440; p.resonance = 1.0; p.contourOctaves = 6.3;
        p.filterEnv = {0.003, 0.5, 1.0, 0.1};  // sustenta no pico do contour
        auto a = play(p, 60, 1.5);
        check(allFinite(a) && peak(a) < 1.2,
              "contour 6,3 oitavas: auto-osc estavel no topo", peak(a));
    }
    {   // Ciclo 3: A-440 no caminho de saida (POWER/MAIN OUTPUT/volumes).
        auto renderIdle = [](Params p, double secs) {
            Engine e; e.prepare(48000.0); e.setParams(p);
            std::vector<float> a((size_t)(secs * 48000));
            for (auto& s2 : a) s2 = (float)e.processSample();
            return a;
        };
        Params tone; tone.a440On = true; tone.volume = 1.0;
        Params powerOff = tone; powerOff.powerOn = false;
        check(peak(renderIdle(powerOff, 1.0)) < 1e-6,
              "a440: POWER off = silencio c/ A-440 on",
              peak(renderIdle(powerOff, 1.0)));
        Params mainOff = tone; mainOff.mainOn = false;
        check(peak(renderIdle(mainOff, 1.0)) < 1e-6,
              "a440: MAIN OUTPUT off = silencio", peak(renderIdle(mainOff, 1.0)));
        Params volZero = tone; volZero.volume = 0.0;
        check(peak(renderIdle(volZero, 1.0)) < 1e-6,
              "a440: volume principal 0 = silencio", peak(renderIdle(volZero, 1.0)));
        // Ciclo 4: o VOLUME do PHONES nao manda no A-440 (so atenua o
        // jack de fone no original): phones em 0 NAO silencia o tom.
        Params phonesZero = tone; phonesZero.volumePhones = 0.0;
        check(peak(renderIdle(phonesZero, 1.0)) > 0.1,
              "a440: phones 0 nao silencia o tom", peak(renderIdle(phonesZero, 1.0)));
        Params toneOff; toneOff.volume = 1.0;  // a440On = false
        check(peak(renderIdle(toneOff, 1.0)) < 1e-6,
              "a440: switch off = silencio sem nota", peak(renderIdle(toneOff, 1.0)));
        // Volume alto: tom presente, ~440 Hz, pico ~0,15 (kA440Level).
        auto loud = renderIdle(tone, 1.5);
        double hzTone = measureHz(loud, 0.5, 1.5);
        check(std::abs(hzTone - 440.0) < 3.0, "a440: volume alto ~440 Hz", hzTone);
        double rmsLoud = rms(loud, 24000, 72000);
        check(std::abs(rmsLoud - kA440Level / std::sqrt(2.0)) < 0.01,
              "a440: RMS = 0,15/raiz(2) c/ volume no maximo", rmsLoud);
        // No default do principal (0,8) o pico segue 0,12,
        // o nivel da antiga soma fixa; metade do volume = metade do tom.
        Params def; def.a440On = true;
        double rmsDef = rms(renderIdle(def, 1.0), 12000, 48000);
        check(std::abs(rmsDef - 0.12 / std::sqrt(2.0)) < 0.008,
              "a440: defaults = pico 0,12 (nivel legado)", rmsDef);
        Params half = def; half.volume = 0.4;
        double rmsHalf = rms(renderIdle(half, 1.0), 12000, 48000);
        check(std::abs(rmsDef / rmsHalf - 2.0) < 0.1,
              "a440: nivel segue o volume principal (razao)", rmsDef / rmsHalf);
        // Desligar o POWER com o tom soando silencia (rampa ~5 ms).
        Engine e; e.prepare(48000.0); e.setParams(tone);
        for (int i = 0; i < 24000; ++i) e.processSample();
        Params killed = tone; killed.powerOn = false;
        e.setParams(killed);
        std::vector<float> tail(24000);
        for (auto& s2 : tail) s2 = (float)e.processSample();
        check(rms(tail, 4800, 24000) < 1e-4,
              "a440: POWER off no meio silencia o tom", rms(tail, 4800, 24000));
        // POWER off tambem silencia nota segurada (ganho de saida unico).
        Params noteOff = cleanPatch(); noteOff.powerOn = false;
        check(peak(play(noteOff, 45, 1.0)) < 1e-6,
              "saida: POWER off silencia nota segurada",
              peak(play(noteOff, 45, 1.0)));
    }
    {   // Ciclo 4: VOLUME do PHONES nao afeta a saida principal.
        // No original ele atenua so o jack de fone; o plugin renderiza
        // uma saida unica (a principal), entao girar o knob nao pode
        // atenuar nem amplificar o audio -- nem das vozes, nem do
        // A-440, nem da tomada de feedback (que e da saida principal,
        // por isso o patch abaixo liga o feedback). Ate a v0.6 phones
        // 0,4 atenuava metade e phones 1,0 dava +25% (P0 do juiz 3).
        auto maxDiff = [](const std::vector<float>& a,
                          const std::vector<float>& b) {
            double m = 0.0;
            for (size_t i = 0; i < a.size() && i < b.size(); ++i)
                m = std::max(m, (double)std::abs(a[i] - b[i]));
            return m;
        };
        Params base = cleanPatch();              // volume 0,8, phones 0,8
        base.extOn = true; base.extLevel = 0.7;  // feedback pela saida
        auto ref = play(base, 45, 1.0);
        double rBase = rms(ref, 24000, 48000);
        for (double ph : {0.0, 0.4, 1.0}) {
            Params q = base; q.volumePhones = ph;
            auto a = play(q, 45, 1.0);
            char name[64];
            std::snprintf(name, sizeof(name),
                          "phones %.1f: saida identica (max diff)", ph);
            check(maxDiff(ref, a) == 0.0, name, maxDiff(ref, a));
        }
        Params phonesZero = base; phonesZero.volumePhones = 0.0;
        check(peak(play(phonesZero, 45, 1.0)) > 0.05,
              "phones: 0 nao silencia a nota", peak(play(phonesZero, 45, 1.0)));
        Params phonesMax = base; phonesMax.volumePhones = 1.0;
        double rMax = rms(play(phonesMax, 45, 1.0), 24000, 48000);
        check(std::abs(rMax / rBase - 1.0) < 1e-9,
              "phones: 1,0 sem +25% (razao RMS = 1)", rMax / rBase);
        // Girar o knob no meio da nota tambem nao muda amostra nenhuma.
        {
            Engine e1, e2;
            e1.prepare(48000.0); e2.prepare(48000.0);
            e1.setParams(base); e2.setParams(base);
            e1.noteOn(45, 0.95); e2.noteOn(45, 0.95);
            double m = 0.0;
            for (int i = 0; i < 48000; ++i) {
                if (i == 12000) { Params q = base; q.volumePhones = 0.0; e2.setParams(q); }
                if (i == 24000) { Params q = base; q.volumePhones = 1.0; e2.setParams(q); }
                if (i == 36000) { Params q = base; q.volumePhones = 0.4; e2.setParams(q); }
                m = std::max(m, (double)std::abs(e1.processSample()
                                                 - e2.processSample()));
            }
            check(m == 0.0, "phones: girar no meio da nota = diff 0", m);
        }
        // A-440 identico amostra a amostra em qualquer posicao do phones.
        {
            auto renderIdle = [](Params q) {
                Engine e; e.prepare(48000.0); e.setParams(q);
                std::vector<float> a(48000);
                for (auto& s2 : a) s2 = (float)e.processSample();
                return a;
            };
            Params tone; tone.a440On = true; tone.volume = 1.0;
            auto toneRef = renderIdle(tone);            // phones 0,8
            double m = 0.0;
            for (double ph : {0.0, 0.4, 1.0}) {
                Params q = tone; q.volumePhones = ph;
                m = std::max(m, maxDiff(toneRef, renderIdle(q)));
            }
            check(m == 0.0, "phones: A-440 identico (0/0,4/1,0)", m);
        }
        // Ganho efetivo: defaults = 0,8 (estado antigo no default, ou
        // sem o parametro, carrega sem salto); phones nao entra no
        // ganho em posicao nenhuma; o principal continua mandando.
        Params d;
        check(std::abs(outputGain(d) - 0.8) < 1e-9,
              "phones: ganho nos defaults = 0,8", outputGain(d));
        bool gainInvariant = true;
        for (double ph : {0.0, 0.4, 0.8, 1.0}) {
            Params q = d; q.volumePhones = ph;
            gainInvariant = gainInvariant
                && std::abs(outputGain(q) - 0.8) < 1e-9;
        }
        Params onlyMain = d; onlyMain.volume = 0.4;
        check(gainInvariant && std::abs(outputGain(onlyMain) - 0.4) < 1e-9,
              "phones: fora do ganho; principal manda",
              outputGain(onlyMain));
        // Extras so de automacao: defaults fieis ao original.
        check(d.legato && d.velocityAmount == 0.0
                  && std::abs(d.driftCents - 2.5) < 1e-9
                  && std::abs(d.unisonDetuneCents - 14.0) < 1e-9,
              "extras: defaults fieis (leg/vel/drift/uni)", d.driftCents);
    }

    // ================= v0.7.1: correcoes motor+processor =================
    {   // A: arbitragem das rodas last-writer-wins (estado unico).
        WheelState w;
        w.setPitchFromMidi(16383);
        check(w.pitchBend.load() > 0.999f, "rodas: MIDI pitch max ~+1", w.pitchBend.load());
        w.setModFromMidi(127);
        check(w.modWheel.load() == 1.0f, "rodas: CC1 max = 1", w.modWheel.load());
        w.setPitchFromUi(-0.5f);  // interface escreve por ultimo: manda ela
        check(w.pitchBend.load() == -0.5f, "rodas: UI sobrescreve MIDI", w.pitchBend.load());
        w.setPitchFromMidi(8192);  // controlador de volta ao centro
        check(w.pitchBend.load() == 0.0f, "rodas: MIDI sobrescreve UI", w.pitchBend.load());
        w.reset();                 // CC121
        check(w.pitchBend.load() == 0.0f && w.modWheel.load() == 0.0f,
              "rodas: reset zera pitch e mod", w.modWheel.load());
        // Cenario do bug principal: bend do controlador aplicado bloco a
        // bloco a partir do estado unico NAO e apagado (antes o estado da
        // interface, em 0, era reaplicado por cima a cada bloco).
        Engine e; e.prepare(48000.0); e.setParams(cleanPatch());
        WheelState wheels; wheels.setPitchFromMidi(16383);  // +7 st
        e.noteOn(45, 0.9);  // 110 Hz -> ~164,8 Hz
        std::vector<float> a(48000);
        for (int block = 0; block < 100; ++block) {
            e.setPitchBend(wheels.pitchBend.load() * 7.0);  // como o processor
            e.setModWheel(wheels.modWheel.load());
            for (int i = 0; i < 480; ++i) a[(size_t)(block * 480 + i)] = (float)e.processSample();
        }
        double hz = measureHz(a, 0.3, 1.0);
        check(std::abs(hz - 164.8) < 5.0, "rodas: bend MIDI persiste entre blocos", hz);
        check(e.currentPitchBendSemis() > 6.99, "rodas: bend assentado em +7 st",
              e.currentPitchBendSemis());
    }
    {   // A: suavizacao de bend/mod converge sem degrau (tau ~4 ms).
        Engine e; e.prepare(48000.0); e.setParams(cleanPatch());
        e.setPitchBend(7.0); e.setModWheel(1.0);
        e.processSample();
        check(e.currentPitchBendSemis() < 0.1 && e.currentModWheel() < 0.01,
              "suavizacao: 1a amostra sem degrau", e.currentPitchBendSemis());
        for (int i = 0; i < 960; ++i) e.processSample();  // 20 ms
        check(e.currentPitchBendSemis() > 6.9 && e.currentModWheel() > 0.99,
              "suavizacao: converge em ~20 ms", e.currentPitchBendSemis());
        e.setPitchBend(0.0);  // mola da pitch wheel: volta suave
        e.processSample();
        check(e.currentPitchBendSemis() > 6.9, "suavizacao: retorno sem corte seco",
              e.currentPitchBendSemis());
        for (int i = 0; i < 4800; ++i) e.processSample();  // 100 ms
        check(std::abs(e.currentPitchBendSemis()) < 0.01,
              "suavizacao: retorno assenta no centro", e.currentPitchBendSemis());
    }
    {   // B: CC64 sustain (mono, poly e fallback da pilha).
        Params p = cleanPatch();
        Engine e; e.prepare(48000.0); e.setParams(p);
        e.noteOn(45, 0.9);
        std::vector<float> a(48000 * 2);
        for (int i = 0; i < 96000; ++i) {
            if (i == 12000) e.setSustainPedal(true);
            if (i == 24000) e.noteOff(45);          // pedal segura
            if (i == 60000) e.setSustainPedal(false);  // solta: release
            a[(size_t)i] = (float)e.processSample();
        }
        check(rms(a, 36000, 57600) > 0.05, "CC64 mono: nota segurada pelo pedal",
              rms(a, 36000, 57600));
        check(rms(a, 84000, 96000) < 0.005, "CC64 mono: pedal subindo solta",
              rms(a, 84000, 96000));
        // Fallback: pedal segura a grave solta; ao subir, a aguda assume.
        Engine e2; e2.prepare(48000.0); e2.setParams(p);
        e2.noteOn(45, 0.9); e2.noteOn(57, 0.9);
        std::vector<float> b(48000 * 2);
        for (int i = 0; i < 96000; ++i) {
            if (i == 12000) e2.setSustainPedal(true);
            if (i == 24000) e2.noteOff(45);
            if (i == 60000) e2.setSustainPedal(false);
            b[(size_t)i] = (float)e2.processSample();
        }
        check(std::abs(measureHz(b, 0.6, 1.2) - 110.0) < 4.0,
              "CC64 mono: grave sustentada nao cai p/ aguda", measureHz(b, 0.6, 1.2));
        check(std::abs(measureHz(b, 1.4, 1.95) - 220.0) < 6.0,
              "CC64 mono: aguda assume ao subir o pedal", measureHz(b, 1.4, 1.95));
        // Poly: acorde sustentado pelo pedal.
        Params pp = cleanPatch(); pp.mode = 1;
        Engine e3; e3.prepare(48000.0); e3.setParams(pp);
        e3.noteOn(45, 0.9); e3.noteOn(52, 0.9);
        for (int i = 0; i < 12000; ++i) e3.processSample();
        e3.setSustainPedal(true);
        e3.noteOff(45); e3.noteOff(52);
        std::vector<float> c(48000);
        for (auto& s2 : c) s2 = (float)e3.processSample();
        check(e3.activeVoiceCount() == 2 && rms(c, 24000, 48000) > 0.03,
              "CC64 poly: acorde sustentado", rms(c, 24000, 48000));
        e3.setSustainPedal(false);
        for (int i = 0; i < 48000; ++i) e3.processSample();
        check(e3.activeVoiceCount() == 0, "CC64 poly: solta ao subir o pedal",
              e3.activeVoiceCount());
        // allNotesOff com pedal apertado solta mesmo assim; sem nota presa.
        Engine e4; e4.prepare(48000.0); e4.setParams(p);
        e4.noteOn(45, 0.9);
        for (int i = 0; i < 12000; ++i) e4.processSample();
        e4.setSustainPedal(true); e4.noteOff(45); e4.allNotesOff();
        std::vector<float> d(48000);
        for (auto& s2 : d) s2 = (float)e4.processSample();
        check(rms(d, 24000, 48000) < 0.005, "CC123 c/ pedal: solta tudo",
              rms(d, 24000, 48000));
        e4.setSustainPedal(false); e4.noteOn(45, 0.9);
        std::vector<float> d2(24000);
        for (auto& s2 : d2) s2 = (float)e4.processSample();
        check(rms(d2, 12000, 24000) > 0.05, "CC123 c/ pedal: nota nova soa",
              rms(d2, 12000, 24000));
    }
    {   // B: CC120 corte imediato; CC121 reset de controladores.
        Params p = cleanPatch();
        p.ampEnv = {0.003, 0.3, 0.9, 2.0};  // release longo: cauda seria audivel
        Engine e; e.prepare(48000.0); e.setParams(p);
        e.noteOn(45, 0.95);
        for (int i = 0; i < 24000; ++i) e.processSample();
        e.allSoundOff();
        std::vector<float> a(24000);
        for (auto& s2 : a) s2 = (float)e.processSample();
        check(e.activeVoiceCount() == 0, "CC120: nenhuma voz ativa", e.activeVoiceCount());
        check(rms(a, 240, 24000) < 0.002, "CC120: silencio imediato (sem cauda)",
              rms(a, 240, 24000));
        // CC121: bend/mod zeram e o pedal solta o que segurava.
        Engine e2; e2.prepare(48000.0); e2.setParams(cleanPatch());
        e2.setPitchBend(7.0); e2.setModWheel(1.0);
        e2.noteOn(45, 0.9);
        for (int i = 0; i < 24000; ++i) e2.processSample();
        e2.setSustainPedal(true); e2.noteOff(45);
        e2.resetControllers();
        std::vector<float> b(48000);
        for (auto& s2 : b) s2 = (float)e2.processSample();
        check(std::abs(e2.currentPitchBendSemis()) < 0.01
                  && e2.currentModWheel() < 0.01 && !e2.sustainPedalDown(),
              "CC121: bend/mod/pedal resetados", e2.currentPitchBendSemis());
        check(rms(b, 36000, 48000) < 0.005, "CC121: nota do pedal liberada",
              rms(b, 36000, 48000));
    }
    {   // C: DC blocker e noise consistentes entre sample rates.
        auto renderSr = [](Params p, int note, double sr, double secs) {
            Engine e; e.prepare(sr); e.setParams(p); e.noteOn(note, 0.95);
            std::vector<float> a((size_t)(secs * sr));
            for (auto& s2 : a) s2 = (float)e.processSample();
            return a;
        };
        auto rmsDb = [](const std::vector<float>& v, size_t from) {
            return 10.0 * std::log10(rms(v, from, v.size()) * rms(v, from, v.size()));
        };
        Params tri = cleanPatch(); tri.volume = 1.0;
        double tri48 = rmsDb(renderSr(tri, 36, 48000, 2.0), 24000);  // 65,4 Hz
        double tri96 = rmsDb(renderSr(tri, 36, 96000, 2.0), 48000);
        double tri192 = rmsDb(renderSr(tri, 36, 192000, 2.0), 96000);
        check(std::abs(tri96 - tri48) < 0.5, "DC blocker: 65 Hz 96k vs 48k (dB)",
              tri96 - tri48);
        check(std::abs(tri192 - tri48) < 0.5, "DC blocker: 65 Hz 192k vs 48k (dB)",
              tri192 - tri48);
        for (int pink = 0; pink < 2; ++pink) {
            Params np = cleanPatch();
            np.oscLevel = {{0.0, 0.0, 0.0}};
            np.noiseLevel = 1.0; np.noisePink = pink != 0;
            np.cutoffHz = 20000; np.volume = 1.0;
            double n48 = rmsDb(renderSr(np, 60, 48000, 2.0), 24000);
            double n96 = rmsDb(renderSr(np, 60, 96000, 2.0), 48000);
            double n192 = rmsDb(renderSr(np, 60, 192000, 2.0), 96000);
            char name[64];
            std::snprintf(name, sizeof(name), "noise %s: 96k vs 48k (dB)",
                          pink ? "rosa" : "branco");
            check(std::abs(n96 - n48) < 0.5, name, n96 - n48);
            std::snprintf(name, sizeof(name), "noise %s: 192k vs 48k (dB)",
                          pink ? "rosa" : "branco");
            check(std::abs(n192 - n48) < 0.5, name, n192 - n48);
        }
    }
    {   // C: pico <= 0,99 mesmo com tudo no maximo e feedback.
        Params all; all.oscLevel = {{1.0, 1.0, 1.0}}; all.noiseLevel = 1.0;
        all.extOn = true; all.extLevel = 1.0; all.volume = 1.0;
        all.resonance = 0.9; all.cutoffHz = 2000;
        for (int mode = 0; mode < 3; ++mode) {
            Params q = all; q.mode = mode;
            Engine e; e.prepare(48000.0); e.setParams(q);
            e.noteOn(45, 1.0);
            if (mode == 1) { e.noteOn(52, 1.0); e.noteOn(57, 1.0); e.noteOn(64, 1.0); }
            std::vector<float> a(48000 * 3);
            for (auto& s2 : a) s2 = (float)e.processSample();
            char name[64];
            std::snprintf(name, sizeof(name), "pico <= 0,99 tudo max (modo %d)", mode);
            check(allFinite(a) && peak(a) <= 0.99, name, peak(a));
        }
    }
    {   // C: NaN/Inf na entrada externa nao envenena overload nem a saida.
        Params p = cleanPatch();
        p.oscLevel = {{0.0, 0.0, 0.0}};
        p.cutoffHz = 8000; p.extOn = true; p.extLevel = 0.5;
        Engine e; e.prepare(48000.0); e.setParams(p);
        e.noteOn(45, 0.9);
        bool finite = true;
        const double bad[] = {std::nan(""), HUGE_VAL, -HUGE_VAL};
        for (int i = 0; i < 48000; ++i) {
            double ext = (i % 1000 < 3) ? bad[i % 3]
                       : 0.7 * std::sin(2.0 * kPi * 220.0 * i / 48000.0);
            finite = finite && std::isfinite(e.processSample(ext));
        }
        check(finite && std::isfinite(e.overloadLevel()),
              "NaN/Inf externo: saida e overload finitos", e.overloadLevel());
        check(e.overloadLevel() >= 1.0, "NaN/Inf externo: lampada ainda responde",
              e.overloadLevel());
        for (int i = 0; i < 48000; ++i) e.processSample(0.0);
        check(e.overloadLevel() < 0.1, "NaN/Inf externo: envelope decai normal",
              e.overloadLevel());
    }
    {   // D: sustain suavizado (sem degrau), attack/decay intactos.
        Envelope env; env.prepare(48000.0);
        env.setParams({0.001, 0.05, 0.2, 0.015});
        env.noteOn();
        for (int i = 0; i < 48000; ++i) env.process();  // assenta no sustain
        check(std::abs(env.value() - 0.2) < 0.01, "sustain: assenta no knob", env.value());
        env.setParams({0.001, 0.05, 1.0, 0.015});  // automacao em degrau
        double after1 = env.process();
        check(after1 < 0.25, "sustain: sem degrau instantaneo", after1);
        for (int i = 0; i < 4800; ++i) env.process();  // 100 ms
        check(env.value() > 0.95, "sustain: converge p/ novo knob", env.value());
    }
    {   // E: velocity nova vale em legato (e no fallback da pilha).
        Params p = cleanPatch();
        p.velocityAmount = 1.0; p.legato = true;
        Engine e; e.prepare(48000.0); e.setParams(p);
        e.noteOn(45, 0.2);
        std::vector<float> a(48000);
        for (int i = 0; i < 48000; ++i) {
            if (i == 24000) e.noteOn(41, 1.0);  // mais grave, legato
            a[(size_t)i] = (float)e.processSample();
        }
        double ratio = rms(a, 36000, 48000) / rms(a, 12000, 24000);
        check(ratio > 2.5, "velocity legato: nova velocity vale (razao)", ratio);
        Engine e2; e2.prepare(48000.0); e2.setParams(p);
        e2.noteOn(45, 1.0); e2.noteOn(57, 0.2);  // aguda entra na pilha
        std::vector<float> b(48000);
        for (int i = 0; i < 48000; ++i) {
            if (i == 24000) e2.noteOff(45);  // 57 assume com a velocity dela
            b[(size_t)i] = (float)e2.processSample();
        }
        double ratio2 = rms(b, 36000, 48000) / rms(b, 12000, 24000);
        check(ratio2 < 0.45, "velocity fallback: usa a da nota que assume", ratio2);
    }
    {   // F: troca de modo com nota segurada continua soando, sem prender.
        Params mono = cleanPatch();
        Params poly = mono; poly.mode = 1;
        Params uni = mono; uni.mode = 2;
        Engine e; e.prepare(48000.0); e.setParams(mono);
        e.noteOn(45, 0.9);
        std::vector<float> a(48000 * 2);
        for (int i = 0; i < 96000; ++i) {
            if (i == 24000) e.setParams(poly);   // mono -> poly segurando
            if (i == 60000) e.noteOff(45);
            a[(size_t)i] = (float)e.processSample();
        }
        check(rms(a, 36000, 57600) > 0.05, "modo mono->poly: nota continua",
              rms(a, 36000, 57600));
        check(rms(a, 84000, 96000) < 0.005, "modo mono->poly: solta sem prender",
              rms(a, 84000, 96000));
        Engine e2; e2.prepare(48000.0); e2.setParams(poly);
        e2.noteOn(45, 0.9); e2.noteOn(52, 0.9);
        std::vector<float> b(48000 * 2);
        for (int i = 0; i < 96000; ++i) {
            if (i == 24000) e2.setParams(mono);  // acorde -> mono (mais grave)
            if (i == 60000) { e2.noteOff(45); e2.noteOff(52); }
            b[(size_t)i] = (float)e2.processSample();
        }
        check(rms(b, 36000, 57600) > 0.05
                  && std::abs(measureHz(b, 0.8, 1.2) - 110.0) < 4.0,
              "modo poly->mono: mais grave continua", measureHz(b, 0.8, 1.2));
        check(rms(b, 84000, 96000) < 0.005, "modo poly->mono: solta sem prender",
              rms(b, 84000, 96000));
        Engine e3; e3.prepare(48000.0); e3.setParams(mono);
        e3.noteOn(45, 0.9);
        for (int i = 0; i < 12000; ++i) e3.processSample();
        e3.setParams(uni);
        std::vector<float> c(24000);
        for (auto& s2 : c) s2 = (float)e3.processSample();
        check(e3.activeVoiceCount() == 4 && rms(c, 12000, 24000) > 0.05,
              "modo mono->unison: 4 vozes soando", rms(c, 12000, 24000));
        // Com pedal: nota so sustentada pelo pedal atravessa a troca e
        // continua respondendo ao pedal (nao fica presa).
        Engine e4; e4.prepare(48000.0); e4.setParams(mono);
        e4.noteOn(45, 0.9);
        for (int i = 0; i < 12000; ++i) e4.processSample();
        e4.setSustainPedal(true); e4.noteOff(45);
        e4.setParams(poly);
        std::vector<float> d(48000);
        for (auto& s2 : d) s2 = (float)e4.processSample();
        check(rms(d, 24000, 48000) > 0.05, "modo c/ pedal: nota atravessa a troca",
              rms(d, 24000, 48000));
        e4.setSustainPedal(false);
        std::vector<float> d2(48000);
        for (auto& s2 : d2) s2 = (float)e4.processSample();
        check(rms(d2, 36000, 48000) < 0.005, "modo c/ pedal: pedal solta depois",
              rms(d2, 36000, 48000));
    }

    {   // Noise do mixer audivel (relato: "noise nao funciona"): com
        // switch on + volume alto ele soa; desligado/zerado, silencio.
        // De fabrica vem noiseOn=false E noiseLevel=0 (fiel ao original):
        // os dois precisam ser levantados, e o noise e gated pela nota.
        for (int pink = 0; pink < 2; ++pink) {
            Params p;  // defaults de fabrica, so o noise ligado no maximo
            p.oscLevel = {{0.0, 0.0, 0.0}};
            p.noiseLevel = 1.0; p.noisePink = pink != 0;
            auto a = play(p, 45, 2.0);
            char name[64];
            std::snprintf(name, sizeof(name), "noise %s max c/ defaults: audivel",
                          pink ? "rosa" : "branco");
            check(rms(a, 48000, 96000) > 0.012, name, rms(a, 48000, 96000));
            Params open = p; open.cutoffHz = 12000; open.contourOctaves = 0.0;
            auto b = play(open, 45, 2.0);
            std::snprintf(name, sizeof(name), "noise %s max filtro aberto: RMS",
                          pink ? "rosa" : "branco");
            check(rms(b, 48000, 96000) > 0.04, name, rms(b, 48000, 96000));
        }
        Params off; off.oscLevel = {{0.0, 0.0, 0.0}}; off.noiseLevel = 0.0;
        check(rms(play(off, 45, 1.0), 24000, 48000) < 0.001,
              "noise desligado/zerado: silencio", rms(play(off, 45, 1.0), 24000, 48000));
        // Volume do noise controla o nivel (metade ~ -6 dB).
        Params half; half.oscLevel = {{0.0, 0.0, 0.0}};
        half.noiseLevel = 0.5; half.cutoffHz = 12000; half.contourOctaves = 0.0;
        Params full = half; full.noiseLevel = 1.0;
        double ratio = rms(play(full, 45, 2.0), 48000, 96000)
                     / rms(play(half, 45, 2.0), 48000, 96000);
        check(ratio > 1.4 && ratio < 2.6, "noise: volume controla nivel (razao)", ratio);
    }
    {   // External input/feedback (relato: "nao esta funcionando como
        // deveria"): switch nasce ligado c/ volume 0 (knob funciona de
        // cara, som inicial identico), varredura de volume satura de
        // forma monotonica e obvia ja no meio do curso, switch off nao
        // faz nada no audio, externo roteado ganha e satura, e o topo
        // grita controlado sem passar de 0,99 nem travar em DC.
        Params def;
        check(def.extOn && def.extLevel == 0.0,
              "ext: default switch on, volume 0", def.extLevel);
        auto maxDiff = [](const std::vector<float>& a,
                          const std::vector<float>& b) {
            double m = 0.0;
            for (size_t i = 0; i < a.size() && i < b.size(); ++i)
                m = std::max(m, (double)std::abs(a[i] - b[i]));
            return m;
        };
        Params defOff = def; defOff.extOn = false; defOff.driftCents = 0.0;
        Params defOn = def; defOn.driftCents = 0.0;
        check(maxDiff(play(defOn, 45, 1.0), play(defOff, 45, 1.0)) == 0.0,
              "ext: default c/ volume 0 = som inicial identico", 0.0);
        // Varredura feedback, patch de fabrica (janela longa: o batimento
        // dos 2 osciladores desafinados pede media de segundos).
        auto feedbackRms = [](double level, bool closed, double* pk,
                              double* maxOverload) {
            Params p; p.driftCents = 0.0; p.extOn = true; p.extLevel = level;
            if (closed) { p.cutoffHz = 300; p.contourOctaves = 0.0; }
            Engine e; e.prepare(48000.0); e.setParams(p); e.noteOn(45, 0.95);
            double ss = 0.0; *pk = 0.0; *maxOverload = 0.0;
            for (int i = 0; i < 48000 * 4; ++i) {
                double s = e.processSample();
                if (i >= 48000) {
                    ss += s * s;
                    *pk = std::max(*pk, std::abs(s));
                    *maxOverload = std::max(*maxOverload, e.overloadLevel());
                }
            }
            return std::sqrt(ss / (48000.0 * 3));
        };
        double pk = 0.0, ov = 0.0;
        double r0 = feedbackRms(0.0, false, &pk, &ov);
        double r3 = feedbackRms(0.3, false, &pk, &ov);
        double r5 = feedbackRms(0.5, false, &pk, &ov);
        double ov5 = ov;
        double r7 = feedbackRms(0.7, false, &pk, &ov);
        double r10 = feedbackRms(1.0, false, &pk, &ov);
        // Curva dos videos do truque LOW->EXT (v2, 27/12): 2-3 so
        // engrossa, 5 e o sweet spot de punch, 7 overdrive claro e
        // 10 forte -- sem o salto de volume da candidata rejeitada.
        check(r3 > r0 * 1.02 && r3 < r0 * 1.20 && r5 > r3 * 1.03
                  && r7 > r5 * 1.05 && r10 > r7 * 1.10,
              "ext feedback: RMS monotonico 0/3/5/7/10", r10 / r0);
        check(r5 / r0 > 1.08 && r5 / r0 < 1.45,
              "ext feedback: 5/10 punch sem explodir (razao RMS)", r5 / r0);
        check(r10 / r0 > 1.55 && pk <= 0.99,
              "ext feedback: 10/10 forte, pico <= 0,99", pk);
        check(ov5 > 0.5, "ext feedback: OVERLOAD pisca perto de 5/10", ov5);
        double c0 = feedbackRms(0.0, true, &pk, &ov);
        double c5 = feedbackRms(0.5, true, &pk, &ov);
        double c10 = feedbackRms(1.0, true, &pk, &ov);
        check(c5 > c0 * 1.03 && c10 > c5 * 1.05 && pk <= 0.99,
              "ext feedback filtro fechado: tambem satura", c10 / c0);
        // Switch off: girar o knob nao muda amostra nenhuma (so a lampada).
        Params off0; off0.driftCents = 0.0; off0.extOn = false; off0.extLevel = 0.0;
        Params off10 = off0; off10.extLevel = 1.0;
        check(maxDiff(play(off0, 45, 2.0), play(off10, 45, 2.0)) == 0.0,
              "ext switch off: knob sem efeito no audio", 0.0);
        // Externo roteado: ganho monotonico + saturacao do pre (H3).
        auto extSine = [](double level, double cutoff, bool held, bool on) {
            Params p; p.driftCents = 0.0; p.oscLevel = {{0.0, 0.0, 0.0}};
            p.cutoffHz = cutoff; p.contourOctaves = 0.0;
            p.ampEnv = {0.003, 0.1, 1.0, 0.015};
            p.extOn = on; p.extLevel = level;
            Engine e; e.prepare(48000.0); e.setParams(p);
            if (held) e.noteOn(45, 0.95);
            std::vector<float> a(72000);
            for (size_t i = 0; i < a.size(); ++i)
                a[i] = (float)e.processSample(
                    0.7 * std::sin(2.0 * kPi * 220.0 * (double)i / 48000.0));
            return a;
        };
        auto harmAmp = [](const std::vector<float>& a, double freq) {
            double re = 0.0, im = 0.0;
            for (size_t i = 24000; i < a.size(); ++i) {
                double w = 0.5 - 0.5 * std::cos(2.0 * kPi * (double)(i - 24000)
                                                / (double)(a.size() - 24001));
                double ph = 2.0 * kPi * freq * (double)(i - 24000) / 48000.0;
                re += a[i] * w * std::cos(ph);
                im -= a[i] * w * std::sin(ph);
            }
            return 4.0 * std::sqrt(re * re + im * im) / (double)(a.size() - 24000);
        };
        double e1 = rms(extSine(0.1, 8000, true, true), 24000, 72000);
        double e3 = rms(extSine(0.3, 8000, true, true), 24000, 72000);
        auto a5 = extSine(0.5, 8000, true, true);
        double e5 = rms(a5, 24000, 72000);
        auto a10 = extSine(1.0, 8000, true, true);
        double e10 = rms(a10, 24000, 72000);
        check(e1 < e3 && e3 < e5 && e5 < e10 && e5 > 0.18,
              "ext roteado: ganho monotonico, forte em 5/10", e5);
        double h3at10 = harmAmp(a10, 660.0) / harmAmp(a10, 220.0);
        check(h3at10 > 0.08, "ext roteado: pre satura em 10/10 (H3/H1)",
              h3at10);
        check(rms(extSine(0.5, 120, true, true), 24000, 72000) < e5 / 8.0,
              "ext roteado: passa pelo filtro (cutoff 120)", e5);
        check(rms(extSine(0.5, 8000, true, false), 24000, 72000) < 0.005,
              "ext roteado: switch off corta", 0.0);
        check(rms(extSine(0.5, 8000, false, true), 24000, 72000) < 0.005,
              "ext roteado: envelope gateia sem nota", 0.0);
        // Cabo plugado (original): excitado por fonte externa e depois
        // em silencio, o feedback normalizado NAO volta de imediato --
        // decai em 5/10 e em 10/10 (sem latch de DC nem uivo).
        auto selfSustain = [](double level) {
            Params p; p.driftCents = 0.0; p.oscLevel = {{0.0, 0.0, 0.0}};
            p.cutoffHz = 8000; p.contourOctaves = 0.0;
            p.ampEnv = {0.003, 0.1, 1.0, 0.015};
            p.extOn = true; p.extLevel = level;
            Engine e; e.prepare(48000.0); e.setParams(p); e.noteOn(45, 0.95);
            double ss = 0.0, pk2 = 0.0; bool fin = true;
            for (int i = 0; i < 48000 * 3; ++i) {
                double ext = i < 48000
                    ? 0.7 * std::sin(2.0 * kPi * 220.0 * i / 48000.0) : 0.0;
                double s = e.processSample(ext);
                fin = fin && std::isfinite(s);
                if (i >= 96000) { ss += s * s; pk2 = std::max(pk2, std::abs(s)); }
            }
            return fin && pk2 <= 0.99 ? std::sqrt(ss / 48000.0) : -1.0;
        };
        double scream = selfSustain(1.0);
        check(scream >= 0.0 && scream < 0.01,
              "ext cabo plugado 10/10: decai sem fonte", scream);
        double decayed = selfSustain(0.5);
        check(decayed >= 0.0 && decayed < 0.01,
              "ext feedback 5/10: decai sem fonte (sem latch DC)", decayed);
    }
    {   // Ciclo 5: REVERB de mola (spring tipo Fender) no lugar do
        // VOLUME do PHONES decorativo. Default 0 = bypass exato;
        // volumePhones legado alto NAO vira reverb; cauda medida com
        // decay medio; drip dispersivo em transiente; consistente
        // entre sample rates; teto preservado com feedback no maximo.
        auto maxDiff = [](const std::vector<float>& a,
                          const std::vector<float>& b) {
            double m = 0.0;
            for (size_t i = 0; i < a.size() && i < b.size(); ++i)
                m = std::max(m, (double)std::abs(a[i] - b[i]));
            return m;
        };
        Params def;
        check(def.reverbMix == 0.0, "reverb: default 0 (bypass)", def.reverbMix);
        // Bypass amostra a amostra, inclusive com feedback ligado e
        // com o legado volumePhones no maximo (estado antigo).
        Params base = cleanPatch();
        base.extOn = true; base.extLevel = 0.7;
        Params legacy = base; legacy.volumePhones = 1.0; legacy.reverbMix = 0.0;
        check(maxDiff(play(base, 45, 1.0), play(legacy, 45, 1.0)) == 0.0,
              "reverb: 0 identico; phones legado nao vira reverb", 0.0);
        Params legacyTone; legacyTone.a440On = true; legacyTone.volume = 1.0;
        legacyTone.volumePhones = 1.0;
        Params toneRef = legacyTone; toneRef.volumePhones = 0.0;
        auto renderIdle = [](Params q) {
            Engine e; e.prepare(48000.0); e.setParams(q);
            std::vector<float> a(48000);
            for (auto& s2 : a) s2 = (float)e.processSample();
            return a;
        };
        check(maxDiff(renderIdle(toneRef), renderIdle(legacyTone)) == 0.0,
              "reverb: A-440 identico c/ phones legado alto", 0.0);

        // Cauda: nota de 0,5 s, release curto; so a mola continua.
        auto tailRender = [](double mix, double sr, double secs) {
            Params p; p.driftCents = 0.0; p.reverbMix = mix;
            p.ampEnv.release = 0.015; p.filterEnv.release = 0.015;
            Engine e; e.prepare(sr); e.setParams(p); e.noteOn(57, 0.95);
            std::vector<float> a((size_t)(secs * sr));
            for (size_t i = 0; i < a.size(); ++i) {
                if (i == (size_t)(0.5 * sr)) e.noteOff(57);
                a[i] = (float)e.processSample();
            }
            return a;
        };
        auto wet = tailRender(1.0, 48000.0, 6.0);
        auto dry = tailRender(0.0, 48000.0, 3.5);
        double noteRms = rms(wet, 12000, 24000);
        double tailEarly = rms(wet, 28800, 40800);    // 0,60-0,85 s
        double tailMid = rms(wet, 72000, 84000);      // 1,50-1,75 s
        double tailLate = rms(wet, 144000, 156000);   // 3,00-3,25 s
        double tailEnd = rms(wet, 240000, 264000);    // 5,00-5,50 s
        check(allFinite(wet) && peak(wet) <= 0.9901,
              "reverb max: finito, pico <= 0,99", peak(wet));
        check(tailEarly > 0.02 && tailEarly > 20.0 * rms(dry, 28800, 40800),
              "reverb max: cauda audivel apos note-off", tailEarly);
        // Tanque v2 (27/12/2026): decay mais longo (RT60 ~3,5-4 s).
        check(tailMid < tailEarly / 2.5 && tailMid > 0.002,
              "reverb v2: cauda viva em 1,5 s", tailMid);
        check(tailLate > 0.0005 && tailLate < tailMid / 3.0,
              "reverb v2: cauda audivel em 3 s, decaindo", tailLate);
        check(tailEnd < noteRms * 0.004 && tailEnd < tailLate / 3.0,
              "reverb v2: -48 dB ou mais em ~5 s (RT60 ~4 s)", tailEnd);
        check(rms(dry, 36000, 48000) < 0.002,
              "reverb 0: sem cauda apos note-off", rms(dry, 36000, 48000));

        // Mix em paralelo: seco nao abaixa, total sobe de forma
        // monotonica e contida (nao lava o timbre no maximo).
        auto sustainedRms = [](double mix) {
            Params p; p.driftCents = 0.0; p.reverbMix = mix;
            auto a = play(p, 57, 2.0);
            return rms(a, 48000, 96000);
        };
        double s0 = sustainedRms(0.0), s5 = sustainedRms(0.5);
        double s1 = sustainedRms(1.0);
        check(s0 < s5 && s5 < s1 && s1 < s0 * 1.6,
              "reverb: mix monotonico, max contido (razao)", s1 / s0);

        // Drip: burst agudo curto; molhado isolado = mix1 - mix0.
        // Assinatura da mola: nada antes da primeira ida (~32 ms),
        // reflexoes metalicas depois e conteudo de agudos caindo com
        // o tempo (chirp descendente da dispersao + amortecimento).
        auto burst = [](double mix) {
            Params p; p.driftCents = 0.0; p.reverbMix = mix;
            p.wave = {{(int)Waveform::Square, 0, 0}};
            p.rangeSemis = {{0, 0, 0}};
            p.oscLevel = {{0.9, 0.0, 0.0}};
            p.cutoffHz = 9000; p.resonance = 0.1; p.contourOctaves = 0.0;
            p.ampEnv = {0.001, 0.05, 0.0, 0.008};
            p.filterEnv = {0.001, 0.05, 0.0, 0.008};
            Engine e; e.prepare(48000.0); e.setParams(p);
            e.noteOn(81, 0.95);
            std::vector<float> a(48000);
            for (int i = 0; i < 48000; ++i) {
                if (i == 2400) e.noteOff(81);
                a[(size_t)i] = (float)e.processSample();
            }
            return a;
        };
        auto burstWet = burst(1.0), burstDry = burst(0.0);
        std::vector<float> iso(48000);
        for (int i = 0; i < 48000; ++i)
            iso[(size_t)i] = burstWet[(size_t)i] - burstDry[(size_t)i];
        auto hfRatio = [](const std::vector<float>& v, size_t a, size_t b) {
            double e = 0.0, d = 0.0;
            for (size_t i = a + 1; i < b; ++i) {
                e += (double)v[i] * v[i];
                double df = (double)v[i] - v[i - 1];
                d += df * df;
            }
            return e > 0.0 ? std::sqrt(d / e) : 0.0;
        };
        check(rms(iso, 0, 1200) < 1e-6 && rms(iso, 1440, 2880) > 0.01,
              "reverb drip: 1a chegada so apos a ida da mola",
              rms(iso, 1440, 2880));
        check(peak(iso) > 0.05, "reverb drip: pico do molhado isolado",
              peak(iso));
        double hfEarly = hfRatio(iso, 1440, 4320);    // 30-90 ms
        double hfLate = hfRatio(iso, 8640, 14400);    // 180-300 ms
        check(hfEarly > hfLate * 1.12,
              "reverb drip: agudos caem (chirp descendente)",
              hfEarly / std::max(hfLate, 1e-9));

        // Sample rates: mesma cauda normalizada em 44,1 e 192 kHz, e
        // troca de SR no mesmo motor (prepare) sem explodir.
        auto tailRatio = [&](double sr) {
            auto a = tailRender(1.0, sr, 2.0);
            double n = rms(a, (size_t)(0.25 * sr), (size_t)(0.5 * sr));
            double t = rms(a, (size_t)(1.5 * sr), (size_t)(1.75 * sr));
            return allFinite(a) && peak(a) <= 0.9901 ? t / n : -1.0;
        };
        double r44 = tailRatio(44100.0), r192 = tailRatio(192000.0);
        check(r44 > 0.0 && r192 > 0.0
                  && r192 / r44 > 0.5 && r192 / r44 < 2.0,
              "reverb: cauda consistente 44,1 vs 192 kHz", r192 / r44);
        {
            Engine e; Params p; p.driftCents = 0.0; p.reverbMix = 1.0;
            p.ampEnv.release = 0.015; p.filterEnv.release = 0.015;
            e.prepare(44100.0); e.setParams(p); e.noteOn(57, 0.95);
            for (int i = 0; i < 22050; ++i) e.processSample();
            e.prepare(192000.0); e.setParams(p); e.noteOn(57, 0.95);
            double ss = 0.0, pk = 0.0; bool fin = true;
            for (int i = 0; i < 192000 * 2; ++i) {
                if (i == 96000) e.noteOff(57);
                double s = e.processSample();
                fin = fin && std::isfinite(s);
                pk = std::max(pk, std::abs(s));
                if (i >= 288000) ss += s * s;
            }
            double tailSr = std::sqrt(ss / 96000.0);
            check(fin && pk <= 0.9901 && tailSr > 0.0008,
                  "reverb: troca de SR c/ cauda viva", tailSr);
        }

        // Feedback/external no maximo + reverb no maximo + volume no
        // maximo: teto existente preservado, sem NaN.
        {
            Params p; p.driftCents = 0.0; p.reverbMix = 1.0;
            p.extOn = true; p.extLevel = 1.0; p.volume = 1.0;
            auto a = play(p, 45, 3.0);
            check(allFinite(a) && peak(a) <= 0.9901
                      && rms(a, 96000, 144000) > 0.1,
                  "reverb+feedback max: teto 0,99, finito", peak(a));
        }
        // Fechar o knob, POWER off e CC120 matam a cauda.
        {
            Params p; p.driftCents = 0.0; p.reverbMix = 1.0;
            p.ampEnv.release = 0.015; p.filterEnv.release = 0.015;
            Engine e; e.prepare(48000.0); e.setParams(p);
            e.noteOn(57, 0.95);
            for (int i = 0; i < 24000; ++i) e.processSample();
            e.noteOff(57);
            for (int i = 0; i < 12000; ++i) e.processSample();
            Params closed = p; closed.reverbMix = 0.0;
            e.setParams(closed);
            std::vector<float> a(24000);
            for (auto& s2 : a) s2 = (float)e.processSample();
            check(rms(a, 12000, 24000) < 1e-4 && e.currentReverbMix() == 0.0,
                  "reverb: fechar o knob silencia e volta a bypass",
                  rms(a, 12000, 24000));
        }
        {
            Params p; p.driftCents = 0.0; p.reverbMix = 1.0;
            p.ampEnv.release = 0.015; p.filterEnv.release = 0.015;
            Engine e; e.prepare(48000.0); e.setParams(p);
            e.noteOn(57, 0.95);
            for (int i = 0; i < 24000; ++i) e.processSample();
            e.noteOff(57);
            for (int i = 0; i < 12000; ++i) e.processSample();
            Params off = p; off.powerOn = false;
            e.setParams(off);
            std::vector<float> a(24000);
            for (auto& s2 : a) s2 = (float)e.processSample();
            check(rms(a, 4800, 24000) < 1e-3,
                  "reverb: POWER off silencia a cauda",
                  rms(a, 4800, 24000));
            e.setParams(p);
            e.noteOn(57, 0.95);
            for (int i = 0; i < 24000; ++i) e.processSample();
            e.allSoundOff();
            std::vector<float> b(12000);
            for (auto& s2 : b) s2 = (float)e.processSample();
            check(rms(b, 0, 12000) < 1e-4,
                  "reverb: CC120 limpa o tanque", rms(b, 0, 12000));
        }
    }

    {   // Candidata ext/noise (27/12/2026): comportamento do original.
        // Noise: manual de servico 5.8/5.27 (osc ~+1 dB, noise -5 dB):
        // branco e rosa ~6 dB abaixo de um oscilador, cores no mesmo
        // nivel, rosa mais escuro que branco.
        auto noiseRms = [](bool pink) {
            Params p; p.oscLevel = {{0, 0, 0}}; p.noiseLevel = 1.0;
            p.noisePink = pink; p.cutoffHz = 16000; p.resonance = 0.0;
            p.contourOctaves = 0.0; p.driftCents = 0.0;
            p.ampEnv = {0.003, 0.1, 1.0, 0.1};
            auto a = play(p, 57, 4.0);
            return rms(a, 24000, 192000);
        };
        Params oscP; oscP.oscLevel = {{1.0, 0, 0}}; oscP.rangeSemis = {{0, 0, 0}};
        oscP.cutoffHz = 16000; oscP.resonance = 0.0; oscP.contourOctaves = 0.0;
        oscP.driftCents = 0.0; oscP.ampEnv = {0.003, 0.1, 1.0, 0.1};
        double oscR = rms(play(oscP, 57, 2.0), 24000, 96000);
        double wDb = 20.0 * std::log10(noiseRms(false) / oscR);
        double pDb = 20.0 * std::log10(noiseRms(true) / oscR);
        check(wDb > -7.5 && wDb < -4.5, "noise branco ~-6 dB vs osc (manual)", wDb);
        check(pDb > -7.5 && pDb < -4.5, "noise rosa ~-6 dB vs osc (manual)", pDb);
        check(std::abs(wDb - pDb) < 1.0, "noise branco/rosa mesmo nivel", wDb - pDb);

        // External: guitarra fraca (0,05) ganha nivel de fonte plena e
        // satura progressivamente; lampada pisca na faixa musical.
        auto extRender = [](double ext, double amp, double* lamp) {
            Params p; p.oscLevel = {{0, 0, 0}}; p.cutoffHz = 12000;
            p.resonance = 0.0; p.contourOctaves = 0.0; p.driftCents = 0.0;
            p.ampEnv = {0.003, 0.1, 1.0, 0.1};
            p.extOn = true; p.extLevel = ext;
            Engine e; e.prepare(48000.0); e.setParams(p); e.noteOn(57, 0.9);
            std::vector<float> a(96000);
            for (size_t i = 0; i < a.size(); ++i)
                a[i] = (float)e.processSample(
                    amp * std::sin(2.0 * kPi * 220.0 * (double)i / 48000.0));
            if (lamp) *lamp = e.overloadLevel();
            return a;
        };
        double lampG5, lampG10;
        double rG5 = rms(extRender(0.5, 0.05, &lampG5), 48000, 96000);
        double rG10 = rms(extRender(1.0, 0.05, &lampG10), 48000, 96000);
        check(rG5 > 0.07 && rG10 > 0.14, "ext guitarra: nivel de fonte plena", rG10);
        check(lampG5 < 1.0 && lampG10 >= 1.0, "ext guitarra: lampada no topo do curso", lampG10);
        // Assimetria: 2o harmonico presente (clip de transistor).
        auto aLine = extRender(0.5, 0.7, nullptr);
        auto harm = [&](double f) {
            double re = 0, im = 0;
            for (size_t i = 48000; i < 96000; ++i) {
                double ph = 2.0 * kPi * f * (double)(i - 48000) / 48000.0;
                re += aLine[i] * std::cos(ph); im -= aLine[i] * std::sin(ph);
            }
            return std::sqrt(re * re + im * im);
        };
        double h2 = harm(440.0) / std::max(1e-9, harm(220.0));
        check(h2 > 0.02, "ext linha: harmonico par (assimetria)", h2);
        // Feedback: RMS sobe com o knob sem colapsar, lampada acende.
        auto fbRms = [](double ext, double* lamp) {
            Params p; p.driftCents = 0.0; p.extOn = true; p.extLevel = ext;
            Engine e; e.prepare(48000.0); e.setParams(p); e.noteOn(45, 0.9);
            std::vector<float> a(144000);
            for (auto& s2 : a) s2 = (float)e.processSample();
            if (lamp) *lamp = e.overloadLevel();
            return rms(a, 48000, 144000);
        };
        double lampFb;
        double r0 = fbRms(0.0, nullptr), r5 = fbRms(0.5, nullptr);
        double r10 = fbRms(1.0, &lampFb);
        check(r5 > r0 * 1.08 && r5 < r0 * 1.45 && r10 > r5 * 1.2,
              "feedback: overdrive progressivo (curva LOW)", r10 / r0);
        check(lampFb >= 1.0, "feedback: lampada acende no topo", lampFb);
    }

    // --- v0.7.4 Settings ---
    {
        auto render = [](Params p, int note, double vel, double secs) {
            Engine e; e.setParams(p); e.prepare(48000.0); e.setParams(p);
            e.noteOn(note, vel);
            std::vector<float> a((size_t)(48000 * secs));
            for (auto& x : a) x = (float)e.processSample();
            return a;
        };
        Params base; base.driftCents = 0; base.ampEnv = {0.003,0.1,1.0,0.1};
        double rBase = rms(render(base, 57, 0.9, 1.0), 24000, 48000);
        Params eco = base; eco.ecoMode = true;
        double rEco = rms(render(eco, 57, 0.9, 1.0), 24000, 48000);
        check(rEco > rBase * 0.8 && rEco < rBase * 1.25, "eco 2x: nivel compativel", rEco/rBase);
        Params gain = base; gain.outputGainDb = -6.0; gain.volume = 0.4;
        Params gain0 = base; gain0.volume = 0.4;
        double ratio = rms(render(gain,57,0.9,1.0),24000,48000)
                     / rms(render(gain0,57,0.9,1.0),24000,48000);
        check(ratio > 0.45 && ratio < 0.56, "output gain -6 dB ~ metade", ratio);
        Params vel = base; vel.velocityAmount = 1.0;
        double vLow = rms(render(vel,57,0.25,1.0),24000,48000);
        Params velOff = vel; velOff.velocityEnabled = false;
        double vOff = rms(render(velOff,57,0.25,1.0),24000,48000);
        check(vLow < vOff * 0.45, "velocity on reduz; off ignora", vLow/vOff);
        Params velSoft = vel; velSoft.velocityCurve = 1;
        double vSoft = rms(render(velSoft,57,0.25,1.0),24000,48000);
        check(vSoft > vLow * 1.5, "velocity curva Soft > Linear", vSoft/vLow);
        // Pitch bend alem de 7 (range editavel no processor)
        Engine e; e.setParams(base); e.prepare(48000.0); e.setParams(base);
        e.setPitchBend(24.0); e.noteOn(57, 0.9);
        for (int i=0;i<48000;i++) e.processSample();
        check(e.currentPitchBendSemis() > 23.0, "pitch bend ate 24 st", e.currentPitchBendSemis());
        // Eco alternando com nota segurada: sem NaN nem salto absurdo
        Engine e2; e2.setParams(base); e2.prepare(48000.0); e2.setParams(base);
        e2.noteOn(57, 0.9);
        double prev=0, maxJump=0; bool finite=true;
        for (int i=0;i<96000;i++) {
            if (i==48000) { Params q=base; q.ecoMode=true; e2.setParams(q); }
            double y=e2.processSample(); finite = finite && std::isfinite(y);
            if (i>47000 && i<49000) maxJump=std::max(maxJump, std::abs(y-prev));
            prev=y;
        }
        check(finite && maxJump < 0.25, "eco ao vivo: fade anti-clique", maxJump);
    }
    std::printf(failures ? "\n%d teste(s) falharam\n" : "\nTodos os testes passaram\n", failures);
    return failures ? 1 : 0;
}
