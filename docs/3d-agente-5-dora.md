# 3D — Agente 5 (Dora, arquivista): acabamento fotorrealista do Mr. M

Data: 27/12/2026. Alvo: fotorrealismo próximo do mockup **Exemplo 1**
(`docs/exemplos-visuais/media-generation-crie-um-exemplo-visual-de-inte-0-caa67b4a-9781-4ac9-9aa2-ac40c1844647.webp`,
1792×1152), sem copiar os erros de IA dele (§9). Qualidade primeiro.

**Fontes lidas:** mockup Exemplo 1; fotos locais `image-86e6b306.png`
(frontal limpa, reissue), `image-fc2a4c7f.png` (vintage 3/4 frontal),
`image-e8eb9da5.png` (3/4 baixo), `image-f0151095.png` (3/4 reissue,
melhor perfil lateral), `image-ea3e77a8.png` e `image-fdcbcd7e.png`
(**não são fotos**: são o plugin Elektrostudio Virtual Model Mini v1.04,
praticamente a mesma captura — referência só de layout, nunca de
material/cor); dossiês `docs/referencias-visuais.md` (medições pixel a
pixel dos ciclos 1–2, aqui reaproveitadas e citadas como "dossiê §x") e
`docs/v0.7.2-candidata.md`. Busca web não foi necessária: o dossiê já
traz dimensões/fatos com fontes; nenhuma imagem externa foi baixada.

**Método dos hex:** medianas de pixels (PIL) amostradas por mim no
mockup em 27/12/2026 + amostragens do dossiê nas fotos. Hex de foto/
mockup é cor **renderizada** (albedo × luz × exposição), não albedo.
Por isso cada material traz duas coisas: (a) o hex renderizado medido,
para conferir o render final; (b) o albedo recomendado para o material
PBR sob luz neutra. **Não assar a luz quente no albedo** — foi o erro
da v0.7.2 (madeira mediana `#56301A`, escura demais; o mockup renderiza
a faixa em `#6F381B`, e isso já inclui luz quente e sombra).

**Regra de ouro da cena:** modelar o instrumento real (mm, §1) e
reproduzir o mockup com **câmera + luz** (§8), não deformando a
geometria. O mockup é uma foto frontal-alta de um painel inclinado;
quem inclina é o painel e quem olha de cima é a câmera.

---

## 1. Geometria — Otto (modelagem)

Unidade: mm reais. Largura total 727 = 1,000 se preferirem normalizar.

### 1.1 Gabinete e proporções gerais

| Item | Valor | Fonte/nota |
|---|---|---|
| Dimensões gerais (painel abaixado) | **727 × 435 × 146 mm**, 44 teclas | dossiê §0 (reissue; museu 1971: 718×430×145) |
| Razão largura:profundidade | **1,67:1** | idem |
| Altura da cama do teclado (base→topo das brancas) | 78–92 mm | estimado das fotos 3/4 |
| Altura do topo da testeira (painel levantado, uso) | ~195–215 mm acima da base | depende do ângulo, §1.2 |
| Espessura das cheeks (laterais de madeira) | **16–20 mm** cada | frontal: ~2,7% da largura cada (dossiê §3.4) |
| Chanfros externos do gabinete | raio **2–4 mm**; quinas frontais inferiores 3–5 mm | fotos: quina viva mas não cortante; mockup exagera o arredondamento |
| Recuo/sombra sob o lábio frontal | vão escuro de 8–14 mm antes da base recuar | mockup e 3/4 baixo |

Estrutura em profundidade (frente→trás, total 435): lábio frontal
25–35 · teclado (comprimento visível da branca) ~150 · faixa de madeira
com plaqueta 75–95 (superfície superior levemente inclinada) · projeção
horizontal do painel inclinado ~110–130 · testeira/charneira atrás
30–45. Os intervalos somam ~435 com o ângulo de §1.2; ajustar o ângulo,
não as peças.

Alturas projetadas na vista frontal (fração da altura do instrumento,
medido na frontal limpa, dossiê §3.4/§7.2) — usar para conferir o
render na câmera do §8, não como geometria: testeira **7,7%** · painel
de knobs **39,7%** · faixa de madeira **17,4%** · teclado+rodas
**32,3%** · base **2,9%**. Colunas do painel (% da largura útil):
CONTROLLERS 13,8 · OSCILLATOR BANK 22,1 · MIXER 25,9 · MODIFIERS 22,1 ·
OUTPUT 12,2 · faixa POWER 3,9 (dossiê §7.2).

### 1.2 Painel inclinado (o número mais importante)

- O painel é uma placa articulada na base (charneira junto à faixa de
  madeira). No uso típico das fotos 3/4 ele fica **30–38° para trás a
  partir da vertical** (52–60° a partir da horizontal). Alvo: **34° da
  vertical**.
- Placa do painel: largura útil ~685–695 mm (entre as faixinhas
  laterais de alumínio de 6–10 mm, dossiê §3.2), altura ao longo da
  inclinação **200–215 mm**, espessura 2–3 mm sobre chassi; bordas
  laterais mostram o alumínio claro do chassi.
- Por que 34°: no mockup, o encurtamento projetado do painel
  (altura projetada/largura ≈ 0,24 contra ~0,30 real) e o das teclas
  brancas (comprimento projetado/passo ≈ 5,2 contra 6,44 real) dão o
  mesmo fator ≈ 0,81 — ou seja, painel e teclado estão ambos a ~54° do
  eixo óptico, o que fecha com painel a 34° da vertical + câmera a
  ~36° de elevação (§8). Se Otto modelar o painel vertical e Luzia
  inclinar a câmera, o teclado some; se modelar a 45°, o painel
  "deita" e os knobs apontam para o teto. **34° ± 4°.**
- Knobs/rockers são perpendiculares à placa (eixo a 34° da vertical,
  apontando para cima-frente) — é isso que faz as tampas de alumínio
  pegarem o reflexo do mockup e as sombras caírem "para baixo" na
  placa (§8).

### 1.3 Testeira, faixa, cheeks, lábio

- **Testeira** (acima do painel): peça de madeira que coroa a placa,
  face frontal de **32–42 mm** de altura, profundidade (topo) 28–38 mm,
  com 2–3 parafusinhos escuros (Ø 4–5 mm) na face — o mockup põe 4
  parafusos prateados grandes: não copiar (§9). O topo da testeira é
  plano superior que pega luz (§8) e projeta sombra fina sobre o topo
  do painel.
- **Faixa de madeira** entre painel e teclas: superfície larga e quase
  plana, inclinação suave (5–12° da horizontal, descendo para a
  frente), é a maior superfície de madeira visível; plaqueta à direita
  (§3.3 do dossiê: ~2,1:1, margem direita ≈ 1,5 passo de tecla,
  centrada na faixa). No mockup a faixa é proporcionalmente mais baixa
  que no real (a câmera alta a encurta) — modelar pelo real, conferir
  pelo render.
- **Cheeks**: perfil lateral **em degrau**, não rampa contínua (erro do
  mockup): atrás, a cheek sobe até a charneira do painel; a borda
  superior desce em linha reta inclinada da charneira até acima do
  teclado e termina num bloco frontal mais alto que o lábio, com
  quina chanfrada. Ver `image-f0151095.png` (perfil esquerdo) e
  `image-e8eb9da5.png`. A cheek esquerda é interrompida pelo bloco do
  painel das rodas (§1.5), que fica ~10–15 mm abaixo do topo da cheek.
- **Lábio frontal** (abaixo das teclas): face vertical de **28–38 mm**,
  levemente recuada em relação à frente das teclas (2–6 mm), com
  chanfro superior de 3–5 mm e sombra de contato sob as frentes das
  brancas. O mockup faz o lábio grosso e arredondado como almofada:
  reduzir.

### 1.4 Teclado

- **44 teclas, F a F: 26 brancas, 18 pretas** (dossiê §3.3). Padrão de
  pretas começa em F# (grupo de 3 à esquerda) — conferir o padrão
  contra a frontal limpa, não contra o mockup.
- Branca: passo **23,0–23,6 mm** (26 × 23,3 ≈ 606 mm), comprimento
  visível **145–152 mm**, altura do bloco 20–23 mm, frente com lábio
  (a face frontal avança 3–5 mm e desce abaixo do nível do topo),
  cantos frontais raio 1–1,5 mm, vão entre brancas **0,7–1,1 mm**
  (sombra fina e regular; no mockup o vão é largo e irregular).
- Preta: comprimento **60–65%** do visível da branca (**92–98 mm**),
  silhueta total **11,5–13,2 mm** de largura (49–56% do passo, dossiê
  §7.4) com topo plano de 8–9,5 mm e chanfros laterais de 1,5–2 mm,
  altura acima da branca **11–13 mm**, topo levemente inclinado
  (mais alto atrás), frente chanfrada a 45° nos cantos. Não é um
  paralelepípedo: as laterais afinam para o topo.
- Atrás das pretas, junto à faixa de madeira: linha de sombra/feltro
  **escura e fina** (2–4 mm visíveis). **Sem faixa vermelha visível**
  (dossiê §3.3) — o feltro vermelho de piano não aparece no Minimoog.
- As brancas terminam alinhadas; nada de teclas em leque/trapézio na
  geometria (o trapézio do mockup é perspectiva da câmera, §8).

### 1.5 Rodas pitch/mod e painel esquerdo

- Painel esquerdo: **82–92 mm** de largura (11,4% da largura total,
  dossiê §3.4) × profundidade do teclado (~155 mm), placa preta
  horizontal (não inclinada como o painel principal), parafusos
  escuros nos cantos.
- Rodas: disco fino de **Ø 75–88 mm, espessura 9–12 mm**, eixo
  horizontal transversal; só a borda aparece pela fenda. Fenda:
  **13–16 mm** de largura × **78–92 mm** de comprimento, cantos quase
  retos (raio ≤2 mm), interior preto profundo. Face clara visível da
  roda ≈ 9–10% da largura do painel esquerdo (dossiê §7.1 — a correção
  das "rodas-pá": no mockup elas estão largas e amarelas demais, §9).
- Centros das fendas a ~39% e ~80% da largura do painel esquerdo.
  Ponto de referência escuro Ø 2,5–3,5 mm na borda; PITCH em repouso
  no centro, MOD. embaixo (mínimo) para a foto de apresentação.
- Acima das rodas: GLIDE/DECAY (rockers brancos, §5) com jacks de
  footswitch à esquerda (anel Ø 11–13 mm, furo Ø 6,5 mm) — layout
  vintage, dossiê §7.1. **Não** pôr o knob LFO RATE do reissue.

---

## 2. Madeira — Luzia (materiais)

### 2.1 Cor medida × albedo

| Superfície | Renderizado no mockup (mediana) | Renderizado nas fotos reais | Albedo recomendado (luz neutra) |
|---|---|---|---|
| Faixa central | `#6F381B` (sem o especular; sheen chega a ~`#B87C5B` dessaturado) | `#BE7433` frontal limpa; vintage mais clara/laranja | **`#7A4526`** base, variação ±8% |
| Testeira (face) | `#683216`; topo sob luz ~`#B25E28` | ~`#BF7533` | **`#7A4526`** (mesma madeira) |
| Cheeks | ~`#592B11` (em sombra) | — | idem; a diferença é luz, não material |
| Lábio frontal | ~`#421E0C` (em sombra) | — | idem |

Leitura: a madeira do mockup é **nogueira escura avermelhada sob luz
quente**, bem mais escura/vermelha que a cerejeira clara do reissue das
fotos (`#BE7433`) e que a nogueira clara do vintage fotografado com luz
fria. Gabriel aprovou o clima do mockup; o caminho certo é albedo
nogueira média-escura `#7A4526`–`#86502C` + luz quente de 3200–4000 K
(§8), que renderiza na faixa `#6B3A1E`–`#7C4526` nas faces frontais e
sobe para `#A86434`+ nos planos que pegam a luz (topo da testeira,
sheen da faixa). Albedo `#56301A` (v0.7.2) sob luz quente vira quase
preto — escuro demais. Também não usar o `#A96A34`–`#C07030` do dossiê
§3.1 como albedo: aquilo era cor de foto clara, para o 2D frontal; em
3D com luz quente ele lava para laranja.

### 2.2 Veio, por peça

- Direção: **faixa, testeira e lábio — veio horizontal** (ao longo dos
  727 mm); **cheeks — veio ao longo da profundidade** (na vista frontal
  projeta quase vertical; na 3/4 corre da frente para trás); bloco das
  rodas não é madeira.
- Estrutura (dossiê §7.4, continua valendo): bandas longitudinais
  irregulares de 2–9 mm, bordas difusas, ΔL ±6–12/255; 2–4 linhas de
  veio mais escuras e descontínuas por superfície (ΔL −14 a −22/255);
  poros finos pontilhados (ΔL −8 a −16/255); variação de matiz
  avermelhado↔marrom-cinzento ±5% de saturação. **Nenhum período
  regular** — se dá para medir repetição, lê laminado/MDF.
- O mockup exagera: veio "catedral" dramático, bandas escuras largas e
  contraste de mogno envernizado. Copiar a **temperatura**, não o
  desenho: nogueira de veio reto e calmo, contraste médio.
- Normal/bump: só poros, amplitude baixíssima (bump 0,1–0,25); veio não
  é relevo.

### 2.3 Brilho

- Acetinado (satin): **roughness 0,45–0,60**, clearcoat 0,15–0,30 com
  roughness do clearcoat 0,25–0,40. Reflexo especular **largo e
  quente** (a faixa do mockup tem um sheen horizontal difuso no terço
  superior, não um ponto de luz). Nada de verniz espelhado (roughness
  <0,3 lê piano/móvel laqueado) nem fosco morto (>0,7 lê MDF pintado).
- Desgaste: marquinhas claras só em cantos/bordas, área levemente mais
  fosca onde a mão apoia (dossiê §4.1/§7.4, intensidades de lá).

---

## 3. Painel — Luzia

- Cor renderizada no mockup: mediana `#241D19` (preto **quente**),
  áreas livres ~`#372C24`. Nas fotos: grafite `#404040`–`#505050`
  (frontal limpa com luz), `#293342` azulado no vintage (dossiê §3.2).
  Albedo recomendado: **`#232527`–`#2B2E30`** (grafite neutro, levemente
  frio); a luz quente do §8 entrega o preto quente do mockup sem
  pintar o painel de marrom. Painel preto puro `#0A0A0A` mata a
  serigrafia e as sombras dos knobs.
- Material: metal pintado/powder-coat — **metalness 0,0–0,2,
  roughness 0,62–0,78**, textura fina tipo casca de laranja
  (micropontilhado, bump 0,05–0,15, escala ~0,2–0,4 mm). **Sem escovado
  horizontal** (erro clássico 2D) e sem reflexo especular definido:
  o painel do mockup só tem um gradiente suave de luz (topo ~10% mais
  claro que a base, por causa da inclinação).
- Serigrafia: branco-creme albedo `#E8E4DA`, renderiza creme quente sob
  a luz; opacidade 88–96% com 2–3 rótulos a 75–85% (dossiê §7.4).
  Divisórias verticais/horizontal de ~0,4 mm, branco-creme a ~55%.
  Títulos de seção na base das colunas, peso regular, sem bold
  (tamanhos relativos no dossiê §7.5: título:rótulo:numeral ≈
  1 : 0,55 : 0,47). A serigrafia é textura/decalque sobre a placa —
  roughness igual à do painel (tinta fosca), sem relevo.
- **Conteúdo correto** é o do dossiê §1–2 (escalas, símbolos de
  waveform, LO 32' 16' 8' 4' 2', −7…+7, tempos M-SEC./SEC.). O texto do
  mockup é gibberish de IA (§9) e o do Model Mini tem desvios próprios
  (RETRIGGER etc., §5.2).

---

## 4. Knobs — Vera

Três tipos (dossiê §1, com alturas para o 3D). Todos: corpo de
baquelite preta acetinada (**roughness 0,35–0,50**, sem clearcoat ou
clearcoat ≤0,1), tampa de alumínio escovado radial, sombra de contato
+ projetada curta para baixo-direita na placa (§8).

| Tipo | Ø total | Tampa Ø (% do total) | Altura | Assinatura |
|---|---|---|---|---|
| **Seletor** RANGE/WAVEFORM (6 pos.) | **28–29 mm** (saia 1,125") | 35–40% (~10–11 mm) | 16–19 mm | saia cônica quase lisa, facetamento sutil; **braço ponteiro triangular fino** da tampa até a borda da saia, branco-prata embutido, largura na base ≈1/6 do raio |
| **FREQUENCY** (OSC 2/3) | **31–33 mm** (o maior) | **60–68%** (~20–22 mm) | 15–18 mm | disco de alumínio dominante + anel preto estriado estreito mas visível; ponto branco pequeno na borda do anel |
| **Contínuo** (TUNE, VOLUME, CUTOFF…) | **24–26 mm** | 55–62% (~14–16 mm) | 15–18 mm | saia com flautas largas e rasas (silhueta quase circular, ondulação 2–3% do raio); ponto branco no topo da empunhadura e na saia |

Razões de diâmetro: FREQUENCY 1,0 > seletor ~0,90 > contínuo ~0,78.
OSCILLATOR-1 **não tem** FREQUENCY (espaço vazio com o rótulo).

- **Tampa de alumínio**: metalness 0,9–1,0, **roughness 0,32–0,45 com
  anisotropia radial** (escovado concêntrico). O reflexo é um **cone de
  luz com ápice no centro** (dossiê §1): um quadrante claro, o oposto
  cinza médio — nunca disco branco chapado nem espelho. Leve domo/
  conicidade da tampa (ápice central 0,5–1 mm acima da borda) vende o
  cone. Variar ângulo/intensidade do cone ±15°/±10% por knob (tampas-
  clone denunciam CGI, dossiê §7.4). 1–3 arcos concêntricos finíssimos
  de desgaste em 2–3 knobs.
- **Saia estriada**: flautas verticais ao redor do corpo (contínuo e
  anel do FREQUENCY), passo ~2–3 mm, profundidade rasa; no seletor a
  saia é quase lisa (facetas só como variação de brilho). Geometria ou
  normal map — mas a silhueta tem de ondular de leve contra a luz.
- **Ponteiros**: seletor = braço triangular fino (o mockup faz cunha
  branca larga e grossa: não copiar); contínuo/FREQUENCY = ponto branco
  Ø 1,5–2,5 mm. Linha fina gravada na tampa do seletor alinhada ao
  braço (dossiê §1.1).
- Base do knob a 1–2 mm da placa, com sombra de contato (AO) — knob
  colado na placa lê adesivo; alto demais lê cogumelo.

## 5. Rockers — Vera

### 5.1 Forma

- Corpo retangular **24–26 × 10–11 mm** (proporção 2,1–2,3:1), cantos
  raio 1–1,5 mm, saliência da placa 6–8 mm. Vertical = mesmo corpo
  girado 90°. GLIDE/DECAY do painel esquerdo um pouco maiores em
  relação ao painel deles (~26–28 × 10–11 mm).
- **Emenda/degrau central**: a metade pressionada fica rente, a outra
  saliente, com sombra fina na emenda; inclinação do corpo ~8–12° em
  relação à placa. **Sem ponto/furo indicador** — estado = inclinação
  + "ON" serigrafado (dossiê §2.2).
- Plástico acetinado: **roughness 0,38–0,55**, highlight suave no topo
  da metade saliente; metade saliente dos mais usados levemente mais
  polida (roughness −0,05).

### 5.2 Cores (albedo; renderizado no mockup entre parênteses)

| Cor | Uso | Albedo | Nota |
|---|---|---|---|
| **Laranja** | modulação: OSCILLATOR MODULATION, OSC.3 CONTROL (vertical), FILTER MODULATION, KEYBOARD CONTROL 1/2 | **`#D95F1E`–`#E86A24`** (mockup renderiza mediana `#C5692E`, saturados até neon) | vintage puxa vermelho-laranja; mockup/Model Mini exageram a saturação |
| **Azul** | áudio: 5 do MIXER + WHITE/PINK (vertical) + MAIN OUTPUT + A-440 | **`#7FA3B0`–`#93BEC9`** azul-claro acinzentado (mockup renderiza `#6589A6`, azul médio saturado demais) | é a cor que o mockup mais erra: no real é quase cinza-azulado pálido |
| **Branco-creme** | GLIDE, DECAY (painel esquerdo) | **`#E8E4DA`** (mockup renderiza amarelo-creme `#E2BF8C` sob luz quente) | albedo é branco; o amarelo vem da luz |
| **Preto** | POWER (vertical, faixa estreita à direita) | **`#1A1A1A`** | com piloto vermelho Ø 4–5 mm acima, lente escura avermelhada, glow ≤ mínimo |
| **Vermelho** | **não existe no vintage** | — | RETRIGGER/A-440 vermelhos do mockup vieram do Model Mini (layout dele), não do Model D. Ver decisão abaixo |

**Decisão pendente de Gabriel (não travar Vera):** o OUTPUT do mockup
copia o Model Mini (RETRIGGER vermelho, A-440 vermelho, LEVEL A-440,
sem PHONES). O vintage tem MAIN OUTPUT + A-440 **azuis**, PHONES com
aro metálico e nenhum RETRIGGER (dossiê §2). Recomendação Dora: seguir
o vintage (é o alvo declarado desde o dossiê) e tratar o vermelho do
mockup como erro de cópia — mas se Gabriel quiser o OUTPUT do Model
Mini como identidade do Mr. M (como a plaqueta "Mr.M"), é desvio
intencional documentado, com serigrafia corrigida. Idem plaqueta:
"Mr.M" é intencional; manter nome, corrigir acabamento (retângulo
preto acetinado ~2,1:1, sem bisel metálico espelhado nem parafusos
grandes — dossiê §7.3 para proporções; não copiar logo "moog").

- OVERLOAD: lente redonda escura com aro metálico à direita do
  EXTERNAL INPUT VOLUME, apagada quase preta (não LED vermelho aceso).
  PHONES: jack com aro prateado Ø ~14–16 mm e furo preto.

## 6. Teclas e rodas — materiais (Luzia/Vera)

- **Brancas**: branco marfim albedo **`#F2EEE3`–`#F5F1E8`** (renderiza
  `#F0D9BC`–`#F9E7CF` no mockup sob luz quente — o creme é da luz, não
  da tecla; albedo amarelo-manteiga é erro do Model Mini). Roughness
  **0,28–0,42**, clearcoat 0,1–0,25; leve variação tecla a tecla
  (±2% luminosidade, 5–8 teclas 3–6% mais amareladas, dossiê §7.4).
  Sombra entre teclas: AO/vão de §1.4, mais profunda no fundo (junto
  às pretas) e fio de luz na aresta frontal superior.
- **Pretas**: albedo **`#17171A`–`#1E1E22`**, roughness **0,18–0,30**
  (mais brilhantes que as brancas — no mockup o topo pega especular
  quente e a frente fica quase preta: é esse contraste que lê
  "ébano"). Fio de luz de 1 px na aresta frontal (dossiê §7.4), sombra
  projetada curta sobre as brancas vizinhas, para baixo-direita.
- **Feltro/sombra de fundo**: linha escura atrás das pretas (§1.4),
  sem vermelho visível.
- **Rodas**: branco-creme opaco albedo `#E9E6DC`, roughness 0,45–0,60;
  estrias horizontais finas e rasas na borda (passo ~1,5–2 mm, ΔL
  8–14/255 — dossiê §7.1; o mockup faz engrenagem amarela de dentes
  fundos: reduzir profundidade e largura, tirar o amarelo do albedo).
  A roda some na fenda nas extremidades (cilindro, não pílula).

## 7. Plaqueta e hardware

Plaqueta preta acetinada `#151517`–`#1C1C1E`, roughness 0,35–0,50,
cantos raio ~2 mm, sombra projetada curta sobre a faixa; texto
branco-creme. Parafusos: escuros, Ø 4–5 mm, fenda/Phillips discreta,
só na testeira (2–3), cantos do painel esquerdo e flanqueando as
fendas das rodas. Aros de PHONES/jacks: metal escovado, roughness
0,35–0,50, leve tarnish, sem cromado espelhado.

## 8. Iluminação e câmera do mockup — Luzia

É aqui que mora o "fotorrealismo do Exemplo 1": fundo de estúdio
escuro quente, luz principal suave de cima, sombras curtas e macias,
vinheta. Números medidos no mockup:

- **Fundo**: gradiente radial quente, centro atrás do instrumento
  **`#51443D`**, cantos **`#2E2520`** (queda de ~40% de luminosidade
  centro→canto). Não é preto: é cinza-marrom quente de estúdio, mais
  claro no alto-centro, escurecendo para baixo. Chão/sombra de contato
  sob o gabinete: faixa escura difusa, sem reflexo de piso.
- **Luz principal (key)**: softbox grande **acima, à frente e
  levemente à esquerda**, temperatura **3200–4000 K** (tudo renderiza
  quente: brancas creme, painel marrom-preto, fundo marrom). Evidência
  da direção: sombras dos knobs/rockers caem **para baixo e levemente
  à direita** na placa, curtas (deslocamento ≈ 15–25% do Ø do knob) e
  macias (penumbra larga, sem borda dura); topo da testeira e sheen da
  faixa são os pontos mais claros da madeira; pretas têm especular no
  topo. Ângulo estimado: elevação 50–65° sobre o instrumento, azimute
  10–20° à esquerda do eixo da câmera.
- **Preenchimento (fill)**: fraco, frontal, levemente mais frio ou
  neutro, ~25–35% da key — só para as faces frontais (lábio, frentes
  das teclas) não virarem silhueta. Sem luz de contorno dura atrás;
  no máximo um halo suave do fundo.
- **Sombras**: projetadas **curtas, macias, para baixo-direita**
  (knobs, rockers, pretas sobre brancas, testeira sobre o painel,
  faixa sobre a cama do teclado); sombra de contato/AO em toda junção
  (base dos knobs, fendas das rodas, vão entre teclas, plaqueta).
  Dureza: penumbra ≈ 30–50% do tamanho do objeto que projeta (softbox
  grande e perto). Sombra dura e longa = sol de meio-dia, não é o
  mockup.
- **Exposição/contraste**: pretos do painel abertos (dá para ler a
  serigrafia e ver a textura), brancas sem estourar (topo ~`#F9E7CF`,
  abaixo do branco puro), saturação contida exceto laranja/azul dos
  rockers. Leve vinheta radial adicional de 15–25% nos cantos da
  imagem (além do gradiente do fundo).
- **Câmera**: frontal, azimute **0–3°** (mockup é quase simétrico, leve
  assimetria nas cheeks), **elevação ~32–38°** olhando para baixo,
  lente longa: **FOV vertical 28–36°** (≈ 60–85 mm equiv.), distância
  tal que o instrumento ocupe ~94–96% da largura do quadro. Perspectiva
  resultante é suave: topo ~3–4% mais estreito que a frente. FOV largo
  de perto deforma as cheeks e "abre" o teclado — não é o mockup.
  Combinado com painel a 34° (§1.2), o painel fica quase paralelo ao
  plano da imagem (serigrafia legível) e o teclado aparece de cima
  sem virar vista aérea.

## 9. Erros de IA do mockup — NÃO copiar

Serigrafia (tudo gibberish, corrigir pelo dossiê §1–2/§7.5):
"OLCILLATON MODULATION", "OLIDE", "OSC.3 CTIME", "MOISS/OSSC.O",
"OSCILLATOR-1 MODULATION" (é FREQUENCY, e o espaço é vazio),
"WOISE VOLUME", "PILTER MNC.", "KEYRLOFARL", "OVER." truncado,
"WLTER EMPHASIS", "BECAY", "DWETA/N", "AYTACE/BUEIAY/KYSTA/R",
"VOLUER", "LEVEL 4-460", "A-448"; escalas numéricas inventadas e
símbolos de waveform deformados ao redor de todos os knobs.

Layout/identidade:
1. OUTPUT copiado do Model Mini: rockers **vermelhos** RETRIGGER e
   A-440, "LEVEL A-440", **sem PHONES** e sem MAIN OUTPUT azul
   (decisão em §5.2). Piloto do POWER no meio da faixa (no real, acima
   do rocker).
2. MODIFIERS: três rockers laranja empilhados colados nos knobs do
   filtro; no real é uma coluninha à esquerda (FILTER MODULATION +
   KEYBOARD CONTROL 1/2) dentro de MODIFIERS (dossiê §3.4).
3. MIXER: contagem/alinhamento dos azuis aproximados, linhas que ligam
   VOLUME→switch falhando; OVERLOAD vira pontinho vermelho aceso.
4. Plaqueta "Mr.M" grande demais, com bisel metálico e parafusos
   aparentes (nome é intencional; acabamento, não — §5.2/§7).
5. Testeira com 4 parafusos prateados grandes; cheeks em rampa
   contínua sem o degrau do perfil real; lábio frontal grosso e
   arredondado demais; gabinete simétrico "inflado" (quinas moles).

Materiais/cores:
6. Madeira mogno escura de veio "catedral" dramático e verniz
   brilhante — nogueira real é veio reto calmo, acetinada (§2).
7. Azul dos rockers saturado (azul médio) — real é azul-claro
   acinzentado pálido; laranja neon saturado demais (§5.2).
8. Rodas largas, amarelas e com dentes fundos de engrenagem — reais
   são tiras estreitas branco-creme de estria rasa (§1.5/§6).
9. Knobs: ponteiro do seletor como cunha branca larga; tampas ora
   espelhadas ora chapadas, cones idênticos em todos; corpos com
   estrias exageradas tipo engrenagem (§4).
10. Teclas: vão largo/irregular entre brancas, pretas com largura e
    padrão a conferir (não confiar na contagem/padrão do mockup —
    26/18, F a F, §1.4), brancas creme-amarelas de albedo (o creme é
    da luz, §6), GLIDE/DECAY grandes e amarelos.
11. Painel preto quente chapado sem textura e serigrafia grande/bold
    demais, branca estourada (§3).

O que o mockup acerta e deve ser mantido: clima de luz quente sobre
fundo escuro, gabinete de madeira escura avermelhada, painel inclinado
legível, teclado visto de cima, sombras curtas macias, plaqueta à
direita sobre a faixa, rodas à esquerda com GLIDE/DECAY acima, código
laranja/azul/branco/preto no espírito certo (cores corrigidas no §5.2).

## 10. Checklist de conferência do render (para os três)

1. Painel a 34°±4° da vertical; câmera a 32–38° de elevação, FOV
   vertical 28–36°; instrumento a 94–96% da largura.
2. Alturas projetadas dentro de ±2 pp de: testeira 7,7 · painel 39,7 ·
   faixa 17,4 · teclado 32,3 · base 2,9 (%).
3. Renderizado (não albedo): faixa de madeira ~`#6F381B`, painel
   ~`#241D19`, fundo `#51443D`→`#2E2520`, brancas ~`#F0D9BC`,
   laranja ~`#C5692E` sem neon, azul **mais pálido** que o `#6589A6`
   do mockup (alvo renderizado ~`#7E9CA8` sob a luz quente).
4. Knobs: razões Ø 1,0/0,90/0,78; tampas 64%/37%/58% (FREQUENCY/
   seletor/contínuo); cone de luz variando por knob; ponteiro do
   seletor fino.
5. Rockers 24–26×10–11 mm, emenda central, sem ponto; cores do §5.2;
   verticais só OSC.3 CONTROL, WHITE/PINK e POWER.
6. Teclas 26+18, pretas 60–65% do comprimento e 49–56% do passo;
   sem feltro vermelho; rodas estreitas (face 9–10% do painel
   esquerdo).
7. Sombras curtas/macias para baixo-direita; vinheta 15–25%; nenhum
   texto do §9 presente.

---

## 11. CICLO 4 — adendo Dora (só reprovado Severa ciclo 3: P0-3/P0-4)

Fontes de perto relidas: mockup Exemplo 1 (medições PIL minhas:
rocker azul 51×24 px, laranja 50×23, GLIDE 46×21 — razão **2,13–2,19:1**
nos três), frontal real `image-86e6b306.png` (azul 28×11, GLIDE 26×11 —
mesma família, GLIDE **não** é maior) e 3/4 `image-f0151095.png`
(parede lateral/saliência). Hex abaixo = **renderizado-alvo** sob a luz
quente do §8 (não albedo), ΔL = diferença de luminância 0–255.
Nada aqui muda bounds/frames/hit: é redistribuição dentro da peça atual
(grande 2048: rocker ~65×27 px; pequeno 832: ~26×11 px).

### 11.1 Rocker — espessura e parede (Vera)

- Razão final **2,1–2,3:1** (hoje 2,4:1): encurtar o comprimento ou
  ganhar altura dentro do bound, não alongar.
- Saliência real: ponta saliente **7–9 mm** da placa, ponta funda
  **3–4 mm**, diferença **4–5 mm**, balanço **10–14°**. Em sprite:
  altura projetada total H = face superior **68–75% de H** + **parede
  frontal inferior 25–32% de H** (grande: face 19–20 px + parede
  **7–8 px**; pequeno: parede ≥3 px, nunca 1 px). Sem parede = lâmina
  reprovada.
- Parede também na **ponta saliente** (face de extremidade):
  largura **8–12% do comprimento**, um passo mais escura que a face
  superior da mesma metade. Lado longo oposto: só fio de sombra.
- Emenda a **48–52% do comprimento**, degrau vertical entre metades
  **12–18% de H** (grande: 3–5 px), sombra fina de 1–2 px na emenda do
  lado fundo. Cantos raio **6–9% de H** (1–1,5 mm).
- Sombra projetada: faixa sob a parede, deslocada **2–4 px para
  baixo-direita** no grande (8–15% de H), penumbra 3–6 px, opacidade
  35–50%. Rocker rente sem essa sombra não lê saliente.
- A cor acompanha a **geometria**: metade saliente = hex claro, funda
  = hex escuro; ao trocar o estado, os hex trocam de lado junto com a
  parede/degrau. Nunca cor fixa por lado.

### 11.2 Rocker — uma cor só, ΔL 25–35 (Vera)

Mesmo matiz nas duas metades (Δmatiz ≤3°); só luminância muda.
Parede = mesma cor, ΔL −18 a −28 abaixo da metade funda.

| Cor | Metade funda | Metade saliente | ΔL | Parede |
|---|---|---|---|---|
| Azul | `#6E8B96` | `#8FA9B1` | 29 | `#546E79` |
| Laranja | `#A84A16` | `#D46524` | 29 | `#7E380F` |
| Branco-creme (GLIDE/DECAY) | `#D3C3AC` | `#EFE3CE` | 31 | `#B3A189` |
| Preto (POWER) | `#171512` | `#38322B` | 30 | `#0E0D0B` |

Conferência: azul saliente continua azul (B>R por ≥25; o `#404842`
do ciclo 3 tinha B−R=2 — é isso que matava a cor); branco-creme quente
(R−B ≥28 na saliente; cinza `#A69C8E` tinha R−B=24 e L baixo demais);
laranja sem neon (saliente abaixo do `#FC962F` medido no mockup).

### 11.3 MODE / GLIDE / DECAY — formato (Vera/Ciro)

- **GLIDE/DECAY**: comprimento **0,95–1,05×** o rocker do painel,
  altura igual ±5% (mockup 46×21 contra azul 51×24; real 26×11 contra
  28×11). Margem até a borda do painel esquerdo **≥0,45×H**
  (≥12 px no grande) — laje encostando na borda está reprovada.
  Branco-creme da tabela 11.2, parede e degrau idênticos aos demais.
  "ON" sob o centro da metade saliente, desvio ≤15% do comprimento.
- **MODE** (adição do Gabriel, sem original): três mini-palhetas da
  mesma família, **não pílulas** — raio de canto **8–10% de H**
  (pílula = 50%), cada segmento razão **1,55–1,85:1**, vão entre
  segmentos **6–8% da largura do segmento**, trio total
  **2,0–2,2×** o comprimento de um rocker. Parede inferior
  **22–28% de H** em todos.
- Estado do MODE por geometria + cor: ativo = laranja saliente
  `#D46524` com parede `#7E380F`, sombra projetada e topo
  **12–16% de H acima** da linha dos inativos; inativos = preto fundo
  `#171512`, sem sombra, texto `#B9B0A2`. Texto do ativo creme
  `#FFF3E2`, altura de caixa **38–46% de H**, centrado na face
  superior (não sobre a parede). Rótulo "MODE" serigrafado fora da
  peça, como os demais rótulos.

### 11.4 Tampa de knob — cone de luz em quadrante, sem domo (Vera)

- Tampa **quase plana**: domo ≤**2% do Ø da tampa** (≤0,5 mm). Teste
  anti-pérola: luminância no centro dentro de **±10** da média da
  tampa; centro mais claro que o quadrante claro = domo, reprova.
- Reflexo é **angular, não radial**: cunha clara de **70–110°** de
  abertura centrada no quadrante superior-esquerdo (eixo a ~225° em
  coordenadas de tela, apontando para a key do §8), quadrante oposto
  cinza médio, transição angular suave ao longo de **25–40°**.
  Renderizado-alvo: cunha clara `#D8D2C8`–`#E8E0D2`, meio-tom
  `#9A958C`, quadrante escuro `#6E6A64` (ΔL claro×escuro **85–110**).
- Teste numérico: ao longo do eixo claro, L em r=0,25R e r=0,75R
  difere **≤15**; idem no eixo escuro; no mesmo r, claro×escuro difere
  **≥60**. Gradiente radial reprova nos dois primeiros.
- Escovado concêntrico: **12–20 anéis**, ΔL **4–8** entre anéis, só
  legível a 300% (se lê a 100%, virou alvo). Bisel da borda: anel de
  **3–5% do Ø** um passo mais escuro que o quadrante vizinho.
- Variação A/B mantida: eixo da cunha **±15°**, intensidade **±8%**
  entre vizinhos; nunca dois adjacentes com o mesmo eixo.
- Saia: fim do donut fosco — corpo acetinado renderizado
  `#24211E`–`#2E2A26` no topo, flautas **28–36** ao redor (contínuo/
  FREQUENCY), ΔL crista×sulco **12–20**, ondulação de silhueta
  **1,5–2,5% do raio**; seletor quase liso com **18–24 facetas** só
  como variação de brilho e tampa **38–42% do Ø** lendo disco, não
  bola. Ponteiro fino e ponto: manter os do ciclo 3.

### 11.5 Rodas pitch/mod — fenda preenchida e estria (Vera)

- Face da roda = **65–75% da largura da fenda**; vazio escuro de cada
  lado **12–18% da fenda**, cor `#0D0B09`. **Sem moldura/trilho**:
  borda da fenda é linha de ≤1 px no grande (≤4% da largura da face),
  sem bezel saliente nem filete claro.
- Cilindro, não lagarta: centro da face renderizado `#E6D7BC`, bordas
  laterais `#CBB894` (ΔL 31 centro×borda, queda suave nos 20%
  externos de cada lado). Nos **15% finais** do comprimento visível
  (topo e base), a face **estreita para 55–70%** da largura central e
  escurece **ΔL 35–55** até sumir na fenda — extremidade cortada em
  quadrado reprova.
- Estria: **22–26 sulcos** no trecho visível (período **4–4,5%** do
  comprimento visível; mockup mede ~7 px em ~160 px), crista ocupando
  **55–65% do período**, sulco `#D8C6A4` contra crista `#E6D7BC`
  (**ΔL 12–18**, metade do contraste atual), sulco de 1–2 px no
  grande, espaçamento irregular ±15% (regular demais lê zíper).
  No pequeno, estria vira textura ΔL ≤10, sem linhas individuais.
- Ponto de referência: Ø **12–16% da largura da face**, `#2A241D`,
  sobre a crista, sem halo. PITCH centrado, MOD embaixo (mínimo).

### 11.6 Jacks — anel e furo (Vera)

- GLIDE/DECAY (footswitch): anel externo Ø **0,46–0,52×** o
  comprimento do rocker GLIDE (mockup mede ~0,5×; Dora §1.5:
  11–13 mm contra rocker de 25 mm); furo Ø **52–58% do anel**
  (6,5 mm), centrado. Olho oval maior que isso reprova.
- PHONES: mesma família, anel Ø **0,56–0,64×** o rocker (14–16 mm),
  furo idem 52–58%.
- Material: anel metálico escovado renderizado com highlight
  superior-esquerdo `#CFC6B8`, meio `#8A8378`, sombra inferior-direita
  `#3E3A34` (ΔL ≥70 ao redor do anel — é o que lê metal, não rosca
  cinza); furo `#0A0908` com crescente interno fino (1 px no grande)
  na borda inferior interna. Sombra de contato curta sob o anel,
  2–3 px no grande, para baixo-direita como o resto (§8).

---

## 12. CICLO 5 — switches são chaves gangorra (lever/paddle), não palhetas

Fontes: referências do Gabriel `image-924c8fdf.png` (vermelha, perfil),
`image-a2478612.png` (azul, perfil), `image-219eed33.png` e
`image-ecbdda4a.png`/`image-96a87842.png` (3/4), `image-8d8f89d2.png`
(fileira vista de cima) e `image-487634de.png` (MIXER original
instalado); screenshot `painel-v0.7.2-3d-switches.png`; código
`Source/PluginEditor.cpp` (`PanelSwitch::paintButton`, `placeSwitch`,
serigrafia "ON"). Medições PIL minhas nas referências (bbox/topos por
decil da parte colorida). Knobs e MODE aprovados: **não mexer**.
Tamanho e cores atuais aprovados: **só o formato muda** — envelope do
sprite, footprint, hit e tabela de cor do §11.2 ficam. Esta seção
**substitui** o §5.1 e o §11.1 onde conflitam: não há emenda/degrau
central a 48–52%, não há "metade saliente × metade rente" de uma
palheta plana inclinada. A peça é uma **alavanca colorida dobrada**
sobre um pivô transversal; só ela aparece — **sem metal, sem placa de
montagem, sem pino do pivô, sem parafusos** (o metal das fotos fica
escondido sob o painel).

### 12.1 Perfil lateral da parte colorida (Vera, Blender)

Eixos locais: **X** = eixo do balanço (ponta pressionada → ponta
levantada), **Y** = largura, **Z** = para fora do painel.
Normalizar pelo comprimento atual **L = 1,00** (corpo lógico 44×19;
frame do sprite 180×84, destino 90×42 — manter; alfa atual
~98×49 px de sprite, opaco ~96×42: novo alfa dentro de **±2 px** disso,
mesmo centro). Largura **W = 0,42–0,45 L**. As alturas abaixo são a
peça **comprimida para o envelope aprovado**, não a altura real da
peça solta (nas fotos de perfil a crista chega a ~0,6–0,7 L acima da
placa; modelar isso estouraria o tamanho aprovado — o que se copia é
a **forma do perfil**, nas razões abaixo).

Pontos do perfil (X, Z), ponta pressionada em X=0:

| Ponto | X | Z | Nota |
|---|---|---|---|
| Face da ponta pressionada | 0,00 | 0,02 → 0,25 | face de extremidade **vertical, alta**, rente ao painel (folga ≤0,02 L) |
| Topo do braço pressionado | 0,00–0,30 | 0,25–0,26 | quase paralelo ao painel (≤3°) |
| Subida para a crista | 0,30–0,66 | 0,26 → 0,41 | curva suave, inclinação média **16–20°** (medido: 16–17° em 924/219/a247), acentuando perto da crista |
| **Crista transversal** | **0,62–0,68** | **0,39–0,43** | ponto mais alto; raio de topo **0,04–0,06 L** — aresta arredondada, nunca faca nem sulco |
| Topo do braço levantado | 0,66–0,97 | 0,41 → 0,27 | desce da crista à ponta a **20–30°** |
| Face da ponta levantada | 0,97–1,00 | 0,27 → 0,14 | face de extremidade **curta** (altura 0,11–0,15 L), levemente inclinada para fora |
| Face inferior do braço levantado | 1,00 → 0,52 | 0,14 → 0,03 | diagonal que cria o **vão triangular** sob a ponta |

Leituras que definem a peça (todas mensuráveis no render):

- **Crista deslocada, não central**: a 62–68% de L a partir da ponta
  pressionada, 32–38% a partir da ponta levantada (924: pico a ~68%;
  219: ~70%; ecb: ~65% a partir da pressionada). É a assinatura da
  gangorra vista de cima (8d8, 487): segmento longo e plano de um
  lado, segmento curto inclinado do outro. Crista a 50% = palheta do
  ciclo 4, reprova.
- **Crista 0,14–0,18 L acima** do topo do braço pressionado (medido:
  ~0,15–0,16 L em 924/a247/219). Topo da ponta levantada fica
  **≈ topo do braço pressionado (±0,04 L)** — a peça não é uma rampa
  monotônica: sobe à crista e desce à ponta.
- **Vão sob a ponta levantada**: altura máxima **0,12–0,16 L** junto à
  ponta, afinando a zero em X≈0,50–0,58. Paredes laterais (Y=±W/2)
  acompanham: do lado pressionado descem até o painel; do lado
  levantado a borda inferior segue a diagonal — na vista do painel
  isso é um **recorte triangular escuro** sob o braço levantado.
  Interior do vão em sombra profunda, nunca cor saturada.
- **Pivô**: eixo transversal (Y) em **X=0,48–0,55 L, Z=0,10–0,16 L**,
  invisível. Os dois estados são **a mesma malha rígida espelhada**
  em X (crista 66% ↔ 34%, vão troca de ponta) — equivalente a girar
  ~26–34° no total entre estados. Modelar uma peça só; estado B é o
  espelho geométrico do A (a **luz não espelha**: §12.3).
- Largura: topo 0,92–0,96× a base; paredes laterais verticais;
  seção transversal do topo quase plana, coroa central ≤0,02 L,
  chanfro de borda 0,02–0,03 L. Cantos em planta raio **0,03–0,05 L**
  (pílula = 0,21 L: reprova). **Sem sulco longitudinal, sem emenda
  desenhada**: a transição subida→crista→descida é mudança de
  inclinação ao longo de 0,06–0,10 L, lida por luz, não por linha.

### 12.2 Como se apresenta na vista do painel (câmera atual)

Silhueta continua o retângulo arredondado aprovado (L×W); o estado
lê-se **dentro** dela, nesta ordem:

1. **Banda da crista** transversal a 62–68% a partir da ponta
   pressionada, atravessando a largura, levemente convexa para o lado
   levantado (centro adiantado 0,01–0,02 L). Segmento pressionado
   (longo): topo uniforme. Segmento levantado (curto, projetado
   30–36% de L pelo encurtamento da inclinação): face inclinada com
   ΔL 25–35 contra o topo pressionado (§11.2, cor por **face**, não
   por metade) + faixa da face de extremidade de 6–10% de L na ponta.
2. **Parede do lado da câmera**: no braço pressionado, parede
   projetada de **25–32% da altura projetada H** (mantém o §11.1);
   no braço levantado ela **afina em cunha** até ≤40% disso na ponta,
   com o vão triangular escuro entre a face inferior e o painel —
   espessura projetada máxima do vão **12–18% de H** junto à ponta.
   Parede uniforme de ponta a ponta = palheta, reprova.
3. **Razão das faces de extremidade** projetadas: pressionada :
   levantada **≥1,6:1**. No MIXER original (487) é isso que se vê:
   ponta pressionada é um bloco plano e alto; ponta levantada é a
   cunha curta com a facezinha de extremidade e sombra embaixo.
4. Verticais (OSC.3 CONTROL, WHITE/PINK, POWER): mesma peça girada
   90° **no plano do painel e renderizada nessa orientação** (luz e
   sombra fixas da cena — não girar o sprite horizontal, §11/vera).
   Banda da crista horizontal, a 62–68% a partir da ponta
   pressionada; vão e cunha na ponta levantada.

### 12.3 Leitura ON/OFF — qual ponta sobe, e o erro atual nos verticais

Regra do original, única para toda cor e orientação: **a ponta
levantada aponta para o rótulo da posição selecionada** — é uma
alavanca: empurra-se a ponta levantada para o lado do "ON" e ela
continua levantada desse lado. Evidência: no MIXER de 487, OSC 1 e
OSC 2 estão com a ponta **direita levantada** (crista à direita,
"ON" serigrafado sob a ponta direita) e EXTERNAL/NOISE com a
esquerda levantada — padrão de patch plausível (OSC 1+2 ligados,
externo/ruído desligados); a leitura inversa ligaria externo+ruído
e desligaria os osciladores. (Inferência nomeada: o estado elétrico
não se fotografa; a convenção acima é a que o painel atual já usa
nos horizontais e no WHITE/PINK — ver abaixo — e é a que fica.)

| Switch | ON / selecionado | OFF | Código hoje |
|---|---|---|---|
| Horizontais (MIXER ×5, FILTER MOD., KEYBOARD 1/2, OSC. MODULATION, MAIN OUTPUT, A-440, GLIDE, DECAY) | **direita levantada**, esquerda pressionada, crista a 62–68% a partir da esquerda | espelho | `on → frame 1` (direita saliente) — **certo, manter** |
| WHITE/PINK (vertical) | WHITE = **superior levantada**; PINK = **inferior levantada** | — | `invertRaised` — **certo, manter** |
| OSC.3 CONTROL e POWER (verticais, "ON" embaixo) | **inferior levantada**, superior pressionada, crista a 62–68% a partir do topo | espelho | `on → frame 0` (superior saliente) — **invertido** |

Ou seja: no screenshot `-switches` os azuis (direita levantada)
leem ON e os laranjas (esquerda levantada) leem OFF nos dois lados
— os switches nem mudam entre os quadros, só o MODE — e o OSC.3
CONTROL/POWER leem o contrário do "ON" serigrafado embaixo deles
(é a inconsistência que a Severa apontou no ciclo 4). **Contrato de
frames para a Vera (não mudar)**: frame 0 = primeira ponta levantada
(esquerda no horizontal, superior no vertical), frame 1 = segunda
ponta levantada (direita/inferior). Com isso, a correção é de
integração (Ciro, não Vera/Dora): OSC.3 CONTROL e POWER passam a
usar `invertRaised = true`, como o WHITE/PINK já usa — sem isso, a
peça nova nasce com ON invertido nesses dois. Ressalva conhecida:
o "ON" de GLIDE/DECAY está serigrafado à **esquerda** no plugin
atual (falta de espaço, comentário no código), mas a geometria
segue o original (ON = direita levantada, como no dossiê §7.1);
não espelhar a peça para seguir o glifo deslocado.

### 12.4 Sombra esperada

Luz fixa do §8 (key acima, à frente, levemente à esquerda; sombras
curtas para baixo-direita). Por estado, sem espelhar a luz:

- **Sob a ponta levantada**: sombra projetada em cunha sobre o
  painel, deslocada **0,03–0,06 L para baixo-direita** da ponta,
  penumbra larga, opacidade 35–50% — somada ao vão triangular
  escuro (§12.2.2), é o sinal mais forte do estado. Sob a ponta
  pressionada: só fio de sombra de contato (≤0,02 L), sem cunha.
- **Faces**: subida para a crista é a faixa mais clara da peça;
  descida do braço levantado e face de extremidade da ponta são as
  mais escuras da cor (ΔL 25–35 contra o topo pressionado, mesma
  matiz, §11.2 — parede/vão um passo abaixo disso). Ao trocar o
  estado, a geometria espelha e a luz **recalcula**: os dois frames
  não são espelhos um do outro em luminância, mas em ambos
  |ΔL topo pressionado × descida levantada| ≥20 e a cunha de sombra
  está sob a ponta levantada. Estado lido só por troca de cor, sem
  crista deslocada e sem vão, reprova (foi o ciclo 3/4).
- Preto do POWER: mesma geometria; leitura vem da crista, do vão e
  da cunha de sombra, não de clarear a cor (§11.2 mantém).

### 12.5 Checklist de aceite visual (Vera entrega, juízes conferem)

1. **Envelope**: footprint, centro, alfa (±2 px de sprite), cores
   (§11.2) e hit inalterados; knobs/MODE intocados; nenhum metal,
   placa, pino ou parafuso visível.
2. **Crista**: banda transversal a **62–68%** de L a partir da ponta
   pressionada nos dois estados (66% ↔ 34% medidos no sprite), sem
   sulco/emenda desenhada e sem crista central.
3. **Vão**: recorte triangular escuro sob a ponta levantada, parede
   da câmera afinando em cunha (≤40% da parede pressionada na
   ponta); faces de extremidade projetadas em razão ≥1,6:1.
4. **Espelho geométrico**: frame 1 = frame 0 espelhado em X/Y
   (silhueta, crista, vão), com luz/sombra recalculadas, não
   espelhadas; cunha de sombra sempre sob a ponta levantada.
5. **ON/OFF inequívoco isolado**: um switch só, sem o par e sem
   zoom, diz o estado pela ponta levantada + crista + vão — nos
   três tamanhos, inclusive o pequeno; tabela do §12.3 conferida
   switch a switch (horizontais direita=ON; WHITE cima/PINK baixo;
   OSC.3/POWER baixo=ON, dependente do `invertRaised` do Ciro).
6. **Prova A/B**: `-switches` regenerado alternando o **mesmo**
   switch azul, laranja, branco e o POWER (e um vertical) entre os
   dois estados — quadros idênticos nos switches, como no ciclo 4,
   não provam nada.
7. **Não é palheta nem pílula**: cantos em planta ≤0,05 L, topo sem
   inclinação monotônica (crista acima das duas pontas), nenhuma
   metade plana rente de ponta a ponta.
