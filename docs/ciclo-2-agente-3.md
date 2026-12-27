# Ciclo 2 — Agente 3 (texturas/proporções): layout final + materiais

Primeiro visual do ciclo 2 (antes dos agentes 1 knobs/escalas e 2
switches/rodas, sequenciais no mesmo arquivo). Arquivos alterados:
`Source/PluginEditor.cpp` e `Source/PluginEditor.h` (só remoção do código
morto de skin). Screenshot: `painel-ciclo2-agente3.png` (raiz do projeto),
lido a 100% e em crops 3× (OSC BANK, MODIFIERS, CONTROLLERS, OUTPUT,
MIXER, faixa/plaqueta, teclas, rodas). Build Release OK (VST3 +
Standalone + snapshot + engine_test; warnings restantes são pré-existentes
do `Engine.h`). `./build/engine_test`: **63/63 ok**. Dois snapshots
seguidos com md5 idêntico (`9423671b…`, desgaste determinístico).
Sem presets/skin; única adição MONO/POLY/UNISON; nada de repo/push.

## 1. Proporções finais (janela 1280×760, dossiê §7.2)

Alturas — exatamente o alvo:

| Faixa | px | % da altura | Foto (§7.2) |
|---|---|---|---|
| Testeira de madeira (0–48) | 48 | 6,3% | 7,7% |
| Painel de knobs (48–360) | 312 | 41,1% | 39,7% |
| Faixa de madeira/plaqueta (360–484) | 124 | 16,3% | 17,4% |
| Teclado + rodas (484–728) | 244 | 32,1% | 32,3% |
| Base de madeira (728–760) | 32 | 4,2% | 2,9% |

Colunas — exatamente o alvo (cheeks de 26 px, largura útil 1227 px,
painel x=26–1253):

| Coluna | px | % da largura útil | Divisória x |
|---|---|---|---|
| CONTROLLERS | 169 | 13,8% | 195 |
| OSCILLATOR BANK | 271 | 22,1% | 466 |
| MIXER | 318 | 25,9% | 784 |
| MODIFIERS | 271 | 22,1% | 1055 |
| OUTPUT | 150 | 12,2% | 1205 |
| POWER | 48 | 3,9% | — (até 1253) |

Fileira do teclado: cheek 26 + painel das rodas **148** (11,6%) + teclas
**1080** (84,4%, x=174–1254) + cheek 26; passo da branca **41,5 px**.
Plaqueta **128×60 px (2,13:1)**, centrada na faixa de 124 px, margem
direita de 60 px da borda interna da cheek direita.

Layout interno estável para os agentes 1/2 (não mover sem reabrir os
respiros):

- Knobs ~15% menores que no ciclo 1, razões do §1.4: **FREQUENCY Ø51 >
  seletor Ø46 > contínuo Ø40**. Fileiras do painel em **y=114/202/304**
  (a terceira desce 14 px para caber divisória + LOUDNESS CONTOUR de
  MODIFIERS sem colisão; passo 88/102 — assimetria declarada abaixo).
  Títulos de seção 16 px na base (y=342), subtítulos FILTER 12 /
  LOUDNESS CONTOUR 11 / OSCILLATOR-1·2·3 11,5, rótulo de knob 9 (8,5 se
  longo), numeral 8, "ON" 7,5 — razão do §7.5.
- Centros: OSC BANK 260/342/424; MIXER VOLUME 545, rockers 625,
  EXTERNAL/NOISE 700, WHITE/PINK vertical 762, OVERLOAD em (756,162);
  MODIFIERS rockers laranja 813, knobs 877/946/1015 (passo 69 — ver
  pendências); OUTPUT VOLUME 1100, MAIN OUTPUT/PHONES 1168 (aro Ø24),
  A-440 1145, piloto POWER Ø~11 em (1229,200), rocker vertical 16×45 em
  (1229,258); CONTROLLERS TUNE 80, OSCILLATOR MODULATION 158,
  GLIDE 62 / MODULATION MIX 136 (y=206), MODE + botões 50×22 na base.
- Rockers do painel principal uniformes **45×16** (verticais 16×45:
  OSC.3 CONTROL, WHITE/PINK, POWER). GLIDE/DECAY **empilhados** à direita
  do painel esquerdo (52×17, cy=518/550, rótulo entre jack e rocker);
  espaço dos jacks de footswitch reservado em cx=52, cy=518/550 para o
  agente 2 desenhar. Rodas PITCH/MOD. com centros em +58/+119 px do
  painel esquerdo (84/145), bounds 22×118 (fenda ~20×118, face ~13 px),
  rótulos abaixo — forma de cilindro é do agente 2.
- Linhas do MIXER ligam de fato cada VOLUME ao seu rocker (x=578–600).
  Divisórias 1 px branco-creme a 55%; a horizontal de MODIFIERS (y=238)
  com a mesma espessura/cor das verticais (fim da "régua bege grossa").

**Zero colisões de serigrafia** conferidas no screenshot e nos crops:
símbolos de WAVEFORM ≥6 px abaixo do título nos 3 osciladores; fim do
"5200" (ATTACK "5" × DECAY "200" separados); "0" do TUNE/CUTOFF livre do
rótulo; OSC.3 CONTROL sem cruzar a divisória e com o LO visível; FILTER
MODULATION/KEYBOARD CONTROL dentro da coluna; "ON" do MAIN OUTPUT longe
da divisória do POWER; "8" do VOLUME de saída livre do rocker e do aro do
PHONES. Respiros texto×texto ≥4 px e texto×divisória ≥6 px na quase
totalidade — exceções honestas nas pendências.

## 2. Madeira anti-laminado (dossiê §7.4)

`drawWood(g, r, vertical)` reescrito, coordenadas u=ao longo do veio /
v=atravessando: veio **horizontal** em testeira/faixa/base, **vertical nas
cheeks**. Anti-laminado: bandas longitudinais irregulares (largura 3–22
px, passo desigual, bordas ondulantes que fundem, alfa escuro 0,11–0,20 /
claro 0,09–0,16), **poros de 1–2 px densos** (alfa 0,16–0,34, ΔL −8…−16),
4 linhas de veio escuras **descontínuas** (alfa 0,16–0,26) + 3 claras,
estrias finas curtas quebrando regularidade, variação de matiz (trechos
avermelhados/cinzentos, alfa 0,05–0,10), brilho acetinado difuso e área
fosca de apoio (alfa 0,10) à esquerda da plaqueta. Nenhum período regular
mensurável. Mediana amostrada no screenshot: faixa **`#AE6F38`**, testeira
idem — dentro de `#A96A34–#C07030`.

## 3. Painel grafite + desgaste equilibrado (§7.4)

Painel `#3A3D40→#2B2E31` (mediana amostrada `#35383B`) com
micropontilhado reforçado (6800 pontos, alfa claro 0,035–0,075 / escuro
0,05–0,10) + manchas largas de casca de laranja; cama do teclado/painel
das rodas no mesmo material. Desgaste no limiar ΔL ≥6–8/255 a 300% em
**todos** os materiais, teto ΔL 25 a 100%, determinístico:

- Painel: micro-riscos em arco alfa **0,10–0,18** (5 por knob usado,
  trechos 26–80°) + oleosidade alfa 0,055 nos knobs e manchas
  0,06–0,09 em MIXER/CUTOFF/KEYBOARD CONTROL/PHONES/OSC MOD; riscos retos
  alfa 0,06–0,12; poeira de fresta alfa 0,08–0,14.
- Madeira: marquinhas de borda alfa **0,16–0,26** (10 por superfície,
  cantos/bordas, seguindo o veio), dentinhos escuros alfa 0,38, área
  fosca alfa 0,10.
- Marfim: variação por tecla (luminosidade ±2%, amarelamento em ~6 teclas
  fixas), microfissuras alfa 0,10–0,14 em 4 teclas (53/62/67/76),
  polimento difuso, lábio frontal de 5 px.
- Plástico/baquelite/alumínio (funções compartilhadas, agentes 1/2
  refinam): riscos do plástico agora **curvos seguindo a borda**, alfa
  0,10–0,16 (fim dos riscos retos "desenhados"); baquelite com
  esbranquiçamento 0,09, micro-riscos 0,08–0,14, poeira 0,08–0,14;
  tampas de alumínio com arcos concêntricos alfa 0,09–0,15, tarnish 0,14
  e **cone de luz variando por knob** (ângulo ±15°, intensidade ±10%,
  semente fixa — fim das tampas-clone).
- Serigrafia: tinta 0,88–0,96 com um numeral mais gasto por knob (×0,72)
  e um "ON" a 0,68 (KEYBOARD CONTROL 2), como pede o §7.4.

## 4. Plaqueta e logo vetorial (§7.3)

128×60, cantos raio 5,5, fundo `#1C1C1E→#151517` sem borda clara, brilho
acetinado, risquinhos alfa 0,12–0,18, poeira na fresta. Logo **desenhado**
(`drawMoogLogo`, receita da caixa unitária 100×40, traço monoline 5 com
terminais redondos, 78 px de largura): "m" de um traço com dois arcos,
**"oo" = dois anéis raio 11 com centros a 18 (sobreposição 4, cruzamento
visível no crop)**, "g" com cauda descendente de laço aberto. "MUSIC
INC." branco a 85% (não mais cinza apagado), "minimoog" bold 16 px,
alinhados à esquerda.

## 5. Teclas (§7.4)

Brancas: branco quente quase neutro (mediana `#E5E1D7`), variação por
tecla sem degradê clonado, lábio/chanfro frontal convincente a 300%,
sem rótulos de nota, sem feltro vermelho (só linha escura + poeira).
Pretas: comprimento 62% da branca; **silhueta medida ~23 px (55% do
passo)** incluindo chanfros laterais de 3 px/lado em tom intermediário,
**topo plano ~16 px**, face frontal inclinada de 11 px com fio de luz
gasto, cantos frontais chanfrados a 45° (2,6 px), polimento desigual e
microarranhões alfa 0,10–0,16 — fim do retângulo chapado de 44% do ciclo 1
(`setBlackNoteWidthProportion(0.55)`, passo 41,5 px, desenho sem
encolher a área).

## 6. Código morto de skin removido

`applySkin`, `currentSkin`, `PanelLookAndFeel::skin` e
`PanelSwitch::skin` removidos do editor (`.cpp`/`.h`); cores do teclado e
das rodas aplicadas direto no construtor. Grep: nenhum "skin"/"cartoon"
restante no editor. `skin`/`lfoRate` já tinham saído do APVTS (agente 4).

## Pendências honestas (para agentes 1/2 e juízes)

- **Agente 1 (knobs/escalas):** desenho dos knobs intocado além de
  tamanho/posição — saia do seletor ainda lê "vinil", anel do contínuo
  ainda com dentes, ponteiro/escalas são dele. Layout/respiros acima são
  o contrato; se mexer em diâmetro, reabrir a conta do §7.5.
- **Agente 2 (switches/rodas):** rockers ainda planos com contorno duro,
  rodas ainda pílula (mas já estreitas e nos centros certos), jacks de
  footswitch GLIDE/DECAY por desenhar no espaço reservado (cx=52), emenda
  do MONO ainda cruzando o texto, forma do piloto/PHONES já nos tamanhos
  do §7.5 mas desenho é dele.
- Respiros abaixo do ideal do §7.5 (sem colisão): rótulo OSC.3 CONTROL a
  ~3 px da divisória e ~4 px do rótulo RANGE (fonte 7; a alternativa era
  desalinhar a fileira do OSC 3); FILTER MODULATION a ~5 px da divisória.
- Passo entre fileiras 88/102 px (não uniforme): preço de caber
  divisória + LOUDNESS CONTOUR + títulos na base no painel de 312 px sem
  colisão. MODIFIERS com passo de knob 69 px (dossiê estimava 73);
  respiros conferidos par a par e sem colisão, mas é o trecho mais denso.
- A madeira a 100% ainda lê um pouco uniforme/alaranjada comparada à foto
  vintage (poros/bandas aparecem a 300%, como pede o critério); se os
  juízes acharem laminada de novo, o próximo passo é +contraste de banda,
  não escurecer a base (mediana já na faixa do dossiê).
- Teclas amareladas ainda perceptíveis como grupo à direita a 100%
  (variação determinística por nota); dentro do "sentido a 100%, visto a
  300%", mas no limite — reduzir o blend se os juízes apontarem sujeira.
