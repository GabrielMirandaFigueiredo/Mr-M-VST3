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
    std::printf(failures ? "\n%d teste(s) falharam\n" : "\nTodos os testes passaram\n", failures);
    return failures ? 1 : 0;
}
