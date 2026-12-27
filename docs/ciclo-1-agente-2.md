# Ciclo 1 — Agente 2 (botões e switches)

Escopo: switches rocker, botões de modo, rodas PITCH/MOD., GLIDE/DECAY,
POWER/phones/LEDs/jack e plaqueta. Knobs (agente 1) e madeira/teclas
(agente 3) não foram redesenhados; só ajustes mínimos de layout.
Arquivos alterados: `Source/PluginEditor.cpp`, `Source/PluginEditor.h`.
Screenshot: `painel-ciclo1-agente2.png` (raiz do projeto).
Build Release (VST3 + Standalone + snapshot + engine_test) OK;
`./build/engine_test`: todos os testes passaram. Dois snapshots seguidos
com md5 idêntico (`cd643fa1…`, desgaste determinístico, sem flicker).

## Rockers (dossiê §2.1–2.2)
- **Ponto preto removido de todos.** Estado = inclinação + emenda/degrau
  central (sombra do degrau + fio de luz do lado saliente); metade
  saliente clara/polida, metade afundada escura e recuada 1,3 px.
  Cantos levemente arredondados, proporção ~2,2:1 (52×22; coluna de
  MODIFIERS 44×20, verticais 20×48).
- **Código de cores do vintage**: laranja `#EA651F` = modulação
  (OSCILLATOR MODULATION, OSC.3 CONTROL, FILTER MODULATION, KEYBOARD
  CONTROL 1/2); azul `#8FB4C2` (não mais teal) = áudio (5 do MIXER,
  WHITE/PINK, MAIN OUTPUT, A-440); branco creme `#E8E4DA` = GLIDE/DECAY;
  preto `#1B1B1D` = POWER. Sem LFO RATE nem rockers pretos do reissue.
- **Verticais corrigidos**: OSC.3 CONTROL (laranja, à esquerda do RANGE
  do OSC 3 — escala `LO`/`32'` visível, conferido em crop 3×),
  WHITE/PINK (azul, à direita do NOISE VOLUME, WHITE em cima/PINK
  embaixo) e POWER (preto, faixa estreita separada por linha em
  x=1225 na extrema direita de OUTPUT, piloto vermelho acima, ON
  embaixo). Antes: os três horizontais e POWER laranja.
- Rótulos completos em 2 linhas, peso regular (sem bold):
  OSCILLATOR/MODULATION, OSC.3/CONTROL, FILTER/MODULATION,
  KEYBOARD/CONTROL 1 (+ "2" sobre o segundo), MAIN/OUTPUT.
  "ON" serigrafado embaixo à direita de cada rocker (em cima/embaixo
  nos verticais conforme o caso). Linhas serigrafadas do MIXER ligando
  cada VOLUME ao seu rocker.
- Colisões resolvidas: coluna CUTOFF/ATTACK deslocada 7 px para a
  direita e rótulos de MODIFIERS reposicionados — nenhuma escala
  coberta (conferido em crop 3×; o "ON" fica perto do `-2`/`200`, mas
  sem cobrir). NOISE VOLUME deslocado para x=750 para o WHITE/PINK
  vertical não cobrir o `8`/`10` da escala.

## Rodas PITCH/MOD. e GLIDE/DECAY (dossiê §2.3)
- Rodas **verticais grandes brancas/creme opacas** em fendas no painel
  esquerdo (44×78 px, ~51% da altura do painel), cilindro sombreado
  nas laterais, estrias finas que rolam com o valor, **ponto escuro de
  referência** que acompanha a rotação (no centro em repouso) e marcas
  de centro ao lado da fenda do pitch. Antes: sliderzinhos pretos
  horizontais com risquinho laranja. Funcionalidade preservada: pitch
  volta ao centro ao soltar, mod fica onde parar.
- GLIDE/DECAY: rockers **brancos** (antes teal) acima das rodas, com
  ON embaixo; rótulos PITCH/MOD. embaixo das rodas, sem bold.

## POWER, OVERLOAD, PHONES, modo, plaqueta (dossiê §2.4, §3.3)
- Piloto POWER: lente vermelha com aro metálico acima do rocker preto
  vertical; aceso com glow quando ligado, vermelho escuro apagado.
- OVERLOAD: lente escura (quase preta/marrom) com aro metálico e
  tarnish, rótulo abaixo; só acende com sinal alto (antes: pontinho
  vermelho permanente). Posição mantida entre o rocker EXTERNAL e o
  knob — à direita do EXTERNAL INPUT VOLUME não cabe na largura atual
  do MIXER (ver pendências).
- PHONES: jack maior (aro Ø29 ≈ 0,55× knob contínuo) com aro prateado,
  furo preto, rótulo acima, tarnish e poeira ao redor.
- MONO/POLY/UNISON (única adição): mesmo plástico dos rockers —
  selecionado laranja com emenda central, demais pretos; sem ponto.
- Plaqueta Moog Music Inc.: retângulo preto com "moog" / "MUSIC INC."
  / "minimoog" em 3 linhas, à direita da faixa de madeira (antes: só
  "minimoog" itálico em pílula). O "oo" interligado é aproximado por
  kerning fechado, não é o logo vetorial.

## Desgaste do plástico (dossiê §4, pedido de Gabriel)
Determinístico por semente fixa = hash do id do controle
(`drawPlasticWear`, reusando `knobSeed`/`rnd01` do agente 1); nada de
`rand()` por repaint (md5 idêntico entre screenshots).
- Rockers/botões/rodas: desbotamento/esbranquiçamento difuso
  (alfa 0,05–0,08), oleosidade/polimento de dedo no centro da face
  (0,045–0,06) e no topo da metade saliente (0,16), 6 microarranhões
  por controle (alfa 0,05–0,11), marquinha de unha em arco perto da
  borda (~70% dos controles), poeira nas frestas ao redor do corpo e
  nas bordas internas, bordas com fio de luz gasto, variação fixa de
  cor entre rockers da mesma cor (±~3% de luminosidade/saturação).
- Rodas: polimento na faixa central, leve amarelamento desigual,
  poeira nas bordas da fenda.
- Hardware/plaqueta: tarnish nos aros (OVERLOAD/PHONES), poeira ao
  redor do jack e da plaqueta, 3 risquinhos finos e brilho acetinado
  desigual na plaqueta.
Critério: invisível a 100%, perceptível a 200–300% (conferido em
crops 3× de OSC.3, MIXER/OVERLOAD, rodas e POWER).

## Pendências honestas
- GLIDE/DECAY lado a lado acima das rodas (não empilhados à direita
  com os dois jacks de footswitch do vintage — sem espaço no painel
  esquerdo atual sem encolher as rodas; se o agente 3 alargar o
  painel das rodas, vale revisitar).
- OVERLOAD continua à esquerda do EXTERNAL INPUT VOLUME, não à
  direita como no original (falta largura no MIXER atual).
- Plaqueta em 148×44 (≈3,4:1), não 2,2:1: a faixa de madeira atual
  (52 px) não comporta a proporção original com texto legível; depende
  da faixa mais larga do agente 3 (§3.4). Idem faixa do POWER com
  27 px (rótulo POWER em 7 pt, justo na borda).
- Rockers de MODIFIERS (44×20) e verticais (20×48) um pouco menores
  que os demais (52×22) por falta de largura nas colunas atuais;
  igualar se as proporções das colunas mudarem (agente 3).
- Logo "moog" é texto com kerning fechado, não o desenho interligado
  original; a 300% lê como aproximação.
