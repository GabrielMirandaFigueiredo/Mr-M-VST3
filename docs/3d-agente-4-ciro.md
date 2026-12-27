# Agente 4 (Ciro, engenheiro) — integração dos assets 3D no editor do Mr. M

Data: 27/12/2026. Integração dos assets do Otto/Luzia (fundo), Vera
(sprites) e especificação da Dora no editor JUCE, mantendo todo o
comportamento: presets, updates, MIDI, janela redimensionável
0,65×–1,6×, hit-testing, ids de parâmetros e automação intactos.
**Sem push** — screenshots para aprovação do Gabriel.

Screenshots (raiz do projeto): `painel-v0.7.2-3d.png` (1280×860),
`painel-v0.7.2-3d-pequeno.png` (832×559, 0,65×),
`painel-v0.7.2-3d-grande.png` (2048×1376, 1,6×),
`painel-v0.7.2-3d-knobs-teclado.png` (close, recorte do grande),
`painel-v0.7.2-3d-plaqueta.png` (close, recorte do grande). Todos
conferidos visualmente; alinhamentos iterados (ver transform abaixo).

## O que mudou

- **BinaryData** (`CMakeLists.txt`): `juce_add_binary_data(MrMAssets)`
  com fundo + 14 sprites, linkado em plugin, `snapshot` e
  `editor_test`. Assets carregados uma única vez (`panelAssets()`
  static em `PluginEditor.cpp`) e desenhados com `drawImage` de
  sub-retângulo em alta qualidade de reamostragem. Sem cache de
  imagens escaladas por tamanho de janela: o repaint virou só
  blits escalados (o procedural gerava texturas por pixel); medido
  na VM, snapshot completo (startup + decode + render 1280×860 +
  PNG) em ~1,7 s, sem custo perceptível de repaint.
- **Fundo como base da cena** (`paintScene`): imagem 2560×1648
  desenhada em (0,36,1280,824), abaixo da barra de presets (36 px,
  madeira grafite procedural mantida, combinando com o gabinete).
  Removidos: gabinete/painel/teclado procedurais, overlay de
  luz/vinheta (o fundo já tem luz e vinheta) e ~580 linhas de
  pintores mortos (knob/rocker/lente/textura de painel). Backup do
  procedural segue em `.backup-v0.7.2-procedural/`.
- **Transform do painel corrigida** (achado importante): o código
  tinha `panel.setBounds(48,70,...)` + `scale(0,925)`, e o JUCE
  escala também o offset — o ponto lógico (x,y) caía em
  `0,925·(48+x, 70+y)`, ~4–5 px acima/à esquerda das âncoras do
  fundo. Agora bounds na origem + `scale(0,925).translated(48,70)`:
  `(48+0,925x, 70+0,925y)`, o contrato do Otto. Painel lógico
  (26,48)–(1254,360) → cena (72,78)–(1208,367); divisórias do fundo
  (cena x228/479/773/1024/1163) caem sobre as colunas lógicas
  (195/466/784/1055/1205) e **não são redesenhadas**. Serigrafia por
  código preservada: rótulos (Labels), escalas dos knobs, títulos de
  seção, divisória horizontal FILTER/LOUDNESS, linhas do MIXER,
  "ON"/KEYBOARD CONTROL/PINK, jack PHONES (o fundo não tem).
- **Plaqueta**: texto por código sobre a placa em branco do fundo,
  centro lógico (1094,428) = cena (1060,430) medido pelo Otto.
  "Mr. M" vetorial (100 px) + "Versão: 0.7.2" a 17 px no padrão,
  da fonte única `JucePlugin_VersionString`, com sombra curta de
  relevo. Conferido no close: centrado, parafusos da placa visíveis.
- **Knobs**: filmstrip 7×7 conforme a Vera. Bounds do slider =
  quadro destino de lado D/0,62 (D = 44/50/55), corpo centrado.
  Contínuos e FREQUENCY (detune) giram 270°: `frame = round(v·48)`,
  contrato literal. **Adaptação nos seletores** RANGE/WAVEFORM: eles
  giram ~210° como no original e a escala serigrafada (LO…2′) vive
  nessa faixa; o frame é o do ângulo atual do ponteiro
  (`round((ângulo+135)/270·48)`, frames 5–43), para não desalinhar
  ponteiro×escala nem mudar o arrasto. Tipos por id:
  range/wave = seletor, detune = frequency, resto = contínuo.
  Sem leituras digitais. **Sombra quadrada tratada**: a sombra do
  knob contínuo chegava à borda do quadro com alfa médio ~18
  (pico 77); na carga, uma janela elíptica suave zera o alfa da
  cauda da sombra antes da borda (corpo intacto, termina a ~65%
  do raio do quadro). Sem costura visível nos screenshots.
- **Rockers**: sprite por cor/orientação, bounds = quadro destino
  90×42 (h) / 42×90 (v), corpo 45×16 no mesmo centro. Semântica
  preservada: `firstRaised` calculado igual ao procedural
  (horizontal ligado = segunda metade saliente, junto ao "ON";
  vertical ligado = primeira; `invertRaised` do WHITE/PINK
  inverte) e mapeado para frame 0/1. MODE mono/poly/unison usa os
  mesmos sprites (ativo laranja frame 1, inativo preto frame 0)
  com texto por cima — legível nos três tamanhos. Rótulos não
  interceptam mais o mouse (bounds dos sprites passam sob eles).
- **Rodas pitch/mod**: sprite `roda.png` 24,5×108 lógicos sobre as
  fendas do fundo; bounds movidos para os centros das fendas
  (lógico (84,608)/(143,608) = cena (126,596)/(180,596)). Fase com
  crossfade entre os 9 frames: pitch 4 voltas no curso total, mod
  6 voltas (sugestão da Vera). Arrasto/snap/scroll inalterados.
- **Teclado transparente**: teclas são as do fundo; o componente só
  desenha highlight de pressionada (véu quente + sombra na base) e
  hover, com afunilamento do topo na razão do fundo do teclado
  (+9,7 px do Otto: 979,6/999). Bounds sobem a y lógico 460 (topo
  das pretas renderizadas; brancas 490–722), comprimento da preta
  58% (base em y lógico ~612 = cena ~600) e largura 57% do passo,
  casando com a preta do render. Clique continua tocando
  (velocity fixa, como antes).
- **LEDs**: sprites 24×24 lógicos; OVERLOAD apagado/aceso com
  crossfade pelo brilho (mesmo `overloadLevel`/timer, repaint só
  em mudança), POWER pelo parâmetro. Retângulos de repaint
  ajustados ao sprite.
- **Barra de presets/updates**: inalterada no comportamento;
  visual grafite/madeira combinando com a cena nova.

## Tamanhos

| Item | Antes | Depois |
|---|---|---|
| `assets/fundo.png` (master, fora do binário) | 6.208.752 B | idem |
| `assets/fundo.jpg` (JPEG q92, 4:4:4, embutido) | — | 616.495 B |
| Sprites PNG embutidos (3 knobs 5,68 MB + rockers/LEDs/roda 0,47 MB) | — | 6.150.637 B |
| **Total embutido via BinaryData** | 0 | **6.767.132 B (6,45 MiB)** |
| Standalone Release (Linux) | ~13 MB | 19.401.600 B |
| VST3 `.so` Release (Linux) | ~13 MB | 20.033.880 B |

O fundo PNG de 6,2 MB seria abusivo no binário; JPEG q92 4:4:4
reduz 10× sem artefato visível nos screenshots (madeira/painel são
áreas suaves; serigrafia é por código, não sofre). Os filmstrips de
knob são o grosso do restante (1,8–1,95 MB cada): mantidos como
estão por qualidade (instrução da missão). Se um dia o tamanho
incomodar, quantizar para 256 cores derruba cada um para ~210 KB,
com risco de banding no cone de alumínio — decisão do Gabriel.

## CPU / repaint

- Assets decodificados uma vez; fundo 2560×1648 + sheets em memória
  (~35 MB descomprimidos, estimativa). Repaint = `drawImage`
  escalado por controle + serigrafia vetorial; acabou a geração
  procedural por pixel (madeira/painel/knob/rocker/roda/teclado).
- Timer (12 Hz) e coalescência de parâmetros inalterados: só
  repinta LED/rodas em mudança. Nenhum repaint de janela inteira
  por parâmetro foi introduzido.
- Build Release completo (plugin VST3+Standalone, snapshot,
  testes) verde; warnings só os pré-existentes de `Engine.h`.

## Testes

- `engine_test`: **verde** (sem mudanças de motor).
- `editor_test`: **verde**, incluindo hit-tests de knob/barra/
  rocker/rodas/teclado/updates em 832/1280/2048 px, rodas
  MIDI→tela, preset modificado ("Nome*") e tamanho lembrado.
- Único teste atualizado: WHITE/PINK. O sprite vertical inclina
  esquerda/direita (não cima/baixo como o procedural), então o
  teste de brilho topo/base não mede mais o estado; passou a medir
  a assinatura real do frame (borda direita do corpo avança no
  frame 1: PINK 57,7 × WHITE 42,9 de brilho na região da borda),
  mantendo a checagem de `invertRaised`. Não é enfraquecimento: é
  a mesma garantia (estado invertido certo) medida onde o asset a
  expressa.
- Snapshot tool funcionando nos três tamanhos.

## Lacunas honestas vs. mockup / ressalvas

- **WHITE/PINK**: com o sprite vertical inclinando esquerda/
  direita, a metade saliente não aponta mais para o nome
  serigrafado (WHITE em cima, PINK embaixo). O estado inverte
  certo (`invertRaised` preservado), mas a leitura visual é mais
  fraca que no procedural. Idem OSC.3 CONTROL e POWER verticais:
  estado lê pela inclinação lateral, sutil. Se incomodar, é
  re-render da Vera (tilt cima/baixo no vertical) — não dá para
  girar o sprite sem quebrar luz/sombra.
- **Rockers horizontais** leem um pouco planos/retangulares em
  escala de design (asset), e o preto do POWER quase some no
  painel (fiel ao vintage, mas estado pouco legível; o LED ajuda).
- **Seletores** usam frames 5–43 do filmstrip (sweep de 210° do
  original), não os 0/10/19/29/38/48 de 270° da Vera — decisão
  para preservar escala e arrasto; documentado acima.
- **Highlight do teclado** é véu translúcido sobre a tecla
  renderizada (não há tecla "pressionada" no fundo); o
  afunilamento casa com a perspectiva, mas nas teclas extremas o
  resíduo estrutural do Otto (±9,7 px no fundo) é aproximado por
  uma razão única, não por tecla.
- **Clique acima das brancas** (faixa entre as pretas, y lógico
  460–490) toca a branca correspondente, porque os bounds do
  teclado sobem até o topo das pretas. Visualmente é madeira ali;
  comportamento menor, registrado.
- Knobs idênticos de mesmo tipo/ângulo são clones (limitação já
  registrada pela Vera); cone de luz não varia por knob.
- Fundo JPEG: em zoom extremo (1,6× + lupa) pode aparecer
  compressão nas sombras entre teclas; a 100% não apareceu.
- Serigrafia continua vetorial nítida sobre foto renderizada —
  contraste de "nitidez" perceptível no close grande, embora
  legível e no clima. É o trade-off do desenho (texto por código).

## Ciclo 2 (27/12/2026) — correções pós-Tito/Heitor/Severa

Integração do fundo regenerado (Otto+Luzia) e dos sprites refeitos
(Vera) + correção do hit-test reprovado pelo Tito. Sem push;
screenshots regenerados nos mesmos nomes/tamanhos/crops:
`painel-v0.7.2-3d.png` (1280×860, 1.097.329 B), `-pequeno`
(832×559, 535.523 B), `-grande` (2048×1376, 2.572.894 B),
`-knobs-teclado` (992×1224, crop do grande em (64,152), 1.180.144 B)
e `-plaqueta` (512×416, crop em (1440,608), 190.451 B), conferidos
visualmente contra o mockup Exemplo 1 (descontados os erros de IA).

### Hit-test no corpo (Tito, severidade alta)

Bounds continuam sendo o quadro do sprite (desenho), mas o clique é
só no corpo da peça, via `hitTest()`:

- **Knobs** (`PanelSlider::disc`): disco do corpo (diâmetro 0,62 do
  lado) + 2 px. Borda esquerda do CUTOFF/FILTER ATTACK não cai mais
  em `filterModOn`/`keyControl2`.
- **Rockers** (`PanelSwitch`): 48×24 (24×48 no vertical) para corpo
  ~44×19 — proporcional ao corpo, não mais o quadro 90×42 (5,6× a
  área). Idem highlight de hover no corpo.
- **Rodas** (`PanelSlider` fenda): faixa de 22×110 centrada na
  fenda. GLIDE/DECAY trazidos para a frente das rodas (o corpo do
  DECAY fica sobre o topo da fenda MOD): centro e corpo do DECAY
  acertam `decayOn`, a roda continua clicável abaixo dele.
- **Teclado**: feltro acima das brancas só aceita as pretas
  (`hitTest` + `mouseDownOnKey`/`mouseDraggedToKey`); clique ali
  não toca branca.
- `editor_test` ganhou o critério do Tito sem enfraquecer nada:
  centro de `decayOn`, borda esquerda de `cutoff`/`fAttack`, feltro
  e topo de preta, nos 3 tamanhos (832/1280/2048): **106 ok**
  (eram 91; +15). `engine_test`: **152 ok**. Build Release completo
  (VST3+Standalone+snapshot+testes) verde; warnings só os
  pré-existentes do alvo do plugin.

### Serigrafia e plaqueta

Placa do painel do fundo novo: cena y92..366 = lógico 63..359.
Tudo dentro dela, com margem:

- **"FILTER" dentro do painel** (antes impresso na madeira da
  testeira), acima do EMPHASIS — cujo rótulo desceu 6 px para não
  colidir nem cobrir a escala; a pilha FILTER/EMPHASIS segue até o
  layout do mockup. OSCILLATOR-1/FREQUENCY e rótulos dos seletores
  também desceram para dentro da placa.
- **Títulos de seção** 15 px em y341: dentro do painel, sem encostar
  na borda inferior nem nas escalas da fileira 3.
- Fontes da serigrafia um degrau acima (rótulos 8,5/9, escalas
  7,5–8,5, ON 8, subtítulos 10,5–11,5) e tinta creme a 0,90–0,96:
  títulos, FILTER, plaqueta e barra legíveis no pequeno (832 px);
  numerais continuam miúdos por natureza da escala.
- **Plaqueta nova ~2,1:1** (cena x972..1150, y383..464; centro cena
  (1060,428) = lógico (1094,426)): "Mr. M" em 124 px de largura como
  elemento principal + "Versão: 0.7.2" em 16,5 px logo abaixo (era
  17; encolheu um pouco para o bloco respirar na placa mais baixa,
  mantendo o tamanho dobrado pedido pelo Gabriel e a fonte única
  `JucePlugin_VersionString`). Margem dos parafusos conferida no
  close; nenhuma preta cruza a plaqueta.

### Teclado, rodas, rockers, MODE, barra

- **Teclado** nas âncoras novas medidas no fundo: bounds lógicos
  (174,489,1080,268) = cena x209..1208, y486..734 (topo das pretas
  486, brancas 510..733); pretas com 64% do comprimento (frente cena
  ~645) e 55% do passo na base (~21 px de cena); highlight com topo
  afunilado (perspectiva 0,976 e topo da preta ~17 px, inset de
  2,2 px/lado) e branca começando 26 px abaixo do topo dos bounds.
- **Rodas dentro das fendas novas** (centros de cena medidos
  (122,590)/(178,590) = lógicos (80,601)/(140,601); vazio escuro
  ~20×104 de cena): quadro destino 26×124, face creme ~15×96
  lógicos afundando nas extremidades. GLIDE/DECAY subiram 8 px
  (centros 510/542, alinhados aos jacks do fundo) para o rótulo
  DECAY não ficar sob o topo da roda PITCH; folga dos "ON"
  conferida com corpo 44×19 (ON abaixo do corpo, o do DECAY à
  direita da fenda MOD).
- **MODE** sem cara de UI cinza: peças rocker laranja/preto com
  estado por cor + inclinação, texto creme cheio nos dois estados
  em 9 px — MONO/POLY/UNISON legíveis no normal e no pequeno.
- **Barra de presets** combinando com madeira/painel: faixa na
  mesma nogueira da testeira (que começa inteira abaixo da barra,
  sem corte), botões como plaquinhas preto-quente de canto quase
  reto com filete dourado, "PRESETS" com contraste e idioma único
  ("Verificar atualizações" no lugar de "Check for Updates"; id
  `barUpdate` intacto).
- **WHITE/PINK**: o sprite vertical inclina esquerda/direita, então
  marcadores serigrafados ligam lado a nome (ponto à esquerda junto
  ao WHITE = frame 0, à direita junto ao PINK = frame 1), além dos
  nomes acima/abaixo; estado continua invertendo certo
  (`invertRaised`, teste de borda PINK 98,9 × WHITE 73,2).
- **POWER** legível: rocker preto ciclo 2 com metade saliente clara
  contra o painel, rótulo 8,5 px, LED vermelho profundo e ON com
  folga do corpo.
- **Janela elíptica removida** da carga dos knobs: os sprites novos
  já nascem com alpha 0 na borda do quadro (Vera, medido); a
  compensação só comeria sombra legítima. Sem costura quadrada nos
  screenshots.

### Tamanhos

| Item | Ciclo 1 | Ciclo 2 |
|---|---|---|
| `assets/fundo.jpg` embutido | 616.495 B | 779.766 B |
| Sprites PNG embutidos (14) | 6.150.637 B | 5.331.923 B |
| **Total embutido via BinaryData** | 6.767.132 B | **6.111.689 B (5,83 MiB)** |
| Standalone Release (Linux) | 19.401.600 B | 18.750.872 B |
| VST3 `.so` Release (Linux) | 20.033.880 B | 19.379.056 B |

### Lacunas honestas do ciclo 2

- **WHITE/PINK** continua lendo por inclinação lateral (sprite
  vertical da Vera); os marcadores de lado ajudam, mas não é o
  apontar-para-o-nome do procedural. Idem OSC.3/POWER verticais.
- **FILTER/EMPHASIS** é uma pilha apertada por geometria: a placa
  do fundo novo começa em y lógico 63 e a fileira 1 já nasce com
  rótulo+escala encostados nela; não há respiro de subtítulo como
  no mockup sem comprimir as fileiras.
- **Perspectiva** continua mais frontal que o mockup (fundo
  ortográfico-ish, sem o fundo de estúdio largo); é geometria do
  fundo, não da integração — os P0 de objeto (pretas na cama, rodas
  creme na fenda, rockers com estado, plaqueta inteira, serigrafia
  dentro da placa) estão resolvidos nos screenshots.
- Clique no feltro não toca branca, mas **arrastar** (glissando)
  para o feltro sustenta a última nota até soltar (não dispara
  branca nova); soltar fora do teclado continua dando note-off.
- Knobs idênticos de mesmo tipo/ângulo seguem clones (limitação do
  filmstrip, já registrada pela Vera).

## Ciclo 3 (27/12/2026) — integração final pós-Severa ciclo 2 + feedback do Gabriel

Integração do fundo novo (Otto+Luzia: estúdio radial simétrico,
proporções Dora, pretas 52,1% do passo, plaqueta acetinada sem
sombra-placa) e dos sprites refeitos (Vera: tampas sem cone/clone,
rockers com emenda transversal, rodas creme). Sem push; screenshots
regenerados nos mesmos nomes/tamanhos/crops + close novo dos
switches: `painel-v0.7.2-3d.png` (1280×860, 1.085.498 B), `-pequeno`
(832×559, 532.240 B), `-grande` (2048×1376, 2.544.492 B),
`-knobs-teclado` (992×1224, crop do grande em (64,152), 1.185.103 B),
`-plaqueta` (512×416, crop em (1440,608), 202.072 B) e
`-switches` (1600×1237, 1.613.784 B; montagem de crops do grande:
MIXER/MODIFIERS/OUTPUT com WHITE/PINK e POWER em cima, MODE e
GLIDE/DECAY+rodas embaixo), conferidos visualmente contra o mockup
Exemplo 1 (descontados os erros de IA) e nos dois estados.

### Knobs A/B e rockers (semântica nova, números intactos)

- Variantes `knob_<tipo>_b.png` no CMake/BinaryData e carregadas
  (`PanelAssets::knob[3][2]`). Alternância A/B determinística por id
  em tabuleiro pela posição no layout — vizinhos horizontais/
  verticais sempre alternam; B = glide/drive/level2, emphasis/
  fAttack/fSustain/aDecay, volumePhones, wave1/range2/wave3,
  detune3 (FREQUENCY detune2=A, detune3=B, como pediu a Vera).
- Rockers ciclo 3: horizontal frame 0 = esquerda saliente / 1 =
  direita; vertical frame 0 = superior / 1 = inferior. **Nenhum
  número de frame mudou** — só comentários (`PanelSwitch::paintButton`,
  MODE, `invertRaised`) atualizados. Conferido visualmente nos dois
  estados: horizontal ON = direita saliente junto ao "ON" (GLIDE
  off/esquerda × DECAY on/direita; KEYBOARD CONTROL 1 on × 2 off;
  MAIN OUTPUT on × A-440 off), WHITE = superior / PINK = inferior
  (aponta p/ o nome; pontos laterais do ciclo 2 removidos), POWER
  on = superior, MODE ativo laranja/direita × inativo preto/esquerda
  (snapshots temporários mode 1/2 conferidos, não entregues).
- `editor_test` WHITE/PINK remede a assinatura onde o asset novo a
  expressa (superior/inferior, não mais borda direita): PINK
  sup 114,8 / inf 149,2 × WHITE sup 153,9 / inf 82,4. Mesma garantia
  (`invertRaised` certo), critério do Tito mantido sem enfraquecer:
  **106 ok** (hit-tests de centro/borda/feltro/preta nos 3 tamanhos
  intactos); `engine_test`: **152 ok**. Build Release completo
  (VST3+Standalone+snapshot+testes) verde; warnings só pré-existentes.

### Serigrafia MODIFIERS, plaqueta, barra, pequeno

- Colisão "200" × KEYBOARD CONTROL/ON resolvida sem mover knob:
  KEYBOARD/CONTROL recuados p/ centro x810 em 7,3 px (glifo termina
  ~x831, respiro ~9 px até o "200" em x840) e ON de KEYBOARD
  CONTROL 1/2 recuados (glifo termina x831, longe do "10"/"M-SEC.").
- FILTER na hierarquia dos subtítulos (10,5 px, como
  OSCILLATOR-1/2/3; era 11,5) subiu p/ a faixa livre da placa nova
  (topo do fundo y67); EMPHASIS a 8,5 px como CUTOFF FREQUENCY/
  AMOUNT OF CONTOUR, sem descer sobre a escala. M-SEC./SEC. subiram
  2 px e foram a 7,5 px: não encostam mais na divisória
  FILTER/LOUDNESS nem no título da seção.
- Plaqueta medida no fundo novo (x971..1151, y382..463; centro
  lógico (1095,420)): "Mr. M" 118 px em branco-creme contido
  (#E3DAC6 a 0,90, sem estourar) + "Versão: 0.7.2" 16 px a 0,76,
  margem dos parafusos conferida no close.
- Barra de presets no gradiente radial quente do estúdio novo
  (bordas #32271F → centro #45362A, queda vertical leve), sem veio
  de madeira vazando atrás dos campos; madeira procedural da barra
  removida (~200 linhas mortas). Botões-plaquinha e comportamento
  inalterados.
- Pequeno (832 px): tinta da serigrafia mais cheia (rótulos 0,97–
  0,98, escalas 0,92–0,98); títulos, FILTER, MODE, plaqueta e barra
  legíveis; numerais continuam miúdos por natureza da escala.

### Teclado e DECAY fora da fenda

- Pretas novas medidas no fundo: 20 px de cena = 52% do passo,
  frente fundo y637, teclas visíveis de y508 (feltro y496..506).
  Hit/highlight casados: largura 52% do passo (era 55%), comprimento
  61% (era 64%), `whiteTopInset` 24 (highlight começa no topo
  visível, não sobre o feltro; inset lateral da preta ~0, sem pá).
  Feltro continua só aceitando pretas (teste do Tito intacto).
- GLIDE/DECAY subiram p/ centros lógicos 504/530: corpo do DECAY
  termina fundo ~y532, fora do bezel da fenda MOD (topo fundo y535),
  sem apertar o par (gap 7 px) e sem quebrar o hit-test aprovado
  (centro do DECAY acerta `decayOn` nos 3 tamanhos; hit da fenda MOD
  começa em y lógico 546). ON de GLIDE/DECAY recuados p/ esquerda
  dos rockers — à direita, o do GLIDE cairia sob o corpo do DECAY e
  o do DECAY sobre o bezel da fenda.

### Tamanhos

| Item | Ciclo 2 | Ciclo 3 |
|---|---|---|
| `assets/fundo.jpg` embutido | 779.766 B | 794.270 B |
| Sprites PNG embutidos | 5.331.923 B (14) | 10.001.965 B (17, +3 variantes `_b`) |
| **Total embutido via BinaryData** | 6.111.689 B (5,83 MiB) | **10.796.235 B (10,30 MiB)** |
| Standalone Release (Linux) | 18.750.872 B | 23.424.648 B |
| VST3 `.so` Release (Linux) | 19.379.056 B | 24.061.024 B |

O crescimento é as três grades `_b` de knob (~1,55 MB cada),
qualidade primeiro; quantizar continua sendo decisão do Gabriel.

### Lacunas honestas do ciclo 3

- Perspectiva continua mais frontal que o mockup (contrato de grid
  reto do fundo); é geometria do fundo, não da integração.
- ON de GLIDE/DECAY à esquerda dos rockers (não à direita, junto à
  metade saliente do ON) é o preço de tirar o DECAY da fenda sem
  apertar o par; o estado lê pela metade direita saliente.
- Knobs do mesmo tipo/variante em ângulos iguais seguem idênticos
  (inerente a filmstrip; A/B quebra o clone entre vizinhos).
- Numerais de escala no pequeno seguem no limite da escala física;
  simplificação dinâmica por tamanho não foi feita (serigrafia é a
  mesma em 0,65×–1,6×, como no instrumento real).

## Ciclo 4 (27/12/2026) — ajuste fino: só reprovados + feedbacks do Gabriel

Integração dos assets novos sem mudar bounds/frames/hit (contrato
intacto): knobs com relevos/chicken-head/linha branca (Vera, fotos do
Gabriel 14h50), rockers-palheta de uma cor só, rodas creme na fenda
sem moldura (Otto), fundo com luz cinematográfica (Luzia adendo:
chave quente cima-esquerda, sombras baixo-direita, vinheta 22%).
Sem push.

### MODE com luz (feedback Gabriel 15h14)

MONO/POLY/UNISON não são on/off: saiu o sprite de rocker
(laranja/preto inclinado), entrou `assets/mode_botao.png` no
CMake/BinaryData (`PanelAssets::modeBotao`, 2 quadros 180×84,
destino 90×42 nos mesmos bounds 51×22): selecionado = quadro 1
aceso (emissão laranja + halo), demais = quadro 0 apagado fosco,
sem relevo de rocker. Texto por cima: creme cheio no aceso
(`#F8F2E2`), cinza quente no apagado (`#A2937F`). Close no
`-switches`: MONO aceso × POLY/UNISON apagados (e UNISON aceso na
coluna invertida), legível também no pequeno.

### Plaqueta, barra, roda

- **Plaqueta**: "Versão: 0.7.2" **mantida** (pedido do Gabriel —
  não sai, contra o P0-6 da Severa), mas como gravação: tinta
  quente rebaixada (`#B3A58C` a 0,72, 15 px, tracking 0,10 de
  estampa), sulco com sombra em cima e fio de luz embaixo na
  direção da chave cinematográfica; logo um passo menos branco
  de UI (`#D9CDB4` a 0,84, mesmo sulco). Sem cara de cartão no
  close `-plaqueta`; legível no pequeno.
- **Barra discreta combinando**: mesmo radial quente do fundo
  cinematográfico um passo mais escuro (bordas `#2B211A`, poça
  `#433325` em x=0,485), filete dourado 0,16→0,08, "PRESETS"
  0,78→0,58, botões-plaquinha mais escuros com borda 0,28→0,17 e
  texto 0,95→0,88. Altura/hit da barra inalterados (36 px).
- **Ponto de referência da roda por cima** (Dora §11.5, lacuna da
  Vera): ponto escuro Ø4,6 com aro quente desenhado sobre o
  sprite na posição do valor — pitch no centro em repouso, mod
  embaixo no zero, viajando ±34 px ao longo da face e sumindo nas
  extremidades. Ficou bom: lê como marca pintada na roda, sem
  mentir posição.

### Testes e screenshots

Build Release completo (VST3+Standalone+snapshot+testes) verde;
warnings só os pré-existentes. Critério do Tito intacto:
`engine_test` **152 ok**, `editor_test` **106 ok** (hit-tests
centro/borda/feltro/preta nos 3 tamanhos, WHITE/PINK invertido).

Screenshots regenerados e conferidos visualmente contra as fotos
do Gabriel (chicken-head `image-ae07bcca`, contínuo com relevos
`image-e530dc5c`, rocker laranja `image-a1b14abd`/`image-d6783c60`)
e o mockup: `painel-v0.7.2-3d.png` (1280×860, 1.015.634 B),
`-pequeno` (832×559, 497.562 B), `-grande` (2048×1376,
2.374.665 B), `-knobs-teclado` (992×1224, crop histórico),
`-plaqueta` (512×416, crop histórico), `-switches` (1568×1129:
MIXER/MODIFIERS, MODE e GLIDE/DECAY+rodas em ON/OFF lado a lado —
esquerda estado padrão, direita invertido via novo argumento
`flip` do `tools/snapshot`, que inverte os booleanos; MODE
MONO aceso × UNISON aceso) e o close novo `-knobs` (928×992,
OSCILLATOR BANK ampliado: seletor chicken-head com linha branca,
FREQUENCY com relevos e tampa torneada).

### Tamanhos

| Item | Ciclo 3 | Ciclo 4 |
|---|---|---|
| `assets/fundo.jpg` embutido | 794.270 B | 633.697 B |
| Sprites PNG embutidos | 10.001.965 B (17) | 10.183.191 B (18, +`mode_botao`) |
| **Total embutido via BinaryData** | 10.796.235 B (10,30 MiB) | **10.816.888 B (10,32 MiB)** |
| Standalone Release (Linux) | 23.424.648 B | 23.449.400 B |
| VST3 `.so` Release (Linux) | 24.061.024 B | 24.081.680 B |

### Lacunas honestas do ciclo 4

- ON de GLIDE/DECAY continua à esquerda (preço já registrado no
  ciclo 3); estado lê pela metade saliente direita.
- Perspectiva frontal e clone A/B em ângulos iguais: inalterados,
  são do fundo/filmstrip.
- A versão segue na plaqueta por decisão do Gabriel; se a Severa
  mantiver o P0-6 literal, é divergência de critério registrada,
  não esquecimento — a execução agora é gravação, não cartão.

## Ciclo 5 (27/12/2026) — integração final: gangorra, rodas, reverb, luz, ícone/vendor

Integração de todas as frentes do ciclo 5 no editor/manual, sem
push. Knobs e MODE congelados conferidos por md5 contra
`.backup-ciclo4-aprovado/` (6 filmstrips A/B, `mode_botao.png` e os
2 LEDs idênticos); nenhum desenho de knob/MODE foi alterado.
Lidos `docs/referencia-medida.md`, `docs/checklist-visual.md` e os
relatórios do ciclo 5 (Otto, Vera final, Luzia luz+ícone, Dora §12,
reverb, Yaguareté, julgamentos Tito/Heitor/Severa).

### Switches gangorra (Vera final + Dora §12.3)

Sprites `assets/rocker_*.png` finais (512 samples, mesmos
nomes/dimensões/bounds 90×42 e 42×90 — BinaryData não muda de
contrato). Contrato: frame 0 = primeira ponta levantada
(esquerda/superior), frame 1 = segunda (direita/inferior); a ponta
levantada aponta p/ o rótulo da posição selecionada.
`invertRaised = true` em **OSC.3 CONTROL e POWER** (ON serigrafado
embaixo; antes liam invertidos), somando-se ao WHITE/PINK que já
tinha. Horizontais seguem ON = direita levantada. Nenhum bound/hit
mudou. Prova mensurável no `editor_test` (crista = pico de brilho
no eixo longo, a 62–68% da ponta pressionada): on1 ON 0,66 × OFF
0,32; noisePink PINK 0,58 × WHITE 0,24; osc3Control ON 0,61 × OFF
0,24; power ON 0,61 × OFF 0,24.

### Rodas em perspectiva (Otto)

Centro **+1,3 px lógico em x** nas duas (pitch 80→81,3; mod
140→141,3; y 601), implementado como bounds inteiros antigos +
`setTransform(translation(1.3,0))` — pintura, hit e arrasto
acompanham o centro fracionário exato sem alargar bounds; rótulos
PITCH/MOD. +1 px. Ponto de referência com shear:
`dotX = centreX − 0,070×(dotY − centreY)`. Hit-test inclinado
`|x − cx + 0,070×(y − cy)| ≤ 11` com `|y − cy| ≤ 55`.
Cruzamento com o DECAY reconferido: corpo do DECAY termina em y
lógico 542 e o hit da fenda MOD começa em 546 — sem sobreposição;
centro do DECAY acerta `decayOn` nos 3 tamanhos e o topo da fenda
logo abaixo acerta a roda (checks novos no `editor_test`, centro
medido no canvas 123,20/178,70 × esperado 123,2/178,7).
Ressalva declarada (Severa P1): com o +1,3 igual nas duas, resta a
centragem residual espelhada de ~1 px de cena (pitch vãos L2–3/R4–5,
mod L4/R2–3, pelos números do Otto) — aceita nesta integração, que
segue os centros exatos pedidos; ajustar ±0,5–1 px em sentidos
opostos é decisão p/ rodada seguinte, se o Gabriel cobrar a 300%.

### Reverb de mola (knob REVERB) + decisão do jack PHONES

`addKnob("volumePhones","VOLUME")` → `addKnob("reverbMix","REVERB")`
(mesma posição 1100,278, escala 0–10, variante B do sprite via
`variantB` atualizado; `phonesKnob` renomeado `reverbKnob`).
Tooltip no knob: tanque de mola, 0 = desligado/bypass, padrão 0
inclusive ao carregar preset de fábrica/estado antigo (exibição do
tooltip depende do host/standalone, como já era o da barra — sem
`TooltipWindow` próprio). **Jack PHONES: fica decorativo, com o
rótulo PHONES próprio** (decisão do Ciro pelo visual, registrada no
código): o knob vizinho virou REVERB com rótulo dele, sem confusão
entre os dois; tirar o jack deixaria um quadrante vazio sob o A-440
e quebraria a fidelidade do painel — jacks decorativos já são a
convenção dos GLIDE/DECAY. Por isso a serigrafia PHONES permanece
ligada ao jack, e quem muda é o VOLUME→REVERB do knob. Se o Gabriel
preferir o jack fora, é remover um bloco do `paintPanel`.

### Fundo/iluminação, ícone e fabricante (Luzia + Yaguareté)

Conferido no build Release: fundo novo da Luzia embutido via
BinaryData (`fundo.jpg` 741.828 B, 2560×1648), sprites gangorra e
roda com shear idem; `ICON_BIG assets/icon/icon-512.png` +
`ICON_SMALL assets/icon/icon-32.png` no `juce_add_plugin` (arquivos
válidos 512/32 RGBA; neste build Linux o JUCE não gera .ico/.icns —
isso é do artefato Windows/macOS — e o ícone Linux vai pelos
instaladores hicolor da Luzia). `COMPANY_NAME "Yaguareté Audio"`:
`moduleinfo.json` Factory Info Vendor correto em UTF-8 e string
correta no `.so`; CID inalterado
(`ABCDEF019182FAEB476162724D6E6D67`). **Lacuna conhecida, decisão do
Gabriel pendente** (`docs/ciclo5-yaguarete.md`): nas Classes do
`moduleinfo.json` o gerador do JUCE 8.0.9 duplica a codificação do
acento ("Yaguaretￃﾩ Audio") — cosmético, não afeta carregamento;
opções são manter ou tirar o acento só dos metadados.

### README/manual e página

README atualizado: reverb de mola em Output (bypass em 0, padrão 0,
preset/estado antigo zeram, POWER/MAIN silenciam a cauda, jack
PHONES decorativo), fabricante Yaguareté Audio (códigos Gabr/Mnmg
mantidos p/ compatibilidade), leitura gangorra dos switches
(corrigida a frase antiga "ligam para cima"), rodas na cavidade em
perspectiva + ponto/hit inclinados, iluminação de estúdio na intro,
MODE+REVERB como as duas adições, automação Phones Volume→Reverb,
contagens de testes (170 motor). `docs/index.html`: lead com reverb
de mola, legenda da foto (luz, gangorra, duas adições) e passo do
primeiro som com o knob REVERB; rodapé Yaguareté já estava.

### Build, testes e screenshots

Build Release completo verde (VST3 + Standalone + snapshot +
testes; warnings só os pré-existentes `arcPath`/`placeSwitch w`).
`engine_test` **170 ok / 0 falhas**; `editor_test` **118 ok / 0
falhas** (106 do ciclo 4 + 12 novos: reverb presente/legado fora/
tooltip/attachment, centro+hit inclinado das rodas, gangorra
invertRaised + crista ON/OFF em on1/noisePink/osc3/power; o check
antigo de brilho do WHITE/PINK saiu porque a gangorra inverte a
assinatura — segmento pressionado é o mais claro).

Screenshots regenerados e conferidos visualmente (padrão, pequeno
0,65× com REVERB/plaqueta/linha branca legíveis, grande, knobs,
knobs-teclado, plaqueta, switches padrão × flip rotulado com o
mesmo switch ON/OFF lado a lado incl. close OUTPUT/POWER, close
OUTPUT com knob REVERB em 0 + jack PHONES, close rodas na cavidade
com GLIDE/DECAY, e A/B rotulado ciclo 5 × ciclo 4 com detalhes
OUTPUT/rodas):

| Arquivo | Tamanho | Bytes |
|---|---|---|
| `painel-v0.7.2-3d.png` | 1280×860 | 1.021.585 |
| `painel-v0.7.2-3d-pequeno.png` | 832×559 | 502.963 |
| `painel-v0.7.2-3d-grande.png` | 2048×1376 | 2.366.203 |
| `painel-v0.7.2-3d-knobs.png` | 928×992 | 772.878 |
| `painel-v0.7.2-3d-knobs-teclado.png` | 992×1224 | 1.056.392 |
| `painel-v0.7.2-3d-plaqueta.png` | 512×416 | 208.190 |
| `painel-v0.7.2-3d-switches.png` | 1568×2022 | 1.181.355 |
| `painel-v0.7.2-3d-output.png` | 864×976 | 499.641 |
| `painel-v0.7.2-3d-rodas.png` | 735×795 | 359.498 |
| `docs/3d-ciclo5-ab.png` | 1976×1371 | 2.035.884 |

### Tamanhos

| Item | Ciclo 4 | Ciclo 5 |
|---|---|---|
| `assets/fundo.jpg` embutido | 633.697 B | 741.828 B |
| Sprites PNG embutidos | 10.183.191 B (18) | 10.097.118 B (18) |
| **Total BinaryData** | 10.816.888 B (10,32 MiB) | **10.838.946 B (10,34 MiB)** |
| Standalone Release (Linux) | 23.449.400 B | 23.479.208 B |
| VST3 `.so` Release (Linux) | 24.081.680 B | 24.115.616 B |

### Lacunas honestas do ciclo 5 (integração)

- Mojibake do vendor nas Classes do `moduleinfo.json` (bug do
  gerador JUCE; decisão manter × sem acento é do Gabriel).
- Centragem residual espelhada das rodas (~1 px de cena, Severa
  P1) declarada e aceita com os centros exatos do Otto.
- Faixa de madeira um passo mais clara/quente (Luzia/Severa):
  botão único chave 52→48 W se o Gabriel achar que passou; não
  mexido na integração.
- Azul/preto da gangorra um passo aquém do ciclo 4 e grão residual
  de parede a 512 samples (lacunas da Vera) — julgamento é no
  painel montado, entregue nas folhas acima.
- Ícone: aceitação em taskbar/Dock/menu 16/32 após build
  Windows/macOS continua pendente (aqui só Linux).
- ON de GLIDE/DECAY à esquerda dos rockers: inalterado (preço já
  registrado); estado lê pela ponta direita levantada.

## Fechamento ciclo 5 — rockers finais da Vera (512 samples)

Data: 27/12/2026 (noite). A Vera entregou o render final definitivo
dos 8 `assets/rocker_{laranja,azul,branco,preto}_{h,v}.png`
(512 samples, h 360×84 / v 168×180, mesmos nomes/dimensões —
BinaryData e código intactos, nenhuma mudança de fonte neste
fechamento). Rebuild Release completo (VST3 + Standalone +
snapshot + testes) verde, warnings só os pré-existentes
(`arcPath`/`placeSwitch w` e os de cabeçalho JUCE). **Sem push.**

- `engine_test`: **170 ok / 0 falhas** ("Todos os testes passaram").
- `editor_test` (xvfb): **118 ok / 0 falhas**, incluindo os checks
  de gangorra (crista ON/OFF em on1/noisePink/osc3Control/power).

Screenshots finais regenerados do binário rebuildado
(`snapshot` design 1280 / pequeno 832 / grande 2048; flip =
`snapshot <saida> 2 2048 flip`, booleanos invertidos + MODE
UNISON) e closes recortados do grande (knobs/output/rodas com
upscale 2× Lanczos; knobs-teclado (0,152) e plaqueta (1440,560)
recortes exatos). Conferidos visualmente em design (1280×860) e
pequeno (832×559, 0,65×): switches montados nas 4 cores e nas
duas orientações, leitura gangorra por crista/cunha nos dois
tamanhos, "ON" legível no pequeno, plaqueta/REVERB legíveis.
Na folha de switches o flip inverte todos os booleanos (azul do
MIXER/OUTPUT, laranja dos MODIFIERS e vertical OSC.3, branco
vertical WHITE/PINK, preto vertical POWER + LED, brancos
GLIDE/DECAY — nestes a inversão lê pela crista e é sutil na
escala da folha; diff medido na região GLIDE/DECAY do grande:
2.891 px >10 entre padrão e flip).

| Arquivo | Tamanho | Bytes |
|---|---|---|
| `painel-v0.7.2-3d.png` | 1280×860 | 1.023.245 |
| `painel-v0.7.2-3d-pequeno.png` | 832×559 | 503.503 |
| `painel-v0.7.2-3d-grande.png` | 2048×1376 | 2.369.306 |
| `painel-v0.7.2-3d-knobs.png` | 928×992 | 761.918 |
| `painel-v0.7.2-3d-knobs-teclado.png` | 992×1224 | 1.057.557 |
| `painel-v0.7.2-3d-plaqueta.png` | 512×416 | 208.190 |
| `painel-v0.7.2-3d-switches.png` | 1568×2022 | 1.248.703 |
| `painel-v0.7.2-3d-output.png` | 864×976 | 500.274 |
| `painel-v0.7.2-3d-rodas.png` | 735×795 | 348.849 |
| `docs/3d-ciclo5-ab.png` | 1976×1371 | 2.135.264 |

Standalone Release (Linux) 23.487.400 B; VST3 `.so` 24.123.808 B.
A/B atualizado com o painel ciclo 5 final à direita (ciclo 4
aprovado à esquerda, de `.backup-ciclo4-aprovado/`) e detalhes
OUTPUT/rodas dos dois ciclos.

### Ressalva honesta do fechamento

- No close OUTPUT, o "ON" do MAIN OUTPUT fica parcialmente coberto
  pela sombra/ponta inferior do rocker azul final (no A-440 o "ON"
  segue inteiro; no ciclo 4 os dois estavam inteiros). Idem, em
  menor grau, o "ON" do GLIDE encosta no rocker do DECAY no close
  das rodas. Bounds/hit não mudaram — é o envelope de sombra do
  sprite final sobre a serigrafia. Não mexido neste fechamento
  (só rebuild + screenshots); decisão de ajustar sprite ou
  posição do rótulo é dos juízes/Gabriel.
- Demais lacunas anteriores seguem valendo (mojibake do vendor
  nas Classes do `moduleinfo.json`, grão residual de parede a
  512 samples, ícone 16/32 pendente de build Windows/macOS).
