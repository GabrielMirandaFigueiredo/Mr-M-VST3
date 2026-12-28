# Referência medida — Mr. M (leitura obrigatória)

Decisão do Gabriel, 27/12/2026 17h56: **antes de modelar e ao julgar,
ler esta folha**. Ela compila o que já foi medido — principalmente
`docs/3d-agente-5-dora.md` (citado como **Dora §x**, que por sua vez
reaproveita o dossiê `docs/referencias-visuais.md`, citado como
**dossiê §x**) e as referências do Gabriel em
`~/workspace/user/media_library/image/`. **Nenhuma medida nova foi
inventada aqui**; o que é inferência está marcado **[inferência]** e o
que é recomendação de material (albedo/roughness) está marcado
**[recomendado]**, distinto do hex renderizado medido.

**Regras de leitura**

1. Hex de foto/mockup é cor **renderizada** (albedo × luz × exposição),
   não albedo. Não assar a luz quente no albedo (erro da v0.7.2).
2. Modelar o instrumento real e reproduzir o clima com **câmera + luz**,
   não deformando a geometria.
3. Onde foto real e mockup Exemplo 1 divergem, **vale a foto**; os
   erros de IA do mockup estão listados em Dora §9 e não se copiam.
4. Peça aprovada pelo Gabriel está **congelada** (§10): não tocar sem
   motivo registrado (`docs/checklist-visual.md`).

**Fontes-fonte (códigos usados nas tabelas)**

| Código | Arquivo | O que mostra |
|---|---|---|
| `ae07` | `image-ae07bcca.png` | knob seletor chicken-head: saia cônica larga, bico alto, linha branca descendo a frente do bico até a borda da saia, tampa de alumínio pequena |
| `e530` | `image-e530dc5c.png` | knob contínuo: saia facetada/lobulada, tampa concêntrica escovada, linha branca em sulco descendo a lateral até a saia |
| `a1b1`/`d678` | `image-a1b14abd.png`, `image-d6783c60.png` | switch laranja: cunha alta, ponta erguida × afundada, sombra profunda sob a ponta erguida |
| `13cc` | `image-13ccb98a.png` | painel: os dois tipos de knob + switches sob luz lateral; sombras dos knobs para baixo-direita |
| `3bdc` | `image-3bdc8d7d.png` | Minimoog real frontal |
| `924c` | `image-924c8fdf.png` | gangorra vermelha, perfil lateral |
| `a247` | `image-a2478612.png` | gangorra azul, perfil lateral |
| `219e` | `image-219eed33.png` | gangorra 3/4 |
| `ecbd`/`96a8` | `image-ecbdda4a.png`, `image-96a87842.png` | gangorras 3/4 |
| `8d8f` | `image-8d8f89d2.png` | fileira de gangorras vista de cima |
| `4876` | `image-487634de.png` | MIXER original instalado (estados ON/OFF no painel) |
| mockup | Exemplo 1 (`docs/exemplos-visuais/…caa67b4a….webp`, 1792×1152) | clima de luz/fundo; **nunca** texto, layout do OUTPUT nem cor saturada (Dora §9) |
| `86e6` | `image-86e6b306.png` | frontal limpa (reissue) — proporções projetadas |
| `f015`/`e8eb`/`fc2a` | `image-f0151095.png`, `image-e8eb9da5.png`, `image-fc2a4c7f.png` | 3/4 reissue (melhor perfil lateral), 3/4 baixo, vintage 3/4 frontal |

Atenção: `image-ea3e77a8.png` e `image-fdcbcd7e.png` **não são fotos** —
são o plugin Elektrostudio Virtual Model Mini; referência só de layout,
nunca de material/cor (Dora, fontes).

---

## 1. Knobs — 3 tipos (APROVADOS ciclo 4, congelados)

Corpo de baquelite preta acetinada **[recomendado: roughness
0,35–0,50, clearcoat ≤0,1]**, tampa de alumínio escovado radial,
sombra de contato + projetada curta para baixo-direita na placa
(Dora §4; sombra em `13cc`). Base a 1–2 mm da placa, com AO de
contato — colado lê adesivo, alto lê cogumelo (Dora §4).

| Tipo | Ø total | Tampa Ø | Altura | Assinatura | Fonte |
|---|---|---|---|---|---|
| **Seletor** RANGE/WAVEFORM (6 pos.) | 28–29 mm (saia 1,125") | 35–40% (~10–11 mm); Dora §11.4 refina p/ 38–42% lendo disco | 16–19 mm | chicken-head: saia cônica larga, bico alto, **linha/braço branco fino** descendo a frente do bico até a borda da saia (largura na base ≈1/6 do raio); saia quase lisa, 18–24 facetas só como variação de brilho | `ae07`, `13cc`; Ø dossiê §1 via Dora §4 |
| **FREQUENCY** (OSC 2/3) | 31–33 mm (o maior) | 60–68% (~20–22 mm) | 15–18 mm | disco de alumínio dominante + anel preto estriado estreito mas visível (12 relevos no sprite aprovado); linha branca lateral | `13cc`; dossiê §1 via Dora §4; relevos: sprite aprovado ciclo 4 |
| **Contínuo** (TUNE, VOLUME, CUTOFF…) | 24–26 mm | 55–62% (~14–16 mm) | 15–18 mm | saia facetada/lobulada (10 lobos no sprite aprovado; flautas 28–36 no alvo Dora §11.4 — vale o sprite congelado), **linha branca em sulco** descendo a lateral até a saia, legível no tamanho normal 1280×860 | `e530`, `13cc`; Ø dossiê §1 via Dora §4 |

- Razões de diâmetro: FREQUENCY 1,0 > seletor ~0,90 > contínuo ~0,78
  (Dora §4). OSCILLATOR-1 **não tem** FREQUENCY (espaço vazio com o
  rótulo).
- **Linha branca legível no tamanho normal**, não só no close —
  critério do Gabriel (`docs/checklist-visual.md`); nas fotos ela
  desce a frente/lateral até a saia (`ae07`, `e530`), não é tique na
  borda nem fio na ponta do bico.
- **Tampa**: quase plana, domo ≤2% do Ø da tampa (≤0,5 mm); reflexo
  **angular, não radial**: cunha clara de 70–110° no quadrante
  superior-esquerdo, oposto cinza médio, transição 25–40°.
  Renderizado-alvo: cunha `#D8D2C8`–`#E8E0D2`, meio-tom `#9A958C`,
  escuro `#6E6A64` (ΔL 85–110); teste: L em r=0,25R × r=0,75R difere
  ≤15 no mesmo eixo, ≥60 entre eixos no mesmo r; centro dentro de ±10
  da média (centro mais claro = domo/pérola, reprova). Escovado
  concêntrico 12–20 anéis, ΔL 4–8, só legível a 300%; bisel de borda
  3–5% do Ø um passo mais escuro; eixo da cunha varia ±15° e
  intensidade ±8% entre vizinhos, nunca dois adjacentes iguais
  (Dora §11.4; tampa concêntrica em `e530`). Sprite aprovado mede
  cunha × oposto ΔL≈79 (contínuo `#C2B8AC`×`#706962`; FREQUENCY
  L190×L111) — congelado, não "corrigir" para o alvo sem o Gabriel.
- **Saia**: corpo acetinado renderizado `#24211E`–`#2E2A26` no topo,
  ΔL crista×sulco 12–20, ondulação de silhueta 1,5–2,5% do raio
  (Dora §11.4). Nada de cilindro liso (checklist).

## 2. Switches — chaves gangorra (lever/paddle), NÃO palhetas

**Esta seção (Dora §12, ciclo 5) substitui Dora §5.1 e §11.1** onde
conflitam: não há emenda/degrau central a 48–52%, não há "metade
saliente × metade rente" de palheta plana. A peça é uma **alavanca
colorida dobrada** sobre pivô transversal; só ela aparece — **sem
metal, sem placa de montagem, sem pino, sem parafusos** (o metal das
fotos fica escondido sob o painel). **Tamanho e cores atuais
aprovados: só o formato muda** — envelope, footprint, hit e tabela de
cor (§8.2) ficam.

Medições PIL da Dora nas referências (bbox/topos por decil da parte
colorida): `924c`, `a247`, `219e`, `ecbd`, `96a8`, `8d8f`, `4876`;
silhueta/sombra também em `a1b1`/`d678`/`13cc`.

### 2.1 Perfil lateral (normalizado L = 1,00)

Envelope aprovado mantido: corpo lógico 44×19, frame de sprite
180×84, destino 90×42, alfa ~98×49 px de sprite (novo alfa dentro de
±2 px, mesmo centro). Largura W = 0,42–0,45 L. As alturas são a peça
**comprimida para o envelope aprovado**, não a altura real da peça
solta (nas fotos de perfil a crista chega a ~0,6–0,7 L acima da
placa; copia-se a **forma**, nas razões abaixo) (Dora §12.1).

| Ponto (X da ponta pressionada, Z p/ fora do painel) | X | Z | Fonte |
|---|---|---|---|
| Face da ponta pressionada | 0,00 | 0,02 → 0,25 | `924c`/`a247`/`219e` via Dora §12.1 |
| Topo do braço pressionado (≤3° do painel) | 0,00–0,30 | 0,25–0,26 | idem |
| Subida p/ a crista (inclinação média 16–20°; medido 16–17°) | 0,30–0,66 | 0,26 → 0,41 | medido em `924c`/`219e`/`a247` |
| **Crista transversal** (raio de topo 0,04–0,06 L) | **0,62–0,68** | **0,39–0,43** | pico ~68% em `924c`, ~70% em `219e`, ~65% em `ecbd` |
| Topo do braço levantado (desce 20–30°) | 0,66–0,97 | 0,41 → 0,27 | Dora §12.1 |
| Face da ponta levantada (altura 0,11–0,15 L) | 0,97–1,00 | 0,27 → 0,14 | idem |
| Face inferior do braço levantado (vão triangular) | 1,00 → 0,52 | 0,14 → 0,03 | idem |

Leituras que definem a peça:

- **Crista deslocada, não central**: 62–68% de L a partir da ponta
  pressionada (32–38% da levantada) — assinatura vista de cima em
  `8d8f`/`4876`. Crista a 50% = palheta do ciclo 4, reprova.
- Crista **0,14–0,18 L acima** do topo do braço pressionado (medido
  ~0,15–0,16 L em `924c`/`a247`/`219e`); topo da ponta levantada
  ≈ topo do braço pressionado (±0,04 L) — não é rampa monotônica.
- **Vão sob a ponta levantada**: altura máx. 0,12–0,16 L junto à
  ponta, afinando a zero em X≈0,50–0,58; na vista do painel é
  recorte triangular escuro (interior em sombra profunda, nunca cor
  saturada) — sombra profunda sob a ponta erguida em `a1b1`/`d678`.
- **Pivô** invisível em X=0,48–0,55 L, Z=0,10–0,16 L. Os dois estados
  são **a mesma malha rígida espelhada** em X (crista 66% ↔ 34%);
  a luz **não** espelha (§9).
- Topo 0,92–0,96× a base; paredes laterais verticais; coroa central
  ≤0,02 L; chanfro de borda 0,02–0,03 L; cantos em planta raio
  0,03–0,05 L (pílula = 0,21 L, reprova). **Sem sulco longitudinal,
  sem emenda desenhada** — a transição é mudança de inclinação ao
  longo de 0,06–0,10 L, lida por luz, não por linha.
- Corpo real de referência: 24–26 × 10–11 mm, razão 2,1–2,3:1
  (mockup mede 51×24 / 50×23 / 46×21 px = 2,13–2,19:1; frontal `86e6`
  28×11 e GLIDE 26×11 — GLIDE **não** é maior) (Dora §5.1/§11).
  Plástico acetinado **[recomendado: roughness 0,38–0,55]**.
  **Sem ponto/furo indicador** — estado = geometria + "ON" serigrafado.

### 2.2 Na vista do painel

1. **Banda da crista** transversal a 62–68% da ponta pressionada,
   levemente convexa p/ o lado levantado (centro adiantado
   0,01–0,02 L); segmento levantado projetado 30–36% de L, face
   inclinada ΔL 25–35 contra o topo pressionado (cor por **face**,
   não por metade) + faixa da face de extremidade 6–10% de L.
2. **Parede do lado da câmera**: 25–32% da altura projetada H no
   braço pressionado; no levantado **afina em cunha** até ≤40% disso
   na ponta, com vão triangular escuro de espessura projetada máx.
   12–18% de H junto à ponta. Parede uniforme = palheta, reprova.
3. Faces de extremidade projetadas **pressionada : levantada ≥1,6:1**
   (é o que se vê no MIXER de `4876`).
4. Verticais (OSC.3 CONTROL, WHITE/PINK, POWER): mesma peça girada
   90° **no plano do painel e renderizada nessa orientação** (luz e
   sombra fixas — não girar o sprite horizontal).
5. GLIDE/DECAY: comprimento 0,95–1,05× o switch do painel, altura
   igual ±5%, margem até a borda do painel esquerdo ≥0,45×H; "ON" sob
   o centro da metade/ponta levantada, desvio ≤15% do comprimento
   (Dora §11.3; mockup 46×21 contra azul 51×24, real `86e6` 26×11
   contra 28×11). Ressalva: no plugin atual o "ON" de GLIDE/DECAY
   está serigrafado à esquerda por falta de espaço, mas a geometria
   segue o original (ON = direita levantada); não espelhar a peça
   para seguir o glifo deslocado (Dora §12.3).

### 2.3 Leitura ON/OFF (qual ponta sobe)

Regra única: **a ponta levantada aponta para o rótulo da posição
selecionada** **[inferência nomeada: o estado elétrico não se
fotografa; evidência = padrão de patch plausível no MIXER de `4876`
— OSC 1/2 com direita levantada e "ON" sob a direita, EXTERNAL/NOISE
com esquerda levantada — e é a convenção que o painel já usa nos
horizontais e no WHITE/PINK]** (Dora §12.3).

| Switch | ON / selecionado | Contrato de frames |
|---|---|---|
| Horizontais (MIXER ×5, FILTER MOD., KEYBOARD 1/2, OSC. MODULATION, MAIN OUTPUT, A-440, GLIDE, DECAY) | **direita levantada**, crista a 62–68% a partir da esquerda | frame 1 = segunda ponta levantada |
| WHITE/PINK (vertical) | WHITE = **superior levantada**; PINK = **inferior levantada** | `invertRaised` |
| OSC.3 CONTROL e POWER (verticais, "ON" embaixo) | **inferior levantada**, crista a 62–68% a partir do topo | exige `invertRaised = true` (integração/Ciro) |

Contrato (não mudar): frame 0 = primeira ponta levantada (esquerda no
horizontal, superior no vertical), frame 1 = segunda (direita/
inferior). Um switch só, sem o par e sem zoom, tem de dizer o estado
pela ponta levantada + crista + vão — nos três tamanhos, inclusive o
pequeno (checklist; Dora §12.5).

### 2.4 Cores por uso

Ver tabela renderizada em §8.2. Código de cores (dossiê §2 via
Dora §5.2): **laranja** = modulação (OSCILLATOR MODULATION, OSC.3
CONTROL vertical, FILTER MODULATION, KEYBOARD CONTROL 1/2);
**azul-claro acinzentado** = áudio (5 do MIXER + WHITE/PINK vertical
+ MAIN OUTPUT + A-440) — é a cor que o mockup mais erra (azul médio
saturado); **branco-creme** = GLIDE/DECAY; **preto** = POWER
(vertical) com piloto vermelho Ø 4–5 mm acima, lente escura
avermelhada, glow ≤ mínimo. **Vermelho não existe no vintage** —
RETRIGGER/A-440 vermelhos do mockup vieram do Model Mini (Dora §9);
seguir o vintage salvo decisão contrária registrada do Gabriel.
OVERLOAD: lente redonda escura com aro metálico, apagada quase preta
(não LED vermelho aceso). PHONES: jack com aro prateado Ø ~14–16 mm
e furo preto (Dora §5.2).

### 2.5 Diagnóstico da reprovação das 8 opções (Gabriel, 27/12 20h00)

"Nenhum está legal. Não está parecendo o switcher original." Causas,
conferindo as 8 opções contra `4876`/`a1b1`/`8d8f`: (1) **perfil
ondulado** — a geometria anterior suavizava a gangorra numa onda
sinusoidal ("barra de sabão derretida"); o original é **planos retos**:
braço pressionado plano, rampa diagonal reta, braço levantado plano,
faces de extremidade verticais, cantos vivos. (2) **Câmera de perfil
demais** — o sprite mostrava a lateral/underside da peça; na vista do
painel a **face frontal domina** e o topo é uma faixa fina e clara.
(3) **Espessura/altura exageradas** em relação à largura; instalado, o
bloco é baixo (~2,5–3:1 largura:altura projetada). (4) Cor pastel
lavada e luz mole sem aresta viva. Correção (opções v2, sem juízes —
Gabriel julga): geometria refeita do zero em planos retos, degrau no
meio, faixa de topo fina, sombra curta; variantes A (fiel frontal
`4876`), B (degrau marcado da chave solta) e C (bloco + vão profundo
do close `a1b1`) em `docs/switches-opcoes-v2-painel.png`, script
`tools/switches_opcoes_v2.py`. Substitui a leitura de perfil de
§2.1/§2.2 onde ela induzia suavização; medidas de crista/envelope
seguem válidas.

## 3. MODE MONO/POLY/UNISON (APROVADO, congelado)

Adição do Gabriel, sem original. **Não é on/off e não tem relevo de
gangorra/rocker** (feedback do Gabriel 15h14; checklist) — isto
**substitui** o formato "três mini-palhetas" de Dora §11.3.

- Três botões **planos** chanfrados, corpo ~44×20, sprite 2 frames
  180×84, destino 90×42, bounds/hit inalterados (sprite aprovado).
- Estado só por **luz**: selecionado **aceso** (emissão laranja +
  halo contido no alfa; mediana medida `#DA7349`/`#DA744A`, L≈134–135)
  × demais **apagados** foscos (mediana `#251E19`/`#261F1A`, L≈31–32).
- Texto por cima: creme no aceso, cinza quente no apagado; rótulo
  "MODE" serigrafado fora da peça, como os demais rótulos.
- Fora de julgamento nos ciclos seguintes: não mexer (Dora §12;
  checklist).

## 4. Rodas pitch/mod e cavidade (desenho aprovado; perspectiva aprovada ciclo 5)

- Painel esquerdo: 82–92 mm de largura (11,4% da largura total,
  dossiê §3.4) × profundidade do teclado (~155 mm), placa preta
  horizontal, parafusos escuros nos cantos (Dora §1.5).
- Rodas: disco fino Ø 75–88 mm, espessura 9–12 mm, eixo horizontal
  transversal; só a borda aparece pela fenda. Fenda 13–16 mm ×
  78–92 mm, cantos quase retos (raio ≤2 mm), interior preto profundo.
  Face clara visível ≈9–10% da largura do painel esquerdo (dossiê
  §7.1). Centros das fendas a ~39% e ~80% da largura do painel
  esquerdo. Acima: GLIDE/DECAY com jacks de footswitch à esquerda
  (anel Ø 11–13 mm = 0,46–0,52× o comprimento do GLIDE; furo Ø
  6,5 mm = 52–58% do anel); PHONES anel 0,56–0,64× o rocker
  (14–16 mm), furo idem. **Não** pôr o knob LFO RATE do reissue
  (layout vintage, dossiê §7.1; Dora §1.5/§11.6).
- **Fenda preenchida**: face da roda = 65–75% da largura da fenda;
  vazio escuro de cada lado 12–18% da fenda, `#0D0B09`; **sem
  moldura/trilho/bezel** — borda da fenda é linha de ≤1 px no grande
  (Dora §11.5). Sprite aprovado mede face creme ~69% do vazio.
- **Cilindro, não lagarta**: centro da face renderizado `#E6D7BC`,
  bordas laterais `#CBB894` (ΔL 31, queda suave nos 20% externos);
  nos 15% finais do comprimento visível a face estreita p/ 55–70% da
  largura central e escurece ΔL 35–55 até sumir na fenda —
  extremidade cortada em quadrado reprova (Dora §11.5).
- **Estria**: 22–26 sulcos no trecho visível (período 4–4,5% do
  comprimento visível; mockup ~7 px em ~160 px), crista 55–65% do
  período, sulco `#D8C6A4` × crista `#E6D7BC` (ΔL 12–18), sulco
  1–2 px no grande, espaçamento irregular ±15%; no pequeno vira
  textura ΔL ≤10 (Dora §11.5). Material **[recomendado: albedo
  `#E9E6DC`, roughness 0,45–0,60]** — branco-creme opaco, **não**
  engrenagem amarela de dentes fundos do mockup (Dora §6/§9).
- Ponto de referência Ø 12–16% da largura da face (Ø real
  2,5–3,5 mm), `#2A241D`, sobre a crista, sem halo; PITCH centrado,
  MOD embaixo (mínimo) na apresentação (Dora §1.5/§11.5).
- **Perspectiva/cavidade (aprovado ciclo 5, 9,0/10)**: rodas
  assentadas com vãos laterais **paralelos** às bordas da fenda ao
  longo de todo o curso (shear −0,065, sem rotação; vãos L/R 2–5 px
  de cena, variação ≤1 px), extremidades afundando no escuro,
  estrias horizontais; desenho aprovado intacto (creme, estrias,
  tamanho). Integração condicionante: centro +1,3 px lógico em x
  (pitch 80→81,3, mod 140→141,3), ponto de referência acompanhando o
  shear (`dotX = centreX − 0,070 × (dotY − centreY)`) e hit-test
  inclinado seguindo a inclinação (checklist; julgamento ciclo 5).

## 5. Gabinete, painel e teclado

### 5.1 Proporções gerais

| Item | Valor | Fonte |
|---|---|---|
| Dimensões gerais (painel abaixado) | 727 × 435 × 146 mm, 44 teclas | dossiê §0 (reissue; museu 1971: 718×430×145) via Dora §1.1 |
| Razão largura:profundidade | 1,67:1 | idem |
| Altura da cama do teclado (base→topo das brancas) | 78–92 mm | **[estimado]** das fotos 3/4 (`f015`/`e8eb`) |
| Topo da testeira (painel levantado) | ~195–215 mm acima da base | depende do ângulo (§5.2) |
| Espessura das cheeks | 16–20 mm cada (~2,7% da largura cada) | frontal `86e6`, dossiê §3.4 |
| Chanfros externos | raio 2–4 mm; quinas frontais inferiores 3–5 mm | fotos 3/4; mockup exagera o arredondamento |
| Recuo sob o lábio frontal | vão escuro de 8–14 mm | mockup e `e8eb` |

Estrutura em profundidade (frente→trás, total 435 mm): lábio frontal
25–35 · teclado ~150 · faixa de madeira com plaqueta 75–95 · projeção
horizontal do painel inclinado ~110–130 · testeira/charneira 30–45.
Ajustar o ângulo, não as peças (Dora §1.1).

Alturas **projetadas** na vista frontal (% da altura do instrumento,
medido na frontal limpa `86e6`, dossiê §3.4/§7.2 — conferir o render,
não é geometria): testeira **7,7** · painel de knobs **39,7** · faixa
de madeira **17,4** · teclado+rodas **32,3** · base **2,9**.
Colunas do painel (% da largura útil): CONTROLLERS 13,8 ·
OSCILLATOR BANK 22,1 · MIXER 25,9 · MODIFIERS 22,1 · OUTPUT 12,2 ·
faixa POWER 3,9 (dossiê §7.2).

### 5.2 Painel inclinado (o número mais importante)

- Placa articulada na base; no uso das fotos 3/4 fica **30–38° para
  trás a partir da vertical** (52–60° da horizontal). **Alvo: 34° ±4°
  da vertical** **[inferência: encurtamento projetado do painel
  (0,24 contra ~0,30 real) e das brancas (5,2 contra 6,44) dão o
  mesmo fator ≈0,81 no mockup → painel e teclado a ~54° do eixo
  óptico, fechando com câmera a ~36° de elevação]** (Dora §1.2).
- Placa: largura útil ~685–695 mm (entre faixinhas laterais de
  alumínio de 6–10 mm, dossiê §3.2), altura ao longo da inclinação
  200–215 mm, espessura 2–3 mm sobre chassi; bordas laterais mostram
  o alumínio claro do chassi.
- Knobs/switches perpendiculares à placa (eixo a 34° da vertical) —
  é isso que faz as tampas pegarem o reflexo e as sombras caírem
  "para baixo" na placa.
- Painel vertical + câmera inclinada faz o teclado sumir; painel a
  45° "deita" e os knobs apontam p/ o teto.

### 5.3 Testeira, faixa, cheeks, lábio

- **Testeira**: face frontal 32–42 mm de altura, profundidade (topo)
  28–38 mm, 2–3 parafusinhos escuros Ø 4–5 mm na face (mockup põe 4
  prateados grandes: não copiar). Topo é plano que pega luz e projeta
  sombra fina sobre o topo do painel (Dora §1.3).
- **Faixa de madeira** entre painel e teclas: quase plana, inclinação
  5–12° da horizontal descendo p/ a frente; maior superfície de
  madeira visível; plaqueta à direita (§6). No mockup a faixa é mais
  baixa que no real (câmera alta encurta) — modelar pelo real.
- **Cheeks**: perfil lateral **em degrau**, não rampa contínua (erro
  do mockup): atrás sobe até a charneira; borda superior desce em
  linha reta inclinada até acima do teclado e termina em bloco frontal
  mais alto que o lábio, quina chanfrada (`f015` perfil esquerdo,
  `e8eb`). Cheek esquerda interrompida pelo bloco das rodas, ~10–15 mm
  abaixo do topo da cheek.
- **Lábio frontal**: face vertical 28–38 mm, recuada 2–6 mm em
  relação à frente das teclas, chanfro superior 3–5 mm, sombra de
  contato sob as frentes das brancas. Mockup faz lábio grosso/
  arredondado tipo almofada: reduzir.

### 5.4 Teclado

- **44 teclas, F a F: 26 brancas, 18 pretas**; padrão de pretas
  começa em F# (grupo de 3 à esquerda) — conferir contra a frontal
  limpa `86e6`/`3bdc`, não contra o mockup (dossiê §3.3).
- Branca: passo 23,0–23,6 mm (26 × 23,3 ≈ 606 mm), comprimento
  visível 145–152 mm, altura do bloco 20–23 mm, frente com lábio
  (face avança 3–5 mm e desce abaixo do topo), cantos frontais raio
  1–1,5 mm, vão entre brancas 0,7–1,1 mm (mockup: vão largo/irregular,
  não copiar).
- Preta: comprimento 60–65% do visível da branca (92–98 mm),
  silhueta 11,5–13,2 mm de largura (49–56% do passo, dossiê §7.4),
  topo plano 8–9,5 mm, chanfros laterais 1,5–2 mm, altura acima da
  branca 11–13 mm, topo levemente inclinado (mais alto atrás), frente
  chanfrada a 45° nos cantos; laterais afinam p/ o topo — não é
  paralelepípedo.
- Atrás das pretas: linha de sombra/feltro escura e fina (2–4 mm
  visíveis). **Sem faixa vermelha visível** (dossiê §3.3).
- Brancas terminam alinhadas; trapézio do mockup é perspectiva da
  câmera, não geometria.

### 5.5 Madeira e painel (material)

- **Madeira**: nogueira escura avermelhada sob luz quente. Veio
  horizontal na faixa/testeira/lábio; nas cheeks ao longo da
  profundidade. Bandas longitudinais irregulares de 2–9 mm, bordas
  difusas, ΔL ±6–12/255; 2–4 linhas de veio mais escuras descontínuas
  (ΔL −14 a −22); poros finos (ΔL −8 a −16); **nenhum período
  regular** (repetição mensurável = laminado/MDF). Mockup exagera
  veio "catedral" de mogno envernizado: copiar a temperatura, não o
  desenho. Bump só de poros, 0,1–0,25. **[Recomendado: roughness
  0,45–0,60, clearcoat 0,15–0,30]** — acetinado; <0,3 lê piano,
  >0,7 lê MDF pintado (Dora §2; dossiê §7.4).
- **Painel**: metal pintado/powder-coat **[recomendado: metalness
  0,0–0,2, roughness 0,62–0,78]**, textura fina casca de laranja
  (bump 0,05–0,15, escala ~0,2–0,4 mm), **sem escovado horizontal**,
  sem especular definido — só gradiente suave (topo ~10% mais claro
  que a base, pela inclinação). Serigrafia branco-creme, opacidade
  88–96% (2–3 rótulos a 75–85%), divisórias ~0,4 mm a ~55%, títulos
  na base das colunas sem bold (título:rótulo:numeral ≈ 1 : 0,55 :
  0,47, dossiê §7.5), sem relevo. Conteúdo correto é o do dossiê
  §1–2; texto do mockup é gibberish (Dora §9) e serigrafia tem de ser
  correta e nítida em 0,65×–1,6× (checklist) (Dora §3).

## 6. Plaqueta

- Retângulo preto acetinado **~2,1:1** (dossiê §3.3/§7.3), margem
  direita ≈1,5 passo de tecla, centrada na faixa de madeira, inteira
  sobre a faixa com margem — nenhuma preta cruza a plaqueta.
- Texto **"Mr. M" + "Versão: X.Y.Z"** legível no tamanho padrão,
  versão vinda do build (checklist; versão na plaqueta é pedido
  expresso do Gabriel). Nome é intencional; **não** copiar logo
  "moog", bisel metálico espelhado nem parafusos grandes do mockup
  (Dora §5.2/§7/§9).
- Material **[recomendado: albedo `#151517`–`#1C1C1E`, roughness
  0,35–0,50]**, cantos raio ~2 mm, sombra projetada curta sobre a
  faixa, texto branco-creme sem estourar. Renderizado medido no ciclo
  5: `#18130E` (L19,7), com glint de aresta (coat 0,16, roughness
  0,30–0,46 no render aprovado).
- Parafusos do instrumento: escuros, Ø 4–5 mm, fenda/Phillips
  discreta, só na testeira (2–3), cantos do painel esquerdo e
  flanqueando as fendas das rodas. Aros de PHONES/jacks: metal
  escovado **[recomendado: roughness 0,35–0,50]**, leve tarnish, sem
  cromado espelhado; anel renderizado com highlight `#CFC6B8`, meio
  `#8A8378`, sombra `#3E3A34` (ΔL ≥70 ao redor — é o que lê metal),
  furo `#0A0908` com crescente interno fino na borda inferior interna
  (Dora §7/§11.6).

## 7. Teclas e rodas (material)

- **Brancas**: albedo **[recomendado `#F2EEE3`–`#F5F1E8`]** (marfim;
  o creme renderizado é da luz — albedo amarelo-manteiga é erro do
  Model Mini), roughness 0,28–0,42, clearcoat 0,1–0,25; variação
  tecla a tecla ±2% de luminosidade, 5–8 teclas 3–6% mais amareladas
  (dossiê §7.4). Sombra entre teclas mais profunda no fundo, fio de
  luz na aresta frontal superior (Dora §6).
- **Pretas**: albedo **[recomendado `#17171A`–`#1E1E22`]**, roughness
  0,18–0,30 (mais brilhantes que as brancas: topo pega especular
  quente, frente quase preta — contraste que lê "ébano"); fio de luz
  de 1 px na aresta frontal, sombra projetada curta sobre as brancas
  vizinhas, para baixo-direita.
- **Feltro/sombra de fundo**: linha escura atrás das pretas, sem
  vermelho (§5.4).

## 8. Cores — hex medidos

### 8.1 Superfícies (renderizado medido × albedo recomendado)

| Superfície | Renderizado medido | Fonte | Albedo [recomendado] |
|---|---|---|---|
| Faixa de madeira | `#6F381B` (sheen até ~`#B87C5B` dessaturado) | mockup, mediana PIL Dora §2.1 | `#7A4526`–`#86502C` |
| Faixa (foto real) | `#BE7433` | frontal limpa `86e6` (cerejeira clara do reissue) | — não usar como albedo 3D |
| Testeira (face / topo sob luz) | `#683216` / ~`#B25E28`; foto ~`#BF7533` | mockup / fotos | `#7A4526` (mesma madeira) |
| Cheeks / lábio (em sombra) | ~`#592B11` / ~`#421E0C` | mockup | idem — diferença é luz, não material |
| Painel | mediana `#241D19`, áreas livres ~`#372C24` | mockup | `#232527`–`#2B2E30` (grafite neutro frio) |
| Painel (fotos) | grafite `#404040`–`#505050`; vintage `#293342` azulado | `86e6` / dossiê §3.2 | idem |
| Serigrafia | creme quente sob a luz | mockup/fotos | `#E8E4DA` |
| Brancas | `#F0D9BC`–`#F9E7CF` | mockup sob luz quente | `#F2EEE3`–`#F5F1E8` |
| Fundo de estúdio | centro `#51443D`, cantos `#2E2520` (queda ~40%) | mockup, Dora §8 | — (gradiente, não preto) |
| Plaqueta | `#18130E` | render ciclo 5 aprovado | `#151517`–`#1C1C1E` |

Ciclo 5 aprovado (luz mais visível, §9) renderiza, medianas PIL na
cena 1280×824: painel meio `#2E241B`/`#2F241B`, topo sombreado
`#2A2118`/`#292017`, faixa `#7C421F`, branca frente `#E3CFBC`/
`#EDDBCD` (sem estourar), fundo esq. `#443020` × dir. `#2F2117`.
A faixa ficou ~9 L mais clara que o alvo `#6F381B` do mockup — é o
"mais visível" pedido; se passar do ponto, o botão é chave 52→48 W,
sem redesenho.

**Erros de cor a não repetir**: albedo de madeira `#56301A` (v0.7.2,
quase preto sob luz quente) e `#A96A34`–`#C07030` do dossiê §3.1 como
albedo (era cor de foto clara p/ 2D; em 3D lava p/ laranja); painel
preto puro `#0A0A0A` (mata serigrafia e sombras) ou pintado de marrom
(o preto quente vem da luz).

### 8.2 Switches (renderizado-alvo sob a luz quente; mesma matiz nas faces, Δmatiz ≤3°, só luminância muda)

| Cor | Face funda/pressionada | Face saliente/levantada* | ΔL | Parede/vão |
|---|---|---|---|---|
| Azul | `#6E8B96` | `#8FA9B1` | 29 | `#546E79` |
| Laranja | `#A84A16` | `#D46524` | 29 | `#7E380F` |
| Branco-creme (GLIDE/DECAY) | `#D3C3AC` | `#EFE3CE` | 31 | `#B3A189` |
| Preto (POWER) | `#171512` | `#38322B` | 30 | `#0E0D0B` |

Fonte: Dora §11.2 (alvos derivados do mockup corrigido pelas fotos;
mockup renderiza laranja mediana `#C5692E` saturado até neon e azul
`#6589A6` saturado demais — alvo azul renderizado ~`#7E9CA8`, mais
pálido que o mockup; branco-creme do mockup `#E2BF8C` é amarelo da
luz, albedo é `#E8E4DA`). Albedos [recomendados]: laranja
`#D95F1E`–`#E86A24`, azul `#7FA3B0`–`#93BEC9`, branco-creme
`#E8E4DA`, preto `#1A1A1A` (Dora §5.2).

\* Na gangorra (§2) a cor acompanha a **face/geometria**, não o lado:
subida p/ a crista é a faixa mais clara; descida do braço levantado e
face de extremidade são as mais escuras (ΔL 25–35 contra o topo
pressionado); parede/vão um passo abaixo (ΔL −18 a −28 abaixo da face
funda). Ao trocar o estado, geometria espelha e luz recalcula — os
frames não são espelhos em luminância, mas em ambos
|ΔL topo pressionado × descida levantada| ≥20 (Dora §12.4).
Conferências: azul saliente continua azul (B>R por ≥25); branco-creme
quente (R−B ≥28 na saliente); laranja sem neon (abaixo do `#FC962F`
medido no mockup).

**Ressalva registrada**: o sprite aprovado do ciclo 4 mede ΔL maior
que o alvo acima (laranja `#D7693C`×`#A6400A` Δ≈42–43; azul
`#94A9A9`×`#678284` Δ≈40, B−R 21–31; branco `#E2D6C8`×`#C0B09C`
Δ≈38; preto Δ≈21–23) — foi o Δ maior p/ ON/OFF inequívoco. Tamanho e
cores atuais estão aprovados (§2): **não recolorir** para a tabela sem
o Gabriel decidir qual vale.

### 8.3 MODE, knobs, rodas (renderizado medido)

| Item | Hex medido | Fonte |
|---|---|---|
| MODE aceso × apagado | `#DA7349` L134 × `#251E19` L31 | sprite aprovado ciclo 4 |
| Tampa de knob (cunha × oposto) | `#C2B8AC` L185 × `#706962` L106 (Δ79) | sprite aprovado; alvo Dora §11.4 em §1 |
| Saia de knob (topo) | `#24211E`–`#2E2A26` | alvo Dora §11.4 |
| Roda (centro × bordas × sulco) | `#E6D7BC` × `#CBB894` × `#D8C6A4` | alvo Dora §11.5; sprite mede centro `#D3C8BA` L201 |
| Vão da fenda das rodas | `#0D0B09` | Dora §11.5 |
| Ponto de referência da roda | `#2A241D` | Dora §11.5 |

## 9. Luz e sombra esperadas

Clima aprovado: estúdio escuro quente, anos 70, luz intencional e
percebível sem lavar serigrafia nem esconder controles (checklist;
ciclo 5 aprovado 8,0/10).

- **Key**: softbox acima, à frente e **levemente à esquerda**,
  3200–4000 K (render aprovado ~3300 K, linear (1,0/0,64/0,38),
  posição (−1,05, −0,45, 1,35) m → alvo (0, 0,18, 0,16); 52 W,
  0,24×0,16 m). Evidência nas referências: sombras dos knobs para
  baixo-direita em `13cc`; sombra forte no recesso do switch com luz
  quente de cima-esquerda em `d678`. Ângulo estimado **[inferência]**:
  elevação 50–65°, azimute 10–20° à esquerda do eixo da câmera
  (Dora §8).
- **Sombras**: curtas, macias, **para baixo-direita** (vetor de tela
  ~(+0,45, +1,0)); deslocamento ≈15–25% do Ø do knob no mockup,
  25–35% da altura da peça no render ciclo 5; penumbra larga
  (≈30–50% do tamanho do objeto no mockup; ~¼ do comprimento no
  ciclo 5), núcleo de contato escuro encostado na base. Sombra dura
  e longa = sol de meio-dia, não é o alvo. AO em toda junção: base
  dos knobs, fendas das rodas, vão entre teclas, plaqueta, recesso
  do painel sob a testeira (topo mais escuro que o meio, serigrafia
  legível).
- **Por peça**: topo da testeira e sheen da faixa são os pontos mais
  claros da madeira; pretas com especular no topo e sombra sobre as
  brancas; faixa projeta sombra sobre a cama do teclado; plaqueta com
  sombra curta sobre a madeira; cheek direita separada do fundo
  (rim frio mínimo atrás-direita, 4 W (0,72/0,82/1,0), só fio de
  aresta — nos switches, no máximo ~1 px na aresta superior-direita;
  se brigar com o sprite aprovado, omitir). **Sem segunda sombra.**
- **Switch gangorra**: sob a ponta levantada, cunha de sombra sobre o
  painel deslocada 0,03–0,06 L para baixo-direita, penumbra larga,
  opacidade 35–50%, somada ao vão triangular escuro — sinal mais
  forte do estado; sob a ponta pressionada, só fio de contato
  (≤0,02 L). Estado lido só por troca de cor, sem crista deslocada e
  sem vão, reprova (Dora §12.4). No preto do POWER a leitura vem de
  crista + vão + cunha, não de clarear a cor.
- **Fill/fundo**: preenchimento fraco frontal levemente frio/neutro
  (~25–35% da key no mockup; no render aprovado, mundo 0,13 e fill
  0,02 da chave) só p/ faces frontais não virarem silhueta. Fundo:
  gradiente radial quente, poça deslocada p/ cima-esquerda (centro
  aprovado `#654C34`, meio `#4E3B2C`, borda `#2A2018`), queda p/ o
  canto inferior-direito, vinheta 15–25% (aprovado 24%). Chão: faixa
  escura difusa sob o gabinete, sem reflexo de piso.
- **Exposição**: pretos do painel abertos (serigrafia e textura
  legíveis), brancas sem estourar (topo ~`#F9E7CF` no mockup, abaixo
  do branco puro), saturação contida exceto laranja/azul dos
  switches.
- **Câmera** (p/ conferir proporções): frontal, azimute 0–3°,
  elevação ~32–38°, FOV vertical 28–36° (≈60–85 mm equiv.),
  instrumento a 94–96% da largura do quadro; topo ~3–4% mais estreito
  que a frente (Dora §8). Combinada ao painel a 34°, a serigrafia
  fica legível e o teclado aparece de cima sem vista aérea.

## 10. Aprovado / congelado pelo Gabriel — não mexer

| Item | Estado | Fonte da decisão |
|---|---|---|
| **Knobs (3 tipos)** com relevo das fotos + linha branca | Aprovados ciclo 4 — **congelados**, fora de julgamento | checklist 17h56; Dora §12 |
| **MODE** aceso/apagado, sem relevo | Aprovado — **congelado**, fora de julgamento | checklist; feedback 15h14 |
| **Switches**: tamanho, cores atuais, envelope/footprint/hit | Aprovados — **só o formato muda** p/ gangorra (§2) | Dora §12; checklist |
| **Rodas**: desenho (creme, estrias, tamanho) + perspectiva casando com a cavidade | Aprovadas ciclo 5 (9,0/10), condicionadas à integração do centro +1,3 px/ponto com shear/hit inclinado | julgamento ciclo 5; checklist |
| **Iluminação** mais visível/artística (mesma direção da chave) | Aprovada ciclo 5 (8,0/10), ressalvas P2 (faixa no limite do quente; remendo da cheek esquerda) | julgamento ciclo 5; checklist |
| **Plaqueta** "Mr. M" + "Versão: X.Y.Z" do build | Pedido expresso — manter | checklist |
| Proporções, âncoras e fundo radial | Aprovados (ciclos anteriores) | relatórios Otto/Luzia |
| Esta folha + `docs/checklist-visual.md` | Leitura obrigatória antes de modelar e ao julgar; preview leve julgado antes do render pesado; entrega com A/B novo × anterior × referência | decisão do Gabriel 27/12/2026 17h56 |

**Não copiar do mockup Exemplo 1** (resumo de Dora §9): serigrafia
gibberish e escalas inventadas; OUTPUT do Model Mini (RETRIGGER/A-440
vermelhos, sem PHONES); coluninha de MODIFIERS errada; plaqueta grande
com bisel metálico; testeira com 4 parafusos prateados; cheeks em
rampa contínua; lábio almofada; madeira mogno "catedral" envernizada;
azul saturado e laranja neon; rodas largas amarelas de engrenagem;
ponteiro do seletor como cunha larga e tampas espelhadas/clones;
vão irregular entre brancas e albedo creme-amarelo das teclas;
painel preto quente chapado com serigrafia bold estourada.
**Manter do mockup**: clima de luz quente sobre fundo escuro, madeira
escura avermelhada, painel inclinado legível, teclado visto de cima,
sombras curtas macias, plaqueta à direita, rodas à esquerda com
GLIDE/DECAY acima, código laranja/azul/branco/preto no espírito
certo (cores corrigidas em §8.2).

## 11. Checklist rápido de conferência (modelar e julgar)

1. Painel 34°±4° da vertical; câmera 32–38°, FOV vertical 28–36°;
   instrumento a 94–96% da largura; alturas projetadas ±2 pp de
   7,7 / 39,7 / 17,4 / 32,3 / 2,9 (%).
2. Knobs congelados: razões Ø 1,0/0,90/0,78, tampas ~64%/40%/58%
   (FREQUENCY/seletor/contínuo), relevo e linha branca das fotos
   `ae07`/`e530` legíveis a 1280×860; nada de cilindro liso.
3. Switch = gangorra: crista a 62–68% da ponta pressionada, vão
   triangular sob a levantada, parede em cunha, faces ≥1,6:1, sem
   metal/placa/pino, sem emenda desenhada; ON pela ponta levantada
   (§2.3) legível isolado e no pequeno; envelope/cores/hit intactos.
4. MODE plano aceso/apagado, sem relevo — intocado.
5. Rodas estreitas (face 65–75% da fenda, 9–10% do painel esquerdo),
   vãos paralelos à fenda, estria rasa, ponto de referência; hit
   seguindo a inclinação.
6. Teclas 26+18 (F a F), pretas 60–65% do comprimento e 49–56% do
   passo, sem feltro vermelho, nenhuma preta sobre faixa/plaqueta.
7. Renderizado (não albedo): faixa ~`#6F381B`–`#7C421F`, painel
   ~`#241D19`–`#2F241B`, fundo quente com poça cima-esquerda,
   brancas creme sem estourar, laranja sem neon, azul pálido
   acinzentado.
8. Sombras curtas/macias p/ baixo-direita, AO nas junções, vinheta
   15–25%, serigrafia correta e nítida em 0,65×–1,6×, plaqueta
   "Mr. M" + versão legível, hit exato nos 3 tamanhos, A/B entregue
   (novo × anterior × referência do Gabriel).

### 2.6 Correção do Gabriel (27/12 20h03–20h07) — leitura definitiva do perfil

As opções v2 foram reprovadas ("parece uma folha, não tem profundidade
e perspectiva") e a leitura em Z/degrau com crista deslocada a 65–68%
foi corrigida por ele: **não é um Z, é um V bem aberto e simétrico; o
sulco da peça plástica fica exatamente no meio**. Desenho dele
(`image-5adcf543.png`, verde × vermelho): **a peça é como metade de um
círculo, com um triângulo de corte na parte superior** — fundo curvo,
pontas laterais altas e arredondadas, sulco em V no centro. Ao atuar,
a peça gira no pivô central: um braço desce, o outro sobe (_/ ↔ \_).
Bloco retangular com degrau/rampa deslocada (desenho vermelho) está
errado. Modelagem v3 em `tools/switches_opcoes_v3.py` (Blender, bloco
3D com profundidade, câmera em perspectiva do painel), opções em
`docs/switches-opcoes-v3-painel.png`, sem juízes — Gabriel julga.
Detalhe (Gabriel 20h11, desenho `image-71c51b16.png`): o corte
triangular tem dois catetos a partir do sulco central; em cada estado
(ON ou OFF, espelhos) **um cateto fica em linha reta, paralelo ao
solo/painel** (braço pressionado) e o outro sobe inclinado (braço
levantado). Inclinação da peça = meio-ângulo do V.
