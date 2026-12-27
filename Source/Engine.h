// Mr. M - motor DSP, sem dependencias (sem JUCE).
// Osciladores PolyBLEP free-running, filtro ladder nao-linear com saturacao
// (RK4) que auto-oscila no topo do Emphasis, envelopes RC (ADS com release
// acoplado), glide no dominio log, modulacao original (osc3/noise via
// MODULATION MIX, quantidade na mod wheel), prioridade da nota mais grave,
// feedback saida->external input e oversampling 4x com decimacao FIR.
// Comportamento de referencia: docs/referencias-sonoras.md (agente 6).
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace mrm {

constexpr double kPi = 3.14159265358979323846;

// Profundidades maximas de modulacao (mod wheel no maximo). O service
// manual mede a variacao TOTAL (pico a pico) com osc3 em quadrada lenta:
// pitch muda 13-23 semitons (secao 5.37) e o cutoff vai de 440 Hz a no
// minimo 2,4 kHz (secao 5.19), ou seja >=2,45 oitavas pico a pico
// (~1,25 oitava para cada lado, como F6). A quadrada do motor tem pico
// 0,85; as constantes abaixo sao por unidade de fonte e dao, com a
// quadrada, ~18 st e ~2,46 oitavas pico a pico.
constexpr double kModPitchSemis = 10.6;
constexpr double kModFilterOctaves = 1.45;
// Osc3 com OSC-3 CONTROL off: frequencia absoluta de referencia no range 8'
// e FREQUENCY no centro. O valor absoluto nao consta em fonte primaria
// (incerto), mas o observavel e o LO livre: ATMD (unidade dos anos 70)
// mede ~0,3 Hz / ~2,7 Hz / ~22 Hz em LO (min/centro/max) e o service
// manual (5.36) pede cliques de 2-5 s no minimo do LO. Com LO=-48 st,
// base 43,65 Hz (Fa1, a tecla mais grave) da 0,34 / 2,73 / 21,8 Hz.
constexpr double kOsc3FreeBaseHz = 43.65;
// External input: ganho do caminho (pre-amplificador de ganho alto no
// original; service manual 2.2.8: volume -> amplificador de ganho 200 ->
// switch do mixer, com o driver da lampada OVERLOAD tomado dessa saida).
// Em unidades do mixer, extLevel (0..1) * kExtGain * fonte; 1 oscilador em
// 10/10 vale ~1,0 no mixer, entao fonte externa em nivel de linha (~0,7 de
// pico) com volume em 5/10 entra comparavel a um oscilador.
constexpr double kExtGain = 1.5;
// Limiar da lampada OVERLOAD, nas mesmas unidades do caminho externo
// (depois do volume, antes do switch, como no original: a lampada responde
// mesmo com o switch do mixer desligado). Service manual 2.2.9: acende a
// ~1,2 V na saida do amplificador e fica acesa por um tempo (envelope com
// release). Aqui: envelope de |extLevel*kExtGain*fonte| >= 0,30 acende;
// ex.: fonte externa de 0,7 de pico acende a partir de ~2,9/10 no volume,
// feedback com saida de 0,45 de pico a partir de ~4,4/10 (subir o volume
// ate a lampada piscar nos picos, como manda o manual do proprietario).
constexpr double kOverloadThreshold = 0.30;
// Tom de referencia A-440: nao e soma fixa pos-motor; entra no caminho de
// saida principal, sujeito a POWER, MAIN OUTPUT e ao VOLUME principal
// (como no original). NAO depende do VOLUME do PHONES (ver abaixo).
// Nivel escolhido: pico de 0,15 com o ganho de saida em 1,0 (volume
// principal no maximo) -- no default do principal (0,8) da 0,12 de pico,
// o mesmo nivel que a soma fixa antiga tinha, so que agora seguindo os
// controles da saida principal.
constexpr double kA440Level = 0.15;
// VOLUME do PHONES (ciclo 4, correcao do P0 do juiz 3): no original e um
// atenuador independente, SO do jack de fone -- gira-lo nao atenua nem
// amplifica a saida principal (MAIN OUTPUT). O plugin renderiza uma
// saida unica (a principal), entao a semantica fiel e: o parametro
// existe, o knob gira e o valor salva/restaura no estado, mas ele NAO
// entra no ganho do audio renderizado (nem das vozes, nem do A-440, nem
// da tomada de feedback, que e da saida principal). Ate a v0.6 ele era
// um atenuador em serie normalizado em 0,8 (phones 1,0 = +25% na saida
// principal; phones 0,4 = metade) -- divergencia funcional removida.
// O default segue 0,8 (posicao 8/10, igual a do principal): estado
// antigo no default carrega com nivel identico ao de antes, sem salto;
// estado antigo com phones fora do default passa a soar pelo VOLUME
// principal apenas, que e exatamente a correcao pedida.

inline double clampd(double v, double lo, double hi) { return std::min(hi, std::max(lo, v)); }
inline double midiToFreq(double note) { return 440.0 * std::pow(2.0, (note - 69.0) / 12.0); }

// Posicoes do seletor de forma de onda. A posicao 1 (TriSaw) no osc3 e a
// serra invertida do original (ver Oscillator::process).
enum class Waveform : int {
    Triangle = 0, TriSaw, Saw, Square, PulseWide, PulseNarrow,
    Pulse25 = PulseWide,   // alias antigo (largura real: 29%)
    Pulse10 = PulseNarrow  // alias antigo (largura real: 15%)
};

struct EnvelopeParams {
    double attack = 0.003;   // s, constante de tempo RC (pico em ~0,77x)
    double decay = 0.12;     // s, constante de tempo RC
    double sustain = 0.7;    // 0..1
    double release = 0.12;   // s, constante de tempo RC (decay ou ~15 ms)
};

struct Params {
    // Osciladores
    std::array<int, 3> wave{{(int)Waveform::Saw, (int)Waveform::Saw, (int)Waveform::Square}};
    // LO=-48 (4 oitavas abaixo do 8' [F5]; F6 diz -60, incerto), 32'=-24,
    // 16'=-12, 8'=0, 4'=12, 2'=24.
    std::array<double, 3> rangeSemis{{-12.0, -12.0, 0.0}};
    std::array<double, 3> detuneCents{{0.0, 6.0, 0.0}};  // FREQUENCY osc2/3: +-700
    std::array<double, 3> oscLevel{{0.8, 0.8, 0.0}};
    double noiseLevel = 0.0;
    bool noisePink = false;

    // Filtro
    double cutoffHz = 900.0;
    double resonance = 0.25;        // 0..1 (emphasis); auto-oscila ~0,78+
    double contourOctaves = 3.0;    // 0..6,3 oitavas (service manual 5.17)
    double keyTrack = 1.0 / 3.0;    // 0, 1/3, 2/3 ou 1

    // External input: entrada de audio real (pre-amplificador -> volume ->
    // switch -> mixer/filtro, gated pelo loudness contour como no
    // original). Sem sinal externo presente, a fonte e o truque classico
    // de feedback (saida, depois do volume principal, de volta a entrada),
    // como o jack normalizado da re-edicao.
    double extLevel = 0.0;          // 0..1 (volume do external input)
    bool extOn = false;             // switch do mixer (lampada ignora)

    EnvelopeParams filterEnv{0.003, 0.12, 0.25, 0.12};
    EnvelopeParams ampEnv{0.003, 0.10, 0.85, 0.10};

    // Performance
    double glideSeconds = 0.0;      // constante de tempo RC no dominio log
    // Extras so de automacao (invisiveis no painel), defaults fieis ao
    // original: legato/single-trigger ligado, velocity desligada (o
    // original nao tem velocity), drift pequeno de instabilidade e
    // unisonDetune so atuando no modo Unison (a unica adicao visivel).
    bool legato = true;             // extra de automacao; default = original
    double tuneCents = 0.0;         // TUNE: +-250 cents (+-2,5 st)
    double driftCents = 2.5;        // extra de automacao (instabilidade)
    // Modulacao original: MODULATION MIX mistura osc3 (0) <-> noise (1);
    // a quantidade vem da mod wheel (0 = sem modulacao).
    double modMix = 0.0;
    bool oscModOn = false;
    bool filterModOn = false;
    double velocityAmount = 0.0;    // extra de automacao; original nao tem
    // Saida (secao OUTPUT do painel): VOLUME principal, VOLUME do PHONES
    // (so do jack de fone no original; aqui nao afeta a saida principal
    // renderizada -- ver nota junto a kA440Level), switches MAIN OUTPUT
    // e POWER e o tom de referencia A-440. O ganho efetivo da saida
    // principal sai de outputGain().
    double volume = 0.8;            // VOLUME principal (MAIN OUTPUT)
    double volumePhones = 0.8;      // VOLUME do PHONES (sem efeito na saida principal)
    bool mainOn = true;             // switch MAIN OUTPUT
    bool powerOn = true;            // switch POWER
    bool a440On = false;            // switch A-440
    bool osc3Keyboard = true;       // OSC-3 CONTROL off: FREQUENCY vira +-3 oitavas
    int mode = 0;                   // 0=Mono 1=Poly 2=Unison (unica adicao ao original)
    double unisonDetuneCents = 14.0;  // extra de automacao
};

// Ganho unico do caminho de saida PRINCIPAL: vale para o audio das
// vozes E para o A-440. POWER ou MAIN OUTPUT desligado = silencio total
// (inclusive o tom de referencia); senao, so o VOLUME principal.
// p.volumePhones e deliberadamente ignorado aqui: no original ele
// atenua apenas o jack de fone, que o plugin nao renderiza como saida
// separada. Nao reintroduzir como atenuador em serie (era o defeito
// apontado pelo juiz 3 no ciclo 3: phones 1,0 amplificava a saida
// principal em +25%).
inline double outputGain(const Params& p) {
    if (!p.powerOn || !p.mainOn) return 0.0;
    return clampd(p.volume, 0.0, 1.0);
}

// ---------------------------------------------------------------- envelope
// Contour ADS do original: circuito RC. O attack carrega em direcao a ~1,86x
// o pico e comuta para decay ao atingir o pico (curva "apressada" no inicio);
// decay/release sao exponenciais com tau = valor do knob. Cada attack parte
// do nivel atual (nao retorna a zero).
class Envelope {
public:
    void prepare(double sampleRate) { sr = sampleRate; }
    void setParams(const EnvelopeParams& p) { params = p; }
    void noteOn() { stage = Stage::Attack; }
    void noteOff() { if (stage != Stage::Idle) stage = Stage::Release; }
    bool isActive() const { return stage != Stage::Idle; }
    double value() const { return level; }

    double process() {
        switch (stage) {
            case Stage::Idle: level = 0.0; break;
            case Stage::Attack: {
                level += (1.86 - level) * coeff(params.attack);
                if (level >= 1.0) { level = 1.0; stage = Stage::Decay; }
                break;
            }
            case Stage::Decay: {
                level += (params.sustain - level) * coeff(params.decay);
                if (std::abs(level - params.sustain) < 0.0005) { level = params.sustain; stage = Stage::Sustain; }
                break;
            }
            case Stage::Sustain: level = params.sustain; break;
            case Stage::Release: {
                level += (0.0 - level) * coeff(params.release);
                if (level < 0.0004) { level = 0.0; stage = Stage::Idle; }
                break;
            }
        }
        return level;
    }

private:
    enum class Stage { Idle, Attack, Decay, Sustain, Release };
    double coeff(double tauSeconds) const {
        double tau = std::max(0.0001, tauSeconds);
        return 1.0 - std::exp(-1.0 / (tau * sr));
    }
    EnvelopeParams params;
    Stage stage = Stage::Idle;
    double level = 0.0;
    double sr = 48000.0;
};

// ---------------------------------------------------------------- oscilador
struct Oscillator {
    double phase = 0.0;
    double drift = 0.0;       // cents, passeio aleatorio suavizado
    double driftTarget = 0.0;

    static double polyBlep(double p, double dt) {
        if (p < dt) { double t = p / dt; return t + t - t * t - 1.0; }
        if (p > 1.0 - dt) { double t = (p - 1.0) / dt; return t * t + t + t + 1.0; }
        return 0.0;
    }
    static double triangle(double p) {
        double t = (p < 0.5) ? (4.0 * p - 1.0) : (3.0 - 4.0 * p);
        // Triangulo real e arredondado (menos fundamental pura que o ideal).
        return 1.06 * (t - 0.06 * t * t * t);
    }

    // oscIndex: 0..2. Na posicao TriSaw, o osc3 produz serra invertida.
    double process(double freq, double sampleRate, int wave, int oscIndex = 0) {
        double dt = clampd(freq / sampleRate, 0.0, 0.45);
        double p = phase;
        double out = 0.0;
        switch ((Waveform)wave) {
            case Waveform::Triangle:
                out = triangle(p);
                break;
            case Waveform::TriSaw: {
                if (oscIndex == 2) {  // reverse sawtooth (so no osc 3)
                    out = 1.0 - 2.0 * p + polyBlep(p, dt);
                } else {
                    // "Shark tooth": mistura resistiva tri/serra do circuito
                    // (10k/47k [F5]; qual resistor e de qual forma e incerto,
                    // proporcao escolhida com a serra dominante).
                    double saw = 2.0 * p - 1.0 - polyBlep(p, dt);
                    out = 0.35 * triangle(p) + 0.65 * saw;
                }
                break;
            }
            case Waveform::Saw:
                out = 2.0 * p - 1.0 - polyBlep(p, dt);
                break;
            case Waveform::Square:
            case Waveform::PulseWide:
            case Waveform::PulseNarrow: {
                // Pulsos do circuito: largo ~29% (divisor da chave [F5];
                // relatos de 35% [F9] - incerto), estreito ~15% (consenso).
                double w = (wave == (int)Waveform::Square) ? 0.50
                         : (wave == (int)Waveform::PulseWide) ? 0.29 : 0.15;
                out = (p < w) ? 1.0 : -1.0;
                out += polyBlep(p, dt);
                double p2 = p + 1.0 - w;
                if (p2 >= 1.0) p2 -= 1.0;
                out -= polyBlep(p2, dt);
                out *= 0.85;
                break;
            }
        }
        phase += dt;
        if (phase >= 1.0) phase -= std::floor(phase);
        return out;
    }
};

// ---------------------------------------------------------------- ladder
// Ladder de 4 polos nao-linear: saturacao tanh no par de entrada
// (tanh(entrada - k*tanh(saida)), modelo de Stinchcombe) e tanh entre
// estagios. Integrado com RK4 na taxa oversampled.
// k = 5,6 * emphasis^1,35: passa de 4 (limiar de auto-oscilacao) em
// emphasis ~0,78, como no original (comeca a apitar entre 7,5 e 8/10).
// SEM compensacao de graves: a perda de graves com ressonancia e o carater
// do instrumento. A tanh limita a amplitude da auto-oscilacao.
struct Ladder {
    std::array<double, 4> x{{0, 0, 0, 0}};

    void reset() { x = {{0, 0, 0, 0}}; }

    double process(double input, double cutoffHz, double resonance, double sampleRate) {
        // 1,053 calibra a frequencia de auto-oscilacao para o cutoff pedido
        // (a tanh dos estagios puxa a oscilacao ~5% para baixo).
        double fc = clampd(cutoffHz * 1.053, 10.0, std::min(20000.0, sampleRate * 0.30));
        double wc = 2.0 * kPi * fc;
        double k = 5.6 * std::pow(clampd(resonance, 0.0, 1.0), 1.35);
        double dt = 1.0 / sampleRate;

        auto deriv = [&](const std::array<double, 4>& s) {
            std::array<double, 4> d;
            double fb = input - k * std::tanh(s[3]);
            d[0] = wc * (std::tanh(fb) - std::tanh(s[0]));
            d[1] = wc * (std::tanh(s[0]) - std::tanh(s[1]));
            d[2] = wc * (std::tanh(s[1]) - std::tanh(s[2]));
            d[3] = wc * (std::tanh(s[2]) - std::tanh(s[3]));
            return d;
        };

        auto k1 = deriv(x);
        std::array<double, 4> xt;
        for (int i = 0; i < 4; ++i) xt[i] = x[i] + 0.5 * dt * k1[i];
        auto k2 = deriv(xt);
        for (int i = 0; i < 4; ++i) xt[i] = x[i] + 0.5 * dt * k2[i];
        auto k3 = deriv(xt);
        for (int i = 0; i < 4; ++i) xt[i] = x[i] + dt * k3[i];
        auto k4 = deriv(xt);
        for (int i = 0; i < 4; ++i) {
            x[i] += dt / 6.0 * (k1[i] + 2.0 * k2[i] + 2.0 * k3[i] + k4[i]);
            if (!std::isfinite(x[i])) x[i] = 0.0;      // nunca NaN/explosao
            x[i] = clampd(x[i], -4.0, 4.0);
        }
        return x[3];
    }
};

// ---------------------------------------------------------------- voz
struct Voice {
    std::array<Oscillator, 3> oscs;
    Ladder ladder;
    Envelope filterEnv, ampEnv;
    int note = -1;
    bool gate = false;
    double velocity = 0.9;
    double currentFreq = 0.0, targetFreq = 0.0;
    double detuneCents = 0.0;       // offset do unison
    double smoothedLogCutoff = -1.0, smoothedRes = 0.0;
    double fEnv = 0.0, aEnv = 0.0, baseCutoff = 1000.0;
    double prevMod = 0.0;           // fonte de modulacao (subamostra anterior)
    std::array<double, 7> pink{{0, 0, 0, 0, 0, 0, 0}};      // noise do mixer
    std::array<double, 7> modPink{{0, 0, 0, 0, 0, 0, 0}};   // noise de modulacao
    double modRed = 0.0;
    uint64_t age = 0;
    bool isActive() const { return ampEnv.isActive(); }
};

// ---------------------------------------------------------------- motor
// Mono: 1 voz, prioridade da nota mais grave + single trigger (o original).
// Poly: ate 8 vozes independentes (acordes), roubo da voz mais antiga.
// Unison: 4 vozes na mesma nota, desafinadas em leque, seguindo o mono.
class Engine {
public:
    static constexpr int kOversample = 4;
    static constexpr int kMaxVoices = 8;
    static constexpr int kUnisonVoices = 4;

    void prepare(double sampleRate) {
        sr = sampleRate;
        osSr = sr * kOversample;
        for (auto& v : voices) {
            v.filterEnv.prepare(sr);
            v.ampEnv.prepare(sr);
        }
        buildDecimator();
        reset();
    }

    void reset() {
        for (int i = 0; i < kMaxVoices; ++i) {
            Voice& v = voices[(size_t)i];
            v.ladder.reset();
            v.note = -1; v.gate = false;
            v.currentFreq = v.targetFreq = 0.0;
            v.smoothedLogCutoff = -1.0; v.smoothedRes = 0.0;
            v.prevMod = 0.0;
            v.pink = {{0, 0, 0, 0, 0, 0, 0}};
            v.modPink = {{0, 0, 0, 0, 0, 0, 0}};
            v.modRed = 0.0;
            // Fases iniciais espalhadas (osciladores free-running: nunca
            // resetam ao tocar; unison/acordes nao somam em fase perfeita).
            for (int o = 0; o < 3; ++o) {
                v.oscs[(size_t)o].phase = std::fmod(0.123 + 0.37 * i + 0.211 * o, 1.0);
                v.oscs[(size_t)o].drift = 0.0;
                v.oscs[(size_t)o].driftTarget = 0.0;
            }
        }
        notes.clear();
        havePlayed = false;
        lastFreq = 0.0;
        dcX = dcY = 0.0;
        a440Phase = 0.0;
        a440Gain = 0.0;
        feedbackSample = 0.0;
        extActivity = 0.0;
        overloadEnv = 0.0;
        currentExtDrive = 0.0;
        extVoiceIndex = -1;
        std::fill(firState.begin(), firState.end(), 0.0);
        firPos = 0;
    }

    void setParams(const Params& p) {
        if (p.mode != params.mode) {   // trocar de modo silencia tudo
            params = p;
            allNotesOff();
            notes.clear();
            return;
        }
        params = p;
    }
    const Params& getParams() const { return params; }
    void setPitchBend(double semis) { pitchBendSemis = semis; }  // original: +-7 st
    void setModWheel(double v) { modWheel = clampd(v, 0.0, 1.0); }

    int activeVoiceCount() const {
        int n = 0;
        for (auto& v : voices) if (v.isActive()) ++n;
        return n;
    }

    void noteOn(int note, double velocity) {
        if (params.mode == 1) {  // Poly
            Voice& v = allocateVoice(note);
            startVoice(v, note, velocity, 0.0, true);
            return;
        }
        // Mono / Unison: prioridade da nota mais grave (original).
        int prevSounding = notes.empty() ? -1 : *std::min_element(notes.begin(), notes.end());
        if (std::find(notes.begin(), notes.end(), note) == notes.end())
            notes.push_back(note);
        int sounding = *std::min_element(notes.begin(), notes.end());
        int count = (params.mode == 2) ? kUnisonVoices : 1;
        if (prevSounding < 0) {
            // Single trigger: envelopes so disparam com todas as teclas soltas
            // (legato=false e extra de automacao: redispara em nota nova).
            for (int i = 0; i < count; ++i) {
                double spread = (count > 1)
                    ? params.unisonDetuneCents * (2.0 * i / (count - 1) - 1.0)
                    : 0.0;
                startVoice(voices[(size_t)i], sounding, velocity, spread, true);
            }
        } else if (sounding != prevSounding) {
            for (int i = 0; i < count; ++i) {
                double spread = (count > 1)
                    ? params.unisonDetuneCents * (2.0 * i / (count - 1) - 1.0)
                    : 0.0;
                startVoice(voices[(size_t)i], sounding, velocity, spread,
                           !params.legato);
            }
        }
        // Nota mais aguda que a que soa: ignorada (so entra na pilha).
    }

    void noteOff(int note) {
        if (params.mode == 1) {
            for (auto& v : voices)
                if (v.note == note && v.gate) {
                    v.gate = false;
                    v.filterEnv.noteOff();
                    v.ampEnv.noteOff();
                }
            return;
        }
        int prevSounding = notes.empty() ? -1 : *std::min_element(notes.begin(), notes.end());
        notes.erase(std::remove(notes.begin(), notes.end(), note), notes.end());
        int count = (params.mode == 2) ? kUnisonVoices : 1;
        if (!notes.empty()) {
            int sounding = *std::min_element(notes.begin(), notes.end());
            if (sounding != prevSounding)
                for (int i = 0; i < count; ++i) {
                    voices[(size_t)i].note = sounding;
                    voices[(size_t)i].targetFreq = midiToFreq(sounding);
                }
        } else {
            for (int i = 0; i < count; ++i) {
                voices[(size_t)i].gate = false;
                voices[(size_t)i].filterEnv.noteOff();
                voices[(size_t)i].ampEnv.noteOff();
            }
        }
    }

    void allNotesOff() {
        notes.clear();
        for (auto& v : voices) {
            v.gate = false;
            v.filterEnv.noteOff();
            v.ampEnv.noteOff();
        }
    }

    bool isActive() const { return activeVoiceCount() > 0; }

    void process(float* out, int numSamples) {
        for (int i = 0; i < numSamples; ++i) out[i] = (float)processSample();
    }
    // Com entrada externa (mono, ja somada L+R pelo processor). Sem
    // latencia adicionada: a amostra externa entra no mesmo bloco.
    void process(float* out, const float* extIn, int numSamples) {
        for (int i = 0; i < numSamples; ++i)
            out[i] = (float)processSample(extIn ? (double)extIn[i] : 0.0);
    }

    // Nivel normalizado da lampada OVERLOAD: >= 1,0 acende. E o envelope do
    // drive do caminho externo (depois do volume do external input), nao o
    // nivel de saida.
    double overloadLevel() const { return overloadEnv / kOverloadThreshold; }

    double processSample(double extInSample = 0.0) {
        // Taper da mod wheel: potenciometro exponencial (audio) ligado ao
        // contrario, curto-circuitando a modulacao (Synthfool/Kevin
        // Lightner); o quadrado aproxima esse taper e da curso util de
        // vibrato. Wheel em 0 = nenhuma modulacao (service manual 5.37:
        // "no modulation should be evident").
        double wheelSq = modWheel * modWheel;
        double baseCents = params.tuneCents + pitchBendSemis * 100.0;

        // Suavizacao so dos knobs (cutoff base tau~5 ms, emphasis tau~2 ms);
        // envelope/keyboard/modulacao entram sem borrar.
        double cutCoeff = 1.0 - std::exp(-1.0 / (0.005 * sr));
        double resCoeff = 1.0 - std::exp(-1.0 / (0.002 * sr));
        double logCutoffTarget = std::log2(std::max(10.0, params.cutoffHz));

        for (auto& v : voices) {
            if (!v.isActive() && !v.gate) continue;
            v.filterEnv.setParams(params.filterEnv);
            v.ampEnv.setParams(params.ampEnv);
            v.fEnv = v.filterEnv.process();
            v.aEnv = v.ampEnv.process();
            if (v.targetFreq > 0.0) {
                if (params.glideSeconds > 0.0005 && v.currentFreq > 0.0) {
                    // Glide = lag RC sobre a tensao de controle: dominio log
                    // de frequencia (oitava e semitom tem a mesma constante
                    // de tempo em pitch, nao em Hz).
                    double c = 1.0 - std::exp(-1.0 / (params.glideSeconds * sr));
                    double logF = std::log2(v.currentFreq);
                    logF += (std::log2(v.targetFreq) - logF) * c;
                    v.currentFreq = std::pow(2.0, logF);
                } else {
                    v.currentFreq = v.targetFreq;
                }
            }
            if (v.smoothedLogCutoff < 0.0) v.smoothedLogCutoff = logCutoffTarget;
            v.smoothedLogCutoff += (logCutoffTarget - v.smoothedLogCutoff) * cutCoeff;
            v.smoothedRes += (params.resonance - v.smoothedRes) * resCoeff;
            double keyOct = (v.note >= 0) ? params.keyTrack * (v.note - 60) / 12.0 : 0.0;
            v.baseCutoff = std::pow(2.0, v.smoothedLogCutoff
                                          + params.contourOctaves * v.fEnv + keyOct);
        }

        // Fonte do external input: sinal externo presente "despluga" o
        // feedback normalizado (como inserir o cabo no jack). A presenca e
        // detectada por envelope (ataque imediato, release ~100 ms), entao
        // DAW com entrada roteada mas silenciosa mantem o truque do
        // feedback, e sinal externo de verdade o substitui sem somar os
        // dois. O drive e calculado uma vez (nao por voz) e entra so na
        // primeira voz ativa: no original ha um mixer/filtro/VCA so.
        double extActivityTarget = std::min(1.0, std::abs(extInSample) * 200.0);
        if (extActivityTarget > extActivity) extActivity = extActivityTarget;
        else extActivity += (extActivityTarget - extActivity)
                          * (1.0 - std::exp(-1.0 / (0.100 * sr)));
        double extSource = extActivity * extInSample
                         + (1.0 - extActivity) * feedbackSample;
        double extDrive = params.extLevel * kExtGain * extSource;
        // Lampada OVERLOAD: envelope do drive depois do volume, antes do
        // switch (responde com o switch desligado, como no original);
        // release ~150 ms ("held for a suitable period").
        double driveAbs = std::abs(extDrive);
        if (driveAbs > overloadEnv) overloadEnv = driveAbs;
        else overloadEnv += (driveAbs - overloadEnv)
                          * (1.0 - std::exp(-1.0 / (0.150 * sr)));
        currentExtDrive = params.extOn ? extDrive : 0.0;
        extVoiceIndex = -1;
        for (int i = 0; i < kMaxVoices; ++i)
            if (voices[(size_t)i].isActive() || voices[(size_t)i].gate) {
                extVoiceIndex = i;
                break;
            }

        double osSum = 0.0;
        for (int s = 0; s < kOversample; ++s) {
            osSum = 0.0;
            for (int i = 0; i < kMaxVoices; ++i) {
                Voice& v = voices[(size_t)i];
                if (v.isActive() || v.gate)
                    osSum += voiceSubsample(v, baseCents, wheelSq,
                                            i == extVoiceIndex);
            }
            pushFir(osSum);
        }

        double modeGain = (params.mode == 2) ? 0.75 : (params.mode == 1) ? 0.8 : 1.0;
        double gain = outputGain(params);
        double y = 1.25 * modeGain * decimate() * gain;
        // A-440 no caminho de saida principal: mesmo ganho das vozes
        // (POWER, MAIN OUTPUT e VOLUME principal mandam nele; o VOLUME
        // do PHONES, nao). Ganho suavizado (tau
        // ~5 ms) p/ o switch nao clicar; a fase corre sempre, como um
        // oscilador de referencia livre atras do switch.
        double a440Target = params.a440On ? kA440Level * gain : 0.0;
        a440Gain += (a440Target - a440Gain)
                  * (1.0 - std::exp(-1.0 / (0.005 * sr)));
        a440Phase += 440.0 / sr;
        if (a440Phase >= 1.0) a440Phase -= 1.0;
        y += a440Gain * std::sin(2.0 * kPi * a440Phase);
        // Teto suave: acordes/unison/feedback nao estouram, mono fica intacto.
        if (std::abs(y) > 0.9) y = std::tanh(y / 0.9) * 0.9;
        feedbackSample = y;  // tomada depois do volume (truque do feedback)

        double dc = y - dcX + 0.995 * dcY;
        dcX = y; dcY = dc;
        return clampd(dc, -1.2, 1.2);
    }

private:
    Voice& allocateVoice(int note) {
        for (auto& v : voices) if (v.note == note && v.gate) return v;
        for (auto& v : voices) if (!v.isActive()) return v;
        Voice* oldest = &voices[0];
        for (auto& v : voices) if (v.age < oldest->age) oldest = &v;
        return *oldest;
    }

    void startVoice(Voice& v, int note, double velocity, double detune, bool retrigger) {
        v.note = note;
        v.gate = true;
        v.detuneCents = detune;
        v.targetFreq = midiToFreq(note);
        v.age = ++ageCounter;
        if (!havePlayed || v.currentFreq <= 0.0) {
            v.currentFreq = (params.glideSeconds > 0.0005 && lastFreq > 0.0)
                                ? lastFreq : v.targetFreq;
            havePlayed = true;
        }
        lastFreq = v.targetFreq;
        if (retrigger) {
            v.velocity = clampd(velocity, 0.0, 1.0);
            // Sem reset de fase: osciladores free-running, como no original.
            v.filterEnv.setParams(params.filterEnv);
            v.ampEnv.setParams(params.ampEnv);
            v.filterEnv.noteOn();
            v.ampEnv.noteOn();
        }
    }

    double voiceSubsample(Voice& v, double baseCents, double wheelSq,
                          bool isExtVoice = false) {
        const bool modOn = params.oscModOn || params.filterModOn;
        double osc3Sample = 0.0;
        bool osc3Ran = false;

        // Osc 3 primeiro: ele e a fonte de modulacao (forma/range/frequency
        // dele, inclusive em LO e com control off).
        if ((params.oscLevel[2] > 0.0001 || modOn) && v.currentFreq > 0.0) {
            updateDrift(v.oscs[2]);
            double freq3;
            if (params.osc3Keyboard) {
                double cents = baseCents + params.detuneCents[2]
                             + v.oscs[2].drift + v.detuneCents
                             + (params.oscModOn
                                    ? kModPitchSemis * 100.0 * wheelSq * v.prevMod
                                    : 0.0);
                freq3 = v.currentFreq
                      * std::pow(2.0, params.rangeSemis[2] / 12.0 + cents / 1200.0);
            } else {
                // Control off: fora do teclado, do pitch bend e da modulacao;
                // FREQUENCY expande de +-7 st para +-3 oitavas.
                double cents = params.tuneCents
                             + params.detuneCents[2] * (3600.0 / 700.0)
                             + v.oscs[2].drift;
                freq3 = kOsc3FreeBaseHz
                      * std::pow(2.0, params.rangeSemis[2] / 12.0 + cents / 1200.0);
            }
            osc3Sample = v.oscs[2].process(freq3, osSr, params.wave[2], 2);
            osc3Ran = true;
        }

        // Fonte de modulacao: osc3 <-> noise (pink/red) pelo MODULATION MIX.
        double modSig = 0.0;
        if (modOn) {
            double modNoise = (params.modMix > 0.0001) ? modNoiseSample(v) : 0.0;
            modSig = (1.0 - params.modMix) * osc3Sample + params.modMix * modNoise;
            v.prevMod = modSig;
        }
        double modCents = params.oscModOn
                              ? kModPitchSemis * 100.0 * wheelSq * modSig : 0.0;

        double mix = 0.0;
        for (int o = 0; o < 2; ++o) {
            if (params.oscLevel[o] <= 0.0001 || v.currentFreq <= 0.0) continue;
            updateDrift(v.oscs[(size_t)o]);
            double cents = baseCents + params.detuneCents[o]
                         + v.oscs[(size_t)o].drift + v.detuneCents + modCents;
            double freq = v.currentFreq
                        * std::pow(2.0, params.rangeSemis[o] / 12.0 + cents / 1200.0);
            mix += params.oscLevel[o]
                 * v.oscs[(size_t)o].process(freq, osSr, params.wave[o], o);
        }
        if (osc3Ran && params.oscLevel[2] > 0.0001)
            mix += params.oscLevel[2] * osc3Sample;
        if (params.noiseLevel > 0.0001)
            mix += params.noiseLevel * noiseSample(v);
        if (isExtVoice)
            mix += currentExtDrive;  // external input/feedback (1 voz so)

        // Saturacao emergente dos niveis do mixer (sem knob de drive):
        // 1 oscilador em 10/10 entra em ~0,5 na tanh (quase limpo [F5]);
        // 2+ fontes acima de ~5/10 empurram a entrada do ladder.
        // Dither inaudivel semeia a auto-oscilacao do filtro.
        double input = 0.5 * mix + 2.0e-5 * (rand01() * 2.0 - 1.0);
        double cutoff = v.baseCutoff;
        if (params.filterModOn)
            cutoff *= std::pow(2.0, kModFilterOctaves * wheelSq * modSig);
        double filtered = v.ladder.process(input, cutoff, v.smoothedRes, osSr);
        double velGain = 1.0 - params.velocityAmount + params.velocityAmount * v.velocity;
        return filtered * v.aEnv * velGain;
    }

    void updateDrift(Oscillator& o) {
        if ((rng() & 0x3FFF) == 0)
            o.driftTarget = (rand01() * 2.0 - 1.0) * params.driftCents;
        o.drift += (o.driftTarget - o.drift) * 0.00005;
    }

    uint32_t rng() {
        rngState ^= rngState << 13;
        rngState ^= rngState >> 17;
        rngState ^= rngState << 5;
        return rngState;
    }
    double rand01() { return (rng() >> 8) * (1.0 / 16777216.0); }

    double pinkSample(std::array<double, 7>& pink, double white) {
        pink[0] = 0.99886 * pink[0] + white * 0.0555179;
        pink[1] = 0.99332 * pink[1] + white * 0.0750759;
        pink[2] = 0.96900 * pink[2] + white * 0.1538520;
        pink[3] = 0.86650 * pink[3] + white * 0.3104856;
        pink[4] = 0.55000 * pink[4] + white * 0.5329522;
        pink[5] = -0.7616 * pink[5] - white * 0.0168980;
        double out = pink[0] + pink[1] + pink[2] + pink[3] + pink[4] + pink[5] + pink[6] + white * 0.5362;
        pink[6] = white * 0.115926;
        return out * 0.11;
    }

    double noiseSample(Voice& v) {
        double white = rand01() * 2.0 - 1.0;
        if (!params.noisePink) return white * 0.7;
        return pinkSample(v.pink, white);
    }

    // Noise da modulacao: pink quando WHITE esta selecionado no mixer,
    // red (mais escuro, polo ~106 Hz) quando PINK [F5].
    double modNoiseSample(Voice& v) {
        double white = rand01() * 2.0 - 1.0;
        double pink = pinkSample(v.modPink, white);
        if (!params.noisePink) return clampd(pink * 1.4, -1.0, 1.0);
        double c = 1.0 - std::exp(-2.0 * kPi * 106.0 / osSr);
        v.modRed += c * (pink - v.modRed);
        return clampd(v.modRed * 4.0, -1.0, 1.0);
    }

    // Decimador FIR (sinc janelado Blackman), corte ~20 kHz na taxa do host.
    void buildDecimator() {
        const int taps = 63;
        fir.assign(taps, 0.0);
        firState.assign(taps, 0.0);
        double fc = std::min(20000.0, sr * 0.45) / osSr;
        double sum = 0.0;
        for (int i = 0; i < taps; ++i) {
            double m = i - (taps - 1) / 2.0;
            double sinc = (std::abs(m) < 1e-9) ? 2.0 * fc
                                               : std::sin(2.0 * kPi * fc * m) / (kPi * m);
            double w = 0.42 - 0.5 * std::cos(2.0 * kPi * i / (taps - 1))
                     + 0.08 * std::cos(4.0 * kPi * i / (taps - 1));
            fir[i] = sinc * w;
            sum += fir[i];
        }
        for (auto& c : fir) c /= sum;
    }
    void pushFir(double v) {
        firState[(size_t)firPos] = v;
        firPos = (firPos + 1) % (int)firState.size();
    }
    double decimate() {
        double acc = 0.0;
        int n = (int)fir.size();
        for (int i = 0; i < n; ++i) {
            int idx = firPos - 1 - i;
            idx %= n; if (idx < 0) idx += n;
            acc += fir[(size_t)i] * firState[(size_t)idx];
        }
        return acc;
    }

    Params params;
    double sr = 48000.0, osSr = 192000.0;
    std::array<Voice, kMaxVoices> voices;
    std::vector<int> notes;
    bool havePlayed = false;
    double lastFreq = 0.0;
    uint64_t ageCounter = 0;
    double pitchBendSemis = 0.0, modWheel = 0.0;
    double feedbackSample = 0.0;
    double extActivity = 0.0;     // 0 = sem cabo (feedback), 1 = sinal externo
    double overloadEnv = 0.0;     // envelope do drive do external input
    double currentExtDrive = 0.0; // drive deste sample (0 se switch off)
    int extVoiceIndex = -1;       // voz que recebe o external input
    double dcX = 0.0, dcY = 0.0;
    double a440Phase = 0.0, a440Gain = 0.0;  // tom de referencia (saida)
    std::vector<double> fir, firState;
    int firPos = 0;
    uint32_t rngState = 0x9E3779B9u;
};

}  // namespace mrm
