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
// External input: ganho do caminho (pre-amplificador de ganho alto no
// original; service manual 2.2.8: volume -> amplificador de ganho 200 ->
// switch do mixer, com o driver da lampada OVERLOAD tomado dessa saida).
// O pre-amplificador satura: drive linear extLevel (0..1) * kExtGain *
// fonte, depois teto suave kExtCeil * tanh(drive/kExtCeil) em unidades do
// mixer (1 oscilador em 10/10 vale ~1,0). Calibracao medida (nota 45,
// patch de fabrica, RMS 1-5 s): com kExtGain=1,5 linear o feedback era
// modesto demais (RMS 0,152 -> 0,180 em 5/10 -> 0,223 em 10/10, pico
// quase parado) e o sinal externo limpo demais (senoide 0,7 de pico em
// 10/10: RMS 0,20, THD 0,4%). Com 4,0 + teto 1,7: feedback RMS 0,203 /
// 0,257 / 0,321 / 0,405 em 3/5/7/10 (obvio ja no meio do curso, grito
// controlado no topo, pico <= 0,99 pelo teto de saida; auto-sustenta sem
// oscilador so de ~7/10 para cima com filtro aberto) e a senoide
// externa satura como um pre-amplificador de verdade (THD ~1,8% em 3/10,
// ~4,5% em 5/10, ~13% em 10/10). O caminho e acoplado em AC (high-pass
// ~12 Hz, como os capacitores do original): sem isso, ganho alto no laco
// de feedback travava em DC (saida saturada constante, som sumindo apos
// o DC blocker) em vez de saturar musicalmente.
constexpr double kExtGain = 4.0;
constexpr double kExtCeil = 1.7;
// Limiar da lampada OVERLOAD, nas mesmas unidades do drive linear
// (depois do volume, antes do switch e da saturacao, como no original:
// a lampada responde mesmo com o switch do mixer desligado e indica o
// pre-amplificador entrando em clipping). Service manual 2.2.9: acende a
// ~1,2 V na saida do amplificador e fica acesa por um tempo (envelope com
// release). Aqui: envelope de |extLevel*kExtGain*fonte| >= 0,80 acende;
// ex.: fonte externa de 0,7 de pico acende a partir de ~2,9/10 no volume
// (onde o THD comeca, ~1,8%), feedback no patch de fabrica pisca entre
// 3/10 e 5/10 (subir o volume ate a lampada piscar nos picos, como manda
// o manual do proprietario).
constexpr double kOverloadThreshold = 0.80;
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
    uint64_t age = 0;
    bool isActive() const { return ampEnv.isActive(); }
};

// ---------------------------------------------------------------- reverb
// Tanque de molas (spring) tipo amplificador Fender (ciclo 5): 3 molas
// em paralelo com tempos de ida diferentes, cada uma um laco de atraso
// com realimentacao, amortecimento passa-baixas no laco (brilho que
// escurece a cada reflexao) e uma cadeia de allpasses dispersivos em
// serie DENTRO do laco -- e a dispersao que faz o "drip"/chirp metalico:
// o atraso de grupo dos allpasses (g > 0) e maior nos graves, entao num
// transiente os agudos chegam primeiro e os graves depois (chirp
// descendente), e cada reflexao atravessa a cadeia de novo, espalhando
// mais. Entrada condicionada como o tanque real (passa-altas ~160 Hz,
// passa-baixas ~5,2 kHz: o tanque nao reproduz nem sub nem brilho de
// estudio). Decay medio: RT60 alvo ~1,9-2,5 s por mola (ganho de laco
// calculado do tempo de ida e volta real, em qualquer sample rate).
// Sem alocacao no process: buffers nascem no prepare(). Estabilidade:
// |fb| < 1, allpass tem magnitude 1 e o passa-baixas so atenua, logo o
// laco e contrativo em qualquer frequencia; estados minusculos sao
// zerados (sem denormal) e qualquer nao-finito limpa a mola.
class SpringReverb {
public:
    void prepare(double sampleRate) {
        sr = sampleRate;
        // Condicionamento de entrada (1 polo cada).
        inHpCoeff = std::exp(-2.0 * kPi * 160.0 / sr);
        inLpCoeff = 1.0 - std::exp(-2.0 * kPi * 5200.0 / sr);
        // Molas: tempos de ida incommensuraveis (sem eco harmonico),
        // RT60 e peso proprios. Atrasos dos allpasses dispersivos em
        // ms, diferentes por mola/estagio (dispersao nao periodica).
        struct Spec { double delayMs, rt60, weight, inGain;
                      std::array<double, 5> apMs; double apG; double dampHz; };
        static const Spec specs[kSprings] = {
            {31.7, 2.45, 1.00, 1.00, {{0.61, 0.43, 0.29, 0.19, 0.11}}, 0.62, 3900.0},
            {39.3, 2.15, 0.85, 0.90, {{0.53, 0.37, 0.23, 0.17, 0.09}}, 0.58, 3500.0},
            {47.9, 1.85, 0.70, 0.80, {{0.71, 0.47, 0.31, 0.13, 0.07}}, 0.66, 3100.0},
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
            double apGroupMs = 0.0;  // atraso de grupo medio da cadeia
            for (int a = 0; a < 5; ++a) {
                int d = std::max(2, (int)std::lround(sp.apMs[(size_t)a] * 0.001 * sr));
                s.aps[(size_t)a].buf.assign((size_t)d, 0.0);
                s.aps[(size_t)a].pos = 0;
                // g varia um pouco por estagio: dispersao menos regular.
                s.aps[(size_t)a].g = sp.apG - 0.03 * a;
                apGroupMs += sp.apMs[(size_t)a];
            }
            // Ganho do laco p/ o RT60 alvo: fb^(RT60/Tvolta) = 1e-3.
            double roundTripSec = (sp.delayMs + apGroupMs) * 0.001;
            s.fb = std::pow(10.0, -3.0 * roundTripSec / sp.rt60);
        }
        outNorm = 1.0 / weightSum;
        reset();
    }

    void reset() {
        for (auto& s : springs) {
            std::fill(s.line.begin(), s.line.end(), 0.0);
            s.pos = 0;
            s.dampState = 0.0;
            for (auto& ap : s.aps) {
                std::fill(ap.buf.begin(), ap.buf.end(), 0.0);
                ap.pos = 0;
            }
        }
        inHpX = inHpY = inLpState = 0.0;
    }

    // Uma amostra: entra o sinal seco (pos-volume), sai so o molhado
    // (sem o seco; quem mistura e o motor). Nivel calibrado p/ o ganho
    // de mix do motor (kReverbMaxWetGain): ver docs/ciclo5-reverb.md.
    double process(double in) {
        if (!std::isfinite(in)) in = 0.0;
        // Transdutor de entrada: banda do tanque.
        double hp = inHpCoeff * (inHpY + in - inHpX);
        inHpX = in; inHpY = hp;
        inLpState += inLpCoeff * (hp - inLpState);
        double drive = inLpState;
        if (!std::isfinite(drive)) { reset(); return 0.0; }

        double wet = 0.0;
        for (auto& s : springs) {
            double delayed = s.line[(size_t)s.pos];
            // Amortecimento: cada reflexao volta mais escura.
            s.dampState += s.dampCoeff * (delayed - s.dampState);
            double dispersed = s.dampState;
            for (auto& ap : s.aps) dispersed = ap.process(dispersed);
            double write = s.inGain * drive + s.fb * dispersed;
            if (!std::isfinite(write)) write = 0.0;
            if (std::abs(write) < 1e-15) write = 0.0;  // sem denormal
            s.line[(size_t)s.pos] = write;
            s.pos = (s.pos + 1) % (int)s.line.size();
            // Saida pos-dispersao: ja a primeira chegada tem o chirp.
            wet += s.weight * dispersed;
        }
        wet *= outNorm;
        return std::isfinite(wet) ? wet : 0.0;
    }

private:
    static constexpr int kSprings = 3;
    struct Allpass {
        std::vector<double> buf;
        int pos = 0;
        double g = 0.6;
        // Schroeder: w = x + g*w[n-D]; y = w[n-D] - g*w. |H| = 1.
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
        std::array<Allpass, 5> aps;
        double fb = 0.85, weight = 1.0, inGain = 1.0;
        double dampCoeff = 0.4, dampState = 0.0;
    };
    std::array<Spring, kSprings> springs;
    double sr = 48000.0;
    double inHpCoeff = 0.98, inLpCoeff = 0.5;
    double inHpX = 0.0, inHpY = 0.0, inLpState = 0.0;
    double outNorm = 0.4;
};

// Ganho maximo do retorno molhado (mix = 1) e curva do knob: mistura
// em paralelo (o seco nunca abaixa, como o pot REVERB do Fender, que e
// nivel de retorno) com taper ~audio: wet = kReverbMaxWetGain *
// mix^1,5. Calibrado por medicao (docs/ciclo5-reverb.md): no maximo o
// molhado sustentado fica abaixo do seco (nao lava o timbre) e a cauda
// pos note-off e claramente audivel.
constexpr double kReverbMaxWetGain = 0.62;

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
        // DC blocker com fc constante (~12 Hz) em qualquer sample rate.
        // Ate a v0.7 o polo era fixo (0,995/amostra): fc subia com o SR e
        // cortava os graves em 96/192 kHz (-2,4/-6,7 dB medidos em 65 Hz).
        dcPole = std::exp(-2.0 * kPi * 12.0 / sr);
        // Acoplamento AC do external input: mesmo fc (~12 Hz), qualquer SR.
        extHpCoeff = std::exp(-2.0 * kPi * 12.0 / sr);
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
        double srRatio = sr / 48000.0;
        noiseWhiteComp = std::pow(srRatio, 0.68);
        noisePinkComp = std::pow(srRatio, 0.062);
        // Reverb de mola: buffers/coeficientes p/ este sample rate
        // (atrasos em ms e RT60 constantes entre 44,1 e 192 kHz) e
        // suavizacao do knob REVERB (tau ~20 ms, sem zipper).
        reverb.prepare(sr);
        reverbMixCoeff = 1.0 - std::exp(-1.0 / (0.020 * sr));
        buildDecimator();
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
        overloadEnv = 0.0;
        currentExtDrive = 0.0;
        extHpX = extHpY = 0.0;
        extVoiceIndex = -1;
        std::fill(firState.begin(), firState.end(), 0.0);
        firPos = 0;
        reverb.reset();
        reverbMixSm = 0.0;   // nasce em bypass exato (default 0)
        reverbGate = 0.0;    // sobe em ~5 ms se POWER/MAIN ligados
    }

    void setParams(const Params& p) {
        if (p.mode == params.mode) { params = p; return; }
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
    void setPitchBend(double semis) { pitchBendTargetSemis = clampd(semis, -7.0, 7.0); }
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
        currentExtDrive = 0.0;
        extHpX = extHpY = 0.0;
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
        double extRaw = extActivity * extInSample
                      + (1.0 - extActivity) * feedbackSample;
        // Acoplamento AC (~12 Hz): bloqueia DC da fonte externa e impede
        // o laco de feedback de travar em DC saturado com ganho alto
        // (sem ele, subir o ganho so fazia o som sumir no DC blocker).
        double extSource = extHpCoeff * (extHpY + extRaw - extHpX);
        extHpX = extRaw;
        extHpY = extSource;
        if (!std::isfinite(extSource)) { extSource = 0.0; extHpX = extHpY = 0.0; }
        // Pre-amplificador: ganho alto com saturacao suave (teto tanh).
        // O drive linear alimenta a lampada; o saturado entra no mixer.
        double extLin = clampd(params.extLevel, 0.0, 1.0) * kExtGain * extSource;
        double extDrive = kExtCeil * std::tanh(extLin / kExtCeil);
        // Lampada OVERLOAD: envelope do drive linear depois do volume,
        // antes do switch e da saturacao (responde com o switch
        // desligado, como no original); release ~150 ms ("held for a
        // suitable period").
        double driveAbs = std::abs(extLin);
        if (driveAbs > overloadEnv) overloadEnv = driveAbs;
        else overloadEnv += (driveAbs - overloadEnv)
                          * (1.0 - std::exp(-1.0 / (0.150 * sr)));
        if (!std::isfinite(overloadEnv)) overloadEnv = 0.0;
        if (!std::isfinite(extActivity)) extActivity = 0.0;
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
        // (POWER, MAIN OUTPUT e VOLUME principal mandam nele). Ganho
        // suavizado (tau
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
        if (reverbMixSm > 0.0) {
            double wet = reverb.process(dc);
            double wetGain = kReverbMaxWetGain
                           * std::pow(reverbMixSm, 1.5) * reverbGate;
            out = dc + wetGain * wet;
        }
        // Teto final suave DEPOIS do DC blocker (e do retorno do
        // reverb): o diferenciador dele podia passar de 1,0 (1,118
        // medido com feedback maximo) mesmo com o teto de 0,9 antes.
        // Identidade ate 0,9 (carater intacto), assintota em 0,99 --
        // o teto existente vale tambem com reverb no maximo.
        double mag = std::abs(out);
        if (mag > 0.9)
            out = std::copysign(0.9 + 0.09 * std::tanh((mag - 0.9) / 0.09), out);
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
        // Ganho da fonte de ruido no mixer. Ate a v0.7 o noise em 10/10
        // media RMS ~0,031 (branco, filtro aberto, volume 0,8) contra
        // ~0,26 de um oscilador -- e ~0,011 no cutoff de fabrica (900 Hz):
        // inaudivel nas condicoes provaveis de teste, com o switch e o
        // volume do noise vindo desligados/zerados de fabrica (fiel ao
        // original, mantido). O nivel absoluto noise vs. osciladores nao
        // tem medicao em fonte primaria (docs/referencias-sonoras.md), e
        // no original o noise em 10/10 e uma fonte plena do mixer,
        // comparavel a um oscilador: +4 dB de calibracao (x1,6) nas duas
        // cores, sem mexer em defaults nem no noise de modulacao.
        constexpr double kNoiseGain = 1.6;
        double white = rand01() * 2.0 - 1.0;
        if (!params.noisePink) return white * 0.7 * kNoiseGain * noiseWhiteComp;
        return pinkSample(v.pink, white) * kNoiseGain * noisePinkComp;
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
    double overloadEnv = 0.0;     // envelope do drive do external input
    double currentExtDrive = 0.0; // drive saturado deste sample (0 se switch off)
    double extHpCoeff = 0.99843;  // acoplamento AC ~12 Hz (prepare recalcula)
    double extHpX = 0.0, extHpY = 0.0;  // estado do high-pass do external input
    int extVoiceIndex = -1;       // voz que recebe o external input
    double dcX = 0.0, dcY = 0.0;
    double a440Phase = 0.0, a440Gain = 0.0;  // tom de referencia (saida)
    SpringReverb reverb;                  // tanque de molas (ciclo 5)
    double reverbMixSm = 0.0;             // mix suavizado (0 = bypass)
    double reverbMixCoeff = 0.001;        // tau ~20 ms (prepare recalcula)
    double reverbGate = 0.0;              // POWER/MAIN sobre o retorno
    std::vector<double> fir, firState;
    int firPos = 0;
    uint32_t rngState = 0x9E3779B9u;
};

}  // namespace mrm
