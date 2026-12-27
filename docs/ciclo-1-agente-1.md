# Ciclo 1 — Agente 1 (visual dos knobs)

Escopo: knobs (desenho, proporções, materiais, ponteiros), escalas/rótulos
diretamente ligados a eles e desgaste do plástico/baquelite + tampas.
Arquivos alterados: `Source/PluginEditor.cpp`, `Source/PluginEditor.h`
(switches, madeira e teclas não foram redesenhados).
Screenshot: `painel-ciclo1-agente1.png` (raiz do projeto).
Build Release (VST3 + Standalone + snapshot + engine_test) OK;
`./build/engine_test`: todos os testes passaram. Dois snapshots seguidos
com md5 idêntico (desgaste determinístico, sem flicker).

## Proporções (dossiê §1.4)
- Diâmetros: FREQUENCY 68 px (1,0) > seletor RANGE/WAVEFORM 61 px (~0,90)
  > contínuo 53 px (~0,78). Antes: 66 / 54–56 / 54 (quase iguais).
- Tampa/diâmetro: seletor 37% (antes 34% de raio com cunha larga),
  contínuo 58% (antes 54%), FREQUENCY 64% (antes 74%, anel preto sumia).
- Seletores giram ~210° (LO à esquerda, 2' à direita, como na referência);
  contínuos e FREQUENCY giram 270°.

## Os três tipos
- **Seletor**: saia cônica quase lisa (acabaram as 6 fatias com arestas
  duras; facetas viraram 3 lobos largos de reflexo que giram com o knob),
  ombro discreto, braço ponteiro triangular fino (base ≈ 0,12×raio,
  afunilando até a borda) em prata com sombra, tampa pequena de alumínio
  com linha fina gravada alinhada ao braço.
- **Contínuo (Cosmo)**: anel preto com 18 flautas de ondulação rasa
  (amplitude 2,0% do raio; silhueta quase circular, sem estrela),
  estrias suaves girando com o knob, tampa de alumínio cinza, ponto
  branco indicador na saia.
- **FREQUENCY**: disco de alumínio dominante com anel preto estriado
  (36 estrias finas, amplitude 1,2%) bem visível e ponto branco na saia.
- **Tampa de alumínio** (todos): escovado radial com cone de luz
  (quadrante claro alto-esquerda, cunha escura oposta), base cinza
  (#bcbcbc→#5e5e5e, sem disco branco estourado), raios de torneado
  finos (alfa 0,025), aro escuro + fio de luz na borda.
- Sombra projetada curta e macia em 3 camadas, para baixo-direita.

## Escalas serigrafadas (leituras digitais removidas)
Removidos todos os labels de valor sob os knobs (%, Hz, ms, SAW, +6 ct,
16', 1.40…) e o código de formatação (`Fmt`/`formatValue`); nenhum label
órfão. As escalas agora são desenhadas no `paint()` do editor, atrás dos
sliders (sem clip), a partir das posições registradas em `placeKnob`
(`placements` + `drawKnobScales`):
- RANGE: `LO 32' 16' 8' 4' 2'`; WAVEFORM: 6 símbolos desenhados
  (tri, tri/serra — no OSC 3 serra invertida —, serra, quadrada,
  pulso largo 29%, pulso estreito 15%), sem texto.
- FREQUENCY: −7…+7, números só nos ímpares, tick central (0) mais longo.
- TUNE: −2…+2; CUTOFF: −4…+4 (pares); demais contínuos 0–10 com
  números pares e ticks nos ímpares (incl. EXTERNAL INPUT VOLUME 0–10).
- ATTACK/DECAY: `10, 200, 600` + `M-SEC.` e `1, 5, 10` + `SEC.`.
- MODULATION MIX: 0–10 com `OSC-3` à esquerda e `NOISE` à direita embaixo.
- Rótulos: títulos sem bold, menores, com leve tracking; `CUTOFF /
  FREQUENCY`, `AMOUNT / OF CONTOUR` e `EXTERNAL / INPUT VOLUME` em duas
  linhas; `OSCILLATOR-1 / FREQUENCY` em duas linhas pequenas sobre o
  espaço vazio e FREQUENCY sem título próprio nos OSC 2/3 (como no
  original). Colunas RANGE/WAVEFORM afastadas 2–3 px para as escalas
  não colidirem com a do FREQUENCY.

## Desgaste (bem cuidado, determinístico)
Semente fixa por knob = hash do id do parâmetro (`knobSeed`/`rnd01`);
nada de `rand()` por repaint. Intensidades do dossiê §4:
- Baquelite: esbranquiçamento difuso num trecho da saia (alfa 0,07),
  oleosidade quente muito difusa embaixo (0,05), 5 microarranhões em
  arco (alfa 0,04–0,10), poeira nas estrias (14 pontinhos, alfa
  0,05–0,11), marquinha de unha perto da borda em ~65% dos knobs
  (alfa 0,09), polimento de uso no fio da borda superior.
- Tampas de alumínio: tarnish/oxidação leve desigual (alfa 0,10),
  3 arranhões circulares concêntricos finíssimos (alfa 0,05–0,10).
- Ponteiros: pontinhos escuros fixos na tinta do ponto branco e no
  braço do seletor (tinta gasta, sem apagar o indicador).
- Painel ao redor dos knobs mais usados (CUTOFF, VOLUME, seletores,
  FREQUENCY, níveis do mixer): 4 micro-riscos em arco (alfa 0,02–0,055)
  e oleosidade difusa (0,028).
- Serigrafia: tinta branco-creme a 86–96% por knob, com um número/
  símbolo por knob mais desbotado (~72% do alfa) — sem letra faltando.
Critério: invisível a 100%, perceptível a 200–300%, idêntico entre
screenshots (md5 conferido).

## Pendências honestas
- Colisões que dependem dos agentes 2/3: o rocker OSC-3 (ainda
  horizontal) cobre o `LO`/`32'` do RANGE do OSC 3; os rótulos
  FILT MOD / KEY CTRL 1–2 invadem a escala do CUTOFF/ATTACK do filtro.
  Ao verticalizar os switches (agente 2), conferir o espaço do `LO`.
- Entre knobs vizinhos de MODIFIERS/CONTROLLERS os números das escalas
  ficam próximos (ex.: `8` do GLIDE × `2` do MODULATION MIX), como no
  painel real apertado; se o agente 3 mexer nas proporções das colunas,
  vale reabrir o respiro.
- Símbolos de waveform são polilinhas simples de 11,5×7,5 px; a 300%
  leem um pouco "desenhados à mão" comparados à serigrafia real.
- O desgaste foi calibrado no screenshot 1280×760; se a janela ganhar
  escala maior depois, conferir se continua sutil.
