# Agente 2 (Vera, torneira de precisão) — sprites 3D dos controles do Mr. M

Sprites/filmstrips renderizados em Blender 4.0.2/Cycles (CPU, headless,
`use_denoising=False`, adaptive sampling threshold 0,02, máx. 128 samples),
fundo transparente, sombra projetada incluída no alpha (shadow catcher +
compressão de alpha, ver abaixo). Luz casada com a cena do Otto
(`docs/3d-agente-1-otto.md`): key quente acima-frente-esquerda, sombra
curta para baixo-direita, AgX exposição 0. Especificação visual da Dora
(`docs/3d-agente-5-dora.md` §4–6) e mockup Exemplo 1 como referência.

Reproduzir:

```bash
blender -b --python tools/render_sprites.py -- --samples 128 --outdir assets
blender -b --python tools/render_sprites.py -- --preview   # folha de contato
# um asset só: --only knob_seletor (etc.); knobs em modo teste 3 frames: --test
```

## Entregas

| Arquivo | Conteúdo | Tamanho |
|---|---|---|
| `tools/render_sprites.py` | script reproduzível (geometria procedural + materiais + luz + preview) | — |
| `assets/knob_continuo.png` | grade 7×7, quadros 192×192, 1344×1344 | 1,95 MB |
| `assets/knob_seletor.png` | idem | 1,81 MB |
| `assets/knob_frequency.png` | idem | 1,92 MB |
| `assets/rocker_{laranja,azul,branco,preto}_h.png` | 2 frames 180×84 lado a lado (360×84) | 23–26 KB cada |
| `assets/rocker_{laranja,azul,branco,preto}_v.png` | 2 frames 84×180 lado a lado (168×180) | 26–29 KB cada |
| `assets/roda.png` | 9 frames 64×320 lado a lado (576×320) | 235 KB |
| `assets/led_overload.png` / `assets/led_power.png` | 2 frames 64×64 (apagado/aceso) | 15 KB cada |
| `docs/3d-sprites-preview.png` | folha de contato: sprites sobre fundo escuro e sobre recorte do painel | 1,49 MB |

## Contrato de mapeamento (para o Ciro)

### Knobs

- Frame `i` (0–48, ordem por linha a partir do canto superior esquerdo:
  `col = i % 7`, `row = i // 7`, retângulo fonte
  `(col*192, row*192, 192, 192)`) corresponde ao ângulo
  `a = -135° + i * 5,625°` (a = 0 ponteiro para cima, positivo = horário
  visto de frente). Valor normalizado `v ∈ [0,1]` → `i = round(v * 48)`.
  Passo angular de 5,625°: em escala de design (knob Ø ≈ 46–56 px) o
  salto entre frames vizinhos é sub-pixel na borda; não precisa interpolar.
- Seletor de 6 posições igualmente espaçadas em 270° (−135/−81/−27/+27/
  +81/+135°): frames `0, 10, 19, 29, 38, 48` (erro angular ≤ 2,8°), ou
  interpolar (crossfade) entre frames vizinhos para ângulo exato.
- O corpo do knob ocupa x 37–155, y 35–160 px (corpo opaco, frame 24) do quadro de 192 (Ø = 62% da
  largura), centro visual em (96, 98) do quadro (centro geométrico 96, 96). Para desenhar com diâmetro
  de design `D` px: retângulo destino quadrado de lado `D / 0,62 ≈ 1,613·D`,
  centrado no centro do knob (o resíduo de centro é ≤ 2 px do quadro,
  ≈ 1% do destino — pode ignorar ou compensar com o centro medido).
- Os três tipos têm o mesmo preenchimento de quadro de propósito: quem
  manda no tamanho relativo é o layout. Razões da Dora para os bounds:
  FREQUENCY 1,00 · seletor 0,90 · contínuo 0,78.

### Rockers

- Horizontal: frame 0 = metade **superior** saliente, frame 1 = metade
  **inferior** saliente. Vertical: frame 0 = metade **esquerda** saliente,
  frame 1 = metade **direita** saliente.
- O vertical foi renderizado com o corpo girado 90° de verdade e a luz
  fixa (sombra continua caindo para baixo-direita). **Não girar o sprite
  horizontal no código**: a sombra giraria junto e ficaria incoerente.
- Corpo+moldura ocupam 99×41 px (horizontal, com moldura; centro (90, 41)) e 44×103 px (vertical; centro (38,5, 89)) do frame. Para corpo de design
  45×16 px: desenhar o frame horizontal em 90×42 px de design
  (vertical: 42×90), centrado no centro do controle. Se o layout usar
  outro tamanho de corpo, escalar proporcionalmente a partir daí.

### Roda pitch/mod

- 9 frames = fases de estria `k/9` de um passo (loop perfeito: frame 9 =
  frame 0 deslocado de uma estria). A forma do arco não muda, só as
  estrias rolam — é assim que a roda real lê na fenda.
- Mapear: `fase = frac(valor * voltas)`; `k = fase * 9`; desenhar frame
  `floor(k) % 9` e, para suavidade, crossfade com o frame seguinte por
  `frac(k)`. Sugestão de `voltas`: pitch bend (±1) → 4 voltas de fase no
  curso total (estria anda ~4 passos de cada lado); mod (0–1) → 6.
  Ajustar a gosto: é só velocidade visual da estria.
- Face da roda ≈ 34 px dos 64 do frame; para face de design de 13 px:
  desenhar o frame em ≈ 24,5×122 px de design, centrado no centro da
  fenda (centros do Otto: (126, 596) e (182, 596) da cena 1280×824).
  As extremidades já escurecem e somem no alpha (entrada na fenda);
  desenhar **sobre** a fenda do fundo, sem máscara adicional.

### LEDs

- Frame 0 apagado, frame 1 aceso (com halo no alpha). Aro Ø ≈ 38 px dos
  64 do frame; para aro de design de ~14 px, desenhar o frame em
  ≈ 24×24 px de design. OVERLOAD normalmente fica no frame 0 (lente
  escura quase preta, Dora §5.2); POWER no frame 1 com o instrumento ligado.

## Geometria

Unidades: knob com raio 1 (Ø = 2), plano do painel = XY, +Z para fora.
Câmera ortográfica inclinada 16° em relação ao eixo do knob (elipse
sutil, vendo um pouco da lateral inferior), idêntica para todos os
sprites. Grades renderizadas numa cena só (49 knobs de uma vez), com
posições compensadas pelo encurtamento cos(16°) para cada quadro cair
exato na grade de pixels.

- **Contínuo**: saia estriada (30 flautas, amplitude 1,5% do raio),
  altura 0,55·Ø, tampa de alumínio Ø 58% do total, ponto branco
  (Ø ≈ 6,6% do knob) na saia.
- **Seletor**: saia cônica quase lisa com facetamento sutil (24 facetas,
  0,6%) e ponta de gota na direção do ponteiro (+8,5% de raio), altura
  0,54·Ø, tampa Ø 38%, braço ponteiro triangular fino embutido da tampa
  até a borda da saia (largura na base ≈ 1/6 do raio), sem ponto.
- **FREQUENCY**: disco de alumínio Ø 64%, anel preto estriado estreito
  (36 flautas), altura 0,48·Ø, ponto branco no anel.
- Tampa cônica (ápice 0,055·Ø acima da borda no contínuo/FREQUENCY):
  é a conicidade que faz a normal varrer o softbox e produz o **cone de
  luz** do alumínio torneado.
- **Rockers**: corpo 2,0×0,72 (proporção 2,78:1 com moldura; corpo
  45×16 em design), emenda central em sulco, inclinação ±15° entre
  estados, moldura preta fina atrás, sem ponto. Cores (albedo):
  laranja `#DE641F`, azul vintage `#87AEBB` (meio da faixa da Dora),
  branco-creme `#E8E4DA`, preto `#1A1A1C`.
- **Roda**: arco de disco R = 4,4 unid., espessura 0,78, coroa leve,
  estrias ao redor da circunferência (passo de arco 0,16 unid. ≈ 3 px de
  design, amplitude 0,02), laterais descendo para a fenda.
- **LEDs**: aro metálico torneado + lente domo; OVERLOAD lente
  `#2A0D0B` apagada, POWER piloto vermelho escuro; acesos com emissão
  vermelha + halo radial no alpha.

## Materiais e luz

- **Baquelite**: `#1A1A1C`, roughness 0,50, specular baixo (0,25),
  coat 0,05 — acetinado, sem virar cinza sob a key.
- **Alumínio torneado**: metallic 1,0, base (0,64/0,62/0,59),
  roughness 0,30–0,38 modulada por anéis concêntricos procedurais
  (seno do raio em coordenadas de objeto, também em bump fraco) +
  anisotropia 0,65 com tangente circunferencial (UV u = ângulo).
- **Estúdio para reflexo** (o truque que faz o metal parecer torneado e
  não plástico cinza): shader de mundo com softbox quente em blob
  direcional (cima-esquerda-frente, direção (−0,42/0,42/0,80) em
  coordenadas do painel ≈ 37° da normal, casando com a key do Otto
  convertida para o painel), fill frio à direita, faixa de topo e piso
  escuro — visível **só para raios glossy** (Light Path). As area lights
  têm `visible_glossy=False`: sem isso a radiância da area light
  (≈ 37) esmaga o estúdio (≈ 3) e a tampa vira disco branco chapado.
- **Luz difusa/sombra**: key quente (1,0/0,80/0,58) acima-frente-esquerda
  + fill frio (0,72/0,80/1,0) à direita, mesmas cores do Otto; mundo
  difuso escuro quente. Sombra projetada curta para baixo-direita
  (deslocamento do topo do knob ≈ 0,55 unid. ≈ 28% do Ø, penumbra larga).
- **Alpha da sombra comprimido** em pós-processo (curva
  `a' = 255·(a/255)^1,9·0,80` para a < 250, mais janela elíptica por
  célula que zera a sombra antes da borda do quadro): o shadow catcher puro é
  escuro demais para o painel quase preto do fundo, onde o bounce da
  madeira/teclas dilui a sombra. O contato continua o ponto mais escuro
  e a cauda some antes da borda do quadro (sem costura visível).

## Iterações (resumo)

1. Knob contínuo isolado: saia alta demais, anel superior largo ("pneu"),
   alumínio arenoso (anéis com bump forte = moiré), sombra alpha 0,82
   cobrindo meio quadro.
2. Key mais frontal/pequena, tampa menor altura, anéis mais fracos —
   tampa ainda disco branco: a area light refletia direto no metal.
3. `visible_glossy=False` nas luzes → tampa preta: o `Normal` do shader
   de mundo aponta **contra** o raio; invertido o sinal, o estúdio
   apareceu. Blob estreitado e tampa cônica de verdade → cone de luz
   com quadrante claro cima-esquerda e oposto cinza, como o mockup.
4. Seletor/rockers/roda/LEDs: braço ponteiro enterrado na saia
   (corrigido seguindo a superfície), tilt do rocker 12°→15° e emenda
   mais funda para o estado ler, LED aceso rosa demais (emissão e halo
   reduzidos), roda clareada demais (albedo creme mais fechado).
5. Primeira folha de contato sobre o fundo denunciou costura quadrada
   da sombra nas bordas do quadro (alpha médio 26 na borda inferior) e
   tampa ainda branca demais em escala de design: blob estreitado
   (potência 22→30), piso glossy e fill reduzidos, roughness do
   alumínio 0,30–0,38, baquelite clareado um passo para separar do
   painel e janela elíptica no alpha da sombra. Re-render completo.

## Lacunas honestas

- **Grão residual** sem denoiser: a 128 samples adaptivos a saia de
  baquelite e o alumínio retêm grão fino visível a 100%. No uso real o
  sprite é reduzido ~2,6× (192 → ~74 px de destino a 2× do design), o
  que média o grão; se incomodar em tela grande, re-renderizar com
  `--samples 256` custa ~2× o tempo (~38 min para o conjunto completo a 128 samples no total).
- **Cone de luz idêntico em todos os knobs** de um tipo (mesma cena,
  só gira o knob): a Dora pede variar ângulo/intensidade do cone ±15°/
  ±10% por knob para não denunciar CGI. Aqui a variação vem só da
  rotação (ponto/braço) — tampas em ângulos iguais são clones. Variar
  exigiria 2–3 variantes de grade ou girar o estúdio por instância
  (quebraria o casamento de luz com a cena). Aceito como está; se o
  painel montado denunciar, gerar uma segunda grade com o blob girado
  ~10° e alternar por knob.
- **Ângulo de câmera 16°** é compromisso: o Otto implica ~28° entre
  câmera e normal do painel, mas isso achata demais o knob (elipse
  forte, lateral alta) e destoa do mockup, onde os knobs são quase
  redondos. A 16° a elipse é sutil e a lateral inferior aparece ~12%
  do Ø. Se o Ciro/Luzia acharem que o knob "flutua" no painel do fundo,
  o botão é `TILT_DEG` no script (re-render das grades).
- **Rocker azul** é o vintage pálido da Dora (`#87AEBB`), bem menos
  saturado que o azul do mockup — decisão da especificação, não erro.
- **Roda**: estrias perfeitamente regulares e sem desgaste; a fase roda
  mas o arco não se desloca (correto fisicamente). O encaixe exato na
  fenda do fundo (largura útil ~14 px de design) foi conferido no
  preview sobre o recorte, não no plugin montado.
- **LED aceso** tem halo pintado no alpha; sobre painel muito escuro lê
  bem, sobre madeira clara pode parecer névoa vermelha — usar só no
  painel.
- Sem desgaste/poeira nos controles (instrumento novo), consistente com
  o fundo do Otto.

## Ciclo 2 (27/12/2026) — correção pós-reprovação Heitor/Severa

Re-render completo a 128 samples (Cycles CPU, `use_denoising=False`,
85 min no total; knobs ~26 min por grade) após 3 iterações em folha de
contato sobre recorte do `fundo.png` em escala de design
(`docs/3d-sprites-preview.png` regenerada, seção "sobre o fundo" agora
em tamanhos de design reais: contínuo D44, seletor D50, FREQUENCY D55,
rocker 90×42, roda 25×108, LED 24).

**Contrato mantido**: quadros/grades/mapeamento e semântica de frames
idênticos ao ciclo 1 (knobs 7×7×192, rockers 180×84/84×180, roda
9×64×320, LEDs 2×64×64). **Única mudança interna**: corpo do rocker
2,0×0,72 → **1,92×0,84 (razão 2,29:1)**; nos bounds atuais do Ciro
(90×42) o corpo passa de 45×16 para ~44×19 px de design — nenhum
bound precisa mudar, só conferir a folga dos rótulos "ON". A janela
elíptica de sombra que o Ciro aplicava na carga dos knobs **pode sair**:
a sombra já nasce com alpha 0 na borda do quadro (medido abaixo).

### O que mudou e por quê

1. **Tampas de knob** (domo perolado com ponta): cone reto raso (~7°,
   platô central pequeno) em vez de domo de 0,11–0,13; blob glossy do
   estúdio largo e fraco (potência 30+48, intensidade ~5,6 → 14+34,
   ~3,5) com azimute deslocado p/ cima-esquerda; alumínio mais escuro/
   áspero e com variação sutil entre tipos (tom, roughness 0,28–0,39,
   frequência de anéis 130–200). Cone de luz deslocado, centro sem
   pico, luminância abaixo da tecla branca.
2. **Saia/ponteiros**: flautas largas (contínuo 24, FREQUENCY 30,
   amplitude 2,2–2,6% do raio; seletor 24 facetas a 0,9%), ombro alto
   (anel superior estreito), baquelite mais escuro (`#17171A`); braço
   do seletor refeito seguindo a superfície da saia até a borda, com
   linha fina sobre a tampa (o do ciclo 1 enterrava a metade externa
   e lia gotinha); ponto do contínuo/FREQUENCY maior (Ø ~8,6% do
   knob), mais claro, sobre o anel preto.
3. **Rockers** (barrinhas sem estado, 2,78:1): corpo 2,29:1, perfil em
   telhado com sulco central e inclinação de 15° — metade saliente
   quase paralela ao painel (clara), rente inclinada p/ longe da key
   (em sombra), emenda legível nos dois estados; albedos recalibrados
   p/ o renderizado cair no alvo (laranja vivo, azul vintage azulado,
   branco-creme, preto legível contra o painel).
4. **Rodas** (zíper cinzento): passo de estria 0,16 → 0,27 unid. de
   arco (~4,6 px na escala de uso), amplitude 0,020 → 0,034, onda
   assimétrica com sulco secundário (irregular sem quebrar o loop de
   fase de 9 frames), face larga creme/marrom claro, bordas laterais
   escurecendo na fenda, extremidades afundando e sumindo no alpha
   mais cedo. Coordenadas de objeto no material (o ciclo 1 usava
   `Position`, que é mundo e variava por frame na grade).
5. **Sombra projetada**: key mais frontal (deslocamento do topo
   ~20% do Ø do knob, uma direção só: baixo-direita), fill mais fraco,
   compressão de alpha mais forte (expoente 2,1 × 0,68) e janela
   elíptica por célula **também nos knobs e LEDs** (o ciclo 1 não
   passava `cell` p/ knobs — era a borda quadrada).
6. **LEDs**: emissão/glow reduzidos e avermelhados; piloto vermelho
   profundo, lente apagada quase preta.

### Medições do sprite final (frame central; luminância 0–255)

| Item | Ciclo 1 | Ciclo 2 | Alvo |
|---|---|---|---|
| Tampa contínuo: mediana / quadrante claro (sup-esq) / oposto (inf-dir) / centro | L118 / — / — / 96 (pico no domo) | `#928573` L135 / 174 / 98 / 113 | cone deslocado, < tecla branca (~L219) |
| Tampa seletor | L128, centro 101 | `#8A7D6B` L127, sup-esq 161, inf-dir 100, centro 111 | idem, variação entre tipos |
| Tampa FREQUENCY | L117, centro 93 | `#9A8D7A` L142, sup-esq 181, inf-dir 102, centro 118 | idem, a mais clara das três |
| Rocker laranja (mediana do corpo, frames 0/1) | `#BE561A`/`#BB561C` (região superior) | `#C56128` / `#CC6B35` | renderizado ~`#C5692E` |
| Rocker azul (mediana do corpo) | `#798D8D` no painel | `#778A8D` / `#809498` | ~`#7E9CA8` vintage |
| Rocker branco (metade clara) | cinzento | `#CDC3B6` L196 | branco-creme |
| Rocker preto (metade clara × rente) | some no painel | L74/51 × L32 | legível |
| Estado do rocker (ΔL metade sup. × inf., laranja) | f0: 104×90 (Δ14) | f0: 146×95 (Δ51); f1: 130×71 | estado legível sem zoom |
| Roda (centro; coluna na escala de design) | `#9D8D79` no painel, zíper | `#CBBDAC`; média L186, desvio 12,3, mín 142/máx 198 (estria legível a face ~13 px) | creme em fenda, estria irregular |
| LED POWER aceso (centro) | (237,118,98) rosa | `#A62E14` | vermelho profundo |
| LED apagado (centro) | — | `#38251D` (power) / `#34241D` (overload) | quase preto |
| Alpha na borda do quadro (todos os sprites) | média 7,8, pico 77 (knob contínuo) | **0,0 média e pico** | sem costura quadrada |
| Tamanho dos knobs | 1,81–1,95 MB | 1,53–1,62 MB | — |

### Lacunas honestas do ciclo 2

- O cone de luz continua idêntico entre knobs do mesmo tipo (variação
  só entre tipos, como pedido neste ciclo); variar por instância
  segue exigindo grades variantes.
- No rocker frame 1 (metade inferior saliente) o sulco central fica
  parcialmente escondido pelo ângulo da câmera; o estado lê pela
  banda clara + sombra inferior, menos pelo sulco que no frame 0.
- A roda continua sem ponto de referência (a fase de 9 frames só move
  a estria; um ponto fixo no sprite mentiria a posição).
- A mediana do corpo do rocker branco lê taupe (`#B9AD9E`) porque
  inclui a metade em sombra; a metade saliente é creme (`#CDC3B6`).

## Ciclo 3 (27/12/2026) — final, mirando a Severa + feedback do Gabriel

Verificação da afirmação dela na escala de uso real (knob contínuo
D40, rocker desenhado 90×42 com corpo 44×19): ela tinha razão no
close. As tampas do ciclo 2 ainda liam cone perolado com centro
brilhante a 40 px e a 300%, o ponteiro do seletor era haste clara
saindo do centro, e os rockers balançavam no eixo curto — sulco ao
longo do comprimento, vertical esquerda/direita (WHITE/PINK sem
correspondência com os nomes), estado fraco no frame 1. A razão
3,1:1 que ela mediu no painel grande não bate com o corpo 44×19 do
layout (2,32:1 de pegada; ~2,0:1 visual com moldura/parede), mas a
leitura de "barrinha sem estado" estava certa. Feedback do Gabriel
(13h, sobre o screenshot do ciclo 2: "muito bonito, porém os
switchers e os botões ainda não estão parecidos com o ideal") virou
prioridade máxima: formato/cores/inclinação/emenda/sombra/estado
conferidos contra o mockup Exemplo 1, a foto do equipamento real
(`image-fc2a4c7f.png`: azul cinza-azulado pálido, laranja
vermelho-vivo, emenda transversal) e a Dora §4–6, em close e na
escala de uso. Re-render completo a 80 samples (Cycles CPU, sem
denoiser — build sem OIDN, verificado), folha de contato nova em
`docs/3d-sprites-preview.png` (1680×6367): seção 1 em escala de uso
real sobre o fundo atual, seção 2 em zoom, seção 3 close grande
(4×) dos switches/botões p/ o Gabriel conferir de perto — MODE
MONO/POLY/UNISON, GLIDE/DECAY, WHITE/PINK e POWER nos dois estados.

### Contrato — o que muda (documentado, p/ o Ciro)

1. **Knobs: duas variantes por tipo.** `knob_<tipo>.png` (A) e
   `knob_<tipo>_b.png` (B), mesma grade 7×7×192 e mesmo mapeamento
   angular. Alternar A/B por knob (paridade estável da ordem de
   layout; FREQUENCY: detune2=A, detune3=B) p/ quebrar o clone.
   Falta o Ciro carregar os `_b` e incluí-los no CMake/BinaryData.
2. **Rockers: emenda transversal ao eixo longo.** Horizontal frame
   0 = metade **esquerda** saliente, frame 1 = **direita** saliente;
   vertical frame 0 = **superior**, frame 1 = **inferior**. Os
   números de frame do código atual continuam certos sem mudar a
   lógica: horizontal ON = frame 1 (direita, junto ao "ON"),
   WHITE (off) = frame 0 superior / PINK (on) = frame 1 inferior,
   POWER on = frame 0 superior, MODE ativo = frame 1 / inativo =
   frame 0. Só os comentários de `PanelSwitch::paintButton` e do
   MODE descrevem o eixo antigo.
3. Quadros/bounds inalterados: knobs 192 (corpo 62%), rockers
   180×84/84×180 desenhados 90×42/42×90, roda 9×64×320 desenhada
   26×124, LEDs 2×64×64. Corpo do rocker agora 1,92×0,78 unid.
   (pegada 44×18, ~44×20 visual com a parede saliente).

### O que mudou e por quê

1. **Tampas** (cone perolado com ponta, clones): domo suave e raso
   sem platô nem ápice (centro plano em cinza médio), blob glossy
   estreito e deslocado p/ cima-esquerda — o reflexo vira quadrante
   claro deslocado com oposto cinza escuro, não ponto central.
   Escovado radial (anéis + estrias azimutais em roughness/bump,
   textura sumindo no centro), borda escurecendo, 1–2 arcos de
   desgaste polidos por variante. Variantes A/B diferem em azimute
   do quadrante (~13°), intensidade (~8%), tom/roughness/anéis do
   alumínio, altura do domo e fase das flautas.
2. **Ponteiro/ponto**: braço do seletor triangular fino em prata
   envelhecida escura (metálico, roughness 0,46), nascendo na borda
   da tampa e afinando até a ponta na borda da saia — sem haste
   sobre a tampa, sem pirulito branco. Ponto do contínuo/FREQUENCY
   maior (Ø ~9,7% do knob), creme fechado, legível a D40. Saia:
   ombro inclinado (sem rosca plana larga), baquelite mais escuro
   e sem coat (lateral não lê cinza), flautas/facetas mais fundas.
3. **Rockers/switches/botões** (barrinhas sem estado; prioridade do
   Gabriel): corpo redesenhado no eixo longo — perfil em telhado
   com sulco transversal central, inclinação de 12°, metade
   saliente alta e quase paralela ao painel (clara), funda
   rebaixada a ~29° em sombra, plástico acetinado com coat leve e
   volume, gradiente de recesso no material (a funda escurece/
   embacia; reforço no frame 1, cuja funda fica do lado da key e
   clareava). Cores vintage recalibradas na foto real + mockup:
   laranja vermelho-vivo, azul cinza-azulado pálido (ΔL maior),
   branco-creme GLIDE/DECAY, preto neutro POWER legível contra o
   painel nos dois frames; WHITE/PINK vertical superior/inferior
   legível sem ler o rótulo; MODE usa os mesmos sprites (ativo
   laranja frame 1, inativo preto frame 0). Razão visual medida
   2,09–2,42:1, centro projetado compensado (±1 px sprite).
4. **Rodas** (zíper cinzento): coroa com curvatura (centro creme
   claro, bordas escurecendo p/ marrom de fenda, direita mais
   escura que a esquerda), estrias irregulares (amplitude varia por
   estria e ao longo da largura, sulco secundário), extremidades
   escurecendo, afunilando e sumindo no alpha sem corte quadrado.
   Face total ~14,6 px e creme (L>130) ~10,6 px na escala de
   desenho 26×124 (Dora: face ~9% do painel esquerdo, fenda ~13%).
5. **Sombra única coerente**: key/fill viraram luzes direcionais
   (sun com penumbra). As area lights dos ciclos 1–2 ficavam perto
   da cena e a sombra **girava conforme a posição do knob na grade
   7×7** (centroide da sombra de (48,69) a (153,97) no quadro);
   agora o centroide é idêntico nos frames (121,139 no contínuo),
   sombra curta p/ baixo-direita em todos os sprites, alpha 0 na
   borda de todos os quadros (medido).

### Medições do sprite final (luminância 0–255, medianas)

| Item | Ciclo 3 | Leitura |
|---|---|---|
| Tampa contínuo A: mediana / centro / quadrante sup-esq / inf-dir | 116 / 115 / 149 / 69 (ΔL 81) | quadrante deslocado, centro sem pico |
| Tampa contínuo B | 124 / 117 / 145 / 74 (ΔL 71); sup-dir 127 (A: 92) | quadrante girado ~13°, anti-clone |
| Tampa seletor A / B | 108 / 112 / 151 / 64 (ΔL 87) · 116 / 115 / 146 / 68 (ΔL 79) | idem, a menor das três |
| Tampa FREQUENCY A / B | 119 / 119 / 152 / 72 (ΔL 80) · 129 / 124 / 150 / 78 (ΔL 72) | a mais clara, sem estourar |
| Rocker laranja h (esq/dir, f0/f1) | 117/74 (ΔL 43) · 81/114 (ΔL 33), razão 2,23/2,14 | estado nos dois frames |
| Rocker azul h | 157/108 (ΔL 48) · 112/155 (ΔL 43) | ΔL maior, azul pálido vintage |
| Rocker azul v (sup/inf) | 157/88 (ΔL 68) · 121/155 (ΔL 34) | WHITE/PINK legível |
| Rocker branco h / v | 184/146 (ΔL 38) · 145/183 (ΔL 39) / 184/128 (ΔL 57) · 159/183 (ΔL 25) | GLIDE/DECAY creme |
| Rocker preto h / v (POWER) | 86/47 (ΔL 39) · 59/82 (ΔL 23) / 85/36 (ΔL 49) · 56/82 (ΔL 26) | saliente legível contra o painel |
| Roda (design 26×124) | centro L média 165, desvio 10,2; linha central 31→171→14 | curvatura + estria, bordas na fenda |
| Alpha na borda (todos) | 0,0 média e pico | sem costura quadrada |
| Tamanhos | knobs 1,47–1,60 MB ×6 (A/B); rockers 23–26 KB; roda 234 KB | +3 grades `_b` p/ o BinaryData |

### Lacunas honestas do ciclo 3

- Grão residual sem denoiser a 80 samples: visível no close 4× da
  lateral do rocker/saia; na escala de uso (redução ~2,7× nos
  knobs, 2× nos rockers) ele média. Se o Gabriel/Severa cobrarem
  no close, o ciclo 4 pode subir p/ 128 samples (~1,6× o tempo).
- A variação A/B quebra o clone entre vizinhos, mas knobs do mesmo
  tipo e mesma variante em ângulos iguais continuam idênticos —
  inerente a filmstrip; duas variantes foi o compromisso viável.
- O gradiente de recesso do rocker é assistência de material (AO
  pintado), não só física: sem ele o frame 1 (funda do lado da
  key) lia ΔL ~9–35; com ele, 23–43. A geometria (telhado+tilt+
  sulco) carrega a leitura de peça; o gradiente garante o estado.
- Roda sem ponto de referência (a fase de 9 frames só move a
  estria; ponto fixo no sprite mentiria a posição) e
  irregularidade da estria com período longo — o wrap do loop não
  é matematicamente perfeito, invisível a ~15 px de face.
- Integração pendente do Ciro: carregar variantes `_b` dos knobs
  (CMake + alternância A/B) e atualizar os comentários do eixo do
  rocker; nenhum bound precisa mudar e nenhum número de frame muda.

## Ciclo 4 (27/12/2026) — ajuste fino, só reprovados Severa/Heitor ciclo 3

Régua: Severa ciclo 3 (P0-3/P0-4) + Heitor P1 (tampa, GLIDE/DECAY) +
adendo da Dora §11 (números medidos). **Contrato intacto**: quadros,
grades, frames, bounds e semântica idênticos ao ciclo 3 (knobs
7×7×192 A/B, rockers 180×84/84×180, roda 9×64×320, LEDs não
re-renderizados — não estavam reprovados). Re-render a **128 samples**
(o grão a 80 cobrava no close 4×), folha de contato regenerada em
`docs/3d-sprites-preview.png` (escala real + zoom + close 4× dos
switches/MODE/GLIDE-DECAY/WHITE-PINK/POWER).

### O que mudou e por quê

1. **Rockers — palheta grossa de uma cor só** (lâmina fina bicolor):
   corpo refeito em loft de seções trapezoidais (base 0,80, face
   superior 0,56, centro 0,60 de altura, inclinação 10°, sulco
   transversal mais fundo). A parede frontal inclinada projeta
   ~25–30% da altura visual da peça, com sombra projetada mais
   presente (compressão de alpha 1,70/0,72) e fill frontal fraco só
   na cena do rocker p/ a parede ler a mesma cor um passo mais
   escura, não buraco preto. O escurecimento da metade funda caiu
   de 11–21% para 34–58% (linear) com ganhos de albedo por cor:
   estado por geometria + ΔL 24–33, mesma matiz nas duas metades
   (azul funda continua azul, B−R ≥24; GLIDE/DECAY creme quente,
   não laje cinzenta; preto POWER quente legível). Razão visual
   medida 2,27:1 (Dora §11.1: 2,1–2,3). MODE usa os mesmos sprites
   (volume de palheta; a razão 1,55–1,85:1 por segmento da Dora
   §11.3 é layout do Ciro — bounds atuais dão 2,27:1 por peça).
2. **Knobs — cone de alumínio torneado** (domo perolado + saia-donut):
   tampa em cone reto raso (perfil linear, platô central 3%),
   blob glossy reposicionado no eixo de reflexão do setor
   superior-esquerdo e cunha angular ancorada na direção da normal
   em espaço do painel (não gira com o knob; variante B +15°),
   anéis concêntricos 13–15 por tampa + estrias radiais sem estrela
   central. Tampa maior dentro da Dora (contínuo 62%, FREQUENCY
   68%, **seletor 40%** do Ø — faixa 38–42% — lendo disco), saia
   acetinada estreita com ombro curto, flautas 30/36 continuando
   pelo ombro (anel não lê donut liso), anel superior em recesso,
   seletor com facetas suaves. Ponteiro fino e ponto mantidos;
   A/B mantidos.
3. **Rodas — cilindro creme na fenda** (lagarta estriada): coroa
   achatada e face opaca ~14,2 px de design = ~74% do vazio de
   ~19,3 px da fenda nova do Otto ciclo 4 (sem moldura-trilho;
   faixa pedida 65–75%), centro creme claro com bordas caindo suave,
   estria com metade do contraste (amplitude 0,030→0,020 e passo
   0,285→0,24: 22–26 sulcos visíveis, irregulares), extremidades
   estreitando e escurecendo até sumir no alpha. Jacks são do fundo
   (Otto ciclo 4: arruela metálica Ø10,4/furo Ø5,4) — conferido o
   conjunto: roda e jack na mesma família de escala/cor.
4. **Samples 128** em todos os assets re-renderizados (grão do
   close 4× do ciclo 3 era a cobrança).
5. **Remodelagem pelas fotos do Gabriel (14h50, prioridade máxima)**:
   "os knobs são exatamente como coloquei nas fotos" — contínuo com
   ~10 relevos verticais fundos (cristas largas, sulcos estreitos),
   flange basal e linha branca descendo pela saia; seletor
   **chicken-head** de verdade (saia cônica larga, dorso alto, bico
   em cunha com linha branca, tampa de alumínio pequena 40%);
   FREQUENCY disco maior com 12 relevos e linha branca; tampa
   torneada com sulcos concêntricos marcados; baquelite glossy.
   Rockers: inclinação 13°, ΔL entre metades 38–42 e sombra/fenda
   em sombra deslocada p/ o lado fundo — ON/OFF inequívoco num
   relance, inclusive no pequeno. Luz mais cinematográfica: key
   mais forte e dura (7°), fill fraco, sombras intencionais.
6. **MODE com luz (feedback Gabriel 15h14)**: MONO/POLY/UNISON não
   são on/off — sem relevo de rocker. Novo sprite
   `assets/mode_botao.png` (2 frames 180×84, destino 90×42, corpo
   ~44×20 plano chanfrado): frame 0 = apagado fosco, frame 1 =
   aceso (emissão laranja + halo contido no alpha). Contrato p/ o
   Ciro: trocar o sprite por estado (selecionado=frame 1), texto
   por cima (creme no aceso, cinza quente no apagado); bounds/hit
   inalterados. Close dos três (um aceso, dois apagados) no preview.

### Medições do sprite final (luminância 0–255, medianas)

| Item | Ciclo 4 | Alvo (Dora §11 / Gabriel) |
|---|---|---|
| Rocker laranja (saliente × funda, f0/f1) | `#D7693C` L125 × `#A6400A` L82 (Δ43) · L122 × L80 (Δ42) | `#D46524` × `#A84A16` Δ29 — Δ maior p/ ON/OFF inequívoco |
| Rocker azul | `#94A9A9` L165 × `#678284` L125 (Δ40) · L163 × L123 (Δ40); B−R 21–31 | `#8FA9B1` × `#6E8B96` Δ29, azul nas duas metades |
| Rocker branco GLIDE/DECAY | `#E2D6C8` L216 × `#C0B09C` L178 (Δ38) · L215 × L179 | `#EFE3CE` × `#D3C3AC` Δ31, creme quente |
| Rocker preto POWER | L52 × L31 (Δ21) · L50 × L27 (Δ23) | `#38322B` × `#171512` Δ30 |
| Rocker razão/parede/sombra | bbox 96×43 = 2,23:1; parede frontal ~25–30% de H; sombra alpha mediana ~108, máx 199 | 2,1–2,3:1; parede 25–32%; sombra 35–50% |
| Tampa contínuo A (cunha × oposto) | `#C2B8AC` L185 × `#706962` L106 (Δ79) | cunha `#D8D2C8`–`#E8E0D2`, escuro `#6E6A64`, Δ85–110 |
| Tampa FREQUENCY A | L190 × L111 (Δ79) | idem, disco maior (68%) |
| Knobs relevos | contínuo 10 lobos, FREQUENCY 12, seletor chicken-head saia cônica + bico, linha branca lateral nos três | fotos do Gabriel 14h50 |
| Roda | face creme (L>150) 13,4 px design = ~69% do vazio de 19,3 px; centro `#D3C8BA` L201, bordas L193/176, estria Δp90−p10 = 9 | 65–75% da fenda; centro `#E6D7BC`, bordas `#CBB894`, estria Δ12–18 |
| MODE | frame0 apagado mediana `#251E19` L31 · frame1 aceso `#DA7349` L134 + halo | aceso × apagado, sem relevo on/off |
| Alpha na borda (todos) | 0,0 média e pico | sem costura quadrada |
| Tamanhos | knobs 1,46–1,64 MB ×6; rockers 23–27 KB; roda 225 KB; mode 25 KB | — |

### Lacunas honestas do ciclo 4

- A cunha da tampa tem assistência de material (fator angular pela
  normal), como o AO do recesso do rocker: sem ela o cone raso
  perdia o softbox e lia disco escuro (cunha L102) ou, com blob
  largo, disco branco perolado. A geometria (cone reto + blob no
  eixo) carrega a leitura; o fator garante ΔL e constância radial.
- Parede do rocker preto lê mais clara que o hex-alvo da Dora
  (§11.2 parede `#0E0D0B`): o fill que salva a parede azul/branca
  levanta a preta. Compromisso de uma luz só p/ as quatro cores.
- MODE: volume resolvido pelo sprite; razão por segmento e vão
  entre segmentos (Dora §11.3) dependem dos bounds do Ciro.
- Roda sem ponto de referência pintado no sprite (a fase de 9
  frames só move a estria; ponto fixo mentiria a posição — Dora
  §11.5 pede o ponto: se o Ciro desenhar por cima na posição do
  valor, fecha; no sprite, não).
- Clone residual A/B em ângulos iguais, inerente a filmstrip.

## Ciclo 5 (27/12/2026) — switches gangorra: PREVIEW p/ julgamento (render final pendente)

Fluxo aprovado pelo Gabriel 17h56: preview leve julgado por
Tito/Heitor/Severa **antes** do render final em qualidade cheia.
Knobs e MODE aprovados/congelados **não tocados** (md5 conferido);
rodas do Otto (`apply_wheel_perspective`, `assets/roda.png`) intactas;
`assets/rocker_*.png` ainda são os do ciclo 4 — nada sobrescrito.
Lidos: Dora §12, Luzia ciclo 5, Severa/Heitor ciclo 4,
`docs/checklist-visual.md`, `docs/referencia-medida.md` §2/§8.2/§9/§10
e as 7 fotos do Gabriel (924/a247/219/ecb/96a/8d8/487).

**Entrega do preview:** `docs/3d-switches-ciclo5-preview.png`
(1680×1960) — (1) escala de design sobre recorte do fundo novo da
Luzia (destino 90×42/42×90 + pequeno 0,65×), (2) zoom 3×,
(3) A/B novo × anterior ciclo 4 × foto do Gabriel (487/924/8d8).
Sprites do preview em `/tmp/vera5/` (128 samples; código já em
`tools/render_sprites.py`, seção rocker reescrita).

### O que mudou (só `tools/render_sprites.py`, seção rocker)

1. **Malha gangorra de verdade** (loft pelo perfil da Dora §12.1,
   `ROCKER_PROFILE`): topo pressionado quase paralelo ao painel,
   subida p/ **crista transversal a t=0,645** (62–68%), descida do
   braço levantado até a ponta ≈ altura do topo pressionado, face
   inferior diagonal com **vão triangular** sob a ponta levantada.
   Os dois estados são a **mesma malha espelhada** no eixo do
   balanço (crista 65% ↔ 35%); vertical = mesma peça girada 90° no
   plano e renderizada nessa orientação, luz fixa. **Sem metal,
   placa/moldura, pino ou parafuso** (moldura+fenda do ciclo 4
   removidas — só a parte colorida sobre o painel).
2. **Vão/sombra que denuncia o estado**: cunha de sombra/AO rente ao
   painel sob o braço levantado (alfa suave, interior em sombra
   profunda, nunca cor saturada) + sombra projetada do shadow
   catcher deslocada p/ baixo-direita sob a ponta levantada; sob a
   pressionada, só fio de contato. Janela elíptica de alfa apertada
   p/ a sombra não estourar o envelope aprovado.
3. **Cor por face** (Dora §12.4/referencia §8.2): subida p/ a crista
   é a faixa mais clara, descida do braço levantado escurece p/ o
   hex fundo (mesma matiz), parede da câmera um passo abaixo do
   topo, face inferior do vão em sombra profunda. Assistência de
   material como nos ciclos 3–4 (a luz sozinha inverteria o sinal
   no frame 0, cuja descida encara a key à esquerda); a luz
   recalcula entre frames, não espelha.
4. **Luz da Luzia ciclo 5 só na cena do rocker** (knobs/MODE/roda
   mantêm a aprovada deles): mesma direção (key acima-frente-
   esquerda, sombra p/ baixo-direita), cor da chave
   (1,0/0,64/0,38), fonte menor/contraste um passo acima, fill mais
   fraco, núcleo de contato escuro, penumbra contida. Sem rim frio
   (opcional mínimo — omitido p/ não brigar com o sprite aprovado).

### Contrato de frames p/ o Ciro (inalterado)

Frame **0 = primeira ponta levantada** (esquerda no horizontal,
superior no vertical), frame **1 = segunda ponta levantada**
(direita/inferior). ON = ponta levantada apontando p/ o rótulo:
horizontais ON = frame 1 (direita levantada, código atual certo);
WHITE = frame 0 (superior) / PINK = frame 1 (inferior),
`invertRaised` atual certo. **Aviso da Dora (§12.3): OSC.3 CONTROL
e POWER (verticais, "ON" embaixo) precisam de `invertRaised = true`
no editor** — hoje leem invertidos; sem isso a peça nova nasce com
ON trocado nesses dois. GLIDE/DECAY seguem o original (ON = direita
levantada), mesmo com o "ON" serigrafado à esquerda por falta de
espaço. Bounds/hit/destino (90×42, 42×90) inalterados.

### Medições do preview (128 samples, medianas PIL)

| Item | Preview ciclo 5 | Alvo |
|---|---|---|
| Opaco horizontal | 95×43, centro (90,44) | ciclo 4: 96×42 — dentro de ±2 |
| Alfa horizontal (α>10) | 103–107×49 | ciclo 4: 98–100×49 — altura igual, largura +5–7 de cauda fraca de sombra |
| Opaco vertical | 40×100–105 | ciclo 4: 45×99–100 — mais estreito (sem moldura) |
| Crista (pico de luminância) | f1 @0,61 · f0 @0,35–0,38 | geometria @0,645/0,355; faixa 0,62–0,68 / 0,32–0,38 |
| Azul pressionado × descida | `#799291` L137 × `#4D696A` L96 (Δ41) · f0 Δ33 | Dora §11.2 Δ29, azul nas duas faces |
| Laranja | `#D06037` L120 × `#A03606` L73 (Δ47) · f0 Δ34 | Δ29, sem neon |
| Branco GLIDE/DECAY | `#E0CCB9` L204 × `#C9B097` L176 (Δ28) · f0 Δ23 | Δ31, creme quente |
| Preto POWER | f1 Δ27 · f0 mais fraco (pressionado à direita, longe da key) | leitura por crista+vão+cunha, não clarear |

### Lacunas honestas do preview (p/ os juízes)

- Parede inferior ainda lê faixa escura granulada no zoom 3×
  (grão de Cycles sem denoiser na área em sombra); render final
  sobe samples/threshold só nos rockers (barato: ~11 s/sprite a 128).
- Alfa horizontal 5–7 px mais largo que o ciclo 4 na cauda fraca
  da sombra (α>10); opaco e altura do alfa dentro do envelope.
- Vertical opaco 40 px de largura contra 45 do ciclo 4 (a moldura
  removida era parte da largura antiga); comprimento e centro ok.
- Preto frame 0 é o estado mais fraco dos oito; se os juízes
  cobrarem, reforço é na cunha de sombra/crista, não na cor.
- Vão exagerado um passo (0,18 L contra 0,12–0,16 L da Dora §12.1)
  porque a câmera de 16° comprime Z por sin16°; sem isso o vão
  some na projeção. Registrado no código.

**Pendente:** veredito Tito/Heitor/Severa neste preview → ajustes →
render final em qualidade cheia p/ `assets/rocker_*.png` + folha
A/B do mesmo switch alternando estado (Dora §12.5.6) + preview
geral regenerado. Sem push.

## Ciclo 5b (27/12/2026) — correção do preview switches pós-julgamento

Tito/Heitor/Severa **não liberaram** o render final do preview ciclo 5.
Correção feita só em `tools/render_sprites.py` (seção rocker + 2
infraestruturas abaixo), re-preview leve em
`docs/3d-switches-ciclo5-preview2.png` (azul+preto+branco, h/v,
isolados em design + 0,65× + zoom 3× + A/B do mesmo switch alternando
f0/f1/f0/f1 com overlay). Sprites do re-preview em `/tmp/vera5b/`
(192 samples). **Render final NÃO feito** — aguardando novo julgamento
rápido; `assets/rocker_*.png` seguem ciclo 4, knobs/MODE/rodas/fundo
intactos (md5 conferido), sem push. Laranja não entrou no re-preview
(escopo pedido), mas recebe os mesmos parâmetros de código e será
medido no render final se liberado.

### Causas encontradas e correções

1. **Salto do vertical era `sensor_fit` AUTO**: cena em retrato
   (168×180) usa `ortho_scale` como altura → zoom 180/168 = 1,071×
   (centro 6 px, comprimento 105×100). `setup_camera` agora fixa
   `sensor_fit='HORIZONTAL'`; cenas paisagem/quadradas (knobs, roda,
   MODE, LED) não mudam. Resíduo de projeção da câmera inclinada
   (z·sin16° alonga/encurta o comprimento conforme a ponta levantada)
   compensado com escala no eixo do comprimento por frame
   (0,980/1,041) + `dy` por frame.
2. **Vão/sola**: cunha do vão virou emissão escura lisa
   (RGB ~16/12/8, sem grão de Cycles), só sob a ponta levantada
   (t ≥ 0,50, zerando em X≈0,50, sem passar da ponta — era t=1,05 que
   estourava o alfa), com extensão p/ o lado da câmera no horizontal
   e p/ a direita da tela no vertical (cunha projetada acompanhando a
   ponta levantada também nas verticais). Parede da câmera mantém a
   matiz (fator por cor, contato confinado a fio junto ao painel,
   coat/especular baixos — era o reflexo rasante do estúdio que fazia
   a parede ler cinza-oliva granulada e, no preto, mais clara que o
   topo). Parede de trás escura (mata o fio de metal L104 do vertical).
   Sombra projetada mais contida (só fio de contato sob a pressionada)
   + janela **retangular** do envelope aprovado no pós-processo (a
   elipse antiga cortava a cunha no canto da ponta e deixava a cauda
   lateral estourar). Pixel quase preto (cunha/sombra) tem teto de
   alfa 240 e passa pela janela: sombra não infla o bbox opaco.
3. **Preto POWER**: leitura por crista (fator 2,30) + subida (1,45) +
   aresta do ombro + cunha, descida funda (0,18), parede/especular
   baixos e mundo sem blob frontal só na cena do preto. Ganho de
   albedo 1,55 só p/ o renderizado cair no saliente alvo `#38322B`
   da Dora — cor não clareada além do alvo.
4. **Face/topo**: perfil com topo pressionado **plano** (z const
   0,00–0,30 L), subida **reta** (estações colineares), crista
   geométrica 0,645 e pico de luminância medido 0,638–0,649 no f1
   (0,340 no f0), `auto_smooth` 18° (42° arredondava em concavidade
   mole), ΔL de face por rampa de material + luz recalculada.
   Azul: albedo −R/+B (`#5798C2`) p/ B−R ≥ 25 na face clara sem mudar
   o L. Roughness acetinada da referência (0,38–0,50).

### Medições do re-preview (192 samples, PIL, `/tmp/vera5b/`)

| Item | Ciclo 5b | Pedido |
|---|---|---|
| Opaco horizontal (8 estados h) | 94×43, centro (89,5; 44,0) idêntico f0/f1 | 95±1×43±1 |
| Alfa horizontal | 98×46 | ≤102×49 |
| Opaco vertical | 39×96 (f0) / 39×98 (f1), centro x=42,0–42,5, y=89,5/90,5 | centro ±1 px, comprimento 95–100 |
| Alfa vertical | 45×97 / 45×98 | envelope girado ~49×98±2 |
| ΔL terços h (f0/f1) | azul −32/+37 · branco −30/+34 · preto −21/+22 | ≥20–30 nos oito |
| ΔL terços v (f0/f1) | azul −29/+38 · branco −25/+34 · preto −24/+26 | idem |
| ΔL terços 0,65× (h/v, pior caso) | preto −22/+26 h, −25/+28 v; demais ≥30 | legível no pequeno |
| ΔL face topo pressionado×descida | azul 34/38 · branco 30/34 · preto 23/26 | 25–35 (preto por crista/cunha) |
| Crista (pico luminância) | f1 0,638–0,649 · f0 0,340 | 0,62–0,68 / espelho 0,32–0,38 |
| Azul face clara | pressionado RGB 107/142/149, B−R=42; parede 81/103/109, B−R=28 | B−R ≥25, parede com matiz |
| Parede × topo | azul L~99×136 · branco 186/165/142×208 · preto L~30×41 | um passo abaixo, mesma matiz |
| Cunha do vão | alfa abaixo do corpo: mediana 89–99 sob a levantada × 0–4 sob a pressionada; RGB 16/12/8 liso | triangular escura só sob a levantada |
| Aresta vertical × centro | preto 52–54×41–42 (era 104×38) · azul 117–123×133–136 | sem fio de metal |
| Faces de extremidade | segmento pressionado:levantado 0,645:0,355 = 1,82:1; faixa da face no vertical ~6,4×2,6 px | ≥1,6:1 |

### Lacunas honestas do re-preview

- Grão residual na parede em sombra a 192 samples (desvio de L na
  parede azul 6,4, metade dos 11,8 do preview 1): render final sobe
  p/ ~512 samples só nos rockers (barato, ~15 s/sprite a 192) com
  threshold 0,006 já no código. A distribuição do escuro (cunha só
  sob a levantada) já está no preview; o grão é o que samples tratam.
- Largura opaca vertical 39–40 px (W/L ≈ 0,40): é a largura pura da
  peça; no horizontal os 43 px incluem a projeção de z. Alargar a
  peça estouraria a altura horizontal aprovada (43±1). Heitor já
  aceitava 40; declarado p/ o julgamento.
- Preto f0 horizontal é o estado mais justo (ΔL terços −21, face 23):
  acima do piso 20, sem folga grande. Reforço adicional seria na
  cunha/crista, não na cor.
- Compensação de comprimento do vertical é escala de ±2–4% no eixo
  do comprimento por frame (a malha é a mesma; compensa a projeção
  da câmera inclinada p/ o salto sumir ao alternar).

**Pendente:** novo julgamento rápido Tito/Heitor/Severa neste
re-preview → se liberado, render final das 4 cores h/v (~512 samples)
p/ `assets/rocker_*.png` + folha A/B final + preview geral. Contrato
de frames inalterado; OSC.3 CONTROL e POWER seguem exigindo
`invertRaised = true` no editor (Ciro). Sem push.

## Ciclo 5 FINAL (27/12/2026) — render final dos switches gangorra

Liberado por Tito, Heitor (8,5/10) e Severa a partir do re-preview 5b.
Render final a **512 samples só nos rockers** (threshold 0,006 já no
código; ~38–42 s/sprite) para `assets/rocker_{laranja,azul,branco,
preto}_{h,v}.png` (2 frames cada; h 360×84, v 168×180). Laranja
incluído com os mesmos parâmetros do 5b e medido abaixo. Folha final
em `docs/3d-switches-ciclo5-final.png` (design + 0,65× sobre recorte
do fundo, zoom 3×, A/B do mesmo switch alternando f0/f1/f0/f1 +
overlay nas 4 cores h/v, novo × ciclo 4 × fotos 487/924/8d8 do
Gabriel) e preview geral regenerado (`docs/3d-sprites-preview.png`,
rótulos corrigidos p/ "levantada"). Sem push.

**Congelados conferidos por md5 antes/depois (idênticos):** os 6
knobs A/B, `mode_botao.png`, `roda.png`, `fundo.png`/`fundo.jpg` e
os 2 LEDs. Só os 8 `rocker_*.png` mudaram.

### P1 da Severa — ajuste fino de cor (sem recolorir fora do aprovado)

Testado a 128 samples antes do final (medição calibrada: reproduziu
exato os 106/142/149 do azul e 55/38/24 do preto dela no 5b):

1. **Preto marrom demais:** albedo `#28231E` → `#25282B` (levemente
   frio, compensa a key quente). Face pressionada final
   **52/45/38, R−B=14** contra alvo `#38322B` (56/50/43, R−B=13) —
   era R−B=31 chocolate. Valor um passo abaixo do alvo (L46×50),
   sem clarear além do aprovado; ΔL até melhorou (terços h
   +25/−28, era +22/−26).
2. **Azul escuro/saturado vs ciclo 4:** albedo `#5798C2` → `#5F9CC4`
   e ganho 0,95 → 1,10. Face final **123/153/157, L144, B−R=34**
   (era 106/142/149, L132, B−R=42) — um passo na direção do ciclo 4
   (`#94A9A9`, L165) e do saliente-alvo `#8FA9B1`, mantendo B−R≥25
   na face e B−R=29 na parede. Conferência final lado a lado segue
   sendo no painel montado (ressalva da Severa).

### Medições finais (512 samples, PIL, medianas)

| Item | Final | Pedido/alvo |
|---|---|---|
| Opaco horizontal (8 estados) | 94×43, centro (89,5; 44,0) idêntico f0/f1 | 95±1×43±1, sem salto ✓ |
| Alfa horizontal | 98×46 | ≤102×49 ✓ |
| Opaco vertical | 41×96 (f0) / 41×97–98 (f1), centro x=44,0, y 89,5→90,0–90,5 | centro ±1 px ✓ |
| Alfa vertical | 45×97 / 45×98 | envelope girado ~49×98±2 ✓ |
| ΔL terços h (f0/f1) | laranja +35/−41 · azul +33/−37 · branco +30/−34 · preto +25/−28 | ≥20–30 nos oito ✓ |
| ΔL terços v (f0/f1) | laranja +33/−42 · azul +30/−38 · branco +28/−34 · preto +27/−30 | idem ✓ |
| ΔL face pressionado×descida h | laranja 36/42 · azul 34/39 · branco 30/33 · preto 26/30 | 25–35 (laranja acima, sem neon) ✓ |
| Crista h (pico luminância) | f0 0,333–0,344 · f1 0,645–0,656 | 0,32–0,38 / 0,62–0,68 ✓ |
| Face pressionada | laranja 209/90/41 L120 · azul 123/153/157 B−R34 · branco 225/205/187 R−B38 · preto 52/45/38 R−B14 | famílias aprovadas; preto ≈ `#38322B` |
| Cunha do vão h | 76–95 px escuros (RGB~16/12/9) sob a levantada × **0** sob a pressionada (laranja/azul/branco) | triangular escura só sob a levantada ✓ |
| Grão da parede (resíduo alta frequência, sd) | azul 5,3→**2,9** · branco 4,7→**2,4** · preto 3,1→**1,4** (192→512 samples); laranja 3,1 (preview1 128: 6,1) | grão some no zoom — caiu ~metade; faixa lê parede lisa na folha |
| Alfa na borda (8 sprites) | máx 0 | sem costura ✓ |
| Tamanhos | 18–21 KB cada | — |

### Contrato p/ o Ciro (inalterado do 5b)

Frame **0 = primeira ponta levantada** (esquerda/superior), frame
**1 = segunda levantada** (direita/inferior); bounds/destino
90×42 e 42×90 inalterados, nenhum bound/hit muda. **Pendente do
editor: `invertRaised = true` em OSC.3 CONTROL e POWER** (verticais
com "ON" embaixo), senão a peça nova nasce com ON trocado nesses
dois. Arquivos p/ integrar: os 8 `assets/rocker_*.png` novos (mesmos
nomes/dimensões — BinaryData não muda). Reproduzir:
`blender -b --python tools/render_sprites.py -- --only rocker_<cor>_<h|v> --samples 512 --outdir assets`.

### Lacunas honestas do final

- Grão residual de parede a 512 samples é ~metade do 5b, não zero
  (sem denoiser no build); no zoom 3× da folha lê textura fina de
  plástico, não sola granulada. Se os juízes ainda cobrarem, o
  próximo passo é denoiser/samples, não geometria.
- Azul final continua um passo mais escuro que o ciclo 4 (L144×165
  na face) — foi "um passo", não igualar: a face da gangorra não é
  a saliente da palheta. Julgamento é no painel montado.
- Preto h f0 segue o estado mais justo (ΔL terços +25, face 26),
  acima do piso 20 com folga maior que no 5b (+22/23).
- Largura opaca vertical 41 px (inclui cunha α240) — dentro do
  aceito pelos três juízes no 5b.

## Ciclo 5 — correção final pós-rodada integrada (Severa P0) — PREVIEW p/ julgamento

Severa reprovou a rodada integrada (1 P0): ON/OFF dos gangorra
horizontais não lê no painel montado — cunha de sombra sob a ponta
levantada some contra o painel escuro (2,7% dos pixels mudam ao
inverter todos os booleanos; mediana azul idêntica nos estados).
Heitor concordou parcialmente (switches 7,5 montados). Correção
focada, sem mexer em knobs/MODE/rodas/fundo/tamanho do corpo:
**preview em `docs/3d-switches-ciclo5-preview3.png`** (antes ×
depois f0/f1 sobre recorte do painel montado `painel-v0.7.2-3d.png`,
design + 0,65× + zoom), sprites de preview a 128 samples em
`/tmp/vera5f/` (azul/laranja h, preto v). **`assets/rocker_*.png`
NÃO sobrescritos** (md5 conferido) — render final só após julgamento
rápido, pelo fluxo do Gabriel. Sem push.

### Causa medida

A cunha existia no sprite isolado, mas no montado era zero: faixa
abaixo do corpo em design L34 (= painel) nos três terços, nos dois
frames. Três esmagamentos somados: extensão da cunha de só 0,11
unid. (~2,5 px de design abaixo do corpo), compressão de alfa da
sombra (2.35, 0.45) levando o alfa mediano da sombra a **58**
(knobs: 166) e a janela do envelope cortando a borda inferior.

### O que mudou (só `tools/render_sprites.py`, seção rocker)

1. **Cunha projetada presente baixo-direita, como a dos knobs:**
   extensão 0,11→0,26 unid. (h) / 0,22→0,30 (v, p/ a direita da
   tela), ponta projetada até t=1,04 com fade, rampa de alfa mais
   rápida até núcleo 0,99, compressão de sombra (2.35, 0.45)→
   (1.45, 0.88) e janela um passo maior p/ baixo-direita dentro da
   célula destino. Triangular só sob a levantada; sob a pressionada
   segue fio de contato (terço pressionado L~23 × levantado L13,5).
   Sem moldura/base: é sombra sobre o painel, "ON" serigrafado
   continua legível no recorte montado.
2. **Azul p/ a família da foto/ciclo 4:** albedo `#5F9CC4`→`#5E96B8`,
   ganho 1.10→1.42. Face pressionada **134/160/162** (B−R=28,
   G=B−2) × antes 123/153/157 (montado 117/148/154, G≈B
   verde-azulado) e alvo `#8FA9B1`/ciclo 4 `#94A9A9`; ΔL de face
   pressionada × descida ~30, sem perder.
3. **Preto POWER escurecido sem perder leitura:** crista 2.30→1.75,
   subida 1.45→1.28, aresta 0.30→0.22, descida 0.18→0.24, ganho
   1.55→1.45. Pressionada ~50/43/37, levantada/descida 22–31 —
   sem o bicolor cinza/preto montado e sem fio de metal.

### Critério de aceite medido (preview, composto sobre painel L34)

| Item | Antes | Depois |
|---|---|---|
| Cunha faixa abaixo do corpo (design, terços) | L34/34/34 nos dois frames | f0 13,5/14/22 · f1 23,7/14,1/13,5 — ΔL cunha × painel ~20, × pressionada ~9 |
| Flip isolado azul (célula destino 90×42, >20 níveis) | 16,5% design · 18,3% 0,65× | **18,7% design · 19,3% 0,65×** |
| Flip isolado laranja | 19,2% · 19,9% | **21,2% · 21,9%** |
| Flip isolado preto v (42×90) | 13,6% · 13,1% | **14,6% · 13,7%** |
| Azul face pressionada | 123/153/157 | 134/160/162 (alvo `#8FA9B1`) |

Referência da Severa: inverter **todos** os booleanos mudava 2,7%
do recorte MIXER/MODIFIERS/OUTPUT/POWER; agora **um** switch
isolado muda 19–22% da própria célula em design e 0,65×, com a
cunha trocando de lado — leitura inequívoca no recorte montado
(folha preview3), não só no sprite.

### Ressalvas honestas

- Envelope da sombra cresceu dentro da célula destino: alfa h
  102–104×55 sprite (antes 98×46), opaco 96×43 (antes 94×43; +2 px
  são a ponta da sombra, centro do opaco anda 1 px de design entre
  frames). Corpo, bounds e hit inalterados.
- No POWER vertical a cunha projeta p/ a direita e encosta na
  cheek de madeira; no recorte lê como sombra sobre a borda, sem
  virar moldura — conferir no montado final.
- Branco GLIDE/DECAY e verticais azul/laranja não entraram no
  preview (mesmos parâmetros de código); conferir na folha do
  render final se liberado.
- Grão a 128 samples é do preview; final a 512 como no ciclo 5.

**Pendente:** julgamento rápido (Gabriel/Severa/Heitor) do
preview3 → se liberado, render final das 4 cores h/v a 512 samples
p/ `assets/rocker_*.png` + folha A/B + painel montado. Sem push.

## Ciclo 5 — PREVIEW4: correção pontual da cunha vertical (bloqueio Tito preview3)

Heitor e Severa liberaram o render final a partir do preview3; Tito
bloqueou 1 ponto: no POWER vertical a cunha projetada à direita
virava placa preta sólida da largura do switch sobre a cheek de
madeira, lendo segundo switch duplicado e encobrindo parte do "ON".
Correção **só nos verticais** (`tools/render_sprites.py`, seção
rocker; horizontais aprovados com parâmetros/código intocados —
ext 0,26, rampa 0,50–0,74, ponta t=1,04, janela idênticos).
Re-preview em `docs/3d-switches-ciclo5-preview4.png`: preto v
antes×depois f0/f1 + branco v (GLIDE/DECAY, mesmos parâmetros)
sobre recorte montado na geometria exata do editor (painel 0,925
em (48,70); POWER centro lógico (1229,258), destino 42×90; fundo
limpo no retângulo do switch + "ON" redesenhado, sprite por cima),
design + 0,65× + zoom 3×. Sprites de preview a 128 samples em
`/tmp/vera5g/` (preto/branco v). **`assets/rocker_*.png` NÃO
sobrescritos** (md5 conferido antes/depois) — parado para
julgamento rápido Tito/Severa antes do render final. Sem push.

### Causa medida e correção (só vertical)

A placa era o platô da cunha: alfa **242 constante** de x=62 a 68
do sprite (corpo termina em x=61, ~3,5 px de design de núcleo
opaco além do corpo) com penhasco 242→107→16. A sombra projetada
do shadow catcher sozinha já era suave (alfa ~156→0 em ~4 px de
sprite no lado pressionado) e ficou como estava.

1. **Extensão lateral** da cunha vertical 0,30 → **0,18** unid. e
   **sem projeção além da ponta** (t ≤ 1,0; era 1,04 — era o que
   descia sobre o "ON" no f1), com fade de ponta t 0,90–1,0
   (1 → 0,25).
2. **Núcleo opaco fora do corpo** 0,99 → **0,68** logo após a
   borda da pegada (dentro da pegada o vão segue escuro, fator 1),
   **feather ocupando quase toda a extensão** (rampa de x local
   WB+0,04 até WB+0,18) e rampa ao longo da cunha mais lenta
   (t 0,50–0,88, sem platô até a ponta): lê sombra projetada
   translúcida, madeira/serigrafia transparecem, sem corpo
   duplicado nem invasão da cheek como corpo.
3. Janela de alfa vertical um passo mais apertada/suave à direita
   (offset 4→2, meia-largura 28→26, suavidade 6→8; zero em x=70 do
   sprite, borda do corpo intacta). Corpo, crista, cores, bounds/
   hit e compressão de sombra inalterados.

### Medições (128 samples; mesmo método antes/depois)

Flip = % de pixels da célula destino 42×90 com |ΔL|>20 entre
f0/f1, composto sobre painel L~35 (método meu desta folha; os
14,6%/13,7% do preview3 eram de outro método — a comparação
válida é antes×depois aqui).

| Item | Antes (preview3) | Depois (preview4) |
|---|---|---|
| Alfa da cunha à direita do corpo (sprite x=60/62/64/66/68/70, metade levantada f1) | 254/242/242/236/187/86 (platô+penhasco) | **252/185/147/77/5/0** (gradiente) |
| Envelope preto v alfa>10 | x22–72, y41–141 | **x22–68, y41–140** |
| Alfa>200 (núcleo) | x23–68 | **x23–62/63** (corpo x23–61 intacto, centro não anda) |
| Flip preto v design / 0,65× | 13,2% / 12,8% | **11,7% / 11,5%** (cede 1,5 pp — folga que o Tito registrou) |
| Flip branco v design / 0,65× | — (não estava no preview3) | **11,0% / 10,0%**, mesmo perfil de alfa (252/184/145/76/5/0) |
| ΔL metades do corpo preto (sup/inf, design) | f0 35/43 · f1 45/20 | f0 35/44 · f1 45/20 (corpo/crista intocados) |
| "ON" no montado f1 | borda da placa sobre o texto (zoom antes) | **legível inteiro** em design, 0,65× e zoom 3× |

### Ressalvas honestas

- O flip cede 1,5 pp (13,2→11,7% design neste método): é o preço
  de tirar o núcleo opaco; a leitura segue por crista + ΔL das
  metades + gradiente de sombra trocando de metade, e o Tito
  registrou folga para ceder um pouco. Se os juízes acharem a
  sombra fraca demais no 0,65×, o botão é o núcleo fora do corpo
  (0,68 → 0,75), sem voltar ao platô.
- Branco v sobre o recorte do POWER é conferência de parâmetros
  do sprite vertical; no painel GLIDE/DECAY são horizontais
  (aprovados no preview3, intocados). Verticais azul/laranja
  recebem os mesmos parâmetros no render final, como o Tito
  pediu conferir na folha final.
- Grão a 128 samples é do preview; final a 512 como proposto.

**Pendente:** julgamento rápido Tito/Severa deste preview4 → se
liberado, render final 512 samples das 4 cores h/v para
`assets/rocker_*.png` + folha conferindo verticais azul/laranja/
branco. Sem push.

## Ciclo 5 — RENDER FINAL DEFINITIVO dos switches (preview3 + preview4)

Tito, Heitor (8,5/10) e Severa liberaram: horizontais do preview3
(cunha projetada baixo-direita, azul na família foto/ciclo 4, preto
escurecido) + verticais do preview4 (cunha sem platô opaco, sem placa
duplicada, "ON" legível). Render final a **512 samples** das 4 cores
h/v para `assets/rocker_{laranja,azul,branco,preto}_{h,v}.png`
(2 frames cada; h 360×84, v 168×180; ~39–43 s/sprite), substituindo
o render anterior da seção "Ciclo 5 FINAL" acima. Folha final
atualizada em `docs/3d-switches-ciclo5-final.png` (1680×2770):
(1) montado em escala de design + 0,65× sobre recorte do fundo, h e
v nas 4 cores; (2) zoom 3× h+v todas as cores (grão da parede);
(3) flip do mesmo switch f0/f1/f0/f1 + overlay 50/50 com % por cor;
(4) A/B final gangorra × ciclo 4 palheta × fotos 487/924/8d8 do
Gabriel. Sem push.

**Congelados conferidos por md5 antes/depois (idênticos):** os 6
knobs A/B, `mode_botao.png`, `roda.png`, `fundo.png`/`fundo.jpg` e
os 2 LEDs. Só os 8 `rocker_*.png` mudaram (19–22 KB cada).

### Medições finais (512 samples, PIL, medianas)

| Item | Final definitivo | Conferência |
|---|---|---|
| Flip h design / 0,65× (% pixels da célula 90×42, \|ΔL\|>20, sobre painel L~35) | laranja 15,3/16,1 · azul 16,8/17,5 · branco 18,5/19,3 · preto 10,9/10,3 | mesmo método nos sprites de preview: azul 16,9/17,5, laranja 15,4/16,2 — sem perda no final (os 18,7/21,2% do preview3 eram de outro método, como já registrado no preview4) |
| Flip v design / 0,65× (célula 42×90) | laranja 12,6/11,4 · azul 10,7/10,1 · branco 10,8/9,9 · preto 11,7/11,6 | preto/branco v idênticos ao preview4 (11,7/11,5 e 11,0/10,0); azul/laranja v conferidos nesta folha, mesmos parâmetros |
| ΔL terços externos h (f0/f1) | laranja +36/−41 · azul +32/−38 · branco +30/−35 · preto +22/−26 | estado nos oito, preto o mais justo |
| ΔL terços externos v (f0/f1) | laranja +32/−42 · azul +27/−37 · branco +27/−34 · preto +23/−26 | idem |
| Face pressionada | laranja 209–210/89–92/40–46 · azul 134–136/160–162/162–163 (B−R 27–28) · branco 224–225/205–206/187–188 (R−B 37–38) · preto 49–51/43–44/36–37 (R−B 13–14) | azul sem clarear além do preview3 (Heitor); branco creme quente GLIDE/DECAY h/v; preto ≈ `#38322B`, sem bicolor |
| ΔL face pressionada × descida | h 22–43 · v 25–45 (preto 22–28, demais ≥28) | mesma matiz nas faces |
| Grão da parede (sd alta-frequência, diferença entre pixels vizinhos) | h: laranja 3,1 · azul 3,4 · branco 3,0 · preto 1,5; v: 1,5–2,3 | 128→512 samples: azul h 6,6→3,4, laranja h 5,7→3,1, branco v 2,1→1,5, preto v 2,5→1,8 — grão caiu ~metade nos horizontais; no zoom 3× a parede lê textura fina de plástico, sem sola granulada |
| Envelope | alfa h 102–104×55, v 47×100; corpo v x24–61/y42–137 idêntico f0/f1 (centro não anda); h centro do opaco anda 1 px de design pela ponta da sombra, corpo/bounds/hit inalterados | dentro da célula destino 90×42 / 42×90 |
| Crista (pico de luminância, h) | f0 0,354 · f1 0,604–0,625 | deslocada, espelhada entre estados |

### Contrato p/ o Ciro (inalterado)

Frame **0 = primeira ponta levantada** (esquerda/superior), frame
**1 = segunda levantada** (direita/inferior, ON); bounds/destino
90×42 e 42×90 inalterados, mesmos nomes/dimensões de arquivo
(BinaryData não muda). Reproduzir:
`blender -b --python tools/render_sprites.py -- --only rocker_<cor>_<h|v> --samples 512 --outdir assets`.

### Lacunas honestas

- Grão residual de parede a 512 samples não é zero (sem denoiser no
  build; adaptive threshold 0,006 para antes do teto em área lisa):
  sd alta-frequência 1,5–3,4 conforme cor/orientação. No zoom 3× lê
  textura fina; em design/0,65× some na redução.
- Preto h f0 segue o estado mais justo (flip 10,9%, ΔL terços +22):
  acima do piso, leitura por crista + cunha + ΔL, sem clarear a peça.
- Aprovação da peça no painel inteiro montado (1280×860 e 832×559)
  segue sendo a conferência da rodada integrada (Severa §7/§8); esta
  folha prova design + 0,65× sobre recorte do fundo, flip por cor e
  A/B ciclo 4 × final × foto.
