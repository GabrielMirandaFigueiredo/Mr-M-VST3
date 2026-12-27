#pragma once

// GERADO por tools/generate_factory_presets.py a partir de
// docs/presets-fabrica.json -- nao edite na mao; edite o JSON e
// rode o gerador. Banco de fabrica embutido no binario (30 presets,
// todos os 48 IDs do APVTS; choices/bools como numero).

namespace mrm::factory {

struct FactoryPreset {
    const char* name;
    const char* category;
    const char* reference;
    const char* description;
    // Pares (id do parametro, valor desnormalizado).
    const char* paramIds[48];
    double paramValues[48];
};

inline constexpr int kCount = 30;
inline constexpr FactoryPreset kPresets[kCount] = {
    {
        "Funk Lantern Bass", "Bass",
        "Parliament — 'Flash Light' (1977), Bernie Worrell",
        "Quadrada grave + serra uma oitava acima, contour elástico; glide curto p/ o escorregado funk.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.06, 1.0, 0.0, 0.0, 1.0, 3.0, 1.0, 2.0, 2.0, 0.0, 2.0, 3.0, 0.0, 0.85, 1.0, 0.55, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 220.0, 0.35, 4.2, 0.003, 0.28, 0.15, 0.0, 1.0, 0.0, 0.003, 0.25, 0.8, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Reptile Groove Bass", "Bass",
        "Herbie Hancock — 'Chameleon' (1973)",
        "Baixo redondo e percussivo de jazz-funk; fontes divergem (Odyssey na maioria, site do artista cita o mono de referência).",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 2.0, 2.0, 3.0, 2.0, 4.0, 2.0, 3.0, 0.0, 0.8, 1.0, 0.6, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 350.0, 0.3, 3.4, 0.003, 0.18, 0.2, 0.0, 1.0, 0.0, 0.003, 0.18, 0.75, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Night Thrill Bass", "Bass",
        "Michael Jackson — 'Thriller' (1982), prog. Anthony Marinelli",
        "Ostinato agressivo com mordida; o original é ARP 2600 (PWM+saw+senoide), aqui serra+quadrada e key control desligado p/ escurecer ao subir.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.03, 1.0, 0.0, 0.0, 1.0, 2.0, 2.0, 3.0, 2.0, 8.0, 2.0, 3.0, 0.0, 0.8, 1.0, 0.65, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 150.0, 0.5, 3.8, 0.003, 0.1, 0.1, 0.0, 0.0, 0.0, 0.003, 0.12, 0.7, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Reggae Boogie Bass", "Bass",
        "Stevie Wonder — 'Boogie On Reggae Woman' (1974)",
        "Baixo Moog dançante e elástico, notas ligadas com glide leve.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 1.0, 0.0, 0.0, 1.0, 2.0, 2.0, 2.0, 2.0, 7.0, 2.0, 3.0, 0.0, 0.8, 1.0, 0.75, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 300.0, 0.28, 3.6, 0.003, 0.22, 0.25, 0.0, 1.0, 0.0, 0.003, 0.1, 0.85, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Birthday Wish Bass", "Bass",
        "Stevie Wonder — 'I Wish' (1976)",
        "Baixo funk articulado, ataque rápido e decay curto do filtro.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 2.0, 2.0, 3.0, 1.0, 0.0, 2.0, 3.0, 0.0, 0.75, 1.0, 0.7, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 280.0, 0.32, 3.8, 0.003, 0.15, 0.15, 0.0, 1.0, 0.0, 0.003, 0.15, 0.8, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Holiday Pop Bass", "Bass",
        "Madonna — 'Holiday' (1983)",
        "Quadrada em 32' + oscilador acima p/ definir a nota: receita pop/disco limpa.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 3.0, 1.0, 3.0, 2.0, 0.0, 2.0, 3.0, 0.0, 0.85, 1.0, 0.5, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 400.0, 0.2, 2.6, 0.003, 0.2, 0.3, 0.0, 1.0, 0.0, 0.003, 0.1, 0.85, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Disco Octave Bass", "Bass",
        "ABBA — 'Gimme! Gimme! Gimme!' (1979) e disco europeia",
        "Serra brilhante e curta p/ oitavas disco/synth-pop.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 2.0, 2.0, 2.0, 3.0, 5.0, 2.0, 3.0, 0.0, 0.8, 1.0, 0.45, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 650.0, 0.25, 2.8, 0.003, 0.14, 0.35, 0.0, 1.0, 0.0, 0.003, 0.12, 0.75, 0.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Autobahn Motor Bass", "Bass",
        "Kraftwerk — 'Autobahn' (1974)",
        "Pulso mecânico e contido, pouca ressonância, p/ sequências motóricas.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 4.0, 2.0, 2.0, 1.0, 0.0, 2.0, 3.0, 0.0, 0.8, 1.0, 0.55, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 500.0, 0.15, 2.2, 0.003, 0.12, 0.3, 0.0, 1.0, 0.0, 0.003, 0.1, 0.7, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 1.0, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Catherine Bass", "Bass",
        "Rick Wakeman — 'Catherine of Aragon' (1973)",
        "Baixo prog firme e presente, dois osciladores em uníssono desafinados de leve.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 2.0, 2.0, 2.0, 2.0, 9.0, 2.0, 3.0, 0.0, 0.8, 1.0, 0.8, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 450.0, 0.3, 3.0, 0.003, 0.2, 0.35, 0.0, 1.0, 0.0, 0.003, 0.1, 0.9, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Sub Sine Bass", "Bass",
        "Receita clássica: filtro auto-oscilante (manual do Mr. M)",
        "Senoide pura do filtro (emphasis no máximo, key control 1+2) + sub triangular discreto.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 0.0, 1.0, 2.0, 2.0, 6.0, 2.0, 3.0, 0.0, 0.35, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 220.0, 1.0, 0.0, 0.003, 0.12, 0.0, 0.0, 1.0, 1.0, 0.003, 0.1, 0.9, 1.0, 0.7, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Lucky Lead", "Lead",
        "Emerson, Lake & Palmer — 'Lucky Man' (1970), Keith Emerson",
        "Duas quadradas com chorus natural do desafino e glide generoso; o solo original é Moog modular (não o mono portátil). Suba a MOD. p/ vibrato.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.18, 1.0, 0.0, 1.0, 0.0, 3.0, 3.0, 3.0, 3.0, 10.0, 0.0, 0.0, 150.0, 0.75, 1.0, 0.7, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1800.0, 0.25, 1.8, 0.003, 0.4, 0.6, 0.0, 1.0, 0.0, 0.003, 0.4, 0.9, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Diamond Horn", "Lead",
        "Pink Floyd — 'Shine On You Crazy Diamond' (1975), Richard Wright",
        "'Trompa' synth lenta e vocal, attack macio. Suba a MOD. p/ vibrato nas notas longas.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.08, 1.0, 0.0, 1.0, 0.0, 2.0, 3.0, 3.0, 3.0, 6.0, 0.0, 0.0, 140.0, 0.7, 1.0, 0.5, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1100.0, 0.3, 2.4, 0.08, 0.8, 0.55, 0.0, 1.0, 0.0, 0.06, 0.8, 0.9, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Hammer Guitar Lead", "Lead",
        "Jan Hammer (Mahavishnu/Jeff Beck, anos 70)",
        "Lead que imita guitarra: serra+pula estreito, glide curto; use a roda PITCH p/ bends. Suba a MOD. p/ vibrato.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.04, 1.0, 0.0, 1.0, 0.0, 2.0, 3.0, 5.0, 3.0, 7.0, 0.0, 0.0, 170.0, 0.75, 1.0, 0.6, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 2400.0, 0.35, 2.0, 0.003, 0.3, 0.65, 0.0, 1.0, 0.0, 0.003, 0.1, 0.92, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Wakeman Prog Lead", "Lead",
        "Rick Wakeman — Yes / solo (anos 70)",
        "Lead prog brilhante de três osciladores (quinta no osc 3 via detune +700). Suba a MOD. p/ vibrato.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.06, 1.0, 0.0, 0.0, 1.0, 2.0, 3.0, 2.0, 3.0, 8.0, 2.0, 3.0, 700.0, 0.7, 1.0, 0.65, 1.0, 0.35, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 2600.0, 0.3, 1.6, 0.003, 0.12, 0.7, 0.0, 1.0, 0.0, 0.003, 0.1, 0.92, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Beginning Lead", "Lead",
        "ELP — 'From the Beginning' (1972), Keith Emerson",
        "Lead macio e cantado do solo de Trilogy; glide discreto.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.07, 1.0, 0.0, 1.0, 0.0, 1.0, 3.0, 3.0, 3.0, 5.0, 0.0, 0.0, 145.0, 0.75, 1.0, 0.5, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1500.0, 0.28, 2.0, 0.003, 0.5, 0.6, 0.0, 1.0, 0.0, 0.003, 0.1, 0.9, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Axel Saw Lead", "Lead",
        "Harold Faltermeyer — 'Axel F' (1984)",
        "Serra cortante e percussiva; o lead original é Jupiter-8 (o baixo, Moog modular 15). Toque staccato.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 2.0, 3.0, 2.0, 4.0, 6.0, 2.0, 3.0, 0.0, 0.75, 1.0, 0.4, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 2000.0, 0.35, 2.6, 0.003, 0.16, 0.4, 0.0, 1.0, 0.0, 0.003, 0.18, 0.65, 0.0, 0.8, 0.8, 1.0, 0.0, 1.0, 1.2, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "G-Funk Whistle Lead", "Lead",
        "Dr. Dre — 'Nuthin' but a G Thang' (1992) e funk da Costa Oeste",
        "Assobio agudo com glide longo sobre o groove; toque no registro alto.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.22, 1.0, 0.0, 1.0, 0.0, 3.0, 4.0, 0.0, 4.0, 4.0, 0.0, 0.0, 130.0, 0.7, 1.0, 0.5, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 3200.0, 0.2, 1.2, 0.003, 0.12, 0.75, 0.0, 1.0, 0.0, 0.003, 0.1, 0.92, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Tom Sweep Lead", "Lead",
        "Rush — 'Tom Sawyer' (1981), Geddy Lee",
        "Varredura ressonante dramática; o original é Oberheim — aqui contour longo faz o gesto.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 2.0, 2.0, 2.0, 2.0, 12.0, 2.0, 3.0, 0.0, 0.75, 1.0, 0.75, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 180.0, 0.65, 5.2, 0.25, 1.6, 0.25, 0.0, 1.0, 0.0, 0.02, 1.2, 0.85, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 2.0, 20.0},
    },
    {
        "Birdland Lead", "Lead",
        "Weather Report — 'Birdland' (1977), Joe Zawinul",
        "Lead fusion nasal de pulso; Zawinul usava ARP 2600 — aproximação de caráter.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 1.0, 0.0, 1.0, 0.0, 4.0, 3.0, 4.0, 3.0, 9.0, 0.0, 0.0, 160.0, 0.75, 1.0, 0.7, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1900.0, 0.4, 2.2, 0.003, 0.35, 0.55, 0.0, 1.0, 0.0, 0.003, 0.1, 0.9, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Machine Sweep", "Lead",
        "Pink Floyd — 'Welcome to the Machine' (1975)",
        "Drone/varredura industrial; a faixa mistura EMS VCS3 e o mono de referência — gesto, não réplica.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 2.0, 2.0, 2.0, 3.0, -8.0, 2.0, 3.0, 0.0, 0.7, 1.0, 0.45, 1.0, 0.0, 0.0, 0.0, 0.0, 0.12, 1.0, 1.0, 240.0, 0.55, 4.6, 0.6, 2.5, 0.3, 0.0, 1.0, 0.0, 0.3, 2.0, 0.85, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Warm Brass Poly", "Keys/Pads",
        "Receita clássica de brass (Sound On Sound, Synth Secrets)",
        "Metais quentes em Poly: attack do filtro ~90 ms faz o 'sopro' abrir.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 2.0, 3.0, 2.0, 3.0, 7.0, 2.0, 3.0, 0.0, 0.65, 1.0, 0.6, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 700.0, 0.12, 2.8, 0.09, 0.7, 0.5, 0.0, 1.0, 0.0, 0.05, 0.7, 0.8, 1.0, 0.7, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 1.0, 14.0},
    },
    {
        "String Machine Pad", "Keys/Pads",
        "Cordas analógicas anos 70 (ARP String Ensemble e afins)",
        "Pad de cordas desafinado em Poly, attack lento; sem chorus externo fica mais seco que o original.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 2.0, 3.0, 4.0, 3.0, 11.0, 2.0, 3.0, 0.0, 0.55, 1.0, 0.5, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1600.0, 0.1, 1.4, 0.5, 1.5, 0.7, 0.0, 1.0, 0.0, 0.45, 1.5, 0.8, 1.0, 0.65, 0.8, 1.0, 0.0, 1.0, 4.0, 0.0, 1.0, 1.0, 14.0},
    },
    {
        "Flute Organ Keys", "Keys/Pads",
        "Órgão/flauta eletrônica genérica anos 70",
        "Triangular + quadrada uma oitava acima: teclas doces p/ acordes.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 0.0, 3.0, 3.0, 4.0, 0.0, 2.0, 3.0, 0.0, 0.75, 1.0, 0.3, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 2200.0, 0.08, 0.8, 0.003, 0.12, 0.8, 0.0, 1.0, 0.0, 0.01, 0.1, 0.9, 1.0, 0.7, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 1.0, 14.0},
    },
    {
        "Synthwave Unison Pad", "Keys/Pads",
        "Synthwave moderno (receita do manual do Mr. M)",
        "Parede Unison larga p/ acordes de uma nota / power chords; unisonDetune alto.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 2.0, 3.0, 2.0, 3.0, 8.0, 2.0, 3.0, 0.0, 0.65, 1.0, 0.65, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1300.0, 0.2, 2.0, 0.15, 1.0, 0.6, 0.0, 1.0, 0.0, 0.12, 1.0, 0.85, 1.0, 0.65, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 2.0, 32.0},
    },
    {
        "Monster Growl", "FX",
        "Michael Jackson — 'Thriller' (1982), Anthony Marinelli",
        "Rugido único da ponte: glide subindo + filtro abrindo; toque uma nota grave e deslize p/ cima.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.5, 1.0, 0.0, 0.0, 1.0, 2.0, 1.0, 2.0, 2.0, 10.0, 2.0, 3.0, 0.0, 0.8, 1.0, 0.7, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 140.0, 0.5, 5.0, 0.35, 1.8, 0.35, 0.0, 1.0, 0.0, 0.05, 1.5, 0.9, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Marimba Pluck", "FX",
        "Michael Jackson — 'Thriller' outro (1982), Anthony Marinelli",
        "Marimba fina e percussiva do outro; valor está no ritmo, não na espessura.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 3.0, 3.0, 2.0, 2.0, 6.0, 2.0, 3.0, 0.0, 0.7, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 900.0, 0.55, 2.4, 0.003, 0.09, 0.05, 0.0, 1.0, 0.0, 0.003, 0.14, 0.0, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Wind Noise", "FX",
        "Receita clássica de vento (ruído + filtro)",
        "Vento rosa filtrado; suba a MOD. com filterModOn p/ rajadas (modMix no ruído).",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 1.0, 0.0, 1.0, 2.0, 2.0, 2.0, 2.0, 6.0, 2.0, 3.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.8, 1.0, 1.0, 600.0, 0.45, 1.5, 0.8, 2.0, 0.5, 1.0, 0.0, 0.0, 0.7, 2.0, 0.75, 1.0, 0.7, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Laser Zap", "FX",
        "Efeito sci-fi clássico (auto-oscilação + contour)",
        "Zap descendente: contour negativo não existe — o gesto vem do decay rápido do filtro ressonante.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 2.0, 2.0, 2.0, 2.0, 6.0, 2.0, 3.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 180.0, 1.0, 5.5, 0.003, 0.35, 0.0, 0.0, 1.0, 1.0, 0.003, 0.4, 0.0, 1.0, 0.65, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Feedback Growl", "FX",
        "Truque clássico saída→entrada (manual do Mr. M)",
        "Feedback interno engorda e satura; drive=6, cuidado com apito — baixe o volume se realimentar.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 0.0, 1.0, 2.0, 2.0, 3.0, 2.0, 6.0, 2.0, 3.0, 0.0, 0.7, 1.0, 0.6, 1.0, 0.0, 0.0, 6.0, 1.0, 0.0, 0.0, 0.0, 500.0, 0.35, 3.2, 0.003, 0.3, 0.3, 0.0, 1.0, 0.0, 0.003, 0.1, 0.85, 1.0, 0.6, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
    {
        "Robot Mod FX", "FX",
        "Modulação em faixa de áudio (osc 3 livre)",
        "Timbre metálico/robótico — exige subir a MOD. (nasce em 0); sem ela, é um lead comum.",
        {"tune", "glide", "glideOn", "modMix", "oscModOn", "osc3Control", "wave1", "range1", "wave2", "range2", "detune2", "wave3", "range3", "detune3", "level1", "on1", "level2", "on2", "level3", "on3", "drive", "extOn", "noiseLevel", "noiseOn", "noisePink", "cutoff", "emphasis", "contour", "fAttack", "fDecay", "fSustain", "filterModOn", "keyControl1", "keyControl2", "aAttack", "aDecay", "aSustain", "decayOn", "volume", "volumePhones", "mainOn", "a440", "power", "drift", "velocity", "legato", "mode", "unisonDetune"},
        {0.0, 0.05, 0.0, 0.0, 1.0, 0.0, 2.0, 3.0, 3.0, 3.0, 5.0, 3.0, 3.0, 120.0, 0.7, 1.0, 0.55, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1800.0, 0.3, 1.8, 0.003, 0.12, 0.6, 1.0, 1.0, 0.0, 0.003, 0.1, 0.9, 1.0, 0.8, 0.8, 1.0, 0.0, 1.0, 2.5, 0.0, 1.0, 0.0, 14.0},
    },
};

}  // namespace mrm::factory
