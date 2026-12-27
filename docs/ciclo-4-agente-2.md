# Ciclo 4 — Agente 2 (botões/switches/rodas/jacks/MODE)

Último visual do ciclo 4, sobre motor (agente 4), texturas/plaqueta
"Mr. M" (agente 3) e knobs (agente 1). Arquivo alterado: só
`Source/PluginEditor.cpp` (`plasticTexture`/`drawRockerBody`,
`drawButtonBackground` + fonte do MODE, `drawLinearSlider`,
`drawJack`, `drawPilotLens`, desgaste do plástico e layout dos meus
itens em `resized()`/`paint()`). Knobs, madeira, teclas, plaqueta e
serigrafia dos agentes 1/3 intocados (uso `font()` e numeral 7,5–8
como combinado). Screenshot: `painel-ciclo4-agente2.png` (1280×760,
md5 `710628dcb194def68ca9c985a7c5f8ef`) + modos 1/2, lidos a 100% e
em crops 300% PIL/NEAREST (CONTROLLERS/MODE, MIXER, MODIFIERS,
OUTPUT/POWER/PHONES, rodas/GLIDE/DECAY) contra a frontal
`image-86e6b306.png` e a vintage `image-fc2a4c7f.png`; três iterações
(opacidade do `drawImage`, rodas/jacks, tons). Build completo
Release OK com lock (VST3 + Standalone + snapshot + engine_test, sem
warnings novos). `./build/engine_test`: **84/84 ok**, exit 0. Dois
snapshots seguidos com md5 idêntico (determinístico). Sem
repo/push/.vst3 do Windows.

## 1. MONO/POLY/UNISON como peça do painel (P0)

- **Corpo 45×16, idêntico ao dos rockers** (bounds 51×22 com folga de
  3 px, centros 56/112/168; antes 50×22 glossy maiores que os
  vizinhos). Mesmo plástico acetinado fosco dos rockers
  (`plasticTexture`): ativo = peça laranja saliente (mediana abaixo
  do texto `#E76320`, na faixa do dossiê), inativo = peça preta
  afundada no recesso (`#212123`), sem gloss nem fio de luz. Estado
  legível por cor + altura da peça, como um rocker; texto em
  `font(8)` na escala da serigrafia, sem sulco cruzando o texto.
- Composição: fileira centrada na área livre inferior de
  CONTROLLERS (rótulo MODE y=276, peças y=295–311), com respiro dos
  knobs acima e do título abaixo — sem inventar controles; a área
  morta virou respiro natural ao redor da única adição permitida.
- Diff entre modos confinado aos botões (1867 px, bbox y=293–313).

## 2. Rodas PITCH/MOD. — cilindro que some na fenda (P0)

Reescritas por pixel: borda de disco fino, face visível ~13,5 px em
fenda de 19,5 px, largura quase constante que **afunila e escurece
até a cor da fenda nas extremidades** (amostra na ponta `#2F3337`,
sem tampa em semicírculo de cápsula). Cilindro com centro claro
deslocado para a luz e laterais do disco em sombra. **Estrias só
horizontais** (sulcos do disco): passo ~4,1 px com jitter ±0,95,
contraste e profundidade irregulares por sulco, mais fundas nas
laterais curvas, comprimindo nas pontas (foreshortening) — removidos
os segmentos laterais e o fio de luz por sulco que formavam a grade
quadriculada a 300%. Ponto escuro Ø4,5 px só onde o original tem
(pitch no centro em repouso, mod embaixo), achatado pelo
foreshortening; **tracinhos de centro ao lado da fenda removidos**.
Funcionalidade intacta (pitch volta ao centro, mod fica).

## 3. GLIDE/DECAY + jacks (P0/P1)

- GLIDE/DECAY de 52×17 (pastilha branca) para **45×16**, mesmo corpo
  e plástico dos demais rockers: branco creme (saliente `#E4E0D4`,
  afundada `#CDC9C0`), sulco central, recesso e grão acetinado.
- Jacks por pixel e cacheados: arruela sob a porca, **porca
  hexagonal de cantos gastos** (raio de vértice irregular, chanfro
  que pega luz conforme a orientação — sem facetas-raio desenhadas
  do centro, que liam cartoon), bucha cilíndrica, parede interna e
  furo com profundidade (fio de luz na parede oposta). PHONES com
  **aro redondo fino** e sulco entre arruela e bucha (não donut):
  topo do aro `#8B8582`, furo `#1D1C1B`. Escovado/tarnish
  irregulares multiplicativos.

## 4. Rockers em geral — plástico inclinado acetinado (P1)

Nova `plasticTexture` por pixel (supersampling 3×, cacheada): uma
peça rígida inclinada com **gradiente de inclinação contínuo** da
ponta afundada à saliente (sem dois tons chapados), sulco central
com sombra + fio de luz no lábio saliente + sombra projetada sobre
o lado afundado, parede da ponta saliente, sombra da parede do
recesso na ponta afundada, chanfros de borda orientados pela luz,
polimento de dedo multiplicativo e grão acetinado irregular em duas
escalas. Sombreamento **multiplicativo** (misturar para branco
lavava os matizes): medido no screenshot, metade saliente laranja
**`#EF651D`/`#EC6520`** (B 29–32, dentro de `#E85A1E–#F07020` do
dossiê; ciclo 3 B 37–55) e azul **`#82A4B0`/`#84A6B2`**
(azul-ardósia junto ao fim baixo `#7FA3B0` do dossiê; ciclo 3
`#8AB6BF` ciano pálido). Desgaste: microarranhões de 7 para 3
arcos curtos e fracos (sem riscos diagonais desenhados), véu de
desbotamento/oleosidade reduzidos à metade. Cores, orientações e
semântica aprovadas mantidas (laranja 5, azul 9, branco GLIDE/DECAY,
POWER preto vertical, WHITE/PINK e OSC.3 verticais).

## 5. Piloto POWER e PHONES (P1)

Piloto como lente vintage: **vermelho profundo** (centro amostrado
`#6E1908`), núcleo quente pequeno e deslocado (filamento, não a
lente inteira), brilho pontual de 1,1 px, aro metálico escuro e
discreto, halo mínimo — sem cara de LED moderno saturado. PHONES
ver §3 (aro fino em anéis com sulco, furo profundo). OVERLOAD
inalterado em posição/comportamento (drive externo), só herdou o
acabamento da lente (apagado `#1B0B06`, quase preto/marrom).

## 6. Respiros/layout

- Linhas do MIXER da direita encurtadas (x=650, largura 28→12):
  terminam antes do numeral "2" da escala, com folga visível no
  crop 300%; as da esquerda já tinham folga do "8".
- Dígitos "1"/"2" do KEYBOARD CONTROL **dentro da coluna
  MODIFIERS** (layout original): coluna laranja deslocada 6 px para
  a direita (cx=819, ON e "KEYBOARD/CONTROL" acompanham), glifos
  medidos em x=788–791 — entre a divisória (784) e o corpo do
  rocker (796,5), sem tocar WHITE/PINK (rótulo WHITE recentrado no
  rocker, cx=762).

## Pendências honestas (para testador/Juiz 3)

- A face das rodas ainda é o elemento mais claro do painel esquerdo
  (como na foto), mas a 300% os sulcos, embora irregulares, seguem
  legíveis como linhas horizontais — é o knurl do disco; reduzir
  mais apagaria a textura que a referência mostra.
- A porca hexagonal dos jacks GLIDE/DECAY lê sutil a 100% (cantos
  gastos + chanfro orientado); a 300% o hexágono aparece sem virar
  desenho. Se o juiz quiser hexágono mais evidente, é aumentar o
  contraste do chanfro — um número.
- O texto dos botões MODE segue sendo texto (a única adição precisa
  se identificar); tamanho/cor agora são de serigrafia sobre peça
  do painel, mas continua sendo o único texto sobre plástico do
  painel.
- Alturas/passo de fileiras (88/102) e demais itens de layout
  aprovados seguem como estavam (fora do escopo, registrado pelo
  agente 3).
