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
#include <atomic>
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
// External input (candidata ext/noise v2, 27/12/2026, recalibrada
// pelos videos do truque LOW->EXT depois da v1 rejeitada pelo Gabriel:
// loop na escala da saida LOW -- 2-3 so engrossa, 5 sweet spot, 7
// overdrive, 10 forte -- e EQ que nao deixa o fundamental dominar):
// topologia do
// original (service manual 2.2.8): jack -> pre-amplificador de
// microfone (ganho alto, 10 mV-2 V) -> EXTERNAL INPUT VOLUME (pot
// linear do mixer) -> amplificador de ganho 200 -> switch do mixer;
// a lampada OVERLOAD le a saida desse amplificador (2.2.9, ~1,2 V) e
// responde com o switch desligado. Dois estagios saturando de forma
// assimetrica (tetos positivo/negativo diferentes = harmonicos pares,
// carater overdrive) com acoplamento AC e enfase de medios antes do
// clip (corta subgrave, empurra medios -- o comportamento que o
// Gabriel ouve no original). Sem cabo, a saida principal atenuada
// ("attenuated slightly", manual da re-edicao) volta normalizada ao
// jack, pos-VOLUME: os dois knobs mandam no overdrive e a faixa
// musical fica em VOLUME <= 6. Processado na taxa oversampled
// (fonte interpolada) p/ o clip nao aliasar. Calibracao por medicao
// em tools/ext_noise_ab.cpp / docs/ext-noise-candidata.md.
constexpr double kExtPreGain = 3.6;      // pre de microfone (antes do knob)
constexpr double kExtPreCeilPos = 0.95;  // tetos assimetricos do pre
constexpr double kExtPreCeilNeg = 0.68;
constexpr double kExtAmpGain = 4.6;      // amplificador "ganho 200" normalizado
constexpr double kExtAmpCeilPos = 1.90;
constexpr double kExtAmpCeilNeg = 1.45;
constexpr double kExtFeedbackAtten = 0.27;  // tomada na escala LOW
// Limiar da lampada: envelope do drive linear do amplificador de
// ganho 200 (depois do knob, antes do switch/clip final). Calibrado
// p/ acender antes da distorcao audivel com senoide de -30 dB em
// 1 kHz (service manual 5.26) e piscar nos picos em uso musical.
constexpr double kOverloadThreshold = 0.60;
// Tom de referencia A-440: nao e soma fixa pos-motor; entra no caminho de
// saida principal, sujeito a POWER, MAIN OUTPUT e ao VOLUME principal
// (como no original). NAO depende do VOLUME do PHONES (ver abaixo).
// Nivel escolhido: pico de 0,15 com o ganho de saida em 1,0 (volume
// principal no maximo) -- no default do principal (0,8) da 0,12 de pico,
// o mesmo nivel que a soma fixa antiga tinha, so que agora seguindo os
// controles da saida principal.
constexpr double kA440Level = 0.15;
// VOLUME do PHONES (ciclo 4) -> REVERB de mola (ciclo 5, decisao do
// Gabriel): o knob decorativo do PHONES vira REVERB (spring tipo
// amplificador Fender). O parametro de host "volumePhones" SAIU do
// layout/automacao e entrou "reverbMix" (0..1, default 0). Estado
// antigo com volumePhones alto NAO vira reverb: o no desconhecido e
// removido em setStateInformation, reverbMix ausente carrega no
// default 0 (bypass exato, amostra a amostra) e presets antigos sem
// reverbMix sao forcados a 0 ao aplicar (Presets.h). O campo
// Params::volumePhones fica apenas como legado ignorado (compat. de
// API/testes): o processor nao o le de parametro nenhum e o motor
// nunca o usa -- nem no ganho, nem como mix de reverb.

inline double clampd(double v, double lo, double hi) { return std::min(hi, std::max(lo, v)); }
inline double midiToFreq(double note) { return 440.0 * std::pow(2.0, (note - 69.0) / 12.0); }

// Biquad RBJ p/ condicionamento do external input (taxa oversampled).
struct Biquad {
    double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
    double x1 = 0, x2 = 0, y1 = 0, y2 = 0;
    void reset() { x1 = x2 = y1 = y2 = 0.0; }
    double process(double x) {
        double y = b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2;
        x2 = x1; x1 = x; y2 = y1; y1 = y;
        if (!std::isfinite(y)) { reset(); return 0.0; }
        return y;
    }
    void highpass(double fc, double q, double sr) {
        double w = 2.0 * kPi * fc / sr, alpha = std::sin(w) / (2.0 * q), cw = std::cos(w);
        double a0 = 1.0 + alpha;
        b0 = ((1.0 + cw) / 2.0) / a0; b1 = (-(1.0 + cw)) / a0; b2 = b0;
        a1 = (-2.0 * cw) / a0; a2 = (1.0 - alpha) / a0; reset();
    }
    void lowpass(double fc, double q, double sr) {
        double w = 2.0 * kPi * fc / sr, alpha = std::sin(w) / (2.0 * q), cw = std::cos(w);
        double a0 = 1.0 + alpha;
        b0 = ((1.0 - cw) / 2.0) / a0; b1 = (1.0 - cw) / a0; b2 = b0;
        a1 = (-2.0 * cw) / a0; a2 = (1.0 - alpha) / a0; reset();
    }
    void peaking(double fc, double q, double gainDb, double sr) {
        double w = 2.0 * kPi * fc / sr, alpha = std::sin(w) / (2.0 * q), cw = std::cos(w);
        double A = std::pow(10.0, gainDb / 40.0);
        double a0 = 1.0 + alpha / A;
        b0 = (1.0 + alpha * A) / a0; b1 = (-2.0 * cw) / a0; b2 = (1.0 - alpha * A) / a0;
        a1 = (-2.0 * cw) / a0; a2 = (1.0 - alpha / A) / a0; reset();
    }
};
// Clip assimetrico de transistor: ganho unitario em sinal pequeno,
// tetos diferentes por polaridade (harmonicos pares).
inline double asymClip(double x, double ceilPos, double ceilNeg) {
    return x >= 0.0 ? ceilPos * std::tanh(x / ceilPos)
                    : -ceilNeg * std::tanh(-x / ceilNeg);
}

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
    // Switch do mixer nasce LIGADO com o volume em 0: o som inicial nao
    // muda (drive zero), mas girar o EXTERNAL INPUT VOLUME funciona de
    // cara, sem o passo invisivel de ligar o switch antes (com o switch
    // desligado o knob nao faz nada no audio, so mexe na lampada -- era
    // metade do relato "nao esta funcionando como deveria"). Quem quiser
    // o comportamento classico desliga o switch; presets/estado salvos
    // carregam o valor proprio e nao sao afetados.
    bool extOn = true;              // switch do mixer (lampada ignora)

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
    bool velocityEnabled = true;    // Settings: off = velocity ignorada
    int velocityCurve = 0;          // 0=Linear 1=Soft(sqrt) 2=Hard(v^2)
    double masterTuneCents = 0.0;   // Settings: referencia A4 (0 = 440 Hz)
    bool ecoMode = false;           // Settings: oversampling 2x (CPU leve)
    double outputGainDb = 0.0;      // Settings: ganho final pos-VOLUME
    // Saida (secao OUTPUT do painel): VOLUME principal, REVERB de mola
    // (knob que era o VOLUME do PHONES decorativo; ciclo 5), switches
    // MAIN OUTPUT e POWER e o tom de referencia A-440. O ganho efetivo
    // da saida principal sai de outputGain().
    double volume = 0.8;            // VOLUME principal (MAIN OUTPUT)
    double reverbMix = 0.0;         // REVERB (spring): 0 = bypass exato
    double volumePhones = 0.8;      // LEGADO ignorado (ver nota no topo)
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
// p.volumePhones (legado) e p.reverbMix nao entram aqui: o reverb e
// retorno em paralelo depois deste ganho, nao atenuador em serie.
inline double outputGain(const Params& p) {
    if (!p.powerOn || !p.mainOn) return 0.0;
    // outputGainDb NAO entra aqui: e trim final depois do reverb,
    // fora do laco de feedback (ver processSample).
    return clampd(p.volume, 0.0, 1.0);
}

// ------------------------------------------------------- rodas pitch/mod
// Estado UNICO das rodas, last-writer-wins: a interface (mouse) e o MIDI
// (pitch wheel / CC1 do controlador) escrevem nos MESMOS atomics, e o
// processBlock apenas le o estado e o aplica ao motor. Ate a v0.7 havia
// dois estados (atomics da interface reaplicados no inicio de todo bloco
// por cima do valor vindo do MIDI), entao pitch bend e CC1 do controlador
// sobreviviam no maximo um bloco de audio. Quem escrever por ultimo manda;
// o editor deve refletir o estado na posicao das rodas (timer), sem
// escrever de volta, para a roda da tela acompanhar o controlador.
struct WheelState {
    std::atomic<float> pitchBend{0.0f};  // -1..1 (motor: x7 semitons)
    std::atomic<float> modWheel{0.0f};   // 0..1

    void setPitchFromUi(float v) { pitchBend.store((float)clampd(v, -1.0, 1.0)); }
    void setModFromUi(float v) { modWheel.store((float)clampd(v, 0.0, 1.0)); }
    void setPitchFromMidi(int value14) {
        pitchBend.store((float)clampd((value14 - 8192) / 8192.0, -1.0, 1.0));
    }
    void setModFromMidi(int ccValue) {
        modWheel.store((float)clampd(ccValue / 127.0, 0.0, 1.0));
    }
    void reset() {  // CC121
        pitchBend.store(0.0f);
        modWheel.store(0.0f);
    }
};

// ---------------------------------------------------------------- envelope
// Contour ADS do original: circuito RC. O attack carrega em direcao a ~1,86x
// o pico e comuta para decay ao atingir o pico (curva "apressada" no inicio);
// decay/release sao exponenciais com tau = valor do knob. Cada attack parte
// do nivel atual (nao retorna a zero).
class Envelope {
public:
    void prepare(double sampleRate) { sr = sampleRate; }
    void setParams(const EnvelopeParams& p) { params = p; }
    void noteOn() {
        stage = Stage::Attack;
        sustainSm = params.sustain;  // sem zipper herdado da nota anterior
    }
    void noteOff() { if (stage != Stage::Idle) stage = Stage::Release; }
    void kill() { stage = Stage::Idle; level = 0.0; }  // CC120: corte imediato
    bool isActive() const { return stage != Stage::Idle; }
    double value() const { return level; }

    double process() {
        // Alvo de sustain suavizado (tau ~8 ms): girar/automatizar o knob
        // de sustain nao vira degrau instantaneo (zipper). Attack/decay/
        // release nao mudam: o decay mira o alvo suavizado, que em regime
        // e o proprio knob.
        sustainSm += (params.sustain - sustainSm) * coeff(0.008);
        switch (stage) {
            case Stage::Idle: level = 0.0; break;
            case Stage::Attack: {
                level += (1.86 - level) * coeff(params.attack);
                if (level >= 1.0) { level = 1.0; stage = Stage::Decay; }
                break;
            }
            case Stage::Decay: {
                level += (sustainSm - level) * coeff(params.decay);
                if (std::abs(level - sustainSm) < 0.0005
                    && std::abs(sustainSm - params.sustain) < 0.0005) {
                    level = sustainSm; stage = Stage::Sustain;
                }
                break;
            }
            case Stage::Sustain: level = sustainSm; break;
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
    double sustainSm = 0.0;  // alvo de sustain suavizado (anti-zipper)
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
    bool keyDown = false;  // tecla fisicamente segurada (pedal CC64: gate
                           // continua true com keyDown false ate o pedal subir)
    double velocity = 0.9;
    double currentFreq = 0.0, targetFreq = 0.0;
    double detuneCents = 0.0;       // offset do unison
    double smoothedLogCutoff = -1.0, smoothedRes = 0.0;
    double fEnv = 0.0, aEnv = 0.0, baseCutoff = 1000.0;
    double prevMod = 0.0;           // fonte de modulacao (subamostra anterior)
    std::array<double, 7> pink{{0, 0, 0, 0, 0, 0, 0}};      // noise do mixer
    std::array<double, 7> modPink{{0, 0, 0, 0, 0, 0, 0}};   // noise de modulacao
    double modRed = 0.0;
    Biquad noiseWhiteLp;   // banda do branco analogico
    double noisePinkHpX = 0.0, noisePinkHpY = 0.0;  // desvio grave do pink
    uint64_t age = 0;
    bool isActive() const { return ampEnv.isActive(); }
};

// ---------------------------------------------------------------- reverb
// Tanque de molas (spring) tipo amplificador Fender, v2 (27/12/2026,
// pedido do Gabriel: mais qualidade e mais longo que o ciclo 5, cujo
// RT60 ~2,5 s soava curto e com timbre de sino digital).
// O que mudou e por que:
//  - 4 molas (eram 3) com tempos incomensuraveis: mais densidade e
//    menos flutter/eco metalico regular. (Acoplamento de amplitude
//    entre molas foi testado e descartado por medicao: vazava
//    energia a cada volta e o RT60 desabava.)
//  - Dispersao mais fina: 7 allpasses por mola (eram 5) com atrasos
//    menores e g menor (0,42-0,55; era 0,58-0,66): o chirp/drip
//    continua (agudos chegam antes dos graves), mas sem as
//    ressonancias estreitas que soavam a sino.
//  - Decay mais longo: RT60 4,2/3,8/3,4/3,0 s por mola (era
//    1,85-2,45 s), ganho de laco calculado do tempo de volta real.
//  - Amortecimento dependente de frequencia por MISTURA (nao filtro
//    em serie no laco, que com voltas de ~30 ms comia dezenas de
//    dB/s): perda limitada por volta nos agudos + subtracao de
//    fracao do grave extremo p/ a cauda longa nao virar lama.
//  - Pre-delay de ~16 ms + difusao de entrada (2 allpasses curtos):
//    separa o ataque seco da primeira chegada da mola, como o tempo
//    de ida real pelo tanque.
//  - Saida em 2 taps por mola (pos-dispersao + tap tardio da linha):
//    reflexoes iniciais mais densas, menos "ping" isolado.
//  - Transdutor com saturacao suave (tanh) e banda um pouco mais
//    larga (HP 140 Hz, LP 6,5 kHz): drip presente sem aspereza.
// Estabilidade: |fb| < 1 em cada laco independente,
// allpass |H|=1, filtros so atenuam: laco contrativo em qualquer
// frequencia. Sem alocacao no process; denormal zerado; nao-finito
// limpa o tanque. Mix 0 continua bypass exato (motor nem chama).
class SpringReverb {
public:
    void prepare(double sampleRate) {
        sr = sampleRate;
        inHpCoeff = std::exp(-2.0 * kPi * 140.0 / sr);
        inLpCoeff = 1.0 - std::exp(-2.0 * kPi * 6500.0 / sr);
        // Pre-delay + difusao de entrada.
        preLine.assign((size_t)std::max(16, (int)std::lround(0.016 * sr)), 0.0);
        prePos = 0;
        const double inApMs[2] = {0.37, 0.23};
        for (int a = 0; a < 2; ++a) {
            inAps[a].buf.assign(
                (size_t)std::max(2, (int)std::lround(inApMs[a] * 0.001 * sr)), 0.0);
            inAps[a].pos = 0;
            inAps[a].g = 0.45 - 0.07 * a;
        }
        struct Spec { double delayMs, rt60, weight, inGain;
                      std::array<double, 7> apMs; double apG; double dampHz; };
        static const Spec specs[kSprings] = {
            {29.3, 4.2, 1.00, 0.95, {{0.47, 0.37, 0.29, 0.21, 0.15, 0.11, 0.07}}, 0.52, 3400.0},
            {36.7, 3.8, 0.90, 0.90, {{0.41, 0.33, 0.25, 0.19, 0.13, 0.09, 0.06}}, 0.49, 3000.0},
            {44.9, 3.4, 0.80, 0.85, {{0.53, 0.39, 0.27, 0.17, 0.12, 0.08, 0.05}}, 0.55, 2700.0},
            {53.1, 3.0, 0.70, 0.80, {{0.43, 0.31, 0.23, 0.16, 0.11, 0.07, 0.05}}, 0.46, 2400.0},
        };
        double weightSum = 0.0;
        for (int i = 0; i < kSprings; ++i) {
            Spring& s = springs[(size_t)i];
            const Spec& sp = specs[i];
            int delaySamples = std::max(16, (int)std::lround(sp.delayMs * 0.001 * sr));
            s.line.assign((size_t)delaySamples, 0.0);
            s.pos = 0;
            s.weight = sp.weight;
            s.inGain = sp.inGain;
            weightSum += sp.weight;
            s.dampCoeff = 1.0 - std::exp(-2.0 * kPi * sp.dampHz / sr);
            s.loopHpCoeff = std::exp(-2.0 * kPi * 150.0 / sr);
            double apGroupMs = 0.0;
            for (int a = 0; a < 7; ++a) {
                int d = std::max(2, (int)std::lround(sp.apMs[(size_t)a] * 0.001 * sr));
                s.aps[(size_t)a].buf.assign((size_t)d, 0.0);
                s.aps[(size_t)a].pos = 0;
                s.aps[(size_t)a].g = sp.apG - 0.02 * a;
                apGroupMs += sp.apMs[(size_t)a];
            }
            double roundTripSec = (sp.delayMs + apGroupMs) * 0.001;
            // Compensacao das perdas dos filtros do laco (LP+HP comem
            // ~2/3 do decaimento): sem isto o RT60 medido fica ~1/3
            // do alvo. Calibrado por medicao (docs/reverb-v2.md).
            double fbIdeal = std::pow(10.0, -3.0 * roundTripSec / sp.rt60);
            s.fb = 1.0 - (1.0 - fbIdeal) * 0.55;
        }
        outNorm = 1.0 / weightSum;
        reset();
    }

    void reset() {
        for (auto& s : springs) {
            std::fill(s.line.begin(), s.line.end(), 0.0);
            s.pos = 0;
            s.dampState = 0.0;
            s.loopHpX = s.loopHpY = 0.0;
            for (auto& ap : s.aps) {
                std::fill(ap.buf.begin(), ap.buf.end(), 0.0);
                ap.pos = 0;
            }
        }
        std::fill(preLine.begin(), preLine.end(), 0.0);
        prePos = 0;
        for (auto& ap : inAps) {
            std::fill(ap.buf.begin(), ap.buf.end(), 0.0);
            ap.pos = 0;
        }
        inHpX = inHpY = inLpState = 0.0;
    }

    // Uma amostra: entra o sinal seco (pos-volume), sai so o molhado.
    double process(double in) {
        if (!std::isfinite(in)) in = 0.0;
        // Transdutor de entrada: banda do tanque + saturacao suave.
        double hp = inHpCoeff * (inHpY + in - inHpX);
        inHpX = in; inHpY = hp;
        inLpState += inLpCoeff * (hp - inLpState);
        double drive = 0.85 * std::tanh(inLpState / 0.85);
        if (!std::isfinite(drive)) { reset(); return 0.0; }
        // Pre-delay + difusao inicial.
        double pre = preLine[(size_t)prePos];
        preLine[(size_t)prePos] = drive;
        prePos = (prePos + 1) % (int)preLine.size();
        for (auto& ap : inAps) pre = ap.process(pre);
        drive = pre;

        // Leitura + dispersao de cada mola antes de escrever (o
        // acoplamento usa o estado atual de todas).
        double dispersed[kSprings];
        double lateTap[kSprings];
        double sumDispersed = 0.0;
        for (int i = 0; i < kSprings; ++i) {
            Spring& s = springs[(size_t)i];
            double delayed = s.line[(size_t)s.pos];
            // Tap tardio: 1/3 da linha a frente da leitura principal.
            int tapPos = (s.pos + (int)s.line.size() / 3) % (int)s.line.size();
            lateTap[i] = s.line[(size_t)tapPos];
            // Amortecimento por mistura (nao filtro em serie): com
            // voltas de ~30 ms, um passa-baixas em serie comeria
            // dezenas de dB/s nos medios. Aqui a perda maxima por
            // volta e limitada (~18% nos agudos extremos).
            s.dampState += s.dampCoeff * (delayed - s.dampState);
            double d = delayed + 0.18 * (s.dampState - delayed);
            for (auto& ap : s.aps) d = ap.process(d);
            // Anti-lama grave por mistura: subtrai fracao do grave
            // extremo (loopHpY = passa-baixas de ~150 Hz do sinal).
            s.loopHpY += (1.0 - s.loopHpCoeff) * (d - s.loopHpY);
            double hpOut = d - 0.30 * s.loopHpY;
            dispersed[i] = hpOut;
            sumDispersed += hpOut;
        }
        double wet = 0.0;
        for (int i = 0; i < kSprings; ++i) {
            Spring& s = springs[(size_t)i];
            // Sem acoplamento de amplitude entre molas: qualquer
            // mistura parcial vaza energia a cada volta (medido:
            // RT60 desabava p/ ~1 s) ou instabiliza o modo comum.
            // A densidade vem das 4 molas incomensuraveis + taps.
            (void)sumDispersed;
            double coupled = dispersed[i];
            double write = s.inGain * drive + s.fb * coupled;
            if (!std::isfinite(write)) write = 0.0;
            if (std::abs(write) < 1e-15) write = 0.0;
            s.line[(size_t)s.pos] = write;
            s.pos = (s.pos + 1) % (int)s.line.size();
            wet += s.weight * (dispersed[i] + 0.45 * lateTap[i]);
        }
        wet *= outNorm;
        return std::isfinite(wet) ? wet : 0.0;
    }

private:
    static constexpr int kSprings = 4;
    struct Allpass {
        std::vector<double> buf;
        int pos = 0;
        double g = 0.5;
        double process(double x) {
            double wd = buf[(size_t)pos];
            double w = x + g * wd;
            if (std::abs(w) < 1e-15) w = 0.0;
            buf[(size_t)pos] = w;
            pos = (pos + 1) % (int)buf.size();
            return wd - g * w;
        }
    };
    struct Spring {
        std::vector<double> line;
        int pos = 0;
        std::array<Allpass, 7> aps;
        double fb = 0.9, weight = 1.0, inGain = 1.0;
        double dampCoeff = 0.5, dampState = 0.0;
        double loopHpCoeff = 0.98, loopHpX = 0.0, loopHpY = 0.0;
    };
    std::array<Spring, kSprings> springs;
    std::vector<double> preLine;
    int prePos = 0;
    std::array<Allpass, 2> inAps;
    double sr = 48000.0;
    double inHpCoeff = 0.98, inLpCoeff = 0.5;
    double inHpX = 0.0, inHpY = 0.0, inLpState = 0.0;
    double outNorm = 0.3;
};

// Ganho maximo do retorno molhado (mix = 1), mistura em paralelo com
// taper ~audio: wet = kReverbMaxWetGain * mix^1,5. Recalibrado na v2
// do tanque (decay mais longo acumula mais energia): ver
// docs/reverb-v2.md. No maximo o molhado sustentado fica abaixo do
// seco e a cauda longa e claramente audivel sem lavar o timbre.
constexpr double kReverbMaxWetGain = 0.58;

// ---------------------------------------------------------------- motor
// Mono: 1 voz, prioridade da nota mais grave + single trigger (o original).
// Poly: ate 8 vozes independentes (acordes), roubo da voz mais antiga.
// Unison: 4 vozes na mesma nota, desafinadas em leque, seguindo o mono.
class Engine {
public:
    static constexpr int kOversample = 4;
    static constexpr int kMaxVoices = 8;
    static constexpr int kUnisonVoices = 4;

    // (Re)configura tudo que depende da taxa oversampled. Chamado no
    // prepare e ao alternar High(4x)/Eco(2x) nos Settings: so limpa o
    // FIR e os filtros do external -- vozes/envelopes seguem tocando.
    void configureOversampling() {
        oversampleFactor = params.ecoMode ? 2 : kOversample;
        osSr = sr * oversampleFactor;
        auto keepState = [](Biquad& b, auto&& setCoeffs) {
            double x1=b.x1,x2=b.x2,y1=b.y1,y2=b.y2;
            setCoeffs();
            b.x1=x1; b.x2=x2; b.y1=y1; b.y2=y2;
        };
        keepState(extHp, [&]{ extHp.highpass(130.0, 0.707, osSr); });
        keepState(extMidPre, [&]{ extMidPre.peaking(650.0, 0.9, 1.5, osSr); });
        keepState(extMidPost, [&]{ extMidPost.peaking(900.0, 0.75, 0.0, osSr); });
        keepState(extLp, [&]{ extLp.lowpass(7000.0, 0.707, osSr); });
        noiseWhiteLpCoeff = 1.0 - std::exp(-2.0 * kPi * 14000.0 / osSr);
        noisePinkHpCoeff = std::exp(-2.0 * kPi * 28.0 / osSr);
        double srRatio = sr / 48000.0;
        double osRatio = (double)kOversample / oversampleFactor;
        noiseWhiteComp = std::pow(srRatio, 0.55) * std::pow(osRatio, 0.55);
        noisePinkComp = std::pow(srRatio, 0.10) * std::pow(osRatio, 0.10);
        // Decimadores pre-computados no prepare: trocar Eco/High na
        // thread de audio so copia 63 coeficientes (sem alocacao nem
        // trigonometria) e mantem o estado do FIR/biquads.
        if ((int)firHigh.size() == 63 && (int)firEco.size() == 63)
            fir = params.ecoMode ? firEco : firHigh;
        else
            buildDecimator();
        if ((int)firState.size() != 63) firState.assign(63, 0.0);
        ecoFadeRemaining = (int)(0.005 * sr);  // fade curto anti-clique
        ecoFadeTotal = ecoFadeRemaining;
    }

    void prepare(double sampleRate) {
        sr = sampleRate;
        oversampleFactor = params.ecoMode ? 2 : kOversample;
        osSr = sr * oversampleFactor;
        for (auto& v : voices) {
            v.filterEnv.prepare(sr);
            v.ampEnv.prepare(sr);
        }
        // DC blocker com fc constante (~12 Hz) em qualquer sample rate.
        // Ate a v0.7 o polo era fixo (0,995/amostra): fc subia com o SR e
        // cortava os graves em 96/192 kHz (-2,4/-6,7 dB medidos em 65 Hz).
        dcPole = std::exp(-2.0 * kPi * 12.0 / sr);
        // External input na taxa oversampled: acoplamento AC (~72 Hz,
        // corta subgrave como os capacitores do pre), enfase de medios
        // antes do clip e domada de agudos depois (carater overdrive).
        // Suavizacao das rodas (tau ~4 ms): degrau de CC1 (7 bits) e a
        // volta seca da pitch wheel viram rampa curta, sem lag perceptivel.
        wheelCoeff = 1.0 - std::exp(-1.0 / (0.004 * sr));
        // Compensacao de nivel do noise por sample rate (referencia 48 kHz).
        // O ruido nasce na taxa oversampled e o decimador corta em ~20 kHz:
        // sem compensacao, o branco perde -3,4/-7,1 dB em 96/192 kHz
        // (medido, renders de 8 s; um pouco mais que os -3,0/-6,0 dB do
        // modelo 1/osSr, por causa da transicao do FIR de 63 taps). O rosa
        // (Kellet) concentra energia embaixo e perde bem menos. Expoentes
        // empiricos que igualam os tres SRs dentro de ~0,4 dB no nivel
        // maximo (o do branco e maior que 0,5 porque compensar sobe o
        // pico pre-ladder e a saturacao da entrada come parte do ganho):
        // Reverb de mola: buffers/coeficientes p/ este sample rate
        // (atrasos em ms e RT60 constantes entre 44,1 e 192 kHz) e
        // suavizacao do knob REVERB (tau ~20 ms, sem zipper).
        reverb.prepare(sr);
        reverbMixCoeff = 1.0 - std::exp(-1.0 / (0.020 * sr));
        buildDecimatorFor(4, firHigh);
        buildDecimatorFor(2, firEco);
        configureOversampling();
        ecoFadeRemaining = 0;
        reset();
    }

    void reset() {
        for (int i = 0; i < kMaxVoices; ++i) {
            Voice& v = voices[(size_t)i];
            v.ladder.reset();
            v.note = -1; v.gate = false; v.keyDown = false;
            v.currentFreq = v.targetFreq = 0.0;
            v.smoothedLogCutoff = -1.0; v.smoothedRes = 0.0;
            v.prevMod = 0.0;
            v.pink = {{0, 0, 0, 0, 0, 0, 0}};
            v.modPink = {{0, 0, 0, 0, 0, 0, 0}};
            v.modRed = 0.0;
            v.noiseWhiteLp.reset();
            v.noisePinkHpX = v.noisePinkHpY = 0.0;
            // Fases iniciais espalhadas (osciladores free-running: nunca
            // resetam ao tocar; unison/acordes nao somam em fase perfeita).
            for (int o = 0; o < 3; ++o) {
                v.oscs[(size_t)o].phase = std::fmod(0.123 + 0.37 * i + 0.211 * o, 1.0);
                v.oscs[(size_t)o].drift = 0.0;
                v.oscs[(size_t)o].driftTarget = 0.0;
            }
        }
        notes.clear();
        sustainPedal = false;
        pitchBendSemis = pitchBendTargetSemis;  // sem glide herdado
        modWheel = modWheelTarget;
        havePlayed = false;
        lastFreq = 0.0;
        dcX = dcY = 0.0;
        a440Phase = 0.0;
        a440Gain = 0.0;
        feedbackSample = 0.0;
        extActivity = 0.0;
        extCableHold = 0.0;
        overloadEnv = 0.0;
        currentExtDriveOS = {{0, 0, 0, 0}};
        prevExtRaw = 0.0;
        extHp.reset(); extMidPre.reset(); extMidPost.reset(); extLp.reset();
        extVoiceIndex = -1;
        std::fill(firState.begin(), firState.end(), 0.0);
        firPos = 0;
        reverb.reset();
        reverbMixSm = 0.0;   // nasce em bypass exato (default 0)
        reverbGate = 0.0;    // sobe em ~5 ms se POWER/MAIN ligados
        outputTrimSm = std::pow(10.0, clampd(params.outputGainDb, -24.0, 12.0) / 20.0);
    }

    void setParams(const Params& p) {
        bool ecoChanged = (p.ecoMode != params.ecoMode);
        if (p.mode == params.mode) {
            params = p;
            if (ecoChanged) configureOversampling();
            if (params.mode == 2)  // detune do Unison ao vivo
                for (int i = 0; i < kUnisonVoices; ++i)
                    voices[(size_t)i].detuneCents =
                        params.unisonDetuneCents * (2.0 * i / (kUnisonVoices - 1) - 1.0);
            return;
        }
        // Troca de modo preservando as notas seguradas (inclusive as
        // sustentadas so pelo pedal): captura, silencia as vozes do modo
        // antigo e re-dispara as mesmas notas no modo novo. Ate a v0.7 a
        // troca chamava allNotesOff e calava tudo com a tecla segurada.
        // O envelope redispara a partir do nivel atual (sem buraco).
        struct Held { int note; double velocity; bool keyDown; };
        std::vector<Held> held;
        if (params.mode == 1) {
            for (auto& v : voices)
                if (v.gate && v.note >= 0)
                    held.push_back({v.note, v.velocity, v.keyDown});
        } else {
            for (auto& n : notes) held.push_back({n.note, n.velocity, n.keyDown});
        }
        notes.clear();
        for (auto& v : voices) {
            v.gate = false; v.keyDown = false;
            v.filterEnv.noteOff(); v.ampEnv.noteOff();
        }
        params = p;
        if (ecoChanged) configureOversampling();
        for (auto& h : held) {
            noteOn(h.note, h.velocity);
            if (!h.keyDown) markPedalHeld(h.note);  // pedal continua mandando
        }
        // Vozes fora do novo modo nao deixam cauda (ex.: acorde poly -> mono
        // soa so a nota mais grave; unison -> poly, uma voz so).
        int keep = (params.mode == 2) ? kUnisonVoices : 1;
        for (int i = 0; i < kMaxVoices; ++i) {
            Voice& v = voices[(size_t)i];
            bool kept = (params.mode == 1) ? v.gate : (i < keep);
            if (!kept) { v.filterEnv.kill(); v.ampEnv.kill(); v.gate = false; }
        }
    }
    const Params& getParams() const { return params; }
    // Alvos das rodas; o valor aplicado e suavizado por amostra (tau
    // ~4 ms) em processSample. Original: +-7 semitons.
    void setPitchBend(double semis) { pitchBendTargetSemis = clampd(semis, -24.0, 24.0); }
    void setModWheel(double v) { modWheelTarget = clampd(v, 0.0, 1.0); }
    double currentPitchBendSemis() const { return pitchBendSemis; }
    double currentModWheel() const { return modWheel; }
    bool sustainPedalDown() const { return sustainPedal; }

    int activeVoiceCount() const {
        int n = 0;
        for (auto& v : voices) if (v.isActive()) ++n;
        return n;
    }

    void noteOn(int note, double velocity) {
        if (params.mode == 1) {  // Poly
            Voice& v = allocateVoice(note);
            startVoice(v, note, velocity, 0.0, true);
            v.keyDown = true;
            return;
        }
        // Mono / Unison: prioridade da nota mais grave (original). A pilha
        // guarda velocity e estado fisico da tecla de cada nota (o pedal
        // pode manter na pilha notas ja soltas).
        int prevSounding = soundingNote();
        auto it = std::find_if(notes.begin(), notes.end(),
                               [&](const NoteState& n) { return n.note == note; });
        if (it == notes.end()) notes.push_back({note, velocity, true});
        else { it->velocity = velocity; it->keyDown = true; }
        int sounding = soundingNote();
        int count = (params.mode == 2) ? kUnisonVoices : 1;
        if (prevSounding < 0) {
            // Single trigger: envelopes so disparam com todas as teclas
            // soltas (legato=false e extra de automacao: redispara em
            // nota nova).
            startMonoVoices(sounding, velocityOf(sounding), count, true);
        } else if (sounding != prevSounding) {
            // Legato: pitch muda sem redisparar, mas a velocity nova vale
            // (ate a v0.7 ela era ignorada sem retrigger).
            startMonoVoices(sounding, velocityOf(sounding), count, !params.legato);
        } else if (note == sounding) {
            // Re-ataque da nota que ja soa (ex.: segurada so pelo pedal):
            // atualiza a velocity sem redisparar o envelope.
            for (int i = 0; i < count; ++i)
                voices[(size_t)i].velocity = clampd(velocity, 0.0, 1.0);
        }
        // Nota mais aguda que a que soa: ignorada (so entra na pilha).
    }

    void noteOff(int note) {
        if (params.mode == 1) {
            for (auto& v : voices)
                if (v.note == note && v.gate) {
                    v.keyDown = false;
                    if (!sustainPedal) releaseVoice(v);
                }
            return;
        }
        auto it = std::find_if(notes.begin(), notes.end(),
                               [&](const NoteState& n) { return n.note == note; });
        if (it == notes.end()) return;
        if (sustainPedal) { it->keyDown = false; return; }  // pedal segura
        int prevSounding = soundingNote();
        notes.erase(it);
        afterStackShrink(prevSounding);
    }

    // CC64: pedal de sustain. Segura os noteOffs (pilha do mono/unison e
    // vozes do poly) ate subir; ao subir, solta tudo que nao esta mais
    // com a tecla segurada.
    void setSustainPedal(bool down) {
        if (down == sustainPedal) return;
        sustainPedal = down;
        if (down) return;
        if (params.mode == 1) {
            for (auto& v : voices)
                if (v.gate && !v.keyDown) releaseVoice(v);
            return;
        }
        int prevSounding = soundingNote();
        notes.erase(std::remove_if(notes.begin(), notes.end(),
                                   [](const NoteState& n) { return !n.keyDown; }),
                    notes.end());
        afterStackShrink(prevSounding);
    }

    // CC123: solta todas as notas (release normal), mesmo com o pedal
    // apertado; o estado fisico do pedal nao muda, entao notas novas com
    // o pedal ainda apertado continuam sendo sustentadas por ele.
    void allNotesOff() {
        notes.clear();
        for (auto& v : voices) {
            v.keyDown = false;
            if (v.gate) releaseVoice(v);
        }
    }

    // CC120: corte imediato, sem cauda de release: gates e envelopes
    // zerados, ladder/feedback/DC/decimador limpos.
    void allSoundOff() {
        notes.clear();
        for (auto& v : voices) {
            v.gate = false; v.keyDown = false;
            v.filterEnv.kill(); v.ampEnv.kill();
            v.ladder.reset();
        }
        feedbackSample = 0.0;
        currentExtDriveOS = {{0, 0, 0, 0}};
        prevExtRaw = 0.0;
        extHp.reset(); extMidPre.reset(); extMidPost.reset(); extLp.reset();
        dcX = dcY = 0.0;
        std::fill(firState.begin(), firState.end(), 0.0);
        reverb.reset();  // CC120: nem a cauda da mola sobra
    }

    // CC121: bend/mod de volta ao centro/zero (a suavizacao faz a rampa)
    // e pedal solto, liberando o que ele segurava.
    void resetControllers() {
        pitchBendTargetSemis = 0.0;
        modWheelTarget = 0.0;
        setSustainPedal(false);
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

    // Mix de reverb efetivo (suavizado); 0 exato = tanque em bypass.
    double currentReverbMix() const { return reverbMixSm; }

    double processSample(double extInSample = 0.0) {
        // Entrada externa nao-finita (NaN/Inf de outro plugin/host) vira
        // silencio: sem isso ela envenenava o envelope da lampada OVERLOAD
        // (e o feedback) para sempre.
        if (!std::isfinite(extInSample)) extInSample = 0.0;
        // Rodas suavizadas em direcao ao alvo (tau ~4 ms): o degrau de
        // 7 bits do CC1 e o retorno seco da pitch wheel nao clicam, e a
        // volta da mola vira rampa curta.
        pitchBendSemis += (pitchBendTargetSemis - pitchBendSemis) * wheelCoeff;
        modWheel += (modWheelTarget - modWheel) * wheelCoeff;
        // Taper da mod wheel: potenciometro exponencial (audio) ligado ao
        // contrario, curto-circuitando a modulacao (Synthfool/Kevin
        // Lightner); o quadrado aproxima esse taper e da curso util de
        // vibrato. Wheel em 0 = nenhuma modulacao (service manual 5.37:
        // "no modulation should be evident").
        double wheelSq = modWheel * modWheel;
        double baseCents = params.tuneCents + params.masterTuneCents + pitchBendSemis * 100.0;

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
        // Cabo "plugado": sinal externo presente despluga o feedback
        // normalizado e continua desplugado por 2,5 s de silencio (no
        // original, cabo plugado sem sinal tambem nao realimenta).
        if (std::abs(extInSample) > 0.002) extCableHold = 2.5 * sr;
        else if (extCableHold > 0.0) extCableHold -= 1.0;
        double extActivityTarget = extCableHold > 0.0 ? 1.0 : 0.0;
        if (extActivityTarget > extActivity) extActivity = extActivityTarget;
        else extActivity += (extActivityTarget - extActivity)
                          * (1.0 - std::exp(-1.0 / (0.100 * sr)));
        double extRaw = extActivity * extInSample
                      + (1.0 - extActivity) * kExtFeedbackAtten * feedbackSample;
        if (!std::isfinite(extRaw)) extRaw = 0.0;
        // Caminho do original, por subamostra (fonte interpolada):
        // AC coupling -> enfase de medios -> pre de microfone
        // assimetrico -> knob linear -> amplificador de ganho 200
        // assimetrico -> domada pos-clip. A lampada le o drive linear
        // do amplificador (antes do switch): responde desligado.
        double knob = clampd(params.extLevel, 0.0, 1.0);
        for (int sIdx = 0; sIdx < oversampleFactor; ++sIdx) {
            double frac = (sIdx + 1.0) / oversampleFactor;
            double x = prevExtRaw + (extRaw - prevExtRaw) * frac;
            x = extHp.process(x);
            x = extMidPre.process(x);
            x = asymClip(kExtPreGain * x, kExtPreCeilPos, kExtPreCeilNeg);
            double ampIn = knob * kExtAmpGain * x;
            double driveAbs = std::abs(ampIn);
            if (driveAbs > overloadEnv) overloadEnv = driveAbs;
            else overloadEnv += (driveAbs - overloadEnv)
                              * (1.0 - std::exp(-1.0 / (0.150 * osSr)));
            double y = asymClip(ampIn, kExtAmpCeilPos, kExtAmpCeilNeg);
            y = extMidPost.process(y);
            y = extLp.process(y);
            currentExtDriveOS[(size_t)sIdx] = params.extOn ? y : 0.0;
        }
        prevExtRaw = extRaw;
        if (!std::isfinite(overloadEnv)) overloadEnv = 0.0;
        if (!std::isfinite(extActivity)) extActivity = 0.0;
        extVoiceIndex = -1;
        for (int i = 0; i < kMaxVoices; ++i)
            if (voices[(size_t)i].isActive() || voices[(size_t)i].gate) {
                extVoiceIndex = i;
                break;
            }

        double osSum = 0.0;
        for (int s = 0; s < oversampleFactor; ++s) {
            osSum = 0.0;
            for (int i = 0; i < kMaxVoices; ++i) {
                Voice& v = voices[(size_t)i];
                if (v.isActive() || v.gate)
                    osSum += voiceSubsample(v, baseCents, wheelSq,
                                            i == extVoiceIndex, s);
            }
            pushFir(osSum);
        }

        double modeGain = (params.mode == 2) ? 0.75 : (params.mode == 1) ? 0.8 : 1.0;
        double gain = outputGain(params);
        double y = 1.25 * modeGain * decimate() * gain;
        // A-440 no caminho de saida principal: mesmo ganho das vozes
        // (POWER, MAIN OUTPUT e VOLUME principal mandam nele). Ganho
        // suavizado (tau
        // ~5 ms) p/ o switch nao clicar; a fase corre sempre, como um
        // oscilador de referencia livre atras do switch.
        double a440Target = params.a440On ? kA440Level * gain : 0.0;
        a440Gain += (a440Target - a440Gain)
                  * (1.0 - std::exp(-1.0 / (0.005 * sr)));
        a440Phase += 440.0 * std::pow(2.0, params.masterTuneCents / 1200.0) / sr;
        if (a440Phase >= 1.0) a440Phase -= 1.0;
        y += a440Gain * std::sin(2.0 * kPi * a440Phase);
        // Teto suave: acordes/unison/feedback nao estouram, mono fica intacto.
        if (std::abs(y) > 0.9) y = std::tanh(y / 0.9) * 0.9;
        feedbackSample = y;  // tomada depois do volume (truque do feedback)

        // DC blocker com fc constante (~12 Hz; polo calculado no prepare).
        double dc = y - dcX + dcPole * dcY;
        dcX = y; dcY = dc;

        // REVERB de mola (ciclo 5), em paralelo na saida principal:
        // entra o seco pos-volume/pos-DC-blocker (girar o VOLUME manda
        // no envio; o A-440 tambem excita o tanque se o knob estiver
        // aberto) e o retorno soma sem abaixar o seco, como o pot de
        // retorno do Fender. A tomada de feedback (acima) e do seco,
        // ANTES do reverb: o laco external nao inclui a mola, entao
        // feedback maximo + reverb maximo nao realimenta a cauda.
        // POWER/MAIN OUTPUT desligados fecham tambem o retorno (gate
        // suavizado ~5 ms): silencio total, inclusive a cauda.
        // Mix 0 = bypass real: o tanque nem e processado e a saida e a
        // mesma amostra a amostra de antes do ciclo 5 (presets/estado
        // antigos identicos). Ao fechar o knob ate 0, o retorno some
        // com a suavizacao e o tanque e limpo (proxima abertura comeca
        // de tanque vazio, sem cauda congelada).
        double mixTarget = clampd(params.reverbMix, 0.0, 1.0);
        if (!std::isfinite(mixTarget)) mixTarget = 0.0;
        reverbMixSm += (mixTarget - reverbMixSm) * reverbMixCoeff;
        if (mixTarget == 0.0 && reverbMixSm < 1e-4) {
            if (reverbMixSm != 0.0) reverb.reset();
            reverbMixSm = 0.0;
        }
        double gateTarget = (params.powerOn && params.mainOn) ? 1.0 : 0.0;
        reverbGate += (gateTarget - reverbGate)
                    * (1.0 - std::exp(-1.0 / (0.005 * sr)));
        double out = dc;
        // Trim final (Settings): depois do seco, antes do teto; nao
        // alimenta feedback nem envio do reverb. Suavizado ~10 ms.
        double trimTarget = std::pow(10.0, clampd(params.outputGainDb, -24.0, 12.0) / 20.0);
        outputTrimSm += (trimTarget - outputTrimSm)
                      * (1.0 - std::exp(-1.0 / (0.010 * sr)));
        if (reverbMixSm > 0.0) {
            double wet = reverb.process(dc);
            double wetGain = kReverbMaxWetGain
                           * std::pow(reverbMixSm, 1.5) * reverbGate;
            out = dc + wetGain * wet;
        }
        out *= outputTrimSm;
        // Teto final suave DEPOIS do DC blocker (e do retorno do
        // reverb): o diferenciador dele podia passar de 1,0 (1,118
        // medido com feedback maximo) mesmo com o teto de 0,9 antes.
        // Identidade ate 0,9 (carater intacto), assintota em 0,99 --
        // o teto existente vale tambem com reverb no maximo.
        double mag = std::abs(out);
        if (mag > 0.9)
            out = std::copysign(0.9 + 0.09 * std::tanh((mag - 0.9) / 0.09), out);
        if (ecoFadeRemaining > 0 && ecoFadeTotal > 0) {
            double t = 1.0 - (double)ecoFadeRemaining / ecoFadeTotal;
            out *= std::abs(2.0 * t - 1.0);  // dip de 5 ms na troca Eco
            --ecoFadeRemaining;
        }
        if (!std::isfinite(out)) out = 0.0;
        return out;
    }

private:
    // Nota na pilha do mono/unison: velocity propria (fallback e legato
    // usam a dela) e tecla fisicamente segurada ou so pelo pedal.
    struct NoteState { int note; double velocity; bool keyDown; };

    int soundingNote() const {  // mais grave da pilha, -1 se vazia
        int best = -1;
        for (auto& n : notes) if (best < 0 || n.note < best) best = n.note;
        return best;
    }
    double velocityOf(int note) const {
        for (auto& n : notes) if (n.note == note) return n.velocity;
        return 0.9;
    }
    void startMonoVoices(int sounding, double velocity, int count, bool retrigger) {
        for (int i = 0; i < count; ++i) {
            double spread = (count > 1)
                ? params.unisonDetuneCents * (2.0 * i / (count - 1) - 1.0)
                : 0.0;
            startVoice(voices[(size_t)i], sounding, velocity, spread, retrigger);
            voices[(size_t)i].keyDown = true;
        }
    }
    // Depois de tirar notas da pilha (noteOff ou pedal subindo): se a
    // pilha esvaziou, release; se a nota que soa mudou, a proxima assume
    // (com a velocity dela) sem redisparar.
    void afterStackShrink(int prevSounding) {
        int count = (params.mode == 2) ? kUnisonVoices : 1;
        if (notes.empty()) {
            for (int i = 0; i < count; ++i) releaseVoice(voices[(size_t)i]);
            return;
        }
        int sounding = soundingNote();
        if (sounding != prevSounding)
            for (int i = 0; i < count; ++i) {
                voices[(size_t)i].note = sounding;
                voices[(size_t)i].targetFreq = midiToFreq(sounding);
                voices[(size_t)i].velocity = clampd(velocityOf(sounding), 0.0, 1.0);
            }
    }
    void releaseVoice(Voice& v) {
        v.gate = false;
        v.filterEnv.noteOff();
        v.ampEnv.noteOff();
    }
    void markPedalHeld(int note) {  // nota re-disparada so pelo pedal
        if (params.mode == 1) {
            for (auto& v : voices)
                if (v.gate && v.note == note) v.keyDown = false;
        } else {
            for (auto& n : notes)
                if (n.note == note) n.keyDown = false;
            int count = (params.mode == 2) ? kUnisonVoices : 1;
            for (int i = 0; i < count; ++i) voices[(size_t)i].keyDown = false;
        }
    }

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
        v.velocity = clampd(velocity, 0.0, 1.0);  // vale tambem em legato
        if (retrigger) {
            // Sem reset de fase: osciladores free-running, como no original.
            v.filterEnv.setParams(params.filterEnv);
            v.ampEnv.setParams(params.ampEnv);
            v.filterEnv.noteOn();
            v.ampEnv.noteOn();
        }
    }

    double voiceSubsample(Voice& v, double baseCents, double wheelSq,
                          bool isExtVoice = false, int sub = 0) {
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
                double cents = params.tuneCents + params.masterTuneCents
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
            mix += currentExtDriveOS[(size_t)sub];  // external/feedback (1 voz)

        // Saturacao emergente dos niveis do mixer (sem knob de drive):
        // 1 oscilador em 10/10 entra em ~0,5 na tanh (quase limpo [F5]);
        // 2+ fontes acima de ~5/10 empurram a entrada do ladder.
        // Dither inaudivel semeia a auto-oscilacao do filtro.
        double input = 0.5 * mix + 2.0e-5 * (rand01() * 2.0 - 1.0);
        double cutoff = v.baseCutoff;
        if (params.filterModOn)
            cutoff *= std::pow(2.0, kModFilterOctaves * wheelSq * modSig);
        double filtered = v.ladder.process(input, cutoff, v.smoothedRes, osSr);
        double vel = clampd(v.velocity, 0.0, 1.0);
        if (params.velocityCurve == 1) vel = std::sqrt(vel);
        else if (params.velocityCurve == 2) vel = vel * vel;
        double velAmt = params.velocityEnabled ? clampd(params.velocityAmount, 0.0, 1.0) : 0.0;
        double velGain = 1.0 - velAmt + velAmt * vel;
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
        // Niveis do manual de servico: oscilador ~+1 dB e noise
        // -5 +-3 dB na saida (5.8/5.27), ou seja noise ~6 dB abaixo de
        // um oscilador em 10/10, com branco e rosa no MESMO nivel
        // (um trim so p/ as duas cores). Antes da candidata: branco
        // -10,4 dB e rosa -7,4 dB vs. serra (medido, filtro aberto).
        // Curvas: branco com banda analogica (~14 kHz, sem o chiado
        // digital ate o decimador); rosa Kellet com desvio do circuito
        // nas extremas (grave contido ~28 Hz e agudo achatado com uma
        // pitada do branco, como a rede RC real).
        double white = rand01() * 2.0 - 1.0;
        if (!params.noisePink) {
            double& st = v.noiseWhiteLp.y1;
            st += noiseWhiteLpCoeff * (white - st);
            return st * 2.05 * noiseWhiteComp;
        }
        double pink = pinkSample(v.pink, white) + 0.16 * white;
        double hp = noisePinkHpCoeff * (v.noisePinkHpY + pink - v.noisePinkHpX);
        v.noisePinkHpX = pink; v.noisePinkHpY = hp;
        return hp * 1.85 * noisePinkComp;
    }

    // Noise da modulacao: pink quando WHITE esta selecionado no mixer,
    // red (mais escuro, polo ~106 Hz) quando PINK [F5].
    double modNoiseSample(Voice& v) {
        double white = rand01() * 2.0 - 1.0;
        double pink = pinkSample(v.modPink, white) * noisePinkComp;
        if (!params.noisePink) return clampd(pink * 1.4, -1.0, 1.0);
        double c = 1.0 - std::exp(-2.0 * kPi * 106.0 / osSr);
        v.modRed += c * (pink - v.modRed);
        return clampd(v.modRed * 4.0, -1.0, 1.0);
    }

    // Decimador FIR (sinc janelado Blackman), corte ~20 kHz na taxa do host.
    void buildDecimator() { buildDecimatorFor(oversampleFactor, fir); }
    void buildDecimatorFor(int factor, std::vector<double>& coeffs) {
        const int taps = 63;
        coeffs.assign(taps, 0.0);
        auto& fir = coeffs;
        double fc = std::min(20000.0, sr * 0.45) / (sr * factor);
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
    int oversampleFactor = kOversample;  // 4=High, 2=Eco (Settings)
    std::array<Voice, kMaxVoices> voices;
    std::vector<NoteState> notes;  // pilha do mono/unison
    bool sustainPedal = false;     // CC64
    bool havePlayed = false;
    double lastFreq = 0.0;
    uint64_t ageCounter = 0;
    double pitchBendSemis = 0.0, pitchBendTargetSemis = 0.0;
    double modWheel = 0.0, modWheelTarget = 0.0;
    double wheelCoeff = 0.005;     // tau ~4 ms a 48 kHz (prepare recalcula)
    double dcPole = 0.99843;       // fc ~12 Hz a 48 kHz (prepare recalcula)
    double noiseWhiteComp = 1.0, noisePinkComp = 1.0;
    double feedbackSample = 0.0;
    double extActivity = 0.0;     // 0 = sem cabo (feedback), 1 = sinal externo
    double extCableHold = 0.0;    // amostras restantes de "cabo plugado"
    double overloadEnv = 0.0;     // envelope do drive do external input
    std::array<double, 4> currentExtDriveOS{{0, 0, 0, 0}};  // por subamostra
    double prevExtRaw = 0.0;      // interpolacao da fonte p/ oversampling
    Biquad extHp, extMidPre, extMidPost, extLp;  // condicionamento do pre
    double noiseWhiteLpCoeff = 0.35, noisePinkHpCoeff = 0.999;
    int extVoiceIndex = -1;       // voz que recebe o external input
    double dcX = 0.0, dcY = 0.0;
    double a440Phase = 0.0, a440Gain = 0.0;  // tom de referencia (saida)
    SpringReverb reverb;                  // tanque de molas (ciclo 5)
    double reverbMixSm = 0.0;             // mix suavizado (0 = bypass)
    double reverbMixCoeff = 0.001;        // tau ~20 ms (prepare recalcula)
    double reverbGate = 0.0;              // POWER/MAIN sobre o retorno
    double outputTrimSm = 1.0;            // trim final suavizado
    std::vector<double> fir, firState, firHigh, firEco;
    int ecoFadeRemaining = 0, ecoFadeTotal = 0;
    int firPos = 0;
    uint32_t rngState = 0x9E3779B9u;
};

}  // namespace mrm
