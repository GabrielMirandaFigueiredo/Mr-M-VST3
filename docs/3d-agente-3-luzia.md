# Agente 3 (Luzia, fotógrafa) — materiais e luz do fundo 3D do Mr. M

Data: 27/12/2026. Base: geometria/câmera do Otto intactas
(`docs/3d-agente-1-otto.md`), especificação medida da Dora
(`docs/3d-agente-5-dora.md`), alvo visual mockup Exemplo 1.
**Contrato de alinhamento preservado**: nenhuma geometria nem câmera mudou;
o log de âncoras de todas as iterações é idêntico ao do Otto (painel
±4,7/−2,7 px, plaqueta −1,4/−2,3 px, fendas/jacks ≤ +3,9 px na cena
1280×824; resíduos estruturais conhecidos do Otto seguem os mesmos).

Entregas: `tools/render_assets.py` (materiais/luz novos),
`assets/fundo.png` 2560×1648 re-renderizado,
`docs/3d-fundo-preview.png` 1280×824.

Reproduzir:

```bash
blender -b --python tools/render_assets.py -- \
    --out assets/fundo.png --width 2560 --samples 96 --threshold 0.016
# (Blender 4.0.2 reinstalado em ~/workspace/tools-blender/ apos restart
# da VM apagar o binario e o 1o render final; caminho completo la)
# preview: --width 896 --samples 32 --threshold 0.04 (~2,5 min)
```

## Crítica do fundo do Otto (ponto de partida)

Medianas medidas no preview dele: faixa `#573B27` (alvo Dora `#6F381B`,
escura e dessaturada), painel `#161310` chapado (alvo `#241D19`),
plaqueta `#35312B` cinza fosca, brancas `#C6BCAE` frias/chapadas
(alvo `#F0D9BC`), feltro **vermelho visível** (Dora §1.4: sem faixa
vermelha), fundo quase preto em vez de gradiente quente, vinheta de
34% (acima dos 15–25% da Dora) e o remendo claro bege nas faces
internas das cheeks ao lado da faixa. O veio era regular/sintético.

## Materiais (parâmetros p/ a Vera casar os sprites)

Albedos são sRGB convertidos p/ linear no script (`srgb()`); luz quente
faz o resto — nada de luz assada no albedo.

### Madeira nogueira (`make_wood`, eixos x/y)

- Paleta (faixa/testeira/lábio): `#2E180B → #472612 → #7A4526` (base
  Dora) `→ #7E4A26 → #8A552E`, rampa deslocada (paradas
  0,08/0,40/0,66/0,86/0,97) p/ a mediana cair na banda escura.
  Cheeks externas um passo mais escuras (base `#4A2A14`), face interna
  ainda mais (base `#42240F`), tiras de perfil/carcaça idem.
- Veio: ruído 3D anisotrópico (mapping 1,5×13×13 no eixo x) **deformado
  por warp de baixa frequência** (±0,055, mata o período regular) +
  estrias finas alongadas (0,7×44×44, multiply até 0,45 nas linhas
  escuras) + manchas de cor avermelhado↔marrom-cinzento (multiply
  0,83–1,07 por canal) + **poros** pontilhados alongados (multiply até
  ~0,50 e bump 0,20/0,6 mm) + bump de veio raso (0,10).
- Acetinada: roughness 0,45–0,60 variando com o veio (bandas claras
  mais polidas), clearcoat 0,22 (coat roughness 0,30), specular 0,5.
  Reflexo quente e largo na testeira/faixa vem da chave + faixa de topo.
- Desgaste vintage determinístico: micro-riscos claros esparsos ao
  longo do veio (ruído esticado 2,5×240×240, limiar 0,93, mistura até
  30% p/ `#A97A4E`). Equipamento bem cuidado, sem sujeira.
- **Remendo das cheeks resolvido**: era wash especular em ângulo
  rasante (Fresnel do clearcoat) na face interna, não albedo claro.
  Face interna agora tem material próprio: roughness 0,68–0,80,
  coat 0, specular 0,12. Carcaça de preenchimento virou marrom-sombra
  fosco `#2A180D`.

### Painel preto (`make_panel`)

Grafite neutro `#1A1C1E` (um passo abaixo do `#232527` da Dora p/ não
virar cinza sob a chave quente — medido no P1), metallic 0,05,
roughness 0,70, specular 0,25, coat 0,03, **sheen quente 0,12**
(cor linear 0,30/0,20/0,13) p/ o degradê suave da chave sem especular
definido. Casca-de-laranja: Voronoi ~0,3 mm, bump 0,14/0,35 mm.
Variação tonal sutil ±10% p/ não ler chapado digital. Divisórias
`#554F45`, roughness 0,62.

### Plaqueta (`make_plaque`, continua em branco)

Metal escuro: base `#43474B`, metallic 0,90, roughness 0,17–0,34
variando com escovado horizontal fino (ruído 5×200×200 + bump 0,06),
coat 0,15. Renderiza quase preta com **brilho na borda/chanfro** sob a
chave — não é mais chapa cinza fosca. Texto continua por código.

### Teclas

- Brancas: 4 variantes de marfim (`#F2EEE3`, `#EFE9DB`, `#F4F0E6`,
  `#EDE3CC` — 1 em 4 levemente amarelada), distribuição determinística
  tecla a tecla, variação interna ±4%, roughness 0,30, coat 0,22.
- Pretas: `#141416`, roughness 0,30, coat 0,15, specular 0,18,
  micro-bump. Topo pega especular quente, frente fica quase preta.
- Feltro: marrom-preto `#1C130E` discreto, **sem vermelho**.
- Sombras entre teclas: reais, da chave (curtas, p/ baixo-direita).

### Fundo de estúdio

Ciclorama com gradiente radial quente: centro `#42362E` → meio
`#2E251F` → borda `#181210` (albedo), roughness 0,96; vinheta de
compositor **20%** (era 34%). Como o instrumento ocupa ~94% do quadro,
o fundo visível é só a franja lateral/inferior, perto do tom de canto
da Dora (`#2E2520`).

## Luz (p/ a Vera: direção, cor e sombras dos sprites)

AgX, exposição 0. Áreas (posição em m, origem = centro da frente do
teclado; cor RGB linear normalizada ≈ temperatura):

| Luz | Posição → alvo | Energia | Cor | Tamanho |
|---|---|---|---|---|
| Chave (softbox ~3600 K) | (−0,70, −0,60, 1,40) → (0, 0,18, 0,16) | 30 W | (1,0 / 0,71 / 0,45) | 0,75×0,50 |
| Preenchimento frio | (0,95, −0,85, 0,65) → (0, 0,18, 0,16) | 2,5 W | (0,78 / 0,85 / 1,0) | 1,0×0,7 |
| Faixa de topo (sheen testeira/faixa) | (−0,15, −0,20, 1,55) → (0, 0,34, 0,30) | 12 W | (1,0 / 0,78 / 0,52) | 1,2×0,25 |
| Bounce do teclado | (−0,25, −0,70, 0,85) → (0, 0,10, 0,12) | 42 W | (1,0 / 0,70 / 0,40) | 1,0×0,35 |

- Chave acima-frente-**esquerda**: sombras curtas e macias caindo
  **p/ baixo e levemente à direita** (knobs/rockers da Vera: deslocar
  a sombra ~15–25% do Ø p/ baixo-direita, penumbra larga).
- Preenchimento ~8% da chave em energia (efetivo ~25–30% nas faces
  frontais pela geometria): não achata, só abre lábio/frentes.
- **Bounce com light-linking só nas 26 teclas brancas**: sem ele, o
  marfim renderizava `#C8B8A6` (AgX + geometria); com ele, creme do
  mockup sem lavar painel/faixa. Vera: assumir brancas renderizadas
  ~`#E6D8C4` e pretas com topo especular quente sobre frente quase
  preta; highlight de tecla pressionada deve partir desse creme.
- Mundo: fundo quente escuro (0,035/0,026/0,020) × 0,25.

## Hex renderizados medidos × alvos da Dora

Medianas (PIL) em caixas fixas da cena, medidas no **final
2560×1648** entregue.
Caixas: faixa x400–800/y400–460, testeira x400–800/y30–60, painel
x400–800/y150–300, branca x500–700/y600–660, plaqueta
x1010–1110/y410–455, lábio x400–800/y730–780 (cena 1280×824).

| Superfície | Otto | Luzia final | Alvo Dora (mockup) |
|---|---|---|---|
| Faixa de madeira | `#573B27` | `#764022` | `#6F381B` |
| Testeira (face) | `#5A3B23` | `#65381C` | `#683216` |
| Painel preto | `#161310` | `#29231C` | `#241D19` |
| Tecla branca | `#C6BCAE` | `#E3D7C8` | `#F0D9BC` |
| Plaqueta | `#35312B` | `#1A1611` | preta acetinada |
| Lábio frontal | `#422918` | `#48210B` | ~`#421E0C` |
| Cheek interna esq. | `#7D6551` | `#5E3D28` | ~`#592B11` (sombra) |
| Fundo (franja esq.) | — | `#322216` | `#51443D`→`#2E2520` |

Leitura honesta: faixa/painel/testeira/lábio/cheek dentro de ~±8/255
do alvo; brancas ainda ~10–15/255 abaixo e menos saturadas que o
mockup; fundo visível é franja de canto,
mais escuro que o centro `#51443D` da Dora porque o instrumento cobre
o centro do gradiente.

## Iterações (5 previews 896×577, 32 samples, ~2,5 min cada)

1. **P1** — albedo Dora + exposição +0,25: overshoot. Madeira laranja
   `#8E4E29`, painel cinza `#3D342C`, veio lavado. Remendo bege e
   feltro vermelho já sumiram.
2. **P2** — exposição 0, chave mais zenital, painel `#1A1C1E` com
   sheen menor, paletas profundas: painel `#26201A` e testeira no
   alvo; faixa ainda clara `#834623`, brancas `#C8B8A6`.
3. **P3** — bounce geral no teclado + rampa deslocada: bounce lavou
   painel/faixa e quase não levantou as brancas; remendo persistiu
   (diagnóstico: wash rasante, não carcaça).
4. **P4** — bounce com light-linking só nas brancas, face interna sem
   coat/specular: faixa `#703D21`, painel `#26201A`, lábio `#421F0A`,
   remendo resolvido, brancas `#D9CDC0`.
5. **P5** — bounce 36 W mais quente, faixa de topo mirando a testeira:
   tabela acima. Ajustes finais sem novo preview (pequenos e
   previsíveis): bounce 42 W/(1,0/0,70/0,40), pretas com specular
   menor (topo estava tan demais pelo GI das brancas).
6. **Final** — 2560×1648, 96 samples adaptivos, threshold 0,016,
   sem denoiser (build), 36 min, conferido visualmente. (A 1ª
   tentativa a 144/0,01 morreu num restart da VM que também apagou o
   binário do Blender; reinstalei o 4.0.2 em
   `~/workspace/tools-blender/` e reduzi p/ 96/0,016 — adaptivo, a
   diferença é só grão fino nas sombras.)

## Lacunas honestas

- Veio ainda é procedural: bandas/estrias/poros irregulares e sem
  período visível, mas sem a figura "catedral"/flameado de uma tábua
  fotografada; a faixa lê como nogueira boa de render, não como foto
  macro de madeira. Textura pintada/gerada seria o próximo passo.
- Brancas ~10–15/255 abaixo do creme do mockup e pretas com topo
  especular um pouco largo (softbox grande); fechar isso pede luz
  mais dura ou pós, que brigaria com o resto da cena.
- Casca-de-laranja do painel é sutil a ponto de só aparecer em
  2560 px; em 1280 ela some (aceitável: serigrafia+knobs vão por cima).
- Plaqueta em branco continua dependendo do texto por código; se o
  texto "flutuar", vale sombra/relevo no desenho (a borda já brilha).
- Ruído residual sem denoiser nas sombras entre teclas e no fundo
  em 96 samples adaptivos — grão fino, fotográfico; subir p/
  144–256 samples custaria +50–170% de tempo.
- Perspectiva "tele" (240 mm) e demais resíduos de geometria são do
  contrato do Otto, mantidos de propósito.

## Ciclo 2 (Otto+Luzia, 27/12/2026) — materiais/luz pós-juízes

Medianas PIL no `assets/fundo.png` final (2560×1648), caixas da cena:

| Superfície | Antes (Heitor/Severa) | Depois | Alvo Dora |
|---|---|---|---|
| Faixa de madeira | `#713F21`–`#734021`, laranja à esquerda | `#69391C` | ~`#6F381B` |
| Testeira (face) | `#633619` | `#653618` | `#683216` |
| Painel livre | `#262019`–`#29231B`, ruído de lixa | `#29221A`, bump Voronoi 0,14→0,05, sheen quente 0,08 + coat 0,06 | ~`#241D19` |
| Branca (caixa c/ sombras) | `#E3D8CA`–`#E5D9CC` cinzenta | `#E9D6C5`; centro de tecla `#EEDDCE` | `#F0D9BC` |
| Preta (frente) | `#624F39` marrom-borracha | `#24190F` quase preta; topo com especular quente | quase preta |
| Plaqueta | `#191711` cartão chapado | `#18130E` metal acetinado c/ bisel e sombra | `#151517`–`#1C1C1E` |
| Fundo lateral/baixo | fresta `#2D1F13`, sem estúdio | `#35261A` lateral, `#291F16` baixo, gradiente radial + vinheta 15% | `#51443D`→`#2E2520` |
| Cheek esquerda | `#341909`–`#46220B` sem veio | `#40240D` com veio | ~`#592B11` em sombra |

Mudanças: madeira dessaturada/menos laminada (paleta base `#6B3E20`,
estrias/poros com contraste menor, veio mais fino e warp maior, coat
0,22→0,14, roughness 0,50–0,65; cheeks e lábio com paletas próprias);
brancas marfim quentes com 4 variantes tecla a tecla, lábio frontal,
vão 1,4 mm sobre leito escuro e sombra real das pretas (chave menor,
0,50×0,34 m); pretas com material de frente próprio quase preto;
painel sem lixa; fundo de estúdio radial com emissão parcial do
gradiente para ler nas bordas.

### Luz única (para Vera casar os sprites)

Chave softbox quente ~3500 K acima-frente-**esquerda**
(−0,85,−0,55,1,45 m → alvo 0,0,18,0,16; elevação ~55°, azimute ~35° à
esquerda do eixo da câmera), cor linear (1,0/0,68/0,42), energia 34
(=1,00). Sombras curtas/macias para **baixo-direita** (deslocar
15–25% do Ø). Faixa de topo quente 10 (=0,29, mesma família) p/ sheen
da testeira/faixa; preenchimento frio à direita 2,0 (=0,06, só abre
frentes); bounce 92 só nas brancas (light linking, 1,0/0,62/0,33).
AgX, exposição 0. Brancas renderizadas ~`#EEDDCE`, pretas topo
especular quente sobre frente `#24190F`.

## Ciclo 3 (Otto+Luzia, 27/12/2026) — materiais/luz pós-Severa ciclo 2

Medianas PIL no `assets/fundo.png` final (caixas da cena 1280×824):

| Superfície | Severa ciclo 2 | Ciclo 3 | Alvo Dora |
|---|---|---|---|
| Fundo topo (faixa visível) | sem estúdio | `#423329` | centro `#51443D` (atrás do instrumento) |
| Fundo lateral esq./dir. | `#322418` / `#16110C` assimétrico | `#372A21` / `#32271F` | radial `#51443D`→`#2E2520` |
| Fundo cantos | faixa preta | `#30241C` / `#2F231B` | `#2E2520` |
| Faixa de madeira | `#66391D` | `#6B3B1C` | ~`#6F381B` |
| Testeira | `#5F3416`, laje | `#603213`, face enxuta c/ topo que pega luz | `#683216` |
| Lábio frontal | `#211005` faixa preta | `#301606` madeira em sombra | ~`#421E0C` |
| Cheek esquerda | sem veio | `#5B3017` com veio e degraus | ~`#592B11` em sombra |
| Painel livre | ~`#2B221A` | `#2A221A`, topo `#2C241C`→base `#271F18` | ~`#241D19` |
| Branca (caixa c/ sombras) | `#EBD9C8` | `#E9D2BE`; centros `#F0DECF`–`#EAD4C2` | `#F0D9BC` |
| Preta (topo/frente) | morto / pá | `#150F0B` c/ especular quente / quase preta | quase preta c/ especular |
| Plaqueta | cartão c/ sombra-placa dura | `#1E1813`, sem placa: sombra real curta da chave | `#151517`–`#1C1C1E` acetinado |

**Estúdio**: gradiente radial quente **simétrico em coordenadas de
janela** (centro `#51443D` atrás do instrumento → bordas `#2E2520`
após a vinheta de 15% do compositor), emissão dominante para ler nas
bordas sem a assimetria da luz do ciclo 2; difuso minoritário preserva
a sombra de contato sob o gabinete. Respiro visível topo/laterais/baixo.

**Madeira**: veio mais presente sem laminar — estrias e poros com
contraste maior, warp de baixa frequência mais forte (±0,11, mata o
período regular), bandas mais largas, paleta um passo mais clara,
coat 0,18/roughness 0,48–0,62 (acetinada). Cheeks e lábio com paletas
próprias mais claras (não são mais tiras pretas).

**Plaqueta**: removida a sombra-placa retangular dura; peça levantada
0,8 mm da faixa projeta sombra real curta e macia da chave.
Metal acetinado (metallic 0,72, roughness 0,38–0,55, coat 0,08),
bisel de 3,5 mm, parafusos menores. Texto/versão continuam por código
(versão fora da plaqueta é decisão do Ciro, P0-6).

**Luz**: mesma chave única do ciclo 2; bounce do teclado centrado
(x −0,10) e mais quente/contido (80 W, 1,0/0,58/0,29) — brancas em
creme quente sem estourar nem gradiente esquerda→direita.

## Ciclo 4 (Otto+Luzia, 27/12/2026) — materiais pós-Severa/Heitor ciclo 3

Só acabamento reprovado; luz, fundo radial simétrico (`#382B22`/`#332820`
laterais medidos idênticos ao ciclo 3 no preview) e paletas aprovadas
intactos.

- **Madeira ondulada** (Severa P1: "veio em ondas horizontais regulares lê
  folheado"; Heitor, ao contrário, achou o veio calmo demais/sem poros —
  compromisso): só na família eixo-X (faixa/testeira/lábio), warp de baixa
  frequência ±0,11 → **±0,035** e distortion do grão 0,35 → **0,08**
  (parâmetros novos `warp_amp`/`distortion` em `make_wood`, default =
  ciclo 3, cheeks inalteradas). Estrias finas e poros **mantidos** (é o que
  o Heitor cobrou). Cor da faixa preservada: `#6D3C1C` no preview
  (ciclo 3 `#6B3B1C`, alvo Dora ~`#6F381B`).
- **Lábio escuro demais** (Severa: `#281305`, faixa quase preta; alvo
  ~`#421E0C`): paleta do `wood_lip` um passo mais clara
  (base `#54331A` → `#65401F`); na mesma caixa de medição, ciclo 3
  `#693D22` → ciclo 4 `#784422` no final (caixa inclui a aresta superior que pega
  luz; a face segue em sombra, só não é mais faixa preta).
- **Pretas** (Severa P1: topo morto `#140F0A`, frente marrom `#2F2012`;
  pedido: sutil): topo com especular quente mais presente (roughness
  0,17→0,14, coat 0,38→0,55 com coat_rough 0,22 p/ sheen largo em vez de
  ponto, specular 0,70, albedo `#17171A`); frente menos marrom (albedo
  `#060607` mais frio/escuro, roughness 0,62, specular 0,08 — menos
  bounce quente difuso). Mesma caixa: topo `#120D09` → `#17110D`, frente
  `#2C1E11` → `#1F140A` no final. Forma/largura/comprimento aprovados
  não mudaram.

Entregas ciclo 4: fundo re-renderizado nas settings do ciclo 3
(2560×1648, 96/0,016) — ver Otto ciclo 4 para medianas finais e o porquê
do render (jacks/fenda/madeira/pretas são do fundo, não do sprite).
Lacuna honesta: o veio da faixa acalmou (sem ondas regulares), mas segue
procedural sem figura de tábua; o topo da preta ganhou sheen sutil, não um
fio de luz duro — foi o "sutil" pedido, sem mexer na luz aprovada.

## Ciclo 4 adendo (Luzia, 27/12/2026 14h50) — luz/sombras cinematográficas

Pedido do Gabriel: "iluminação/sombras mais cinematográfica. Estou
sentindo falta de perceber sombras e uma iluminação intencional."
Refs novas: frontal `image-3bdc8d7d.png`, painel `image-13ccb98a.png`
(knobs com sombra baixo-direita), rocker `image-d6783c60.png` (sombra
forte no recesso, luz quente de cima-esquerda). Só luz/AO/fundo;
geometria, âncoras (log idêntico) e cores aprovadas intactas.

**Diagnóstico medido do antes**: painel sem sombra da testeira
(topo L37,3 = alto L36,8, chapado), degradê falso do material
(+12% no topo) apagando qualquer sombra, softbox grande
(0,50×0,34 m) com penumbra larga, ambiente alto (mundo 0,45 +
preenchimento) lavando recessos, bounce frontal deixando a frente
das brancas mais clara que o meio (L224 > L210, luz "de baixo"),
faixa sem sombra sobre o teclado (fundo das brancas L185).

**Fonte definida (Vera: casar os sprites nisto)** — uma chave quente
de estúdio anos 70, softbox **pequeno** acima-frente-**esquerda**:
(−1,05, −0,45, 1,35) m → alvo (0, 0,18, 0,16), 0,30×0,20 m, 46 W
(=1,00), cor linear (1,0/0,66/0,40) ≈3400 K. **Sombras curtas e
definidas para baixo-direita**, vetor de tela ~( +0,45, +1,0 ):
deslocar sombra de knob/rocker **20–30% do Ø p/ baixo-direita**,
núcleo de contato escuro encostado na base, penumbra ~⅓ do
comprimento; destaque no quadrante sup-esquerdo, inf-direito em
sombra. Apoios na mesma família: faixa de topo alinhada à chave
7,5 (=0,16, fio de luz testeira/faixa), preenchimento frio à
direita 1,2 (=0,03, só impede o preto fechado), mundo 0,45→**0,20**
(AO vira sombra real nos recessos). Bounce das brancas 80→68,
movido p/ cima-esquerda (−0,35,−0,65,0,85) e na cor da chave: a
faixa projeta sombra sobre o fundo das teclas sem estourar a frente.

**AO de recesso**: a testeira aprovada não avança sobre o painel,
logo não projeta sombra real nele (verificado por raio) — a oclusão
de contato entrou no material do painel: fator 0,58 na aresta
superior → 1,0 a ~32 mm abaixo, e 0,82 nas laterais junto às
cheeks; degradê falso reduzido (0,90→1,12 virou 0,97→1,03).
Serigrafia branca ganha contraste sobre o topo sombreado, não perde.

**Fundo**: radial com centro quente `#5C4736` (poça de luz levemente
cima-esquerda, x=0,485/y=0,56 da janela) → borda `#2E231B`, vinheta
15%→**22%** (faixa Dora 15–25%). AgX, exposição 0 — contraste vem de
direção/ambiente/vinheta, sem curva nova sobre cor aprovada.

Medianas PIL (caixas fixas cena 1280×824, L = luminância), antes →
depois (final 2560×1648, 96/0,016, 57 min; 3 previews 896):

| Medida | Antes | Depois | Leitura |
|---|---|---|---|
| Painel topo (sombra testeira) | L37,3 | **L32,8** (y70: L31,3) | sombra percebível, era chapado |
| Painel meio | `#2A221A` L35,1 | `#2B2219` L35,3 | cor aprovada preservada |
| Painel esq.→dir. | L36,1→30,1 | **L38,5→28,0** | direção de luz legível |
| Faixa | `#6D3C1D` L68,1 | `#6F3B19` L67,2 | no alvo Dora `#6F381B` |
| Faixa esq.→dir. | L75,7→61,3 | **L80,1→58,0** | modelagem, não faixa plana |
| Branca fundo/meio/frente | L184,8/210,3/223,6 | **L154,5/204,3/224,0** | sombra da faixa no fundo, frente sem estourar |
| Branca esq.→dir. (meio) | L219,7→214,6 | L221,7→211,2 | mesma direção da chave |
| Cheek esq./dir. | L64,8/52,4 | **L69,6/47,3** | volume lateral |
| Fundo esq./dir./topo/baixo | L44,3/41,0/54,4/36,5 | L40,7/34,2/51,2/36,8 | radial quente, cantos fecham |
| Contraste global p5/p95 | 19,5/221,3 | **17,7/221,4** | pretos mais fundos, brancas iguais |

Sombras novas legíveis no preview: pretas sobre as brancas
(baixo-direita, borda definida), faixa sobre o fundo do teclado,
topo do painel sob a testeira, plaqueta sobre a madeira, cheek
direita em sombra. Entregas: `tools/render_assets.py`,
`assets/fundo.png`+`fundo.jpg` (2560×1648) re-renderizados,
`docs/3d-fundo-preview.png` (1280×824, downscale do final).
Lacuna honesta: a sombra da testeira é AO de material, não
projeção — se um dia a geometria puder avançar a testeira sobre o
painel, a sombra real substitui o AO; o fundo das brancas ficou
mais tan (`#B59678`) na zona de sombra, que é o preço físico da
sombra da faixa com bounce quente.

## Ciclo 5 (Luzia, 27/12/2026) — iluminação mais visível e artística

Pedido do Gabriel sobre o estado aprovado: "A iluminação está bonita,
mas ainda modesta. Cabe deixar a iluminação um pouco mais visível e
artística para o usuário." Knobs e MODE aprovados **não** foram
alterados; geometria, câmera, âncoras (log idêntico ao ciclo 4) e
layout intactos. A direção da chave é a **mesma** do ciclo 4 adendo —
o que subiu foi o contraste do desenho de luz de estúdio anos 70, não
uma nova direção que brigasse com os sprites aprovados.

### O que mudou (só `tools/render_assets.py`: luz/AO/backdrop/plaqueta)

| Elemento | Ciclo 4 adendo | Ciclo 5 |
|---|---|---|
| Chave quente (mesma posição/alvo) | 46 W, 0,30×0,20 m, (1,0/0,66/0,40) | **52 W, 0,24×0,16 m, (1,0/0,64/0,38) ~3300 K** |
| Faixa de topo | 7,5 W, 0,90×0,18 m | **10 W, 0,75×0,12 m** em (−0,45,−0,05,1,60) |
| Rim frio atrás-direita | — | **4 W, (0,72/0,82/1,0), 0,55×0,12 m** em (1,50,0,70,1,55) |
| Preenchimento frio / mundo | 1,2 W / 0,20 | **0,9 W / 0,13** |
| Bounce das brancas | 68 W | **56 W** (a chave mais forte já levanta o marfim) |
| Poça do backdrop | centro `#5C4736` em (0,485/0,56) | **centro `#654C34` em (0,44/0,60)**, meio `#4E3B2C`, borda `#2A2018` |
| Vinheta | 22% | **24%** (teto da faixa Dora 15–25%) |
| AO de recesso do painel | topo 0,58, laterais 0,82 | **topo 0,42 (até ~40 mm), laterais 0,74** |
| Plaqueta | coat 0,08, roughness 0,38–0,55 | **coat 0,16, roughness 0,30–0,46** (glint de aresta) |

Leitura: fonte menor e mais forte = sombras com borda legível (pretas
sobre as brancas, faixa sobre o fundo do teclado, plaqueta sobre a
madeira); ambiente mais baixo = sombra vira sombra sem apagar a
serigrafia (o topo do painel escurece pelo AO, o meio quase não sobe);
faixa de topo estreita = fio de luz na testeira e na aresta superior
da faixa, como no mockup; poça quente deslocada para cima-esquerda =
halo de estúdio atrás da testeira/cheek esquerda caindo para o canto
inferior-direito, mesma origem percebida da chave; rim frio mínimo
atrás-direita só separa a aresta direita do gabinete do fundo (não
alcança a frente do painel, vem de trás).

### Parâmetros exatos para a Vera (switches; knobs/MODE não mexer)

- **Direção**: idêntica à aprovada — chave acima-frente-**esquerda**,
  posição (−1,05, −0,45, 1,35) m → alvo (0, 0,18, 0,16); sombras
  curtas para **baixo-direita**, vetor de tela ~(+0,45, +1,0).
- **Cor**: linear **(1,0 / 0,64 / 0,38)** (~3300 K, um passo mais
  quente que o ciclo 4); apoios na mesma família (topo
  (1,0/0,70/0,44) = 0,19 da chave).
- **Intensidade/contraste**: chave 52 = 1,00; preenchimento 0,02;
  mundo 0,13. Na prática, para os switches: sombra deslocada
  **25–35% do Ø/altura da peça para baixo-direita** (ciclo 4:
  20–30%), núcleo de contato bem escuro encostado na base, penumbra
  ~¼ do comprimento (antes ~⅓), destaque no quadrante
  superior-esquerdo um passo mais presente, inferior-direito em
  sombra mais funda. **Sem segunda sombra**: o rim é só um fio frio
  opcional de ~1 px na aresta superior-direita (cor (0,72/0,82/1,0),
  0,08 da chave) — se brigar com o sprite aprovado, omitir.
- Brancas renderizadas seguem ~`#EDDBCD` na frente; painel meio
  `#2F241B`, topo sombreado `#292017` — serigrafia branca mantém
  contraste.

### Evidências (medianas PIL, caixas fixas cena 1280×824, L=luminância)

Final 2560×1648, 96 samples adaptivos, threshold 0,016 (25 min);
3 previews 896×577/32 antes (P1 estourou faixa/painel e o rim criou
remendo claro na cheek interna direita; P2/P3 corrigiram energia,
posição do rim e da faixa de topo).

| Medida | Ciclo 4 | Ciclo 5 | Leitura |
|---|---|---|---|
| Painel topo / meio | L32,3 / 35,3 | **L33,3 / 37,7** | sombra do topo mais funda em relação ao meio (−4,4) |
| Painel esq.→dir. | L39,2→28,0 | **L41,6→30,1** | direção legível, sem lavar |
| Faixa esq./meio/dir. | L76,8/66,8/60,6 | **L86,2/75,6/69,3** | sheen/modelagem presentes, veio legível |
| Testeira topo | L60,8 | L62,0 | fio de luz mantido |
| Branca frente | `#EEDDD0` L223,7 | `#EDDBCD` L221,8 | sem estourar |
| Plaqueta | `#18130E` L19,7 | `#18130E` L19,7 | mesma cor, glint de aresta novo |
| Cheek esq./dir. | L69,1/48,3 | **L74,9/51,9** | volume + separação do fundo |
| Fundo esq./dir. | L40,6/34,2 | **L50,4/35,0** | halo quente à esquerda, queda à direita |
| Fundo topo-esq./baixo | L44,7/36,8 | **L51,8/39,2** | poça de luz percebível |
| Percentis L p5/p50/p95 | 18/38/222 | **20/41/220** | cena mais presente, brancas iguais |

Entregas: `tools/render_assets.py`, `assets/fundo.png` +
`assets/fundo.jpg` (2560×1648, JPEG q92 4:4:4) re-renderizados,
`docs/3d-fundo-preview.png` (1280×824, downscale do final). Nenhum
sprite/knob/MODE tocado por esta frente. Lacuna honesta: a faixa
ficou ~9 L mais clara que o ciclo 4 (é o "mais visível" pedido, na
direção do mockup, mas afasta do alvo Dora `#6F381B` no meio da
faixa); se o Gabriel achar que passou do ponto, o botão é um só —
chave 52→48 W — sem redesenhar nada. O remendo claro no topo da
cheek interna esquerda já existia no ciclo 4 (face de degrau que
pega a chave), só ficou um passo mais presente.

## Ciclo 5 (Luzia, 27/12/2026) — ícone final do standalone (conceito C refinado)

Após julgamento Tito (C recomendado) / Heitor (C 8,5/10) / Severa
(direção aprovada com ajustes), gerei os formatos finais — reversível,
sem push; Gabriel aprova no pacote final. Preview:
`docs/icone-final-preview.png` (512/64/32/16 fundos escuro/claro,
ampliados nearest e A/B vs conceitos A/B/C julgados).

**Desenho (C refinado):** garra menor e integrada — três cortes curtos
cruzando a borda painel/rodapé à direita, como assinatura (não o
quadrante gaming do preview); painel escurecido p/ mediana ~`#241E17`
(faixa-alvo `#241D19`–`#2F241B`); rodapé de nogueira um passo mais
escuro (mediana `#673C22`); glifo "Mr. M" limpo — causa dos arranhões
no arco do "r" era o `joint="curve"` do PIL em curvas densas; traço
agora é segmentos + círculos nas juntas, uma passada, sem gravação, e
"r" reforçado (haste mais alta, arco mais largo). Fio de aresta claro
p/ não fundir com fundo escuro (Severa).

**Variantes por tamanho** (`tools/render_icon_final.py`, ferramenta de
dev — CI não roda; assets finais commitados):
- ≥128: master completo c/ "YAGUARETÉ AUDIO"; 64: master sem texto
  (texto não lê ≤64 — Severa P0/Tito: só ≥128).
- 32/48: sem texto, logo 0,89 da largura, fundo liso, garra engrossada.
- 16/24: desenho dedicado — só "M" creme (traço 2,3 px em 16, altura
  ~10/16) + ponto laranja, fundo liso `#18130E`.

**Formatos em `assets/icon/`:** PNGs 16/24/32/48/64/128/256/512/1024;
`icon-macos-1024/512.png` full-bleed quadrados p/ máscara do Dock;
`mr-m.ico` multi (16–256, imagens distintas por tamanho);
`mr-m.icns` manual c/ chunks PNG icp4/icp5/icp6/ic07–ic14 (full-bleed);
`hicolor/<tam>x<tam>/apps/mr-m.png` 16–512 p/ Linux.

**Ligação:** CMake `ICON_BIG assets/icon/icon-512.png` +
`ICON_SMALL assets/icon/icon-32.png` no `juce_add_plugin` (vendor
Yaguareté preservado; JUCE gera .ico/.icns do executável/bundle —
conferir entradas no artefato do build, pois ele só recebe 2 imagens).
Windows (`MrM.iss`): `SetupIconFile` + `mr-m.ico` instalado em `{app}`,
atalhos e desinstalador com `IconFilename`. Linux
(`build-packages.sh`/`install.sh`): hicolor 16–512 no .deb
(`/usr/share/icons/...`) e no tar portátil; `.desktop` com
`Icon=mr-m` (deb e `~/.local/share/applications` no install.sh) —
validado com build falso + HOME temporário. macOS (`build-pkg.sh`):
bundle recebe o ícone via JUCE; script confere/avisa se faltar `.icns`
em `Contents/Resources` (não sobrescreve o bundle). Aceitação pendente
do Gabriel: screenshot real em taskbar/Dock/menu 16/32 após build.
