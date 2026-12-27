# Agente 1 (Otto, marceneiro) — fundo 3D do Mr. M

Fundo fotorrealista renderizado em Blender 4.0.2/Cycles (CPU, headless), sem
knobs/rockers e sem serigrafia: painel limpo com divisórias sutis, plaqueta
metálica **em branco** (texto "Mr. M / Versão: 0.7.2" é desenhado por código),
teclado completo, painel esquerdo com fendas e jacks, gabinete de nogueira e
fundo escuro de estúdio com vinheta. Referência visual: mockup Exemplo 1
(`docs/exemplos-visuais/media-generation-crie-um-exemplo-visual-de-inte-0-*.webp`).

## Entregas

| Arquivo | O quê |
|---|---|
| `tools/render_assets.py` | Script Blender Python reproduzível (modelagem procedural + materiais + luz + câmera auto-calibrada) |
| `assets/fundo.png` | Render final 2560×1648 (2× da cena lógica 1280×824) |
| `docs/3d-fundo-preview.png` | Preview 1280×824 do render final |

Reproduzir:

```bash
blender -b --python tools/render_assets.py -- \
    --out assets/fundo.png --width 2560 --samples 144 --threshold 0.01
# preview rápido: --width 1024 --samples 40 --threshold 0.035
```

O build do Blender não tem OpenImageDenoiser: o script usa
`use_denoising=False` com adaptive sampling (threshold 0.01, máx. 144 samples,
mín. 16) e bounces limitados (4/2/2). O log imprime a câmera e a projeção de
todos os âncoras do contrato a cada execução.

## Câmera

- Posição (m, origem no centro da frente do teclado, y para trás, z para cima):
  `(0, -3.46, 3.70)`, alvo `(0, 0.17, 0.19)` — **elevação de 44°**, azimute 0
  (de frente, como o mockup), distância ao alvo **5,05 m**.
- **Focal 240 mm** (sensor 36 mm) + lens shift vertical +0,0295. Focal longa de
  propósito: o grid dos controles é grade reta e os sprites dos knobs são
  retos; com focal curta o painel viraria trapézio forte e os knobs pareceriam
  flutuar fora do plano. Restou um trapézio suave (±4,7 px na cena), próximo
  ao do mockup.
- Auto-calibração no script: shift + dolly iterativos até o painel cair no
  retângulo do contrato; os demais âncoras são só conferidos (log).

## Dimensões do modelo (m)

Gabinete de ~0,73 (largura externa) × 0,40 (profundidade) × 0,39 (altura).
As proporções vêm das razões do contrato, não do Minimoog real (o mockup e o
contrato têm teclado "longo" e painel alto em relação ao instrumento físico).

- Painel: largura interna 0,680, altura 0,192 ao longo da inclinação de 18°
  (topo para trás), base em y=0,280/z=0,153.
- Faixa de madeira: rampa de 0,078 de comprimento entre a base do painel e o
  fundo do teclado (frente em y=0,208/z=0,130). Plaqueta 0,083×0,060,
  chanfrada, 4 parafusos, centro projetado em (1060, 430) da cena.
- Teclado: frente em y=0,028, profundidade 0,180, topo das brancas z=0,122;
  26 brancas (0,0217 de largura) + 18 pretas (0,62× largura, 0,098 de
  profundidade, topo z=0,148), padrão F→C (44 teclas), feltro escuro atrás.
- Painel esquerdo: 0,078 de largura, topo z=0,118, em **cunha** (meia-largura
  interna 0,3328 na frente → 0,3388 no fundo) para compensar a perspectiva e
  a borda esquerda ficar quase reta na imagem. Fendas rebaixadas com moldura
  (0,0165 de largura), jacks com base/anel/furo.
- Cheeks: perfil clássico extrudado (frente baixa, rampa ao lado da faixa,
  subida ao lado do painel), espessura 0,024, com o mesmo taper da cunha;
  testeira com 3 parafusos e lábio frontal abaixo das teclas.

## Alinhamento com o contrato (cena 1280×824, px)

Projeção dos âncoras 3D na câmera final (log do script):

| Âncora | Projetado | Alvo | Delta |
|---|---|---|---|
| painel TL | (67, 75) | (72, 78) | (−4,7, −2,8) |
| painel TR | (1213, 75) | (1208, 78) | (+4,7, −2,8) |
| painel BL | (77, 367) | (72, 367) | (+4,7, +0,2) |
| painel BR | (1203, 367) | (1208, 367) | (−4,7, +0,2) |
| teclado fundo esq | (219, 487) | (209, 487) | (+9,7, +0,3) |
| teclado frente esq | (208, 702) | (209, 702) | (−1,3, 0) |
| teclado frente dir | (1207, 702) | (1208, 702) | (−0,7, 0) |
| painel esq TL | (76, 492) | (72, 487) | (+3,7, +5,0) |
| painel esq BL | (71, 707) | (72, 702) | (−0,7, +4,8) |
| plaqueta centro | (1060, 430) | (1061, 432) | (−1,4, −2,2) |
| fenda pitch | (126, 596) | (126, 592) | (−0,1, +4,1) |
| fenda mod | (180, 596) | (182, 592) | (−1,9, +4,1) |
| jack glide | (98, 515) | (96, 513) | (+2,2, +2,0) |
| jack decay | (98, 546) | (96, 544) | (+1,6, +1,5) |

Leitura: painel, frente do teclado, plaqueta, fendas e jacks dentro de
**±5 px** da cena (±10 px no render 2×). Resíduos estruturais, assumidos:
trapézio do painel de ±4,7 px (topo mais largo na imagem que a base, efeito
da inclinação + câmera alta) e fundo do teclado ~10 px para dentro de cada
lado (as teclas são paralelas; só o leito/painel esquerdo têm cunha). Quem
desenhar highlight de tecla pressionada por retângulo reto deve esperar esse
desvio no fundo das teclas extremas.

Divisórias de seção nas posições do contrato (cena x228/479/773/1024/1163),
linhas finas de 0,0011 m levemente salientes do painel.

## Materiais e luz (base para a Luzia refinar)

- **Nogueira procedural**: ruído 3D anisotrópico esticado (veio ao longo de X
  na testeira/faixa/lábio, ao longo de Y nas cheeks), rampa de 4 tons de
  marrom, bump do veio, roughness 0,42–0,58 variando com o veio, coat 0,22
  (verniz). Coordenadas de objeto com origem no mundo = veio contínuo entre
  peças. Tiras do perfil das cheeks usam variante escura (topo de veio).
- **Painel preto fosco**: base quase preta, roughness 0,74, specular baixo
  (0,20) para não virar cinza sob a luz-chave, bump fino tipo couro.
- **Teclas**: marfim (roughness 0,34, coat 0,40) e pretas brilhantes
  (roughness 0,13, coat 0,80), todas chanfradas (bevel) — sombras reais entre
  teclas vêm da luz-chave.
- **Plaqueta**: metal escuro (metallic 0,92, roughness 0,30) em branco.
- **Luz**: chave quente única (área 0,85×0,55 m, 30 W, (1,0/0,80/0,58), cima/
  esquerda/frente) + preenchimento frio suave à direita (4,5 W) + faixa de
  topo quente (13 W); mundo bem escuro; ciclorama com queda radial + vinheta
  de compositor (máscara elíptica borrada, −34% nas bordas). AgX, exposição 0.

## Iterações (4 previews + final)

1. **p1** 1280×824, 48 samples, 197 s — dois bugs: câmera calibrada antes de
   setar a resolução (aspecto 16:9 padrão esticou tudo na vertical) e normal
   da faixa invertida (plaqueta enterrada na madeira). Madeira clara/laranja,
   painel cinza.
2. **p2** 1024×659, 40 samples, 117 s — painel no contrato (±6 px), mas
   teclado 38 px baixo e estreito (taper exagerado, faixa profunda demais).
3. **p3** 1024×659, 40 samples, 121 s — focal 180→240 mm, frente alargada,
   teclado recuado, faixa encurtada, painel esquerdo em cunha; âncoras a
   ±11 px. Remendo claro nas cheeks e fendas invisíveis.
4. **p4** 1280×824, 64 samples, 209 s — ajustes finos de largura/plaqueta,
   specular do painel baixo, fendas levantadas; âncoras a ±5 px (tabela
   acima). Aprovado para o final.
5. **Final** 2560×1648, 144 samples, threshold 0,01 — 1.488 s (24,8 min). (Duas tentativas anteriores do final foram perdidas: restart da VM no meio do render e /tmp cheio no buffer de tile; o script em si não mudou.)

## Onde ainda fica aquém do mockup

- **Veio da madeira** é procedural e regular demais: falta a variação de
  figura (catedral, faixas de cor, poros) da nogueira do mockup; a faixa e a
  testeira leem como "madeira boa de render", não como tábua fotografada.
  É o item nº 1 para a Luzia (textura pintada/gerada ou veio mais rico).
- **Painel vazio** é preto quase chapado; no mockup há um leve degradê de
  luz e textura. Com serigrafia + knobs por cima deve funcionar, mas um
  sheen diagonal sutil ajudaria a vender o plano inclinado.
- **Plaqueta em branco** lê como placa cinza lisa; sem o texto gravado (que
  vem por código) falta o brilho de borda do mockup. Se o texto por código
  ficar "flutuando", vale um leve relevo/sombra no desenho.
- **Fendas das rodas vazias**: sem as rodas (sprites da Vera) são só rasgos
  escuros com moldura; conferir o encaixe visual quando os sprites entrarem
  (centros em (126, 596) e (180, 596) da cena, largura útil ~14 px).
- **Perspectiva mais "tele" que o mockup**: focal 240 mm achata o trapézio
  (exigência do grid reto). O gabinete parece um pouco mais frontal/ortogonal
  que o Exemplo 1, sobretudo nas cheeks.
- **Ruído residual** sem denoiser: em 144 samples adaptivos o grão some nas
  áreas lisas, mas sombras entre teclas e o fundo escuro podem reter um
  grão fino — aceitável como textura fotográfica; se incomodar, subir para
  192–256 samples custa ~+35–80% de tempo (final levou 24,8 min).
- **Remendo claro nas cheeks** ao lado da faixa (face interna pegando a luz
  de topo, veio claro naquele trecho): lê como bloco de madeira clara;
  escurecer a face interna ou mudar o offset do veio resolve.
- Sem desgaste/poeira/arranhões: o instrumento está "novo de loja", o mockup
  também é limpo, mas um vintage pede micro-imperfeições (Luzia).

## Ciclo 2 (Otto+Luzia, 27/12/2026) — correções dos juízes Heitor/Severa

Geometria refeita em `tools/render_assets.py`, âncoras do contrato mantidas
(cena 1280×824; painel x72..1208 y78..367, teclado x209..1208 y487..702,
plaqueta centro ~(1060,428) projetado). Log final: painel d=(±3,4/+1,0/−0,1),
frente do teclado d=(−4,6..+3,8/−0,8), fendas d=(−2,7..−4,2/−1,5),
plaqueta d=(−1,1/−3,9 vs alvo antigo 1061,432). Resíduo estrutural conhecido:
fundo do teclado x +8,2 (taper), painel esquerdo BL d=(−5,2/+4,2).

| Item | Antes (juízes) | Depois (medido no fundo final) |
|---|---|---|
| Topo das pretas | 76 px acima das brancas (grande), sobre faixa e plaqueta | y=486 da cena, **abaixo** da borda da faixa (482), feltro/sombra fina atrás; nenhuma cruza a plaqueta |
| Preta: comprimento/largura | ~65% / 59–62% do passo | 0,112 m = 62% do visível da branca; base 56% do passo, topo afunilado 46% (17 px medidos em y=560), frente inclinada, chanfro |
| Proporções | testeira ~11,7% e lábio ~10,7% da altura, painel encolhido, instrumento ~98% da largura | testeira face 34 mm, lábio 31 mm, plinto recuado; estúdio visível topo/laterais/baixo, instrumento ~94,5% da largura; painel inclinado 24°, câmera 42°/220 mm |
| Cheeks | tiras verticais sem degrau/veio | perfil em degrau (bloco frontal → ressalto na faixa → subida do painel), espessura 18 mm, veio ao longo da profundidade |
| Plaqueta | ~1,64:1, alta, invadida | 0,105×0,055 m na faixa projeta ~2,1:1 (x~975..1145, y~387..470), bisel, sombra projetada p/ baixo-direita, centro (1060,428) — espaço p/ "Mr. M" sem estourar; versão deve encolher/sair (Ciro) |
| Fendas/jacks | fenda invisível, jacks borrão | fenda 20 mm moldura com bisel + vazio preto 13 mm (`#080403` medido) + fio de luz; jack com arruela escura, anel metálico Ø13,6 mm e furo Ø8,4 mm definidos |

Entregas: `assets/fundo.png` 2560×1648 (96 samples adaptivos, threshold
0,016, Cycles sem denoiser), `assets/fundo.jpg` q92 4:4:4 (mesmo processo
do Ciro), `docs/3d-fundo-preview.png` 1280×824. Iterações: 4 previews
1024×659 + 2 finais (o 1º final expôs faixa preta coplanar nas brancas e
fenda coberta pela moldura; corrigidos e re-renderizado).

Para Ciro/Tito (hit-test): topo visual das pretas y≈486, frente da preta
termina y≈641–649, largura de topo ~17 px da cena (base ~21 px), centros x
inalterados; brancas frente y≈701. Ajustar highlight/bounds das pretas a
isso (antes: topo lógico ~460, comprimento 58%, largura 57%).

## Ciclo 3 (Otto+Luzia, 27/12/2026) — correções da Severa ciclo 2

Âncoras do contrato intactas (log do final: painel d=(±3,4/+1,0/−0,1),
frente do teclado d=(−4,6..+3,8/−0,9), fendas d=(−2,7..−4,2/−1,5),
plaqueta d=(−1,1/−4,0); resíduos estruturais conhecidos inalterados).
Grid reto dos controles preservado (câmera/painel não mudaram de projeção).

**Proporções** (instrumento y≈18..755 da cena, sem barra de presets):
testeira 8,1% · painel 39,2% · faixa 15,6% · teclado 29,2% · lábio
(face) 3,8%. Severa ciclo 2: 11,6 · 36,3 · 14,0 · 31,4 · 6,7. Dora:
7,7 · 39,7 · 17,4 · 32,3 · 2,9 (±2 pp) — testeira, painel, faixa e
lábio dentro da faixa; teclado 3,1 pp abaixo é limite do contrato
(frente das brancas fixada em y702, faixa em y367..482). Testeira
enxutou (face 26 mm, topo raso, estúdio visível acima; costas recuadas
para não vazar), lábio 24 mm recuado. Leitura de painel inclinado sem
quebrar o grid: trilhos laterais de alumínio do chassi subindo na
inclinação, degradê de luz da placa (topo `#2C241C` → base `#271F18`),
divisórias branco-creme a ~55%. Cheeks com degrau marcado (bloco
frontal → patamar do teclado → degrau da faixa → degrau do painel),
topos dos degraus em madeira clara pegando luz, chanfro de 2 mm.

**Pretas**: base 60% / topo 56% do passo no modelo; medido no final
20 px da cena = **52,1% do passo** (Severa ciclo 2: 42–44%; Dora
49–56%). Frente quase vertical com chanfro curto — sem ponta em pá;
frente quase preta (`#302113` na caixa com chanfro; sem a faixa
marrom), topo com especular quente (roughness 0,17 + coat 0,38).
Comprimento 61% do visível da branca. Feltro atrás estreitou para
10 mm: linha de sombra fina que não engole o topo das pretas (topo
traseiro continua abaixo da borda da faixa, P0-2 não regrediu).
**Brancas**: vão 0,9 mm (Dora 0,7–1,1), chanfro menor, fundo quente
atrás das frentes — o vão não risca mais a frente; variação tecla a
tecla com 6 amareladas espalhadas (centros R 234–240).

**Jacks GLIDE/DECAY**: sem domo oval — arruela rente, aro toroidal
metálico Ø≈13 mm, furo Ø6,6 mm rebaixado e preto (Dora §1.5).
**Fendas**: profundas de verdade — fundo preto 11 mm abaixo da placa,
paredes internas escuras, bezel em trilhos com bisel e fio de luz na
parede esquerda; centros nos âncoras de sempre (126/182, 592).

Entregas: `assets/fundo.png` 2560×1648 (96 samples adaptivos,
threshold 0,016, 53,7 min), `assets/fundo.jpg` q92 4:4:4,
`docs/3d-fundo-preview.png` 1280×824. Iterações: 2 previews 896×577
(o 1º expôs AO translúcido virando barra preta no Cycles — removido,
sombra é só a real da chave — e testeira ainda cortada no topo).

## Ciclo 4 (Otto+Luzia, 27/12/2026) — ajuste fino pós-Severa/Heitor ciclo 3

Só os pontos reprovados; proporções, âncoras e fundo radial aprovados
**intactos** (log do preview idêntico ao ciclo 3: painel d=(±3,4/+1,0/−0,1),
fendas d=(−2,7..−4,2/−1,5), plaqueta d=(−1,1/−3,9); resíduos estruturais
conhecidos inalterados). Render do fundo foi necessário: jacks, fenda,
madeira e pretas moram no fundo — sprite/Ciro não resolvem sem pintar por
cima (documentado; nada de re-render por item que o sprite resolvesse).

- **Jacks GLIDE/DECAY** (Severa: "olhos ovais pretos sem aro metálico";
  Heitor idem): estavam na spec da Dora §1.5 (anel Ø11–13/furo Ø6,5) mas
  liam olho — arruela escura Ø13,6 + furo preto Ø6,6 + aro fino/escuro.
  Agora menores e definidos: arruela **metálica** rente Ø10,4, aro toroidal
  claro Ø~9,9 (`jack_rim` #9BA1A6, roughness 0,32, material separado para
  não clarear os trilhos do painel aprovados), furo Ø5,4 rebaixado. O oval
  residual é a perspectiva da placa horizontal (câmera 42°), não domo.
- **Fendas das rodas** (Severa: "moldura-trilho + vazios laterais = lagarta
  em vitrine"): bezels laterais e de extremidade **removidos**. A placa é
  sólida (topo z=0,118; o "vazio" do ciclo 3 era a própria placa dentro da
  moldura), então a abertura virou vazio escuro **rente** de 11 mm
  (~19,3 px de cena) com borda-sombra de 0,6 mm (recesso escuro, não
  trilho: rente e sem pegar luz), cantos chanfrados e fio de luz interno
  mínimo (0,4 mm). Face da roda da Vera ~13,5 px de cena preenche **~70%**
  da largura (faixa pedida 65–75%; ciclo 3: ~57% do vazio e ~37% da
  moldura). Conferido compondo o sprite atual sobre o preview: sem vazios
  laterais, extremidades afundando no escuro. Centros/âncoras inalterados
  — Ciro não precisa mexer em bounds/hit.

Entregas ciclo 4: `assets/fundo.png` 2560×1648 (96 samples adaptivos,
threshold 0,016 — mesmas settings do ciclo 3, 52,7 min), `assets/fundo.jpg`
q92 4:4:4, `docs/3d-fundo-preview.png` 1280×824. Iterações: 1 preview
1280×824/48 samples (conferiu jacks/fenda com sprite da roda composto) +
ajuste final barato de veio/especular antes do render final. Medianas do
final × ciclo 3 (mesmas caixas): faixa `#6B3B1C`→`#6D3C1C`, lábio
`#693D22`→`#784422`, preta topo `#120D09`→`#17110D`, frente
`#2C1E11`→`#1F140A`; aprovados idênticos: painel `#29211A`, branca
`#E8D1BE`, fundo lateral `#382B22`/`#332820`. Sem push.

## Ciclo 5 (Otto, 27/12/2026) — perspectiva das rodas pitch/mod

Feedback do Gabriel (17h21 -03): rodas lindas, mas a cavidade está em
perspectiva e as rodas não — tortas em relação ao buraco. Desenho das
rodas aprovado e **intacto** (forma creme, estrias, tamanho); só a
projeção mudou. Fundo/iluminação (Luzia) e knobs/MODE/switches (Vera)
não foram tocados; `tools/render_assets.py` não foi editado.

**Diagnóstico medido** em `assets/fundo.png` (cena 1280×824; bordas do
vazio escuro, limiar <28, y de cena 545–635):

| Fenda | Borda esquerda | Borda direita | Largura | Extremidades |
|---|---|---|---|---|
| Pitch | x117,5→111,0 (dx/dy −0,072) | x136,5→130,0 (−0,072) | ~18,7 px constante | horizontais, y≈537,5 e ≈642,5 |
| Mod | x172,0→166,0 (−0,067) | x190,5→185,0 (−0,061) | ~18,7 px constante | idem |

A cavidade é um **paralelogramo inclinado ~4,0° da vertical** (topo
deslocado p/ a direita — placa horizontal à esquerda do eixo óptico da
câmera de 42°/220 mm), sem afunilamento de largura. A roda era uma
cápsula reta de lados verticais (face creme x16–49 constantes no
sprite): composta no destino atual, os vãos face↔fenda (px de cena,
y=555/590/625) eram pitch L −1/2/5 e R 8/5/3, mod L 0/2/5 e R 7/5/2 —
no topo a face encostava/invadia a borda esquerda e sobrava vazio à
direita; embaixo invertia. É o "torto" do feedback.

**Correção: cisalhamento (shear), não rotação.** Rotacionar inclinaria
as estrias e as extremidades; na projeção do fundo a direção
transversal da placa continua horizontal (extremidades da fenda
horizontais), então as estrias ficam horizontais e só o eixo longo da
roda inclina. `WHEEL_SHEAR = −0,065` px de sprite/px de sprite (slope
de cena −0,068 corrigido pela anisotropia destino 26×124 lógicos
×0,925 sobre a célula 64×320), em torno do centro da célula (y=160).
Implementado isolado na seção da roda de `tools/render_sprites.py`
(`apply_wheel_perspective()`, chamada por `render_wheel()` pós-render;
por célula, alpha premultiplicado, sombra desvanecendo nas bordas
laterais da célula p/ não clipar contra a borda direita no topo).
O asset atual foi gerado aplicando essa mesma função ao sprite
aprovado do ciclo 4, sem re-render — desenho, fase de estria (9 frames
64×320) e centro da face na célula preservados. Contrato do sprite
inalterado.

**Resultado** (composto sobre o fundo pelo mapeamento do editor,
vãos L/R em px de cena, y=555/590/625): pitch 2/4 · 3/4 · 3/5; mod
4/2 · 4/3 · 4/3 — vãos paralelos (variação ≤1 px ao longo do curso),
roda assentada na fenda. Evidência:
`docs/3d-rodas-ciclo5-antes-depois.png` (antes/depois 4×).

**Para o Ciro integrar/conferir** (não editei `PluginEditor.cpp`):
1. **Centro +1,3 px lógico em x** nas duas rodas (destino/bounds:
   pitch 80→81,3, mod 140→141,3). Sem isso a face fica ~1,2 px de cena
   à esquerda do centro da fenda (resíduo das âncoras d=−2,7..−4,2 já
   conhecido); o preview "depois" já inclui esse deslocamento.
2. **Ponto de referência**: acompanhar o shear —
   `dotX = centreX − 0,070 × (dotY − centreY)` (lógico), senão o ponto
   sai ~2,4 px do centro da face nos extremos do curso.
3. **Hit-test**: a faixa da fenda agora é inclinada; trocar o retângulo
   22×110 por `|x − cx + 0,070 × (y − cy)| ≤ 11` (e conferir o
   cruzamento com o DECAY, que continua acima da fenda MOD).

Nada a ajustar na cavidade do fundo: a geometria dela está coerente
(paralelogramo limpo, largura constante); o desalinhamento era só do
sprite. Sem push.
