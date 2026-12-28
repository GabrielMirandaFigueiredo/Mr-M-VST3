#include "PluginEditor.h"
#include "BinaryData.h"

#include <mutex>
#include <thread>
#if JUCE_LINUX
 #include <dlfcn.h>
#endif

// Versao do plugin: JucePlugin_VersionString vem do project(... VERSION)
// do CMake (fonte unica; build/version.txt sai da mesma). O fallback so
// existe p/ compilar o editor fora do alvo do plugin sem a definicao --
// snapshot/editor_test recebem a definicao do CMake com o mesmo valor.
#ifndef JucePlugin_VersionString
 #define JucePlugin_VersionString "dev"
#endif

using namespace juce;

namespace {
const Colour kPanel{0xff3d3d3d};
const Colour kPanelDark{0xff333333};
const Colour kCream{0xffe9e2d1};  // branco-creme de serigrafia gasta (ciclo 4)
const Colour kPaper{0xfff7f5ef};
// Codigo de cores dos rockers do vintage (docs/referencias-visuais.md §2):
// laranja = modulacao, azul = audio, branco = performance, preto = power.
// Ciclo 4 (juiz 3): base = tom MEDIO da face; o sombreamento e
// MULTIPLICATIVO (plasticTexture), entao a metade saliente amostra
// ~0,97x a base sem lavar o matiz. Laranja: saliente ~#EB641F
// (B~31, dentro de #E85A1E-#F07020 do dossie; no ciclo 3 o sheen
// branco elevava o B a 37-55). Azul: saliente ~#7FA3B0, o azul-
// ardosia vintage do dossie §2.2 (ciclo 3: #8AB6BF, ciano palido).
const Colour kOrange{0xfff96a1e};       // laranja vivo do mockup v0.7.1
const Colour kSwitchBlue{0xff5d8fb4};   // azul do mockup v0.7.1 (mais saturado)
const Colour kSwitchWhite{0xffe8e4da};  // branco levemente creme
const Colour kSwitchBlack{0xff242427};

float noise1(int i) {  // pseudo-aleatorio deterministico 0..1
    uint32_t h = (uint32_t)i * 2654435761u;
    h ^= h >> 13; h *= 1274126177u; h ^= h >> 16;
    return (float)(h % 10000) / 10000.0f;
}

// --- Ruido de valor deterministico p/ texturas de material (ciclo 3) ---
// Semente fixa: mesma textura a cada repaint/screenshot (md5 estavel).
float latticeHash(int ix, int iy, int seed) {
    uint32_t h = (uint32_t)(ix * 374761393 + iy * 668265263 + seed * 1442695041);
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return (float)(h % 10000) / 10000.0f;
}
float valueNoise(float x, float y, int seed) {
    int ix = (int)std::floor(x), iy = (int)std::floor(y);
    float fx = x - (float)ix, fy = y - (float)iy;
    float sx = fx * fx * (3.0f - 2.0f * fx);
    float sy = fy * fy * (3.0f - 2.0f * fy);
    float a = latticeHash(ix, iy, seed), b = latticeHash(ix + 1, iy, seed);
    float c = latticeHash(ix, iy + 1, seed), d = latticeHash(ix + 1, iy + 1, seed);
    return a + (b - a) * sx + (c - a) * sy + (a - b - c + d) * sx * sy;
}
float clamp01(float v) { return jlimit(0.0f, 1.0f, v); }

// Smoothstep entre a (0) e b (1), em qualquer ordem (jack PHONES).
float smooth01(float a, float b, float v) {
    float t = clamp01((v - a) / (b - a));
    return t * t * (3.0f - 2.0f * t);
}

// (Ciclo 3: madeira procedural da barra removida -- a barra usa o
// gradiente radial do estudio novo; gabinete/teclado vem do fundo.)

// Serigrafia vintage (ciclo 4, juiz 3: sans generica grande/espacada
// lia "UI desenhada"). A serigrafia original e grotesca tipo
// Helvetica/Univers: levemente condensada, peso regular, tracking
// curto. Sem embutir fonte (portabilidade VST3/Windows), aproximamos
// com escala horizontal 0,90 sobre a sans do sistema + tamanhos um
// degrau menores nos titulos/rotulos (ver paint/addKnob/addSwitch).
// Agentes 1/2: usar font() sempre (nunca Font direto) p/ manter o
// mesmo estilo em escalas/simbolos/ON; numeral de escala ~7,5-8 px,
// rotulo 8-8,5, titulo de secao 15, subtitulo 10-11.
Font font(float size, bool bold = false, bool italic = false) {
    auto opts = FontOptions(size);
    if (bold && italic) opts = opts.withStyle("Bold Italic");
    else if (bold) opts = opts.withStyle("Bold");
    else if (italic) opts = opts.withStyle("Italic");
    Font f(opts);
    f.setHorizontalScale(0.90f);
    return f;
}

// Semente fixa por knob (hash do id): desgaste identico a cada repaint.
int knobSeed(const String& id) {
    int h = 7;
    for (auto c : id) h = h * 31 + (int)c;
    return h & 0x3fffff;
}
float rnd01(int seed, int i) { return noise1(seed * 131 + i * 977 + 17); }

// Arco no convencao do painel: angulo 0 = 12h, positivo = horario.
Path arcPath(Point<float> centre, float r, float a0, float a1) {
    Path path;
    const int steps = jmax(4, (int)(std::abs(a1 - a0) * 24.0f));
    for (int i = 0; i <= steps; ++i) {
        auto pt = centre.getPointOnCircumference(r, a0 + (a1 - a0) * (float)i / (float)steps);
        if (i == 0) path.startNewSubPath(pt); else path.lineTo(pt);
    }
    return path;
}


// ------------------------------------------------------------------
// Assets 3D embutidos (BinaryData): fundo renderizado (Otto/Luzia) +
// filmstrips/sprites (Vera), contrato em docs/3d-agente-2-vera.md.
// Carregados uma unica vez (static) e reutilizados em todos os
// repaints; o desenho e drawImage de sub-retangulo com escala -- sem
// textura procedural por repaint. A cena do fundo e 1280x824 (abaixo
// da barra de 36); o painel logico 1280x760 entra escalado a 0,925 em
// (48,70) do canvas, o que mapeia painel/teclado/fendas/plaqueta do
// fundo exatamente sobre as posicoes logicas existentes (conferido:
// painel logico (26,48)-(1254,360) -> cena (72,78)-(1208,367)).
struct PanelAssets {
    Image fundo;
    // [continuo/seletor/frequency][variante A/B] (ciclo 3 da Vera:
    // duas variantes por tipo p/ quebrar o clone entre vizinhos).
    Image knob[3][2];
    Image rocker[4][2];  // [laranja/azul/branco/preto][h/v]
    Image roda, ledOverload, ledPower;
    Image modeBotao;  // ciclo 4: 2 quadros 180x84 (apagado/aceso)
};

// Ciclo 2 dos sprites (Vera): a sombra ja nasce com alpha 0 na borda
// do quadro (medido: media e pico 0), entao a janela eliptica que o
// ciclo 1 aplicava na carga dos knobs saiu -- ela so comeria sombra
// legitima dos sprites novos.

const PanelAssets& panelAssets() {
    static const PanelAssets assets = [] {
        PanelAssets a;
        auto load = [](const char* data, int size) {
            return ImageCache::getFromMemory(data, (size_t)size);
        };
        a.fundo = load(BinaryData::fundo_jpg, BinaryData::fundo_jpgSize);
        a.knob[0][0] = load(BinaryData::knob_continuo_png,
                            BinaryData::knob_continuo_pngSize);
        a.knob[0][1] = load(BinaryData::knob_continuo_b_png,
                            BinaryData::knob_continuo_b_pngSize);
        a.knob[1][0] = load(BinaryData::knob_seletor_png,
                            BinaryData::knob_seletor_pngSize);
        a.knob[1][1] = load(BinaryData::knob_seletor_b_png,
                            BinaryData::knob_seletor_b_pngSize);
        a.knob[2][0] = load(BinaryData::knob_frequency_png,
                            BinaryData::knob_frequency_pngSize);
        a.knob[2][1] = load(BinaryData::knob_frequency_b_png,
                            BinaryData::knob_frequency_b_pngSize);
        a.rocker[0][0] = load(BinaryData::rocker_laranja_h_png, BinaryData::rocker_laranja_h_pngSize);
        a.rocker[0][1] = load(BinaryData::rocker_laranja_v_png, BinaryData::rocker_laranja_v_pngSize);
        a.rocker[1][0] = load(BinaryData::rocker_azul_h_png, BinaryData::rocker_azul_h_pngSize);
        a.rocker[1][1] = load(BinaryData::rocker_azul_v_png, BinaryData::rocker_azul_v_pngSize);
        a.rocker[2][0] = load(BinaryData::rocker_branco_h_png, BinaryData::rocker_branco_h_pngSize);
        a.rocker[2][1] = load(BinaryData::rocker_branco_v_png, BinaryData::rocker_branco_v_pngSize);
        a.rocker[3][0] = load(BinaryData::rocker_preto_h_png, BinaryData::rocker_preto_h_pngSize);
        a.rocker[3][1] = load(BinaryData::rocker_preto_v_png, BinaryData::rocker_preto_v_pngSize);
        a.roda = load(BinaryData::roda_png, BinaryData::roda_pngSize);
        a.modeBotao = load(BinaryData::mode_botao_png, BinaryData::mode_botao_pngSize);
        a.ledOverload = load(BinaryData::led_overload_png, BinaryData::led_overload_pngSize);
        a.ledPower = load(BinaryData::led_power_png, BinaryData::led_power_pngSize);
        return a;
    }();
    return assets;
}

// Desenha um quadro de filmstrip (grade cols x linhas, quadros fw x fh)
// esticado para o retangulo destino, com opacidade opcional (crossfade
// da roda/LED). setOpacity(1) antes: drawImage herda o alfa do ultimo
// setColour (armadilha conhecida deste arquivo).
void drawSpriteFrame(Graphics& g, const Image& sheet, int frame, int cols,
                     int fw, int fh, Rectangle<float> dest, float opacity = 1.0f) {
    if (!sheet.isValid() || opacity <= 0.001f) return;
    int sx = (frame % cols) * fw, sy = (frame / cols) * fh;
    g.setOpacity(opacity);
    g.drawImage(sheet,
                (int)std::round(dest.getX()), (int)std::round(dest.getY()),
                (int)std::round(dest.getWidth()), (int)std::round(dest.getHeight()),
                sx, sy, fw, fh, false);
    g.setOpacity(1.0f);
}

// Jack 1/4" (footswitch GLIDE/DECAY e PHONES), por pixel e cacheado
// (ciclo 4, juiz 3: "porca hexagonal regular = cartoon a 300%";
// PHONES "donut metalico grosso"). Peca real: arruela sob a porca,
// porca hexagonal de cantos GASTOS (raio irregular por vertice) com
// chanfro que pega luz conforme a orientacao -- sem facetas-raio
// desenhadas do centro --, bucha cilindrica, parede interna e furo
// profundo. PHONES: aro redondo FINO com sulco entre arruela e
// bucha (nao donut). Escovado/tarnish irregulares, multiplicativos.
// `bright` 0 = metal escuro hexagonal (footswitch), 1 = prateado
// redondo fino (PHONES, O 23 px).
void drawJack(Graphics& g, Point<float> c, float R, int seed, float bright) {
    const bool hex = bright < 0.5f;
    const int ss = 3;
    const int sizePx = (int)std::ceil(R * 2.0f) + 4;
    static std::map<long long, Image> cache;
    long long key = ((long long)seed << 12) | ((long long)sizePx << 2) | (hex ? 1 : 0);
    auto it = cache.find(key);
    Image img;
    if (it != cache.end()) {
        img = it->second;
    } else {
        img = Image(Image::ARGB, sizePx * ss, sizePx * ss, true);
        Image::BitmapData bmp(img, Image::BitmapData::writeOnly);
        const float ctr = sizePx * 0.5f;
        const float rot = rnd01(seed, 610) * 1.047f;  // orientacao da porca
        // Raios dos vertices levemente irregulares (peca estampada/gasta).
        float vertR[6];
        for (int i = 0; i < 6; ++i)
            vertR[i] = R * (1.005f + 0.04f * rnd01(seed, 640 + i));
        // Metal base: escuro (footswitch) x prateado (phones), quente.
        float baseLum = hex ? 0.365f : 0.50f;
        float tarnU = rnd01(seed, 611), tarnV = rnd01(seed, 612);
        for (int y = 0; y < sizePx * ss; ++y) {
            auto* row = bmp.getLinePointer(y);
            for (int x = 0; x < sizePx * ss; ++x) {
                float px = ((float)x + 0.5f) / (float)ss - ctr;
                float py = ((float)y + 0.5f) / (float)ss - ctr;
                float r = std::sqrt(px * px + py * py);
                float theta = std::atan2(py, px);  // 0 = direita, horario
                // Luz do alto-esquerda: direcao p/ a luz em (cos,sin).
                float facing = std::cos(theta + 2.356f);  // 1 = voltado p/ luz
                float lum = 0.0f, alpha = 0.0f;
                float warm = 0.0f;  // tarnish quente
                // Raio da porca na direcao theta (hexagono gasto ou circulo).
                float nutR;
                if (hex) {
                    float a = std::fmod(theta - rot + 6.2832f, 6.2832f);
                    int seg = (int)(a / 1.0472f) % 6;
                    float fa = a - (float)seg * 1.0472f - 0.5236f;  // -30..30 graus
                    float apothem = 0.5f * (vertR[seg] + vertR[(seg + 1) % 6]) * 0.866f;
                    nutR = apothem / std::cos(fa);
                    // Cantos gastos: arredonda o raio perto dos vertices.
                    float corner = smooth01(0.30f, 0.5236f, std::abs(fa));
                    nutR *= 1.0f - 0.055f * corner * corner;
                } else {
                    nutR = R * (0.985f + 0.012f * std::sin(theta * 3.0f + (float)seed));
                }
                float holeR = R * 0.43f;
                float bushR = R * (hex ? 0.60f : 0.58f);
                if (r < R * 1.02f) {  // arruela sob a porca
                    alpha = clamp01((R * 1.02f - r) * 1.8f + 0.5f);
                    lum = baseLum * (0.46f + 0.22f * (0.5f + 0.5f * facing));
                    lum *= 1.0f - 0.38f * smooth01(R * 0.95f, R * 1.02f, r);
                }
                if (r < nutR) {  // face da porca/aro
                    alpha = jmax(alpha, clamp01((nutR - r) * 1.8f + 0.5f));
                    // Face plana com leve inclinacao p/ a luz + chanfro
                    // externo orientado (brilha do lado da luz, sombra
                    // no oposto) -- volume sem facetas desenhadas.
                    lum = baseLum * (0.94f + 0.16f * facing * (r / R));
                    float chamf = smooth01(nutR - 2.6f, nutR - 0.4f, r);
                    lum *= 1.0f + chamf * (0.42f * facing - 0.14f);
                    // Sulco entre aro e bucha (phones: aro fino, nao donut).
                    float groove = std::exp(-std::pow((r - bushR - R * 0.10f) / 1.1f, 2.0f));
                    lum *= 1.0f - (hex ? 0.18f : 0.34f) * groove;
                }
                if (r < bushR) {  // bucha cilindrica saliente
                    lum = baseLum * (1.06f + 0.34f * facing);
                    lum *= 1.0f - 0.30f * smooth01(bushR - 1.6f, bushR, r)
                                 * (0.5f - 0.5f * facing);
                    // Chanfro interno descendo p/ o furo.
                    lum *= 1.0f - 0.55f * smooth01(holeR + 1.7f, holeR + 0.3f, r);
                }
                if (r < holeR + 0.6f) {  // parede interna + furo profundo
                    float depth = smooth01(holeR + 0.6f, holeR - 1.8f, r);
                    float wallLight = 0.5f - 0.5f * facing;  // luz na parede oposta
                    lum = lum * (1.0f - depth)
                        + (0.012f + 0.05f * wallLight * smooth01(holeR, holeR - 2.2f, r)
                           * smooth01(0.0f, holeR * 0.55f, r)) * depth;
                }
                // Escovado/torneado irregular + tarnish + grao.
                float brush = valueNoise(theta * 14.0f + 20.0f, r * 1.5f,
                                         seed % 997 + 71) - 0.5f;
                float brush2 = valueNoise(r * 2.6f, theta * 4.0f + 9.0f,
                                          seed % 997 + 73) - 0.5f;
                lum *= 1.0f + brush * 0.10f + brush2 * 0.07f;
                float td = std::sqrt(std::pow(px / R - (tarnU - 0.5f), 2.0f)
                                   + std::pow(py / R - tarnV * 0.6f, 2.0f));
                warm = 0.10f * std::exp(-td * td * 2.2f);
                lum *= 1.0f - warm * 0.35f;
                auto chan = [&](float tint) {
                    return (uint8_t)std::round(
                        jlimit(0.0f, 1.0f, lum * tint + warm * tint) * 255.0f);
                };
                ((PixelARGB*)(row + x * bmp.pixelStride))->setARGB(
                    (uint8_t)std::round(alpha * 255.0f),
                    chan(1.04f), chan(1.0f), chan(0.97f));  // metal quente
            }
        }
        cache[key] = img;
    }
    // Sombra de contato macia + poeira ao redor.
    g.setColour(Colours::black.withAlpha(0.42f));
    g.fillEllipse(c.x - R, c.y - R + 1.3f, R * 2, R * 2);
    g.setOpacity(1.0f);  // drawImage herda o alfa do ultimo setColour
    g.drawImage(img, Rectangle<float>(c.x - sizePx * 0.5f, c.y - sizePx * 0.5f,
                                      (float)sizePx, (float)sizePx),
                RectanglePlacement::stretchToFit);
    for (int i = 0; i < 8; ++i) {
        auto pt = c.getPointOnCircumference(R + 1.6f, rnd01(seed, 620 + i) * 6.283f);
        g.setColour(Colour(0xffc9c2b2).withAlpha(0.05f + 0.05f * rnd01(seed, 630 + i)));
        g.fillEllipse(pt.x - 0.6f, pt.y - 0.6f, 1.2f, 1.2f);
    }
}

void drawMrMLogo(Graphics& g, Point<float> origin, float width, Colour ink) {
    const float k = width / 95.0f;
    auto P = [&](float x, float y) { return origin + Point<float>(x * k, y * k); };
    PathStrokeType stroke(4.4f * k, PathStrokeType::curved, PathStrokeType::rounded);
    g.setColour(ink);

    auto drawM = [&](float x0) {
        Path m;
        m.startNewSubPath(P(x0, 26.0f));
        m.lineTo(P(x0, 7.0f));
        m.quadraticTo(P(x0, 3.8f), P(x0 + 3.4f, 5.2f));   // canto redondo
        m.lineTo(P(x0 + 14.0f, 16.8f));                    // V central
        m.lineTo(P(x0 + 24.6f, 5.2f));
        m.quadraticTo(P(x0 + 28.0f, 3.8f), P(x0 + 28.0f, 7.0f));
        m.lineTo(P(x0 + 28.0f, 26.0f));
        g.strokePath(m, stroke);
    };
    drawM(2.2f);          // M
    // r: haste + ombro curto e ABERTO no topo (arco fechado lia "p"
    // na primeira versao do ciclo 4 -- conferido em crop 300%).
    Path r;
    r.startNewSubPath(P(38.5f, 26.0f));
    r.lineTo(P(38.5f, 11.5f));
    r.cubicTo(P(38.5f, 9.2f), P(42.0f, 8.6f), P(45.2f, 9.6f));
    r.cubicTo(P(48.2f, 10.6f), P(49.0f, 13.2f), P(48.6f, 16.2f));
    g.strokePath(r, stroke);
    // Ponto final do "Mr."
    g.fillEllipse(P(52.6f, 21.8f).x, P(52.6f, 21.8f).y, 4.6f * k, 4.6f * k);
    drawM(64.8f);         // M (espaco apos o ponto: "Mr. M")
}

}  // namespace

// ------------------------------------------------------------------ look
PanelLookAndFeel::PanelLookAndFeel() {
    setColour(Slider::textBoxTextColourId, kCream);
    setColour(Label::textColourId, kCream);
    setColour(TextButton::buttonColourId, Colour(0xff555555));
    setColour(TextButton::textColourOffId, kCream.withAlpha(0.60f));
    setColour(TextButton::textColourOnId, Colour(0xfff5f0e4));
    // Menu de presets / dialogos: grafite + creme, no clima do painel.
    setColour(PopupMenu::backgroundColourId, Colour(0xff2b2b2e));
    setColour(PopupMenu::textColourId, kCream);
    setColour(PopupMenu::highlightedBackgroundColourId, Colour(0xff8a4a1e));
    setColour(PopupMenu::highlightedTextColourId, Colour(0xfff5f0e4));
    setColour(AlertWindow::backgroundColourId, Colour(0xff2b2b2e));
    setColour(AlertWindow::textColourId, kCream);
    setColour(AlertWindow::outlineColourId, Colour(0xff555555));
}

// Botoes da barra de presets/updates (componentID "bar..."): faixa
// discreta grafite sobre a madeira, serigrafia creme -- nao sao rockers
// do painel (esses sao os MONO/POLY/UNISON, desenhados abaixo).
bool isBarButton(const Button& b) {
    return b.getComponentID().startsWith("bar");
}

// Texto dos botoes MONO/POLY/UNISON na escala da serigrafia do painel
// (nao o tamanho padrao de UI).
Font PanelLookAndFeel::getTextButtonFont(TextButton& b, int) {
    if (isBarButton(b)) return font(12.5f);  // barra: legivel, discreta
    auto f = font(9.0f);  // serigrafia legivel sobre o corpo 44x19
    f.setExtraKerningFactor(0.03f);
    return f;
}

void PanelLookAndFeel::drawButtonText(Graphics& g, TextButton& b, bool, bool) {
    if (!isBarButton(b)) {
        LookAndFeel_V4::drawButtonText(g, b, false, false);
        return;
    }
    auto area = b.getLocalBounds().reduced(8, 2);
    if (b.getComponentID() == "barDonate") {
        // Xicarazinha de cafe desenhada em vetor (pedido do Gabriel,
        // v0.7.4): porcelana creme, cafe escuro, vapor -- mesmo clima
        // quente da barra, sem emoji nem asset externo.
        const float alpha = b.isEnabled() ? 0.95f : 0.40f;
        const float cx = 16.0f, cy = (float)b.getHeight() * 0.5f + 1.0f;
        // vapor: duas ondinhas finas subindo da xicara
        g.setColour(kCream.withAlpha(0.55f * alpha));
        for (float dx : {-2.6f, 2.6f}) {
            Path steam;
            steam.startNewSubPath(cx + dx, cy - 6.2f);
            steam.quadraticTo(cx + dx - 1.6f, cy - 8.4f, cx + dx, cy - 10.4f);
            g.strokePath(steam, PathStrokeType(1.1f, PathStrokeType::curved,
                                               PathStrokeType::rounded));
        }
        // alca (a direita do corpo)
        g.setColour(kCream.withAlpha(alpha));
        Path handle;
        handle.addArc(cx + 4.6f, cy - 3.4f, 6.4f, 6.8f,
                      -MathConstants<float>::halfPi * 0.82f,
                      MathConstants<float>::halfPi * 0.82f, true);
        g.strokePath(handle, PathStrokeType(1.7f, PathStrokeType::curved,
                                            PathStrokeType::rounded));
        // corpo: trapezio de cantos suaves, boca larga e pe estreito
        Path cup;
        cup.startNewSubPath(cx - 6.2f, cy - 4.6f);
        cup.lineTo(cx + 6.2f, cy - 4.6f);
        cup.quadraticTo(cx + 5.6f, cy + 2.6f, cx + 3.6f, cy + 5.2f);
        cup.quadraticTo(cx, cy + 6.4f, cx - 3.6f, cy + 5.2f);
        cup.quadraticTo(cx - 5.6f, cy + 2.6f, cx - 6.2f, cy - 4.6f);
        cup.closeSubPath();
        ColourGradient porcelain(Colour(0xfff3e7cf).withAlpha(alpha),
                                 cx, cy - 4.6f,
                                 Colour(0xffcbb691).withAlpha(alpha), cx, cy + 6.0f, false);
        g.setGradientFill(porcelain);
        g.fillPath(cup);
        // cafe na boca da xicara
        g.setColour(Colour(0xff4a2c17).withAlpha(alpha));
        g.fillEllipse(cx - 5.4f, cy - 5.6f, 10.8f, 2.6f);
        g.setColour(Colour(0xff8a5a33).withAlpha(0.65f * alpha));
        g.fillEllipse(cx - 3.4f, cy - 5.15f, 4.6f, 1.1f);  // brilho do cafe
        // pires
        g.setColour(kCream.withAlpha(alpha));
        g.fillEllipse(cx - 7.6f, cy + 6.0f, 15.2f, 2.4f);
        area = area.withTrimmedLeft(17);
    }
    g.setFont(getTextButtonFont(b, b.getHeight()));
    g.setColour(kCream.withAlpha(b.isEnabled() ? 0.88f : 0.32f));
    // Nome do preset alinhado a esquerda; demais botoes centrados.
    auto justification = b.getComponentID() == "barPresetName"
                             ? Justification::centredLeft
                             : Justification::centred;
    g.drawText(b.getButtonText(), area, justification, true);
}

void PanelLookAndFeel::drawRotarySlider(Graphics& g, int x, int y, int width, int height,
                                       float pos, float startAngle, float endAngle, Slider& slider) {
    // Filmstrip 3D (Vera): grade 7x7, quadros 192, frame i = angulo
    // -135 + i*5,625 graus (0 = 12h, horario). Bounds do slider = lado
    // do quadro destino (D/0,62, ver placeKnob); corpo = 62% do lado.
    // Continuos/FREQUENCY giram 270 graus: frame = round(pos*48), o
    // contrato literal. Seletores RANGE/WAVEFORM giram ~210 graus como
    // no original (escala serigrafada LO..2' nessa faixa): o frame e o
    // do angulo atual do ponteiro, p/ nao desalinhar da escala nem
    // mudar o arrasto -- adaptacao documentada no relatorio do Ciro.
    auto id = slider.getComponentID();
    bool selector = id.startsWith("range") || id.startsWith("wave");
    bool frequency = id.startsWith("detune");
    float angleDeg = (startAngle + pos * (endAngle - startAngle)
                      - MathConstants<float>::twoPi)
                     * 180.0f / MathConstants<float>::pi;
    int frame = jlimit(0, 48, (int)std::round((angleDeg + 135.0f) / 270.0f * 48.0f));
    const auto& assets = panelAssets();
    // Variante A/B deterministica por id (tabuleiro pela posicao no
    // layout: vizinhos horizontais/verticais sempre alternam;
    // FREQUENCY detune2=A, detune3=B, como pediu a Vera).
    // B: glide/drive/level2 (CONTROLLERS/MIXER), emphasis/fAttack/
    // fSustain/aDecay (tabuleiro MODIFIERS), reverbMix (ciclo 5: era
    // o volumePhones, mesma posicao/variante), wave1/range2/wave3
    // (seletores), detune3. Os demais sao A.
    static const char* const variantB[] = {
        "glide", "drive", "level2", "emphasis", "fAttack", "fSustain",
        "aDecay", "reverbMix", "wave1", "range2", "wave3", "detune3"};
    bool useB = false;
    for (auto* b : variantB)
        if (id == b) useB = true;
    const Image& sheet = assets.knob[selector ? 1 : frequency ? 2 : 0]
                                    [useB ? 1 : 0];
    float side = (float)jmin(width, height);
    auto dest = Rectangle<float>((float)x + ((float)width - side) / 2.0f,
                                 (float)y + ((float)height - side) / 2.0f,
                                 side, side);
    g.setImageResamplingQuality(Graphics::highResamplingQuality);
    drawSpriteFrame(g, sheet, frame, 7, 192, 192, dest);
}

// Botoes MONO/POLY/UNISON (unica adicao ao painel), ciclo 4 (juiz 3:
// "50x22 px, maiores que os rockers vizinhos (45x16), pretos glossy
// com fio de luz -- botao de UI moderna"). Agora sao PECAS do painel:
// corpo 45x16 identico ao dos rockers (bounds 51x22 com folga de 3),
// mesmo plastico acetinado fosco (plasticTexture) -- ativo = peca
// laranja saliente, inativo = peca preta afundada no recesso. Sem
// gloss, sem fio de luz, sem sulco cruzando o texto; estado legivel
// pela cor + altura da peca, como um rocker.
void PanelLookAndFeel::drawButtonBackground(Graphics& g, Button& b, const Colour&,
                                            bool highlighted, bool down) {
    if (isBarButton(b)) {
        // Plaquinhas de painel preto-quente sobre a faixa de madeira
        // da barra (ciclo 2: sem pilula cinza de UI; canto quase reto,
        // fio de luz quente em cima, filete dourado gasto na borda).
        auto r = b.getLocalBounds().toFloat().reduced(0.5f);
        g.setColour(Colours::black.withAlpha(0.60f));
        g.fillRoundedRectangle(r.translated(0.0f, 1.0f), 2.5f);
        ColourGradient grad(Colour(0xff2e2117), r.getX(), r.getY(),
                            Colour(0xff1a120c), r.getX(), r.getBottom(), false);
        g.setGradientFill(grad);
        g.fillRoundedRectangle(r, 2.5f);
        g.setColour(Colour(0xffffe2b0).withAlpha(0.13f));  // fio de luz quente
        g.drawLine(r.getX() + 3.0f, r.getY() + 0.8f, r.getRight() - 3.0f,
                   r.getY() + 0.8f, 0.9f);
        if (highlighted && b.isEnabled()) {
            g.setColour(Colour(0xffffe2b0).withAlpha(0.08f));
            g.fillRoundedRectangle(r, 2.5f);
        }
        if (down && b.isEnabled()) {
            g.setColour(Colours::black.withAlpha(0.28f));
            g.fillRoundedRectangle(r, 2.5f);
        }
        g.setColour(Colour(0xffe8c288).withAlpha(b.isEnabled() ? 0.17f : 0.09f));
        g.drawRoundedRectangle(r, 2.5f, 1.0f);
        return;
    }
    // MODE mono/poly/unison (ciclo 4, feedback Gabriel 15h14): nao
    // sao on/off, logo SEM relevo de rocker -- botao plano chanfrado
    // com luz (mode_botao.png da Vera: quadro 0 = apagado fosco,
    // quadro 1 = aceso laranja com halo contido no alfa). Quadro
    // destino 90x42 centrado nos bounds 51x22 (corpo ~44x20);
    // bounds/hit inalterados, texto por cima (creme/cinza quente).
    bool selected = b.getToggleState();
    const auto& assets = panelAssets();
    auto centre = b.getLocalBounds().toFloat().getCentre();
    auto dest = Rectangle<float>(centre.x - 45.0f, centre.y - 21.0f, 90.0f, 42.0f);
    g.setImageResamplingQuality(Graphics::highResamplingQuality);
    drawSpriteFrame(g, assets.modeBotao, selected ? 1 : 0, 2, 180, 84, dest);
    if (highlighted) {
        g.setColour(Colours::white.withAlpha(0.05f));
        g.fillRoundedRectangle(dest.reduced(23.0f, 11.5f), 2.2f);
    }
    if (down) {
        g.setColour(Colours::black.withAlpha(0.16f));
        g.fillRoundedRectangle(dest.reduced(23.0f, 11.5f), 2.2f);
    }
}

// Rodas PITCH/MOD. do vintage (docs §7.1), ciclo 4 (juiz 3: "face
// virou capsula quadriculada, extremidades em semicirculo, tracinhos
// de centro sem correspondente"). Modelo por pixel: a BORDA de um
// disco fino (face visivel ~13,5 px) saindo de uma fenda de 19,5 px.
// A tira tem largura quase constante e SOME nas extremidades --
// escurece e afunila ate a cor da fenda, sem tampa em semicirculo.
// Estrias = sulcos do disco: so linhas horizontais irregulares
// (passo/contraste da semente), mais fundas nas laterais curvas,
// comprimindo nas pontas (foreshortening); SEM segmentos laterais
// nem fio de luz por sulco (era a grade quadriculada a 300%).
// Ponto escuro O 4,5 px: pitch no centro em repouso, mod embaixo;
// nenhum tracinho serigrafado ao lado da fenda. Funcionalidade
// intacta: pitch volta ao centro ao soltar, mod fica onde parar.
void PanelLookAndFeel::drawLinearSlider(Graphics& g, int x, int y, int width, int height,
                                        float, float, float,
                                        Slider::SliderStyle, Slider& slider) {
    // Roda 3D (Vera ciclo 2; shear de perspectiva do Otto no ciclo
    // 5): 9 frames de fase de estria (loop perfeito), desenhada
    // dentro da fenda do fundo novo (centros logicos
    // (81,3,601)/(141,3,601) -- +1,3 em x do ciclo 5; vazio escuro
    // ~22x112 logicos, paralelogramo inclinado ~4 graus).
    // Quadro destino 26x124 logicos: face creme ~15 px de largura e
    // ~96 de comprimento, pontas afundando/desvanecendo no alfa do
    // sprite antes das extremidades da fenda. Fase: pitch (+-1) 4
    // voltas no curso total, mod (0..1) 6 voltas, com crossfade.
    bool isPitch = slider.getComponentID() == "pitchWheel";
    double v = slider.getValue();
    double turns = isPitch ? (v + 1.0) * 2.0 : v * 6.0;
    double phase = turns - std::floor(turns);
    double k = phase * 9.0;
    int frame = (int)std::floor(k) % 9;
    float frac = (float)(k - std::floor(k));
    auto centre = Rectangle<float>((float)x, (float)y, (float)width, (float)height)
                      .getCentre();
    auto dest = Rectangle<float>(centre.x - 13.0f, centre.y - 65.0f, 26.0f, 124.0f);
    g.setImageResamplingQuality(Graphics::highResamplingQuality);
    drawSpriteFrame(g, panelAssets().roda, frame, 9, 64, 320, dest, 1.0f - frac);
    drawSpriteFrame(g, panelAssets().roda, (frame + 1) % 9, 9, 64, 320, dest, frac);
    // Ponto de referencia pintado por cima na posicao do valor
    // (Dora §11.5; no sprite ele mentiria a posicao -- Vera ciclo 4):
    // pitch no centro em repouso, mod embaixo no zero; viaja com o
    // valor ao longo da face creme e some nas extremidades.
    double posNorm = isPitch ? v : v * 2.0 - 1.0;  // -1..1
    float dotY = dest.getCentreY() - (float)posNorm * 34.0f;
    // Ciclo 5 (Otto): o ponto acompanha o shear da face/fenda --
    // sem isto ele saia ~2,4 px do centro da face nos extremos.
    float dotX = dest.getCentreX() - 0.070f * (dotY - dest.getCentreY());
    float fade = jlimit(0.0f, 1.0f, 1.15f - (float)std::abs(posNorm));
    g.setColour(Colour(0xff2a2018).withAlpha(0.82f * fade));
    g.fillEllipse(dotX - 2.3f, dotY - 2.3f, 4.6f, 4.6f);
    g.setColour(Colour(0xffffe2b0).withAlpha(0.30f * fade));
    g.drawEllipse(dotX - 2.3f, dotY - 2.3f, 4.6f, 4.6f, 0.7f);
}

// Hit-test no corpo da peca (ciclo 2 do 3D, correcao do Tito): os
// bounds sao o quadro do sprite (knob D/0,62, rocker 90x42), bem
// maiores que o corpo -- com hit retangular, o centro do DECAY caia
// na roda MOD (bounds sobrepostos, roda por cima) e a borda esquerda
// do CUTOFF/FILTER ATTACK caia nos rockers filterModOn/keyControl2.
bool PanelSlider::hitTest(int x, int y) {
    auto b = getLocalBounds().toFloat();
    if (disc) {
        // Disco do corpo (diametro = 0,62 do lado) + 2 px de folga.
        float r = jmin(b.getWidth(), b.getHeight()) * 0.31f + 2.0f;
        auto c = b.getCentre();
        float dx = (float)x - c.x, dy = (float)y - c.y;
        return dx * dx + dy * dy <= r * r;
    }
    // Roda: faixa da fenda (22 px; face ~15, fenda ~22 logicos) e
    // comprimento da fenda, nao os bounds inteiros. Ciclo 5
    // (Otto): a faixa e inclinada como a cavidade (paralelogramo
    // ~4 graus, topo p/ a direita): |x-cx+0,070*(y-cy)| <= 11.
    // Cruzamento com o DECAY conferido: corpo do DECAY termina em
    // y logico 542 e o hit da fenda MOD comeca em 546 (601-55),
    // sem sobreposicao; o centro do DECAY segue acertando decayOn
    // (editor_test) e a fenda logo abaixo acerta a roda.
    float dx = (float)x - b.getCentreX();
    float dy = (float)y - b.getCentreY();
    return std::abs(dy) <= 55.0f && std::abs(dx + 0.070f * dy) <= 11.0f;
}

void PanelSlider::mouseDown(const MouseEvent& e) {
    if (e.mods.isPopupMenu() && onRightClick) { onRightClick(*this); return; }
    Slider::mouseDown(e);
}
void PanelSwitch::mouseDown(const MouseEvent& e) {
    if (e.mods.isPopupMenu() && onRightClick) { onRightClick(*this); return; }
    ToggleButton::mouseDown(e);
}
bool PanelSwitch::hitTest(int x, int y) {
    // Corpo do rocker ciclo 3: ~44x18 (Vera) + moldura; area
    // clicavel 48x24 (24x48 no vertical), proporcional ao corpo.
    auto b = getLocalBounds().toFloat();
    auto body = vertical ? Rectangle<float>(b.getCentreX() - 12.0f,
                                            b.getCentreY() - 24.0f, 24.0f, 48.0f)
                         : Rectangle<float>(b.getCentreX() - 24.0f,
                                            b.getCentreY() - 12.0f, 48.0f, 24.0f);
    return body.contains((float)x, (float)y);
}

// Rocker vintage: corpo 45x16 uniforme no painel principal (verticais
// 16x45, GLIDE/DECAY 45x16; docs §7.1/§7.5), degrau real na emenda, sem
// ponto/furo indicador -- o estado e a inclinacao + o "ON" serigrafado.
// Bounds tem 3 px de folga por lado p/ recesso/sombra (placeSwitch).
void PanelSwitch::paintButton(Graphics& g, bool highlighted, bool) {
    // Sprite 3D gangorra (Vera, ciclo 5 final; Dora §12): alavanca
    // dobrada com crista transversal deslocada e vao sob a ponta
    // levantada. Horizontais = Opcao A aprovada por Gabriel em
    // 27/12/2026 (WHITE/PINK girado, mesmo desenho/angulo, tamanho
    // original; tools/switches_opcao_a.py deriva o _h do _v).
    // Contrato de frames: frame 0 = primeira ponta
    // LEVANTADA (esquerda no horizontal, superior no vertical),
    // frame 1 = segunda levantada (direita/inferior). Bounds =
    // quadro destino (90x42 / 42x90, ver placeSwitch): corpo
    // ~44x18 (18x44 no vertical) centrado, sombra no alfa; nenhum
    // bound/hit muda em relacao ao ciclo 4.
    // Regra de leitura (Dora §12.3): a ponta levantada aponta p/ o
    // rotulo da posicao selecionada. Horizontal ligado = frame 1
    // (direita levantada, "ON" a direita); WHITE (off) = frame 0
    // superior / PINK (on) = frame 1 inferior; OSC.3 CONTROL e
    // POWER ("ON" serigrafado EMBAIXO) ligados = frame 1 inferior
    // via invertRaised (ciclo 5 -- antes liam invertidos).
    bool on = getToggleState();
    bool firstRaised = vertical ? on : !on;
    if (invertRaised) firstRaised = !firstRaised;
    int frame = firstRaised ? 0 : 1;
    const auto& assets = panelAssets();
    g.setImageResamplingQuality(Graphics::highResamplingQuality);
    if (vertical)
        drawSpriteFrame(g, assets.rocker[spriteColour][1], frame, 2, 84, 180,
                        getLocalBounds().toFloat());
    else
        drawSpriteFrame(g, assets.rocker[spriteColour][0], frame, 2, 180, 84,
                        getLocalBounds().toFloat());
    if (highlighted) {
        g.setColour(Colours::white.withAlpha(0.05f));
        auto body = getLocalBounds().toFloat();
        g.fillRoundedRectangle(vertical ? body.reduced(11.5f, 23.0f)
                                        : body.reduced(23.0f, 11.5f), 2.2f);
    }
}

// ------------------------------------------------------------------ teclado
// Teclado transparente sobre as teclas renderizadas do fundo (ciclo 3,
// medido no fundo novo, cena/fundo 1280x824): feltro y496..506,
// brancas e pretas visiveis de y508, frente das pretas y637, frente
// das brancas y734; preta com 20 px de cena = 52% do passo (38,4).
// Bounds logicos (174,489,1080,268) = fundo x209..1208, y486..734.
// Comprimento da preta 61% dos bounds (frente fundo ~637) e largura
// 52% do passo; highlight comeca no topo VISIVEL (whiteTopInset,
// fundo 508), nao no topo dos bounds sobre o feltro. A faixa de
// feltro acima das brancas so aceita as pretas: clique ali nao toca
// branca (hitTest + mouseDownOnKey, criterio do Tito intacto).
namespace {
Path keyHighlightShape(Rectangle<float> area, float topInsetY,
                       float topInsetX, float centreX) {
    const float taper = 0.976f;  // fundo/frente do teclado (medido)
    float topY = area.getY() + topInsetY;
    auto topX = [&](float x) { return centreX + (x - centreX) * taper; };
    Path shape;
    shape.startNewSubPath(topX(area.getX() + topInsetX), topY);
    shape.lineTo(topX(area.getRight() - topInsetX), topY);
    shape.lineTo(area.getRight(), area.getBottom());
    shape.lineTo(area.getX(), area.getBottom());
    shape.closeSubPath();
    return shape;
}
}  // namespace

bool DetailedKeyboard::hitTest(int x, int y) {
    if ((float)y >= whiteTopInset) return true;
    // Feltro acima das brancas: so as pretas (retangulos do JUCE).
    for (int note = 41; note <= 84; ++note)
        if (MidiMessage::isMidiNoteBlack(note)
            && getRectangleForKey(note).contains((float)x, (float)y))
            return true;
    return false;
}

bool DetailedKeyboard::mouseDownOnKey(int midiNoteNumber,
                                      const MouseEvent& e) {
    // Arrastar/glissar p/ o feltro tambem nao dispara branca.
    return e.position.y >= whiteTopInset
           || MidiMessage::isMidiNoteBlack(midiNoteNumber);
}

bool DetailedKeyboard::mouseDraggedToKey(int midiNoteNumber,
                                         const MouseEvent& e) {
    return mouseDownOnKey(midiNoteNumber, e);
}

void DetailedKeyboard::drawWhiteNote(int, Graphics& g, Rectangle<float> area,
                                     bool isDown, bool isOver, Colour, Colour) {
    if (!isDown && !isOver) return;  // tecla do fundo, sem desenho
    // Branca visivel comeca whiteTopInset abaixo do topo dos bounds.
    auto shape = keyHighlightShape(area.reduced(0.6f, 0.0f), whiteTopInset,
                                   0.0f, (float)getWidth() / 2.0f);
    if (isDown) {
        // Pressionada: veu quente + sombra na base (tecla afundada).
        g.setColour(Colour(0xffffb35c).withAlpha(0.34f));
        g.fillPath(shape);
        Graphics::ScopedSaveState save(g);
        g.reduceClipRegion(shape);
        ColourGradient shade(Colours::black.withAlpha(0.0f), 0.0f,
                             area.getBottom() - 26.0f,
                             Colours::black.withAlpha(0.30f), 0.0f,
                             area.getBottom(), false);
        g.setGradientFill(shade);
        g.fillRect(area);
    } else {
        g.setColour(Colour(0xffffe2b0).withAlpha(0.16f));
        g.fillPath(shape);
    }
}

void DetailedKeyboard::drawBlackNote(int, Graphics& g, Rectangle<float> area,
                                     bool isDown, bool isOver, Colour) {
    if (!isDown && !isOver) return;
    // Preta nova: largura ~constante (20 px de cena no topo e na
    // frente, frente quase vertical sem pa); highlight do topo
    // visivel (abaixo do feltro) a frente, inset minimo.
    auto shape = keyHighlightShape(area.reduced(0.4f, 0.0f), whiteTopInset,
                                   0.2f, (float)getWidth() / 2.0f);
    g.setColour(isDown ? Colour(0xffffb35c).withAlpha(0.42f)
                       : Colour(0xffffe2b0).withAlpha(0.20f));
    g.fillPath(shape);
}

// ------------------------------------------------------------------ editor
MrMEditor::MrMEditor(MrMProcessor& p)
    : AudioProcessorEditor(p), processor(p),
      keyboard(p.keyboardState, MidiKeyboardComponent::horizontalKeyboard) {
    setLookAndFeel(&lookAndFeel);
    // Superficie logica fixa 1280x796 (barra 36 + painel 760), escalada
    // inteira em resized(): janela redimensionavel com aspect ratio
    // fixo, desenho nitido e hit-testing correto em qualquer tamanho.
    canvas.onPaint = [this](Graphics& g) { paintScene(g); };
    panel.onPaint = [this](Graphics& g) { paintPanel(g); };
    canvas.setBounds(0, 0, kLogicalWidth, kLogicalHeight);
    // Painel logico 1280x760 escalado a 0,925 em (48,70) do canvas:
    // ponto logico (x,y) -> canvas (48 + 0,925x, 70 + 0,925y), o
    // contrato de alinhamento do fundo 3D. Bounds na origem e a
    // translacao dentro da transform: com bounds em (48,70) + scale,
    // o JUCE escalaria tambem o offset (0,925*(48+x)) e tudo cairia
    // ~4-5 px acima/a esquerda das ancoras do fundo.
    panel.setBounds(0, 0, kLogicalWidth, kPanelHeight);
    panel.setTransform(AffineTransform::scale((float)kPanelScale)
                           .translated((float)kPanelX, (float)kPanelY));
    canvas.addAndMakeVisible(panel);
    addAndMakeVisible(canvas);
    setResizable(true, true);
    if (auto* bounds = getConstrainer()) {
        bounds->setFixedAspectRatio(
            (double)kLogicalWidth / (double)kLogicalHeight);
        bounds->setSizeLimits(
            (int)std::round(kLogicalWidth * kMinScale),
            (int)std::round(kLogicalHeight * kMinScale),
            (int)std::round(kLogicalWidth * kMaxScale),
            (int)std::round(kLogicalHeight * kMaxScale));
    }
    // Controllers
    addKnob("tune", "TUNE");
    addKnob("glide", "GLIDE");
    addKnob("modMix", "MODULATION MIX");
    addSwitch("oscModOn", "OSCILLATOR\nMODULATION", kOrange);
    addSwitch("osc3Control", "OSC.3\nCONTROL", kOrange);

    // Oscillator bank
    for (int i = 1; i <= 3; ++i) {
        auto n = String(i);
        addKnob(("range" + n).toRawUTF8(), "RANGE");
        addKnob(("wave" + n).toRawUTF8(), "WAVEFORM");
        if (i > 1) addKnob(("detune" + n).toRawUTF8(), "");  // FREQUENCY so aparece sob OSCILLATOR-1, como no original
    }

    // Mixer
    for (int i = 1; i <= 3; ++i) {
        auto n = String(i);
        addKnob(("level" + n).toRawUTF8(), "VOLUME");
        addSwitch(("on" + n).toRawUTF8(), "ON", kSwitchBlue);
    }
    addKnob("drive", "EXTERNAL\nINPUT VOLUME");
    addSwitch("extOn", "ON", kSwitchBlue);
    addKnob("noiseLevel", "NOISE VOLUME");
    addSwitch("noiseOn", "ON", kSwitchBlue);
    addSwitch("noisePink", "WHITE", kSwitchBlue);  // PINK serigrafado embaixo (paint)

    // Modifiers
    addKnob("cutoff", "CUTOFF\nFREQUENCY");
    addKnob("emphasis", "EMPHASIS");
    addKnob("contour", "AMOUNT\nOF CONTOUR");
    addKnob("fAttack", "ATTACK TIME");
    addKnob("fDecay", "DECAY TIME");
    addKnob("fSustain", "SUSTAIN LEVEL");
    addSwitch("filterModOn", "FILTER\nMODULATION", kOrange);
    // Layout original: "1"/"2" a esquerda dos rockers e "KEYBOARD
    // CONTROL" entre eles (serigrafado no paint, entre as fileiras).
    addSwitch("keyControl1", "1", kOrange);
    addSwitch("keyControl2", "2", kOrange);
    addKnob("aAttack", "ATTACK TIME");
    addKnob("aDecay", "DECAY TIME");
    addKnob("aSustain", "SUSTAIN LEVEL");

    // Output + extras na folha de patch
    mainVolumeKnob = &addKnob("volume", "VOLUME");
    addSwitch("mainOn", "MAIN\nOUTPUT", kSwitchBlue);
    addSwitch("a440", "A-440", kSwitchBlue);
    // Ciclo 5: o knob VOLUME do PHONES (decorativo) virou REVERB
    // de mola (reverbMix, padrao 0 = bypass exato; docs/
    // ciclo5-reverb.md). Mesma posicao/escala 0-10/variante B.
    reverbKnob = &addKnob("reverbMix", "REVERB");
    reverbKnob->slider.setTooltip(String::fromUTF8(
        "Reverb de mola (tanque tipo amplificador) — 0 = desligado "
        "(bypass, som original); padrao 0, inclusive ao carregar "
        "preset de fabrica ou estado antigo."));
    addSwitch("power", "POWER", kSwitchBlack);
    addSwitch("glideOn", "GLIDE", kSwitchWhite);
    addSwitch("decayOn", "DECAY", kSwitchWhite);

    // Verticais cuja ponta levantada do ON e a INFERIOR (Dora
    // §12.3): WHITE/PINK (PINK embaixo) e, desde o ciclo 5,
    // OSC.3 CONTROL e POWER ("ON" serigrafado embaixo dos dois).
    switchById["noisePink"]->button->invertRaised = true;
    switchById["osc3Control"]->button->invertRaised = true;
    switchById["power"]->button->invertRaised = true;

    // Rodas pitch/mod (v0.7.1): sem snap p/ o mouse (clique nao salta o
    // valor), sensibilidade ~110 px p/ a faixa inteira, pitch sem scroll
    // (a rodinha do mouse prendia o bend fora do centro), mod com
    // double-click p/ zerar. Nascem no valor atual dos atomics (estado
    // unico interface+MIDI) e o timer reflete o MIDI na tela.
    pitchWheel.setComponentID("pitchWheel");
    pitchWheel.setSliderStyle(Slider::LinearVertical);
    pitchWheel.setRange(-1.0, 1.0, 0.001);
    pitchWheel.setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
    pitchWheel.setSliderSnapsToMousePosition(false);
    pitchWheel.setMouseDragSensitivity(110);
    pitchWheel.setScrollWheelEnabled(false);
    pitchWheel.setValue(processor.uiPitchBend.load(), dontSendNotification);
    pitchWheel.onValueChange = [this] { processor.uiPitchBend = (float)pitchWheel.getValue(); };
    pitchWheel.onDragEnd = [this] { pitchWheel.setValue(0.0, sendNotification); };
    panel.addAndMakeVisible(pitchWheel);
    modWheel.setComponentID("modWheel");
    modWheel.setSliderStyle(Slider::LinearVertical);
    modWheel.setRange(0.0, 1.0, 0.001);
    modWheel.setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
    modWheel.setSliderSnapsToMousePosition(false);
    modWheel.setMouseDragSensitivity(110);
    modWheel.setDoubleClickReturnValue(true, 0.0);
    modWheel.setValue(processor.uiModWheel.load(), dontSendNotification);
    modWheel.onValueChange = [this] { processor.uiModWheel = (float)modWheel.getValue(); };
    panel.addAndMakeVisible(modWheel);
    pitchLabel.setText("PITCH", dontSendNotification);
    modLabel.setText("MOD.", dontSendNotification);
    for (auto* l : {&pitchLabel, &modLabel}) {
        l->setJustificationType(Justification::centred);
        l->setFont(font(8.5f));
        l->setInterceptsMouseClicks(false, false);
        panel.addAndMakeVisible(*l);
    }

    // Switch de modo (Mono/Poly/Unison), unica adicao ao painel.
    const char* modeNames[3] = {"MONO", "POLY", "UNISON"};
    for (int i = 0; i < 3; ++i) {
        modeButtons[i].setComponentID("mode");
        modeButtons[i].setButtonText(modeNames[i]);
        modeButtons[i].setClickingTogglesState(true);
        // Ciclo 4 (Gabriel): MODE nao e on/off -- botao com luz.
        // Texto creme no aceso, cinza quente no apagado (Vera).
        modeButtons[i].setColour(TextButton::textColourOffId,
                                 Colour(0xffa2937f).withAlpha(0.95f));
        modeButtons[i].setColour(TextButton::textColourOnId,
                                 Colour(0xfff8f2e2));
        modeButtons[i].setRadioGroupId(101);
        modeButtons[i].onClick = [this, i] {
            if (auto* param = processor.apvts.getParameter("mode")) {
                param->beginChangeGesture();
                param->setValueNotifyingHost(i / 2.0f);
                param->endChangeGesture();
            }
        };
        panel.addAndMakeVisible(modeButtons[i]);
    }
    modeLabel.setText("MODE", dontSendNotification);
    for (auto* l : {&modeLabel}) {
        l->setFont(font(8.5f));
        l->setColour(Label::textColourId, kCream);
        l->setInterceptsMouseClicks(false, false);
        panel.addAndMakeVisible(*l);
    }
    // Todos os parametros: mode/power p/ refresh pontual, qualquer um
    // p/ marcar o preset como modificado ("Nome*"). O callback so
    // acumula flags e agenda UM callAsync (ver parameterChanged).
    for (auto* param : processor.getParameters())
        if (auto* ranged = dynamic_cast<RangedAudioParameter*>(param))
            processor.apvts.addParameterListener(ranged->paramID, this);
    startTimerHz(12);  // rodas MIDI->tela + lente OVERLOAD (so em mudanca)

    keyboard.setAvailableRange(41, 84);  // 44 teclas, como o original
    keyboard.setKeyWidth(1080.0f / 26.0f);  // passo da branca 41,5 px (§7.2)
    // Teclado transparente sobre o fundo 3D (ciclo 3): bounds do
    // feltro (fundo y486) a frente das brancas (fundo y734); pretas
    // com 61% do comprimento (frente fundo ~637) e 52% do passo de
    // largura (20 px de cena, medido). So highlight e desenhado;
    // clique continua tocando, menos no feltro acima das brancas
    // (DetailedKeyboard).
    keyboard.setBlackNoteLengthProportion(0.61f);
    keyboard.setBlackNoteWidthProportion(0.52f);
    keyboard.setColour(MidiKeyboardComponent::whiteNoteColourId, Colours::transparentBlack);
    keyboard.setColour(MidiKeyboardComponent::blackNoteColourId, Colours::transparentBlack);
    keyboard.setColour(MidiKeyboardComponent::keySeparatorLineColourId, Colours::transparentBlack);
    keyboard.setOpaque(false);
    // Clique com velocity fixa e previsivel (1.0), sem depender da
    // posicao do mouse na tecla (rodada C).
    keyboard.setVelocity(1.0f, false);
    panel.addAndMakeVisible(keyboard);
    switchById["glideOn"]->button->toFront(false);
    switchById["decayOn"]->button->toFront(false);
    for (auto* wheel : {&pitchWheel, &modWheel}) {
        wheel->setColour(Slider::thumbColourId, kOrange);
        wheel->setColour(Slider::trackColourId, Colour(0xff555555));
        wheel->setColour(Slider::backgroundColourId, Colour(0xff222222));
    }

    // --- barra superior: presets + check for updates ---
    auto barButton = [this](TextButton& b, const char* id, const String& text,
                            std::function<void()> onClick) {
        b.setComponentID(id);
        b.setButtonText(text);
        b.onClick = std::move(onClick);
        canvas.addAndMakeVisible(b);
    };
    barButton(prevPresetButton, "barPrev", "<", [this] { stepPreset(-1); });
    barButton(presetNameButton, "barPresetName", "Init",
              [this] { showPresetMenu(); });
    presetNameButton.setTooltip(
        String::fromUTF8("Preset atual — clique p/ escolher por categoria"));
    barButton(nextPresetButton, "barNext", ">", [this] { stepPreset(1); });
    barButton(savePresetButton, "barSave", "Salvar",
              [this] { savePresetDialog(); });
    barButton(deletePresetButton, "barDelete", "Excluir",
              [this] { deletePresetDialog(); });
    barButton(exportPresetButton, "barExport", "Exportar",
              [this] { exportPreset(); });
    barButton(importPresetButton, "barImport", "Importar",
              [this] { importPreset(); });
    barButton(settingsButton, "barSettings", "Settings",
              [this] { showSettings(); });
    settingsButton.setTooltip("MIDI Learn, pitch range, velocity, quality...");
    barButton(donateButton, "barDonate", "Donate",
              [this] { showDonateMenu(); });
    donateButton.setTooltip("Support Yaguarete Audio (Pix / Revolut)");
    barButton(updateButton, "barUpdate", "Check for Updates",
              [this] { checkForUpdates(); });
    updateButton.setTooltip(String::fromUTF8(
        "Check GitHub for a new version (only when clicked)"));

    refreshPresetLists();
    restorePresetIdentity();
    layoutPanel();
    layoutBar();
    refreshSegmented();
    updatePresetBar();

    // Tamanho lembrado no estado do plugin (propriedade do ValueTree;
    // estado antigo sem a propriedade abre no tamanho padrao).
    int savedWidth = (int)processor.apvts.state.getProperty(
        "editorWidth", kLogicalWidth);
    double scale = jlimit(kMinScale, kMaxScale,
                          (double)savedWidth / (double)kLogicalWidth);
    setSize((int)std::round(kLogicalWidth * scale),
            (int)std::round(kLogicalHeight * scale));
}

MrMEditor::~MrMEditor() {
    for (auto* param : processor.getParameters())
        if (auto* ranged = dynamic_cast<RangedAudioParameter*>(param))
            processor.apvts.removeParameterListener(ranged->paramID, this);
    setLookAndFeel(nullptr);
}

// Rodada C: antes qualquer mudanca de parametro repintava a janela
// inteira (~123 ms de textura procedural). Agora: so acumula flags
// (thread-safe) e agenda um unico callAsync; o tratamento repinta so o
// necessario -- mode: botoes segmentados; power: retangulo do piloto;
// qualquer parametro: confere o "*" de modificado do preset.
void MrMEditor::parameterChanged(const String& id, float) {
    int pendingFlags = 4;  // qualquer parametro pode sujar o preset
    if (id == "mode") pendingFlags |= 1;
    if (id == "power") pendingFlags |= 2;
    pendingParamFlags.fetch_or(pendingFlags);
    if (!paramCallbackQueued.exchange(true)) {
        SafePointer<MrMEditor> safe(this);
        MessageManager::callAsync([safe] {
            if (safe != nullptr) safe->handlePendingParameterChanges();
        });
    }
}

void MrMEditor::handlePendingParameterChanges() {
    paramCallbackQueued.store(false);
    int pendingFlags = pendingParamFlags.exchange(0);
    if (pendingFlags & 1) refreshSegmented();
    if (pendingFlags & 2) panel.repaint(1215, 185, 28, 30);  // piloto POWER (sprite 24x24)
    if (pendingFlags & 4) refreshModifiedState();
}

void MrMEditor::refreshSegmented() {
    int mode = (int)std::lround(processor.apvts.getRawParameterValue("mode")->load());
    for (int i = 0; i < 3; ++i)
        modeButtons[i].setToggleState(i == mode, dontSendNotification);
}

void MrMEditor::timerCallback() {
    processor.flushMidiMapToState();  // learn concluido na thread de audio
    // Rodas: o estado unico (interface+MIDI) aparece na tela. Enquanto
    // o usuario arrasta uma roda, nao briga com o arrasto dela; a outra
    // continua acompanhando o controlador.
    if (!pitchWheel.isMouseButtonDown()) {
        float v = processor.uiPitchBend.load();
        if (std::abs(v - (float)pitchWheel.getValue()) > 0.0005f)
            pitchWheel.setValue(v, dontSendNotification);
    }
    if (!modWheel.isMouseButtonDown()) {
        float v = processor.uiModWheel.load();
        if (std::abs(v - (float)modWheel.getValue()) > 0.0005f)
            modWheel.setValue(v, dontSendNotification);
    }
    // Lente OVERLOAD: repinta so quando o estado visual muda (ligada/
    // desligada ou degrau de brilho), nao a cada tick do timer.
    float level = processor.overloadLevel.load();
    bool lit = level > 1.0f;
    int glowBucket = lit ? jlimit(0, 8, (int)((level - 1.0f) * 8.0f)) : -1;
    if (lit != lastOverloadLit || glowBucket != lastOverloadGlowBucket) {
        lastOverloadLit = lit;
        lastOverloadGlowBucket = glowBucket;
        panel.repaint(728, 134, 56, 38);  // lente + rotulo OVERLOAD
    }
}

MrMEditor::Knob& MrMEditor::addKnob(const char* id, const String& label) {
    auto k = std::make_unique<Knob>();
    k->id = id;
    k->slider.setComponentID(id);
    k->slider.disc = true;  // hit-test no disco do corpo
    k->slider.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
    k->slider.setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
    // Seletores giram ~210 graus (LO a esquerda, 2' a direita, como no
    // original); continuos e FREQUENCY giram 270 graus.
    bool selector = k->id.startsWith("range") || k->id.startsWith("wave");
    float halfSweep = selector ? 1.83f : MathConstants<float>::pi * 0.75f;
    k->slider.setRotaryParameters(MathConstants<float>::twoPi - halfSweep,
                                  MathConstants<float>::twoPi + halfSweep, true);
    // Shift durante o arrasto = ajuste fino: o JUCE troca p/ velocity
    // mode com Shift; sensibilidade baixa deixa o movimento lento e
    // preciso. Sem Shift o arrasto normal (absoluto) nao muda.
    k->slider.setVelocityModeParameters(0.30, 0.0, 1);
    k->title.setText(label, dontSendNotification);
    k->title.setJustificationType(Justification::centred);
    auto titleFont = font(label.length() >= 12 ? 8.5f : 9.0f);
    titleFont.setExtraKerningFactor(0.03f);
    k->title.setFont(titleFont);
    k->title.setColour(Label::textColourId, kCream.withAlpha(0.98f));
    k->title.setInterceptsMouseClicks(false, false);
    k->slider.onRightClick = [this, id = String(id)](Component& c) {
        showMidiLearnMenu(id, c);
    };
    panel.addAndMakeVisible(k->slider);
    panel.addAndMakeVisible(k->title);
    k->attachment = std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(
        processor.apvts, id, k->slider);
    auto* raw = k.get();
    knobById[id] = raw;
    knobs.push_back(std::move(k));
    return *raw;
}

MrMEditor::Switch& MrMEditor::addSwitch(const char* id, const String& label, Colour colour) {
    auto s = std::make_unique<Switch>();
    s->button = std::make_unique<PanelSwitch>(colour);
    s->button->spriteColour = colour == kOrange ? 0
                              : colour == kSwitchBlue ? 1
                              : colour == kSwitchWhite ? 2 : 3;
    s->button->setComponentID(id);  // semente fixa do desgaste
    s->title.setText(label, dontSendNotification);
    s->title.setJustificationType(Justification::centred);
    // Serigrafia do original: caixa alta pequena, peso regular (sem bold).
    auto titleFont = font(label.containsChar('\n') ? 7.5f : 8.5f);
    titleFont.setExtraKerningFactor(0.03f);
    s->title.setFont(titleFont);
    s->title.setColour(Label::textColourId, kCream.withAlpha(0.97f));
    s->title.setInterceptsMouseClicks(false, false);
    s->button->onRightClick = [this, id = String(id)](Component& c) {
        showMidiLearnMenu(id, c);
    };
    panel.addAndMakeVisible(*s->button);
    panel.addAndMakeVisible(s->title);
    s->attachment = std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(
        processor.apvts, id, *s->button);
    auto* raw = s.get();
    switchById[id] = raw;
    switches.push_back(std::move(s));
    return *raw;
}

void MrMEditor::placeKnob(Knob& k, int cx, int cy, int diameter) {
    // Rotulo acima do knob, largura medida no texto (bounds justos nao
    // bloqueiam o arrasto dos vizinhos). Respiros do docs §7.5: numeral do
    // topo >=5 px abaixo do rotulo; simbolo de WAVEFORM >=6 px do titulo.
    bool selector = k.id.startsWith("range") || k.id.startsWith("wave");
    bool twoLines = k.title.getText().containsChar('\n');
    if (k.title.getText().isEmpty()) {
        k.title.setBounds(cx, cy, 0, 0);
    } else {
        float tw = 0.0f;
        for (auto& line : StringArray::fromLines(k.title.getText()))
            tw = jmax(tw, GlyphArrangement::getStringWidth(k.title.getFont(), line));
        int cellW = jlimit(30, 118, (int)std::ceil(tw * 1.12f) + 10);  // +kerning do rotulo
        int titleH = twoLines ? 22 : 11;
        int titleTop = twoLines ? cy - 59 : (selector ? cy - 50 : cy - 49);
        k.title.setBounds(cx - cellW / 2, titleTop, cellW, titleH);
    }
    // Bounds = quadro destino do filmstrip (lado D/0,62, contrato da
    // Vera): corpo de diametro D centrado, sombra no alfa ao redor.
    // A escala serigrafada e desenhada no paint() do editor.
    int side = (int)std::round(diameter / 0.62);
    k.slider.setBounds(cx - side / 2, cy - side / 2, side, side);
    placements.push_back({k.id, cx, cy, diameter});
}

void MrMEditor::placeSwitch(Switch& s, int cx, int cy, bool vertical, int w, int h) {
    s.button->vertical = vertical;
    // Bounds = quadro destino do sprite (90x42 horizontal, 42x90
    // vertical, contrato da Vera p/ corpo ~44x19): corpo w x h no
    // mesmo centro, moldura/sombra no alfa ao redor. O clique e so
    // no corpo (PanelSwitch::hitTest).
    int bw = vertical ? 42 : 90, bh = vertical ? 90 : 42;
    s.button->setBounds(cx - bw / 2, cy - bh / 2, bw, bh);
    // Padrao: nome acima do switch (2 linhas quando o rotulo tem \n),
    // largura medida no texto.
    bool twoLines = s.title.getText().containsChar('\n');
    float tw = 0.0f;
    for (auto& line : StringArray::fromLines(s.title.getText()))
        tw = jmax(tw, GlyphArrangement::getStringWidth(s.title.getFont(), line));
    int cellW = jlimit(24, 102, (int)std::ceil(tw * 1.12f) + 10);  // +kerning do rotulo
    int titleH = twoLines ? 22 : 11;
    s.title.setBounds(cx - cellW / 2, cy - h / 2 - titleH - 4, cellW, titleH);
}

void MrMEditor::layoutPanel() {
    placements.clear();
    // Proporcoes do ciclo 2 (docs §7.2, janela 1280x760, medidas da foto):
    // testeira 48 (6,3%) - painel 312 (41,1%) - faixa de madeira 124
    // (16,3%) - teclado/rodas 244 (32,1%) - base 32 (4,2%). Colunas
    // (cheeks de 26 px, largura util 1227 px): CONTROLLERS 169 (13,8%) -
    // OSCILLATOR BANK 271 (22,1%) - MIXER 318 (25,9%) - MODIFIERS 271
    // (22,1%) - OUTPUT 150 (12,2%) - POWER 48 (3,9%). Knobs ~15% menores
    // que no ciclo 1, razoes do §1.4: FREQUENCY 51 > seletor 46 >
    // continuo 40. Fileiras do painel em y=114/202/304 (a terceira desce
    // para caber divisoria + LOUDNESS CONTOUR de MODIFIERS); titulos de
    // secao na base (y=342). Respiros do §7.5 conferidos par a par.
    const int row1 = 114, row2 = 202, row3 = 304;
    const int kFreq = 55, kSel = 50, kCont = 44;  // v0.7.2: knobs do Exemplo 1
    const int kRockerW = 44, kRockerH = 19;  // corpo ciclo 2 (Vera)

    // Controllers (26..195)
    placeKnob(*knobById["tune"], 80, row1, kCont);
    placeSwitch(*switchById["oscModOn"], 158, 132, false, kRockerW, kRockerH);
    placeKnob(*knobById["glide"], 62, 206, kCont);
    placeKnob(*knobById["modMix"], 136, 206, kCont);
    // MODE (unica adicao): tres pecas 45x16 como os rockers do painel
    // (bounds 51x22 com folga de 3), centradas na area livre inferior
    // de CONTROLLERS com respiro dos knobs acima e do titulo abaixo.
    modeLabel.setBounds(32, 276, 158, 12);
    modeLabel.setJustificationType(Justification::centred);
    for (int i = 0; i < 3; ++i)
        modeButtons[i].setBounds(31 + i * 56, 292, 51, 22);  // centros 56/112/168

    // Oscillator Bank (195..466), centros 260/342/424. OSC.3 CONTROL:
    // rocker laranja VERTICAL a esquerda do RANGE do OSC 3, rotulo em
    // fonte 7 sem cruzar a divisoria nem o LO da escala.
    placeKnob(*knobById["range1"], 260, row1, kSel);
    placeKnob(*knobById["wave1"], 424, row1, kSel);
    placeKnob(*knobById["range2"], 260, row2, kSel);
    placeKnob(*knobById["detune2"], 342, row2, kFreq);
    placeKnob(*knobById["wave2"], 424, row2, kSel);
    placeKnob(*knobById["range3"], 260, row3, kSel);
    placeKnob(*knobById["detune3"], 342, row3, kFreq);
    placeKnob(*knobById["wave3"], 424, row3, kSel);
    placeSwitch(*switchById["osc3Control"], 208, row3, true, 19, 44);
    switchById["osc3Control"]->title.setFont(font(7.5f));
    switchById["osc3Control"]->title.setBounds(182, row3 - 54, 70, 22);

    // Mixer (466..784): VOLUME cx=545, rockers cx=625, EXTERNAL/NOISE
    // cx=700, WHITE/PINK vertical cx=762, OVERLOAD (paint) a direita do
    // EXTERNAL INPUT VOLUME. Bandas y=114/158/202/246/304.
    auto mixerOn = [&](const char* id, int cy) {
        placeSwitch(*switchById[id], 625, cy, false, kRockerW, kRockerH);
        switchById[id]->title.setFont(font(8.0f));
        switchById[id]->title.setBounds(617, cy + 11, 30, 10);
        switchById[id]->title.setJustificationType(Justification::centredRight);
    };
    placeKnob(*knobById["level1"], 545, row1, kCont);
    mixerOn("on1", row1);
    placeKnob(*knobById["drive"], 700, 158, kCont);
    mixerOn("extOn", 158);
    placeKnob(*knobById["level2"], 545, row2, kCont);
    mixerOn("on2", row2);
    placeKnob(*knobById["noiseLevel"], 700, 246, kCont);
    mixerOn("noiseOn", 246);
    placeKnob(*knobById["level3"], 545, row3, kCont);
    mixerOn("on3", row3);
    placeSwitch(*switchById["noisePink"], 762, 246, true, 19, 44);
    switchById["noisePink"]->title.setFont(font(8.5f));
    switchById["noisePink"]->title.setBounds(740, 206, 44, 12);  // centrado no rocker

    // Modifiers (784..1055): coluninha de rockers laranja a esquerda
    // (cx=819, dentro dos 271 px), knobs cx=877/946/1015 (passo 69).
    placeKnob(*knobById["cutoff"], 877, row1, kCont);
    placeKnob(*knobById["emphasis"], 946, row1, kCont);
    // Ciclo 3 (Severa ciclo 2, P0-8): EMPHASIS na mesma hierarquia
    // dos vizinhos de duas linhas (8,5 px, como CUTOFF FREQUENCY e
    // AMOUNT OF CONTOUR) e sem descer sobre a escala; o subtitulo
    // FILTER subiu p/ a faixa livre da placa nova (topo fundo y67).
    knobById["emphasis"]->title.setFont(font(8.5f));
    placeKnob(*knobById["contour"], 1015, row1, kCont);
    placeKnob(*knobById["fAttack"], 877, row2, kCont);
    placeKnob(*knobById["fDecay"], 946, row2, kCont);
    placeKnob(*knobById["fSustain"], 1015, row2, kCont);
    placeKnob(*knobById["aAttack"], 877, row3, kCont);
    placeKnob(*knobById["aDecay"], 946, row3, kCont);
    placeKnob(*knobById["aSustain"], 1015, row3, kCont);
    auto modRocker = [&](const char* id, int cy, int titleTop, int titleH) {
        placeSwitch(*switchById[id], 819, cy, false, kRockerW, kRockerH);
        switchById[id]->title.setFont(font(7.5f));
        switchById[id]->title.setBounds(783, titleTop, 72, titleH);
    };
    modRocker("filterModOn", 110, 72, 22);
    modRocker("keyControl1", 168, 134, 22);
    modRocker("keyControl2", 214, 196, 11);
    // Numerais a esquerda dos rockers, DENTRO da coluna MODIFIERS
    // (ciclo 4, juiz 3: caiam a esquerda da divisoria x=784, dentro
    // do MIXER, colados no WHITE/PINK). Glifo centrado em x=790,
    // entre a divisoria (784) e o corpo do rocker (796,5).
    for (auto* id : {"keyControl1", "keyControl2"}) {
        auto& sw = *switchById[id];
        sw.title.setFont(font(8.5f));
        sw.title.setBounds(782, (id[10] == '1' ? 168 : 214) - 6, 16, 11);
    }

    // Output (1055..1205) + faixa do POWER (1205..1253): VOLUME e
    // REVERB cx=1100, MAIN OUTPUT/jack PHONES cx=1168, piloto +
    // rocker preto VERTICAL cx=1229.
    if (mainVolumeKnob != nullptr) placeKnob(*mainVolumeKnob, 1100, row1, kCont);
    placeSwitch(*switchById["mainOn"], 1168, row1, false, kRockerW, kRockerH);
    placeSwitch(*switchById["a440"], 1145, 190, false, kRockerW, kRockerH);
    if (reverbKnob != nullptr) placeKnob(*reverbKnob, 1100, 278, kCont);
    placeSwitch(*switchById["power"], 1229, 258, true, 19, 44);
    switchById["power"]->title.setFont(font(8.5f));
    switchById["power"]->title.setBounds(1207, 214, 44, 12);

    // Painel esquerdo do teclado (26..174, 148 px; docs §7.1/§7.2):
    // GLIDE/DECAY empilhados a direita (rockers brancos 45x16 como os
    // do painel principal -- ciclo 4, juiz 3: 52x17 liam pastilha;
    // rotulo entre o jack e o rocker, jacks em cx=52, cy=518/550) e
    // rodas PITCH/MOD. com
    // centros em +58/+119 px, fenda 20x118 (face ~13 px).
    // Centros alinhados aos jacks do fundo (logico y509/542): com o
    // corpo de 19 e as rodas nas fendas novas, o rotulo DECAY nao
    // pode ficar sob o topo da roda PITCH (ciclo 2).
    // Ciclo 3: par subiu (504/530) p/ o corpo do DECAY nao invadir
    // o topo da fenda MOD do fundo novo (bezel fundo y535; corpo do
    // DECAY termina fundo ~532) sem apertar o par (gap de 7 px
    // logicos entre corpos) nem quebrar o hit-test aprovado: centro
    // do DECAY continua acertando decayOn e a roda MOD continua
    // clicavel abaixo (hit da fenda comeca em y logico 546).
    placeSwitch(*switchById["glideOn"], 140, 504, false, kRockerW, kRockerH);
    switchById["glideOn"]->title.setBounds(68, 498, 42, 12);
    placeSwitch(*switchById["decayOn"], 140, 530, false, kRockerW, kRockerH);
    switchById["decayOn"]->title.setBounds(68, 524, 42, 12);
    // Fendas do fundo (medidas pelo Otto, ciclo 5): cavidade e um
    // paralelogramo inclinado ~4 graus; com o shear do sprite, o
    // centro da face assenta com +1,3 px logico em x em relacao ao
    // ciclo 4: centros logicos (81,3,601) e (141,3,601). Bounds
    // inteiros 28x118 dos centros antigos (80/140) + translacao
    // fracionaria de 1,3 px (setTransform): pintura, hit-test
    // inclinado e arrasto acompanham o centro exato, sem alargar
    // bounds nem mexer no desenho aprovado da roda.
    pitchWheel.setBounds(66, 542, 28, 118);   // centro (80,601)
    modWheel.setBounds(126, 542, 28, 118);    // centro (140,601)
    pitchWheel.setTransform(AffineTransform::translation(1.3f, 0.0f));
    modWheel.setTransform(AffineTransform::translation(1.3f, 0.0f));
    pitchLabel.setBounds(49, 676, 64, 12);    // centro ~81
    modLabel.setBounds(109, 676, 64, 12);     // centro ~141

    // Teclas (174..1254, 1080 px): passo da branca 41,5 px. Bounds
    // do topo das pretas (y logico 489 = cena 486) a frente das
    // brancas (757 = cena 734); brancas visiveis de 515 (cena 510).
    keyboard.setBounds(174, 489, 1080, 268);
}


// Janela redimensionavel: o canvas logico 1280x796 e escalado inteiro
// (aspect ratio fixo via constrainer, 0,65x-1,6x). A barra acompanha a
// largura porque faz parte do mesmo canvas. O tamanho escolhido fica
// no estado do plugin (propriedade do ValueTree, salva pela DAW).
void MrMEditor::resized() {
    double scale = jlimit(kMinScale, kMaxScale,
                          (double)getWidth() / (double)kLogicalWidth);
    canvas.setBounds(0, 0, kLogicalWidth, kLogicalHeight);
    canvas.setTransform(AffineTransform::scale((float)scale));
    if (getWidth() > 0)
        processor.apvts.state.setProperty("editorWidth", getWidth(), nullptr);
}

void MrMEditor::paint(Graphics& g) {
    // Fundo atras do canvas (sobra so se o host forcar outra proporcao).
    g.fillAll(Colour(0xff17110b));
}

// Barra superior (36 px logicos): faixa de madeira escura com botoes
// grafite discretos -- presets a esquerda, Check for Updates a direita.
// Sem quebrar a imersao: mesma madeira/serigrafia do gabinete.
void MrMEditor::layoutBar() {
    const int y = 6, h = 24;
    prevPresetButton.setBounds(12, y, 36, h);
    presetNameButton.setBounds(52, y, 340, h);
    nextPresetButton.setBounds(396, y, 36, h);
    savePresetButton.setBounds(444, y, 86, h);
    deletePresetButton.setBounds(534, y, 86, h);
    exportPresetButton.setBounds(624, y, 92, h);
    importPresetButton.setBounds(720, y, 92, h);
    settingsButton.setBounds(874, y, 92, h);
    donateButton.setBounds(970, y, 92, h);
    updateButton.setBounds(kLogicalWidth - 12 - 190, y, 190, h);
}

void MrMEditor::paintScene(Graphics& g) {
    // Barra superior (36 px logicos): faixa de madeira escura com
    // botoes grafite discretos -- presets a esquerda, Check for
    // Updates a direita, combinando com o gabinete 3D (grafite/
    // madeira, mesma luz quente).
    // Ciclo 3: barra no gradiente radial quente do estudio novo
    // (Otto/Luzia: centro #51443D -> bordas #2E2520, laterais medidas
    // #372A21/#32271F) -- sem veio de madeira vazando atras dos
    // campos (Severa ciclo 2) e sem cortar a testeira, que comeca
    // inteira abaixo da barra. Gradiente horizontal simetrico
    // (centro claro) + leve queda vertical.
    {
        // Ciclo 4: barra discreta combinando com o fundo
        // cinematografico (Luzia: poca quente #5C4736 -> borda
        // #2E231B, vinheta 22%): mesmo radial, um passo mais
        // escuro que a cena p/ nao cortar o objeto (Severa P0-7).
        ColourGradient grad(Colour(0xff2b211a), 0.0f, 0.0f,
                            Colour(0xff2b211a), (float)kLogicalWidth, 0.0f,
                            false);
        grad.addColour(0.485, Colour(0xff433325));
        g.setGradientFill(grad);
        g.fillRect(0, 0, kLogicalWidth, kBarHeight);
        ColourGradient shade(Colours::black.withAlpha(0.0f), 0.0f, 0.0f,
                             Colours::black.withAlpha(0.22f), 0.0f,
                             (float)kBarHeight, false);
        g.setGradientFill(shade);
        g.fillRect(0, 0, kLogicalWidth, kBarHeight);
    }
    g.setColour(Colours::black.withAlpha(0.65f));
    g.fillRect(0, kBarHeight - 1, kLogicalWidth, 1);
    g.setColour(Colour(0xffe8c288).withAlpha(0.08f));
    g.fillRect(0, kBarHeight - 2, kLogicalWidth, 1);
    g.setColour(kCream.withAlpha(0.58f));
    auto f = font(11.0f);
    f.setExtraKerningFactor(0.08f);
    g.setFont(f);
    g.drawText("PRESETS", 816, 11, 54, 14, Justification::centred);

    // --- Cena 3D: fundo renderizado (Otto/Luzia) como base ---
    // Imagem 2560x1648 = 2x da cena logica 1280x824 abaixo da barra:
    // gabinete, painel limpo com divisorias, faixa com plaqueta em
    // branco, painel esquerdo com fendas/jacks e teclado completo.
    // Serigrafia, controles (sprites) e texto da plaqueta entram por
    // cima no painel logico escalado a 0,925 em (48,70) -- geometria
    // do contrato de alinhamento (docs/3d-agente-1-otto.md).
    const auto& fundo = panelAssets().fundo;
    if (fundo.isValid()) {
        g.setOpacity(1.0f);
        g.setImageResamplingQuality(Graphics::highResamplingQuality);
        g.drawImage(fundo, 0, kBarHeight, kLogicalWidth,
                    kLogicalHeight - kBarHeight, 0, 0,
                    fundo.getWidth(), fundo.getHeight(), false);
    } else {
        g.setColour(Colour(0xff17110b));
        g.fillRect(0, kBarHeight, kLogicalWidth, kLogicalHeight - kBarHeight);
    }
}

// Escalas serigrafadas reais ao redor de cada knob (sem leituras digitais,
// que nao existem no original). Desenhadas no paint do editor, atras dos
// sliders, com desbotamento leve e deterministico por knob.
void MrMEditor::drawKnobScales(Graphics& g) {
    for (auto& pl : placements) {
        const int seed = knobSeed(pl.id);
        auto centre = Point<float>((float)pl.cx, (float)pl.cy);
        float radius = (float)pl.diameter / 2.0f;
        bool selector = pl.id.startsWith("range") || pl.id.startsWith("wave");
        float halfSweep = selector ? 1.83f : MathConstants<float>::pi * 0.75f;
        auto angleAt = [&](float pos) { return -halfSweep + pos * 2.0f * halfSweep; };
        // Serigrafia branco-creme levemente desbotada, desigual por knob.
        float ink = 0.92f + 0.06f * rnd01(seed, 300);  // cheio p/ o pequeno (0,65x)

        auto tick = [&](float pos, bool major) {
            float a = angleAt(pos);
            g.setColour(kCream.withAlpha(ink * (major ? 0.95f : 0.75f)));
            g.drawLine({centre.getPointOnCircumference(radius + 2.0f, a),
                        centre.getPointOnCircumference(radius + (major ? 5.0f : 4.2f), a)},
                       major ? 1.15f : 0.9f);
        };
        int dimLabel = (int)(rnd01(seed, 350) * 6.0f);  // um rotulo mais gasto
        int labelIndex = 0;
        auto label = [&](float pos, const String& text, float fontSize = 8.5f) {
            float a = angleAt(pos);
            auto np = centre.getPointOnCircumference(radius + 9.0f, a);
            float alpha = ink * (labelIndex++ == dimLabel ? 0.72f : 0.96f);
            g.setColour(kCream.withAlpha(alpha));
            g.setFont(font(fontSize));
            g.drawText(text, Rectangle<float>(np.x - 12.0f, np.y - 5.0f, 24.0f, 10.0f),
                       Justification::centred);
        };
        auto subLabels = [&](const String& left, const String& right) {
            g.setColour(kCream.withAlpha(ink * 0.9f));
            g.setFont(font(7.5f));
            // +3 (ciclo 3): M-SEC./SEC. nao encostam mais na
            // divisoria FILTER/LOUDNESS (y238) nem no titulo da secao.
            g.drawText(left, Rectangle<float>(centre.x - 36.0f, centre.y + radius + 3.0f,
                                              40.0f, 10.0f), Justification::centred);
            g.drawText(right, Rectangle<float>(centre.x - 4.0f, centre.y + radius + 3.0f,
                                               40.0f, 10.0f), Justification::centred);
        };

        if (pl.id.startsWith("range")) {
            // Apostrofo de pes COLADO ao numeral (juiz 3: flutuava).
            // Desenha numero e ' como um bloco so, com o ' encostado na
            // largura real do numero, sem o avanco cheio da fonte.
            const char* names[6] = {"LO", "32", "16", "8", "4", "2"};
            for (int i = 0; i < 6; ++i) {
                float pos = (float)i / 5.0f;
                tick(pos, true);
                float a = angleAt(pos);
                // Ciclo 4: "LO" afastado radialmente (o tick atravessava
                // o glifo) e demais rotulos +1,5 px p/ fora do tick.
                auto np = centre.getPointOnCircumference(
                    radius + (i == 0 ? 13.0f : 10.5f), a);
                float alpha = ink * (labelIndex++ == dimLabel ? 0.72f : 0.96f);
                g.setColour(kCream.withAlpha(alpha));
                auto f = font(8.0f);
                g.setFont(f);
                float numW = GlyphArrangement::getStringWidth(f, names[i]);
                float apoW = i == 0 ? 0.0f
                    : GlyphArrangement::getStringWidth(f, "'") * 0.55f;
                float x0 = np.x - (numW + apoW) / 2.0f;
                g.drawText(names[i],
                           Rectangle<float>(x0, np.y - 5.0f, numW + 2.0f, 10.0f),
                           Justification::centredLeft);
                if (i > 0) {
                    // Apostrofo de pes MENOR e rebaixado (juiz 3: alto e
                    // destacado, lia solto do numeral).
                    g.setFont(font(7.0f));
                    g.drawText("'",
                               Rectangle<float>(x0 + numW - 0.9f, np.y - 3.4f,
                                                apoW + 2.0f, 10.0f),
                               Justification::centredLeft);
                }
            }
        } else if (pl.id.startsWith("wave")) {
            // Simbolos serigrafados: tri, tri/serra (osc3: serra invertida),
            // serra, quadrada, pulso largo (29%), pulso estreito (15%).
            bool osc3 = pl.id == "wave3";
            for (int i = 0; i < 6; ++i) {
                float pos = (float)i / 5.0f;
                tick(pos, true);
                // Simbolo como serigrafia FINA (ciclo 3; juiz 3: traco
                // grosso "chunky", pulsos de dois ciclos liam "on"/pilha
                // de retangulos). Um ciclo por simbolo em caixa 11x7,5,
                // traco 0,9 com alfa cheio da tinta: o pulso estreito
                // vira um espigao unico legivel e o largo um plato unico,
                // como na serigrafia original. Tri-serra assimetrica
                // (pico deslocado, queda ingreme) x serra (rampa + queda
                // vertical) x serra invertida do OSC 3 (subida vertical
                // + rampa descendente): tres silhuetas distintas a 100%.
                // Ciclo 4 (juiz 3: pulsos liam "fL"/pilha, tri-serra x
                // serra quase iguais): serigrafia fina (traco 0,8) em
                // caixa 11,5x7, pulsos CENTRADOS com platôs de 50/29/15%
                // da largura -- a largura do plato e a leitura, sem
                // cauda longa de linha de base; tri-serra com pico e
                // queda proprios, serra de rampa longa + queda vertical,
                // serra invertida (osc 3) com subida vertical a esquerda.
                auto np = centre.getPointOnCircumference(radius + 10.0f, angleAt(pos));
                float w = 11.5f, h = 7.0f;
                float x0 = std::round((np.x - w / 2.0f) * 2.0f) / 2.0f;
                float yTop = std::round((np.y - h / 2.0f) * 2.0f) / 2.0f;
                float yBot = yTop + h, yMid = yTop + h / 2.0f;
                Path wave;
                bool firstPt = true;
                auto pt = [&](float fx, float y) {
                    auto q = Point<float>(x0 + fx * w, y);
                    if (firstPt) { wave.startNewSubPath(q); firstPt = false; }
                    else wave.lineTo(q);
                };
                switch (i) {
                    case 0:  // triangular simetrica
                        pt(0.02f, yMid); pt(0.27f, yTop); pt(0.73f, yBot);
                        pt(0.98f, yMid); break;
                    case 1:
                        if (osc3) {  // serra invertida (so no OSC 3)
                            pt(0.08f, yBot); pt(0.08f, yTop); pt(0.88f, yBot);
                            pt(0.98f, yBot);
                        } else {     // tri-serra: pico deslocado, queda ingreme
                            pt(0.02f, yBot); pt(0.36f, yTop); pt(0.86f, yBot);
                            pt(0.98f, yBot);
                        }
                        break;
                    case 2:  // serra: rampa longa + queda vertical
                        pt(0.02f, yBot); pt(0.82f, yTop); pt(0.82f, yBot);
                        pt(0.98f, yBot); break;
                    case 3:  // quadrada (plato 50%)
                        pt(0.02f, yBot); pt(0.25f, yBot); pt(0.25f, yTop);
                        pt(0.75f, yTop); pt(0.75f, yBot); pt(0.98f, yBot); break;
                    case 4:  // pulso largo (plato 29%)
                        pt(0.02f, yBot); pt(0.355f, yBot); pt(0.355f, yTop);
                        pt(0.645f, yTop); pt(0.645f, yBot); pt(0.98f, yBot); break;
                    default:  // pulso estreito (plato 15%)
                        pt(0.02f, yBot); pt(0.425f, yBot); pt(0.425f, yTop);
                        pt(0.575f, yTop); pt(0.575f, yBot); pt(0.98f, yBot); break;
                }
                g.setColour(kCream.withAlpha(ink * (i == dimLabel ? 0.74f : 0.97f)));
                g.strokePath(wave, PathStrokeType(0.95f, PathStrokeType::mitered,
                                                  PathStrokeType::butt));
            }
        } else if (pl.id.startsWith("detune")) {
            for (int v = -7; v <= 7; ++v) tick((float)(v + 7) / 14.0f, v == 0);
            for (int v : {-7, -5, -3, -1, 1, 3, 5, 7})
                label((float)(v + 7) / 14.0f, String(v), 8.5f);
        } else if (pl.id == "tune") {
            for (int i = 0; i <= 8; ++i) tick((float)i / 8.0f, i % 2 == 0);
            for (int v = -2; v <= 2; ++v) label((float)(v + 2) / 4.0f, String(v));
        } else if (pl.id == "cutoff") {
            for (int i = 0; i <= 8; ++i) tick((float)i / 8.0f, i % 2 == 0);
            for (int v : {-4, -2, 0, 2, 4}) label((float)(v + 4) / 8.0f, String(v));
        } else if (pl.id.endsWith("Attack") || pl.id.endsWith("Decay")) {
            for (int i = 0; i <= 10; ++i) tick((float)i / 10.0f, i % 2 == 0);
            const char* names[6] = {"10", "200", "600", "1", "5", "10"};
            // Ciclo 4: "200" e "5" afastados angularmente dos vizinhos
            // (lia "5 200" colado entre ATTACK e DECAY, passo de 69 px)
            // e fonte 7 -- respiro entre glifos vizinhos >= ~5 px.
            const float poss[6] = {0.0f, 0.225f, 0.40f, 0.60f, 0.775f, 1.0f};
            for (int i = 0; i < 6; ++i) label(poss[i], names[i], 7.5f);
            subLabels("M-SEC.", "SEC.");
        } else {
            // 0-10 com numeros pares (volumes, glide, mix, emphasis,
            // contour, sustain, external input, saida).
            for (int i = 0; i <= 10; ++i) tick((float)i / 10.0f, i % 2 == 0);
            for (int v = 0; v <= 10; v += 2) label((float)v / 10.0f, String(v));
            if (pl.id == "modMix") subLabels("OSC-3", "NOISE");
        }
    }
}

void MrMEditor::paintPanel(Graphics& g) {
    // Painel logico transparente sobre o fundo 3D: gabinete, painel,
    // divisorias verticais (cena x228/479/773/1024/1163 = logico
    // 195/466/784/1055/1205), faixa, plaqueta em branco, painel
    // esquerdo com fendas/jacks GLIDE/DECAY e teclado ja vem
    // renderizados no fundo. Aqui so a serigrafia por codigo (rotulos
    // dos controles sao Labels; escalas/titulos/linhas/ON aqui), os
    // LEDs sprite, o jack PHONES decorativo (que o fundo nao tem)
    // e o texto da
    // plaqueta. Sem desenho procedural de gabinete/painel/teclado.
    g.setImageResamplingQuality(Graphics::highResamplingQuality);

    // Divisoria horizontal FILTER/LOUDNESS (as verticais vem do fundo).
    g.setColour(kCream.withAlpha(0.55f));
    g.fillRect(786, 238, 267, 1);

    // Linhas serigrafadas do MIXER ligando cada switch ao seu knob:
    // OSC 1/2/3 tem o VOLUME a ESQUERDA do rocker; EXTERNAL INPUT e
    // NOISE tem o knob a DIREITA -- a linha sai a direita do switch ate
    // o knob (original; nos ciclos 1-2 flutuava a esquerda, sem ligar
    // a nada). Conferidas as 5 fileiras.
    g.setColour(kCream.withAlpha(0.50f));
    for (int y : {114, 202, 304}) g.fillRect(578, y, 22, 1);   // OSC -> switch
    for (int y : {158, 246}) g.fillRect(650, y, 12, 1);        // switch -> EXTERNAL/NOISE (para antes do "2")

    // "ON" serigrafado embaixo (a direita) dos rockers, como no original;
    // um deles levemente mais desbotado (desgaste desigual da serigrafia).
    g.setFont(font(8.0f));
    auto onLabel = [&g](int cx, int cy, float alpha = 0.90f) {
        g.setColour(kCream.withAlpha(alpha));
        g.drawText("ON", cx - 4, cy, 30, 10, Justification::centredRight);
    };
    onLabel(158, 143);          // OSCILLATOR MODULATION
    onLabel(819, 121);          // FILTER MODULATION (corpo ate 119,5)
    // KEYBOARD CONTROL 1/2: ON recuado p/ esquerda (ciclo 3) -- o
    // "200"/"10"/"M-SEC." da escala do FILTER ATTACK (cx877) colidia
    // com o ON e com KEYBOARD/CONTROL; glifo do ON termina x831,
    // respiro de ~9 px ate o "200" (x840).
    onLabel(805, 178);          // KEYBOARD CONTROL 1
    onLabel(805, 225, 0.72f);   // KEYBOARD CONTROL 2 (mais gasto)
    onLabel(1168, 125);         // MAIN OUTPUT
    onLabel(1145, 201);         // A-440
    // GLIDE/DECAY "ON" desenhado junto aos jacks, depois da cama do
    // teclado (senao a cama cobre a serigrafia do painel esquerdo).
    // "KEYBOARD CONTROL" entre os dois rockers laranja (layout
    // original), abaixo do ON do primeiro e acima do segundo.
    g.setColour(kCream.withAlpha(0.94f));
    g.setFont(font(7.3f));
    // Centro recuado p/ x810 (ciclo 3): glifo termina ~x831, sem
    // colidir com o "200" do FILTER ATTACK nem com a divisoria x784.
    g.drawText("KEYBOARD", 774, 186, 72, 9, Justification::centred);
    g.drawText("CONTROL", 774, 194, 72, 9, Justification::centred);
    g.setFont(font(8.0f));
    g.setColour(kCream.withAlpha(0.90f));
    g.drawText("ON", 196, 329, 24, 10, Justification::centred);   // OSC.3 CONTROL
    g.drawText("PINK", 740, 272, 44, 11, Justification::centred); // WHITE/PINK
    g.drawText("ON", 1217, 283, 24, 10, Justification::centred);  // POWER
    // WHITE/PINK (ciclo 3): sprite vertical com metade SUPERIOR
    // saliente no WHITE (frame 0) e INFERIOR no PINK (frame 1) --
    // aponta p/ o nome serigrafado, sem marcadores laterais (os
    // pontos esquerda/direita do ciclo 2 sairam).

    drawKnobScales(g);

    // Titulos (docs §7.5): secao 16 px peso regular na base da coluna,
    // subtitulos 11-12, serigrafia branco-creme levemente desbotada.
    // Ciclo 4: titulos um degrau menores e tracking curto (arejado
    // como a serigrafia vintage, nao UI): secao 15, subtitulo 10-11.
    // Painel do fundo novo: placa de cena y92..366 = logico 63..359.
    // Titulos/subtitulos todos dentro da placa, com margem (ciclo 2:
    // FILTER estava impresso na madeira da testeira e os titulos de
    // secao encostavam na borda inferior).
    auto sectionTitle = [&g](const String& text, int x, int w) {
        auto f = font(15.0f);
        f.setExtraKerningFactor(0.02f);
        g.setFont(f);
        g.setColour(kCream.withAlpha(0.96f));
        g.drawText(text, x, 341, w, 16, Justification::centred);
    };
    g.setColour(kCream.withAlpha(0.94f));
    g.setFont(font(10.5f));
    g.drawText("OSCILLATOR-1", 287, 64, 110, 13, Justification::centred);
    g.setFont(font(8.5f));
    g.drawText("FREQUENCY", 287, 78, 110, 11, Justification::centred);
    g.setFont(font(10.5f));
    g.drawText("OSCILLATOR-2", 287, 146, 110, 13, Justification::centred);
    g.drawText("OSCILLATOR-3", 287, 250, 110, 13, Justification::centred);
    // FILTER dentro do painel, acima do EMPHASIS e entre
    // CUTOFF/CONTOUR, na hierarquia dos outros subtitulos (10,5 px,
    // como OSCILLATOR-1/2/3; ciclo 3, Severa P0-8).
    g.setFont(font(10.5f));
    g.drawText("FILTER", 906, 50, 80, 13, Justification::centred);
    g.setFont(font(11.0f));
    g.drawText("LOUDNESS CONTOUR", 881, 240, 130, 12, Justification::centred);

    sectionTitle("CONTROLLERS", 30, 161);
    sectionTitle("OSCILLATOR BANK", 199, 263);
    sectionTitle("MIXER", 470, 310);
    sectionTitle("MODIFIERS", 788, 263);
    sectionTitle("OUTPUT", 1059, 142);

    // OVERLOAD: LED sprite a DIREITA do EXTERNAL INPUT VOLUME, rotulo
    // acima; apagado quase preto, aceso com halo (crossfade pelo
    // brilho). Acende pelo drive do caminho externo
    // (processor.overloadLevel >= 1,0), mesmo com o switch desligado.
    {
        float level = processor.overloadLevel.load();
        bool lit = level > 1.0f;
        float glow = lit ? jlimit(0.35f, 1.0f, 0.35f + (level - 1.0f) * 0.8f) : 0.0f;
        auto dest = Rectangle<float>(756.0f - 12.0f, 162.0f - 12.0f, 24.0f, 24.0f);
        drawSpriteFrame(g, panelAssets().ledOverload, 0, 2, 64, 64, dest);
        if (glow > 0.0f)
            drawSpriteFrame(g, panelAssets().ledOverload, 1, 2, 64, 64, dest, glow);
        g.setColour(kCream.withAlpha(0.82f));
        g.setFont(font(7.5f));
        g.drawText("OVERLOAD", 728, 135, 56, 10, Justification::centred);
    }

    // PHONES: jack 1/4" com aro metalico fino (O 23 px; docs §7.5) e
    // furo preto, rotulo acima; tarnish e poeira na fresta. Ciclo
    // 5 (decisao do Ciro pelo visual): o jack FICA decorativo, com
    // o rotulo PHONES proprio -- o knob vizinho virou REVERB com
    // rotulo dele, sem confusao entre os dois; tirar o jack
    // deixaria um quadrante vazio sob o A-440 e quebraria a
    // fidelidade do painel (jacks decorativos ja sao a convencao
    // dos GLIDE/DECAY). Nao altera o audio, como antes.
    {
        drawJack(g, Point<float>(1168.0f, 278.0f), 11.5f, knobSeed("phones"), 1.0f);
        g.setColour(kCream.withAlpha(0.86f));
        g.setFont(font(8.5f));
        g.drawText("PHONES", 1140, 239, 56, 11, Justification::centred);
    }

    // Piloto POWER: LED sprite acima do rotulo POWER e do rocker
    // preto vertical (aceso com o instrumento ligado).
    {
        bool powerOn = processor.apvts.getRawParameterValue("power")->load() > 0.5f;
        auto dest = Rectangle<float>(1229.0f - 12.0f, 200.0f - 12.0f, 24.0f, 24.0f);
        drawSpriteFrame(g, panelAssets().ledPower, powerOn ? 1 : 0, 2, 64, 64, dest);
    }

    // Plaqueta: placa em branco do fundo novo (ciclo 3, medido:
    // fundo x971..1151, y382..463, centro fundo (1061,423) = logico
    // (1095,420); metal acetinado #1E1813, sem sombra-placa).
    // Texto por codigo com margem dos parafusos e SEM estourar
    // (Severa P0-6: branco-creme contido, nao branco de UI):
    // "Mr. M" 118 px de largura a alfa 0,90 + "Versao: X" 16 px a
    // alfa 0,76 logo abaixo, da fonte unica JucePlugin_VersionString
    // (tamanho dobrado pedido pelo Gabriel mantido), sombra curta
    // de relevo.
    {
        // Ciclo 4: "Versao: X" MANTIDA (pedido do Gabriel, nao sai),
        // mas como GRAVACAO na placa, nao segunda linha de cartao
        // (Severa P0-6): tinta quente rebaixada, sulco com fio de
        // luz embaixo e sombra em cima (luz cinematografica de
        // cima-esquerda), tracking de estampa. Idem o logo, um
        // passo menos branco de UI.
        const float cx = 1095.0f, cy = 420.0f;
        drawMrMLogo(g, Point<float>(cx - 59.0f, cy - 32.0f + 0.9f),
                    118.0f, Colour(0xffffe2b0).withAlpha(0.16f));
        drawMrMLogo(g, Point<float>(cx - 59.0f, cy - 32.0f - 0.6f),
                    118.0f, Colours::black.withAlpha(0.55f));
        drawMrMLogo(g, Point<float>(cx - 59.0f, cy - 32.0f),
                    118.0f, Colour(0xffd9cdb4).withAlpha(0.84f));
        auto versionText = String("Version: ")
                         + JucePlugin_VersionString;
        auto vf = font(15.0f);
        vf.setExtraKerningFactor(0.10f);
        g.setFont(vf);
        auto vArea = Rectangle<float>(cx - 80.0f, cy + 5.0f, 160.0f, 22.0f);
        g.setColour(Colour(0xffffe2b0).withAlpha(0.20f));  // fio do sulco
        g.drawText(versionText, vArea.translated(0.0f, 0.9f),
                   Justification::centred);
        g.setColour(Colours::black.withAlpha(0.65f));       // sombra do sulco
        g.drawText(versionText, vArea.translated(0.0f, -0.6f),
                   Justification::centred);
        g.setColour(Colour(0xffb3a58c).withAlpha(0.72f));   // tinta gravada
        g.drawText(versionText, vArea, Justification::centred);
    }

    // "ON" dos GLIDE/DECAY junto aos jacks do fundo (painel esquerdo).
    g.setFont(font(8.0f));
    g.setColour(kCream.withAlpha(0.90f));
    // Abaixo dos rotulos GLIDE/DECAY, a esquerda dos rockers: a
    // direita, o ON do GLIDE cairia sob o corpo do DECAY (par
    // subiu no ciclo 3) e o do DECAY sobre o bezel da fenda MOD.
    g.drawText("ON", 88, 515, 30, 10, Justification::centredRight);   // GLIDE
    // DECAY: ON deslocado p/ esquerda, fora do bezel da fenda MOD
    // (que comeca fundo y535 / x160); glifo termina logico x118.
    g.drawText("ON", 88, 541, 30, 10, Justification::centredRight);   // DECAY
}


// ------------------------------------------------------------------ presets
// Barra superior (v0.7.1): fabrica embutido + usuario em
// userApplicationDataDirectory/MrM/Presets (mesma pasta em VST3 e
// standalone). Trocar de preset so escreve parametros (notificando o
// host); nota ativa continua soando com os novos valores, sem reset.

void MrMEditor::refreshPresetLists() {
    factoryPresetList = mrm::presets::factoryPresets();
    userPresetList = mrm::presets::loadUserPresets(
        mrm::presets::userPresetsDirectory());
}

std::vector<mrm::presets::Preset> MrMEditor::allPresets() const {
    std::vector<mrm::presets::Preset> all = factoryPresetList;
    all.insert(all.end(), userPresetList.begin(), userPresetList.end());
    return all;
}

int MrMEditor::currentPresetIndex(
    const std::vector<mrm::presets::Preset>& all) const {
    for (int i = 0; i < (int)all.size(); ++i)
        if (all[(size_t)i].name == currentPresetName
            && all[(size_t)i].isUser == currentPresetIsUser)
            return i;
    return -1;
}

void MrMEditor::loadPreset(const mrm::presets::Preset& preset) {
    mrm::presets::applyPreset(processor.apvts, preset);
    currentPresetName = preset.name;
    currentPresetCategory = preset.category;
    currentPresetIsUser = preset.isUser;
    currentPresetModified = false;
    presetBaseline = mrm::presets::baselineNormalised(processor.apvts, preset);
    processor.apvts.state.setProperty("presetName", currentPresetName, nullptr);
    processor.apvts.state.setProperty("presetIsUser", currentPresetIsUser, nullptr);
    processor.apvts.state.setProperty("presetModified", false, nullptr);
    refreshSegmented();
    updatePresetBar();
}

void MrMEditor::stepPreset(int direction) {
    auto all = allPresets();
    if (all.empty()) return;
    int index = currentPresetIndex(all);
    int next = index < 0 ? (direction > 0 ? 0 : (int)all.size() - 1)
                         : (index + direction + (int)all.size())
                               % (int)all.size();
    loadPreset(all[(size_t)next]);
}

void MrMEditor::showPresetMenu() {
    refreshPresetLists();  // pega presets salvos em outra instancia
    auto all = allPresets();
    int current = currentPresetIndex(all);
    PopupMenu menu;
    String lastCategory;
    PopupMenu categoryMenu;
    auto flushCategory = [&] {
        if (lastCategory.isNotEmpty())
            menu.addSubMenu(lastCategory, categoryMenu);
        categoryMenu = PopupMenu();
    };
    for (int i = 0; i < (int)all.size(); ++i) {
        const auto& preset = all[(size_t)i];
        String category = preset.isUser
                              ? String::fromUTF8("Meus presets")
                              : preset.category;
        if (category != lastCategory) {
            flushCategory();
            lastCategory = category;
        }
        categoryMenu.addItem(i + 1, preset.name, true, i == current);
    }
    flushCategory();
    SafePointer<MrMEditor> safe(this);
    menu.showMenuAsync(
        PopupMenu::Options().withTargetComponent(&presetNameButton),
        [safe, all](int result) {
            if (safe != nullptr && result >= 1 && result <= (int)all.size())
                safe->loadPreset(all[(size_t)result - 1]);
        });
}

void MrMEditor::updatePresetBar() {
    mrm::presets::Preset shown;
    shown.name = currentPresetName;
    shown.category = currentPresetCategory;
    presetNameButton.setButtonText(
        mrm::presets::displayName(shown, currentPresetModified));
    deletePresetButton.setEnabled(currentPresetIsUser);
    // Tooltip com a referencia/descricao do preset atual, se houver.
    String tooltip = String::fromUTF8("Preset atual — clique p/ escolher");
    for (const auto& preset : allPresets()) {
        if (preset.name == currentPresetName
            && preset.isUser == currentPresetIsUser) {
            if (preset.reference.isNotEmpty())
                tooltip = preset.reference;
            if (preset.description.isNotEmpty())
                tooltip += "\n" + preset.description;
            break;
        }
    }
    presetNameButton.setTooltip(tooltip);
}

void MrMEditor::refreshModifiedState() {
    if (presetBaseline.empty()) return;  // ex.: preset excluido, "*" fica
    bool modified = mrm::presets::isModified(
        presetBaseline, mrm::presets::currentNormalised(processor.apvts));
    if (modified != currentPresetModified) {
        currentPresetModified = modified;
        processor.apvts.state.setProperty("presetModified", modified, nullptr);
        updatePresetBar();
    }
}

void MrMEditor::restorePresetIdentity() {
    currentPresetName = processor.apvts.state
                            .getProperty("presetName", "Init")
                            .toString();
    currentPresetIsUser = (bool)processor.apvts.state.getProperty(
        "presetIsUser", false);
    bool savedModified = (bool)processor.apvts.state.getProperty(
        "presetModified", false);
    for (const auto& preset : allPresets()) {
        if (preset.name == currentPresetName
            && preset.isUser == currentPresetIsUser) {
            currentPresetCategory = preset.category;
            presetBaseline = mrm::presets::baselineNormalised(
                processor.apvts, preset);
            currentPresetModified = savedModified
                || mrm::presets::isModified(
                       presetBaseline,
                       mrm::presets::currentNormalised(processor.apvts));
            return;
        }
    }
    // "Init", preset do usuario apagado fora do plugin, ou estado antigo
    // sem nome: linha de base = som atual; mexer em knob marca "*".
    currentPresetCategory = {};
    currentPresetIsUser = false;
    presetBaseline = mrm::presets::currentNormalised(processor.apvts);
    currentPresetModified = savedModified;
}

// ------------------------------------------------- Settings / MIDI Learn
namespace {
// Painel de configuracoes (v0.7.4): overlay sobre o canvas logico.
// Topo: controles globais (pitch range, velocity, master tune,
// qualidade, unison detune, output gain). Embaixo: todos os
// parametros com CC editavel + Learn/Clear. Textos em ingles (fonte
// do painel sem acentos na maquina do Gabriel).
class SettingsPanel : public Component, private Timer {
public:
    SettingsPanel(MrMProcessor& proc, std::function<void()> onClose)
        : processor(proc), closeFn(std::move(onClose)) {
        setComponentID("settingsPanel");
        title.setText("Settings", dontSendNotification);
        title.setFont(font(20.0f, true));
        title.setColour(Label::textColourId, kCream);
        addAndMakeVisible(title);
        closeButton.setButtonText("Close");
        closeButton.setComponentID("settingsClose");
        closeButton.onClick = [this] { if (closeFn) closeFn(); };
        addAndMakeVisible(closeButton);

        auto addSlider = [this](const char* id, const String& label,
                                double lo, double hi, double step,
                                const String& suffix) {
            auto row = std::make_unique<ControlRow>();
            row->label.setText(label, dontSendNotification);
            row->label.setFont(font(12.5f));
            row->label.setColour(Label::textColourId, kCream);
            row->slider.setSliderStyle(Slider::LinearHorizontal);
            row->slider.setRange(lo, hi, step);
            row->slider.setTextBoxStyle(Slider::TextBoxRight, false, 74, 20);
            row->slider.setTextValueSuffix(suffix);
            row->slider.setNumDecimalPlacesToDisplay(step >= 1 ? 0 : step >= 0.1 ? 1 : 2);
            row->slider.setLookAndFeel(&plainLookAndFeel);
            row->slider.setComponentID(String("set_") + id);
            row->attachment = std::make_unique<
                AudioProcessorValueTreeState::SliderAttachment>(
                processor.apvts, id, row->slider);
            int decimals = step >= 1 ? 0 : step >= 0.1 ? 1 : 2;
            row->slider.setNumDecimalPlacesToDisplay(decimals);
            row->slider.textFromValueFunction =
                [decimals](double v) { return String(v, decimals); };
            row->slider.updateText();
            addAndMakeVisible(row->label);
            addAndMakeVisible(row->slider);
            controls.push_back(std::move(row));
        };
        addSlider("pitchBendRange", "Pitch Bend Range", 0, 24, 1, " st");
        addSlider("velocity", "Velocity Amount", 0, 1, 0.01, "");
        addSlider("masterTune", "Master Tune (A4)", 415.3, 466.2, 0.1, " Hz");
        addSlider("unisonDetune", "Unison Detune", 0, 50, 0.5, " cents");
        addSlider("outputGain", "Output Gain", -24, 12, 0.5, " dB");

        velocityOnButton.setButtonText("Velocity On");
        velocityOnButton.setComponentID("set_velocityOn");
        velocityOnAttachment = std::make_unique<
            AudioProcessorValueTreeState::ButtonAttachment>(
            processor.apvts, "velocityOn", velocityOnButton);
        addAndMakeVisible(velocityOnButton);

        auto addCombo = [this](const char* id, const String& label,
                               const StringArray& items) {
            auto row = std::make_unique<ComboRow>();
            row->label.setText(label, dontSendNotification);
            row->label.setFont(font(12.5f));
            row->label.setColour(Label::textColourId, kCream);
            row->combo.addItemList(items, 1);
            row->combo.setComponentID(String("set_") + id);
            row->attachment = std::make_unique<
                AudioProcessorValueTreeState::ComboBoxAttachment>(
                processor.apvts, id, row->combo);
            addAndMakeVisible(row->label);
            addAndMakeVisible(row->combo);
            combos.push_back(std::move(row));
        };
        addCombo("velocityCurve", "Velocity Curve", {"Linear", "Soft", "Hard"});
        addCombo("quality", "Quality", {"High (4x)", "Eco (2x)"});

        ccTitle.setText("MIDI CC Assignments  (right-click any control on the panel to learn)",
                        dontSendNotification);
        ccTitle.setFont(font(13.0f, true));
        ccTitle.setColour(Label::textColourId, kCream);
        addAndMakeVisible(ccTitle);
        clearAllButton.setButtonText("Clear All");
        clearAllButton.onClick = [this] {
            for (auto& r : rows) processor.setCcForParam(r->id, -1);
            processor.cancelMidiLearn();
            refreshRows();
        };
        addAndMakeVisible(clearAllButton);

        for (auto* param : processor.getParameters()) {
            auto* ranged = dynamic_cast<RangedAudioParameter*>(param);
            if (ranged == nullptr) continue;
            auto row = std::make_unique<CcRow>();
            row->id = ranged->paramID;
            row->name.setText(ranged->getName(64), dontSendNotification);
            row->name.setFont(font(12.0f));
            row->name.setColour(Label::textColourId, kCream);
            row->cc.setInputRestrictions(3, "0123456789");
            row->cc.setTextToShowWhenEmpty("--", kCream.withAlpha(0.4f));
            row->cc.setJustification(Justification::centred);
            row->cc.setComponentID("cc_" + row->id);
            row->cc.onReturnKey = [this, r = row.get()] { commitCc(*r); };
            row->cc.onFocusLost = [this, r = row.get()] { commitCc(*r); };
            row->learn.setButtonText("Learn");
            row->learn.setComponentID("learn_" + row->id);
            row->learn.onClick = [this, id = row->id] {
                if (processor.midiLearnTargetId() == id)
                    processor.cancelMidiLearn();
                else
                    processor.beginMidiLearn(id);
                refreshRows();
            };
            row->clear.setButtonText("Clear");
            row->clear.onClick = [this, id = row->id] {
                processor.setCcForParam(id, -1);
                refreshRows();
            };
            ccContent.addAndMakeVisible(row->name);
            ccContent.addAndMakeVisible(row->cc);
            ccContent.addAndMakeVisible(row->learn);
            ccContent.addAndMakeVisible(row->clear);
            rows.push_back(std::move(row));
        }
        viewport.setViewedComponent(&ccContent, false);
        viewport.setScrollBarsShown(true, false);
        addAndMakeVisible(viewport);
        refreshRows();
        startTimerHz(8);
    }

    void paint(Graphics& g) override {
        g.fillAll(Colours::black.withAlpha(0.55f));
        auto box = boxBounds().toFloat();
        g.setColour(Colour(0xff24201c));
        g.fillRoundedRectangle(box, 10.0f);
        g.setColour(Colour(0xffe8c288).withAlpha(0.35f));
        g.drawRoundedRectangle(box.reduced(0.5f), 10.0f, 1.0f);
    }
    void resized() override {
        auto box = boxBounds().reduced(22, 16);
        title.setBounds(box.removeFromTop(28).withWidth(300));
        closeButton.setBounds(boxBounds().getRight() - 110,
                              boxBounds().getY() + 16, 88, 26);
        box.removeFromTop(6);
        // Controles globais em duas colunas.
        auto controlsArea = box.removeFromTop(150);
        int colW = controlsArea.getWidth() / 2 - 10;
        int idx = 0;
        auto place = [&](Component& label, Component& ctrl) {
            int col = idx % 2, rowI = idx / 2;
            int x = controlsArea.getX() + col * (colW + 20);
            int y = controlsArea.getY() + rowI * 36;
            label.setBounds(x, y, 150, 24);
            ctrl.setBounds(x + 154, y, colW - 154, 24);
            ++idx;
        };
        for (auto& c : controls) place(c->label, c->slider);
        for (auto& c : combos) place(c->label, c->combo);
        velocityOnButton.setBounds(controlsArea.getX() + (colW + 20),
                                   controlsArea.getY() + 3 * 36, 160, 24);
        box.removeFromTop(8);
        auto ccHead = box.removeFromTop(26);
        ccTitle.setBounds(ccHead.withWidth(ccHead.getWidth() - 110));
        clearAllButton.setBounds(ccHead.getRight() - 100, ccHead.getY(), 100, 24);
        viewport.setBounds(box);
        int rowH = 30;
        ccContent.setSize(box.getWidth() - 14, rowH * (int)rows.size());
        for (int i = 0; i < (int)rows.size(); ++i) {
            auto& r = *rows[(size_t)i];
            int y = i * rowH;
            r.name.setBounds(4, y + 3, 330, 24);
            r.cc.setBounds(342, y + 3, 56, 24);
            r.learn.setBounds(406, y + 3, 110, 24);
            r.clear.setBounds(524, y + 3, 76, 24);
        }
    }
    void mouseDown(const MouseEvent& e) override {
        if (!boxBounds().contains(e.getPosition()) && closeFn) closeFn();
    }

private:
    Rectangle<int> boxBounds() const {
        return getLocalBounds().withSizeKeepingCentre(860, 700);
    }
    struct ControlRow {
        Label label; Slider slider;
        std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> attachment;
    };
    struct ComboRow {
        Label label; ComboBox combo;
        std::unique_ptr<AudioProcessorValueTreeState::ComboBoxAttachment> attachment;
    };
    struct CcRow {
        String id; Label name; TextEditor cc;
        TextButton learn, clear;
    };
    void commitCc(CcRow& r) {
        auto text = r.cc.getText().trim();
        if (text.isEmpty()) processor.setCcForParam(r.id, -1);
        else {
            int cc = text.getIntValue();
            if (cc >= 0 && cc <= 127 && !MrMProcessor::isReservedCc(cc))
                processor.setCcForParam(r.id, cc);
        }
        refreshRows();
    }
    void refreshRows() {
        auto target = processor.midiLearnTargetId();
        for (auto& r : rows) {
            int cc = processor.ccForParam(r->id);
            if (!r->cc.hasKeyboardFocus(true))
                r->cc.setText(cc >= 0 ? String(cc) : String(),
                              dontSendNotification);
            r->learn.setButtonText(target == r->id ? "Move a control..."
                                                   : "Learn");
        }
    }
    void timerCallback() override {
        processor.flushMidiMapToState();
        refreshRows();
    }

    MrMProcessor& processor;
    LookAndFeel_V4 plainLookAndFeel;  // sliders fora do desenho das rodas
    std::function<void()> closeFn;
    Label title, ccTitle;
    TextButton closeButton, clearAllButton, velocityOnButton;
    std::unique_ptr<AudioProcessorValueTreeState::ButtonAttachment>
        velocityOnAttachment;
    std::vector<std::unique_ptr<ControlRow>> controls;
    std::vector<std::unique_ptr<ComboRow>> combos;
    Viewport viewport;
    Component ccContent;
    std::vector<std::unique_ptr<CcRow>> rows;
};
}  // namespace

void MrMEditor::showSettings() {
    if (settingsPanel != nullptr) return;
    settingsPanel = std::make_unique<SettingsPanel>(
        processor, [this] { hideSettings(); });
    settingsPanel->setBounds(0, 0, kLogicalWidth, kLogicalHeight);
    canvas.addAndMakeVisible(*settingsPanel);
    settingsPanel->toFront(false);
}
void MrMEditor::hideSettings() {
    processor.cancelMidiLearn();
    if (settingsPanel != nullptr) {
        canvas.removeChildComponent(settingsPanel.get());
        settingsPanel.reset();
    }
}
void MrMEditor::showMidiLearnMenu(const String& paramId, Component& target) {
    auto* param = processor.apvts.getParameter(paramId);
    if (param == nullptr) return;
    int cc = processor.ccForParam(paramId);
    PopupMenu menu;
    menu.addSectionHeader(param->getName(64));
    menu.addItem(1, "MIDI Learn (move a control on your controller)");
    if (cc >= 0)
        menu.addItem(2, "Clear MIDI CC " + String(cc));
    menu.addItem(3, "Open Settings...");
    SafePointer<MrMEditor> safe(this);
    menu.showMenuAsync(
        PopupMenu::Options().withTargetComponent(&target),
        [safe, paramId](int result) {
            if (safe == nullptr) return;
            if (result == 1) safe->processor.beginMidiLearn(paramId);
            else if (result == 2) safe->processor.setCcForParam(paramId, -1);
            else if (result == 3) safe->showSettings();
        });
}
void MrMEditor::showDonateMenu() {
    PopupMenu menu;
    menu.addSectionHeader("Support Yaguarete Audio");
    menu.addItem(1, "Pix (copy code)");
    menu.addItem(2, "Revolut (USD / other currencies)");
    menu.addItem(3, "Support page");
    SafePointer<MrMEditor> safe(this);
    menu.showMenuAsync(
        PopupMenu::Options().withTargetComponent(&donateButton),
        [safe](int result) {
            if (safe == nullptr) return;
            if (result == 1) {
                SystemClipboard::copyTextToClipboard(
                    "00020126580014BR.GOV.BCB.PIX0136cb772a46-046a-4ef5-b193-"
                    "8740e7a0aba25204000053039865802BR5925Gabriel Miranda "
                    "Figueired6009SAO PAULO621405102S5ACghTRP63045F11");
                safe->showInfoDialog(
                    "Pix",
                    "Pix code copied. Paste it in your bank app to support "
                    "Yaguarete Audio. Thank you!");
            } else if (result == 2) {
                URL("https://revolut.me/gabrielmfigueiredo").launchInDefaultBrowser();
            } else if (result == 3) {
                URL("https://gabrielmirandafigueiredo.github.io/Mr-M-VST3/")
                    .launchInDefaultBrowser();
            }
        });
}

void MrMEditor::showInfoDialog(const String& title, const String& message) {
    AlertWindow::showMessageBoxAsync(AlertWindow::InfoIcon, title, message,
                                     "OK", this);
}

void MrMEditor::savePresetDialog() {
    auto* dialog = new AlertWindow(
        "Salvar preset",
        String::fromUTF8("Nome do preset (fica na sua pasta de presets, "
                         "disponível na DAW e no standalone):"),
        AlertWindow::NoIcon, this);
    dialog->addTextEditor("name", currentPresetName, "Nome:");
    dialog->addButton("Salvar", 1, KeyPress(KeyPress::returnKey));
    dialog->addButton("Cancelar", 0, KeyPress(KeyPress::escapeKey));
    SafePointer<MrMEditor> safe(this);
    dialog->enterModalState(
        true,
        ModalCallbackFunction::create([safe, dialog](int result) {
            String name = dialog->getTextEditorContents("name").trim();
            delete dialog;
            if (safe == nullptr || result != 1) return;
            if (name.isEmpty()) {
                safe->showInfoDialog("Salvar preset",
                                     String::fromUTF8("Give the preset a name."));
                return;
            }
            auto preset = mrm::presets::captureCurrent(
                safe->processor.apvts, name);
            auto directory = mrm::presets::userPresetsDirectory();
            auto file = mrm::presets::saveUserPreset(directory, preset);
            if (file == File()) {
                safe->showInfoDialog(
                    "Salvar preset",
                    String::fromUTF8("Could not save to:\n")
                        + directory.getFullPathName());
                return;
            }
            // Mesmo nome de preset do usuario sobrescreve o arquivo.
            safe->refreshPresetLists();
            preset.file = file;
            safe->loadPreset(preset);
        }),
        false);
}

void MrMEditor::deletePresetDialog() {
    if (!currentPresetIsUser) return;
    String name = currentPresetName;
    SafePointer<MrMEditor> safe(this);
    AlertWindow::showOkCancelBox(
        AlertWindow::QuestionIcon, "Excluir preset",
        String::fromUTF8("Excluir o preset \"") + name
            + String::fromUTF8("\"? O som atual continua tocando, "
                               "mas o arquivo é apagado."),
        "Excluir", "Cancelar", this,
        ModalCallbackFunction::create([safe, name](int result) {
            if (safe == nullptr || result != 1) return;
            for (const auto& preset : safe->userPresetList) {
                if (preset.name == name
                    && mrm::presets::deleteUserPreset(preset)) {
                    safe->refreshPresetLists();
                    safe->currentPresetIsUser = false;
                    safe->currentPresetCategory = {};
                    safe->presetBaseline.clear();
                    safe->currentPresetModified = true;  // som sem arquivo
                    safe->processor.apvts.state.setProperty(
                        "presetIsUser", false, nullptr);
                    safe->processor.apvts.state.setProperty(
                        "presetModified", true, nullptr);
                    safe->updatePresetBar();
                    return;
                }
            }
            safe->showInfoDialog(
                "Excluir preset",
                String::fromUTF8("Could not delete the preset file."));
        }));
}

void MrMEditor::exportPreset() {
    auto preset = mrm::presets::captureCurrent(processor.apvts,
                                               currentPresetName);
    for (const auto& known : allPresets())
        if (known.name == currentPresetName
            && known.isUser == currentPresetIsUser)
            preset.description = known.description;
    fileChooser = std::make_unique<FileChooser>(
        "Exportar preset",
        File::getSpecialLocation(File::userDocumentsDirectory)
            .getChildFile(File::createLegalFileName(currentPresetName)
                          + ".mrmpreset"),
        "*.mrmpreset;*.json");
    SafePointer<MrMEditor> safe(this);
    fileChooser->launchAsync(
        FileBrowserComponent::saveMode
            | FileBrowserComponent::canSelectFiles
            | FileBrowserComponent::warnAboutOverwriting,
        [safe, preset](const FileChooser& chooser) {
            if (safe == nullptr) return;
            auto file = chooser.getResult();
            if (file == File()) return;
            if (!file.replaceWithText(mrm::presets::presetToJson(preset)))
                safe->showInfoDialog(
                    "Exportar preset",
                    String::fromUTF8("Could not write:\n")
                        + file.getFullPathName());
        });
}

void MrMEditor::importPreset() {
    fileChooser = std::make_unique<FileChooser>(
        "Importar preset",
        File::getSpecialLocation(File::userDocumentsDirectory),
        "*.mrmpreset;*.json");
    SafePointer<MrMEditor> safe(this);
    fileChooser->launchAsync(
        FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
        [safe](const FileChooser& chooser) {
            if (safe == nullptr) return;
            auto file = chooser.getResult();
            if (file == File()) return;
            auto parsed = mrm::presets::presetFromJson(
                file.loadFileAsString());
            int known = 0;
            if (parsed.has_value())
                for (const auto& [id, value] : parsed->params) {
                    (void)value;
                    if (safe->processor.apvts.getParameter(id) != nullptr)
                        ++known;
                }
            if (!parsed.has_value() || known == 0) {
                safe->showInfoDialog(
                    "Importar preset",
                    String::fromUTF8("Invalid file: not a preset "
                                     "do Mr. M (.mrmpreset/.json)."));
                return;
            }
            // Importado vira preset do usuario (persiste na lista).
            // Colisao de nome ganha sufixo em vez de sobrescrever.
            auto directory = mrm::presets::userPresetsDirectory();
            String baseName = parsed->name;
            for (int suffix = 2;
                 mrm::presets::fileForUserPreset(directory, parsed->name)
                     .existsAsFile();
                 ++suffix)
                parsed->name = baseName + " " + String(suffix);
            auto saved = mrm::presets::saveUserPreset(directory, *parsed);
            if (saved == File()) {
                safe->showInfoDialog(
                    "Importar preset",
                    String::fromUTF8("Could not save to:\n")
                        + directory.getFullPathName());
                return;
            }
            safe->refreshPresetLists();
            parsed->isUser = true;
            parsed->category = "User";
            parsed->file = saved;
            safe->loadPreset(*parsed);
        });
}

// ------------------------------------------------------------------ updates
// Check for Updates (v0.7.1): SOMENTE no clique do botao -- sem check
// automatico em background. Rede em thread separada com timeout curto;
// nada baixa nem executa sem confirmacao; download so do repositorio
// oficial via HTTPS (validado em UpdateChecker.h).

namespace {

mrm::update::Platform currentPlatform() {
#if JUCE_WINDOWS
    return mrm::update::Platform::Windows;
#elif JUCE_MAC
    return mrm::update::Platform::MacOS;
#elif JUCE_LINUX
    return mrm::update::Platform::Linux;
#else
    return mrm::update::Platform::Unknown;
#endif
}

String platformInstallWarning() {
#if JUCE_WINDOWS
    return String::fromUTF8(
        "Windows will ask for administrator confirmation (UAC) when "
        "opening the installer.");
#elif JUCE_MAC
    return String::fromUTF8(
        "The system installer (macOS) will open and may ask for your "
        "administrator password.");
#elif JUCE_LINUX
    return String::fromUTF8(
        "The package manager will open the .deb and ask for your "
        "administrator password.");
#else
    return {};
#endif
}


// --- HTTP(S) minimo p/ o check for updates ---
// Windows/macOS: rede nativa do JUCE. Linux: JUCE_USE_CURL=1 exigiria
// headers do libcurl na compilacao e JUCE_USE_CURL=0 nao faz HTTPS,
// entao carregamos o libcurl do sistema via dlopen (sem linkar, sem
// dependencia nova no .deb; se nao houver libcurl, erro honesto).
// So HTTPS, so as URLs ja validadas pelo UpdateChecker.
struct HttpResponse {
    int status = 0;
    String body;
};

#if JUCE_LINUX
struct CurlApi {
    void* handle = nullptr;
    void* (*easyInit)() = nullptr;
    int (*easySetopt)(void*, int, ...) = nullptr;
    int (*easyPerform)(void*) = nullptr;
    void (*easyCleanup)(void*) = nullptr;
    int (*easyGetinfo)(void*, int, ...) = nullptr;
    void* (*slistAppend)(void*, const char*) = nullptr;
    void (*slistFreeAll)(void*) = nullptr;
    int (*globalInit)(long) = nullptr;

    bool load() {
        if (handle != nullptr) return easyInit != nullptr;
        for (const char* name : {"libcurl.so.4", "libcurl.so"}) {
            handle = dlopen(name, RTLD_NOW | RTLD_LOCAL);
            if (handle != nullptr) break;
        }
        if (handle == nullptr) return false;
        auto sym = [this](const char* n) { return dlsym(handle, n); };
        easyInit = (decltype(easyInit))sym("curl_easy_init");
        easySetopt = (decltype(easySetopt))sym("curl_easy_setopt");
        easyPerform = (decltype(easyPerform))sym("curl_easy_perform");
        easyCleanup = (decltype(easyCleanup))sym("curl_easy_cleanup");
        easyGetinfo = (decltype(easyGetinfo))sym("curl_easy_getinfo");
        slistAppend = (decltype(slistAppend))sym("curl_slist_append");
        slistFreeAll = (decltype(slistFreeAll))sym("curl_slist_free_all");
        globalInit = (decltype(globalInit))sym("curl_global_init");
        if (easyInit == nullptr || easySetopt == nullptr
            || easyPerform == nullptr || easyCleanup == nullptr)
            return false;
        static std::once_flag once;
        std::call_once(once, [this] {
            if (globalInit != nullptr) globalInit(3);  // CURL_GLOBAL_ALL
        });
        return true;
    }
};

struct CurlTransfer {
    std::string body;
    FileOutputStream* file = nullptr;
    long long downloaded = 0;
    std::function<void(double)> progress;
    std::function<bool()> shouldAbort;
    long long expectedSize = 0;
};

size_t curlWrite(char* ptr, size_t size, size_t nmemb, void* userdata) {
    auto* transfer = (CurlTransfer*)userdata;
    size_t bytes = size * nmemb;
    if (transfer->shouldAbort && transfer->shouldAbort()) return 0;
    if (transfer->file != nullptr) {
        if (!transfer->file->write(ptr, bytes)) return 0;
        transfer->downloaded += (long long)bytes;
        if (transfer->progress && transfer->expectedSize > 0)
            transfer->progress((double)transfer->downloaded
                               / (double)transfer->expectedSize);
    } else {
        transfer->body.append(ptr, bytes);
        if (transfer->body.size() > 4 * 1024 * 1024) return 0;  // teto API
    }
    return bytes;
}

// Executa um GET HTTPS via libcurl (dlopen). Devolve status HTTP (0 se
// nem conectou). Constantes CURLOPT_* da ABI estavel do libcurl.
int curlGet(const String& url, const StringArray& headers, int timeoutMs,
            CurlTransfer& transfer) {
    CurlApi curl;
    if (!curl.load()) return 0;
    void* easy = curl.easyInit();
    if (easy == nullptr) return 0;
    void* headerList = nullptr;
    if (curl.slistAppend != nullptr)
        for (const auto& header : headers)
            headerList = curl.slistAppend(headerList, header.toRawUTF8());
    auto setopt = [&](int option, auto value) {
        curl.easySetopt(easy, option, value);
    };
    setopt(10002, url.toRawUTF8());                    // CURLOPT_URL
    setopt(20011, (void*)&curlWrite);                  // WRITEFUNCTION
    setopt(10001, (void*)&transfer);                   // WRITEDATA
    if (headerList != nullptr) setopt(10023, headerList);  // HTTPHEADER
    setopt(52, 1L);                                    // FOLLOWLOCATION
    setopt(68, 5L);                                    // MAXREDIRS
    setopt(156, (long)timeoutMs);                      // CONNECTTIMEOUT_MS
    setopt(155, (long)(timeoutMs * 4));                // TIMEOUT_MS total
    setopt(181, 2L);                                   // PROTOCOLS: HTTPS
    setopt(182, 2L);                                   // REDIR_PROTOCOLS
    int result = curl.easyPerform(easy);
    long status = 0;
    if (curl.easyGetinfo != nullptr)
        curl.easyGetinfo(easy, 2097154, &status);      // RESPONSE_CODE
    if (headerList != nullptr && curl.slistFreeAll != nullptr)
        curl.slistFreeAll(headerList);
    curl.easyCleanup(easy);
    return result == 0 ? (int)status : 0;
}
#endif  // JUCE_LINUX

HttpResponse httpGet(const String& url, const StringArray& headers,
                     int timeoutMs) {
    HttpResponse response;
#if JUCE_LINUX
    CurlTransfer transfer;
    response.status = curlGet(url, headers, timeoutMs, transfer);
    if (response.status == 200)
        response.body = String::fromUTF8(transfer.body.c_str(),
                                         (int)transfer.body.size());
#else
    int status = 0;
    auto stream = URL(url).createInputStream(
        URL::InputStreamOptions(URL::ParameterHandling::inAddress)
            .withConnectionTimeoutMs(timeoutMs)
            .withExtraHeaders(headers.joinIntoString("\r\n") + "\r\n")
            .withStatusCode(&status));
    response.status = status;
    if (stream != nullptr && status == 200)
        response.body = stream->readEntireStreamAsString();
#endif
    return response;
}

// Baixa p/ arquivo com progresso (0..1) e cancelamento. Erro vazio = ok.
String httpDownload(const String& url, const File& target,
                    long long expectedSize,
                    const std::function<void(double)>& progress,
                    const std::function<bool()>& shouldAbort) {
    target.deleteFile();
    std::unique_ptr<FileOutputStream> out(target.createOutputStream());
    if (out == nullptr || !out->openedOk())
        return String::fromUTF8("Could not write to:\n")
             + target.getFullPathName();
#if JUCE_LINUX
    CurlTransfer transfer;
    transfer.file = out.get();
    transfer.progress = progress;
    transfer.shouldAbort = shouldAbort;
    transfer.expectedSize = expectedSize;
    int status = curlGet(url, {"User-Agent: MrM-Plugin"}, 15000, transfer);
    out->flush();
    out.reset();
    if (shouldAbort && shouldAbort()) {
        target.deleteFile();
        return String::fromUTF8("Download cancelado.");
    }
    if (status != 200) {
        target.deleteFile();
        return String::fromUTF8("Falha de rede ao baixar (HTTP ")
             + String(status) + ").";
    }
    return {};
#else
    int status = 0;
    auto stream = URL(url).createInputStream(
        URL::InputStreamOptions(URL::ParameterHandling::inAddress)
            .withConnectionTimeoutMs(15000)
            .withExtraHeaders("User-Agent: MrM-Plugin\r\n")
            .withStatusCode(&status));
    if (stream == nullptr || status != 200) {
        out.reset();
        target.deleteFile();
        return String::fromUTF8("Falha de rede ao baixar (HTTP ")
             + String(status) + ").";
    }
    const long long total = expectedSize > 0 ? expectedSize
                                             : stream->getTotalLength();
    std::vector<char> buffer(65536);
    long long done = 0;
    while (!stream->isExhausted()) {
        if (shouldAbort && shouldAbort()) {
            out.reset();
            target.deleteFile();
            return String::fromUTF8("Download cancelado.");
        }
        int read = stream->read(buffer.data(), (int)buffer.size());
        if (read <= 0) break;
        out->write(buffer.data(), (size_t)read);
        done += read;
        if (progress && total > 0) progress((double)done / (double)total);
    }
    out->flush();
    return {};
#endif
}

// Download com progresso (janela modal do JUCE, thread propria,
// cancelavel). Verifica o tamanho final contra o anunciado na release.
struct InstallerDownload : public ThreadWithProgressWindow {
    mrm::update::Asset asset;
    File target;
    String error;
    std::function<void(File, String)> onComplete;

    explicit InstallerDownload(mrm::update::Asset a)
        : ThreadWithProgressWindow(
              String("Downloading update..."), true, true),
          asset(std::move(a)) {
        target = File::getSpecialLocation(File::tempDirectory)
                     .getChildFile(asset.name);
    }

    void run() override {
        setStatusMessage(String("Downloading ") + asset.name + "...");
        error = httpDownload(
            asset.downloadUrl, target, asset.sizeBytes,
            [this](double fraction) { setProgress(fraction); },
            [this] { return threadShouldExit(); });
        if (error.isEmpty() && asset.sizeBytes > 0
            && target.getSize() != asset.sizeBytes) {
            error = String::fromUTF8(
                "Download incompleto (tamanho diferente do anunciado na "
                "release). Nada foi instalado.");
            target.deleteFile();
        }
    }

    void threadComplete(bool userPressedCancel) override {
        if (userPressedCancel && error.isEmpty())
            error = String::fromUTF8("Download cancelado.");
        auto callback = std::move(onComplete);
        auto finishedTarget = target;
        auto finishedError = error;
        delete this;
        if (callback) callback(finishedTarget, finishedError);
    }
};

}  // namespace

void MrMEditor::checkForUpdates() {
    if (updateBusy.exchange(true)) return;  // ja verificando
    updateButton.setButtonText("Verificando...");
    updateButton.setEnabled(false);
    SafePointer<MrMEditor> safe(this);
    std::thread([safe] {
        auto response = httpGet(
            mrm::update::kLatestReleaseApiUrl,
            {"User-Agent: MrM-Plugin",
             "Accept: application/vnd.github+json"},
            8000);
        int status = response.status;
        String body = response.body;
        MessageManager::callAsync([safe, status, body] {
            if (safe == nullptr) return;
            safe->updateBusy.store(false);
            safe->updateButton.setButtonText("Check for Updates");
            safe->updateButton.setEnabled(true);
            auto release = body.isNotEmpty()
                               ? mrm::update::parseLatestReleaseJson(
                                     body.toStdString())
                               : std::nullopt;
            if (!release.has_value()) {
                safe->showInfoDialog(
                    "Check for Updates",
                    String::fromUTF8(
                        "Could not check right now (no connection or "
                        "GitHub unavailable")
                    + (status != 0 ? ", HTTP " + String(status) : String())
                    + String::fromUTF8("). Nothing was changed."));
                return;
            }
            if (!mrm::update::isUpdateAvailable(JucePlugin_VersionString,
                                                release->tag)) {
                safe->showInfoDialog(
                    "Check for Updates",
                    String::fromUTF8("You are already on the latest version (")
                        + JucePlugin_VersionString + ").");
                return;
            }
            safe->showUpdateDialog(*release);
        });
    }).detach();
}

void MrMEditor::showUpdateDialog(const mrm::update::Release& release) {
    auto asset = mrm::update::chooseAsset(release, currentPlatform());
    String message = String("Current version: ")
                   + JucePlugin_VersionString
                   + String("\nNew version: ")
                   + String::fromUTF8(release.tag.c_str());
    auto notes = mrm::update::summarizeNotes(release.notes);
    if (!notes.empty())
        message += String::fromUTF8("\n\nWhat's new:\n")
                 + String::fromUTF8(notes.c_str());
    if (asset.has_value()) {
        message += String("\n\nDownload and install now? ")
                 + platformInstallWarning();
        if (asset->sizeBytes > 0)
            message += String::fromUTF8("\nDownload: ")
                     + String(asset->sizeBytes / (1024.0 * 1024.0), 1)
                     + " MB (" + String::fromUTF8(asset->name.c_str()) + ").";
    } else {
        message += String::fromUTF8(
            "\n\nThis release has no installer for this system. "
            "You can open the release page in your browser.");
    }
    auto* dialog = new AlertWindow(
        String("New version available"), message,
        AlertWindow::InfoIcon, this);
    if (asset.has_value())
        dialog->addButton("Download and install", 1,
                          KeyPress(KeyPress::returnKey));
    else
        dialog->addButton(String("Open release page"), 2);
    dialog->addButton(String("Not now"), 0,
                      KeyPress(KeyPress::escapeKey));
    SafePointer<MrMEditor> safe(this);
    dialog->enterModalState(
        true,
        ModalCallbackFunction::create(
            [safe, dialog, asset, release](int result) {
                delete dialog;
                if (safe == nullptr) return;
                if (result == 1 && asset.has_value())
                    safe->downloadAndLaunchInstaller(
                        *asset, String::fromUTF8(release.tag.c_str()));
                else if (result == 2
                         && release.htmlUrl.rfind(
                                "https://github.com/"
                                "GabrielMirandaFigueiredo/Mr-M-VST3/releases/",
                                0) == 0)
                    URL(release.htmlUrl).launchInDefaultBrowser();
            }),
        false);
}

void MrMEditor::downloadAndLaunchInstaller(const mrm::update::Asset& asset,
                                           const String& tag) {
    (void)tag;
    if (!mrm::update::isAllowedDownloadUrl(asset.downloadUrl)) {
        showInfoDialog("Check for Updates",
                       String::fromUTF8("Download URL outside the "
                                        "official repository - refused."));
        return;
    }
    auto* download = new InstallerDownload(asset);
    SafePointer<MrMEditor> safe(this);
    download->onComplete = [safe](File target, String error) {
        if (safe == nullptr) return;
        if (error.isNotEmpty()) {
            safe->showInfoDialog("Check for Updates", error);
            return;
        }
        if (!target.startAsProcess()) {
            safe->showInfoDialog(
                "Check for Updates",
                String::fromUTF8("Downloaded the installer, but could not "
                                 "open it automatically:\n")
                    + target.getFullPathName());
            return;
        }
        safe->showInfoDialog(
            "Check for Updates",
            String::fromUTF8(
                "Update downloaded and installer started. Close your DAW to "
                "finish installing, then reopen the plugin to apply the "
                "update."));
    };
    download->launchThread();  // janela de progresso modal, cancelavel
}
