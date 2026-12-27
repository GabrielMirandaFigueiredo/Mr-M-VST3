# Ciclo 2 — Agente 7 (TESTADOR): veredito

## VEREDITO: APROVADO ✅

Plugin íntegro funcional e visualmente, sem defeito quebrado. Todos os
itens funcionais dos juízes do ciclo 1 foram corrigidos e verificados por
execução (não por relato): `skin`/`lfoRate` fora da automação, entrada de
áudio externa real, OVERLOAD pelo drive do caminho externo. Fidelidade
fina fica para os juízes; observações no fim. Nenhum arquivo de `Source/`
foi editado por este agente (só `touch` p/ forçar recompilação). Sem
repo/push.

## 1. Build (5 alvos, recompilação forçada)

`touch Source/* tests/engine_test.cpp tools/*.cpp` e
`cmake --build build -j4 --target MiniMoog_VST3 MiniMoog_Standalone
snapshot engine_test render_demo` → **exit 0 em 40 s**, os 5 alvos
relinkados (VST3 `.so` 13 MB, Standalone 12 MB, snapshot 12 MB,
engine_test, render_demo). Warnings restantes: pré-existentes (JUCE
`processBlock` hidden, `-Wfloat-equal` em `drawWood`, `-Wsign-conversion`
em `readParams`) — nenhum erro, nenhum warning novo de lógica.

## 2. Testes do motor

`./build/engine_test` → **63/63 ok, exit 0** ("Todos os testes
passaram"). Inclui os 15 novos do ciclo 2: entrada externa audível com
nota (RMS 0,183, 220 Hz), gated sem nota (0,0000), switch off não entra
(0,0000), volume controla nível (razão 4,9995), externo+osc estável
(0,7010); OVERLOAD acende com drive forte (1,7452), apagada com volume
baixo (0,3490), responde com switch desligado (1,7452), saída alta
sozinha não acende (0,0000), feedback forte acende (1,0578); contour
6,3137 oitavas e auto-osc estável no topo; LO livre centro 2,7281 Hz;
mod wheel máx. 131,71 Hz médios (~18 st pico a pico).

## 3. Screenshots modos 0/1/2 (lidos visualmente + crops 2×)

Gerados por mim sob `xvfb-run`: `painel-ciclo2-teste.png` (modo 0),
`painel-ciclo2-teste-modo1.png`, `painel-ciclo2-teste-modo2.png` —
1280×760 RGB os três.

- **md5 modo 0 = `b36ecb210ccb1ae952e160891592bb65`**, idêntico ao
  `painel-ciclo2-agente2.png` e a uma segunda renderização minha
  (desgaste determinístico, código é o mesmo que o agente 2 entregou).
- Diferença entre modos confinada aos botões MODE: 0×1 = 1799 px
  (bbox x 32–135, y 287–307), 0×2 = 1800 px (x 32–189), 1×2 = 1801 px
  (x 86–189). MONO/POLY/UNISON acendem laranja um por vez, sem emenda
  cruzando o texto.
- Painel completo, nada cortado nem sobreposto: 5 seções + POWER,
  testeira/faixa/base de madeira, plaqueta "moog / MUSIC INC. /
  minimoog" com oo interligado, teclado de 44 teclas, rodas PITCH
  (ponto no centro) e MOD. (ponto embaixo) estreitas nas fendas,
  jacks de footswitch GLIDE/DECAY empilhados com rockers brancos e
  "ON" visível, jack PHONES com aro, piloto POWER vermelho pequeno,
  lente OVERLOAD escura à direita do EXTERNAL INPUT VOLUME.
- Sem presets, sem folha de patch, sem leituras digitais, sem LFO RATE
  nem rockers pretos do reissue. Única adição visível: MONO/POLY/UNISON
  em CONTROLLERS.
- Colisões do ciclo 1 resolvidas no visual: símbolos de WAVEFORM livres
  do título nos 3 osciladores; sem "5200" (ATTACK "200" × DECAY "5"
  separados, ainda que justos); "0" do TUNE/CUTOFF livre; OSC.3 CONTROL
  sem cruzar a divisória e LO visível; "ON" do MAIN OUTPUT longe da
  divisória do POWER.

## 4. Parâmetros / automação / estado antigo

Conferência por script (parse de `PluginProcessor.cpp` ×
`PluginEditor.cpp`) + harness próprio em `/tmp` linkado aos objetos do
build (sem tocar `Source/`):

- **47 parâmetros APVTS** (`getParameters().size() == 47` executado).
  Editor: 44 controles com attachment (43 IDs únicos; `volume`
  duplicado de propósito nos dois knobs VOLUME do OUTPUT) + botões
  MODE. **Órfãos no editor: nenhum.** APVTS sem controle no painel:
  só os 4 extras de automação pré-existentes (`drift`, `legato`,
  `unisonDetune`, `velocity`), todos consumidos em `readParams` —
  **nenhum parâmetro morto** (todos os 47 são lidos em
  `readParams`/`processBlock`).
- **Sem `skin`/`lfoRate` em lugar nenhum**: grep em `Source/ tests/
  tools/` só acha os comentários que documentam a remoção;
  executado: `getParameter("skin") == nullptr`,
  `getParameter("lfoRate") == nullptr`.
- **Defaults executados**: `mode=0` (Mono), `power=1`, `extOn=0`,
  `drive=0.00` (external volume 0), `uiModWheel=0.00`,
  `uiPitchBend=0.00`.
- **Estado antigo carrega limpo** (executado por mim): XML com
  `skin=1`, `lfoRate=12`, `cutoff=1234`, `mode=2` →
  `setStateInformation` aplica cutoff=1234,0 e mode=2, os dois IDs
  removidos não existem, e o estado re-salvo **não contém** "skin" nem
  "lfoRate" (contém "cutoff"). Mecanismo: nós `PARAM` desconhecidos são
  removidos antes do `replaceState`.

## 5. Entrada externa / standalone / demos

- Barramento de entrada existe e está habilitado por padrão:
  executado `bus_in_enabled=1`, 2 canais in / 2 out;
  `isBusesLayoutSupported`: estéreo=1, mono=1, **desativado=1**
  (standalone/host sem roteamento não quebra).
- `processBlock` com seno externo de 220 Hz (pico 0,7, drive 10/10,
  extOn, nota segurada): pico de saída **0,757**,
  `overloadLevel=3,499`. Com extOn desligado, overload continua
  **3,499** (tomada antes do switch, como no original).
- **Standalone abre sob xvfb sem entrada de áudio**: ficou aberto os
  8 s até o `timeout` (exit 124), único log foi aviso ALSA de
  `/dev/snd/seq` ausente na VM (MIDI), sem crash.
- Demos 01–06 válidas (medidas por mim): 48 kHz, estéreo, 16 bits;
  durações 4,40 / 5,40 / 6,20 / 3,90 / 6,40 / 5,40 s; pico **0,8910**
  nas seis (normalizadas, sem clip); RMS 0,1475 / 0,2452 / 0,2557 /
  0,1813 / 0,1717 / 0,1820 — nenhuma silenciosa.

## 6. Itens funcionais dos juízes do ciclo 1 — conferidos

| Item (juízes 8/9/10) | Estado no ciclo 2 | Evidência minha |
|---|---|---|
| `skin` na automação | Removido | grep + `getParameter == nullptr` executado |
| `lfoRate` morto na automação | Removido | idem; estado antigo limpo executado |
| Sem barramento de entrada externa | Entrada estéreo "External Input" real, mono/desativada aceitas, feedback normalizado preservado | harness `processBlock` (pico 0,757) + 7 testes de motor |
| OVERLOAD por nível de saída | `overloadLevel` do drive externo (antes do switch); editor lê `processor.overloadLevel > 1.0` (`PluginEditor.cpp:2061`) | 5 testes de motor + harness (3,499 com switch off; saída alta sozinha = 0,0000) |
| Controle morto | Nenhum: 47/47 parâmetros consumidos; rodas pitch/mod via atomics lidos no `processBlock`; teclado 41–84 | script de IDs + leitura de código |

## Observações para os juízes (não reprovam integridade)

1. **A-440 ignora POWER/MAIN OUTPUT**: o tom é somado ao buffer depois
   do motor (`PluginProcessor.cpp`, bloco `getBool("a440")`), então com
   POWER desligado e A-440 ligado o tom continua audível. Pré-existente,
   fora da lista dos juízes; fidelidade/comportamento para eles
   decidirem.
2. Os dois knobs VOLUME do OUTPUT (main e phones) compartilham o mesmo
   parâmetro `volume` — giram juntos. Como no painel original são dois
   knobs, vale o juiz dizer se aceita.
3. `outputLevel` segue no processor como espelho legado de
   `overloadLevel`, sem uso no editor (declarado pelos agentes 2/4) —
   limpeza cosmética, sem efeito audível/visível.
4. Rótulo do segundo rocker de keyboard control é só "2" (o texto
   "KEYBOARD CONTROL 1" fica sobre o primeiro) — legível e sem
   colisão; se é fiel ao original, é dos juízes.
5. Escalas ATTACK/DECAY de MODIFIERS seguem densas ("−5" e "200" de
   knobs vizinhos próximos), mas legíveis e sem sobreposição nos crops.
6. Jacks GLIDE/DECAY e PHONES são desenho (como pedido no ciclo 2);
   não são controles — footswitch/MIDI CC não foi pedido.

## Evidências geradas

- `painel-ciclo2-teste.png`, `painel-ciclo2-teste-modo1.png`,
  `painel-ciclo2-teste-modo2.png` (raiz do projeto).
- Harness de estado/barramento em `/tmp/c2_state_test.cpp` (fora do
  projeto, descartável).
