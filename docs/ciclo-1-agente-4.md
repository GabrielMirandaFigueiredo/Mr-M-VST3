# Ciclo 1 — Agente 4 (motor de som e parâmetros)

Base: `docs/referencias-sonoras.md` + `docs/ciclo-1-agente-6.md`.
Arquivos alterados: `Source/Engine.h`, `Source/PluginProcessor.cpp`,
`Source/PluginProcessor.h` (só tail), `tests/engine_test.cpp`,
`tools/render_demo.cpp` + demos regeneradas. **Editor não foi tocado.**
Build completo (VST3, Standalone, snapshot, engine_test, render_demo) OK;
**47/47 testes passam** (`./build/engine_test`).

## P0 — corrigidos

1. **Modulação refeita no comportamento original** (`Engine.h:voiceSubsample`,
   `PluginProcessor::readParams`). Fonte = sinal do osc 3 (forma/range/
   FREQUENCY dele, inclusive LO e control off) misturado com noise pelo
   MODULATION MIX (0 = osc3, 1 = noise; noise de modulação pink com WHITE
   selecionado, red/polo ~106 Hz com PINK [F5]). Quantidade = mod wheel,
   **0 = nenhuma modulação** (acabou o `modScale=1` invertido). Profundidade
   máxima: pitch **18 semitons** (service manual 13–23 [F9], F5 usa 18),
   filtro **2,0 oitavas** (fontes 1,25 [F6]–2,45 [F5], meio do caminho).
   Taper da wheel quadrático (taper exato do potenciômetro não consta no
   dossiê — escolha documentada; dá curso útil de vibrato).
   `lfoRate`: parâmetro mantido no layout só para não quebrar
   automação/estado antigos, renomeado "LFO Rate (unused)" e **ignorado**
   pelo motor (original não tem LFO dedicado). Campos `lfo*` removidos de
   `Params`.
   Testes: wheel 0 = 110,0 Hz exatos com oscMod ligado; wheel máximo com
   osc3 quadrada lenta = 159 Hz médios (desvio ±18 st); modMix=noise modula.
2. **Filtro auto-oscila e perde graves** (`Engine.h:Ladder`).
   `k = 5,6·emphasis^1,35` (passa de 4 em emphasis ≈0,78, como os 7,5–8/10
   do original); removida a compensação `1+0,40k`. Saturação tanh no par de
   entrada `tanh(entrada − k·tanh(saída))` (Stinchcombe) limita a amplitude;
   dither inaudível (2e-5) semeia a oscilação; estados com clamp anti-NaN.
   Calibração ×1,053 no fc para a auto-oscilação cantar no cutoff pedido.
   Testes: sem entrada, emphasis 1 → RMS 0,169, pico 0,24, 1000 Hz com
   cutoff 1000; emphasis 0,85 já canta (RMS 0,113); 0,65 não canta (~0);
   graves: RMS de serra grave com emphasis 0,9 = 0,62× o de emphasis 0.
3. **Osc3 control off** expande FREQUENCY de ±7 st para **±3 oitavas**
   (escala ×3600/700 sobre o knob) e sai do teclado, do pitch bend e da
   modulação (TUNE e drift ainda afetam — escolha documentada). Base
   absoluta no 8'/centro = 55 Hz (valor absoluto não consta no dossiê;
   LO no centro ≈3,4 Hz p/ vibrato, mínimo do LO ≈0,43 Hz).
   Testes: mínimo 6,7 Hz, máximo 440 Hz, curso ~64×, nota do teclado não
   muda a frequência (55 Hz).
4. **Prioridade da nota mais grave** em Mono e Unison (single trigger:
   envelopes só redisparam com todas as teclas soltas; `legato=false`
   continua existindo como extra de automação). Nota mais aguda que a que
   soa é ignorada até a grave ser solta.
   Teste: 45 segurada + 57 tocada = continua 110 Hz; soltando a 45, assume
   220 Hz.
5. **Pitch bend ±7 semitons** (MIDI e roda da UI, `PluginProcessor.cpp`).
   Teste: +7 st = 164,3 Hz, −7 st = 74,3 Hz sobre Lá2 (esperado 164,8/73,4).

## P1 — corrigidos

6. **Envelopes RC**: attack mira **1,86×** o pico (pico em ~0,77× o knob),
   decay/release com **tau = valor do knob**; faixas attack 1 ms–10 s,
   decay 4 ms–35 s. **DECAY off = release tau 15 ms nos dois contours**
   (filtro incluído); DECAY on = cada contour solta na taxa do seu decay.
   Defaults reajustados p/ preservar o patch (fDecay 0,35→0,12,
   aDecay 0,30→0,10, pois a semântica virou tau). Attack parte do nível
   atual (já era assim).
   Testes diretos no `Envelope`: pico em 0,77×, 36,8% em 1 tau de decay,
   release 15 ms → 36,8% em 15 ms e 5,0% em 45 ms.
7. **Glide no domínio log** (lag RC sobre a tensão de controle), tau = knob,
   faixa 0–10 s (default 0,05). Teste: descida de 2 oitavas, em 1 tau está
   em 187,5 Hz (previsto ~183 Hz no domínio log; em Hz linear seria ~151).
8. **LO = −48 st** (escolha: F5, baseado no service manual; F6 diz −60 —
   incerteza registrada). **Reverse saw no osc3** (posição 2 do seletor;
   lista de choices do osc3 renomeada no processor). **Pulsos 29%/15%**
   (29% = divisor da chave [F5]; relatos de 35% [F9] — incerteza).
   **TUNE ±250 cents** (±2,5 st). **Cutoff 10 Hz–20 kHz**.
   **Amount of Contour 0–4 oitavas** (spec oficial [F1]; F5 diz ~6,3 —
   incerteza). Keyboard control exato 1/3, 2/3, 1:1.
   Testes: LO Lá4→28 Hz medidos (27,5), reverse saw +0,5 vs tri/saw −0,325
   em fase 0,25, duty 0,290/0,150.
9. **Sem reset de fase** no retrigger (free-running; fases iniciais
   espalhadas por voz/oscilador). Teste: redisparo após 0,37 s difere do
   primeiro ataque (dif. máx. 0,75).

## P2 — corrigidos

10. **Saturação emergente do mixer**: removidos knob de drive e a
    normalização `tanh(drive·mix)/tanh(drive)`. Entrada do ladder =
    0,5·soma do mixer (1 osc em 10/10 ≈0,5 na tanh, quase limpo [F5];
    2+ fontes acima de ~5/10 overdrivam). Teste: 3 osc em 10/10 = 1,49× o
    RMS de 1 osc (compressão, não 3×).
    **Feedback saída→external input** implementado: o knob já rotulado
    "EXTERNAL INPUT VOLUME" no painel (id `drive`, mantido p/ estado/editor)
    virou volume 0–10 do external input; switch `extOn` (default off);
    tomada depois do volume principal, como no original. Teste: feedback
    no máximo estável (pico 0,34) e audível por 3 s.
11. Triângulo levemente arredondado; tri/saw 0,35·tri+0,65·saw (resistores
    10k/47k [F5], qual é de qual forma é incerto — serra dominante).
12. **Suavização só nos knobs**: cutoff base tau ~5 ms (domínio log),
    emphasis tau ~2 ms; envelope/keyboard/modulação entram sem borrar
    (antes tau ≈10 ms sobre o cutoff total).
13. **Velocity default 0** (extra de automação; original não tem). Drift
    default 2,5 cents mantido (ordem certa). Nível de saída reajustado
    (ganho 1,25; pico do patch default 0,46, acorde poly 0,80).

## Estado salvo / automação (compatibilidade)

- IDs de parâmetros preservados (inclusive `drive` e `lfoRate`).
- APVTS guarda valores absolutos: faixas novas **clampam** valores antigos
  fora da faixa (contour >4 → 4; drive antigo 1,4 → external input 1,4/10
  com extOn salvo — feedback leve, não explosão; tune ±100 continua válido).
- Semântica nova com mesmo valor salvo: modMix (antes profundidade, agora
  mistura de fontes; default novo 0), tempos de envelope/glide (agora tau:
  um decay salvo de 0,35 soa ~3× mais lento que antes), velocity default 0
  só afeta estado novo. Automação normalizada mapeia diferente onde a faixa/
  skew mudou (tune, glide, cutoff, contour, attack/decay, drive).

## Demos regeneradas (`demos/01..06`, mesmos nomes)

`tools/render_demo.cpp` atualizado p/ a nova semântica: vibrato da demo 02
agora é osc3 triangular em LO + control off + mod wheel 0,16 (como no
original); demo 01 com feedback ext leve (0,18) e sem velocity; demo 03
contour 4 oitavas e emphasis 0,85 (auto-oscila na varredura); tempos em
tau. Picos pré-normalização: 0,28–0,85, sem estouro.

## Pendências / para os agentes visuais e juízes

- **Editor (não editado por mim)**: rótulos das formas de onda ainda dizem
  "PULSE 25"/"PULSE 10" e "TRI/SAW" também no osc3 — o correto é
  PULSE 29/PULSE 15 e, no osc3, REV SAW. O knob "EXTERNAL INPUT VOLUME"
  agora é 0–10 de verdade (antes 0,4–4). MODULATION MIX é mistura
  osc3↔noise (esquerda = osc3). TUNE agora ±250 cents.
- LED OVERLOAD: hoje reflete nível de saída; no original acende com drive
  forte no caminho do external input — se quiserem, expor nível do feedback
  do motor (não fiz: exigiria mexer no editor/processor além do escopo).
- Incertezas que restam (escolhas documentadas acima): LO −48 vs −60;
  pulso largo 29 vs 35%; contour máx 4 vs ~6,3 oitavas; base absoluta do
  osc3 livre (55 Hz); taper da mod wheel (quadrático); profundidade de
  modulação do filtro (2,0 oitavas); calibração absoluta cutoff×teclado
  (referência nota 60 mantida); níveis absolutos por forma de onda/noise;
  glide RC-log vs taxa proporcional [F5 vs F4] (escolhido RC-log).
- Não implementado (risco/escopo): amplitudes por forma de onda medidas em
  unidade real (sem fonte), taper dos knobs de cutoff/emphasis/mixer
  (F5 marca como estimados), aquecimento/drift dependente de tempo.
