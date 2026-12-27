# Ciclo 1 — Agente 6 (pesquisa sonora): resumo

Dossiê completo: `docs/referencias-sonoras.md` (fontes citadas com URLs:
specs oficiais Moog da reedição, manual original, manual UA/Moog, KoniSynth e
ATMD a partir do service manual/esquemáticos, análises do ladder).

## O que já está certo na v0.5
Detune osc2/3 ±7 st, keyboard control 1/3–2/3–1:1, sustain 0–100%, legato
(single trigger) no default, drift de poucos cents, A-440 presente, ladder
não-linear com oversampling.

## Divergências mais importantes (P0)
1. **Modulação com semântica invertida e fonte errada:** hoje é LFO senoidal
   próprio (não existe no original), MODULATION MIX escala profundidade (no
   original mistura osc3↔noise) e **mod wheel em 0 = profundidade total**
   (`modScale=1` em Engine.h). No original: fonte = osc3/noise, wheel =
   quantidade, profundidade de pitch até 13–23 semitons (plugin: 55 cents).
2. **Filtro nunca auto-oscila** (k máx 3,92 < 4) e a compensação de graves
   `1+0,40k` desfaz justamente a perda de graves característica. Original
   auto-oscila a partir de ~7,5–8/10 do Emphasis.
3. **Osc3 control off** deveria expandir o FREQUENCY para ±3 oitavas (hoje
   base fixa 110 Hz ±7 st) — é o "LFO" do original.
4. **Prioridade de nota:** original = mais grave; plugin = última.
5. **Pitch bend:** original ≈±7 st; plugin ±2 st.

## P1/P2 (detalhe no dossiê)
Envelopes: attack até 10 s e decay 4 ms–>35 s (plugin 5 s/10 s); release
DECAY off ≈15 ms nos dois contours (plugin 60 ms e filtro ignora o switch);
curva de attack mirando ~1,86×. Glide até 5–10 s e no domínio log (plugin
0–2 s em Hz linear). LO muito mais profundo (−48/−60 st, fontes divergem;
plugin −36). Reverse saw no osc3 (ausente). Pulsos ~29–35%/15% (plugin
25%/10%). TUNE ±2,5 st (plugin ±1 st). Sem reset de fase no retrigger.
Saturação emergente dos níveis do mixer (sem knob drive no original; 1 osc
sozinho limpo, 2+ fontes >~5/10 overdrivam) + feedback saída→external input
(truque clássico, ausente). Suavização de cutoff τ≈10 ms borra contour rápido.

## Incertezas registradas (não inventadas)
LO −48 vs −60 st; pulso largo 29% vs 35%; Amount of Contour 4 oitavas (spec)
vs ~6,3 (modelo de circuito); curva exata do glide; calibração absoluta
cutoff×teclado; tapers dos knobs; níveis absolutos por forma de onda.
