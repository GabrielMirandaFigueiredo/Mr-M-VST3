# 3D — Agente 8 (Severa, juíza): veredito sobre a v0.7.2-3d

Data: 27/12/2026. Critério: o do Heitor **+100%**, independente — não li o
relatório dele. Régua: `docs/3d-agente-5-dora.md` (Dora) contra o mockup
Exemplo 1 (`docs/exemplos-visuais/…caa67b4a….webp`, 1792×1152). Erros de IA
do mockup (Dora §9: gibberish, OUTPUT vermelho do Model Mini, rodas amarelas
largas, cunha branca do seletor etc.) **não** foram cobrados. Julguei, não
corrigi. Nada de push.

Material julgado: `painel-v0.7.2-3d.png` (1280×860), `-grande` (2048×1376),
`-pequeno` (832×559), `-knobs-teclado` (992×1224), `-plaqueta` (512×416),
com closes ampliados a 200–300% do `-grande` e medições de pixel (medianas
PIL) minhas, citadas abaixo.

## VEREDITO: REPROVADO

Não é "quase". No tamanho normal, de relance, lê-se um Minimoog quente —
mas em menos de cinco segundos o olho tropeça: **"FILTER" impresso na
madeira da testeira**, **teclas pretas deitadas sobre a faixa de madeira e
sobre a plaqueta**, **tampas de knob com ponta de cone perolada**, **rockers
que são barrinhas sem estado**, **rodas que são zíperes cinzentos** e uma
**barra de presets de UI colada no topo de um gabinete sem perspectiva,
sem fundo de estúdio**. Gabriel não sente "o estúdio anos 70 do Exemplo 1";
sente uma montagem de sprites bem-intencionada sobre um fundo renderizado.
Com critério dobrado, isso não passa — e, francamente, com critério simples
também não passaria nos P0 abaixo.

O que salva a versão de ser descartável: o **clima de cor** chegou perto
(medições na tabela) e o **conteúdo** está certo. O que reprova é geometria,
material dos controles e integração — exatamente o que separa foto de colagem.

---

## Medições (evidência, não impressão)

Medianas no `-grande`, comparadas ao renderizado-alvo da Dora §10.3:

| Superfície | v0.7.2-3d (medido) | Alvo Dora/mockup | Leitura |
|---|---|---|---|
| Faixa de madeira (centro) | `#713F21` | ~`#6F381B` | perto; mas à esquerda sobe a `#814726` — gradiente lateral forte demais, laranja |
| Testeira | `#633619` | `#683216` | perto |
| Lábio frontal | `#3D1B05` | ~`#421E0C` | perto na cor, errado na forma (P0-1) |
| Cheeks | `#46220B` / `#341909` | ~`#592B11` em sombra | escuras e sem veio: tiras, não peças |
| Painel livre | `#29231B` / `#262019` | ~`#241D19` | **no alvo** |
| Branca (topo) | `#E5D9CC` | `#F0D9BC`–`#F9E7CF` | fria/cinzenta: falta o creme quente da luz (B alto demais) |
| Preta (topo) | `#18130E` | quase preta c/ especular quente | topo ok; **frente `#624F39`** — faixa marrom absurda (P0-5) |
| Rocker azul | `#798D8C` | renderizado ~`#7E9CA8` | cinza-esverdeado morto, sem azul |
| Rocker laranja | `#B34D0D` | ~`#C5692E` sem neon | escuro/terroso, chapado |
| Roda pitch (centro) | `#9D8D79` | branco-creme `#E9E6DC` albedo sob luz quente | cinza-bege sujo |
| Plaqueta | `#191711` | `#151517`–`#1C1C1E` | cor ok; forma/texto reprovados (P0-6) |
| Fundo lateral | `#2D1F13` (tira de ~20 px) | `#51443D`→`#2E2520` radial | não há fundo: há fresta |
| Barra de presets | `#312B24`, ~55 px = 4,0% da altura | não existe no mockup | UI cinza sobre madeira (P0-7) |

Proporções medidas no `-grande`:

- Instrumento ocupa **~98% da largura** (Dora: 94–96%, com respiro de
  estúdio). Laterais são frestas escuras, não fundo.
- Alturas projetadas (sem a barra): testeira ~11,7% · painel ~33,7% ·
  faixa ~14,4% · teclado ~29,5% · lábio/base ~10,7%. Dora §1.1/§10.2:
  7,7 · 39,7 · 17,4 · 32,3 · 2,9 (±2 pp). Mesmo descontando que o mockup
  também desvia da frontal limpa, aqui a **testeira e o lábio incham e o
  painel encolhe**: o instrumento lê achatado e frontal, não inclinado.
- Brancas: passo regular de **61 px**, 26 teclas — correto. Pretas:
  largura **36–38 px = 59–62% do passo** (Dora: 49–56%) — gordas; e o topo
  delas invade a faixa de madeira (P0-2).
- Rockers azuis/laranja: ~86–90 × 28–30 px, razão **~3,0:1** (Dora:
  2,1–2,3:1, 24–26×10–11 mm) — compridos e finos, cara de barrinha de UI.
- Plaqueta: ~230×140 px, razão **~1,64:1** (Dora: ~2,1:1) — alta demais
  por causa da linha "Versão: 0.7.2".
- Rodas: ~22 px de face em painel esquerdo de ~215 px (~10%, dentro da
  Dora) — a largura está certa; **a forma e a cor é que denunciam** (P0-4).

---

## P0 — reprovam sozinhos

### P0-1. Não há instrumento 3D: há cinco faixas frontais empilhadas — Otto/Luzia
Painel, testeira, faixa, teclado e lábio são retângulos frontais paralelos
ao plano da imagem. Não se lê o painel inclinado a 34° (Dora §1.2), não há
câmera a 32–38° (§8), as cheeks são tiras verticais sem o perfil em degrau
(§1.3), a testeira é uma prateleira que sobra para os lados e o lábio é uma
tábua alta e plana. No mockup, mesmo com os erros de IA, há profundidade:
cheeks trapezoidais, teclado em perspectiva suave, sombra sob o lábio.
Aqui, tirar os controles e sobra um diagrama de faixas. **Corrigir:**
geometria/câmera da Dora §1+§8 de verdade — ou, se a arquitetura é fundo
2D + sprites, o fundo tem de *desenhar* essa perspectiva (cheeks em degrau,
encurtamento do teclado, testeira com topo que pega luz e sombra fina
sobre o painel), e os sprites têm de obedecer ao mesmo encurtamento.
Hoje fundo e sprites vivem em projeções diferentes.

### P0-2. Teclas pretas deitadas sobre a madeira e sobre a plaqueta — Otto/Ciro
No close, o topo das pretas ultrapassa a cama do teclado e **deita sobre a
faixa de madeira**, com a sombra da faixa passando *atrás* delas; à direita,
três pretas **cortam a plaqueta** (ver `-plaqueta`: a plaqueta desce abaixo
da faixa e as teclas passam na frente dela). Fisicamente impossível e é o
artefato mais gritante da montagem: denuncia ordem de desenho de sprite.
No real/mockup, as pretas terminam antes da faixa, com linha fina de
sombra/feltro atrás (§1.4). **Corrigir:** encurtar/reposicionar o teclado
para a cama dele, plaqueta inteiramente sobre a faixa com margem, feltro
escuro fino atrás das pretas, sombra projetada curta das pretas sobre as
brancas (hoje quase inexistente).

### P0-3. Tampa de knob cônica perolada com ponta — Vera
A 300%, a tampa é um **cone com ápice pontudo no centro** (quase um
mamilo de alumínio), gradiente radial branco→cinza, anéis concêntricos
visíveis, idêntica em todos os knobs — pérola/botão, não alumínio torneado
com escovado radial. Não há o cone de luz em quadrante (um lado claro, o
oposto cinza médio, Dora §4), não há variação de ângulo/intensidade entre
knobs (clone = CGI, §4), a saia é uma rosca preta fosca e peluda sem
flautas nem facetamento, e o ponteiro do seletor é uma gotinha branca, não
o braço triangular fino da tampa à borda (§4). A sombra é só uma crescente
embaixo: knob colado, sem altura. **Corrigir:** tampa quase plana com domo
de 0,5–1 mm, reflexo em quadrante variando ±15°/±10% por knob, saia com
flautas rasas (contínuo/FREQUENCY) e quase lisa facetada (seletor),
ponteiro triangular fino, sombra de contato + projetada curta para
baixo-direita. Hierarquia de diâmetros está certa; o material, não.

### P0-4. Rockers sem leitura de estado e rodas-zíper — Vera
Rocker: barrinha retangular de cantos quase retos, com um **sulco
horizontal ao longo do comprimento** — o eixo de balanço está desenhado
errado. Não há emenda central, metade saliente × metade rente, inclinação
de 8–12°, face lateral nem sombra que diga ON/OFF (Dora §5.1). Todos os
azuis parecem iguais estejam como estiverem; o branco do GLIDE/DECAY é
cinza de UI; o POWER preto some no painel e sobra um LED vermelho aceso
como ponto de mira. Rodas: **tiras verticais retas, cinzentas
(`#9D8D79`), de estria fina e regular de zíper/termômetro**, topo e base
cortados em quadrado dentro de um retângulo preto — não é o cilindro
branco-creme que some na fenda (§1.5/§6), não há curvatura, fenda com
profundidade nem ponto de referência legível. Os jacks de GLIDE/DECAY são
domos pretos de botão, sem furo nem aro. **Corrigir:** rocker com degrau
central e estado legível a 100% sem ler o "ON"; cores da Dora §5.2 (azul
pálido azulado, não cinza-esverdeado; laranja vivo sem neon; branco-creme);
roda creme, curva, estria rasa e irregular, afundando na fenda nas
extremidades; jacks com anel e furo.

### P0-5. Teclado clone de duas cores — Luzia/Vera
Brancas: 26 retângulos idênticos, chapados, sem lábio frontal, sem
variação tecla a tecla, vão de fio uniforme, frente reduzida a uma faixinha
horizontal no pé — papelão impresso. Cor fria `#E5D9CC` contra o creme
quente do mockup: a luz quente não chegou ao teclado. Pretas: blocos
idênticos sem afunilamento, sem chanfro, sem especular quente no topo, e
com a **frente em faixa marrom-clara `#624F39`** de ~14% do comprimento —
lê borracha de lápis de duas cores, não ébano. Largura 59–62% do passo
acima do teto da Dora. **Corrigir:** §1.4+§6 inteiros — lábio e sombra de
contato nas brancas, variação ±2% (5–8 teclas mais amareladas), pretas
49–56% do passo com laterais afinando, topo com fio de luz e frente quase
preta, sombra curta sobre as brancas vizinhas.

### P0-6. Plaqueta-cartão com texto colado — Ciro/Luzia
Retângulo preto chapado 1,64:1 (alvo ~2,1:1), sem bisel acetinado, sem
sombra projetada sobre a faixa, com filete claro na borda inferior que lê
borda de janela, parafusinhos decorativos e dois textos empilhados:
"Mr.M" branco estourado em fonte arredondada de UI e "Versão: 0.7.2"
embaixo, colado. No mockup a plaqueta é uma peça de metal preto sobre a
madeira; aqui é um cartão de visita colado — e ainda por cima invadido
pelas teclas (P0-2). **Corrigir:** plaqueta ~2,1:1 inteira sobre a faixa,
preto acetinado `#151517`–`#1C1C1E` com sombra curta, "Mr.M" em branco-creme
sem estourar; versão fora da plaqueta (barra de presets/rodapé discreto) ou
gravada miúda num canto — não como segunda linha de cartão.

### P0-7. Barra de presets e ausência de estúdio — Ciro/Luzia
A barra superior (Init/Salvar/Excluir/Exportar/Importar/PRESETS/Check for
Updates) é UI cinza de DAW, com botões arredondados e texto frio, cortando
a testeira e destruindo qualquer ilusão de objeto: é o primeiro lugar onde
o olho pousa e diz "screenshot". Somado ao instrumento a 98% da largura,
sem gradiente radial quente `#51443D`→`#2E2520`, sem vinheta, sem sombra de
contato sob o gabinete (Dora §8), não há estúdio anos 70 — há janela de
plugin. **Corrigir:** ou a barra sai da área do instrumento (overlay que
some, faixa mínima integrada à madeira escura), ou assume-se que ela é UI e
para de fingir foto — os dois ao mesmo tempo é o que reprova. Fundo com
respiro, gradiente e vinheta conforme §8.

### P0-8. Serigrafia fora do painel e miúda onde importa — Ciro
**"FILTER" está impresso em branco sobre a madeira da testeira**, acima da
borda do painel — erro de layout visível a 100%, imperdoável. Os títulos de
seção (CONTROLLERS…OUTPUT) estão espremidos contra a borda inferior do
painel, com as divisórias morrendo antes; em MODIFIERS, "FILTER MODULATION"
e "KEYBOARD CONTROL 1/2" colidem com os números 1/2 e com os rockers, e os
rótulos de ATTACK/DECAY/SUSTAIN + numerais viram massa cinzenta no
`-pequeno`. A serigrafia em si é fina e acinzentada demais contra o
branco-creme da Dora §3 (não peço o bold estourado do mockup — peço
legibilidade com a hierarquia título:rótulo:numeral ≈ 1:0,55:0,47).
Símbolos de waveform são fiapos. **Corrigir:** tudo dentro da placa, com
margem; FILTER dentro de MODIFIERS; respiro nos títulos; contraste
branco-creme 88–96%; conferir no `-pequeno`, não só no `-grande`.

---

## P1 — graves, corrigir no mesmo ciclo

1. **Madeira laminada/laranja (Luzia).** A mediana da faixa está perto do
   alvo, mas o desenho entrega: veio em faixas horizontais regulares e
   nuvens repetidas, mesmo padrão reescalado em testeira/faixa/lábio,
   cheeks sem veio nenhum, lábio quase sem grão e escuro demais em relação
   ao resto, sheen em banda artificial. Lê MDF folheado com verniz, não
   nogueira acetinada de veio reto e calmo (Dora §2). Direção do veio das
   cheeks errada/ausente; bordas a 90° sem chanfro que pegue luz.
2. **Luz inconsistente entre fundo e sprites (Luzia).** Quatro luzes
   convivem: madeira com sheen lateral, painel com vinheta retangular,
   knobs com luz central de estúdio de produto, teclas com luz frontal
   chapada e fria. Sombras: crescente sob knob, retângulo fino sob rocker,
   nenhuma sob plaqueta, quase nenhuma das pretas sobre as brancas, linha
   dura da testeira sobre o painel. Dora §8 pede uma key quente, sombras
   curtas/macias para baixo-direita e AO em toda junção — hoje cada sprite
   traz a própria sombra (ou nenhuma).
3. **Painel chapado com ruído (Luzia).** Cor no alvo, material não:
   textura de lixa uniforme visível a 300%, sem o gradiente suave de placa
   inclinada nem a casca de laranja fina de powder-coat (§3). Divisórias
   verticais em tom marrom-dourado destoam do branco-creme a ~55%.
4. **MODE MONO/POLY/UNISON como botões de UI (Ciro/Vera).** A adição é
   legítima (única do Gabriel), a execução não: pílulas de interface com
   texto miúdo, MONO laranja chapado, POLY/UNISON pretos sem estado legível,
   flutuando em CONTROLLERS. Ou viram rockers da família visual, ou somem
   para a barra — no meio do painel, destoam.
5. **Pequeno ilegível (Ciro).** No `-pequeno` (832×559), numerais, MODE,
   FILTER, KEYBOARD CONTROL e a barra de presets viram borrão; sobram
   silhueta, plaqueta e teclas. Plugin se usa pequeno: se a serigrafia não
   sobrevive, o desenho tem de simplificar (menos numeral, rótulo maior),
   não encolher.
6. **Hardware miúdo falso (Vera).** PHONES é uma rosca cinza chapada;
   OVERLOAD, um botão marrom com aro desenhado; parafusos da testeira e do
   painel esquerdo são pontinhos com brilho de sprite, sem fenda; LED do
   POWER com glow saturado (§5.2 pede lente escura, glow mínimo).

## P2 — acabamento (só depois dos P0/P1)

- Variação de desgaste quase zero: nenhum arco de uso nas tampas, nenhuma
  marquinha de canto na madeira, serigrafia 100% uniforme — novo demais
  para "anos 70" (Dora §2.3/§3/§4, intensidades baixas).
- Branco das teclas e dos rockers GLIDE/DECAY em temperaturas diferentes
  entre si; unificar sob a mesma luz quente.
- "OSCILLATOR-1 / FREQUENCY" sobre o espaço vazio está certo no conteúdo,
  mas o vazio lê buraco porque os vizinhos são grandes demais em relação
  ao painel encolhido (volta ao P0-1).
- Cheeks e lábio com cantos vivos de render; raios de 2–5 mm (§1.1)
  resolveriam o "inflado ao contrário": hoje é caixa, o mockup é almofada —
  o real fica no meio.

---

## O que já está no nível do mockup (não mexer, ou mexer pouco)

- **Clima de cor geral:** painel `#262019`–`#29231B` e madeira da faixa/
  testeira a poucos pontos do alvo da Dora; contraste madeira quente ×
  painel preto-quente é o do Exemplo 1, sem o marrom lavado nem o laranja
  neon das versões anteriores.
- **Conteúdo correto, sem copiar o erro:** nada de gibberish; OUTPUT
  vintage (MAIN OUTPUT/A-440 azuis, PHONES, sem RETRIGGER vermelho),
  OVERLOAD escuro, OSC-1 sem FREQUENCY, código laranja/azul/branco/preto
  no espírito certo. Isso está *acima* do mockup, como devia.
- **Layout e hierarquia:** colunas legíveis, FREQUENCY maior que seletor
  maior que contínuo, plaqueta à direita sobre a faixa (posição certa,
  execução errada), rodas+GLIDE/DECAY à esquerda, 26 brancas de passo
  regular, títulos de seção presentes.
- **Silhueta no pequeno:** a 832 px ainda se reconhece o instrumento e as
  zonas de controle — a base para corrigir existe; não é caso de recomeçar
  do zero, é caso de parar de colar sprite sobre fundo.

## Ordem de correção exigida para reteste

1. Otto/Ciro: geometria/projeção única (P0-1, P0-2) — teclado na cama,
   plaqueta na faixa, cheeks/testeira/lábio com profundidade.
2. Vera: knobs e rockers/rodas como peças com estado e material (P0-3,
   P0-4); Luzia: teclas e madeira (P0-5, P1-1) sob uma luz só (P1-2).
3. Ciro: serigrafia dentro da placa, FILTER no lugar, plaqueta 2,1:1 sem
   cartão de versão, barra de presets fora da ilusão ou assumida (P0-6,
   P0-7, P0-8) — e conferência obrigatória no `-pequeno`.

**Critério de aprovação no reteste (o meu, dobrado):** abrir no tamanho
normal e sentir o objeto no estúdio quente do Exemplo 1 por dez segundos
sem tropeçar em artefato; a 300%, tampa de alumínio sem ponta, rocker com
estado, roda creme na fenda, preta sem faixa marrom e sem invadir madeira,
nenhum texto fora da placa. Enquanto qualquer P0 acima estiver de pé,
meu voto continua **REPROVADO** — sem desconto por esforço, que foi grande,
nem por cor, que chegou perto.

---

# CICLO 2 — reavaliação (Severa, +100%, independente)

Data: 27/12/2026. Não li o Heitor ciclo 2. Material: novos
`painel-v0.7.2-3d.png` (1280×860), `-grande` (2048×1376), `-pequeno`
(832×559), `-knobs-teclado` (992×1224), `-plaqueta` (512×416), closes meus
a 200–300% do `-grande` (MODIFIERS/OUTPUT, MIXER, rodas/GLIDE-DECAY,
teclado direito, canto superior) e medições PIL abaixo. Régua: Dora,
sem cobrar os erros de IA do Exemplo 1. Julguei, não corrigi, sem push.

## VEREDITO CICLO 2: REPROVADO

Houve progresso real e nomeável: **as pretas saíram de cima da madeira e
da plaqueta (P0-2 resolvido), o "FILTER" saiu da testeira (o erro mais
gritante do P0-8 resolvido), a plaqueta chegou a ~2,1:1, o azul virou
azul, a faixa marrom da frente das pretas sumiu e o teclado esquentou.**
Mas o teste continua o mesmo: abrir no tamanho normal e sentir o estúdio
anos 70 do Exemplo 1 por dez segundos sem tropeçar. Tropeça-se em menos
de cinco: **tampas de knob em cone perolado com ponta, idênticas; rockers
que continuam barrinhas com sulco ao longo do comprimento, sem estado;
rodas-zíper retas; pretas estreitas demais com ponta em pá; plaqueta-
cartão "Versão: 0.7.2"; barra de presets de UI sobre um fundo escuro
chapado que não é o estúdio do mockup.** É uma montagem melhor que a do
ciclo 1 — ainda é montagem. Com critério dobrado, reprova; os P0 abaixo
reprovariam também com critério simples.

## Medições do ciclo 2 (`-grande`, medianas PIL)

| Superfície | Ciclo 2 | Alvo Dora/mockup | Leitura |
|---|---|---|---|
| Faixa de madeira | `#66391D` | ~`#6F381B` | perto, levemente escura |
| Testeira (face) | `#5F3416` | `#683216` | perto; forma reprovada (P0-1) |
| Lábio frontal | `#211005` | ~`#421E0C` | **escuro demais**: faixa preta, não madeira em sombra |
| Painel livre | ~`#2B221A` | ~`#241D19` | perto |
| Branca (topo/frente) | `#EBD9C8` / `#EEDBCB` | `#F0D9BC`–`#F9E7CF` | esquentou; ainda levemente cinzenta/rosada |
| Preta (topo/ponta) | `#100B07` / `#23190F` | quase preta c/ especular quente | faixa marrom sumiu; **sem especular**, topo morto |
| Rocker azul | `#72878D` | ~`#7E9CA8` | azul enfim; escuro/cinzento |
| Rocker laranja | `#C35E1F` | ~`#C5692E` | **no alvo** |
| Rocker GLIDE/DECAY | `#BFB3A3` | branco-creme sob luz quente | cinza-bege de UI |
| Roda (centro da face) | `#D0C2B2`→`#BAAA96` | creme `#E9E6DC` sob luz quente | cinza-bege sujo |
| Fundo lateral | `#322418` esq. / `#16110C` dir. | `#51443D`→`#2E2520` radial | **não há estúdio**: fundo escuro assimétrico, sem centro claro |
| Barra de presets | `#2B1F15`, ~52 px = 3,8% da altura | não existe no mockup | cor integrada à madeira; forma continua UI |

Proporções (instrumento sem barra/fundo): testeira **11,6%** · painel
**36,3%** · faixa **14,0%** · teclado **31,4%** · lábio/base **6,7%**.
Dora: 7,7 · 39,7 · 17,4 · 32,3 · 2,9 (±2 pp). Só o teclado entrou na
faixa; testeira e lábio seguem inchados, painel e faixa comprimidos —
a leitura continua frontal e achatada. Instrumento ~94% da largura:
o respiro lateral apareceu, mas é fresta escura, não fundo de estúdio.

Teclado medido: passo das brancas **62 px** regular; pretas com
**26–29 px = 42–44% do passo** — no ciclo 1 eram gordas (59–62%), agora
**estreitas demais** (Dora: 49–56%). Corrigiram passando do ponto.
Rockers ~95–105 × ~30–33 px, razão **~3,1:1** (Dora: 2,1–2,3:1) — a
barrinha continua barrinha. Plaqueta ~293×140 px = **2,09:1** — razão
corrigida. Face da roda ~20 px em painel esquerdo de ~215 px (~9%):
largura certa, forma errada, como no ciclo 1.

## Os 8 P0 do ciclo 1, um a um

### P0-1. Cinco faixas frontais — PARCIAL, continua P0 (Otto/Luzia)
Melhorou: há respiro lateral, topo da testeira e da faixa pegam luz,
cheeks têm algum degrau, sombra sob a faixa. Não resolveu: as alturas
medidas acima seguem fora da Dora, a testeira é uma **laje com uma linha
de aresta no meio da face e um parafusinho-ponto**, o lábio é uma faixa
quase preta (`#211005`) alta demais, e não se lê painel a 34° nem câmera
a 32–38° — painel, faixa e teclado continuam três retângulos frontais
paralelos com controles colados. **Correção:** a mesma do ciclo 1 —
projeção única da Dora §1+§8; testeira 7,7% e lábio 2,9% não são
detalhe, são o que faz o objeto parecer inclinado em vez de empilhado.

### P0-2. Pretas sobre madeira/plaqueta — RESOLVIDO (Otto/Ciro)
O topo das pretas agora termina na faixa escura de feltro/sombra abaixo
da madeira, a plaqueta está inteira sobre a faixa sem tecla na frente, e
há sombra curta das pretas sobre as brancas (só à direita, triangular
demais — ver P0-5). Este P0 caiu. Não mexer na posição; mexer na forma
da tecla (P0-5).

### P0-3. Tampa de knob cônica perolada — NÃO RESOLVIDO, continua P0 (Vera)
A 300% é a mesma peça do ciclo 1: **cone com ápice pontudo no centro**,
gradiente radial branco→cinza, idêntica em todos os knobs, sem cone de
luz em quadrante, sem variação entre knobs. Pior: o ponteiro do seletor
virou um **pirulito branco** — haste grossa saindo do centro da tampa,
não o braço triangular fino da tampa à borda da saia (Dora §4). A saia
continua rosca preta peluda sem flautas legíveis. É o artefato mais
visível do painel: 20+ pérolas clonadas. **Correção:** tampa quase plana
(domo 0,5–1 mm), reflexo em quadrante variando ±15°/±10% por knob,
ponteiro triangular fino, flautas rasas na saia, sombra de contato +
projetada. Sem isso, nenhum outro acerto salva o close.

### P0-4. Rockers sem estado e rodas-zíper — NÃO RESOLVIDO, continua P0 (Vera)
Cor melhorou (azul `#72878D`, laranja no alvo), forma não: rocker segue
**barrinha ~3,1:1 com sulco ao longo do comprimento** — o eixo de
balanço desenhado errado, sem emenda central, sem metade saliente ×
rente, sem inclinação que diga ON/OFF. O WHITE/PINK vertical virou uma
**borracha azul** cilíndrica; o POWER, uma barrinha cinza sulcada com LED
vermelho-ponto; GLIDE/DECAY, barrinhas cinza-bege (`#BFB3A3`). Rodas:
**zíper reto cinza-bege de estria fina regular, topo e base cortados em
quadrado**, fenda trapezoidal que não afunda nas extremidades — não é o
cilindro creme que some na fenda (Dora §1.5/§6). Artefato novo: o rocker
DECAY **invade o topo da fenda da roda MOD**, e os jacks de GLIDE/DECAY
viraram **domos ovais pretos de alto-falante**, grandes demais, sem aro
metálico. **Correção:** rocker 2,1–2,3:1 com degrau central e estado
legível a 100% sem ler o "ON"; roda creme curva afundando na fenda,
estria rasa irregular; jacks com anel e furo no tamanho da Dora §1.5.

### P0-5. Teclado clone — PARCIAL, continua P0 (Luzia/Vera)
Corrigiu: cor quente (`#EBD9C8`), frente marrom das pretas sumiu, há
lábio frontal nas brancas e sombra das pretas. Não corrigiu a forma — e
criou artefato novo: as pretas, agora **estreitas demais (42–44% do
passo)**, terminam numa **ponta em pá/espátula alargada e pontuda** que
nenhuma tecla real tem; o topo é preto morto sem fio de luz nem
especular quente, sem afunilamento nem chanfro. As brancas seguem 26
retângulos idênticos sem variação tecla a tecla, com o **vão preto
atravessando a frente** como linha desenhada e frentes chapadas iguais.
**Correção:** pretas 49–56% do passo com laterais afinando, frente
chanfrada sem pá, fio de luz no topo; brancas com variação ±2% e vão que
morre no lábio, não que o risca.

### P0-6. Plaqueta-cartão — PARCIAL, continua P0 (Ciro/Luzia)
Corrigiu: razão 2,09:1, inteira sobre a faixa, sem tecla invadindo.
Não corrigiu o essencial: continua **cartão de visita** — "Mr.M" branco
estourado em fonte arredondada de UI com **"Versão: 0.7.2" como segunda
linha**, parafusinhos decorativos e, artefato novo, uma **sombra
retangular dura deslocada** para a direita/baixo que lê segunda placa
atrás da primeira, não sombra projetada sobre madeira. No mockup é peça
de metal preto acetinado; aqui é crachá. **Correção:** versão fora da
plaqueta (barra/rodapé), "Mr.M" branco-creme sem estourar, sombra curta
macia, bisel acetinado — ou assume-se crachá e para de fingir peça.

### P0-7. Barra de presets e ausência de estúdio — PARCIAL, continua P0 (Ciro/Luzia)
A barra escureceu para o tom da madeira (`#2B1F15`) e o instrumento
ganhou respiro lateral (~94%). Continua reprovando: a barra é **UI de
DAW** (caixas arredondadas Init/Salvar/Excluir/Exportar/Importar/
PRESETS/Verificar atualizações, com veio de madeira vazando atrás dos
campos) cortando o topo do objeto, e o fundo é **escuro chapado e
assimétrico** (`#322418`/`#16110C`, faixa preta embaixo) — nada do
gradiente radial quente `#51443D`→`#2E2520`, da vinheta e da sombra de
contato da Dora §8. Não é o estúdio anos 70 do Exemplo 1; é janela de
plugin com moldura marrom. **Correção:** barra fora da área do
instrumento (overlay que some ou faixa mínima sem caixas de UI) e fundo
de estúdio de verdade — ou assumir UI e desistir da foto, não os dois.

### P0-8. Serigrafia fora do painel — ERRO PRINCIPAL RESOLVIDO, resto continua P0 (Ciro)
"FILTER" saiu da madeira e os títulos de seção ganharam margem — o erro
imperdoável caiu. O que sobra ainda tropeça a 100%: em MODIFIERS, o
numeral **"200" colide com "KEYBOARD CONTROL"/"ON"**, "M-SEC./SEC."
espremidos contra a divisória, **"FILTER EMPHASIS" em negrito maior que
os vizinhos** quebrando a hierarquia, numerais 1/2 soltos à esquerda dos
rockers, divisórias em tom marrom-dourado destoando do branco-creme. No
`-pequeno`, numerais, MODE, FILTER MODULATION, KEYBOARD CONTROL e a
barra viram borrão — sobram silhueta, plaqueta e teclas. **Correção:**
hierarquia título:rótulo:numeral ≈ 1:0,55:0,47 uniforme, sem colisão em
MODIFIERS, conferência obrigatória no `-pequeno` com simplificação (não
só encolhimento) do que não sobrevive.

## Artefatos novos do ciclo 2 (não estavam no ciclo 1)

1. **Ponta em pá das pretas** (Vera/Luzia) — alargamento pontudo na
   frente de todas as 18; é o primeiro artefato que o olho pega no
   teclado agora que a invasão da madeira caiu.
2. **Ponteiro-pirulito do seletor** (Vera) — haste branca grossa do
   centro da tampa; no mockup/Dora é braço triangular fino.
3. **DECAY sobre a fenda da roda MOD + jacks-domos ovais** (Vera/Otto) —
   colisão de layout no painel esquerdo.
4. **Sombra-placa da plaqueta** (Luzia) — retângulo duro deslocado,
   lê segunda chapa.
5. **WHITE/PINK borracha e POWER barrinha cinza sulcada** (Vera) —
   verticais sem família visual com os horizontais.
6. **"FILTER EMPHASIS" negrito** (Ciro) — único rótulo fora da
   hierarquia; e veio de madeira vazando atrás dos campos da barra.

## P1 restantes

1. **Madeira** (Luzia): veio em nuvens/faixas regulares repetidas entre
   testeira/faixa/lábio, cheeks sem veio, lábio escuro demais
   (`#211005`), aresta dura no meio da testeira. Lê folheado envernizado,
   não nogueira acetinada de veio reto (Dora §2).
2. **Uma luz só** (Luzia): madeira com sheen lateral, knobs com luz
   central de produto, teclas com luz frontal, fundo sem luz nenhuma.
   Sombras inconsistentes (crescente sob knob, retângulo sob rocker,
   placa sob plaqueta, triângulo à direita das pretas).
3. **MODE MONO/POLY/UNISON** (Ciro/Vera): pílulas de UI com texto miúdo
   flutuando em CONTROLLERS; a adição é legítima, a execução destoa.
4. **Pequeno ilegível** (Ciro): ver P0-8; plugin se usa pequeno.
5. **Hardware miúdo** (Vera): PHONES é rosca cinza chapada, OVERLOAD
   botão marrom com aro desenhado, parafusos-pontos sem fenda, LED do
   POWER ponto vermelho saturado.

## P2 restantes

- Desgaste quase zero: sem arco de uso nas tampas, sem marquinha de
  canto, serigrafia uniforme — novo demais para "anos 70".
- Temperaturas de branco desencontradas: brancas `#EBD9C8`, GLIDE/DECAY
  `#BFB3A3`, rodas `#BAAA96` — três brancos, três luzes.
- Cantos vivos de render nas cheeks/lábio; raios de 2–5 mm (Dora §1.1).

## O que melhorou e não deve regredir

P0-2 resolvido (pretas na cama, plaqueta livre); "FILTER" dentro do
painel; plaqueta 2,09:1 sobre a faixa; azul dos rockers azul e laranja
no alvo (`#C35E1F`); teclado quente sem faixa marrom; barra no tom da
madeira; respiro lateral ~94%; conteúdo correto sem copiar erro de IA
(OUTPUT vintage, OVERLOAD escuro, OSC-1 sem FREQUENCY). A distância para
o Exemplo 1 diminuiu — de colagem gritante para montagem bem-acabada.
Ainda não é objeto em estúdio.

## Ordem exigida para o ciclo 3

1. Vera: tampas sem ponta e sem clone, ponteiro triangular (P0-3);
   rockers com estado e rodas creme na fenda (P0-4). É onde o close
   morre hoje.
2. Luzia/Vera: pretas 49–56% sem pá, brancas com variação (P0-5);
   Otto/Luzia: proporções da Dora §1 (P0-1).
3. Ciro/Luzia: plaqueta sem cartão de versão (P0-6), barra fora da
   ilusão + fundo de estúdio §8 (P0-7), MODIFIERS sem colisão e
   `-pequeno` legível (P0-8).

**Critério de aprovação (inalterado, dobrado):** dez segundos no tamanho
normal sentindo o objeto no estúdio quente do Exemplo 1 sem tropeçar;
a 300%, tampa de alumínio sem ponta, rocker com estado, roda creme na
fenda, preta sem pá e na largura certa, nenhum cartão de versão, nenhum
texto colidindo. Enquanto P0-1, P0-3, P0-4, P0-5, P0-6, P0-7 ou o resto
do P0-8 estiver de pé, meu voto continua **REPROVADO**.

---

# CICLO 3 — reavaliação (Severa, +100%, independente)

Data: 27/12/2026. Não li o Heitor ciclo 3. Material: novos
`painel-v0.7.2-3d.png` (1280×860), `-grande` (2048×1376), `-pequeno`
(832×559), `-knobs-teclado` (992×1224), `-plaqueta` (512×416) e o close
novo `-switches` (1600×1237), closes meus a 200–300% do `-grande`
(CONTROLLERS/OSCILLATOR BANK, rodas/GLIDE-DECAY, teclado direito) e
medições PIL abaixo. Régua: Dora contra o mockup Exemplo 1, sem cobrar
os erros de IA dele (§9). Cobrança específica do Gabriel neste ciclo:
**switches e botões parecidos com o ideal**. Julguei, não corrigi, sem
push.

## VEREDITO CICLO 3: REPROVADO — mas agora é ajuste fino, não reconstrução

O ciclo 3 resolveu a arquitetura do problema: proporções dentro da
Dora, pretas na largura certa e sem pá, rockers balançando no eixo
certo com estado legível, ponteiro do seletor fino, fundo de estúdio
simétrico, MODIFIERS sem colisão. No tamanho normal, a silhueta e o
clima são os do Exemplo 1 por vários segundos.

Reprova exatamente onde o Gabriel apontou. A 200–300% — e, nos
switches, já a 100% — **os rockers são lâminas dobradas de duas cores,
não as palhetas grossas e salientes do mockup; as tampas dos knobs são
domos perolados lisos sobre rosca preta, não alumínio torneado; e as
rodas são lagartas brancas estriadas dentro de moldura, não cilindros
creme sumindo na fenda.** Some-se a plaqueta que continua cartão com
"Versão: 0.7.2" e a barra de presets de UI no topo. Com critério
dobrado, não aprovo. Com um ciclo 4 curto e cirúrgico nos P0 abaixo —
sem tocar em geometria, layout nem hit-tests — aprova.

## Medições do ciclo 3 (`-grande`, medianas PIL minhas)

| Superfície | Ciclo 3 | Alvo Dora/mockup | Leitura |
|---|---|---|---|
| Faixa de madeira | `#6E3C1C` | ~`#6F381B` | **no alvo**; veio ainda ondulado (P1) |
| Testeira (face) | `#68330F` | `#683216` | **no alvo**, e enxutou |
| Lábio frontal | `#281305` | ~`#421E0C` | escuro demais: faixa quase preta |
| Painel livre | `#2C231B` | ~`#241D19` | perto, levemente marrom |
| Branca (topo) | `#ECD9C8` | `#F0D9BC`–`#F9E7CF` | creme quente, perto |
| Preta (topo/frente) | `#140F0A` / `#2F2012` | quase preta c/ especular quente | topo morto, frente marrom (P1) |
| Rocker azul (metades) | `#404842` × `#8D9F9C` | ~`#7E9CA8`, uma peça só | **duas cores**: metade funda perde o azul, vira cinza-esverdeado |
| Rocker laranja (saliente) | `#BE511A` | ~`#C5692E` | perto; metade funda escura demais |
| GLIDE/DECAY | cinza `#A69C8E` (caixa mista) | branco-creme sob luz quente | cinza de UI, não creme |
| Roda (centro da face) | `#9D886E`–`#B2A08A` por linha | creme `#E9E6DC` sob luz quente | bege sujo nas bordas, estria forte |
| Plaqueta | `#1E1913` | `#151517`–`#1C1C1E` | cor/sombra ok; cartão persiste |
| Fundo lateral esq./dir. | `#362A20` / `#32281F` | `#51443D`→`#2E2520` radial | simétrico enfim; centro claro atrás do instrumento, bordas ok |
| Barra de presets | `#2D2116` | não existe no mockup | cor integrada; forma continua UI |

Proporções e peças medidas: passo das brancas **62 px** regular;
pretas **31–33 px = 50–53% do passo** (Dora 49–56% — **dentro**, sem
pá, frente reta). Rocker azul do MIXER: corpo ~65×27 px, razão
**~2,4:1** (Dora 2,1–2,3:1 — perto; a barrinha 3,1:1 morreu). Face da
roda ~20 px em painel esquerdo de ~215 px (~9%, Dora ok) — largura
certa, forma errada, como sempre. Proporções verticais conferem com o
relato Otto/Luzia (testeira 8,1 · painel 39,2 · faixa 15,6 · teclado
29,2 · lábio 3,8 contra Dora 7,7 · 39,7 · 17,4 · 32,3 · 2,9): só o
teclado segue ~3 pp curto, limite do contrato de grid — aceito.

## Os P0 do ciclo 2, um a um

### P0-1. Cinco faixas frontais — RESOLVIDO o bastante, rebaixado a P1 (Otto/Luzia)
Testeira enxuta com topo que pega luz, cheeks com degrau, respiro de
estúdio, proporções na faixa da Dora. Continua mais frontal que o
mockup (contrato de grid reto, assumido pelo Ciro) e o lábio é faixa
quase preta (`#281305`). Não reprova mais sozinho; entra no P1 de
acabamento. Não mexer em geometria no ciclo 4.

### P0-2. Pretas sobre madeira/plaqueta — RESOLVIDO, não regrediu (Otto/Ciro)
Topo das pretas termina no feltro fino abaixo da faixa, plaqueta livre
sobre a madeira, sombra curta sobre as brancas. Fechado.

### P0-3. Tampa de knob — PARCIAL, continua P0 (Vera) ★ cobrança do Gabriel
Resolveu: **sem ápice pontudo, sem pirulito** — ponteiro do seletor é
braço fino escuro da tampa à borda, ponto do contínuo legível, variantes
A/B quebram o clone entre vizinhos, flautas aparecem na base da saia.
Não resolveu o material: a 300% a tampa é um **domo liso perolado**
com gradiente radial suave e centro claro — bola de bilhar prateada,
não alumínio escovado com cone de luz em quadrante (um lado claro, o
oposto cinza médio, Dora §4). O escovado radial não se lê; a saia é um
**donut preto grosso e fosco** que domina o knob contínuo e engole a
tampa do seletor, que vira bolinha prateada no meio de rosca. No
mockup, o knob é corpo preto acetinado com tampa de alumínio de
reflexo direcional; aqui é pérola sobre pneu. **Correção exata (ciclo
4, Vera):** achatar o domo (quase plano, 0,5–1 mm), reflexo em
quadrante de verdade — quadrante sup-esquerdo claro, inf-direito cinza
médio, transição em cunha a partir do centro, variando ±15°/±10% entre
A/B; anéis concêntricos finíssimos visíveis a 300% sem virar alvo;
saia mais estreita e acetinada (não fosca peluda), flautas rasas
legíveis na silhueta; tampa do seletor 38–42% do Ø com leitura de
disco, não de bola. Manter ponteiro, ponto e A/B.

### P0-4. Rockers e rodas — PARCIAL, continua P0, é o principal (Vera) ★ cobrança do Gabriel
Resolveu o eixo e o estado: emenda transversal central, metade
saliente × funda, ON à direita junto ao "ON", WHITE superior/PINK
inferior, POWER superior, MODE ativo laranja — legível a 100% sem ler
rótulo, razão ~2,4:1. Isso era o erro estrutural e caiu.

Não resolveu a peça. Contra o mockup, onde o rocker é **palheta grossa
que salta do painel** (face superior clara, parede frontal/lateral
visível, sombra projetada embaixo, as duas metades da mesma cor de
plástico com ΔL moderado), o ciclo 3 entrega **lâmina fina dobrada ao
meio, rente ao painel, sem parede lateral nem sombra de saliência, e
com as metades em cores diferentes**: azul `#404842` × `#8D9F9C` lê
dois materiais colados, não um plástico inclinado; o laranja funda
escurece para marrom; GLIDE/DECAY são **lajes cinzentas grandes**
(`#A69C8E`) que invadem a borda do painel esquerdo e destoam de todos
os outros; MODE continua pílula de UI com texto impresso na peça.
Estado por troca de cor é truque de sprite; estado por geometria é o
que o Gabriel pediu ao dizer "parecidos com o ideal".

Rodas: idem — face na largura certa, mas **lagarta branca de estrias
fortes e regulares centrada numa fenda larga com moldura/trilhos
proeminentes e vazios pretos dos lados**. No mockup/Dora a roda creme
preenche a fenda, curva e some nas extremidades. Jacks GLIDE/DECAY
viraram **olhos ovais pretos** grandes, sem aro metálico legível.
DECAY saiu de cima da fenda (resolvido), mas o ON dele e do GLIDE
ficou à esquerda, longe da metade saliente — troca assumida pelo Ciro,
registrada como P1.

**Correção exata (ciclo 4, Vera; integração Ciro sem mudar bounds/
frames/hit):** rocker com volume — saliência legível, parede
frontal/lateral de ~25–30% da altura da peça, sombra projetada curta
embaixo, cantos raio 1–1,5 mm; **mesma cor nas duas metades**, estado
só por ΔL de 25–35 e pela geometria (azul ~`#6E8B96` funda /
`#93AEB5` saliente; laranja ~`#A84A16` / `#D96A28`; branco-creme de
verdade, não cinza; preto POWER com saliente legível); GLIDE/DECAY no
mesmo tamanho de família dos demais, sem invadir a borda; roda
preenchendo 65–75% da largura da fenda, estria com metade do contraste
atual e irregular, extremidades afundando sem moldura-trilho; jacks
menores com aro metálico e furo. Conferir nos dois frames de cada
rocker e no `-switches` regenerado.

### P0-5. Teclado clone — RESOLVIDO na forma, rebaixado a P1 (Luzia/Vera)
Pretas 50–53% do passo, sem pá, sem faixa marrom larga, comprimento
certo; brancas creme quentes com lábio e vão que não risca a frente.
Resta acabamento: topo da preta preto morto (`#140F0A`, sem fio de luz
nem especular quente), frente marrom (`#2F2012`), brancas ainda
idênticas demais a 300% (variação tecla a tecla não se lê). P1.

### P0-6. Plaqueta-cartão — PARCIAL, continua P0 menor (Ciro/Luzia)
Resolveu: sombra-placa dura sumiu (sombra real curta), "Mr.M" em
branco-creme sem estourar, razão ~2,1:1 sobre a faixa. Não resolveu:
**"Versão: 0.7.2" continua segunda linha de cartão de visita** — é a
única peça do instrumento que anuncia software. Correção trivial e
exata (Ciro): versão fora da plaqueta (barra de presets ou rodapé
discreto), plaqueta só com "Mr.M". Não precisa de ciclo de render.

### P0-7. Barra de presets e estúdio — PARCIAL, rebaixado a P1 grave (Ciro/Luzia)
Estúdio resolvido: gradiente radial quente simétrico, respiro,
vinheta — o fundo não é mais fresta nem faixa preta assimétrica. A
barra continua UI de DAW cortando o topo do objeto (caixas Init/
Salvar/Excluir/Exportar/Importar/PRESETS/Verificar atualizações),
embora no tom do fundo e sem veio vazando. Não reprova sozinha porque
preset é função real do plugin e o Gabriel não a cobrou; mas é o teto
da ilusão. Ciclo 4 (Ciro, se couber): faixa mais baixa/discreta ou
overlay que some — sem quebrar hit-test da barra (Tito confere).

### P0-8. Serigrafia — RESOLVIDO o principal, resto P1 (Ciro)
"FILTER" dentro da placa e na hierarquia, colisão "200" × KEYBOARD
CONTROL resolvida, EMPHASIS sem negrito destoante, títulos com margem.
Resta: numerais e rótulos miúdos viram borrão no `-pequeno` (832 px) —
títulos, FILTER, MODE e plaqueta sobrevivem; divisórias ainda em tom
marrom-dourado contra o branco-creme; ON de GLIDE/DECAY à esquerda.
P1, com simplificação no pequeno se houver fôlego — não é o gargalo.

## Artefatos novos / regressões do ciclo 3

1. **Rocker bicolor** (Vera) — metade funda perde a cor (azul vira
   cinza-esverdeado `#404842`); estado lê, material não.
2. **GLIDE/DECAY lajes cinzentas** (Vera/Ciro) — maiores e mais cinzas
   que qualquer outro rocker, encostando na borda do painel esquerdo.
3. **Moldura-trilho das fendas** (Otto/Vera) — bezel proeminente +
   vazios laterais fazem a roda parecer lagarta em vitrine.
4. **Jacks-olhos** (Otto) — ovais pretos grandes sem aro metálico.
5. Nenhuma regressão de layout/hit relatada: Ciro/Tito mantêm
   `editor_test` 106 ok e `engine_test` 152 ok, frames e bounds
   inalterados — o ciclo 4 pode ser só sprite/acabamento.

## P1 restantes (ciclo 4, depois dos P0)

1. **Knobs: saia-donut e tampa-bola do seletor** — parte do P0-3;
   se a tampa achatar e ganhar quadrante, o resto é P1.
2. **Madeira** (Luzia): faixa no alvo de cor, mas veio em ondas
   horizontais regulares e repetidas lê folheado; lábio `#281305`
   escuro demais; cheeks com degrau mas veio fraco. Veio reto calmo,
   lábio um passo mais claro.
3. **Pretas sem especular / frente marrom; brancas clone a 300%**
   (Luzia): fio de luz no topo, frente quase preta, variação ±2%
   visível.
4. **Barra de presets** (Ciro): ver P0-7 rebaixado.
5. **Pequeno** (Ciro): numerais ilegíveis a 832 px; simplificar
   escala ou aceitar como limite físico — decidir, não encolher mais.
6. **Hardware miúdo** (Vera): PHONES rosca cinza, OVERLOAD botão
   marrom, LED do POWER ponto vermelho saturado, parafusos-pontos.
7. **MODE com texto na peça** (Ciro/Vera): a adição é do Gabriel; se
   os rockers ganharem volume, MODE entra na família e o texto pode
   ficar — hoje destoa porque a peça é pílula.

## P2 restantes

- Desgaste quase zero (arcos nas tampas, marquinhas de canto) —
  novo demais para anos 70; intensidades baixas da Dora.
- Grão residual dos sprites sem denoiser a 80 samples, visível no
  close 4× (lacuna honesta da Vera); 128 samples se o close cobrar.
- Clone residual A/B em ângulos iguais; roda sem ponto de referência.
- Temperaturas de branco: brancas `#ECD9C8` × GLIDE/DECAY cinza ×
  rodas bege — unificar sob a mesma luz quente (parte do P0-4).

## O que está no nível e não deve regredir

Proporções Dora; pretas 50–53% sem pá e na cama; plaqueta 2,1:1 com
sombra real; fundo radial simétrico; azul/laranja na família certa;
eixo e estado dos rockers; ponteiro fino do seletor; A/B anti-clone;
MODIFIERS sem colisão; conteúdo correto sem copiar erro de IA;
106/152 testes verdes com hit-tests intactos.

## Ordem exigida para o ciclo 4 (ajuste fino)

1. **Vera:** rockers com volume e uma cor só + rodas na fenda +
   jacks (P0-4); tampas achatadas com quadrante e saia acetinada
   (P0-3). É a cobrança do Gabriel — switches e botões.
2. **Ciro:** versão fora da plaqueta (P0-6); regenerar os 6 PNGs
   incluindo `-switches` nos dois estados; barra mais discreta se
   couber sem quebrar hit.
3. **Luzia/Otto (só se não custar render longo):** especular das
   pretas, lábio mais claro, veio mais calmo.
4. **Tito:** revalidar estados/hit nos 3 tamanhos (nada de bound novo).

**Critério de aprovação no reteste (inalterado, dobrado):** dez
segundos no tamanho normal sentindo o objeto no estúdio quente do
Exemplo 1 sem tropeçar; a 300%, rocker-palheta de uma cor com estado
por geometria, tampa de alumínio com quadrante sem domo perolado,
roda creme preenchendo a fenda, plaqueta sem linha de versão.
Enquanto P0-3, P0-4 ou P0-6 estiverem de pé, meu voto continua
**REPROVADO** — agora por pouco, e por peças nomeadas, não pelo todo.

---

# CICLO 4 — reavaliação (Severa, +100%, independente)

Data: 27/12/2026. Não li Heitor ciclo 4. Material: `painel-v0.7.2-3d.png`
(1280×860), `-grande` (2048×1376), `-pequeno` (832×559),
`-knobs-teclado` (992×1224), `-knobs` (928×992), `-plaqueta` (512×416),
`-switches` (1568×1129), crops meus a 200% do `-grande` (MIXER/MODIFIERS,
CONTROLLERS/MODE, rodas/GLIDE-DECAY, OUTPUT/POWER) e medições PIL abaixo.
Comparado ao mockup Exemplo 1 (`…caa67b4a….webp`, sem cobrar erros de IA)
e às fotos `image-86e6b306.png` (frontal limpa) e `image-fc2a4c7f.png`
(vintage). Critérios do Gabriel neste ciclo: **knobs com relevo das
fotos; switches com sombra ON/OFF inequívoca; luz cinematográfica; MODE
aceso/apagado sem relevo**. A **versão na plaqueta é pedido expresso do
Gabriel** — não reprovo por ela existir; julgo só integração/gravação.
Julguei, não corrigi, sem push.

## VEREDITO CICLO 4: REPROVADO — por dois P0 nomeados, não pelo todo

Luz cinematográfica: **passa**. MODE sem relevo: **passa**. Plaqueta com
versão integrada: **passa** (P1 de gravação). O que ainda reprova, com
critério dobrado e também com critério simples nos dois itens: **(1) o
knob seletor continua cone perolado com ápice e a saia do contínuo virou
flor de glacê ondulada — relevo que não existe nas fotos; (2) a sombra
dos rockers não codifica ON/OFF de forma inequívoca — a orientação segue
a cor da peça, não o estado, e o close `-switches` não mostra o mesmo
rocker nos dois estados.** Todo o resto é P1/P2. Corrigidos esses dois,
aprovo sem novo ciclo de geometria.

## Medições do ciclo 4 (medianas PIL minhas)

| Superfície | Ciclo 4 | Leitura |
|---|---|---|
| Faixa de madeira | `#6B3919` | no alvo da Dora (~`#6F381B`) |
| Testeira (face) | `#6E3A17` | no alvo |
| Lábio frontal | `#371A05` | clareou (ciclo 3: `#281305`); ainda escuro |
| Painel livre | `#292018` | perto do alvo |
| Branca (topo) | `#EAD9CB` | creme quente, perto do mockup |
| Preta (topo) | `#1C160F` | sem especular quente (P1) |
| Pretas: largura/passo | 32 px / ~61,5 px = **52%** | dentro da Dora (49–56%), sem pá |
| Rocker azul (esq.×dir.) | `#65797A` lum 117 × `#829A9B` lum 149 | mesma família, ΔL 32 — geometria lê |
| Rocker laranja (esq.×dir.) | `#CA6038` lum 116 × `#A7461E` lum 88 | mesma família, ΔL 28 — metade alta é a **esquerda** |
| GLIDE (esq.×dir.) | `#DFD3C5` lum 213 × `#B4A28C` lum 164 | creme de verdade enfim, ΔL 49 |
| MODE MONO aceso × POLY apagado | `#DA744A` lum 135 × `#261F1A` lum 32 | inequívoco, sem relevo — **passa** |
| Tampa FREQUENCY (sup-esq.×inf-dir.) | lum 152 × 35, centro 121 | quadrante existe; centro ainda claro demais |
| Tampa seletor (centro × entorno) | lum 118 × 33–50 | **ponto de ápice**: cone, não disco |
| Plaqueta (fundo) | `#18130D` | preto acetinado no alvo |
| Fundo esq.×dir. | `#332419` × `#2B1F16` | simétrico, vinheta quente |
| Barra de presets | `#291D14` | integrada na cor; forma segue UI (P1) |

## P0 do ciclo 3, um a um

### P0-3. Tampa de knob — PARCIAL, continua P0 (Vera) ★ critério do Gabriel
Melhorou de verdade no contínuo/FREQUENCY: tampa achatou, quadrante
sup-esquerdo claro × inf-direito cinza (lum 152×35), anéis concêntricos
finos visíveis no `-knobs`, ponto indicador legível. Não resolveu:
**(a) o seletor RANGE/WAVEFORM continua cone com ápice** — centro lum
118 contra entorno 33–50, domo pontudo prateado sobre cunha triangular
preta grande demais; nas fotos a tampa do seletor é disco pequeno
(35–40% do Ø) quase plano dentro de saia cônica quase lisa, ponteiro
triangular fino por cima — aqui lê chapéu de bruxa com pérola no topo.
**(b) a saia do contínuo/FREQUENCY ondula fundo demais**: festões
regulares com fio claro em cada onda, silhueta de flor/engrenagem; nas
fotos a flauta é rasa (amplitude ~2–3% do raio), silhueta quase
circular, preto acetinado sem fio cinza desenhando cada festão.
**(c)** centro da tampa grande ainda é mancha clara de domo (lum 121),
não o ápice discreto do cone de luz do alumínio escovado.
**Correção exata:** seletor com tampa-disco plana 38–42% do Ø, sem ponto
de ápice, cunha do ponteiro fina e rente; saia contínua com flauta rasa
e sem fio claro por festão; manter quadrante, anéis e A/B atuais.

### P0-4. Rockers e rodas — PARCIAL, continua P0, é o principal (Vera/Ciro) ★ critério do Gabriel
A peça enfim tem volume: palheta grossa, parede frontal de ~30% da
altura, sombra projetada embaixo, mesma cor nas duas metades com ΔL
28–49, GLIDE/DECAY creme na família, rodas creme com estria rasa, ponto
de referência e fenda escura sem moldura-trilho, jacks com aro e furo.
Isso resolve a forma cobrada nos ciclos 1–3.

O que reprova é a **codificação do estado**. No painel inteiro, a metade
alta é sempre a **direita nos azuis e brancos** e sempre a **esquerda
nos laranjas** — orientação por cor, não por estado. Consequência
visível: **A-440 está idêntico ao MAIN OUTPUT** e os cinco azuis do
MIXER (inclusive EXTERNAL e NOISE) estão todos na mesma posição,
enquanto FILTER MODULATION e KEYBOARD CONTROL 1/2 estão na posição
oposta; ou o preset liga tudo que é azul e desliga tudo que é laranja,
ou a sombra não diz ON/OFF — e o usuário não tem como distinguir.
Nos verticais é pior: OSC.3 CONTROL tem a metade de cima alta com "ON"
embaixo, POWER tem a de cima alta com LED aceso e "ON" embaixo — a mesma
geometria significa estados opostos, ou um dos dois está errado.
E o close `-switches`, que devia provar o critério, mostra os dois
quadros **idênticos nos rockers** (só mudam MODE, LED OVERLOAD e o ponto
da roda): não há evidência de que o mesmo rocker inverta a sombra ao
inverter o estado. Sombra bonita sem convenção única e sem prova A/B não
é "inequívoca" — é decoração.
**Correção exata:** convenção única documentada (ex.: metade do lado do
"ON" alta = ligado, para toda cor e orientação, verticais incluídos),
sprite/frame por estado de verdade, e `-switches` regenerado alternando
o **mesmo** rocker azul, laranja, branco e o POWER. Sem mudar bounds/hit.

### P0-6. Plaqueta — RESOLVIDO (Ciro/Luzia), com P1 de gravação
Com a versão por pedido expresso do Gabriel, julgo a peça: plaqueta
preta acetinada (`#18130D`) inteira sobre a faixa, sombra curta à
direita/baixo, parafusos nos cantos, "Mr.M" creme sem estourar e
"Versão: 0.7.2" menor e mais apagada embaixo — integrada, não é mais o
cartão colado dos ciclos 1–2 nem invadida por tecla. P1: a gravação é
plana (texto impresso de UI, sem profundidade de gravação nem fio de luz
na letra) e a fonte arredondada destoa da serigrafia do painel; gravar
com leve relevo/chanfro e alinhar a fonte à família do painel fecha o
item. Não reprova.

## Critérios do Gabriel, placar direto

- **Knobs com relevo das fotos:** contínuo/FREQUENCY quase; seletor e
  saia festonada não. **Não passa** (P0-3).
- **Switches, sombra ON/OFF inequívoca:** volume e sombra sim;
  convenção e prova de estado não. **Não passa** (P0-4).
- **Luz cinematográfica:** key quente única, vinheta simétrica
  (`#332419`/`#2B1F16`), madeira e painel no alvo, sombras curtas para
  baixo-direita consistentes entre knobs, rockers, plaqueta e teclas.
  **Passa** — é o que faz o tamanho normal ler como o Exemplo 1.
- **MODE aceso/apagado sem relevo:** pílula plana, aceso `#DA744A`
  lum 135 × apagado lum 32, troca MONO→UNISON legível no `-switches`,
  sem sombra de estado fingindo rocker. **Passa.** P1 menor: o laranja
  salmão do aceso destoa do laranja dos rockers; unificar a família.

## P1 restantes (exatos)

1. **Barra de presets** (Ciro): continua UI de DAW cortando o topo,
   embora no tom (`#291D14`); faixa mais baixa/discreta ou overlay que
   some, sem quebrar hit. É o teto da ilusão, não reprova sozinha.
2. **Parede frontal dos rockers granulada** (Vera): ruído de render
   visível a 200% na parede e no topo azul; denoiser/mais samples só
   nessas peças. Azul ainda pálido-ciano e laranja salmão contra o azul
   médio e o laranja vivo do mockup/fotos — saturar um passo.
3. **GLIDE/DECAY encostando na borda** do painel esquerdo, com "ON" à
   esquerda da peça e longe da metade alta (Ciro): recolher para dentro
   da placa e alinhar o "ON" à convenção do P0-4.
4. **Teclado** (Luzia): pretas 52% sem pá (resolvido), mas topo morto
   `#1C160F` sem fio de luz e brancas idênticas a 300%; especular quente
   fino + variação ±2% tecla a tecla.
5. **Madeira/lábio** (Luzia): faixa no alvo de cor, veio ainda em ondas
   horizontais regulares; lábio `#371A05` escuro; veio reto calmo e
   lábio um passo mais claro.
6. **Pequeno** (Ciro): a 832 px títulos, MODE, plaqueta e estados leem;
   numerais e rótulos miúdos viram borrão — limite físico aceitável se
   declarado, não encolher mais.
7. **Hardware miúdo** (Vera): PHONES enfim tem aro e furo (resolvido);
   LED do POWER segue ponto vermelho saturado; parafusos-pontos sem
   fenda. Lente escura, glow mínimo.

## P2 restantes

- Desgaste quase zero: sem arco de uso nas tampas, sem marquinha de
  canto — novo demais para anos 70; intensidades baixas.
- Rodas: extremidades ainda arredondadas visíveis dentro da fenda em
  vez de sumir nela; face estreita em relação à fenda.
- Temperaturas de branco quase unificadas (brancas `#EAD9CB`, GLIDE
  `#DFD3C5`, rodas creme) — falta o mesmo quente no azul dos rockers.

## O que está no nível e não deve regredir

Proporções e geometria; pretas 52% na cama sem invadir madeira/plaqueta;
plaqueta integrada com versão; fundo radial simétrico e luz única;
rockers com volume, uma cor e ΔL certo; GLIDE/DECAY creme; rodas na
fenda com ponto de referência; jacks com aro; MODE plano inequívoco;
serigrafia dentro da placa sem colisão; conteúdo correto sem copiar erro
de IA do mockup.

## Ordem exigida para o reteste (curta)

1. **Vera/Ciro:** convenção ON única + frames por estado + `-switches`
   A/B do mesmo rocker (P0-4). É a cobrança literal do Gabriel.
2. **Vera:** seletor sem ápice e saia sem festão de glacê (P0-3).
3. Só então P1 na ordem acima, sem tocar geometria, bounds ou hit-tests.

**Critério de aprovação (inalterado, dobrado):** dez segundos no tamanho
normal no estúdio quente do Exemplo 1 sem tropeçar; a 300%, seletor-disco
sem ponta, saia quase circular, e qualquer rocker cujo estado se leia
pela sombra sem consultar a cor nem o rótulo — provado no A/B. Enquanto
P0-3 ou P0-4 estiver de pé, meu voto continua **REPROVADO** — agora por
duas peças nomeadas e corrigíveis sem reconstruir nada.

## Ciclo 5 — julgamento por tarefa (Severa, 27/12/2026)

Julgamento independente, por frente (regra nova do Gabriel); não li o
Heitor do ciclo 5. Knobs/MODE aprovados fora; switches da Vera ainda
em produção, fora. Sem correção, sem push.

### 1. Rodas pitch/mod em perspectiva (Otto) — **APROVADO** (projeção/sprite); frente **não fechada no produto**

Casou de verdade. No "depois" de `docs/3d-rodas-ciclo5-antes-depois.png`
as duas rodas estão paralelas às bordas da fenda do topo à base, sem o
encosta-num-lado/sobra-no-outro do "antes". A escolha do cisalhamento
(−0,065) em vez de rotação está certa e se lê na imagem: eixo longo
inclinado ~4°, estrias continuam horizontais, extremidades afundam na
cavidade sem halo, sem clip retangular do alfa e sem sombra cortada
contra a borda da célula. Vãos declarados variam ≤1 px ao longo do
curso — paralelismo, que era a queixa do Gabriel, resolvido. Conferi
que o re-render do fundo pela Luzia não quebrou a medida do Otto: no
`assets/fundo.png` novo a borda esquerda das fendas segue inclinando
−5 px entre y=555 e y=625 (slope ≈ −0,071), igual ao diagnosticado.

- **P0 (integração, Ciro — não é defeito do Otto):** o preview "depois"
  é composite simulado já com o centro +1,3 px lógico; o editor ainda
  não tem nada dos três itens delegados — `pitchWheel/modWheel` seguem
  com centros (80,601)/(140,601) (`PluginEditor.cpp:1224-1225`), o ponto
  de referência continua em `dest.getCentreX()` vertical (sai ~2,4 px
  do centro da face nos extremos) e o hit-test continua retângulo
  vertical 22×110. Como está hoje no produto, a roda nova entra
  ~1,2 px de cena à esquerda do centro da fenda e o ponto mente nos
  extremos. A frente só fecha com os três itens aplicados **e**
  screenshot do painel real (não composite), incluindo ponto nos
  extremos do curso das duas rodas.
- **P1 (centragem residual espelhada):** pelos próprios números do
  Otto, pitch fica L2–3/R4–5 e mod L4/R2–3 — paralelas, mas nenhuma
  centrada, e em sentidos opostos (1–2 px de cena). Ou ajusta o centro
  de cada uma ~0,5–1 px lógico em sentidos opostos na integração, ou
  declara aceito; não deixar como está sem decisão, porque a 300% lê.
- **P1 (conferir no painel real):** a face creme é muito uniforme e a
  sombra do sprite praticamente some dentro da cavidade; com a chave
  nova mais dura da Luzia, confirmar no screenshot integrado que a
  roda não lê flutuando sobre a fenda.

### 2. Iluminação mais visível/artística (Luzia) — **APROVADA COM RESSALVA**

É desenho de luz intencional, não só contraste global: direção da
chave preservada (sombras seguem curtas para baixo-direita, nada briga
com os sprites aprovados), halo quente do backdrop deslocado para
cima-esquerda com queda para o canto inferior-direito, AO de topo do
painel mais fundo, fio de luz na testeira, rim frio à direita discreto
sem franja azul. Medição minha independente (medianas, caixas iguais
nos dois fundos): faixa meio L71→81, faixa esquerda L85→94, painel
L38→40 — o ganho está onde ela declarou. Serigrafia preservada no que
o fundo decide: painel segue escuro (meio ~L38–40) e o topo escureceu
pelo AO, o que ajuda o texto branco; ressalva honesta — a serigrafia é
overlay do editor e não está no fundo, então o veredito final dela só
existe no painel montado. Brancas sem estourar, pretas com sombra
legível sobre elas. Parâmetros para a Vera exatos e utilizáveis.

- **P1 (faixa um passo clara demais):** +9–10 L na faixa, meio ~L76–81
  e esquerda ~L86–94, afastando do alvo Dora `#6F381B`; no preview a
  faixa vira protagonista laranja e o veio lava no centro-esquerda,
  competindo com painel e teclado — no mockup a madeira é mais escura
  e o veio manda. Não reprovo: o Gabriel pediu "mais visível" e ela
  nomeou a lacuna e o botão (chave 52→48 W). Mas registro que, no meu
  olho, passou um passo; a decisão de baixar é do Gabriel vendo o
  painel montado, não dela redesenhando.
- **P1 (remendo claro na cheek esquerda):** o retângulo pálido no topo
  da cheek interna esquerda, que já existia, ficou mais presente e lê
  como vazamento de luz/quebra de veio — é o único artefato da frente
  que parece erro em vez de escolha. Se houver um próximo render do
  fundo por qualquer motivo, tratar; sozinho não justifica 25 min.
- **P1 (evidência):** `docs/3d-fundo-ciclo5-antes-depois.png` não tem
  rótulos e o "depois" está **em cima** (confere com o preview) —
  quem lê assume antes em cima e conclui o contrário do entregue.
  Rotular ou inverter.
- **P1 (plaqueta):** o glint de aresta prometido quase não se lê; a
  plaqueta continua retângulo preto chapado, longe do metal escovado
  do mockup. Ganho declarado que a imagem não entrega.

### Resumo do ciclo (só estas duas frentes)

Otto aprovou na tarefa dele; o que falta é integração do Ciro (P0
acima) — sem ela o Gabriel continua vendo roda fora de centro e ponto
torto nos extremos. Luzia aprovada com ressalva: luz mais visível e
intencional sem quebrar direção nem serigrafia, com a faixa um passo
além do meu gosto e a decisão 52 vs 48 W na mão do Gabriel. Nenhum P0
de desenho nas duas frentes.

### 3. Switches gangorra — preview ciclo 5 (Vera) — **NÃO LIBERAR render final ainda**; horizontal colorido aprovado na direção, P0 no vertical e no preto

Julgamento independente do preview leve (`docs/3d-switches-ciclo5-preview.png`,
sprites em `/tmp/vera5/` medidos por mim com PIL), contra
`referencia-medida.md` §2/§8.2/§9, checklist e fotos 487/924/8d8.
Não li o Heitor ciclo 5 switches. Sem correção, sem push.

**É gangorra de verdade ou palheta disfarçada?** No horizontal
azul/laranja/branco: gangorra de verdade, e o A/B contra o ciclo 4
prova — saiu a pílula com sulco central, entrou braço pressionado
longo e claro, crista deslocada e descida curta escura, como o
MIXER da 487 e a fileira da 8d8. Medido: crista (pico de luminância
por coluna) a 0,628 no frame 1 e 0,351–0,366 no frame 0 (faixa
0,62–0,68 / espelho 0,32–0,38 ✓); ΔL entre terços opacos em escala
de design **e** no pequeno 0,65×: azul −30/+40, laranja −29/+40,
branco −22/+27, sinal certo nos dois estados — um switch isolado,
sem par e sem zoom, diz o estado nessas três cores. Espelho entre
estados: geometria espelhada (IoU do opaco 0,989) mas luminância
não (diferença média |ΔL| 4–6 contra o espelho, e Δ de estado
assimétrico +40 no f1 × −29 no f0, porque a descida do f0 encara a
key) — luz recalculada, não espelhada ✓. Cunha de sombra desloca
com o estado (alfa de sombra: f1 direita n=462/αmédio 65 × esquerda
209/53; f0 invertido) e o vão escuro afina em cunha (banda escura
de 1→6 linhas de sprite em direção à ponta levantada, máx. ~14% de
H, dentro dos 12–18% projetados) — o vão de 0,18 L declarado,
acima dos 0,12–0,16 da Dora, está justificado pela compressão da
câmera e **aceito**; sem ele o vão sumia. Sem metal/placa/pino ✓.

O resíduo de palheta está embaixo: a parede do lado da câmera lê
faixa cinzenta granulada de matiz perdida (azul: banda inferior
RGB mediano 91/92/85, cinza-oliva, contra topo 115/143/141 e alvo
de parede `#546E79`; desvio de L 17, p10–p90 69–116), contínua sob
a peça inteira. No zoom 3× isso lê base de feltro separada sob uma
laje colorida — duas camadas, não uma alavanca dobrada — e o vão,
que devia ser triângulo em sombra profunda, fica cinza médio.
Samples no render final tratam o grão (lacuna declarada, aceita
como tal), mas não a dessaturação: é a cunha/AO tingindo a parede
inteira, não só o vão.

- **P0 (vertical: envelope e salto entre estados — não declarado):**
  opaco vertical f0 40×105 centro (37,5; 90), f1 40×100 centro
  (43,5; 88,5). Ou seja: ao alternar WHITE/PINK, POWER ou OSC.3, a
  peça **salta 6 px de sprite (3 px de design) para o lado**, muda
  5 px de comprimento e a razão vai a 2,63/2,50:1 contra 2,1–2,3:1
  (horizontal mede 95×43 = 2,21:1 ✓, centro exato nos dois frames).
  Alfa vertical 51×115/47×114 contra envelope ~49×98±2. A Vera
  declarou só a largura 40×45 e afirmou "comprimento e centro ok"
  — não está. Corrigir no preview: mesmo centro ±1 px de sprite
  nos dois frames, comprimento ~95–100 nos dois, alfa dentro de
  ±2 do envelope girado. Sem isso o render final nasce com salto
  visível em três switches do painel.
- **P0 (preto POWER: estado não lê, e lê pelo motivo errado):**
  horizontal f0 Δ entre terços −11 em design / −13 no pequeno
  (regra ≥20, §8.2) — na seção 1 do preview, e mais ainda no
  0,65×, os dois estados são o mesmo borrão; a crista some (o mais
  claro é a ponta pressionada, L47, com mergulho L25–26 na
  descida). O f1 marca +29, mas empurrado pela ponta pressionada
  clara (L60) pegando a key, não por crista+vão — inconsistente
  entre frames. No vertical, uma faixa de aresta esquerda L104
  contra topo L38 (também no laranja vertical, 121×103) lê fio de
  metal/moldura, justamente o que a gangorra não pode mostrar.
  Reforço é cunha/crista/aresta, **não clarear a cor** (referência
  §9); a lacuna "preto f0 é o mais fraco" subestima: ele reprova
  no critério do checklist (sombra denuncia no pequeno).
- **P1 (parede/vão):** parede manter a matiz um passo abaixo do
  topo (azul continua azul, B−R claro), cunha escura confinada ao
  vão sob a ponta levantada e em valor de sombra profunda, fio de
  contato sob a pressionada — matar a leitura de base de feltro.
- **P1 (alfa horizontal):** 107/103 px de largura contra 98±2 do
  envelope (altura 49 ✓, opaco 95×43 ✓). A cauda fraca é a sombra
  deslocada, direção certa, mas 5–9 px além do combinado invade o
  espaço do rótulo; apertar a janela como ela mesma propôs.
- **P1 (branco f0):** Δ −22 no horizontal e −19 no vertical f0 —
  no limite/abaixo dos 20; um passo a mais de escurecimento na
  descida do lado da key, sem mexer no f1.
- **Evidência p/ o próximo preview:** re-preview só do corrigido
  (vertical ×4 cores, preto h/v, parede no zoom) + A/B do mesmo
  switch alternando estado (Dora §12.5.6, já prometido p/ o final
  — trazer antes, é ele que prova o salto do vertical sumiu).
  Razão de faces de extremidade ≥1,6:1 não ficou provada neste
  preview; medir e declarar.

**Veredito:** direção aprovada e horizontal colorido no nível —
não voltar atrás. Mas render final direto, não: dois P0 baratos de
corrigir em preview (~11 s/sprite declarado) virariam defeito
assado em WHITE/PINK/POWER/OSC.3 e num POWER ilegível no pequeno.
Corrigidos P0 + P1 de parede, com re-preview curto, libero o
render final sem nova rodada completa.

### 4. Ícone do standalone — preview de conceitos (Luzia) — **NENHUM aprovado como está; C é a direção, A é o reserva, B reprovado**

Julgado só `docs/icone-preview.png` (1736×1144; grande + real
64/32/16 em fundo escuro/claro + ampliado nearest-neighbor),
contra `docs/referencia-medida.md` §5–§6/§8 e o checklist.
Baseline honesto: hoje não há ícone, qualquer um dos três é
melhor que o genérico do SO — mas "melhor que nada" não é
critério de produto. Medições minhas (PIL, no preview):
altura das letras "Mr.M" = A 19,0% / B 20,0% / C 22,2% da
altura do ícone; largura = A 70% / B 74% / C 81%. Em 32 px
isso é letra de ~6,1 / 6,4 / 7,1 px de altura; em 16 px,
~3,0–3,5 px. Plaqueta do A: 416×221 = 1,88:1 (referência
§6: ~2,1:1), fundo `#18130E` exato do render aprovado.
Madeiras medianas: A `#71462B`, B `#7E4523`, rodapé do C
`#7A4322` (faixa-alvo `#6F381B`–`#7C421F` ✓ em valor).
Painéis B/C `#352A1F`/`#362B20` — mais claros e mais
marrons que o painel-alvo `#241D19`–`#2F241B` (§8.1).
Garra do C: mediana `#974315`, laranja queimado, não neon.

**O fato que decide: em 16 px nenhum conceito lê "Mr.M".**
Nos ampliados ×8, os três viram o mesmo borrão "H?H" creme
sobre escuro — o "r" e o ponto somem primeiro, depois a
distinção entre os dois M. Isso não é defeito de execução
de um conceito, é aritmética: 4 glifos em 16 px com letra
de 3 px não lêem, e nenhum redesenho dentro destes layouts
resolve. Ícone profissional resolve com **variante de
tamanho pequeno** (16/24 px redesenhados: só "M", ou "Mr"
sem ponto, traço engrossado), não com redução automática
do mestre. Sem declarar essa variante, o .ico nasce
reprovado no tamanho em que ele mais aparece (barra de
tarefas, lista de arquivos). Em 32 px a ordem de leitura é
C > B > A, exatamente a ordem do tamanho da letra: C lê
"Mr.M" num relance, B lê com esforço (o teclado rouba o
olho), A lê por contexto — a moldura de madeira e a
plaqueta inset comem ~30% da largura útil e a letra é a
menor dos três. Em fundo claro os três se sustentam
(silhueta escura/madeira contra claro ✓); em fundo escuro
o B e o C quase fundem a borda superior com o fundo —
falta um fio de separação/aresta, o A se salva pela
madeira.

**Defeito comum aos três (P1, vira P0 no mestre final):**
a letra. O "r" tem arranhõezinhos/tracinhos dentro do arco
visíveis no grande nos três conceitos — parece artefato de
vetorização ou textura mal aplicada, e em produto final lê
sujeira, não desgaste. E o desenho do "r" (arco fechado,
sem haste descendente legível) é o glifo mais fraco: em
32 px ele é o primeiro a virar "n"/borrão. Fonte arredondada
geométrica, por si, está ok e combina com serigrafia anos 70
sem copiar logo alheio — mas o mestre precisa de glifo limpo
e "r" reforçado para o pequeno.

#### A — Plaqueta / nogueira: **reprovado como final; reserva digno**

É o mais "objeto do produto": plaqueta preta acetinada
sobre madeira é literalmente a peça da §6, e no grande lê
badge de instrumento, não clipart de app. Mas paga caro:
letra menor (70% da largura), leitura em 32 px a pior dos
três, e dois enfeites que viram sujeira no pequeno.

- **P0:** "YAGUARETÉ AUDIO" embaixo não lê nem em 64 px com
  conforto; em 32/16 é uma faixa de ruído claro sobre a
  madeira que ainda empurra a plaqueta para cima e encolhe
  a letra. Texto que não lê é sujeira — ou sai, ou só existe
  nas variantes ≥128 px. Idem os 4 parafusinhos: no grande
  são charme, em 32 somem, e nem constam da plaqueta da
  referência (§6 não os prevê; parafuso grande de plaqueta é
  justamente erro do mockup listado em §10 — estes são
  pequenos e escuros, mas são invenção).
- **P1:** plaqueta 1,88:1 contra ~2,1:1 da referência —
  alta demais, lê placa de porta; alargar e baixar devolve
  largura à letra. Madeira com veio horizontal estriado e
  regular demais lê laminado/MDF (§5.5: repetição mensurável
  reprova) — no ícone o risco é maior, porque a madeira é
  60% da área. Sem "Versão" está certo: versão em ícone
  seria absurdo, a plaqueta do instrumento a mantém.

#### B — Mini-instrumento: **reprovado**

O teclado comunica "instrumento" em 64 px, e só. O que faz
o Mr. M ser o Mr. M — painel de knobs/switches coloridos —
não está; sobra um piano genérico que poderia ser qualquer
app de teclado, justamente a categoria da qual o produto
precisa se distinguir numa dock cheia de DAWs.

- **P0:** proporções contra a referência (§5.1, alturas
  projetadas painel 39,7 / faixa 17,4 / teclado 32,3): aqui
  o painel vazio ocupa ~56%, a faixa ~20% e o teclado só
  ~24% — painel inflado e morto (metade do ícone é fundo
  marrom com texto), teclas espremidas. Pretas curtas e
  grossas leem código de barras/dentes em 32 px e faixa
  branca em 16. As teclas ainda são amputadas pelos cantos
  arredondados inferiores, com brancas cortadas nas bordas
  sem critério visível.
- **P1:** mistura de registros — texto flat + madeira
  texturizada + teclado quase fotográfico — sem a luz
  quente/estúdio que amarra isso no instrumento (§9); lê
  colagem/clipart mais que os outros dois. É o único sem
  "YAGUARETÉ AUDIO" e ganha em limpeza por isso; não basta.

#### C — Garra Yaguareté: **direção aprovada, execução não**

Estruturalmente é o melhor ícone: maior letra (81% da
largura), melhor leitura em 32 px, fundo escuro com rodapé
de madeira que ancora sem roubar pixel da letra, e é o
único que lê logo/marca em vez de miniatura de objeto.
O problema é a garra — e ela não é sutil.

- **P0:** a garra é grande, saturada no contexto, ocupa o
  quadrante superior-direito inteiro e desequilibra a
  composição (vazio morto em cima à esquerda, texto
  empurrado para baixo). Três cortes diagonais laranja não
  leem "yaguareté" sem legenda: leem arranhão genérico de
  gaming/energético/Wolverine — cafona no sentido exato de
  clichê emprestado, e ainda briga com a identidade anos 70
  contida do instrumento. Em 32 px vira três tiquinhos
  laranja (distingue na dock, admito, mas distingue como
  outro produto); em 16, mancha marrom no canto. Se a marca
  quer garra, ela tem de ser assinatura desenhada (menor,
  integrada ao rodapé ou ao ponto do "Mr."), não adesivo
  no canto — ou sai, e o ícone fica sóbrio e profissional
  sem ela. Minha recomendação: **sai**.
- **P0:** "YAGUARETÉ AUDIO" no rodapé, mesmo defeito do A:
  ilegível ≤64 px, ruído em 32/16, e o rodapé de madeira
  existe só para carregá-lo. Sem o texto, o rodapé pode
  afinar e a letra crescer/centrar.
- **P1:** painel `#362B20` marrom e claro demais contra o
  alvo grafite quente `#241D19`–`#2F241B`; em fundo escuro
  a borda superior funde — escurecer um passo e/ou fio de
  aresta resolve os dois. Com a garra fora, recentrar o
  "Mr.M" verticalmente: hoje ele flutua baixo por causa do
  espaço reservado a ela.

**Veredito e ordem:** seguir com **C sem garra e sem texto
miúdo** (letra grande sobre painel escuro, rodapé de
madeira fino), A como reserva se o Gabriel quiser o objeto
literal — corrigido de texto/parafusos e com plaqueta mais
larga — e B descartado. Condições para aprovar o mestre,
valendo para qualquer conceito: (1) variante redesenhada
para 16/24 px declarada e mostrada no preview (só "M" ou
"Mr" engrossado — "Mr.M" em 16 px não lê e não vai ler);
(2) nenhum texto que não leia no tamanho em que aparece;
(3) glifo limpo, sem arranhão no "r"; (4) conferência em
fundo escuro e claro em 32/16 reais, como neste preview —
esse formato de entrega está certo e deve se repetir.
Formatos finais (.ico/.icns/PNGs) e CMake só depois disso,
como o próprio preview declara.

---

### 5. Switches gangorra — re-preview ciclo 5b (Vera) — **LIBERAR render final** (aprovação do preview, não da peça final)

Julgamento rápido e independente (+100%) de
`docs/3d-switches-ciclo5-preview2.png` + sprites `/tmp/vera5b/`
medidos por mim com PIL, contra meus P0/P1 do preview ciclo 5
(item 3 acima), `referencia-medida.md` §2/§8.2/§9 e checklist.
Não li Tito/Heitor 5b. Sem correção, sem push.

**Meus P0 anteriores, um a um:**

- **P0 vertical (salto/envelope): RESOLVIDO.** Medido: opaco
  vertical 42×96 (f0) / 42×98 (f1), centro x=43,5 nos dois,
  y=89,5/90,5; alfa 45×97/45×98 dentro do envelope girado;
  razão 2,29–2,33:1. O A/B f0/f1/f0/f1 + overlay da seção 3
  confirma: a peça não salta mais ao alternar WHITE/PINK/POWER/
  OSC.3. Horizontal idem: 94×43, centro (89,5; 44,0) idêntico
  nos dois frames, alfa 98×46 (P1 do alfa resolvido também).
- **P0 preto POWER: RESOLVIDO onde a peça é usada.** O preto só
  existe vertical no painel, e aí o estado lê: f0 ponta superior
  escura × f1 inferior escura, gradiente invertendo, visível em
  design, 0,65× e no A/B; sem o fio de metal L104 do preview 1
  (aresta esquerda agora L~38, abaixo do topo). ΔL de terços
  (meu método, opaco inteiro): v −15,8/+25,9 — o f0 segue o
  estado mais justo, mas crista+cunha carregam a leitura, como
  manda a referência §9, sem clarear a cor. Ressalva P1 abaixo.
- **P1 parede/vão: RESOLVIDO na matiz, grão fica p/ o final.**
  Parede azul RGB mediano 78/101/108 (B−R=30; era 91/92/85
  cinza-oliva), um passo abaixo da face pressionada 106/142/149
  (B−R=43); cunha escura sob a ponta levantada e fio de contato
  sob a pressionada legíveis em design. No zoom 3× ainda há uma
  faixa granulada contínua na base — é o grão de 192 samples
  declarado; o render final a ~512 samples é a correção, e
  cobro a conferência no final (se a faixa sobreviver aos
  samples, volta a ser defeito, não lacuna).
- **P1 branco f0: RESOLVIDO.** ΔL de terços h +32,3/−35,5,
  v +20,2/−42,9 (meu método); face pressionada 224/205/187,
  creme quente (R−B=37). Estado lê isolado em design e 0,65×.
- **Crista/estado geral:** pico de luminância h a 0,344 (f0) /
  0,656 (f1), dentro de 0,32–0,38/0,62–0,68; azul ΔL terços
  h +26,9/−30,3. Um switch isolado azul/branco diz o estado sem
  par e sem zoom, inclusive no pequeno — critério do checklist
  cumprido nas cores mostradas. Sem metal/placa/pino ✓.

**P1 restantes (não bloqueiam o render final; conferir nele):**

1. **Preto marrom demais no zoom.** Face pressionada medida
   55/38/24 contra alvo `#38322B` (56/50/43): valor certo,
   matiz chocolate (R−B=31 contra 13). Em design lê quase preto
   e não reprova; no close destoa do plástico preto. Se um
   ajuste de matiz for barato antes do final, faça; não exijo
   novo preview por isso.
2. **Azul um passo escuro/saturado** contra o aprovado do
   ciclo 4 (`#94A9A9`) e o saliente-alvo `#8FA9B1`: face
   106/142/149 lê verde-azulado no preview. Dentro do espírito
   da §8.2 (B−R≥25 ✓), mas "cores aprovadas mantidas" pede
   conferir lado a lado no painel montado, não só no sprite.
3. **Laranja não mostrado no 5b** — é a maioria dos switches
   do painel. Libero o render final incluindo o laranja com os
   mesmos parâmetros, mas a folha final tem de mostrá-lo h/v
   nos dois estados + A/B alternando; se o laranja falhar,
   ele volta sozinho, sem refazer os demais.
4. **Grão da parede** (item acima) e largura vertical: meu
   opaco mede 42 px (inclui cunha α240) contra 39 declarados —
   razão 2,29:1 dentro da faixa, sem salto; registrado, não
   cobro.

**Veredito:** os dois P0 do preview ciclo 5 caíram com medição,
não com promessa. **Render final liberado** nas 4 cores h/v
(~512 samples nos rockers), com folha A/B do mesmo switch
alternando estado e conferência dos P1 1–4 acima no material
final — aprovação da peça só depois dessa folha e do painel
montado (incl. `invertRaised` de OSC.3/POWER no editor, que é
do Ciro e segue pendente). Sem push.

---

## 6. RODADA FINAL INTEGRADA — CICLO 5 (painel montado) — **REPROVADO como final; 1 P0 restante**

Julgamento independente (+100%), sem correção e sem push, sobre o
painel **montado** (não o sprite isolado):
`painel-v0.7.2-3d.png` (1280×860), `-grande` (2048×1376),
`-pequeno` (832×559), `-switches`, `-output`, `-rodas`,
`docs/3d-ciclo5-ab.png`, `docs/3d-switches-ciclo5-final.png`
(incl. fotos do Gabriel na seção 4 da folha),
`docs/icone-final-preview.png`, contra `docs/checklist-visual.md`
e `docs/referencia-medida.md` §2.3/§2.4/§8.2/§9. Medições PIL
minhas citadas abaixo. Não li Tito/Heitor desta rodada.

### P0 — bloqueia o "final"

1. **ON/OFF dos gangorra horizontais não lê num relance no
   painel montado, nem no normal nem no pequeno.** É o critério
   central do checklist ("sombra que denuncia ON/OFF num relance
   e no tamanho pequeno") e do contrato §2.3 ("um switch só, sem
   o par e sem zoom, tem de dizer o estado… inclusive o
   pequeno"). No sprite isolado a gangorra existe (folha final,
   zoom 3×: crista deslocada, cunha, ΔL de terços +25…+35/−28…−41
   declarados e visíveis). Montado, ela some: os 5 azuis do MIXER
   + MAIN OUTPUT/A-440 leem como **barras planas onduladas**
   ("fita"), sem cunha de sombra projetada sobre o painel sob a
   ponta levantada — a sombra que a §9 chama de "sinal mais forte
   do estado" não está no montado (os knobs projetam sombra
   baixo-direita; os switches, não). Prova medida: na folha
   `-switches`, linha de cima, padrão × booleanos invertidos, só
   **2,7% dos pixels** do recorte MIXER/MODIFIERS/OUTPUT/POWER
   mudam >20 níveis (diferença média absoluta 1,18) e a mediana
   dos pixels azuis é **idêntica** nos dois estados
   (117/148/154 × 116/148/154). Ou seja: inverter todos os
   booleanos quase não muda a imagem que o usuário vê. Laranja
   horizontal idem (FILTER MOD./KEYBOARD 1/2 indistinguíveis por
   estado no pequeno). Verticais leem melhor no close
   (OSC.3 CONTROL e POWER invertem de verdade, LED apaga no
   flip ✓), mas no pequeno também viram retângulo. **Enquanto o
   estado exigir zoom ou comparação lado a lado, o ciclo 5 não
   cumpriu o que ele existia para cumprir.**

### P1 — defeitos reais, não bloqueiam sozinhos

2. **Azul verde-azulado/saturado demais no montado.** Mediana
   montada 117/148/154 (B−R=37, G quase = B) contra alvo
   saliente `#8FA9B1` (143/169/177) e a foto do MIXER original
   na folha (azul-claro acinzentado, §2.4: "é a cor que o mockup
   mais erra"). No A/B, o azul do ciclo 5 é visivelmente mais
   ciano que o do ciclo 4 aprovado — "cores aprovadas mantidas"
   não se sustenta no montado, como eu já tinha ressalvado no
   5b (P1.2). Continua azul (B>R ✓), mas é outro azul.
3. **Preto do POWER virou bicolor cinza/preto.** A matiz
   corrigiu (face 52/45/38, R−B=14 ✓, meu P1.1 do 5b resolvido
   no sprite), mas montado a metade levantada lê **cinza médio**
   sobre metade preta (`-output`): parece switch de duas cores,
   não plástico preto com luz (§9: "leitura vem de crista+vão+
   cunha, não de clarear a cor" — clarearam). Estado lê; a cor
   não.
4. **Grão da parede sobreviveu aos 512 samples.** No zoom 3× da
   folha final a faixa inferior/parede de laranja, azul e branco
   segue granulada e pontilhada (sd declarado caiu 5,3→2,9 no
   azul, mas a olho a faixa continua suja) e no `-grande`/
   `-output` a borda inferior dos azuis tem serrilha granulada.
   No normal/pequeno some. Era exatamente a conferência que eu
   cobrei no 5b: **não passou no zoom; passou no uso.**
5. **Faixa clara da luz.** Sim, existe: faixa horizontal clara
   atravessando a travessa de madeira abaixo do painel (borda
   superior quase reta, largura total), listras verticais claras
   nas cheeks esquerda/direita e banda de luminância no painel
   (medido em 1280×860: faixa y≈180 média L56 contra L32 em
   y≈120 e L39 em y≈360). Não lava a serigrafia (legível ✓) e a
   direção da luz está certa (sombras baixo-direita, clima
   quente ✓), mas a faixa da madeira lê como **verniz de
   softbox refletido**, não como luz de estúdio anos 70 sobre
   madeira fosca; é o elemento que mais denuncia render no
   primeiro olhar, junto das teclas brancas quentes demais à
   direita.
6. **Rodas coladas na fenda.** Paralelismo com a cavidade ok e
   estrias horizontais presentes, mas a roda lê **recortada e
   colada** sobre retângulo preto de cantos vivos: sem sombra de
   contato/AO nas bordas da fenda, pontas superior/inferior em
   oval apontado flutuando no vão, inclinação diagonal do eixo
   maior que a das teclas ao lado. Ponto de referência do PITCH
   visível ✓; o do MOD. praticamente invisível (fantasma) no
   `-rodas` e no montado. Brancas demais contra o alvo
   `#E6D7BC`/`#D3C8BA` (§8.3) — leem branco-puro quente.
7. **GLIDE/DECAY brancos invadem a serigrafia e a placa.** Os
   dois blocos brancos vazam pela borda direita da plaquinha
   sobre o vão das teclas e **cobrem parcialmente o "ON"**
   serigrafado (visível no `-grande` e no `-rodas`); no pequeno
   leem como duas teclas brancas extras/dentes, e qual está ON
   só se sabe no close da folha de flip. Forma de bloco espesso
   destoa dos demais gangorra (que são lâmina fina) — mesma peça,
   duas leituras de espessura no mesmo painel.
8. **Linha branca dos knobs sobre tampa prata: contraste
   insuficiente no normal.** Congelado do ciclo 4 (registro, não
   cobrança de retrabalho), mas o checklist pede linha legível
   em 1280×860 e em vários knobs (FILTER, MIXER) a posição só se
   adivinha pela cunha da tampa; branco sobre prata escovada
   some. No grande lê; no normal, nem sempre.
9. **A/B incompleto pelo checklist.** `3d-ciclo5-ab.png` traz
   ciclo 4 × ciclo 5 + detalhes, mas **sem a referência do
   Gabriel** no mesmo quadro (as fotos só aparecem miniaturizadas
   na folha de switches). Processo, não peça — mas o checklist
   exige os três lado a lado.

### Aprovado / sem ressalva

- **REVERB: serigrafia correta e integrada.** Rótulo no mesmo
  corpo/peso dos demais (VOLUME), centrado no knob, escala
  0–10 coerente, sem erro de texto; no A/B substitui o segundo
  "VOLUME" do ciclo 4 sem deixar buraco. Ressalva menor (P2):
  o jack PHONES ao lado é um anel cinza chapado tipo "donut",
  sem faceta de porca/rosca — destoa do acabamento dos knobs.
- **MODE MONO/POLY/UNISON** aceso/apagado inequívoco nos três
  tamanhos, sem relevo de rocker ✓ (congelado, intacto).
- **Serigrafia geral** nítida e sem erros nos três tamanhos;
  plaqueta "Mr. M / Versão: 0.7.2" legível no padrão ✓.
- **Ícone final (conceito C refinado): aprovado.** Mr. M legível
  em 64/32 sobre fundo escuro e claro, variante 16 dedicada lê
  "M." com ponto laranja (garra some em 16 — aceitável e
  honesto), texto da marca só ≥128 ✓. P2: metade superior do
  ícone grande é vazio escuro (composição pesada embaixo) e a
  garra sobre a borda da madeira lê um pouco clip-art no 512;
  em tamanho de uso, funciona e é a melhor das opções mostradas.
- **Luz**: fonte percebível, sombras presentes, serigrafia não
  lavada, atmosfera quente — ressalva é só a faixa (P1.5).

### Veredito final

**Não aprovo como versão visual final idêntica.** O ciclo 5
entregou a gangorra no sprite e perdeu a gangorra no painel: o
P0.1 é exatamente o defeito que o checklist foi criado para
impedir, medido no material montado (2,7% de pixels mudam ao
inverter tudo). Como peça utilizável, está acima do ciclo 4 em
forma dos switches, REVERB e ícone; como "idêntico ao original
com ON/OFF legível num relance", reprova. Caminho mínimo para
aprovar (registro, sem eu corrigir): sombra/cunha projetada sob
a ponta levantada no montado (ou ΔL/silhueta que sobreviva a
832×559), reteste do flip no pequeno com um switch isolado por
cor, e conferência do azul montado contra a foto. P1.2–P1.9
podem ir junto ou ficar registrados como dívida conhecida —
decisão do Gabriel, não minha. Sem push.

---

## 7. Switches ciclo 5 — preview3, correção do P0 do §6 (Severa, +100%) — **LIBERAR render final**

Julgamento rápido de `docs/3d-switches-ciclo5-preview3.png` +
sprites `/tmp/vera5f/` (azul h, laranja h, preto v), medidos por
mim com PIL compostos sobre o painel `#2A221A`, contra o P0 do
§6 (ON/OFF não lia montado; cunha zero: L34 nos três terços) e o
checklist ("sombra que denuncia ON/OFF num relance e no tamanho
pequeno"). Não corrigi, sem push; assets ainda não sobrescritos.

**O P0 caiu, com medição minha:**

- **Cunha existe e inverte com o estado.** Faixa sob o corpo,
  terços mediano de L: azul f0 16,0/17,7/**34,0** × f1
  **34,0**/21,8/15,7; laranja f0 16,0/17,0/**34,0** × f1
  **34,0**/20,2/15,7; preto v f0 16,3/21,3/**34,0** × f1
  **34,0**/**34,0**/16,3. Ou seja: sombra projetada ~18 níveis
  abaixo do painel sob a ponta levantada, fio de contato rente
  (L = painel) sob a pressionada — exatamente o sinal que o §6
  cobrou e que era zero no montado anterior. Direção baixo-
  direita coerente com a sombra dos knobs.
- **Flip de UM switch agora muda a imagem.** Célula destino
  composta, pixels >20 níveis entre f0/f1: azul **18,7%** em
  design e **19,0%** a 0,65×; laranja **21,2%/21,6%**; preto
  **14,4%/13,7%**. Contra os 2,7% do §6 invertendo TODOS os
  booleanos do recorte grande. Não é mais decoração: é estado.
- **Lê montado e no pequeno.** Nos recortes montados do
  preview3 (MIXER azul, FILTER MODULATION laranja, POWER
  vertical) e nos pares 0,65×, f0 × f1 distinguem-se num
  relance pela cunha + crista deslocada, sem ler o "ON" e sem
  zoom; o zoom 3× só confirma. Critério do checklist cumprido
  nas três cores mostradas.
- **P1.2/P1.3 do §6 melhoraram junto, sem regredir:** azul
  pressionado ~134/160/161 (B−R=27, contra 37 e o ciano do
  montado anterior; perto do alvo `#8FA9B1`); preto sem o
  bicolor cinza — face máxima 57/48/40, ponta levantada
  22–25, lê plástico preto com luz, sem fio de metal.
- **Envelope:** alfa h 105×55 no sprite (célula destino 90×42
  preservada), v idem girado; sem salto entre frames (bbox
  f0/f1 desloca ≤2 px no sprite, na direção do estado).

**Ressalvas para conferir no render final (P1, não bloqueiam):**

1. Grão da parede/faixa inferior ainda visível no zoom 3× a
   128 samples (azul e laranja) — o final a ~512 samples tem
   de mostrar se some; no §6 ele sobreviveu, então cobro a
   folha final no zoom, sem novo preview por isso.
2. Branco GLIDE/DECAY não está no preview3: aplicar os mesmos
   parâmetros e mostrá-lo h/v nos dois estados na folha final
   (como no 5b); se falhar, volta sozinho.
3. Aprovação da peça continua condicionada ao painel montado
   final (1280×860 e 832×559) com flip de um switch isolado
   por cor — o preview3 prova o recorte, não o painel inteiro.

**Veredito: LIBERAR o render final** dos switches com estes
parâmetros. O P0 restante do ciclo 5 era este e ele caiu;
nenhum P0 novo no preview3. Sem push.

---

## 8. Switches verticais ciclo 5 — preview4, cunha corrigida (Severa, +100%) — **LIBERAR render final**

Julgamento rápido de `docs/3d-switches-ciclo5-preview4.png` +
sprites `/tmp/vera5g/` (preto v, branco v), contra o bloqueio do
Tito no preview3 (cunha vertical = platô opaco ao lado do corpo).
Só verticais mudaram; horizontais aprovados no §7 intocados.
Não corrigi, sem push; assets ainda não sobrescritos.

**Sim: virou sombra de verdade, sem perder leitura.**

- **Antes (zoom 3× f1):** barra vertical dura, de altura cheia e
  borda reta à direita do corpo — lia segunda peça/parede colada,
  não sombra, e nem codificava estado (igual nas duas metades).
  Alfa medido pela Vera: platô 242 até a borda (penhasco).
- **Depois (zoom 3× f1):** halo escuro macio abraçando o corpo,
  mais largo/fundo ao lado da metade levantada e rente ao lado da
  pressionada — assimetria que *é* o sinal de estado. Gradiente
  real: alfa à direita do corpo 252→185→147→77→5→0 (conferi nos
  sprites: bbox alfa>10 x22–68, alfa>200 x23–63, corpo intacto;
  sombra morre ~6 px de sprite além do corpo, sem projeção além
  da ponta e sem tocar o "ON" serigrafado).
- **Leitura montada e pequena preservada:** no recorte POWER
  montado e no par 0,65×, f0 (sup. levantada) × f1 (inf.
  levantada = ON) distinguem-se num relance pela troca de luz
  entre metades + lado da sombra, sem ler o "ON". Flip medido:
  preto 11,7% design / 11,5% a 0,65× (antes 13,2/12,8 — cede
  1,5 pp, dentro da folga; longe dos 2,7% do P0 original do §6).
  Branco v (GLIDE/DECAY, mesmos parâmetros): 11,0%/10,0%, leitura
  folgada nos dois tamanhos e no zoom — fecha a ressalva 2 do §7
  para os verticais brancos.

**Ressalvas (P1, não bloqueiam):** o preto-sobre-preto a 0,65×
continua o caso limite do painel (lê em par e montado; isolado,
depende do ΔL das metades) — conferir no painel final inteiro
1280×860 e 832×559, como já exigido no §7; grão a 128 samples
no zoom segue para conferência no render final (~512).

**Veredito: LIBERAR o render final** dos switches verticais com
estes parâmetros. Nenhum P0 restante neste preview. Sem push.

---

## 9. CONFIRMAÇÃO FINAL — CICLO 5, painel montado (Severa, +100%) — **APROVADO, nenhum P0 restante; P1 registrados**

Julgamento final, sem correção e sem push, sobre o montado final
(rockers 512 samples): `painel-v0.7.2-3d.png` (1280×860),
`-pequeno` (832×559), `-switches` (padrão × flip), `-output`,
`-rodas`, `docs/3d-ciclo5-ab.png`, contra
`docs/checklist-visual.md`. Inclui a ressalva nova do Ciro
(fechamento): "ON" do MAIN OUTPUT parcialmente coberto.

### P0 do §6 — caiu, no montado

- **ON/OFF lê num relance, sem zoom e sem ler o "ON".** No
  1280×860 os azuis do MIXER/OUTPUT e os laranjas dos MODIFIERS
  têm crista deslocada, ponta levantada e cunha de sombra sob ela
  — não são mais as "barras planas onduladas" do §6. Na folha
  `-switches` o flip inverte de verdade nas 4 cores e nas duas
  orientações (azul MIXER/OUTPUT, laranja MODIFIERS/OSC.3
  vertical, branco WHITE/PINK e GLIDE/DECAY, preto POWER com LED
  apagando), e o close OUTPUT padrão × flip é inequívoco.
- **No pequeno (832×559) sobrevive:** assimetria de luz/sombra dos
  horizontais azuis e laranjas continua distinguível; MODE
  MONO aceso, plaqueta "Mr. M / Versão: 0.7.2" e REVERB legíveis.
  Casos-limite honestos no pequeno: preto do POWER lê sobretudo
  pelo LED e branco GLIDE/DECAY lê mal isolado (P1 abaixo) — mas
  nenhum deles é o defeito sistêmico do §6 (2,7% de pixels ao
  inverter tudo), e o critério central do checklist está cumprido.
- **Melhorias colaterais confirmadas no montado:** azul menos
  ciano que o do §6 (azul-claro acinzentado, próximo do ciclo 4
  no A/B); preto do POWER sem o bicolor cinza/preto — lê plástico
  preto com luz; grão de parede não aparece no normal/pequeno e
  no close `-output` a borda dos azuis está limpa (resíduo só em
  zoom além do uso).

### P0 restantes

**Nenhum.** O único P0 do ciclo 5 era a leitura ON/OFF montada;
ela caiu nos previews (§7/§8) e se confirma no painel final.

### P1 restantes — reais, registrados, não bloqueiam (decisão do Gabriel)

1. **"ON" do MAIN OUTPUT parcialmente coberto** pela
   sombra/ponta inferior do rocker azul no estado padrão
   (`-output` e A/B: só a metade inferior das letras aparece; no
   flip o "ON" surge inteiro; A-440 inteiro nos dois estados; no
   ciclo 4 os dois estavam inteiros). É regressão de serigrafia
   introduzida pelo envelope de sombra — mesma classe do meu
   P1.7 do §6 (GLIDE/DECAY cobrindo "ON"), por isso P1 e não P0:
   o estado lê pela gangorra, não pelo rótulo. Idem, em menor
   grau, o "ON" do GLIDE encostado/coberto pelo rocker do DECAY
   (`-rodas`). Correção futura é barata (deslocar rótulo ou
   aparar envelope), mas não a faço aqui.
2. **GLIDE/DECAY brancos** seguem blocos espessos que vazam sobre
   o vão das teclas e, no pequeno, leem como dentes/teclas
   extras; qual está ON só no close/flip (inversão sutil na folha,
   como o próprio Ciro mediu). Mesma peça, espessura diferente
   dos demais gangorra.
3. **Rodas ainda coladas na fenda:** paralelismo e estrias ok,
   mas sem sombra de contato/AO convincente nas bordas, pontas em
   oval apontado, brancas demais e ponto de referência do MOD.
   quase invisível (`-rodas`); o do PITCH lê.
4. **Faixa clara da luz na travessa de madeira** persiste (banda
   horizontal quente abaixo do painel, cheeks listradas): não
   lava serigrafia e a direção da luz está certa, mas ainda é o
   elemento que mais denuncia render no primeiro olhar.
5. **Linha branca dos knobs sobre tampa prata:** contraste
   insuficiente em vários knobs no 1280×860 (posição adivinhada
   pela cunha); congelado do ciclo 4, registro mantido.
6. **A/B sem a referência do Gabriel** no mesmo quadro
   (`3d-ciclo5-ab.png`: ciclo 4 × ciclo 5 + detalhes OUTPUT/rodas,
   sem a foto) — processo, checklist pede os três lado a lado.
7. P2 mantidos: jack PHONES "donut" chapado ao lado do REVERB;
   mojibake do vendor nas Classes do `moduleinfo.json` e ícone
   16/32 pendente de build Windows/macOS (lacunas do Ciro, fora
   do visual do painel).

### Veredito final do ciclo 5

**Aprovado como painel final do ciclo 5.** O que o ciclo existia
para cumprir — gangorra ON/OFF legível num relance no montado e
no pequeno, com sombra denunciando o estado — está cumprido e
verificado no material final, junto de REVERB integrado, MODE
congelado intacto, serigrafia nítida (ressalva P1.1) e plaqueta
legível. Não é "idêntico ao original" sem ressalva: os P1.1–P1.6
acima são dívida conhecida, com o "ON" coberto do MAIN OUTPUT
como o item mais visível e mais barato de corrigir numa rodada
futura, se o Gabriel cobrar. Sem push, nada corrigido por mim.
