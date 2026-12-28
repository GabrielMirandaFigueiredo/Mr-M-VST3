// Medicao + demos A/B do external input e do noise (candidata local).
// Uso: ext_noise_ab <prefixo> <pasta>   (prefixo: antes/depois)
#include "Engine.h"
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
using namespace mrm;
namespace {
constexpr int kSr = 48000;
double rmsRange(const std::vector<float>& x, double a, double b) {
    size_t i0 = (size_t)(a * kSr), i1 = std::min(x.size(), (size_t)(b * kSr));
    double s = 0; for (size_t i = i0; i < i1; ++i) s += (double)x[i] * x[i];
    return std::sqrt(s / std::max<size_t>(1, i1 - i0));
}
double peakRange(const std::vector<float>& x, double a, double b) {
    size_t i0 = (size_t)(a * kSr), i1 = std::min(x.size(), (size_t)(b * kSr));
    double p = 0; for (size_t i = i0; i < i1; ++i) p = std::max(p, (double)std::abs(x[i]));
    return p;
}
// Energia por banda: Welch (FFT 8192, Hann, 50% overlap), PSD somada.
void bands(const std::vector<float>& x, double a, double b, double& low, double& mid, double& high, double& centroid) {
    const int N = 8192;
    size_t i0 = (size_t)(a * kSr), i1 = std::min(x.size(), (size_t)(b * kSr));
    std::vector<double> psd(N / 2, 0.0);
    std::vector<double> re(N), im(N);
    int frames = 0;
    for (size_t start = i0; start + N <= i1; start += N / 2) {
        for (int i = 0; i < N; ++i) {
            double w = 0.5 - 0.5 * std::cos(2 * kPi * i / (N - 1));
            re[i] = x[start + i] * w; im[i] = 0;
        }
        for (int i = 1, j = 0; i < N; ++i) {
            int bit = N >> 1;
            for (; j & bit; bit >>= 1) j ^= bit;
            j ^= bit;
            if (i < j) { std::swap(re[i], re[j]); std::swap(im[i], im[j]); }
        }
        for (int len = 2; len <= N; len <<= 1) {
            double ang = -2 * kPi / len;
            for (int i = 0; i < N; i += len)
                for (int k = 0; k < len / 2; ++k) {
                    double wr = std::cos(ang * k), wi = std::sin(ang * k);
                    int u = i + k, v = u + len / 2;
                    double vr = re[v] * wr - im[v] * wi, vi = re[v] * wi + im[v] * wr;
                    re[v] = re[u] - vr; im[v] = im[u] - vi;
                    re[u] += vr; im[u] += vi;
                }
        }
        for (int k = 1; k < N / 2; ++k) psd[k] += re[k] * re[k] + im[k] * im[k];
        ++frames;
    }
    low = mid = high = centroid = 0; double tot = 0;
    for (int k = 1; k < N / 2; ++k) {
        double f = (double)k * kSr / N, e = psd[k];
        if (f < 250) low += e; else if (f < 2500) mid += e; else high += e;
        centroid += f * e; tot += e;
    }
    if (tot > 0) { low /= tot; mid /= tot; high /= tot; centroid /= tot; }
    (void)frames;
}
double thd(const std::vector<float>& x, double a, double b, double f0) {
    size_t i0 = (size_t)(a * kSr), i1 = std::min(x.size(), (size_t)(b * kSr));
    auto amp = [&](double f) {
        double re = 0, im = 0;
        for (size_t i = i0; i < i1; ++i) {
            double ph = 2 * kPi * f * (double)(i - i0) / kSr;
            re += x[i] * std::cos(ph); im -= x[i] * std::sin(ph);
        }
        return 2.0 * std::sqrt(re * re + im * im) / (double)(i1 - i0);
    };
    double fund = amp(f0), harm = 0;
    for (int h = 2; h <= 10; ++h) { double v = amp(f0 * h); harm += v * v; }
    return fund > 1e-9 ? std::sqrt(harm) / fund : 0.0;
}
bool writeWav(const std::string& path, const std::vector<float>& samples) {
    FILE* f = std::fopen(path.c_str(), "wb"); if (!f) return false;
    auto put32 = [&](uint32_t v) { std::fwrite(&v, 4, 1, f); };
    auto put16 = [&](uint16_t v) { std::fwrite(&v, 2, 1, f); };
    uint32_t dataBytes = (uint32_t)samples.size() * 4;
    std::fwrite("RIFF", 1, 4, f); put32(36 + dataBytes);
    std::fwrite("WAVEfmt ", 1, 8, f); put32(16); put16(1); put16(2);
    put32(kSr); put32(kSr * 4); put16(4); put16(16);
    std::fwrite("data", 1, 4, f); put32(dataBytes);
    for (float s : samples) {
        int16_t v = (int16_t)std::lround(clampd(s, -1.0, 1.0) * 32767.0);
        put16((uint16_t)v); put16((uint16_t)v);
    }
    std::fclose(f); return true;
}
Params basePatch() {
    Params p;
    p.wave = {{(int)Waveform::Saw, (int)Waveform::Saw, (int)Waveform::Square}};
    p.rangeSemis = {{-12, -12, 0}};
    p.oscLevel = {{0.8, 0.8, 0.0}};
    p.cutoffHz = 900; p.resonance = 0.25; p.contourOctaves = 3.0;
    p.filterEnv = {0.003, 0.12, 0.25, 0.12};
    p.ampEnv = {0.003, 0.10, 0.85, 0.10};
    p.volume = 0.8; p.driftCents = 0.0;
    return p;
}
std::vector<float> renderFeedback(double ext, double volume, double seconds = 3.0, double* lamp = nullptr) {
    Params p = basePatch(); p.extOn = true; p.extLevel = ext; p.volume = volume;
    Engine e; e.prepare(kSr); e.setParams(p); e.noteOn(45, 0.9);
    std::vector<float> out((size_t)(seconds * kSr));
    for (auto& s : out) s = (float)e.processSample();
    if (lamp) *lamp = e.overloadLevel();
    return out;
}
std::vector<float> renderExtSine(double ext, double amp, double freq = 220.0, double seconds = 2.0, double* lamp = nullptr) {
    Params p = basePatch();
    p.oscLevel = {{0, 0, 0}}; p.cutoffHz = 12000; p.resonance = 0.0; p.contourOctaves = 0;
    p.ampEnv = {0.003, 0.1, 1.0, 0.1}; p.extOn = true; p.extLevel = ext; p.volume = 0.8;
    Engine e; e.prepare(kSr); e.setParams(p); e.noteOn(57, 0.9);
    std::vector<float> out((size_t)(seconds * kSr));
    for (size_t i = 0; i < out.size(); ++i)
        out[i] = (float)e.processSample(amp * std::sin(2 * kPi * freq * (double)i / kSr));
    if (lamp) *lamp = e.overloadLevel();
    return out;
}
std::vector<float> renderNoise(bool pink, double seconds = 4.0) {
    Params p = basePatch();
    p.oscLevel = {{0, 0, 0}}; p.noiseLevel = 1.0; p.noisePink = pink;
    p.cutoffHz = 16000; p.resonance = 0.0; p.contourOctaves = 0;
    p.ampEnv = {0.003, 0.1, 1.0, 0.1}; p.extLevel = 0.0;
    Engine e; e.prepare(kSr); e.setParams(p); e.noteOn(57, 0.9);
    std::vector<float> out((size_t)(seconds * kSr));
    for (auto& s : out) s = (float)e.processSample();
    return out;
}
std::vector<float> renderOscRef(double seconds = 2.0) {
    Params p = basePatch();
    p.oscLevel = {{1.0, 0, 0}}; p.rangeSemis = {{0, -12, 0}};
    p.cutoffHz = 16000; p.resonance = 0.0; p.contourOctaves = 0;
    p.ampEnv = {0.003, 0.1, 1.0, 0.1}; p.extLevel = 0.0;
    Engine e; e.prepare(kSr); e.setParams(p); e.noteOn(57, 0.9);
    std::vector<float> out((size_t)(seconds * kSr));
    for (auto& s : out) s = (float)e.processSample();
    return out;
}
// Guitarra simulada: acordes dedilhados (harmonicos com decaimento).
double guitarSample(double t) {
    const double notes[] = {82.41, 110.0, 146.83, 196.0, 246.94, 329.63};
    double chordT = std::fmod(t, 2.0);
    int chord = (int)(t / 2.0) % 2;
    double sum = 0;
    for (int n = 0; n < 6; ++n) {
        double lt = chordT - n * 0.07;
        if (lt < 0) continue;
        double f = notes[n] * (chord ? 1.335 : 1.0);  // E -> A aprox.
        double env = std::exp(-lt * 2.2) * std::min(1.0, lt * 300.0);
        for (int h = 1; h <= 8; ++h)
            sum += env * std::sin(2 * kPi * f * h * lt + 0.3 * h) / (h * h);
    }
    return sum * 0.16;
}
// Voz simulada: vogais com formantes (fonte harmonica + ressonancias).
double voiceSample(double t) {
    double f0 = 140.0 + 8.0 * std::sin(2 * kPi * 5.0 * t);
    double seg = std::fmod(t, 3.0);
    double formants[3];
    if (seg < 1.0) { formants[0] = 730; formants[1] = 1090; formants[2] = 2440; }       // a
    else if (seg < 2.0) { formants[0] = 270; formants[1] = 2290; formants[2] = 3010; }  // i
    else { formants[0] = 300; formants[1] = 870; formants[2] = 2240; }                  // u
    double env = std::min(1.0, std::fmod(t, 1.0) * 20.0) * std::min(1.0, (1.0 - std::fmod(t, 1.0)) * 10.0 + 0.2);
    double sum = 0;
    for (int h = 1; h <= 40; ++h) {
        double f = f0 * h, g = 1.0 / h;
        for (double fm : formants) g += 2.2 * std::exp(-std::pow((f - fm) / 180.0, 2.0)) / h;
        sum += g * std::sin(2 * kPi * f * t);
    }
    return sum * 0.045 * env;
}
std::vector<float> renderExternalDemo(bool voice) {
    // 4 trechos de 3 s: ext 2/5/7/10, nota segurada, filtro abrindo.
    std::vector<float> out;
    const double levels[] = {0.2, 0.5, 0.7, 1.0};
    for (double ext : levels) {
        Params p = basePatch();
        p.oscLevel = {{0, 0, 0}}; p.cutoffHz = 5000; p.resonance = 0.15; p.contourOctaves = 0;
        p.ampEnv = {0.01, 0.2, 1.0, 0.2}; p.extOn = true; p.extLevel = ext; p.volume = 0.8;
        Engine e; e.prepare(kSr); e.setParams(p); e.noteOn(57, 0.9);
        for (int i = 0; i < 3 * kSr; ++i) {
            double t = (double)i / kSr;
            double in = voice ? voiceSample(t) : guitarSample(t);
            out.push_back((float)e.processSample(in));
        }
    }
    return out;
}
}  // namespace

int main(int argc, char** argv) {
    std::string prefix = argc > 1 ? argv[1] : "antes";
    std::string dir = argc > 2 ? argv[2] : ".";
    std::printf("== %s ==\n", prefix.c_str());
    std::printf("FEEDBACK (patch base, nota 45, VOLUME 8): ext RMS pico lampada graves%% medios%% agudos%% centroideHz\n");
    for (double ext : {0.0, 0.2, 0.3, 0.5, 0.7, 1.0}) {
        double lamp; auto x = renderFeedback(ext, 0.8, 3.0, &lamp);
        double lo, mi, hi, ce; bands(x, 1.0, 3.0, lo, mi, hi, ce);
        std::printf("  %.1f %.4f %.3f %.2f %.1f %.1f %.1f %.0f\n", ext * 10,
                    rmsRange(x, 1, 3), peakRange(x, 1, 3), lamp, lo * 100, mi * 100, hi * 100, ce);
    }
    std::printf("FEEDBACK VOLUME 6 vs 10 (ext 5 e 10):\n");
    for (double vol : {0.6, 1.0}) for (double ext : {0.5, 1.0}) {
        double lamp; auto x = renderFeedback(ext, vol, 3.0, &lamp);
        std::printf("  vol %.0f ext %.0f RMS %.4f pico %.3f lampada %.2f\n", vol * 10, ext * 10,
                    rmsRange(x, 1, 3), peakRange(x, 1, 3), lamp);
    }
    std::printf("EXTERNO senoide 220 Hz amp 0,05 (guitarra) e 0,7 (linha): ext RMS THD%% lampada\n");
    for (double amp : {0.05, 0.7}) for (double ext : {0.2, 0.3, 0.5, 0.7, 1.0}) {
        double lamp; auto x = renderExtSine(ext, amp, 220, 2.0, &lamp);
        std::printf("  amp %.2f ext %.0f RMS %.4f THD %.2f lampada %.2f\n", amp, ext * 10,
                    rmsRange(x, 1, 2), thd(x, 1, 2, 220) * 100, lamp);
    }
    auto osc = renderOscRef();
    double oscRms = rmsRange(osc, 0.5, 2.0);
    std::printf("NOISE 10/10 filtro aberto vs osc serra 10/10 (RMS osc %.4f):\n", oscRms);
    for (bool pink : {false, true}) {
        auto x = renderNoise(pink);
        double lo, mi, hi, ce; bands(x, 0.5, 4.0, lo, mi, hi, ce);
        double r = rmsRange(x, 0.5, 4.0);
        std::printf("  %s RMS %.4f (%+.1f dB vs osc) pico %.3f graves%% %.1f medios%% %.1f agudos%% %.1f centroide %.0f\n",
                    pink ? "pink " : "white", r, 20 * std::log10(r / oscRms),
                    peakRange(x, 0.5, 4.0), lo * 100, mi * 100, hi * 100, ce);
    }
    // Demos (sem normalizacao individual: comparacao A/B honesta).
    {
        std::vector<float> fb;
        for (double ext : {0.0, 0.3, 0.5, 0.7, 1.0}) {
            auto seg = renderFeedback(ext, 0.8, 2.5);
            fb.insert(fb.end(), seg.begin(), seg.end());
        }
        writeWav(dir + "/" + prefix + "-feedback.wav", fb);
        writeWav(dir + "/" + prefix + "-externo-guitarra.wav", renderExternalDemo(false));
        writeWav(dir + "/" + prefix + "-externo-voz.wav", renderExternalDemo(true));
        std::vector<float> nz;
        for (bool pink : {false, true}) {
            auto seg = renderNoise(pink, 3.0);
            nz.insert(nz.end(), seg.begin(), seg.end());
        }
        writeWav(dir + "/" + prefix + "-noise.wav", nz);
        std::printf("demos gravadas em %s (%s-*.wav)\n", dir.c_str(), prefix.c_str());
    }
    return 0;
}
