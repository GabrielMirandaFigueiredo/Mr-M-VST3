# Ciclo 2 — Agente 4 (motor de som e parâmetros)

Arquivos alterados: `Source/Engine.h`, `Source/PluginProcessor.cpp`,
`Source/PluginProcessor.h`, `tests/engine_test.cpp`, `tools/render_demo.cpp`
+ demos regeneradas. **PluginEditor não foi tocado** (compila como está).
Build completo OK (VST3, Standalone, snapshot, engine_test, render_demo);
**63/63 testes passam** (`./build/engine_test`; eram 48).

## 1. `skin` e `lfoRate` removidos da automação

- Os dois parâmetros saíram do layout APVTS. O editor **não** referencia
  esses IDs (conferido por grep): só restam campos internos mortos de
  "skin" no editor (`applySkin(0)` fixo, `lookAndFeel.skin`,
  `button->skin`) — para os agentes visuais removerem o código morto;
  nada disso é parâmetro nem aparece na DAW.
- Estado antigo: verificado em teste de integração temporário (snapshot
  com gancho de teste, removido depois): estado com `skin=1`,
  `lfoRate=12` e `cutoff=1234` carrega, aplica o cutoff, os parâmetros
  removidos não existem (`getParameter == nullptr`) e o estado re-salvo
  não contém mais os dois IDs. Mecanismo: o APVTS ignora IDs fora do
  layout (`setNewState` só aplica parâmetros conhecidos) e
  `setStateInformation` agora remove os nós `PARAM` desconhecidos antes
  de restaurar, para não persistirem. Lane de automação antiga na DAW
  apontando para esses IDs fica órfã no host (comportamento do host,
  não quebra o plugin).

## 2. Entrada de áudio externa de verdade

- Barramento de entrada estéreo "External Input" (mono também aceito;
  entrada desativada também aceita — standalone sem entrada habilitada e
  hosts que não roteiam áudio para instrumento não quebram, verificado).
- Caminho como no original (service manual 2.2.8): pré-amplificador →
  EXTERNAL INPUT VOLUME (`drive`, 0–10) → switch (`extOn`) → soma no
  mixer, antes do filtro, gated pelo loudness contour (sem tecla segurada
  o sinal externo não soa, como no original). Estéreo vira mono pela
  média, capturado antes de escrever a saída no mesmo buffer. Sem
  latência adicionada (a amostra entra no mesmo bloco; dentro do
  oversampling ela é segurada constante nas 4 subamostras — o ladder
  filtra o degrau).
- Nível: `extLevel × 1,5 × fonte` em unidades do mixer (1 oscilador em
  10/10 ≈ 1,0). Fonte externa em nível de linha (0,7 de pico) com volume
  em 5/10 entra comparável a um oscilador; em 10/10 satura forte o
  ladder, como o pré de ganho alto do original.
- Feedback preservado como jack normalizado: sem sinal externo presente,
  a fonte é a saída (depois do volume principal) de volta à entrada.
  Sinal externo presente "despluga" o feedback (detecção por envelope,
  ataque imediato/release ~100 ms; sinal com pico acima de ~0,005
  despluga por completo, sinal muito quieto mistura parcialmente).
  Assim DAW com entrada roteada mas silenciosa mantém o truque.
- Em Poly/Unison o externo entra só na primeira voz ativa (no original
  há um mixer/filtro/VCA só; somar em todas as vozes multiplicaria o
  nível).
- Uso: na DAW, rotear áudio para a entrada do instrumento (sidechain/
  entrada da faixa, conforme o host); no standalone, habilitar a entrada
  nas configurações de áudio. Segurar uma tecla para o sinal passar.

## 3. OVERLOAD pelo drive do caminho externo

- Novo `processor.overloadLevel` (atomic): envelope do drive depois do
  volume do external input e **antes do switch** (service manual
  2.2.8/2.2.9: a tomada do driver da lâmpada é a saída do amplificador
  de ganho 200, que também alimenta o switch; acende a ~1,2 V e fica
  acesa por um tempo). Ou seja: a lâmpada responde mesmo com o switch do
  mixer desligado — comportamento testado. Release do envelope ~150 ms.
- Normalizado: **≥ 1,0 acende**. Limiar em unidades do mixer:
  `|extLevel × 1,5 × fonte| ≥ 0,30` (ex.: fonte externa de 0,7 de pico
  acende a partir de ~2,9/10 no volume; feedback com saída de 0,45 de
  pico a partir de ~4,4/10 — subir até piscar nos picos, como manda o
  manual do proprietário).
- `outputLevel` não é mais nível de saída: espelha `overloadLevel` só
  para o editor atual (limiar 0,85) acender certo sem edição. **Agente
  2: migrar o LED para `overloadLevel > 1,0`** (histerese a critério do
  desenho) e aposentar o espelho.
- Testes: acende com drive externo forte (1,75), apagada com volume
  baixo (0,35), responde com switch desligado, saída alta sozinha não
  acende (0,0 — era o defeito antigo), feedback no máximo acende (1,06).

## 4. Incertezas sonoras — pesquisa e decisões

Fontes novas desta rodada: service manual vintage (texto completo),
KoniSynth, ATMD, Synthfool. URLs no fim.

**Fechadas / corrigidas com fonte primária:**

- **Amount of Contour: 4 → 6,3 oitavas.** A spec resumida diz 0–4, mas o
  procedimento de calibração do service manual (§5.17) manda: contour no
  máximo leva o filtro de 440 Hz a ~35 kHz ±10 kHz = log2(35000/440) ≈
  **6,3 oitavas** (é de onde o KoniSynth tira os 6,3). Parâmetro agora
  0–6,3, default mantido em 3,0 (valor absoluto salvo preservado; a
  posição do knob e o mapeamento de automação normalizada mudam).
- **Profundidade de modulação era pico-a-pico, não ±.** Service manual
  §5.37: com osc3 em quadrada lenta e wheel no máximo, o pitch "muda 13
  a 23 semitons" (variação total). §5.19: cutoff vai de 440 Hz a no
  mínimo 2,4 kHz = ≥2,45 oitavas pico a pico (~1,25/lado, como o F6).
  O motor fazia ±18 st (36 pico a pico) e ±2,0 oitavas — o dobro.
  Agora, com a quadrada (pico 0,85 no motor): **~18 st e ~2,46 oitavas
  pico a pico** (`kModPitchSemis=10,6`, `kModFilterOctaves=1,45` por
  unidade de fonte). Teste atualizado (média 131,7 Hz sobre 110 Hz).
- **Taper da mod wheel: exponencial, confirmado.** O potenciômetro é de
  taper audio/exponencial ligado ao contrário, curto-circuitando a
  modulação (Synthfool/Kevin Lightner) — o quadrado do motor é a
  aproximação certa de família; expoente exato segue incerto. O
  vazamento residual com wheel embaixo (defeito conhecido) **não** foi
  modelado: o service manual §5.37 exige "nenhuma modulação evidente"
  com a wheel embaixo.
- **Base do osc3 livre: 55 → 43,65 Hz.** O observável é o LO livre:
  ATMD (unidade dos anos 70) mede ~0,3/2,7/22 Hz em LO (min/centro/max)
  e o service manual §5.36 pede cliques de 2–5 s no mínimo. Com LO
  −48 st, base 43,65 Hz (Fá1, tecla mais grave) dá 0,34/2,73/21,8 Hz —
  bate nos três. Continua inferência (sem fonte primária do valor
  absoluto), mas agora ancorada no observável.

**Mantidas, com evidência reforçada:**

- **LO −48 st** (KoniSynth, modelo de circuito) vs −60 (ATMD). Com a
  base ajustada, o LO livre soa igual nas duas leituras; a diferença só
  aparece no LO com teclado (pitch relativo). Sem fonte primária que
  decida — residual.
- **Pulso largo 29% / estreito 15%**: KoniSynth (divisor da chave) e
  ATMD concordam; os 35% são relato de fórum. Mantido 29/15.
- **Referência do keyboard control**: o service manual calibra o knob
  de cutoff (−1,1 = 440 Hz com keyboard control desligado; 1 divisão =
  1 oitava, §5.13/5.14; ATMD confirma −1,1/440 Hz), mas o procedimento
  de tracking (§5.15) ajusta o knob, sem fixar nota de referência
  absoluta. Nosso parâmetro em Hz (default 900 ≈ posição 0 do knob,
  880 Hz) é coerente; a referência nota 60 do tracking segue arbitrária
  — residual. Para o editor: escala do CUTOFF é −4…+4, 1 oitava/divisão.
- **Amplitudes por forma de onda / noise**: service manual §5.27 põe o
  noise a −5±3 dB na saída; nosso white está a ~−3 dB RMS da serra —
  dentro da faixa. Picos iguais entre formas segue aproximação sem
  medição de unidade real — residual.
- **Tapers dos knobs**: a lista de peças do service manual mistura pots
  lineares, audio e reverse-audio sem mapear qual é qual no OCR
  disponível. Sem mudança — residual.
- **Glide** (não estava na lista, registro): a spec vintage diz
  "1 ms a 1 s/oitava" (taxa por oitava, como F4/ATMD), nosso modelo é
  lag RC no domínio log com tau até 10 s. Não mudei nesta rodada
  (fora da lista do juiz 3); fica como divergência conhecida.

## 5. Demos

Regeneradas (mesmos nomes) porque o som mudou (profundidade de
modulação, base do osc3; demo 02 com detune do osc3 reajustado para
manter o vibrato ~5,5 Hz). Picos pré-normalização: 0,28–0,85.

## Testes novos (15; total 63/63)

Entrada externa: audível com nota (RMS 0,183, pitch 220 Hz medido),
gated sem nota, switch off não entra, volume controla nível (razão
5,0), externo+osc estável com feedback desplugado. OVERLOAD: 5 casos
acima. Contour 6,3: conta do service manual + auto-oscilação estável
no topo. LO livre centro 2,73 Hz. Integração (temporária, removida):
estado antigo limpo, barramento externo estéreo→saída (pico 0,547,
overload 1,75), layout sem barramento de entrada aceito sem quebrar.

## Fontes

- Service manual vintage: https://archive.org/stream/synthmanual-moog-minimoog-service-notes/moogminimoogservicenotes_djvu.txt
- Manual do proprietário vintage: https://archive.org/stream/synthmanual-moog-minimoog-owners-manual/moogminimoogownersmanual_djvu.txt
- KoniSynth: https://konisynth.es/manual/engines/minimoog.html
- ATMD: https://audiotools.com.ar/atmd/manual/ e https://audiotools.com.ar/atmd/
- Synthfool (mod wheel): https://synthfool.com/docs/Moog/minimoog/modwheelfixes/
- Spec reedição (contour 0–4, divergente): https://www.bhphotovideo.com/c/product/1731828-REG/moog_minimoog_model_d_classic.html/includes
