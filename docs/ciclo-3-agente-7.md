# Ciclo 3 — Agente 7 (TESTADOR, último ciclo): veredito

## VEREDITO: APROVADO ✅ (integridade)

Plugin íntegro funcional e visualmente, sem defeito quebrado. Os itens
funcionais que reprovaram o ciclo 2 nos juízes 2/3 foram corrigidos e
verificados por execução (não por relato): A-440 através de POWER/MAIN
OUTPUT/volumes e VOLUME do PHONES independente. Fidelidade fina fica
para os juízes; observações no fim. Nenhum arquivo de `Source/` foi
editado por este agente (só `touch` p/ forçar recompilação). Sem
repo/push.

## 1. Build (5 alvos, recompilação forçada)

`touch Source/* tests/engine_test.cpp tools/*.cpp` e
`cmake --build build -j4 --target MiniMoog_VST3 MiniMoog_Standalone
snapshot engine_test render_demo` → **exit 0 em 42 s**, os 5 alvos
relinkados (VST3 `.so` 13 MB, Standalone 12 MB, snapshot 12 MB,
engine_test, render_demo). Warnings restantes: pré-existentes (JUCE
`processBlock` hidden, `-Wsign-conversion` em `readParams`) — nenhum
erro, nenhum warning novo de lógica.

## 2. Testes do motor

`./build/engine_test` → **79/79 ok, exit 0** (contagem conferida:
79 linhas `ok`; "Todos os testes passaram"). Inclui os 16 novos do
ciclo 3: A-440 POWER off/MAIN off/volume 0/phones 0 = silêncio exato
(0,0000), tom a **440,0000 Hz** RMS 0,1059 com volume no máximo,
defaults pico 0,12 (RMS 0,0847), nível segue o volume (razão 2,0000),
POWER off no meio silencia, POWER off silencia nota segurada; phones
0,4 = metade (0,5000), 1,0 = +25% sobre o neutro (1,2500), 0 silencia
com principal alto, ganho nos defaults = 0,8000 exato. Seguem verdes:
entrada externa (audível 0,1831/220 Hz, gated sem nota, switch off não
entra, razão de volume 4,9995), OVERLOAD pelo drive (1,7452 forte,
0,3490 baixo, responde com switch off, saída alta sozinha 0,0000),
auto-oscilação 1000 Hz, contour 6,3137 oitavas, low-note priority,
pitch bend ±7 st, osc3 control off, envelopes RC, glide log, pulsos
29%/15%, mixer comprime (1,4944×).

## 3. Screenshots modos 0/1/2 (lidos visualmente + crops 2×)

Gerados por mim sob `xvfb-run`: `painel-ciclo3-teste.png` e
`painel-ciclo3-teste-modo0.png` (modo 0),
`painel-ciclo3-teste-modo1.png`, `painel-ciclo3-teste-modo2.png` —
1280×760 RGB os quatro.

- **md5 modo 0 = `f0179825410b44526519f5498e6678b0`**, idêntico ao
  `painel-ciclo3-agente2.png` e a uma segunda renderização minha
  (determinístico; código é o mesmo que o agente 2 entregou).
- Diferença entre modos confinada aos botões MODE: 0×1 = 1798 px
  (bbox x 32–135, y 287–307), 0×2 = 1797 px (x 32–189), 1×2 = 1797 px
  (x 86–189). MONO/POLY/UNISON acendem laranja um por vez, sem emenda
  cruzando o texto.
- Painel completo, nada cortado nem sobreposto: 5 seções + POWER,
  testeira/faixa/base de madeira com veio, plaqueta
  "moog / MUSIC INC. / minimoog" legível (não lê mais "maog"),
  teclado de 44 teclas, rodas PITCH (ponto no centro) e MOD. (ponto
  embaixo) estreitas nas fendas, jacks GLIDE/DECAY empilhados com
  rockers brancos e "ON" visível, jack PHONES com aro metálico,
  piloto POWER vermelho pequeno, lente OVERLOAD escura à direita do
  EXTERNAL INPUT VOLUME.
- Correções visuais do ciclo 3 conferidas no screenshot/crops:
  tampas de alumínio prata claras sem cone "fatia de pizza"; símbolos
  WAVEFORM de um ciclo legíveis e distintos (tri/tri-serra/serra/
  quadrada/pulsos); apóstrofos de RANGE colados ao numeral; **linhas
  do MIXER ligam switch↔knob nas 5 fileiras** (EXTERNAL/NOISE agora à
  direita do switch, até o knob); rockers acetinados sem contorno
  preto duro, laranja vermelho-laranja (não ferrugem); "1"/"2" à
  esquerda dos rockers com KEYBOARD CONTROL entre eles; teclas
  brancas sem mancha bege a 100%, pretas mais estreitas.
- Sem presets, sem folha de patch, sem leituras digitais, sem LFO
  RATE nem rockers pretos do reissue. Única adição visível:
  MONO/POLY/UNISON em CONTROLLERS. Zero colisões de serigrafia nos
  crops (WAVEFORM livre do título, sem "5200", OSC.3 CONTROL livre da
  divisória).

## 4. Parâmetros / automação / estado antigo

Conferência por script (parse de `PluginProcessor.cpp` ×
`PluginEditor.cpp`) + harness próprio em `/tmp` linkado aos objetos do
build (sem tocar `Source/`), **27/27 checks ok, exit 0**:

- **48 parâmetros APVTS** (`getParameters().size() == 48` executado;
  eram 47 — entrou `volumePhones`). Editor: **43 controles com
  attachment, 43 IDs únicos, zero duplicados** (o `volume` duplicado
  do ciclo 2 acabou: `volume` 1×, `volumePhones` 1×) + botões MODE =
  44 parâmetros com controle no painel. **Órfãos no editor: nenhum.**
  APVTS sem controle no painel: só os 4 extras de automação
  pré-existentes (`drift`, `legato`, `unisonDetune`, `velocity`).
  **Nenhum parâmetro morto**: os 48 são consumidos em
  `readParams`/`processBlock` (parse completo, incluindo os IDs
  dinâmicos wave/range/detune/level/on 1–3).
- **Sem `skin`/`lfoRate` em lugar nenhum**: grep em `Source/ tests/
  tools/` só acha os comentários que documentam a remoção;
  executado: `getParameter("skin") == nullptr`,
  `getParameter("lfoRate") == nullptr`.
- **Defaults executados**: `mode=0` (Mono), `power=1`, `mainOn=1`,
  `a440=0`, `extOn=0`, `drive=0`, `volume=0,8`, **`volumePhones=0,8`**,
  `drift=2,5`, `velocity=0`, `legato=1`, `unisonDetune=14`,
  `uiPitchBend=uiModWheel=0`.
- **`volumePhones` independente (executado)**: mexer em `volume`
  (→0,3) não mexe em `volumePhones` (segue 0,8) e vice-versa
  (phones→0,25, volume segue 0,3); salvar/restaurar preserva os dois
  separados (0,3/0,25). Editor liga `phonesKnob` a `volumePhones` e
  `mainVolumeKnob` a `volume` (`PluginEditor.cpp:1712,1715`).
- **Estado antigo carrega limpo** (executado): XML com `skin=1`,
  `lfoRate=12`, `volume=0,5`, sem `volumePhones`, `cutoff=1234`,
  `mode=2` → aplica volume/cutoff/mode, `volumePhones` nasce no
  default neutro 0,8 (nível idêntico ao de antes), e o estado
  re-salvo **não contém** "skin" nem "lfoRate" (contém
  "volumePhones").

## 5. A-440 / entrada externa / standalone / demos

- **`processBlock` com A-440 (executado)**: audível RMS **0,1059**
  (volume 1, phones neutro); POWER off = silêncio (<1e-4); MAIN
  OUTPUT off = silêncio; volume principal 0 = silêncio; phones 0 =
  silêncio; phones 0,4 = metade (RMS 0,0530). O tom segue todos os
  controles da seção OUTPUT, como no original.
- Barramento de entrada existe e está habilitado por padrão:
  executado `bus_in_enabled=1`, 2 canais in / 2 out;
  `isBusesLayoutSupported`: estéreo=1, mono=1, **desativado=1**
  (standalone/host sem roteamento não quebra).
- `processBlock` com seno externo de 220 Hz (pico 0,7, drive 10/10,
  extOn, nota segurada): RMS de saída **0,1828**,
  `overloadLevel=3,4987` (> 1,0 acende a lente; editor lê
  `overloadLevel > 1.0`).
- **Standalone abre sob xvfb sem entrada de áudio**: ficou aberto os
  8 s até o `timeout` (exit 124), único log foi aviso ALSA de
  `/dev/snd/seq` ausente na VM (MIDI), sem crash.
- Demos 01–06 válidas (medidas por mim): 48 kHz, estéreo, 16 bits;
  durações 4,40 / 5,40 / 6,20 / 3,90 / 6,40 / 5,40 s; pico **0,8910**
  nas seis (normalizadas, sem clip); RMS 0,1475 / 0,2452 / 0,2557 /
  0,1813 / 0,1717 / 0,1820 — nenhuma silenciosa. Regeneradas para
  `/tmp` com o motor novo: **as seis bit-idênticas** às de `demos/`
  (defaults neutros, sem regressão de nível).

## 6. Itens dos juízes do ciclo 2 — conferidos

| Item (juízes 8/9/10, ciclo 2) | Estado no ciclo 3 | Evidência minha |
|---|---|---|
| A-440 ignora POWER/MAIN OUTPUT/volume | Corrigido (motor, caminho de saída) | testes 79/79 + harness `processBlock` (RMS 0,1059 → silêncio em cada controle) |
| Dois VOLUME do OUTPUT giram juntos | Corrigido (`volumePhones` próprio) | 48 params, 0 duplicados, independência + save/restore executados |
| Logo lê "maog", MUSIC INC. cinza com risco | Corrigido | screenshot/crop: "moog / MUSIC INC. / minimoog" legível |
| Linhas MIXER EXTERNAL/NOISE flutuantes | Corrigido | crop 2× MIXER: 5 linhas ligam switch↔knob |
| Tampas cone "fatia de pizza" cinza-azuladas | Corrigido | screenshot: prata claro, sem ápice/setor |
| Saia do seletor disco preto plano | Melhorado | crop OSC: cone facetado com volume, ponteiro lê |
| Símbolos WAVEFORM chunky, apóstrofos flutuando | Corrigido | crop OSC: um ciclo por símbolo, apóstrofo colado |
| Rockers retângulos de UI, laranja ferrugem | Melhorado | screenshot/crops: acetinado sem contorno duro, laranja vivo |
| MONO/POLY/UNISON botão de UI | Melhorado | mesmo plástico dos rockers, sem fio de luz na base |
| Estrias das rodas regulares tipo persiana | Melhorado (declarado agente 2) | rodas estreitas íntegras; irregularidade fina p/ juízes |
| Madeira laminada laranja, poros-confete | Melhorado | veio zonal visível a 100%, sem salpicado regular |
| Teclas pretas largas/chapadas, brancas bege | Corrigido | pretas estreitas chanfradas, brancas sem mancha a 100% |
| KEYBOARD CONTROL fora do layout, respiros | Corrigido | "1"/"2" à esquerda, título entre os rockers |
| PHONES rosca cinza, piloto LED | Melhorado | aro metálico em anéis, lente vermelha pequena |
| `skin`/`lfoRate`, entrada externa, OVERLOAD | Mantidos | grep + harness + testes (seções 4–5) |

## Observações para os juízes (fidelidade fina, não integridade)

- Pendências declaradas pelos agentes visuais, não re-julgadas aqui:
  canal B do laranja amostrado acima da faixa do dossiê (sheen/
  desgaste); ΔL do laranja OSCILLATOR MODULATION ~7 (menor que os
  demais); "WHITE" 4 px fora do centro do rocker; grão de dither da
  tampa do FREQUENCY perceptível a 300% NEAREST; facetas do seletor
  no limiar "legível a 100%"; passo de fileiras 88/102 px (layout
  aprovado); madeira ainda clara/quente vs. fotos vintage escuras
  (mediana na faixa do dossiê).
- Incertezas sonoras P2 seguem abertas e documentadas (LO −48 vs
  −60 st, pulso 29 vs 35%, tapers, glide até tau 10 s, referência do
  keyboard control, drift de aquecimento ausente) — escolhas
  registradas com evidência, sem mexida no ciclo final.
- **`README.md` desatualizado** (documentação, não o plugin): ainda
  diz "LFO rate" na automação, feltro vermelho, pitch bend ±2
  semitons, janela 1280×780 e texto de texturas da v0.5. Nada disso
  existe no código/painel atual (conferido acima); vale atualizar o
  README antes de entregar, mas não afeta integridade nem fidelidade
  do instrumento.
- Limite honesto: sem audição humana — som julgado por medição e
  comportamento paramétrico, não por timbre ouvido.
