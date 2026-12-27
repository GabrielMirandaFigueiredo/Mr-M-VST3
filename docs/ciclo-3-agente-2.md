# Ciclo 3 — Agente 2 (switches/rodas/mode): último visual do ciclo

Sobre as texturas do agente 3 e os knobs do agente 1. Layout/centros/
tamanhos intocados (rockers 45×16, verticais 16×45, GLIDE/DECAY 52×17,
MODE 50×22, rodas nos centros +58/+119, PHONES Ø23, piloto Ø11,5);
knobs/madeira/teclas não mexidos. Arquivo alterado: só
`Source/PluginEditor.cpp`. Screenshot: `painel-ciclo3-agente2.png`
(1280×760, modo 0), lido a 100% e em crops 300% PIL/NEAREST
(CONTROLLERS/MODE, MIXER, MODIFIERS, OUTPUT/POWER/PHONES, rodas/GLIDE/
DECAY), comparado à frontal `image-86e6b306.png`. Build completo
Release OK (VST3 + Standalone + snapshot + engine_test; warnings só os
pré-existentes de JUCE/Engine). `./build/engine_test`: **79/79 ok**,
exit 0. Dois snapshots seguidos com md5 idêntico
(`f0179825410b44526519f5498e6678b0`, determinístico). Sem presets/skin;
única adição MONO/POLY/UNISON; nada de repo/push.

## 1. Linhas do MIXER ligam switch↔knob nas 5 fileiras

Causa: as 5 linhas eram desenhadas à esquerda do switch (x=578–600).
OSC 1/2/3 têm o VOLUME à esquerda (correto); EXTERNAL INPUT e NOISE
têm o knob à **direita** (cx=700) e a linha flutuava sem ligar a nada
(juízes 2/3, ciclos 1–2). Agora: OSC (y=114/202/304) linha x=578–600
knob→switch; EXTERNAL/NOISE (y=158/246) linha **x=650–678**
switch→knob, terminando antes do corpo do knob (680) e livre dos
numerais da escala. Conferido no crop 300% e por varredura de pixels
nas 5 fileiras.

## 2. Rockers: plástico acetinado, sem contorno de UI, ΔL moderado

Novo sombreamento por interpolação (`plasticShade`, mistura pequena
para branco/preto) no lugar de `brighter/darker` do JUCE, que
escurecia demais e amarronzava:

- **Sem contorno preto duro**: removido o `drawRoundedRectangle` preto
  ao redor do corpo e o recesso preto forte (alfa 0,62/0,45 →
  0,36/0,28). A definição vem do recesso macio, da sombra projetada da
  metade saliente sobre a afundada (gradiente de 4,4 px, alfa 0,30),
  do fio de luz na aresta da emenda e das arestas topo/base.
- **ΔL mediano entre metades** (medido no screenshot; ciclo 2:
  35–40, bicolor chapado): laranja **7–16**, azul **20**, branco
  **19**, preto **20** — degrau legível a 300% pela sombra da emenda,
  sem as metades lerem duas cores.
- **Laranja amostrado na faixa do dossiê**: base compensada
  `#F25A14`; metade saliente medida `#E86225` (OSCILLATOR MODULATION),
  `#E6672C` (FILTER MODULATION), `#E6682F`/`#E8692E` (KEYBOARD
  CONTROL), `#EB672B` (OSC.3 CONTROL) — R 230–235, G 98–105, contra
  `#D86735` amarronzado do ciclo 2 e alvo `#E85A1E–#F07020` (o canal B
  amostra 37–44, acima dos 30–32 do alvo, pelo sheen/desgaste claros
  sobre a face — declarado abaixo).
- Azul saliente `#8FB8C1` (faixa `#7FA3B0–#93BEC9`), branco saliente
  `#E0DCD4` creme com afundada `#CCCAC1` (sem virar cinza), preto do
  POWER saliente `#303031`/afundado `#1C1C1D` (sem topo cinza de UI;
  o desgaste claro sobre plástico escuro foi reduzido à metade).
- **Grão acetinado** (`drawSatinGrain`): pontinhos determinísticos de
  alfa 0,016–0,032 pela semente do controle — casca de laranja sutil a
  300%, invisível a 100%, sem clones. Tamanho uniforme mantido.

## 3. MONO/POLY/UNISON como plástico do painel

Mesmo `plasticShade` + grão dos rockers: selecionado laranja saliente
(amostrado `#F06B2C`, sombra projetada maior), não selecionado preto
afundado (`#232324`, sombra da parede superior do recesso). Removidos
o gloss (sheen 0,09 → 0,045 largo), o **fio de luz na base** (vira
sombra suave em gradiente nos últimos 5 px) e o contorno preto duro.
Nenhuma emenda cruza o texto; fonte 9,5 px na escala da serigrafia.

## 4. Rodas PITCH/MOD.: estrias irregulares, face 13–14 px

- Face visível **13,6 px** (medido 77–90 e 138–151 px incluindo AA =
  14 px) somando na fenda de 19,5 px; ponto de referência Ø4,5 px
  mantido (pitch no centro, mod embaixo).
- **Estrias irregulares determinísticas**: cada estria tem jitter de
  posição ±0,7 px (passo resultante 3–5 px; mínimos medidos na coluna
  lateral do pitch em y=604/607/611/615/619/624/627/632…), contraste
  0,55–1,30×, espessura 0,8–1,15 px e ondulação leve do sulco — fim
  do passo perfeitamente regular tipo persiana (juiz 3). Foreshortening
  nas pontas e rolagem com o valor mantidos.
- **Parafuso fora do ponto de "MOD."**: o parafuso inferior direito
  saiu de (158,712) para (161,714) — o glifo do ponto termina
  ~154,706; folga medida ≥4 px. Parafusos redesenhados como metal
  (rim com luz alto-esquerda/sombra baixo-direita, fenda com fio de
  luz deslocado), sem o contorno branco inteiro que lia blob cinza.

## 5. PHONES, piloto POWER, OVERLOAD, jacks

- **PHONES Ø23 px** com aro metálico em anéis concêntricos (rim
  externo → bisel invertido → face), fio de luz/sombra no rim, arcos
  escovados curtos e quebrados, tarnish, parede interna cilíndrica e
  furo Ø~9,7 px com fio de luz inferior — não a rosca cinza chapada.
  Jacks GLIDE/DECAY no mesmo desenho (porca hexagonal com vértices
  levemente irregulares e facetas, metal escuro).
- **Piloto POWER Ø11,5 px** como lente vermelha vintage: vermelho
  profundo com domo (centro quente, borda escura), especular pequeno
  e difuso (alfa 0,20), aro com bisel, glow ≤1,8 px em alfa baixo —
  sem cara de LED moderno saturado.
- **OVERLOAD mantido** em `processor.overloadLevel > 1.0` (drive do
  caminho externo), lente apagada quase preta/marrom com o mesmo aro.

## 6. KEYBOARD CONTROL no layout original; respiros conferidos

Como na frontal: **"1" e "2" à esquerda dos rockers** (glifo
~777–782, antes da divisória x=784, livres de WHITE — deslocado 4 px
para a esquerda —, do aro do OVERLOAD e do corpo do rocker) e
**"KEYBOARD / CONTROL" entre os dois rockers**, abaixo do ON do
primeiro e acima do segundo. Nenhum controle movido.
Respiros medidos no glifo (não na caixa do rótulo): OSC.3 CONTROL
começa em x=202 contra a divisória em 195 (**7 px**) e FILTER
MODULATION em x=793 contra 784 (**9 px**) — ambos já ≥6 px do §7.5,
sem ajuste que quebrasse a centragem sobre os rockers.

## 7. Desgaste do plástico equilibrado

`drawPlasticWear` mantido (desbotamento, oleosidade, microarranhões
curvos, bordas gastas em trechos, marquinha de unha, poeira nas
frestas; semente fixa por controle, sem clones) + grão acetinado
novo; alfas sobre plástico escuro reduzidos (o preto lia cinzento).
Perceptível a 300%, invisível a 100%, md5 idêntico entre snapshots.

## Pendências honestas (para testador/juízes)

- O canal B do laranja amostrado (37–44) fica acima dos 30–32 da
  faixa `#E85A1E–#F07020` por causa do sheen/desgaste claros; R/G
  estão na faixa e o matiz lê vermelho-laranja vintage, não ferrugem.
  Baixar o B pediria base ainda mais saturada ou menos sheen — troca
  declarada, não escondida.
- O ΔL mediano do laranja do OSCILLATOR MODULATION é só ~7 (os
  demais 14–16); o degrau lê pela sombra da emenda no crop, mas se os
  juízes acharem a metade afundada clara demais, é escurecer
  `aMid/aBot` dos coloridos em ~0,015 — um número, sem redesenho (o
  azul, hoje ΔL 20, iria a ~23).
- "WHITE" ficou 4 px fora do centro do rocker WHITE/PINK para dar
  folga ao "2"; a 100% não se percebe, a 300% nota-se o deslocamento.
- Passo de fileiras 88/102 px e demais itens de layout aprovados
  seguem como estavam (fora do escopo deste agente).
