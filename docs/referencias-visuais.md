# Referências visuais — Moog Minimoog Model D (dossiê, ciclo 1, agente 5)

Data: 26/12/2026. Objetivo: alimentar os agentes 1 (knobs), 2 (botões/switches) e 3 (texturas)
e dar critérios objetivos aos juízes. Nenhum código foi editado por este agente.

## 0. Método, alvo e ressalvas (ler antes de usar os números)

- Imagens lidas: screenshot `painel-v0.5.png` (1280×760) e as referências de Gabriel em
  `~/workspace/user/media_library/image/`: `image-86e6b306.png` (frontal limpa, 959×540),
  `image-fc2a4c7f.png` (frontal vintage), `image-e8eb9da5.png` (3/4 baixo),
  `image-f0151095.png` (3/4 reissue), `image-ea3e77a8.png` (**não é foto**: é o plugin
  "Virtual Model Mini" — usar só como referência de layout, nunca de material/cor) e
  `model_d.png` (**não é foto**: folha de patch Yusynth — útil só para escalas/símbolos).
- Medições: proporções medidas visualmente em crops ampliados 2–3× das imagens acima;
  margem típica ±5 pontos percentuais (pp). Cores amostradas por mediana/quantização de
  pixels da frontal limpa — são cores *da foto* (iluminação incluída), não especificação
  de fábrica. Tratar hex como ponto de partida, não como verdade absoluta.
- **Alvo recomendado: o vintage (1970–81), não o reissue (2016/2022).** A frontal limpa
  `image-86e6b306.png` é um **reissue**: tem knob LFO RATE no painel esquerdo e dois
  rockers pretos em CONTROLLERS (OSC.3/FILTER EG e NOISE/LFO), acréscimos do reissue
  documentados no manual [1][2]. O vintage (`image-fc2a4c7f.png`) não tem nada disso —
  e a v0.5 também não. Portanto: **não adicionar LFO RATE nem rockers pretos**; usar a
  frontal limpa para geometria/knobs/switches e a foto vintage para paleta e layout.
  Diferenças reissue×vintage que importam aqui: switches azuis mais claros/saturados no
  reissue; laranja mais avermelhado no vintage; madeira do reissue é cerejeira dos
  Apalaches com stain de nogueira [3][4], a do vintage é nogueira (walnut) de verdade,
  com variações por época (escura sem stain → mogno → stain marrom bem escuro) [5].
- Dimensões reais (reissue, painel abaixado): 727 × 435 × 146 mm, 44 teclas, 14,5 kg
  [3][4]. Um exemplar de museu de 1971 mede 71,8 × 43,0 × 14,5 cm [6]. Ou seja, o
  instrumento é ~1,67:1 (largura:profundidade) — a v0.5 (1280×760 = 1,68:1) já acerta
  a proporção geral da janela; o problema é a distribuição interna (ver §5).

## 1. Os três tipos de knob (agente 1)

Todos: corpo de plástico preto (baquelite/fenólico, acabamento acetinado, não brilhante
espelhado), tampa/inserto de alumínio escovado radial ("radial-brushed / spun aluminum")
com brilho cônico — o reflexo forma um cone de luz com ápice no centro, não um disco
branco chapado [7][8]. Sombra projetada curta e macia para baixo-direita (knob alto,
~15–20 mm). Nenhum knob tem anel colorido nem marca no painel além da escala serigrafada.

### 1.1 Seletores RANGE / WAVEFORM (6 posições) — "skirted pointer"
- Réplica comercial fiel: saia de 1,125" (28,6 mm) de diâmetro, ponteiro triangular,
  topo de metal escovado radial e linha indicadora [7][8]. É o knob de **maior saia**
  junto com o de frequência, mas visualmente lê menor porque a tampa é pequena.
- Proporções medidas na frontal: **tampa de alumínio ≈ 35–40% do diâmetro total**;
  o resto é a saia preta cônica, quase lisa, com facetamento **sutil** (a silhueta é
  praticamente circular; as facetas aparecem como variações de brilho, não como fatias
  de pizza com arestas duras).
- Ponteiro: um **braço triangular fino e comprido** que sai de perto da tampa e aponta
  até a borda da saia, embutido/pintado de branco-prata; largura na base ≈ 1/6 do raio,
  afunilando até a ponta. Há também uma linha fina gravada na tampa alinhada ao braço
  (relatos de venda citam "pointer lines carved into most of the chrome caps" [9]).
- Escala ao redor: RANGE = `LO 32' 16' 8' 4' 2'` (6 posições, LO = sub-áudio) [10][11];
  WAVEFORM = 6 **símbolos** desenhados (triângulo, tri-serra — no OSC 3, serra invertida
  —, serra, quadrada, pulso largo, pulso estreito) [10][11], sem texto "SAW" embaixo.
  Posições distribuídas num arco de ~270°? Não: nas fotos o arco útil é de ~240–270°
  com LO à esquerda (~9h) e 2' à direita (~3h) passando pelo topo. Ticks curtos brancos
  só nas posições, rótulos pequenos fora do arco.
- OSCILLATOR-1 **não tem** knob FREQUENCY: entre RANGE e WAVEFORM fica só o rótulo
  "OSCILLATOR-1 / FREQUENCY" e espaço vazio. OSC 2 e 3 têm os três knobs.

### 1.2 FREQUENCY (OSC 2 e 3) — disco grande
- O knob visualmente maior do painel: diâmetro total ≈ 1,15–1,25× o do knob contínuo.
- **Tampa de alumínio ≈ 60–68% do diâmetro total** (medido na frontal), disco
  levemente cônico com escovado radial bem visível e reflexo em cone. Ao redor, um
  anel preto estriado **estreito mas claramente visível** (não some): é ele que dá o
  contraste "disco prata dentro de anel preto".
- Indicador: ponto/linha branca pequena na borda do anel preto (estilo Cosmo: ponto
  branco no topo da empunhadura e na saia [7][8]). Na foto o ponto é discreto; quem
  lê a posição é o ponto contra a escala.
- Escala: −7 … +7 (semitons), números só nos ímpares (−7,−5,−3,−1,1,3,5,7) com tick
  central no 0 mais longo; arco ~270° [10]. Nada de "+6 ct" embaixo.

### 1.3 Contínuos (TUNE, GLIDE, MODULATION MIX, VOLUME×5, CUTOFF, EMPHASIS, AMOUNT OF
CONTOUR, ATTACK/DECAY/SUSTAIN×2, VOLUME de saída×2) — estilo Cosmo com ponto
- Diâmetro total ≈ 0,85–0,9× o do seletor (são os menores). Réplicas Cosmo: saia com
  flautas grandes (large fluting), tampa de metal escovado radial, **ponto branco**
  indicador no topo da empunhadura e na saia [7][8].
- **Tampa ≈ 55–62% do diâmetro total** (medido). O anel preto ao redor é estriado com
  ondulações **largas e rasas**: a silhueta continua quase circular (amplitude da
  ondulação ≈ 2–3% do raio), nunca uma estrela/engrenagem de pontas.
- Tampa não é branca: é alumínio cinza-prata com gradiente cônico (claro num quadrante,
  cinza médio no oposto). Na foto, o ponto mais claro da tampa fica abaixo do branco
  das teclas.
- Escalas (serigrafia, só números pares na maioria): 0–10 com 0,2,4,6,8,10 e ticks nos
  ímpares; CUTOFF FREQUENCY −4…+4 (números pares); TUNE −2…+2 aprox.; ATTACK/DECAY TIME
  com marcações de tempo `10, 200, 600 / M-SEC.` e `1, 5, 10 / SEC.`; SUSTAIN 0–10;
  MODULATION MIX com `OSC-3` à esquerda e `NOISE` à direita embaixo. **Nenhum valor
  numérico de leitura (%, Hz, ms) impresso sob o knob** — isso não existe no original.

### 1.4 Tamanhos relativos (resumo para o agente 1)
FREQUENCY (1,0) > seletor RANGE/WAVEFORM (~0,9) > contínuo (~0,78), em diâmetro total.
Tampa/diâmetro: seletor ~0,37 · contínuo ~0,58 · frequência ~0,64. Se só der para
acertar uma coisa: o contraste seletor (tampa pequena, saia preta dominante) ×
frequência (disco prata dominante) é a assinatura visual do OSCILLATOR BANK.

## 2. Switches rocker, rodas, power, phones (agente 2)

### 2.1 Código de cores (fato documentado, não inferência)
Laranja = conecta fontes de modulação; azul = liga/desliga fontes de áudio; branco =
funções de performance (GLIDE/DECAY); preto = seleção de fonte (só reissue) [1][2][12].
Lista completa no painel vintage:
- **Laranja (5)**: OSCILLATOR MODULATION (CONTROLLERS, horizontal), OSC.3 CONTROL
  (OSCILLATOR BANK, **vertical**), FILTER MODULATION, KEYBOARD CONTROL 1 e 2
  (coluna estreita à esquerda de MODIFIERS, horizontais).
- **Azul (9)**: 5 do MIXER (OSC1/2/3, EXTERNAL, NOISE — horizontais, alinhados aos
  knobs VOLUME por uma linha serigrafada), WHITE/PINK (**vertical**, à direita do
  NOISE VOLUME, WHITE em cima / PINK embaixo), MAIN OUTPUT e A-440 (OUTPUT, horizontais).
- **Branco (2)**: GLIDE e DECAY no painel esquerdo do teclado (horizontais, menores).
- **Preto (1)**: POWER, **vertical**, numa faixa estreita separada por linha vertical
  na extrema direita de OUTPUT, com luz piloto vermelha acima e texto POWER / ON.

### 2.2 Forma e cor
- Rocker retangular de cantos **levemente** arredondados, proporção largura:altura
  ≈ 2,1–2,3:1 (horizontal) — o vertical é o mesmo corpo girado. Superfície dividida
  ao meio por uma **emenda/degrau central**: a metade "pressionada" fica rente e a
  outra saliente, com sombra fina na emenda. **Não há ponto/furo indicador** — quem
  indica o estado é a inclinação + o rótulo ON serigrafado embaixo (à direita nos
  horizontais). Plástico acetinado com brilho suave no topo da metade saliente.
- Cores amostradas da frontal limpa (reissue): azul mediano ≈ `#93BEC9` (azul-claro
  acinzentado, bem menos saturado/verde que um "teal"); laranja ≈ `#E07020`–`#F07020`
  nos pixels saturados. No vintage da foto `image-fc2a4c7f.png` o azul é mais
  acinzentado/escuro (azul-ardósia) e o laranja puxa para vermelho-laranja. Para o
  alvo vintage: azul ≈ `#7FA3B0`–`#93BEC9`, laranja ≈ `#E85A1E`–`#F07020`, branco
  levemente creme `#E8E4DA`, preto do POWER ≈ `#1A1A1A`.
- Rótulos: nome acima do switch (2 linhas quando preciso: "FILTER / MODULATION",
  "KEYBOARD / CONTROL" com 1 e 2 à esquerda), "ON" pequeno embaixo. No MIXER, linha
  horizontal fina liga o knob VOLUME ao seu switch.

### 2.3 Rodas PITCH / MOD. e painel esquerdo
- Duas rodas **grandes, verticais, brancas/creme opacas** (as primeiríssimas eram
  transparentes; depois branco sólido — o padrão a copiar é o branco sólido [5]),
  saindo de fendas verticais no painel preto à esquerda das teclas. Altura visível da
  roda ≈ 45–55% da altura do painel esquerdo; ~~largura ≈ 1/4 da largura desse painel~~
  **[CORRIGIDO no ciclo 2 — era o erro que gerou as "rodas-pá": a face clara da roda
  mede 8–9 px na frontal de referência, ≈9% da largura do painel esquerdo; a fenda
  escura inteira ≈13%. Ver §7.1]**.
  Borda com estrias finas (knurl) e um **ponto escuro** de referência perto
  do centro da roda. PITCH à esquerda, MOD. à direita, rótulos embaixo.
- Acima das rodas: GLIDE e DECAY (rockers brancos horizontais, ~60% da largura de um
  rocker do painel principal) com ON embaixo; no vintage há também dois jacks pequenos
  à esquerda (footswitch de glide/decay) [13] — na frontal reissue esse espaço é o
  knob LFO RATE (não copiar). Parafusos pequenos escuros nos cantos do painel esquerdo.
- A roda de pitch original tem detente mecânico central, sem mola de retorno (mola só
  no reissue 2022) [12][13] — irrelevante visualmente, mas o ponto de referência deve
  ficar no centro quando em repouso.

### 2.4 OVERLOAD, PHONES, piloto
- OVERLOAD: luzinha redonda escura com aro metálico, à direita do EXTERNAL INPUT
  VOLUME, rótulo OVERLOAD acima; apagada é quase preta/marrom, não um LED vermelho
  aceso permanente. Flange fica ~1 mm fora do painel [14].
- PHONES: jack 1/4" com aro metálico prateado (porca/anel) e furo preto, à direita do
  VOLUME inferior de OUTPUT, rótulo PHONES acima. Diâmetro do aro ≈ 0,55× o knob contínuo.
- Piloto POWER: lente vermelha redonda pequena (≈0,35× o knob contínuo) com aro, acima
  do rocker preto vertical, na faixa estreita da direita.

## 3. Materiais e proporções gerais (agente 3)

### 3.1 Madeira
- Vintage: nogueira; reissue: cerejeira com stain de nogueira [3][5]. Nas fotos de
  referência o tom é **marrom quente médio-claro** (amostrado: faixa central ≈
  `#B07030`–`#C07030` na frontal limpa; ainda mais clara/alaranjada na foto vintage —
  diferença de iluminação, mirar o meio: base ~`#A96A34` com veio mais escuro).
- Veio **horizontal, fino e de baixo contraste**: linhas longas quase retas, variação
  suave de tom, poros discretos. Acabamento acetinado (satin), brilho difuso — donos
  descrevem "subtle shine… dulled a little over the years", explicitamente não glossy
  [15]. Nada de veio ondulado dramático, bandas escuras ou verniz espelhado.
- Estrutura: (a) **testeira de madeira acima do painel** (faixa horizontal com 2–3
  parafusinhos escuros), (b) laterais/cheeks verticais, (c) **faixa larga e plana entre
  o painel e as teclas** — é a superfície de madeira mais visível, altura ≈ 55–65% da
  altura do painel de knobs nas fotos frontais, com a plaqueta à direita, (d) faixa
  fina abaixo das teclas. O painel de knobs é **inclinado** no instrumento real; numa
  vista frontal de plugin isso se traduz em: painel mais "baixo" em relação à largura
  do que um retângulo chapado sugeriria (ver proporções em §3.4).

### 3.2 Painel
- Metal (alumínio fino; variantes com película plástica texturizada) [5], cor
  **carvão grafite**, não preto puro: amostrado ≈ `#404040`–`#505050` na frontal limpa
  (com luz), `#203040` na foto vintage (mais escura/azulada). Alvo prático: base
  `#2E3134`–`#3A3D40` com textura fina tipo casca de laranja/micropontilhado, **sem**
  escovado horizontal marcado.
- Serigrafia branca levemente creme, traço fino: linhas divisórias verticais finas
  entre seções, títulos de seção grandes mas de **peso leve/regular** (CONTROLLERS,
  OSCILLATOR BANK, MIXER, MODIFIERS, OUTPUT) na base de cada coluna, rótulos pequenos
  em caixa alta acima dos knobs, escalas com ticks curtos. Fonte: sans humanista da
  época (tipo Helvetica/Univers), sem bold.
- Parafusos: poucos, pequenos e escuros, na testeira de madeira e cantos do painel
  esquerdo — **não** parafusos prateados brilhantes nos 4 cantos do painel principal.
  As bordas laterais do painel mostram uma fininha faixa de alumínio claro (chassi).

### 3.3 Teclas e plaqueta
- 44 teclas (F a F / F0–C4 no reissue) [3][10]: 26 brancas, 18 pretas. Brancas
  **branco quente quase neutro** (amostrado `#E9E9E9` na frontal limpa; vintage bem
  cuidado fica entre branco e creme claro — não amarelo-manteiga), superfície lisa
  acetinada, frentes retas com cantinho levemente arredondado, separações finas e
  regulares. Pretas: pretas acetinadas, comprimento ≈ **60–65%** do comprimento visível
  da branca, largura ≈ 55–60% da branca, topo levemente inclinado/chanfrado, sem
  brilho espelhado nem gradiente forte. Feltro atrás das teclas praticamente não
  aparece na vista frontal (no máximo uma linha escura fina) — **sem faixa vermelha
  visível**. Sem rótulos de nota (C2, C3…) nas teclas.
- Plaqueta: retângulo preto de cantos levemente arredondados, proporção ≈ 2,2:1,
  sobre a faixa de madeira, encostada à direita (margem direita ≈ largura de 1 tecla
  branca), centrada verticalmente na faixa. Texto branco em 3 linhas: **"moog"** grande
  no logo estilizado (o "oo" interligado), "MUSIC INC." pequeno no meio, **"minimoog"**
  embaixo em sans bold minúscula. Variantes por época: R.A. Moog (1970–71, metal),
  Moog/Musonics (1971), Moog Music Inc. (1972 em diante, vinil — a da maioria) [5][6].
  Copiar a Moog Music Inc.

### 3.4 Proporções do conjunto **[REVISADO no ciclo 2 — medição pixel a pixel, §7.2]**
- Largura útil do painel dividida em colunas (divisórias medidas na frontal:
  x=72/185/366/578/759/859/891 de 819 px úteis): CONTROLLERS **13,8%** ·
  OSCILLATOR BANK **22,1%** · MIXER **25,9%** · MODIFIERS **22,1%** (não 25% — a
  coluninha dos rockers laranja fica *dentro* desses 22,1%) · OUTPUT **12,2%**
  (não 10%) + faixa POWER **3,9%**. OUTPUT+POWER = 16,1%, não 14%: é essa largura
  a mais que resolve as colisões do OUTPUT sem apertar MODIFIERS.
- Alturas (fração da altura do instrumento na frontal, y=10–527): testeira **7,7%** ·
  painel de knobs **39,7%** · faixa de madeira com plaqueta **17,4%** ·
  teclado+rodas **32,3%** · base **2,9%**. Dentro do teclado: painel das rodas
  **11,4%** da largura total, teclas **83,2%**, cheeks ~2,7% de cada lado.
  Alvo viável em px para 1280×760 (todos os desvios ≤1,4 pp da foto): §7.2.
- MODIFIERS é dividido ao meio por linha horizontal: FILTER (3 knobs) + contorno do
  filtro (ATTACK/DECAY/SUSTAIN) em cima; LOUDNESS CONTOUR (3 knobs) embaixo, título
  MODIFIERS na base. O título "FILTER" fica no topo, acima de EMPHASIS.

## 4. Imperfeições e desgaste realista (adendo de Gabriel)

Alvo: **instrumento vintage bem cuidado** ("very good / near mint, minor signs of use"
[16][17]) — não novo de loja, não surrado. Regra de ouro: o desgaste deve ser
percebido no zoom e apenas *sentido* na vista geral; se um arranhão chama atenção a
100% de zoom da janela, está forte demais. Tudo **determinístico** (semente fixa /
posições fixas no código), nada de `rand()` por repaint.

### 4.1 O que aplicar, onde e com que força
Intensidades em alfa/contraste relativos, para os agentes traduzirem:

1. **Painel — micro-riscos em arco ao redor dos knobs mais usados** (CUTOFF, VOLUME de
   saída, FREQUENCY 2/3, RANGE/WAVEFORM): 2–5 arcos finíssimos (1 px na escala da
   janela) seguindo o raio da saia, alfa 4–10% de branco-cinza, só em trechos curtos
   (20–70°), não círculos completos. Também 3–6 riscos retos aleatórios- fixos no
   painel inteiro, alfa ≤6%, comprimento ≤ 1 diâmetro de knob.
2. **Painel — oleosidade de dedos**: manchas difusas muito suaves (gradiente radial,
   alfa 3–6% mais claro e levemente mais quente) abaixo/ao redor de CUTOFF, MIXER e
   rockers laranja; sem contorno de digital desenhado (digital legível = exagero).
3. **Serigrafia — desbotamento leve e desigual**: títulos e rótulos em branco-creme a
   88–96% de opacidade, com 2–3 rótulos específicos (ex.: um "ON", um número de escala)
   a ~75–85%. Nunca letras faltando pedaço.
4. **Madeira — batidinhas e riscos**: 4–8 marquinhas claras finas (alfa 8–15%, cor
   palha) concentradas nos **cantos e bordas** da faixa central e das cheeks, seguindo
   ou cruzando o veio em ângulo raso; 1–2 dentinhos escuros pequenos nas quinas
   inferiores. Relatos reais: "scuffs and scratches around the edges and corners",
   "tiny gouge… surface marks", "small dull patch in the finish on the wood runner
   above the keybed" [9][14] — ou seja: borda e faixa acima das teclas, não o meio
   das superfícies. Uma área de brilho levemente mais fosca (alfa 4–7%) na faixa
   central, à esquerda da plaqueta (onde a mão apoia).
5. **Teclas brancas — amarelamento sutil e desigual**: base branco quente; 4–7 teclas
   (fixas) 2–4% mais amareladas que as vizinhas; microfissuras apenas como 1–2
   linhazinhas capilares (alfa ≤8%) em 2–3 teclas — o amarelamento real vem de oxidação
   do polímero [18], e em exemplar bem cuidado é leve. **Evitar**: amarelo uniforme
   forte (lê como "tecla de marfim de piano antigo", não Minimoog) e craquelê visível.
6. **Teclas pretas — desgaste de borda**: fio de luz mais claro e macio na aresta
   frontal/superior (highlight de 1 px, alfa 10–18%), variação mínima entre teclas;
   sem lascas nem cantos comidos.
7. **Tampas de alumínio dos knobs — oxidação/arranhões circulares**: o escovado radial
   já é a textura; somar 1–3 arcos concêntricos finíssimos (alfa 5–10%) e uma leve
   perda de brilho (cinza 3–5% mais fosco) em 2–3 knobs específicos (ex.: CUTOFF e um
   VOLUME). Sem manchas de corrosão, sem tampa "fosca de velha" em todos os knobs.
   Knobs reais perdem inlay/quebram na base em exemplares surrados [9] — **não** copiar.
8. **Switches — brilho de uso**: metade saliente do rocker com highlight acetinado um
   pouco mais polido (brilho +5–8%) nos mais usados (OSCILLATOR MODULATION, FILTER
   MODULATION, MAIN OUTPUT); leve desbotamento desigual de cor entre rockers da mesma
   cor (±3% de luminosidade, fixo por switch). Descoloração forte por UV/fumaça existe
   em exemplares reais [14] — **não** copiar.
9. **Poeira em frestas**: linha de sombra levemente mais clara/acinzentada (alfa 5–10%)
   só nas junções: base do painel com a madeira, ao redor da plaqueta, fendas das
   rodas, entre teclas no fundo. Nada de poeira sobre superfícies planas nem "sujeira"
   marrom.
10. **Plaqueta e hardware**: plaqueta com 1–2 risquinhos finos e brilho acetinado
    desigual; aro do PHONES e parafusos com leve perda de brilho (tarnish) [14], sem
    ferrugem.

### 4.2 O que evitar (vira sujeira/caricatura)
- Bubbling/bolhas do painel (defeito real de exemplares velhos, a ponto de trocarem o
  painel [14][15]) — não reproduzir.
- Riscos brancos grossos, gouges, madeira lascada, crack na testeira [14], teclas
  quebradas/amareladas fortes, serigrafia apagada, ferrugem, manchas de café/anel,
  vinheta de sujeira nas bordas, ruído/grão uniforme sobre tudo (grão ≠ desgaste).
- Desgaste simétrico/repetido por knob (mesmo arco em todos) e desgaste em lugar onde
  a mão não alcança (topo do painel, atrás dos knobs) com a mesma força do resto.

### 4.3 Critérios para os juízes avaliarem o desgaste
1. A 100%: nenhum arranhão/mancha individual chama atenção antes dos controles.
2. A 200–300% (zoom): percebem-se micro-riscos em arco, oleosidade difusa, veio com
   marquinhas de borda, teclas com variação sutil — e nada parece "desenhado".
3. Determinismo: dois screenshots seguidos são idênticos pixel a pixel (sem flicker).
4. Coerência de uso: desgaste maior em CUTOFF/VOLUME/rodas/borda da faixa de madeira;
   menor em A-440, OVERLOAD, cantos superiores.
5. Se removerem todo o desgaste, o painel fica "novo demais"; se dobrarem a força,
   fica "sujo". O ponto certo é o meio — julgar contra as fotos vintage de Gabriel,
   que são de exemplares bem cuidados.

## 5. Comparação com a v0.5 — divergências priorizadas

Ordem = impacto visual × facilidade. "Original" = §1–4 acima.

### P0 — erros de identidade (quem conhece o Minimoog nota na hora)
1. **Rodas PITCH/MOD. erradas em tudo**: v0.5 tem dois sliderzinhos pretos horizontais
   com risquinho laranja no rodapé do painel esquerdo; original são duas rodas
   verticais grandes brancas/creme em fendas, ocupando ~metade da altura do painel,
   com ponto escuro de referência e rótulos PITCH / MOD. embaixo (§2.3). GLIDE/DECAY
   da v0.5 são rockers teal; no original são **brancos** e ficam **acima** das rodas.
2. **Switches com ponto preto**: todos os rockers da v0.5 têm um furo/ponto preto —
   o original não tem ponto nenhum; o estado é a inclinação + emenda central (§2.2).
   Remover o ponto e desenhar a emenda/degrau do meio.
3. **Orientações trocadas**: OSC-3 CONTROL na v0.5 é horizontal e está meio escondido
   atrás do knob RANGE do OSC 3; no original é **vertical**, à esquerda do knob, bem
   visível. WHITE/PINK na v0.5 é horizontal; no original é **vertical** (WHITE cima /
   PINK baixo). POWER na v0.5 é rocker laranja horizontal; no original é **preto
   vertical** numa faixa estreita separada à direita, com piloto vermelho acima (§2.1).
4. **Plaqueta errada**: v0.5 tem só "minimoog" em itálico numa pílula arredondada;
   original é retângulo preto ~2,2:1 com "moog" (logo) + "MUSIC INC." + "minimoog"
   em 3 linhas, sobre uma faixa de madeira bem mais larga (§3.3).
5. **Leituras digitais sob os knobs** ("80%", "900 Hz", "3.0 oit", "120 ms", "16'",
   "SAW", "+6 ct"…): não existem no original. Remover todas; no lugar, as escalas
   serigrafadas corretas (§1). Idem rótulos C2–C5 nas teclas: remover.
6. **Faixa vermelha de feltro** visível atrás das teclas na v0.5: no original não
   aparece (§3.3). Remover ou reduzir a uma linha escura de sombra.

### P1 — proporções e paleta
7. **Madeira escura e dramática demais**: v0.5 amostra ~`#4B3017` na faixa central com
   veio ondulado de alto contraste; original ~`#A96A34`–`#C07030`, veio horizontal
   fino e calmo, acetinado (§3.1). É a maior diferença de "temperatura" da imagem.
8. **Painel preto puro com escovado horizontal**: v0.5 ~`#121213` com streaks; original
   grafite `#2E3134`–`#3A3D40` com textura fina pontilhada (§3.2). Subir o painel e
   tirar o escovado aproxima mais que qualquer detalhe de knob.
9. **Distribuição de alturas**: na v0.5 o painel de knobs ocupa ~63% da altura e a
   faixa de madeira ~7%; no original ~40% e ~15% (§3.4). Encolher o painel (ou
   alongar faixa+teclado) muda a silhueta inteira para a do instrumento. Falta também
   a **testeira de madeira acima do painel** (na v0.5 há só uma moldurinha fina).
10. **Teclas pretas longas e largas demais**: v0.5 ≈ 75–80% do comprimento da branca;
    original ≈ 60–65%, e mais estreitas (§3.3). Brancas da v0.5 amarelo-creme
    (`#EFE4C4`) com veio vertical desenhado; original branco quente liso (`~#E9E9E9`).
11. **Cores dos rockers**: teal da v0.5 (~`#51918C`) é verde e saturado demais;
    original é azul-claro acinzentado (~`#7FA3B0`–`#93BEC9`). Laranja da v0.5 está
    perto, mas pode avermelhar um pouco (`#E85A1E`–`#F07020`) (§2.2).
12. **Títulos de seção em bold** e rótulos grandes na v0.5; original usa peso
    leve/regular, títulos na base da coluna e rótulos pequenos (§3.2). "FILTER" na
    v0.5 está no topo mas grande demais; "OSCILLATOR-1" deveria ser
    "OSCILLATOR-1 / FREQUENCY" em 2 linhas pequenas sobre o espaço vazio.

### P2 — knobs e escalas
13. **Seletores**: na v0.5 a saia é um disco de fatias com arestas duras e o ponteiro é
    uma cunha branca larga; original: saia cônica quase lisa, tampa ~37% do diâmetro,
    braço ponteiro triangular **fino** até a borda + linha na tampa (§1.1). Faltam os
    rótulos LO/32'/16'/8'/4'/2' e os 6 símbolos de waveform ao redor.
14. **FREQUENCY**: na v0.5 o disco prata ocupa ~75% e o anel preto quase some, com
    escovado radial forte demais; original ~64% com anel preto estriado bem visível e
    ponto branco (§1.2). Escala −7…+7 ímpares, sem "+6 ct".
15. **Contínuos**: tampa branca estourada e saia em estrela de pontas na v0.5;
    original: tampa alumínio cinza com cone de luz (~58%), ondulação da saia rasa
    (silhueta quase circular), ponto branco na saia (§1.3). Escalas só com pares
    (0,2,4,6,8,10), CUTOFF −4…+4, tempos com M-SEC./SEC. — hoje a v0.5 numera 0–10
    inteiro em tudo, o que adensa o painel inteiro.
16. **Tamanhos relativos**: na v0.5 todos os knobs leem quase do mesmo tamanho;
    aplicar FREQUENCY 1,0 > seletor ~0,9 > contínuo ~0,78 (§1.4).
17. **Parafusos prateados brilhantes** nos cantos do painel da v0.5: original tem
    parafusinhos escuros discretos na madeira (§3.2). OVERLOAD da v0.5 é um pontinho
    vermelho aceso no meio do MIXER; original é lente escura com aro, à direita do
    EXTERNAL INPUT VOLUME (§2.4). PHONES: aro metálico maior e rótulo acima.

### P3 — desgaste (adendo)
18. **v0.5 é limpa de forma sintética**: sem micro-riscos, oleosidade, variação de
    serigrafia, marquinhas na madeira nem variação entre teclas — e ao mesmo tempo o
    veio exagerado e o escovado do painel funcionam como "sujeira" no lugar errado.
    Aplicar §4.1 com as intensidades indicadas, determinístico. Não exagerar: as
    fotos de referência são de instrumentos bem cuidados.

### O que a v0.5 já acerta (não regredir)
Layout geral em 5 seções na ordem certa; OSC 1 sem knob de frequência; rockers laranja
de FILTER MODULATION/KEYBOARD CONTROL 1-2 na coluna certa; proporção geral da janela
~1,68:1; 44 teclas; ausência de menu de presets. O switch MONO/POLY/UNISON é a única
adição permitida — hoje destoa por ser pílula; se der, estilizá-lo como rocker
laranja/preto no espírito do painel, sem fingir que é original.

## 6. Fontes
[1] Manual do reissue (PDF): https://www.scan.co.uk/PDFs/Products/74120.pdf — código de
cores dos rockers, rockers pretos acrescentados, painel esquerdo.
[2] UAD Minimoog Manual: https://help.uaudio.com/hc/en-us/articles/360041479272-Moog-Minimoog-Manual
[3] Vintage King, reissue: https://vintageking.com/blogs/gear-demos/moog-minimoog-model-d-reissue?srsltid=AfmBOopo8hhjesx5YTkWoNV-Adr2t488QHbzUvwu_cax4cQ-XAfPZi9z — cerejeira com stain de nogueira, 727×435×146 mm, 44 teclas.
[4] B&H, specs do reissue: https://www.bhphotovideo.com/c/product/1731828-REG/moog_minimoog_model_d_classic.html/includes
[5] Matrixsynth, evolução do Model D (badge, painel, rodas, madeira, switches):
https://www.matrixsynth.com/search?updated-max=2008-02-17T09:46:00-08:00&max-results=10&reverse-paginate=true
[6] Ingenium Collection, exemplar 1971: https://collection.ingenium.ca/en/item/2005.0095.001/ — dimensões, plaqueta "moog / MUSIC INC. / minimoog", acabamentos.
[7] CE Distribution, knobs: https://www.cedist.com/products/knobs?filters=4420a4424c190a4420b3258b3351b3255c3258a3271c3351a3353c3255a3274 — pointer 1,125", Cosmo com ponto, tampa escovada radial.
[8] Amplified Parts, knobs: https://www.amplifiedparts.com/products/knobs?sort=price_high_to_low&filters=190a4420b3258b3351b3255c4420a4424c3258a3271c3351a3353c3255a3274
[9] Reverb, R.A. Moog 1046 (estado/desgaste): https://reverb.com/it/item/50835647-r-a-moog-minimoog-model-d-soundgas-serviced
[10] KoniSynth, manual Minimoog: https://konisynth.es/manual/engines/minimoog.html — ranges, waveforms, escalas −7…+7.
[11] MusicRadar, guia Model D: https://www.musicradar.com/news/master-the-minimoog-model-d-create-classic-bass
[12] Synthesis Guru, Minimoog: https://synthesis.guru/en/articles/minimoog/ — código de cores, rodas, pitch sem mola no original.
[13] Service manual / manual de operação: https://archive.org/stream/moog_MINIMOOG-D_SERVICE_MANUAL/MINIMOOG-D_SERVICE_MANUAL_djvu.txt e http://www.VintageWindings.com/gen%20pop/8299543VW8335/ProAudio1/Minimoog%20Manual.pdf — painel esquerdo, jacks glide/decay, detente da roda.
[14] Matrixsynth, Minimoog 1973 restaurado (desgaste real): https://www.matrixsynth.com/2016/05/moog-minimoog-synthesizer-serviced-and.html
[15] Fórum Moog, restauração da madeira: https://forum.moogmusic.com/t/minimoog-wood-restoration-again/2899
[16] Reverb, Minimoog 1979: https://reverb.com/item/99108112-moog-minimoog-model-d-1979-operation-manual-poster-s-trig-cable-serviced
[17] Curio Comp, guia de condição: https://www.curiocomp.com/musical-instruments/moog-minimoog-model-d-1970-1981
[18] Amarelamento de teclas vintage: http://commercialtoolry.com/electronics/eco-friendly-cleaning-tips-for-vintage-synth-keys (fonte fraca, usada só para o mecanismo de oxidação; a intensidade recomendada vem das fotos de Gabriel)

Ressalva de acesso: nenhuma referência pedida estava inacessível; as duas imagens que
não são fotos (`image-ea3e77a8.png`, `model_d.png`) foram sinalizadas no §0. Cores e
proporções marcadas como "medido/amostrado" vêm das imagens de Gabriel, não das URLs.

## 7. REVISÃO CICLO 2 (agente 5, 26/12/2026) — correções pós-vereditos

Método: medição pixel a pixel (PIL) na frontal `image-86e6b306.png` (959×540;
instrumento x≈42–922, y≈10–527) e crops 3–4× das rodas, plaqueta e faixa de
madeira; foto vintage `image-fc2a4c7f.png` para o painel esquerdo (jacks);
screenshot `painel-ciclo1-teste.png` para o estado atual. Onde o ciclo 1 errou,
o número novo substitui o antigo. **Alvos em px são para a janela 1280×760.**

### 7.1 Rodas PITCH/MOD. — a correção principal (agente 2)

Medido na frontal: painel esquerdo x≈65–164 (100 px); face clara de cada roda
**8–9 px de largura (≈9% do painel)**, x=100–107 (PITCH) e 141–149 (MOD.);
fenda escura ao redor ≈13 px (≈13% do painel — é daqui que vem o "~13%" do
juiz 2; o "~1/4" do §2.3 original estava errado e induziu as rodas-pá de
32–44 px do ciclo 1). Altura: face clara y≈412–480 (69 px ≈41% do painel
esquerdo de 167 px); fenda y≈405–485 (≈48%). Centros das rodas a 39% e 80%
da largura do painel esquerdo; distância entre centros ≈41% do painel.

**Alvo (painel esquerdo de 148 px de largura × 244 px de altura, §7.2):**
- **Fenda**: 19–20 px de largura × 116–120 px de altura (48% da fileira do
  teclado), retângulo de cantos quase retos (raio ≤3 px), preto profundo
  (#0A0A0B) com sombra interna: borda superior/inferior da fenda projeta
  sombra sobre a roda (a roda "some" nas extremidades — ver forma abaixo).
- **Face visível da roda**: **13–15 px de largura** (9–10% do painel; ~1/3 da
  largura do ciclo 1), altura clara 96–104 px centrada na fenda. Centros em
  x = painel+58 px (PITCH) e painel+119 px (MOD.).
- **Forma — cilindro, não pílula**: a roda é a borda de um disco fino cujo
  eixo é horizontal; na vista frontal vê-se uma tira vertical estreita cuja
  superfície **curva para dentro do painel nas extremidades superior e
  inferior** (escurece e estreita até sumir na fenda — nunca termina em
  semicírculo arredondado como slider/pílula) e curva também nas laterais
  (cilindro: centro claro, laterais em sombra). Tradução em desenho:
  gradiente horizontal simétrico (sombra–claro–sombra, laterais a ~55–65% da
  luminosidade do centro) × gradiente vertical de extremidade (últimos
  12–15% de cada ponta escurecem até ~30% e a largura aparente afunila
  ~20%). Sem contorno preto duro ao redor da tira.
- **Cor**: branco-creme opaco, centro ≈ `#E9E6DC`–`#F0EDE4` (na foto a roda é
  o objeto mais claro do painel esquerdo, acima do branco das teclas em
  luminosidade aparente por estar inclinada para a luz), laterais
  `#B9B4A6`–`#CFC9BA`.
- **Estrias**: horizontais, **finas e rasas** — na foto são linhas de sombra
  de 1 px espaçadas ~4–5 px (escala do plugin: passo 4 px, contraste
  ΔL ≈ 8–14/255, mais visíveis nas laterais curvas que no centro). O ciclo 1
  usou nervura forte tipo persiana (contraste alto + passo largo): reduzir o
  contraste pela metade e o passo para 4 px. As estrias acompanham a
  curvatura vertical: perto das extremidades o passo aparente comprime
  (foreshortening) — comprimir o passo nos últimos 15% de cada ponta vende o
  cilindro mais que qualquer sombra.
- **Ponto de referência**: círculo escuro Ø 4–5 px, centrado horizontalmente
  na tira; PITCH em repouso no centro vertical da fenda, MOD. embaixo
  (posição mínima). Na foto o ponto é um furo/pino escuro discreto, não um
  marcador desenhado grande.
- **Rótulos** PITCH / MOD. abaixo das fendas, centrados nos centros das
  rodas, mesmo tamanho dos rótulos de knob (§7.5).

**GLIDE/DECAY + jacks (vintage, foto `image-fc2a4c7f.png` crop do painel
esquerdo):** duas fileiras empilhadas na metade superior do painel esquerdo.
Cada fileira: **jack de footswitch à esquerda** (anel metálico Ø 19–22 px no
plugin ≈ 0,5× o knob contínuo, furo preto Ø 8–9 px, porca hexagonal sutil),
rótulo GLIDE (fileira de cima) / DECAY (de baixo) no meio, **rocker branco à
direita** (50–55 px × 16–18 px, ou seja ~36% da largura do painel esquerdo —
medido 37/100 px na frontal reissue, onde GLIDE/DECAY já são empilhados à
direita e o lugar dos jacks é ocupado pelo LFO RATE que **não** copiamos).
"ON" pequeno abaixo da ponta direita de cada rocker. Fileiras ocupam os
~38% superiores do painel; fendas das rodas começam abaixo delas. Parafusos
escuros Ø 7–8 px nos 4 cantos + 2 entre as rodas (na foto há parafusos
flanqueando as fendas na altura média e embaixo).

### 7.2 Proporções — alvo viável em 1280×760 (agente 3, com 1/2)

Foto (instrumento) × ciclo 1 × **alvo ciclo 2**:

| Faixa | Foto | Ciclo 1 | **Alvo px** | **Alvo %** | Desvio vs foto |
|---|---|---|---|---|---|
| Testeira de madeira | 7,7% | 4,5% (34) | **48** | 6,3% | −1,4 pp |
| Painel de knobs | 39,7% | 50,0% (380) | **312** | 41,1% | +1,4 pp |
| Faixa de madeira/plaqueta | 17,4% | 15,0% (114) | **124** | 16,3% | −1,1 pp |
| Teclado + rodas | 32,3% | 26,8% (204) | **244** | 32,1% | −0,2 pp |
| Base de madeira | 2,9% | 3,7% (28) | **32** | 4,2% | +1,3 pp |

**Por que não os 40% exatos (304 px) nem os 39,7% da foto (301 px):** o
gargalo é o OSCILLATOR BANK, 3 fileiras de knobs com escala + rótulo. Com
painel de 312 px: título da seção reserva ~28 px na base, passo entre
fileiras = (312−28)/3 ≈ 95 px. Envelope de um knob = diâmetro + anel de
escala (numerais a raio = raio do knob + 9 px, altura 8 px): FREQUENCY
Ø 51 → envelope Ø ~78 px; rótulo de 9 px acima com respiro de 4 px →
~91 px < 95 px. **Cabe, com ~4 px de folga.** Com 301 px o passo cai para
91 px e a folga some: qualquer respiro mínimo (§7.5) força numeral de 7 px
ou rótulo encostado — foi assim que nasceram as colisões do ciclo 1, só que
na horizontal. 312 px (41,1%) é o compromisso: desvio de +1,4 pp da foto
(dentro do "poucos pp" dos juízes) comprando legibilidade e respiro.
Condição: os knobs **encolhem ~15%** em relação ao ciclo 1 mantendo as
razões do §1.4 — FREQUENCY Ø 50–52, seletor Ø 45–47, contínuo Ø 39–41
(ciclo 1: 60/54/47). Quem não encolher o knob não consegue encolher o
painel; as duas coisas são um pacote só.

**Colunas** (cheeks de 26 px de cada lado, largura útil 1227 px; % medidos
na foto, §3.4 revisado):

| Coluna | % | **px** | Ciclo 1 (px aprox.) |
|---|---|---|---|
| CONTROLLERS | 13,8 | **169** | 183 |
| OSCILLATOR BANK | 22,1 | **271** | 310 |
| MIXER | 25,9 | **318** | 300 |
| MODIFIERS | 22,1 | **271** | 290 |
| OUTPUT | 12,2 | **150** | 102 |
| POWER | 3,9 | **48** | 40 |

Conferência de cabimento: OSC/MODIFIERS com 3 knobs em 271 px → passo
horizontal ~88 px, envelope Ø 78 (FREQUENCY) deixa ~10 px entre envelopes
vizinhos — é o respiro que elimina o "5200" (§7.5). OUTPUT com 150 px:
knob VOLUME (envelope Ø ~66) + rocker MAIN OUTPUT (44 px) + respiros cabem
lado a lado sem o "ON" cruzar a divisória do POWER. MODIFIERS: a coluninha
dos rockers laranja (FILTER MODULATION/KEYBOARD CONTROL 1/2) fica dentro
dos 271 px, à esquerda, ~52 px de largura, e os 3 knobs da fileira dividem
os ~219 px restantes (passo ~73 px, envelope do contínuo Ø ~66 — justo mas
sem colisão se os numerais ficarem a raio ≤33 px do centro).

**Fileira do teclado** (1280 px): cheek 26 + painel das rodas **148**
(11,6%) + teclas **1080** (84,4%) + cheek 26. Tecla branca: passo
1080/26 = **41,5 px**. Plaqueta: ver §7.3.

### 7.3 Logo "moog" e plaqueta — desenho vetorial (agente 3/2)

Medido na frontal: plaqueta x≈764–855, y≈280–324 → **91×44 px, proporção
2,07:1**, altura = 49% da faixa de madeira (90 px), centrada verticalmente
na faixa; margem direita até a borda interna da cheek ≈ 42 px na foto
(≈1,5 passo de tecla branca — o "≈1 tecla" do §3.3 estava curto).
**Alvo no plugin: 128×60 px (2,13:1) numa faixa de 124 px (48% da faixa —
o ciclo 1 tinha 141×64 em faixa de 114 = 56%, daí "grande em relação à
faixa"), margem direita 58–64 px a partir da borda interna da cheek
direita, centrada na faixa.** Cantos raio 5–6 px, fundo preto acetinado
`#151517`–`#1C1C1E` (não preto puro chapado: leve gradiente vertical +
brilho difuso), sem borda clara.

**O logo não é fonte — é desenho.** Do crop 4× da plaqueta: letras
minúsculas arredondadas de **traço monoline grosso** (espessura ≈ 18–20% da
altura-x), terminais arredondados, sem serifa, largura generosa. O "m" são
dois arcos ligados a uma haste esquerda reta. Os dois "o" são **anéis que se
entrecruzam como um símbolo de infinito/Venn**: o segundo "o" começa onde o
primeiro termina, compartilhando o cruzamento — não são dois círculos
separados com kerning fechado (foi o erro do ciclo 1). O "g" é um anel como
o "o" com uma cauda descendente que desce ~35% da altura-x abaixo da linha
de base e curva para a esquerda fechando um laço inferior aberto. Altura-x
uniforme para m/o/g (o topo do "m" = topo dos "o").

Receita JUCE (desenhar com `Path` + `stroke` de pontas/junções redondas,
não com fonte; caixa unitária 100 × 40, origem no topo-esquerdo, linha de
base em y=30, altura-x = 26, espessura do traço = 5):
- **m**: haste vertical x=4 de y=30 até y=6; arco 1: semicírculo de centro
  (12,12) raio 8 ligando a haste a uma haste média x=20 (y=12→30); arco 2:
  centro (28,12) raio 8 até haste final x=36 (y=12→30). (Na prática: path
  contínuo subindo a haste, dois arcos, descendo — como um "m" de um traço
  só, sem levantar a caneta.)
- **oo interligado**: dois círculos de raio 11, centros (52,17) e (70,17) —
  distância entre centros 18 < 2×raio 22, ou seja **sobreposição de ~4
  unidades**: desenhar os dois anéis completos; o cruzamento em X no meio é
  a assinatura do logo. Para reforçar o "entrelace", interromper
  (não desenhar) o trecho do anel esquerdo que ficaria "atrás" no cruzamento
  superior — opcional; dois anéis completos já leem como o logo a 128 px.
- **g**: anel raio 11 centro (90,17) encostando no segundo "o" (centros a 20
  de distância, sobreposição leve de 2); cauda: do lado direito do anel
  (x≈100, y=20) descer reto até y=34 e curvar para a esquerda até (86,38),
  terminal arredondado — laço inferior aberto, sem fechar o círculo de baixo.
- Ajustar a caixa ao tamanho final: na plaqueta de 128×60, o logo ocupa
  ~78 px de largura × ~30 px de altura (com a cauda do "g"), encostado à
  esquerda com margem interna de ~14 px, topo a ~8 px da borda superior.

**Plaqueta completa (3 linhas, alinhadas à esquerda na margem interna):**
1. logo "moog" desenhado como acima, branco-creme `#EDEAE2`;
2. "MUSIC INC." em caixa alta pequena (altura de caixa ~6 px no plugin,
   tracking largo ~15%), logo abaixo do "oo", mesmo branco a ~85% de
   opacidade (no ciclo 1 estava cinza apagado demais — na foto é branco
   legível, só pequeno);
3. "minimoog" em sans bold minúscula, altura-x ~11 px, tracking levemente
   fechado, branco-creme — é a linha mais "pesada" da plaqueta depois do
   logo. Na foto as 3 linhas ocupam ~75% da altura da plaqueta com respiro
   maior embaixo.

### 7.4 Madeira, teclas e desgaste — intensidades revisadas (agentes 1–3)

**Madeira — por que o ciclo 1 leu "laminado/MDF":** veio regular demais,
contraste baixo demais e uniforme demais. Medido na faixa da frontal:
mediana RGB(190,118,53) (foto clara; alvo de base continua
`#A96A34`–`#C07030` do §3.1), mas os pixels variam p5–p95 de R 175→204 e a
mediana por linha varia R 183–199 (±4% banda a banda). A nogueira real na
foto tem: (a) **poros finos** — pontilhado escuro de 1–2 px, denso,
irregular, ΔL −8 a −16/255 contra a base; (b) **bandas longitudinais
irregulares** de 3–14 px de largura, espaçamento desigual, bordas difusas,
ΔL ±6–12/255, com ondulação lenta (a banda desvia ±2–4 px ao longo de
200 px e às vezes some/funde); (c) 2–4 **linhas de veio mais escuras** por
superfície, finas (1–2 px), descontínuas, ΔL −14 a −22/255; (d) variação de
matiz: trechos mais avermelhados e trechos mais marrons/cinzentos (±5% de
saturação), nunca laranja uniforme. Direção: **faixa central, testeira e
base = veio horizontal** (ao longo da largura); **cheeks laterais = veio
vertical** na vista frontal (ao longo da altura da cheek — no instrumento é
o veio ao longo da profundidade, que na frontal projeta vertical). Acetinado:
gradiente de brilho difuso e largo (ΔL +6–10/255 numa banda suave), sem
reflexo especular pontual. Regra anti-laminado: **nenhum elemento se repete
com período regular** — se der para medir um período no veio, está errado;
espaçamentos e larguras devem variar ±50% em torno da média.

**Teclas pretas — medição e o alvo honesto:** na frontal, passo da branca =
28,5 px; o **topo plano** da preta mede 10 px (**35% do passo**) e a
**silhueta total incluindo os chanfros laterais sombreados** mede ~14 px
(**49%**). O "55–60%" do §3.3 original só se sustenta contando chanfro +
sombra projetada. **Alvo no plugin (passo 41,5 px): silhueta total 21–23 px
(52–56% do passo), topo plano 16–17 px (39–41%), chanfros laterais de
2,5–3 px de cada lado em tom intermediário** (gradiente do topo
`#26262A` para a lateral `#101012`), comprimento 60–63% do comprimento
visível da branca (medido na foto: pretas terminam a ~59% da fileira).
Desenhar um retângulo sólido de 55–60% (23–25 px de preto chapado) fica
**mais largo que a foto** — os juízes devem medir a silhueta incluindo
chanfros, não só o núcleo preto. O ciclo 1 tinha 18 px sólidos (44%): o
conserto é +3–5 px de silhueta com chanfro, não +7 px de sólido.
**Lábio/chanfro:** branca com frente levemente saliente (lábio frontal de
4–6 px em tom ~4% mais escuro que o topo, separação por linha de sombra de
1 px), topo sem degradê cinza (o ciclo 1 tinha degradê uniforme clonado:
trocar por variação por tecla, §7.4 desgaste); preta com topo levemente
inclinado (mais alto atrás), aresta frontal com fio de luz de 1 px
(ΔL +18–28/255, alfa 25–35% de branco — o §4.1 pedia 10–18%, fraco demais
a 300%) e cantos frontais chanfrados a 45° por 2–3 px.

**Desgaste — intensidades revisadas.** Diagnóstico dos juízes: plástico ok
a 300%, madeira/metal/marfim abaixo do limiar, desequilíbrio entre
materiais. Critério numérico: perceptível a 300% = contraste local
**ΔL ≥ 6–8/255** em área de pelo menos ~3×3 px da janela; invisível a 100%
= nenhum elemento isolado com ΔL > 25/255 em área > 2×2 px. Revisões sobre
o §4.1 (multiplicadores sobre o que o ciclo 1 declarou):
- **Painel, micro-riscos em arco**: alfa 4–10% → **10–18%** de branco-cinza,
  3–6 arcos por knob usado, trechos de 25–80°, raio = raio da saia + 2–5 px.
- **Painel, oleosidade**: alfa 3–6% → **6–10%**, manchas de Ø 60–120 px ao
  redor de CUTOFF/MIXER/rockers laranja, borda totalmente difusa.
- **Serigrafia**: opacidade 88–96% → manter; 2–3 rótulos a 75–85% → manter,
  mas garantir que existam de fato (no ciclo 1 não se percebiam).
- **Madeira, marquinhas de borda**: alfa 8–15% → **16–26%** (cor palha
  `#E8C898`), 6–12 marquinhas de 4–18 px de comprimento concentradas em
  cantos/bordas da faixa e cheeks + 2–3 dentinhos escuros (ΔL −20/255,
  2–4 px) nas quinas inferiores; área fosca de apoio à esquerda da plaqueta
  alfa 4–7% → **8–12%**.
- **Teclas brancas**: variação entre teclas 2–4% → **3–6%** de amarelamento
  em 5–8 teclas fixas + variação de luminosidade ±2% tecla a tecla (quebra
  o degradê clonado); microfissuras alfa ≤8% → **10–14%**, 1–2 por tecla em
  3–4 teclas.
- **Tampas de alumínio**: arcos concêntricos alfa 5–10% → **9–15%**; perda
  de brilho 3–5% → **5–8%** em 2–3 knobs; **variar o cone de luz por knob**
  (ângulo do cone ±15° e intensidade ±10% por posição fixa — tampas-clone
  foram apontadas pelo juiz 3).
- **Rockers/plástico**: manter o nível do ciclo 1 (foi o único aprovado a
  300%); só trocar riscos diagonais retos "desenhados" por riscos curtos
  curvos/seguindo a borda, alfa 10–16%.
- **Poeira em frestas**: alfa 5–10% → **8–14%**, só nas junções listadas.
- **Plaqueta/hardware**: risquinhos alfa 12–18%; tarnish dos aros manter.
Equilíbrio final: os quatro materiais (plástico, madeira, metal, marfim)
devem cruzar o limiar ΔL 6–8/255 a 300% **todos**, e nenhum cruzar
ΔL 25/255 em área grande a 100%. Determinismo inegociável (semente fixa).

### 7.5 Serigrafia — tamanhos e respiros mínimos (agente 1, com 2/3)

Tamanhos na foto (escalados para o painel de 312 px; o original é
arejado — título grande em relação ao rótulo, mas tudo pequeno em relação
ao knob): título de seção cap-height ≈ 5,5% da altura do painel; rótulo de
knob ≈ 55% do título; numeral de escala ≈ 45% do título. **Alvo no plugin:**
- Título de seção (CONTROLLERS, OSCILLATOR BANK…): fonte **16–17 px**, peso
  regular, tracking +2%, na base da coluna.
- Subtítulo (FILTER, LOUDNESS CONTOUR): **12–13 px**.
- Rótulo de knob/switch (TUNE, VOLUME, WAVEFORM…): **9 px**, caixa alta.
- Numeral/símbolo de escala: **8 px** (símbolos de waveform ~9×7 px).
- "ON" e micro-rótulos (M-SEC./SEC., OSC-3/NOISE): **7,5–8 px**.
Razão título:rótulo:numeral ≈ **1 : 0,55 : 0,47**. Se um tamanho precisar
ceder, cede o título (para 15 px), nunca o numeral abaixo de 7,5 px.

**Respiros mínimos (zero colisão é critério de reprovação):**
- Texto × texto: **≥4 px** entre caixas de texto vizinhas (o "5200" nasceu
  de ~0 px entre o "5" do DECAY e o "200" do ATTACK: com passo de knob de
  88 px em MODIFIERS/OSC e numerais a raio ≤33 px, sobram ≥10 px — conferir
  nos pares ATTACK/DECAY das duas fileiras).
- Texto × divisória de coluna: **≥6 px** ("OSC.3 CONTROL" e "FILTER
  MODULATION" cruzavam/encostavam; "ON" do MAIN OUTPUT era atravessado pela
  divisória do POWER — com OUTPUT de 150 px, posicionar o rocker para o
  "ON" terminar ≥6 px antes da divisória).
- Símbolo de WAVEFORM × título "WAVEFORM": símbolos no anel de escala a
  raio = raio do seletor + 10 px; título do knob ≥6 px acima do símbolo mais
  alto do arco (a colisão nº 1 do ciclo 1, nos 3 osciladores). Idem "0" do
  TUNE × rótulo TUNE e "0" do CUTOFF × "FREQUENCY": o numeral do topo do
  arco fica ≥5 px abaixo do rótulo.
- Numeral × corpo do knob vizinho/rocker/jack: ≥4 px (o "8" do VOLUME
  coberto pelo rocker MAIN OUTPUT e o "8" encostando no aro do PHONES).
- Envelope completo do knob (knob + escala + rótulo) × envelope vizinho:
  ≥6 px em qualquer direção.
- Linhas do MIXER ligam de fato cada knob VOLUME ao seu rocker (no ciclo 1
  as de OSC2/OSC3 flutuavam); divisória horizontal de MODIFIERS com a mesma
  espessura/cor das verticais (1 px, branco-creme a ~55% — no ciclo 1 lia
  como régua bege grossa).
- Rockers de tamanho **uniforme** no painel principal: **44–46 × 15–17 px**
  (medido na foto ~28×10 px × escala 1,55); verticais = mesmo corpo girado.
  GLIDE/DECAY 50–55 × 16–18 px (§7.1). Piloto POWER Ø 11–12 px sem halo
  (glow ≤2 px, alfa ≤25%); aro do PHONES Ø 22–24 px, anel fino.
