# Ciclo 1 — Agente 7 (testador): veredito

## VEREDITO: APROVADO ✅

Build, testes do motor, screenshots (3 modos), parâmetros, demos e estado
salvo íntegros; nenhum defeito funcional nem elemento visual quebrado
(cortado/sobreposição ilegível/controle morto). Divergências de fidelidade
fina listadas como observações para os juízes 8–10, sem reprovação.

## 1. Build

```
cmake --build build --config Release -j2 --target MiniMoog_VST3 MiniMoog_Standalone snapshot engine_test render_demo
```
- 1ª execução: todos os alvos já construídos, exit 0.
- Para não aprovar sobre cache, forcei recompilação dos fontes do projeto
  (`touch Source/PluginEditor.cpp Source/PluginProcessor.cpp tools/*.cpp
  tests/engine_test.cpp`) e rebuild completo dos 5 alvos: **exit 0 em ~40 s**,
  só warnings pré-existentes (sign-conversion em Engine.h/PluginProcessor.cpp,
  overloaded-virtual do JUCE). Nenhum erro, nenhum warning novo dos agentes 1–3.
- Artefatos: `MiniMoog.vst3/.../MiniMoog.so` (13,0 MB) e standalone ELF
  x86-64 (12,4 MB), ambos relinkados.
- Standalone sob `xvfb-run` com timeout de 6 s: ficou rodando (exit 124 do
  timeout), só aviso ALSA `/dev/snd/seq` ausente na VM (ambiente, não plugin).

## 2. Testes do motor

```
./build/engine_test   → exit 0, "Todos os testes passaram"
```
**48/48 testes `ok`**, incluindo: sem NaN/inf, pico default 0,4615, afinação
110,0000 Hz, auto-oscilação (canta a 1000 Hz com emphasis 1, já canta em
0,85, não canta em 0,65), mod wheel 0 = sem modulação (110,0000 Hz) e wheel
máx. com desvio enorme, low-note priority, pitch bend ±7 st, osc3 control
off 6,67–440 Hz ignorando teclado, envelopes em tau, reverse saw no osc3,
pulsos 29%/15%, mixer 3 osc = 1,49× RMS (compressão), feedback external no
máximo estável (pico 0,3373), LO = −48 st, poly 4 vozes, unison 4 vozes.

## 3. Screenshots (1280×760, lidos visualmente)

```
xvfb-run -a ./build/snapshot painel-ciclo1-teste.png 0
xvfb-run -a ./build/snapshot painel-ciclo1-teste-modo1.png 1
xvfb-run -a ./build/snapshot painel-ciclo1-teste-modo2.png 2
```
- Painel completo, nada cortado: CONTROLLERS, OSCILLATOR BANK (3 osc),
  MIXER, FILTER/LOUDNESS CONTOUR, OUTPUT com piloto POWER vermelho aceso,
  faixa de madeira com plaqueta "moog / MUSIC INC. / minimoog", rodas
  PITCH/MOD. verticais brancas com GLIDE/DECAY brancos acima, teclado de
  44 teclas (range 41–84 no código), madeira nas laterais/testeira.
- **Sem leituras digitais** sob os knobs (só escalas serigrafadas: LO/32'…2',
  símbolos de waveform, −7…+7, 0–10, M-SEC./SEC.), **sem presets/folha de
  patch/skin** no painel; única adição = MONO/POLY/UNISON em CONTROLLERS.
- Modo muda de verdade: MONO laranja no modo 0, POLY no 1, UNISON no 2.
  Diff de pixels entre modos confinado aos botões (bbox x 41–199, y 335–357).
- **Desgaste determinístico**: dois screenshots do modo 0 com md5 idêntico
  (`f0abc4a0…`), e idêntico ao `painel-ciclo1-agente3.png` — ou seja, o que
  o agente 3 entregou é o que está no código.
- OVERLOAD à direita do EXTERNAL INPUT VOLUME (pendência do agente 2
  resolvida pelo agente 3, confirmado no crop); `LO` do OSC 3 visível, não
  mais coberto pelo rocker OSC.3 CONTROL (pendência do agente 1 resolvida).

## 4. Parâmetros / attachments (conferência por código)

Script comparando IDs definidos no APVTS × IDs usados no editor × IDs lidos
em `readParams()`:

- **49 parâmetros definidos; 43 controles no painel; nenhum ID usado sem
  definição (nenhum controle morto)**; nenhum ID lido em `readParams()` sem
  definição.
- Sem controle no painel (extras só na automação, conforme a regra):
  `drift`, `legato`, `unisonDetune`, `velocity` — e dois vestígios:
  `lfoRate` ("LFO Rate (unused)", mantido p/ compatibilidade de estado,
  ignorado pelo motor) e `skin` (choice Realista/Cartoon ainda exposta na
  automação, embora o editor force `applySkin(0)` e não haja seletor no
  painel — observação, não defeito funcional).
- Knobs `volume` principal e PHONES compartilham o mesmo parâmetro
  `volume` (dois attachments no mesmo ID, intencional: girar um move o outro).
- Defaults conferidos: `mode`=0 (Mono), `power`=true, `extOn`=false,
  `drive` (external input volume)=0, `modMix`=0 (osc3), `velocity`=0;
  mod wheel da UI nasce em 0 (`uiModWheel{0.0f}`, slider 0–1 sem valor
  inicial ≠ 0) = sem modulação, comportamento novo do agente 4 confirmado
  também pelo teste do motor. Pitch wheel volta ao centro ao soltar
  (`onDragEnd` → 0).

## 5. Demos (`demos/01..06`)

Todas WAV válidas 48 kHz estéreo 16-bit, nenhuma silenciosa nem clipada
(pico normalizado em 0,891 ≈ −1 dB em todas):

| demo | duração | pico | RMS |
|---|---|---|---|
| 01-baixo-funk | 4,40 s | 0,891 | 0,1475 |
| 02-lead-glide | 5,40 s | 0,891 | 0,2454 |
| 03-varredura-filtro | 6,20 s | 0,891 | 0,2557 |
| 04-detune-gordo | 3,90 s | 0,891 | 0,1813 |
| 05-acordes-poly | 6,40 s | 0,891 | 0,1717 |
| 06-lead-unison | 5,40 s | 0,891 | 0,1820 |

## 6. Regressões

- Estado: `getStateInformation`/`setStateInformation` presentes, via
  `apvts.copyState()`/`replaceState()` — cobre os 49 parâmetros.
- Sem NaN: teste dedicado + auto-osc/feedback estáveis (acima).
- Standalone compila e abre (item 1); snapshot instancia processor+editor
  nos 3 modos sem assert/crash.

## 7. Pendências declaradas (agentes 1–4) — conferidas

Reais, mas de fidelidade fina (juízes), não defeito quebrado:
- Painel ≈50% da altura (alvo ~40%) e teclado ≈26% (alvo ~30%) — medido no
  screenshot; decisão de ciclo 2, como declarou o agente 3.
- GLIDE/DECAY lado a lado acima das rodas (não empilhados com jacks de
  footswitch) — confirmado visualmente.
- Logo "moog" é texto com kerning fechado, não o desenho interligado.
- Colunas OSCILLATOR BANK mais larga / OUTPUT mais estreita que o §3.4;
  rockers MAIN OUTPUT (40×20) e MODIFIERS (46×21) menores que os 52×22.
- Incertezas sonoras do agente 4 (LO −48 vs −60, pulso 29 vs 35%, contour
  4 vs ~6,3 oitavas etc.) seguem documentadas; nada nos testes as contradiz.

## Observações novas (para os juízes, sem reprovação)

1. Rótulo "ON" do MAIN OUTPUT fica atravessado pela linha divisória da
   faixa do POWER (crop OUTPUT) — legível, mas é o único rótulo cruzado
   por linha do painel.
2. Símbolos de waveform superiores tocam o título "WAVEFORM" nos 3 osc
   (símbolo desenhado sobre a base do texto) — legível a 100%, apertado.
3. Parâmetro `skin` ainda existe na automação (sem UI) e comentários
   obsoletos no editor ("seletor de skin", "extras na folha de patch") —
   limpeza cosmética; se Gabriel abrir a lista de automação, verá "Skin"
   e "LFO Rate (unused)".
4. LED OVERLOAD reflete nível de saída, não drive do external input
   (já declarado pelo agente 4).

## Evidências geradas

- `painel-ciclo1-teste.png`, `painel-ciclo1-teste-modo1.png`,
  `painel-ciclo1-teste-modo2.png` (raiz do projeto).
- Nenhum arquivo de `Source/` foi editado por este agente (só `touch` para
  forçar recompilação; conteúdo intacto — md5 do screenshot igual ao do
  agente 3 prova isso).
