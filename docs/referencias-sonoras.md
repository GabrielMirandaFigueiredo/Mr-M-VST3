# Referências sonoras — Moog Minimoog Model D original vs. plugin (v0.5)

Agente 6 (pesquisa sonora), ciclo 1 — 26/12/2026.
Objetivo: alimentar o agente 4 (motor de som/parâmetros) com especificações do
instrumento real e a comparação parâmetro a parâmetro com `Source/Engine.h` +
`Source/PluginProcessor.cpp` atuais.

**Honestidade metodológica:** ninguém aqui ouve como humano. A comparação é por
especificações publicadas, comportamento paramétrico descrito em manuais/análises
e leitura do código. Números sem fonte estão marcados como *estimativa* ou
*incerto*. Onde as fontes divergem (ex.: largura do pulso largo, profundidade do
LO, Amount of Contour máximo), as duas versões estão registradas — não escolher
uma em silêncio.

## Fontes

| # | Fonte | Tipo / confiabilidade |
|---|-------|------------------------|
| F1 | Especificações Moog da reedição 2022 (reproduzidas por revendedores): https://www.zzounds.com/item--MOOMINIMOOGD e https://www.bhphotovideo.com/c/product/1731828-REG/moog_minimoog_model_d_classic.html/includes | Spec oficial Moog; reedição declara "nenhuma mudança no motor de som/caminho de áudio" vs. anos 70, mas adiciona LFO dedicado, velocity/aftertouch e feedback de mixer — **esses extras não são do original 1970–81** |
| F2 | Manual do usuário Model D (pág. Modifiers): https://www.manualslib.com/manual/1164307/Moog-Minimoog-Model-D.html?page=16 | Manual (versão reedição) |
| F3 | Manual de operação original (texto completo): https://archive.org/stream/synthmanual-moog-minimoog-owners-manual/moogminimoogownersmanual_djvu.txt e PDF https://www.suonoelettronico.com/downloads/minimoog_manuale.pdf | Manual original 1970s |
| F4 | Manual da emulação Universal Audio (feita com a Moog, 3 unidades vintage medidas): https://help.uaudio.com/hc/en-us/articles/360041479272-Moog-Minimoog-Manual | Secundária, mas detalha o que é original vs. modificação |
| F5 | KoniSynth, engine Minimoog "circuit-accurate" a partir do service manual: https://konisynth.es/manual/engines/minimoog.html | Secundária detalhada; cita service manual (calibração, valores de circuito). Alguns tapers marcados como estimados pela própria fonte |
| F6 | ATMD (recriação a partir dos esquemáticos de 1971/service manual): https://audiotools.com.ar/atmd/manual/ e https://audiotools.com.ar/atmd/ | Secundária detalhada |
| F7 | Análise do ladder: https://tonalux.org/blog/moog-ladder-filter-vcf-digital-implementation e https://sampledmusicblog.com/article/minimoog-architecture-lesson | Análise técnica |
| F8 | Suporte Moog (pitch bend reedição): https://moogmusic-help.freshdesk.com/en/support/solutions/articles/69000840657/create_ticket | Oficial Moog |
| F9 | Discussões técnicas (largura de pulso, profundidade de modulação, osc3 como LFO): https://forum.moogmusic.com/t/voyager-waveforms/2252 , https://gearspace.com/threads/minimoog-model-d-modulation-depth.921778/ , https://forum.moogmusic.com/t/osc-3-as-a-lfo/2264 | Fórum; usar como indício, não como spec |
| F10 | Síntese didática: https://synthesis.guru/en/articles/minimoog/ | Secundária |

---

## 1. Osciladores

- **3 VCOs**, faixa total **0,1 Hz–20 kHz** em seis ranges sobrepostos;
  estabilidade de curto prazo >0,25% [F1]. Teclado de 44 teclas, F0–C4 [F1]
  (no plugin o MIDI aceita qualquer nota — aceitável, mas o timbre de referência
  é o dessa extensão).
- **Ranges:** LO, 32', 16', 8', 4', 2' — um passo = uma oitava, 8' = nota
  escrita [F3, F5, F6]. **LO** é sub-áudio, para modulação/cliques rítmicos
  [F3]. Profundidade do LO: *incerto/divergente* — F5 diz 4 oitavas abaixo do
  8'; F6 diz 5 oitavas abaixo do 8' (3 abaixo do 32'). Ambas são **muito**
  abaixo do que o plugin faz hoje (−36 semitons = 3 oitavas abaixo do 8', ou
  seja, só 1 oitava abaixo do 32').
- **Formas de onda (6 por oscilador):** triângulo; **tri/saw** ("shark tooth",
  mistura de triângulo com serra) nos osc 1/2; **serra invertida (reverse
  sawtooth)** no lugar do tri/saw no **osc 3**; serra; quadrada (50%); pulso
  largo; pulso estreito [F1, F4, F5]. O tri/saw vem da mistura resistiva da
  chave seletora (10 kΩ/47 kΩ segundo F5) — ou seja, proporções fixas do
  circuito, não 55/65 arbitrários. Triângulo real é arredondado e levemente
  assimétrico (medido em duas unidades, F5) — o triângulo ideal do plugin é
  mais "limpo" (mais fundamental pura, menos harmônicos ímpares baixos).
- **Larguras de pulso:** estreito ≈ **15%** (consenso F5/F9). Largo:
  *divergente* — 29% [F5, a partir do divisor da chave] vs. 35% [F9, relato de
  usuários]. O plugin usa 25% e 10% — **ambos fora** das duas versões.
- **FREQUENCY (osc 2 e 3):** painel marcado **−7…+7 semitons** [F5, F6];
  curso medido um pouco maior (≈±7,5–7,75 st) [F5, F6]. Serve tanto para
  detune fino (poucos cents = batimento lento) quanto para intervalos
  (+7 = quinta) [F6].
- **OSC. 3 CONTROL off:** osc 3 sai do teclado e o knob FREQUENCY passa a
  cobrir **±3 oitavas** (curso total de 6 oitavas), para LFO lento ou drone
  [F5, F9]. Na placa antiga, também ignora pitch wheel e modulação [F5].
  É assim que se faz vibrato no original: osc3 off no mixer, control off,
  range LO, triângulo, OSCILLATOR MODULATION on, mod wheel [F5].
- **TUNE:** afina os três osciladores juntos; curso de "alguns tons" [F3];
  F5 quantifica ±2,5 semitons. Referência A-440 para afinar de ouvido [F3].
- **Drift/instabilidade:** o original desafina com temperatura (aquecimento
  ~10 min até perto do tom final; placas antigas sem aquecedor nos chips
  exponenciais derivam mais) [F4, F5]. F5 estima drift lento ≈4 cents (placa
  1970) / ≈1,5 cents (placa 1978) — *estimativa da fonte*.
- Osciladores são **free-running**: nada reseta a fase ao tocar uma nota
  (consequência do circuito analógico; nenhuma fonte descreve reset).

## 2. Filtro ladder

- **Passa-baixas de 4 polos, 24 dB/oitava**, faixa de cutoff **10 Hz–20 kHz**
  na spec [F1] (manual diz 10 Hz–32 kHz de resposta [F2, F4]).
- **EMPHASIS (ressonância):** realimentação da saída para a entrada; no topo
  do curso o filtro **auto-oscila** como senoide, tocável pelo teclado via
  KEYBOARD CONTROL [F2, F4]. F5: começa a apitar entre **7,5 e 8** (escala
  0–10; meio do service manual 7,5–8,0) e canta acima disso. Ou seja:
  auto-oscilação começa em ~75–80% do knob, não só no máximo.
- **Perda de graves com ressonância:** característica definidora — ao subir o
  Emphasis, a energia de graves cai bastante (a realimentação cancela parte do
  sinal em baixa frequência); graves máximos são com ressonância zero [F7].
  F5 atribui parte do afinamento a dois estágios passa-altas de 15,4 Hz após o
  ladder. **Compensar essa perda é anti-fidelidade.**
- **Não-linearidade:** a saturação tanh está no par diferencial de entrada
  (modelo tanh(x − k·y), Stinchcombe 2008, citado em F5); é ela que limita a
  amplitude da auto-oscilação e engorda o som com drive [F7]. Saturar cada
  estágio igualmente é uma aproximação diferente.
- **AMOUNT OF CONTOUR:** quanto o envelope do filtro abre o cutoff. Spec:
  **0–4 oitavas** [F1]. F5 diz "até ~6,3 oitavas" no modelo de circuito dela —
  *divergência registrada*; a spec oficial é 4.
- **KEYBOARD CONTROL 1/2:** tracking de **1/3** (switch 1), **2/3** (switch 2),
  **1:1** (ambos) [F1, F2, F4]. Com 1:1 o timbre se mantém pela extensão e o
  filtro auto-oscilante toca em oitavas exatas [F4, F5].
- **FILTER MODULATION:** switch que deixa a modulação (mod mix × mod wheel)
  mover o cutoff [F2, F4]. Profundidade máxima: F5 ≈2,45 oitavas com osc3
  quadrada lenta e wheel no máximo; F6 ≈1,25 oitava para cada lado —
  *divergente, mesma ordem de grandeza*.

## 3. Envelopes (contours)

- Dois geradores idênticos (filtro e loudness/VCA), **ADS** com release
  acoplado: ATTACK TIME, DECAY TIME, SUSTAIN LEVEL [F4].
- **Faixas (spec): attack 1 ms–10 s; decay 4 ms–>35 s; sustain 0–100% do
  pico** [F1]. F5 (circuito): attack 1 ms–~8 s, decay como constante de tempo
  RC de 1 ms–10 s, curvas RC de potenciômetros de áudio de 1 MΩ sobre 10 µF;
  o attack carrega em direção a +9,3 V e comuta para decay em 5 V — ou seja, a
  curva de attack mira ~1,86× o pico (exponencial "apressada" no início), não
  mira 1,05×.
- **DECAY switch (release):** ON → ao soltar a tecla, **ambos** os contours
  (filtro **e** loudness) decaem na taxa do DECAY TIME de cada um; OFF →
  release extremamente curto, ~**15 ms** (descarga do capacitor por 1,5 kΩ,
  F5) [F4, F5, F6].
- **Não retorna a zero:** cada attack parte do nível atual do envelope, não de
  zero (fraseado legato clássico) [fonte clássica citada em busca; consistente
  com o circuito RC de F5].
- **Loudness contour:** VCA com faixa dinâmica de 80 dB [F1]. Sem velocity no
  original 1970–81 (velocity/aftertouch são da reedição [F1]).

## 4. Mixer

- **5 fontes** com volume (0–10) e switch on/off cada: osc 1/2/3, **external
  input**, **noise** (white/pink) [F4, F10].
- **Saturação do mixer é parte do som:** subir várias fontes empurra o sinal
  para a saturação na entrada do ladder — som mais gordo/comprimido [F10].
  F5 quantifica: acima de ~5 (de 10) com duas ou mais fontes, a entrada do
  filtro overdriva; um oscilador sozinho em 10 fica em ~0,48 unidades de 2·VT
  (ainda abaixo da saturação forte). F7: "passar de ~6 nos volumes overdriva o
  estágio de entrada, soft clipping assimétrico". **Não há knob de drive no
  original** — a saturação emerge dos níveis do mixer. (Drive/feedback como
  knob é modificação da reedição 2022 [F1].)
- **Truque do feedback:** cabo da saída de volta ao external input, subir o
  volume do external input até a lâmpada **OVERLOAD** piscar — drive/growl até
  uivo [F10, F4]. O external input tem pré-amplificador de ganho alto (101,
  F5) que clipa quando empurrado; a lâmpada OVERLOAD acende com drive forte
  nesse caminho. O nível de feedback depende também do VOLUME principal (a
  tomada é depois dele) [F4].
- **Ruído:** white e pink no mixer; internamente há três cores — white/pink
  para o mixer, **pink/red para o modulation mix** (pink quando WHITE está
  selecionado, red — mais escuro, polo de 106 Hz — quando PINK) [F5]. Pink do
  mixer ≈ −3,1 dB/oitava em média (rede passiva original) [F5].

## 5. Glide, legato, rodas, A-440

- **GLIDE:** portamento com switch on/off separado do knob [F4]. Faixa spec:
  **1 ms–10 s** [F1]; F5: constante de tempo RC exponencial 0,3 ms–5 s.
  Curva: é um lag RC sobre a tensão de controle (domínio log de frequência).
  F4 afirma que o glide original é "proporcional, não constante de tempo"
  (oitava leva 12× o tempo de um semitom) — *tensão entre fontes*: RC sobre CV
  dá aproximação exponencial em pitch; a afirmação da UA descreve taxa
  constante em semitons/s. Registrar e, se possível, medir; em qualquer caso,
  **não** é exponencial em Hz linear como o plugin faz hoje.
- **Prioridade de nota: a mais grave (low-note priority)** no original
  [F4, F5, F6, F10]. Segurar nota grave e tocar aguda = só a grave soa.
- **Single trigger:** os envelopes só redisparam quando todas as teclas foram
  soltas; legato muda o pitch sem novo attack [F5, F6, F10]. (Legato/retrigger
  selecionável é modificação da UA/reedição [F4].)
- **Pitch wheel:** faixa autêntica ≈ **±7 semitons** [F4: "7 = faixa autêntica
  do hardware original"; F1: ±7 mínimo; F8: reedição 9–10 st, fiel ao
  original; F3: "até meia oitava"]. **Não é ±2.**
- **MODULATION MIX:** knob que **mistura as fontes** — esquerda = osc 3,
  direita = noise, meio = mistura [F4, F10]. Quem define a **quantidade** é a
  **mod wheel** (wheel embaixo = nada) [F3, F10]. Destinos por switches:
  OSCILLATOR MODULATION (pitch) e/ou FILTER MODULATION (cutoff) [F10].
  Profundidade máxima no pitch: service manual **13–23 semitons** com osc3
  quadrada lenta e wheel no máximo [F9, F5 usa 18 st]. Não há LFO dedicado no
  original — o "LFO" é o osc 3 em LO com control off (LFO dedicado é da
  reedição [F1]).
- **A-440:** senoide de referência de 440 Hz que soa sem tecla, ~−8 dB de uma
  nota típica [F5]; serve para afinar o TUNE de ouvido [F3].

---

## 6. Comparação com a implementação atual (v0.5)

Leitura de `Source/Engine.h` e `Source/PluginProcessor.cpp` em 26/12/2026.

### 6.1 Tabela parâmetro a parâmetro

| Parâmetro | Original (fonte) | Plugin hoje | Veredito |
|---|---|---|---|
| Ranges | LO, 32'–2', passo=oitava [F5] | LO=−36 st, 32'=−24 … 2'=+24 | ⚠️ LO raso demais (orig. −48 ou −60 st, incerto) |
| Formas osc1/2 | tri, tri/saw, saw, square, pulso ~29–35%, pulso 15% [F5/F9] | tri, tri/saw, saw, square, 25%, 10% | ⚠️ pulsos fora; tri ideal (sem arredondamento) |
| Forma 2 do osc3 | **reverse saw** [F1/F4] | tri/saw (igual aos outros) | ❌ falta reverse saw no osc3 |
| Tri/saw mix | resistores 10k/47k [F5] | 0,55·tri+0,65·saw | ⚠️ proporção arbitrária, pico >1 |
| FREQUENCY osc2/3 | ±7 st painel (≈±7,5 medido) [F5/F6] | ±700 cents | ✅ |
| Osc3 control off | FREQUENCY cobre **±3 oitavas** [F5/F9] | base fixa 110 Hz, detune ±7 st | ❌ curso 4× menor; drone/LFO limitado |
| TUNE | ≈±2,5 st [F5]; "alguns tons" [F3] | ±100 cents | ⚠️ curso 2,5× menor |
| Drift | ~1,5–4 cents lento (estim.) [F5] | 2,5 cents default | ✅ ordem certa (extra de automação) |
| Fase dos osciladores | free-running | **reset de fase a cada retrigger** | ❌ muda ataque/batimento entre notas |
| Cutoff | 10 Hz–20 kHz spec [F1] | 20 Hz–18 kHz | ⚠️ pontas cortadas |
| Emphasis/auto-osc. | auto-oscila a partir de ~7,5–8/10 [F5] | k máx = 3,92 (<4) + perdas tanh | ❌ **nunca auto-oscila de verdade** |
| Graves × ressonância | caem bastante [F7] | compensação `×(1+0,40k)` devolve graves | ❌ direção contrária à fidelidade |
| Amount of Contour | 0–4 oitavas spec [F1] (F5: ~6,3) | 0–5 oitavas | ⚠️ acima da spec |
| Keyboard control | 1/3, 2/3, 1:1 [F2] | 0,34 / 0,66 / 1,00 | ✅ (ref. nota 60 arbitrária, ver nota) |
| Attack | 1 ms–10 s [F1] | 1 ms–5 s | ⚠️ metade do curso |
| Decay | 4 ms–>35 s [F1] | 10 ms–10 s | ❌ curso bem menor nas duas pontas |
| Sustain | 0–100% do pico [F1] | 0–1 | ✅ |
| Curva de attack | mira ~1,86× pico [F5] | mira 1,05×, τ=attack/3 | ⚠️ attack mais "mole"/lento no início |
| Curva de decay | RC, τ = decay [F5] | τ=decay/3 (95% em `decay`) | ⚠️ decay efetivo ~3× mais rápido que o knob |
| Release (DECAY on) | decay de **ambos** os contours [F4] | amp: aDecay; filtro: sempre fDecay | ⚠️ filtro ignora o switch |
| Release (DECAY off) | ~15 ms [F5] | amp 60 ms; filtro = fDecay | ❌ 4× mais lento; filtro errado |
| Mixer/saturação | emerge dos níveis; >~5 c/ 2+ fontes overdriva [F5/F7]; sem knob drive | knob Drive (0,4–4, default 1,4) + tanh normalizado sempre ativo | ❌ saturação desacoplada dos níveis; 1 osc sozinho já satura |
| External input/feedback | entrada real + truque de feedback, OVERLOAD [F4/F10] | `extOn` só liga/desliga o drive; sem feedback | ❌ truque clássico ausente |
| Noise | white/pink; mod noise pink/red [F5] | white/pink (Kellet) no mixer; sem mod noise | ⚠️ falta cor de modulação |
| Glide faixa | 1 ms–10 s [F1] | 0–2 s | ⚠️ curso menor |
| Glide curva | lag RC no CV (log) [F5] / proporcional [F4] | exponencial em Hz linear, τ=glide/3 | ❌ domínio errado |
| Prioridade de nota | **mais grave** [F4/F5] | última nota (pilha) | ❌ comportamento de fraseado diferente |
| Trigger | single (legato sem retrigger) [F5] | legato default on (extra) | ✅ no default |
| Pitch bend | ≈±7 st [F4/F8] | ±2 st | ❌ |
| Modulation mix | mistura osc3↔noise; wheel = quantidade [F4/F10] | knob escala profundidade de LFO senoidal próprio; **wheel em 0 = profundidade total** (`modScale=1`) | ❌❌ semântica invertida e fonte errada |
| Fonte de modulação | osc3 (forma/range dele) ou noise [F3] | LFO senoidal 0,05–30 Hz dedicado | ❌ não existe no original |
| Profundidade mod pitch | 13–23 st máx [F9/F5] | 55 cents × modMix | ❌ ~20× menor |
| Profundidade mod filtro | ~1,25–2,45 oitavas [F6/F5] | 1,6 oitavas × modMix | ⚠️ ordem certa, mas fonte/semântica erradas |
| A-440 | 440 Hz sem tecla, ~−8 dB [F5] | senoide 0,12 somada à saída | ✅ razoável |
| Velocity | não existe (reedição tem) [F1] | default 0,35 | ⚠️ extra ligado por default |
| Suavização cutoff/res | — (CV analógico) | 0,002/amostra ⇒ τ≈10 ms a 48 kHz | ⚠️ borra attack/contour rápidos do filtro |

Notas: (a) keyTrack referencia a nota 60 como zero — a calibração absoluta
cutoff×teclado do original não foi encontrada em fonte; manter como está e
marcar incerto. (b) O ladder atual satura em todos os estágios; o modelo de
referência [F5/F7] concentra a tanh no par de entrada: `tanh(x − k·y)`.

### 6.2 Divergências priorizadas (para o agente 4)

**P0 — muda o instrumento (corrigir primeiro):**
1. **Modulação inteira:** trocar o LFO senoidal pela fonte real — sinal do
   osc 3 (forma/range/frequency dele, inclusive em LO e control off) misturado
   com noise (pink/red) pelo MODULATION MIX; mod wheel = quantidade (0 =
   nada; corrigir o `modScale=1` com wheel em 0). Profundidades-alvo: pitch
   até ~13–23 st (usar ~18 st [F5]), filtro ~1,25–2,45 oitavas.
2. **Auto-oscilação do filtro:** k precisa passar de 4 no topo do Emphasis,
   com início de auto-oscilação em ~75–80% do knob [F5]; remover a compensação
   de graves `1+0,40k` (a perda de graves é o caráter [F7]).
3. **Osc3 control off:** FREQUENCY cobrindo ±3 oitavas em torno da base;
   osc3 fora do teclado (e, idealmente, fora de pitch bend/modulação).
4. **Prioridade de nota mais grave + single trigger** como comportamento mono
   padrão (last-note só se for extra de automação, default = original).
5. **Pitch bend ±7 semitons.**

**P1 — faixas e curvas:**
6. Envelopes: attack até 10 s, decay 4 ms–35 s+ [F1]; curva de attack mirando
   ~1,86× [F5]; decay como constante de tempo (τ=decay) ou recalibrar o knob;
   release: DECAY off ≈15 ms nos **dois** contours, DECAY on = decay de cada
   um [F4/F5].
7. Glide: faixa até ~5–10 s; curva no domínio log (pitch), não Hz linear.
8. LO bem mais profundo (−48 st [F5] ou −60 st [F6] — decidir e documentar a
   incerteza); reverse saw no osc3; pulsos 15% e 29% (ou 35% — documentar);
   TUNE ±2,5 st; cutoff 10 Hz–20 kHz; contour máx 4 oitavas (spec).
9. Sem reset de fase dos osciladores no retrigger (free-running).

**P2 — caráter fino:**
10. Saturação emergente do mixer: nível de 1 osc em 10/10 ≈ limpo, 2+ fontes
    acima de ~5/10 empurrando a tanh de entrada do ladder [F5]; drive como
    extra de automação pode ficar, mas default neutro e sem normalização que
    mascare os níveis. Implementar feedback de saída→external input (truque
    clássico) com nível próprio; OVERLOAD acende com drive forte nesse caminho.
11. Triângulo arredondado/assimétrico; tri/saw na proporção do circuito;
    amplitudes por forma de onda medidas (hoje tri/saw/serra/quadrada têm
    picos arbitrários 1/1/1/0,85).
12. Reduzir a suavização de cutoff/res (τ≈10 ms) para não borrar contour
    rápido — ou suavizar só o knob, não o caminho do envelope.
13. Defaults dos extras fiéis ao original: velocity 0 (ou manter como extra
    consciente), drift pequeno ok.

### 6.3 Incertezas que restam (não inventar)
- Profundidade exata do LO (−48 vs −60 st) e pulso largo (29% vs 35%).
- Amount of Contour máximo: 4 oitavas (spec) vs ~6,3 (modelo de circuito F5).
- Curva exata do glide (RC no CV vs. taxa proporcional — F5 vs F4).
- Calibração absoluta cutoff×nota do keyboard control; taper dos knobs
  (áudio vs linear) de cutoff/emphasis/mixer — F5 marca tapers como estimados.
- Níveis absolutos por forma de onda e do noise vs. osciladores (sem medição
  de unidade real aqui).
