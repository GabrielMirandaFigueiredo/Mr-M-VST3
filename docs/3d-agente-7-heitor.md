# 3D — Agente 7 (Heitor, juiz): fidelidade visual ao mockup Exemplo 1

Data: 27/12/2026. Julgamento, sem correção e sem push.

**Comparado lado a lado:** mockup Exemplo 1
(`docs/exemplos-visuais/media-generation-crie-um-exemplo-visual-de-inte-0-caa67b4a-9781-4ac9-9aa2-ac40c1844647.webp`,
1792×1152) contra `painel-v0.7.2-3d.png` (1280×860),
`painel-v0.7.2-3d-grande.png` (2048×1376),
`painel-v0.7.2-3d-knobs-teclado.png`, `painel-v0.7.2-3d-plaqueta.png`
e a candidata procedural `painel-v0.7.2-candidato.png` (1280×860).
**Régua:** `docs/3d-agente-5-dora.md`. Não cobrei os erros de IA do
mockup (serigrafia gibberish, azul saturado, rodas amarelas/largas,
rockers vermelhos do OUTPUT, parafusos prateados grandes, veio
"catedral"): nesses pontos, desviar do mockup na direção da Dora é
acerto, e foi julgado como acerto.

**Método:** abertura visual de todas as imagens + medições PIL
(medianas de cor em regiões comparáveis e varredura de coluna para a
geometria do teclado na versão grande). Números citados abaixo vêm
dessas medições ou da especificação da Dora.

---

## Veredito: REPROVADO — nota de fidelidade 5,5/10

Não é reprovação por gosto nem por distância geral: paleta, layout,
serigrafia correta e clima quente estão no caminho e, em vários
itens, perto da régua (ver "o que está certo"). Reprova porque **um
defeito de alinhamento grita na primeira olhada e quebra a ilusão
física do instrumento** — as teclas pretas flutuam sobre a faixa de
madeira e por cima da plaqueta (P0-1, medido abaixo) — e porque dois
controles clicáveis centrais, rodas e rockers, não se leem como o
objeto nem mostram estado (P0-2, P0-3). Para um plugin clicável,
estado ilegível é defeito funcional, não só estético.

A boa notícia: os P0 são localizados (coordenadas do teclado, sprite
das rodas, sprite/estado dos rockers). Não é caso de refazer a cena.
Corrigidos os três P0, o conjunto plausivelmente sobe para a faixa de
aprovação sem mexer no que já está certo.

**Comparação honesta com a candidata procedural:** ela é frontal e
chapada (sem a profundidade que o 3D promete), mas hoje é
**mais convincente no conjunto (6,0/10)** porque não tem nenhum erro
físico: pretas dentro do teclado, plaqueta inteira sobre a faixa,
rodas claras dentro de fendas, rockers com emenda central visível.
O 3D ganha em tom de madeira/painel e perde em tudo que é objeto.
Trocar a candidata pelo 3D no estado atual seria regressão visual.

---

## Evidência medida

| Item | Mockup / régua (Dora) | 3D medido | Candidata medida | Leitura |
|---|---|---|---|---|
| Faixa de madeira (mediana) | renderizado ~`#6F381B` | `#734021` | `#68442B` | 3D acerta o tom; candidata escura demais |
| Testeira (mediana) | face ~`#683216` | `#62361C` | `#846243` | 3D ok; candidata clara/lavada |
| Painel livre (mediana) | ~`#241D19` | `#27211A` | `#252423` | 3D acerta o preto quente |
| Tecla branca (mediana) | mockup `#FBECD8`; régua ~`#F0D9BC` | `#E3D8CA` | `#E9E0CB` | 3D cinzenta e apagada; candidata mais perto |
| Rocker azul (mediana) | alvo renderizado ~`#7E9CA8` (mockup `#6589A6` é erro) | `#798D8D` | `#6189A3` | 3D acerta a cor da régua; candidata saturada tipo mockup |
| Rocker laranja (mediana) | ~`#C5692E`, sem neon | `#B9521B` | `#E16B28` | 3D escuro/marrom demais; candidata neon demais |
| Roda (mediana) | creme claro em fenda preta | `#AEA08D` (tira cinzenta) | `#938E87` | ambas fracas; no 3D nem a fenda aparece |

**Geometria do teclado (varredura de coluna em
`painel-v0.7.2-3d-grande.png`, 2048×1376):** faixa de madeira
y≈648–836; topo das brancas y≈868; **topo das pretas y≈791** numa
coluna de tecla preta. Ou seja: as pretas começam **76 px acima do
topo das brancas** e **44 px dentro da faixa de madeira** (acima da
borda inferior dela), e cruzam a parte inferior da plaqueta (ver
`painel-v0.7.2-3d-plaqueta.png`: três pretas passam na frente do
"Versão: 0.7.2"). O comprimento da preta (~228 px contra ~352 px da
branca, ≈65%) está dentro da régua (60–65%) — **o tamanho está certo,
a posição está deslocada para cima** em ~22% do comprimento da
branca. No mockup e na candidata, o topo da preta fica abaixo da
faixa, junto ao fundo das brancas, com só a linha de sombra/feltro
atrás.

---

## Avaliação por item

**Perspectiva/gabinete.** O mockup é frontal-alto: vê-se o topo da
testeira, a faixa como superfície, o teclado de cima e as laterais
(cheeks) com profundidade e degrau. O 3D é quase ortográfico
frontal: cheeks viram tiras verticais finas nas bordas, sem degrau;
a testeira é uma tábua chapada que avança sobre o painel; o lábio
inferior vira um bloco alto e liso de madeira. Não há o fundo de
estúdio da régua (gradiente quente `#51443D`→`#2E2520`): sobram
filetes escuros nas laterais e a barra de presets ocupa o topo.
Lê-se "imagem de painel colada numa moldura", não "instrumento
fotografado". (P1)

**Madeira.** Tom é o melhor acerto do 3D (medido acima, colado na
régua). O problema é a superfície: veio borrado em bandas horizontais
suaves, sem poros, sem linhas de veio descontínuas, brilho em
gradiente uniforme de aerógrafo. De perto (grande), lê laminado/MDF
impresso, não nogueira acetinada. A candidata tem veio mais escuro e
contrastado — tom errado, matéria mais crível. (P1)

**Painel.** Preto quente correto e serigrafia legível na versão
grande. Chapado: sem a textura fina de powder-coat e quase sem
gradiente de luz da inclinação; os objetos parecem adesivos sobre
ele porque falta sombra de contato (ver Luz). (P2)

**Knobs.** Hierarquia de tamanhos certa (FREQUENCY maior, seletores
menores) e posição alinhada às escalas. Mas a tampa torneada virou
**domo perolado com brilho no centro**: lê olho/pérola, não alumínio
escovado radial com cone de luz deslocado (régua §4). O ponteiro do
seletor é uma **gota branca sobre a tampa**, não o braço triangular
fino que vai da tampa até a borda da saia; nos contínuos, o ponto
branco some no brilho central — a posição do knob fica ambígua, o
que num plugin é problema de leitura. Saia estriada invisível,
sombra projetada quase nula. (P1; ponteiro beira P0 de usabilidade,
mas a escala ao redor ainda orienta)

**Rockers.** Cor azul correta pela régua, laranja escuro demais
(medido). Forma: **retângulos chapados** com uma linha central
tímida — sem inclinação, sem metade saliente com highlight, sem
sombra na emenda. Consequência: **o estado ON/OFF não se lê**; todos
parecem iguais, ligados ou não. No mockup (e na candidata, com a
emenda bipartida) o estado é óbvio. GLIDE/DECAY saíram cinzentos
(régua: branco-creme `#E8E4DA`), POWER preto some no painel e o
piloto vermelho virou ponto rosa aceso. (P0 pelo estado ilegível)

**Teclado.** Além do deslocamento das pretas (P0-1): brancas são
retângulos chapados, sem lábio frontal, sem face frontal em sombra,
sem fio de luz na aresta — papel impresso, e cinzentas (medido).
Pretas são placas mates de topo plano com uma faixa frontal
marrom-cinza uniforme, sem chanfro/afunilamento nem especular quente
no topo; não projetam sombra sobre as brancas vizinhas. Contagem e
padrão (26 brancas/18 pretas, grupos 3-2 a partir da esquerda)
parecem corretos, e os vãos entre brancas são regulares — isso está
certo e não deve ser mexido. (P0 posição; P1 matéria/profundidade)

**Rodas.** Não se leem como rodas: são **tiras verticais cinzentas
estreitas** (`#AEA08D`), sem fenda preta profunda ao redor, sem
creme, sem estrias visíveis no tamanho normal — parecem faders
apagados. Os jacks de GLIDE/DECAY viraram borrões pretos sem aro
metálico. No mockup (descontado o amarelo/largura exagerados) e na
régua, é uma borda creme estreita saindo de uma fenda preta; na
candidata isso existe, ainda que simples. (P0)

**Plaqueta + versão.** Nome "Mr.M" é intencional e está mantido,
correto. Mas a plaqueta está alta demais em relação à faixa (ocupa
~3/4 da altura dela, com o "Versão: 0.7.2" grande embaixo do nome) e,
pelo P0-1, as pretas passam na frente dela — fisicamente impossível
e é o detalhe que mais denuncia montagem. No mockup ela é menor,
inteira sobre a faixa, sem versão. Parafusos nos cantos ok.
(P0 enquanto houver sobreposição; P1 pelo tamanho/versão)

**Serigrafia.** Correta, sem nenhum gibberish do mockup, alinhada em
colunas, símbolos de waveform e escalas legíveis na grande — acerto
pleno e o maior avanço sobre o mockup. Ressalvas: o título "FILTER"
está **encostado/cortado na borda superior** do painel, sob a sombra
da testeira; os títulos de seção (CONTROLLERS, OSCILLATOR BANK…)
sentam sobre a borda inferior do painel; "OSCILLATOR-1 / FREQUENCY"
sobre o espaço vazio confunde (o OSC-1 não tem FREQUENCY — o rótulo
deveria ser só o nome da seção ou sair o "FREQUENCY"); no tamanho
normal (1280) os "ON" e numerais ficam no limite da legibilidade,
aceitável para plugin redimensionável. (P1 FILTER; P2 resto)

**Luz/sombras/vinheta.** O clima quente está presente na paleta, mas
a luz não modela: sombras projetadas curtas e macias para
baixo-direita (assinatura do mockup, régua §8) estão praticamente
ausentes sob knobs, rockers, pretas e plaqueta; sem AO nas junções,
tudo flutua sobre o fundo. Vinheta só nas bordas extremas. É a
principal razão do ar de "render barato" apesar das cores certas.
(P1)

**Barra de presets.** Não existe no mockup; como necessidade de
plugin, está discreta e integrada ao tom da madeira. Botões chapados
cinza-escuros, rótulo "PRESETS" apagado demais e mistura de idiomas
("Salvar/Excluir/Exportar/Importar" ao lado de "Check for Updates").
Não reprova nada; é acabamento. (P2)

**Conjunto "estúdio anos 70".** A intenção está lá: nogueira escura,
preto quente, laranja/azul-creme, teclado de marfim. Mas o conjunto
não fecha porque os objetos não têm peso: teclado deslocado, rodas
que não são rodas, rockers-adesivo e ausência de sombra. Hoje ele
evoca o mockup à distância (miniatura) e se desfaz ao olhar de
perto — o inverso do que se quer num painel que o usuário encara
por horas.

---

## P0 — impede aprovação

1. **Teclas pretas deslocadas para cima, sobre a faixa e a
   plaqueta.** Local: todo o teclado; evidência medida acima (76 px
   acima do topo das brancas na grande; `3d-plaqueta.png` mostra
   pretas na frente do "Versão: 0.7.2"). Correção: descer o conjunto
   das pretas até o topo ficar junto ao fundo das brancas, abaixo da
   borda inferior da faixa, mantendo o comprimento atual (~65% da
   branca, já certo) e deixando só a linha fina de sombra/feltro
   atrás; conferir que nenhuma preta cruza a plaqueta. Quem: **Ciro**
   (coordenadas/integração no editor); se a origem for a geometria do
   asset, **Otto**.
2. **Rodas pitch/mod ilegíveis como rodas.** Local: painel esquerdo,
   PITCH/MOD. Correção: fenda preta profunda e bem delimitada +
   borda da roda branco-creme (albedo `#E9E6DC`, régua §6) com
   estrias finas visíveis e ponto de referência; largura da face
   ~9–10% do painel esquerdo; jacks com aro metálico e furo. Quem:
   **Vera** (sprite), **Ciro** (posicionamento/fenda no fundo).
3. **Rockers sem volume e sem estado legível.** Local: MIXER
   (azuis), MODIFIERS/CONTROLLERS (laranjas), WHITE/PINK, GLIDE/
   DECAY, POWER. Correção: corpo com inclinação — metade saliente
   com highlight suave, metade rente em sombra, emenda central com
   sombra fina — e os dois estados visivelmente diferentes à
   distância de uso; GLIDE/DECAY em branco-creme, não cinza; laranja
   clarear de `#B9521B` para a faixa de `#C5692E` renderizado. Quem:
   **Vera**.

## P1 — afasta do mockup, corrigir no mesmo ciclo

4. **Tampa dos knobs perolada e ponteiro em gota.** Local: todos os
   knobs, pior nos seletores RANGE/WAVEFORM. Correção: cone de luz
   de alumínio escovado radial com ápice no centro e quadrante claro
   deslocado (variando ±15° por knob), braço ponteiro triangular
   fino até a borda da saia no seletor, ponto branco visível fora do
   brilho central no contínuo/FREQUENCY, sombra curta para
   baixo-direita. Quem: **Vera**.
5. **Teclas sem profundidade e brancas cinzentas.** Local: teclado.
   Correção: brancas de `#E3D8CA` para a faixa renderizada
   `#F0D9BC`, com lábio/face frontal em sombra e fio de luz na
   aresta; pretas com chanfro, afunilamento, especular quente no
   topo e sombra curta sobre as brancas. Quem: **Otto** (geometria)
   + **Luzia** (material/luz).
6. **Madeira de aerógrafo.** Local: faixa, testeira, lábio (tom já
   certo — não mexer na cor). Correção: veio reto calmo com linhas
   descontínuas e poros, sheen acetinado largo em vez de gradiente
   uniforme. Quem: **Luzia**.
7. **Sem sombra modelando; sem fundo de estúdio.** Local: cena
   inteira. Correção: sombras projetadas curtas/macias para
   baixo-direita + AO nas junções (base dos knobs, fendas, plaqueta,
   fundo das teclas) e fundo radial quente com vinheta da régua §8
   onde a janela mostrar fundo. Quem: **Luzia**, integração **Ciro**.
8. **Perspectiva chapada / gabinete sem degrau.** Local: cheeks,
   testeira, lábio inferior. Correção: recuperar profundidade
   lateral com o degrau do perfil, topo da testeira pegando luz e
   lábio mais fino/recuado, na medida em que o layout clicável
   permitir (não deformar controles para isso). Quem: **Otto** +
   **Ciro**.
9. **Plaqueta alta, com versão grande.** Local: faixa, direita.
   Correção: reduzir altura (nome como elemento principal; versão
   menor ou fora da plaqueta), inteira sobre a faixa com margem,
   sombra curta. Quem: **Ciro** (tamanho/posição), **Vera/Luzia**
   (acabamento).
10. **"FILTER" cortado na borda superior do painel.** Local:
    MODIFIERS, topo. Correção: descer o título para dentro do
    painel com a mesma margem dos demais títulos. Quem: **Ciro**.

## P2 — acabamento

11. Barra de presets: unificar idioma dos botões e dar contraste ao
    rótulo "PRESETS". Quem: **Ciro**.
12. Serigrafia: tirar o "FREQUENCY" sob "OSCILLATOR-1" (espaço vazio
    intencional) e subir os títulos de seção da borda inferior.
    Quem: **Ciro**.
13. Painel: textura fina de powder-coat e gradiente suave da
    inclinação. Quem: **Luzia**.
14. Piloto do POWER: lente vermelha escura com glow mínimo, não
    ponto rosa; OVERLOAD apagado quase preto (já quase lá). Quem:
    **Vera**.

---

## O que está certo — não mexer

- Tom da madeira da faixa/testeira e preto quente do painel,
  medidos colados na régua.
- Azul dos rockers pálido acinzentado (corrigiu o erro do mockup na
  direção certa) e OUTPUT vintage (MAIN OUTPUT/A-440 azuis, PHONES,
  sem rockers vermelhos).
- Serigrafia correta, alinhada e completa; escalas e waveforms
  legíveis na grande.
- Layout das colunas, hierarquia de tamanho dos knobs, contagem/
  padrão das teclas e comprimento das pretas.
- Barra de presets discreta e integrada; plaqueta "Mr.M" mantida.

## Critério para re-julgamento

Reaprovo quando, nas mesmas quatro imagens: (a) nenhuma tecla preta
cruzar a faixa nem a plaqueta; (b) rodas se lerem como rodas creme
em fenda preta no tamanho normal; (c) estado de cada rocker for
legível sem zoom. Os P1 decidem se a nota passa de ~7 para perto do
mockup; sem os P0 resolvidos, continua reprovado por mais que o
resto melhore.

---

## Ciclo 2 — reavaliação (27/12/2026, imagens regeneradas 13:52 UTC)

**Comparado:** mesmo mockup Exemplo 1 e mesma régua (Dora) contra os
novos `painel-v0.7.2-3d.png` (1280×860), `-grande.png` (2048×1376),
`-pequeno.png` (832×559), `-knobs-teclado.png` e `-plaqueta.png`.
Método: abertura visual das cinco + medições PIL na grande
(medianas e varredura de coluna/linha). Sem correção, sem push.

### Veredito do ciclo 2: APROVADO — nota de fidelidade 7,5/10

Os três critérios de re-julgamento do ciclo 1 foram atendidos no
essencial: nenhuma preta cruza faixa/plaqueta, as rodas se leem como
rodas creme em fenda preta no tamanho normal e os rockers ganharam
volume/estado (com a ressalva dos azuis, abaixo, rebaixada a P1).
O conjunto agora evoca o mockup também de perto, não só em
miniatura. Não é 9: perspectiva ainda frontal, tampa dos knobs
ainda perolada, madeira ainda lisa e plaqueta ainda grande — são
os P1 que separam "aprovado" de "perto do mockup". No pequeno
(832×559) o conjunto se mantém legível; serigrafia fina some, o que
é esperado nessa escala.

### Evidência medida (ciclo 1 → ciclo 2, grande)

| Item | Alvo (Dora) | Ciclo 1 | Ciclo 2 | Leitura |
|---|---|---|---|---|
| Faixa de madeira | ~`#6F381B` | `#734021` | `#693A1D` | ok, um tico escura |
| Testeira | ~`#683216` | `#62361C` | `#60320F` | escureceu; aceitável |
| Painel livre | ~`#241D19` | `#27211A` | `#2B2219` | preto quente ok |
| Tecla branca | ~`#F0D9BC` | `#E3D8CA` | `#EEDDCB` (esq.) a `#DCC5AF` (centro, gradiente) | fechou; gradiente forte |
| Rocker azul | ~`#7E9CA8` | `#798D8D` | `#83969A` | cor fechou |
| Rocker laranja | ~`#C5692E` | `#B9521B` | `#C5612E` | fechou, colado no alvo |
| GLIDE/DECAY | branco-creme | cinzento | `#CBC0B3` | fechou |
| Roda PITCH | creme em fenda preta | `#AEA08D` sem fenda | centro `#C8B9A7`, fenda `#2B221A` | fechou |

**Geometria do teclado (grande, 2048×1376):** faixa de madeira
y≈645–831; faixa de sombra atrás das teclas y≈832–873; topo das
brancas y≈874; frente das pretas y≈1081; plaqueta y≈670–811,
inteira sobre a faixa, com madeira visível abaixo dela. Em y=880
há 18 corridas escuras de ~27 px (as 18 pretas), nenhuma acima da
faixa. O topo exato da preta some dentro da faixa de sombra — que
está alta demais (42 px; a régua pede linha fina de 2–4 mm) e
engole o chanfro traseiro das pretas (novo P1 abaixo).

**Estado dos rockers (luminância mediana, metade sup. × inf.):**
laranja 143 × 106 e GLIDE 193 × 171 — inclinação legível sem zoom.
Azul 147 × 143 — diferença quase nula; o estado do azul se lê só
pela emenda/sombra, não pela inclinação. Limitação da evidência:
todas as imagens mostram um único estado por rocker; a diferença
ON × OFF não é verificável sem uma captura nos dois estados.

**Rodas:** face clara de ~19 px na grande contra ~220 px de painel
esquerdo (≈8,6%, régua 9–10%), estrias visíveis no normal, fenda
preta delimitada, jacks com aro e furo. Fechou.

### P0 do ciclo 1 — fechou / parcial / aberto

1. **Pretas sobre faixa/plaqueta — FECHOU.** Medido acima;
   `3d-plaqueta.png` mostra a plaqueta livre e as pretas abaixo da
   faixa. Resta só a faixa de sombra alta (P1).
2. **Rodas ilegíveis — FECHOU.** Creme, fenda, estrias e jacks com
   aro presentes no tamanho normal e no pequeno.
3. **Rockers sem volume/estado — FECHOU no essencial, parcial nos
   azuis.** Laranja/branco com inclinação e cores corrigidas
   (medido); azul com cor certa mas Δluminância 4 entre metades.
   Rebaixo o resíduo a P1 porque o objeto e a emenda se leem; não
   bloqueia mais a aprovação.

### P1 do ciclo 1 — fechou / parcial / aberto

4. **Tampa perolada/ponteiro em gota — PARCIAL.** O seletor ganhou
   braço ponteiro fino legível (RANGE/WAVEFORM no crop) e o brilho
   saiu do centro; mas a tampa contínua/FREQUENCY continua domo
   perolado sem cone de alumínio escovado e o ponto branco do
   contínuo segue discreto demais. Quem: **Vera**.
5. **Teclas sem profundidade/brancas cinzentas — PARCIAL.** Cor
   fechou (medido), há gradiente e sombra entre teclas; pretas
   ainda são placas de topo plano sem chanfro/especular quente e a
   face frontal das brancas é só um fio. Quem: **Otto/Luzia**.
6. **Madeira de aerógrafo — PARCIAL.** Veio horizontal com linhas
   agora visível e tom certo; superfície ainda lisa, sem poros,
   sheen em gradiente uniforme (desvio de luminância na faixa
   σ≈4–6/255 por linha — veio calmo demais). Quem: **Luzia**.
7. **Sem sombra/fundo de estúdio — PARCIAL (quase fechou).**
   Sombras de contato/projetadas sob knobs, rockers e plaqueta
   presentes e na direção certa; fundo continua filete escuro, sem
   o gradiente quente `#51443D`→`#2E2520` da régua. Quem:
   **Luzia/Ciro**.
8. **Perspectiva chapada/gabinete — PARCIAL.** Cheeks e lábio
   ganharam alguma profundidade e a testeira pega luz no topo, mas
   a vista segue quase ortográfica frontal contra o frontal-alto do
   mockup. Quem: **Otto/Ciro** (sem deformar controles).
9. **Plaqueta alta com versão grande — ABERTO.** Continua ocupando
   ~3/4 da altura da faixa (141 de 187 px na grande) com
   "Versão: 0.7.2" embaixo do nome; só a sobreposição (P0) sumiu.
   Quem: **Ciro**.
10. **"FILTER" cortado — FECHOU com ressalva.** "FILTER EMPHASIS" e
    "CUTOFF FREQUENCY" legíveis dentro do painel; a margem superior
    segue apertada contra a sombra da testeira. Quem: **Ciro** (P2).

### P2 do ciclo 1

11. **Barra de presets — FECHOU.** Idioma unificado ("Verificar
    atualizações") e "PRESETS" com contraste.
12. **Serigrafia — ABERTO.** "OSCILLATOR-1 / FREQUENCY" sobre o
    espaço vazio continua; títulos de seção ainda sentam na borda
    inferior do painel. Quem: **Ciro**.
13. **Textura do painel — PARCIAL.** Gradiente de inclinação
    presente; powder-coat fino ainda não se lê de perto.
14. **Piloto POWER/OVERLOAD — FECHOU.** Lente vermelha escura sem
    ponto rosa; OVERLOAD apagado quase preto.

### P0/P1/P2 restantes (acionáveis)

- **P0: nenhum.**
- **P1-a. Estado dos rockers azuis** (MIXER, WHITE/PINK, MAIN
  OUTPUT, A-440): aumentar o contraste de inclinação para a faixa
  dos laranjas (Δluminância entre metades ≥25) e entregar captura
  com rockers nos dois estados para verificação. Quem: **Vera**
  (sprite), **Ciro** (captura).
- **P1-b. Faixa de sombra atrás do teclado alta demais** (42 px na
  grande): reduzir para linha fina, revelando o topo/chanfro
  traseiro das pretas, sem voltar a cruzar a faixa. Quem:
  **Ciro/Otto**.
- **P1-c. Tampa dos knobs contínuos/FREQUENCY** ainda perolada:
  cone de alumínio escovado radial + ponto branco fora do brilho
  (item 4). Quem: **Vera**.
- **P1-d. Plaqueta** menor, versão menor ou fora dela (item 9).
  Quem: **Ciro**.
- **P1-e. Fundo de estúdio quente + perspectiva** (itens 7–8), na
  medida do layout clicável. Quem: **Luzia/Otto/Ciro**.
- **P2:** tirar "FREQUENCY" sob OSCILLATOR-1 e subir títulos de
  seção (item 12); margem superior de MODIFIERS (item 10);
  powder-coat (item 13); poros/veio da madeira (item 6, se sobrar
  fôlego — é o que mais separa de perto).

### O que está certo — não mexer

Cores medidas de laranja/azul/brancas/painel, rodas e fendas,
posição do teclado, serigrafia correta, hierarquia dos knobs,
contagem/padrão das teclas, OUTPUT vintage sem rockers vermelhos,
barra de presets e plaqueta "Mr.M" (nome; tamanho é o P1-d).

---

## Ciclo 3 — reavaliação (27/12/2026, imagens regeneradas 16:37)

**Comparado:** mesmo mockup Exemplo 1 e mesma régua (Dora) contra os
novos `painel-v0.7.2-3d.png`, `-grande.png` (2048×1376),
`-pequeno.png`, `-knobs-teclado.png`, `-plaqueta.png` e o novo
`-switches.png` (crop MIXER/MODIFIERS/OUTPUT + MODE + GLIDE/DECAY/
rodas). Método: abertura visual das seis + medições PIL na grande.
Sem correção, sem push. Erros de IA do mockup seguem não cobrados.

### Veredito do ciclo 3: APROVADO — nota de fidelidade 8,0/10

Subiu meio ponto sobre o ciclo 2 (7,5): os três P1 mensuráveis que
eu tinha deixado — estado dos azuis, faixa de sombra do teclado e
tamanho da plaqueta — melhoraram de forma verificável (abaixo), sem
regressão estrutural. Não passa de 8 porque o que resta é justamente
o acabamento fino que separa de perto: tampa dos knobs ainda domo
perolado, perspectiva ainda frontal sem fundo de estúdio, madeira
ainda lisa e GLIDE/DECAY desproporcionais. No pequeno o conjunto se
mantém legível e o estado dos rockers se lê pela emenda.

### Evidência medida (ciclo 2 → ciclo 3, grande)

| Item | Alvo (Dora) | Ciclo 2 | Ciclo 3 | Leitura |
|---|---|---|---|---|
| Faixa de madeira | ~`#6F381B` | `#693A1D` | `#6D3C1C` | colado no alvo |
| Painel livre | ~`#241D19` | `#2B2219` | `#271E17` | preto quente ok |
| Tecla branca (centro) | ~`#F0D9BC` | `#DCC5AF`–`#EEDDCB` | `#ECD7C2` | fechou, gradiente domado |
| Rocker azul (mediana) | ~`#7E9CA8` | `#83969A` | `#8C9E9B` | pálido certo, um tico cinza |
| Rocker laranja | ~`#C5692E` | `#C5612E` | `#C85B2D` | fechou |
| Fundo (canto/lateral) | `#51443D`→`#2E2520` | filete escuro | `#2F231B` / `#362A20` | canto ok; sem halo central claro |

**Estado dos rockers (luminância mediana, metade esq. × dir. — a
inclinação agora é lateral, emenda vertical, visível no
`-switches.png`):** azul 137 × 152 (**Δ15**, era Δ4 entre metades no
ciclo 2); laranja 117 × 84 (Δ33). O azul ainda não atinge o Δ≥25
que pedi, mas emenda + Δ15 tornam o estado legível sem zoom, inclusive
no pequeno. Rebaixo o resíduo a P2. Ressalva de evidência mantida:
segue havendo um único estado por rocker nas imagens; ON × OFF não
foi demonstrado lado a lado.

**Teclado:** faixa y≈645–841; topo das brancas y≈841; topo das
pretas y≈850 (9 px abaixo do topo das brancas, nenhuma sobre a
faixa/plaqueta — 18 pretas de ~32 px em y=880); faixa de sombra
atrás das teclas **~19 px** (y≈851–869), contra 42 px no ciclo 2.
Melhorou pela metade; ainda lê como tira preta contínua atrás das
brancas no crop da plaqueta, mais grossa que a linha fina de feltro
da régua (2–4 mm), mas não engole mais o topo das pretas.

**Plaqueta:** y≈665–795 ≈ 130 px sobre faixa de ~196 px (**~66%**,
era ~75%), inteira sobre a madeira com margem embaixo. "Versão:
0.7.2" continua sob o nome, em tamanho menor que o ciclo 1 mas ainda
presente. Parcial.

**Madeira:** tom fechou (acima); desvio de luminância por linha na
faixa σ≈4–8/255 — veio calmo demais, sem poros; de perto (grande,
crop knobs-teclado) as bandas onduladas leem laminado impresso, não
nogueira acetinada. Sem mudança material desde o ciclo 2.

### P1 do ciclo 2 — fechou / parcial / aberto

- **P1-a. Estado dos azuis — PARCIAL→P2.** Δ4→Δ15 + emenda vertical
  clara no `-switches.png`; estado legível. Falta só a captura nos
  dois estados e, se sobrar fôlego, Δ≥25. Quem: **Vera/Ciro**.
- **P1-b. Faixa de sombra do teclado — PARCIAL.** 42→~19 px; topo
  das pretas liberado. Ainda é tira, não linha de feltro. Quem:
  **Ciro/Otto** (P2 agora).
- **P1-c. Tampa dos knobs contínuos/FREQUENCY — ABERTO.** Domo
  perolado com brilho central persiste em todos os crops; seletor
  mantém braço fino legível e o ponto branco do contínuo aparece na
  saia (switches), mas não há cone de alumínio escovado radial.
  É hoje o item que mais denuncia CGI de perto. Quem: **Vera**.
- **P1-d. Plaqueta — PARCIAL.** 75%→66% da faixa; versão menor mas
  presente. Quem: **Ciro**.
- **P1-e. Fundo de estúdio + perspectiva — ABERTO.** Fundo segue
  filete escuro (`#2F231B`–`#362A20`, sem o centro `#51443D`),
  cheeks tiras verticais sem degrau, vista quase ortográfica contra
  o frontal-alto do mockup. Quem: **Luzia/Otto/Ciro**.

### Regressões / itens novos do ciclo 3

- **GLIDE/DECAY desproporcionais (novo P1).** No `-switches.png` e
  no crop knobs-teclado, os rockers branco-creme são blocos largos
  encostados/cortados na borda direita do painel esquerdo, sobre a
  fenda da roda MOD — muito maiores que os do mockup/régua
  (~26–28×10–11 mm) e com os "ON" parcialmente sob o bloco. Cor
  fechou; tamanho/posição, não. Jacks ao lado viraram ovais pretos
  sem aro metálico legível. Quem: **Vera** (sprite/escala),
  **Ciro** (posição).
- **Piloto POWER voltou a ponto vermelho saturado (P2, regressão).**
  No ciclo 2 era lente escura; agora é LED vermelho vivo no
  `-switches.png` e no painel normal. OVERLOAD segue apagado, ok.
  Quem: **Vera**.
- **Cheeks com banding horizontal (P2).** Faixas claras horizontais
  nas laterais (visível à esquerda no crop knobs-teclado) leem
  degrau de textura, não perfil de madeira. Quem: **Otto/Luzia**.
- Sem regressão em: posição/contagem das teclas, rodas creme em
  fenda (estrias visíveis no switches), cores medidas, serigrafia
  (persiste o "OSCILLATOR-1 / FREQUENCY" sobre o vazio e títulos de
  seção na borda inferior — P2 do ciclo 2, aberto), barra de
  presets, OUTPUT vintage sem vermelhos.

### P0/P1/P2 restantes (acionáveis)

- **P0: nenhum.**
- **P1-1. Tampa dos knobs** — cone de alumínio escovado radial +
  brilho fora do centro (P1-c). Quem: **Vera**.
- **P1-2. GLIDE/DECAY** — reduzir à escala da régua, desencostar da
  borda, liberar os "ON"; aro metálico nos jacks. Quem:
  **Vera/Ciro**.
- **P1-3. Fundo de estúdio quente + profundidade do gabinete**
  (P1-e), na medida do layout clicável. Quem: **Luzia/Otto/Ciro**.
- **P2:** Δ de inclinação dos azuis ≥25 + captura ON×OFF (P1-a);
  linha de feltro fina atrás das teclas (P1-b); plaqueta menor/
  versão fora (P1-d); piloto POWER escuro; banding das cheeks;
  tirar "FREQUENCY" sob OSCILLATOR-1 e subir títulos de seção;
  poros/veio da madeira; pretas com chanfro/especular quente e
  face frontal das brancas (parcial desde o ciclo 2).

### O que está certo — não mexer

Cores medidas (madeira, painel, brancas, laranja, azul pálido),
posição e padrão do teclado, rodas e fendas, emenda/estado dos
rockers, serigrafia correta, hierarquia dos knobs, OUTPUT vintage,
barra de presets, nome "Mr.M" na plaqueta.

---

## Ciclo 4 — reavaliação (27/12/2026, imagens regeneradas ~19:59–20:00)

**Critérios explícitos do Gabriel (régua deste ciclo, acima do
mockup):** (1) knobs com os relevos das fotos — contínuo facetado,
seletor chicken-head, linha branca; (2) switches com sombra
denunciando ON/OFF de forma inequívoca; (3) iluminação
cinematográfica intencional; (4) MODE aceso/apagado, sem relevo de
rocker. **Comparado:** mockup Exemplo 1 + fotos da media_library
`image-ae07bcca` (chicken-head: saia cônica larga, bico alto com
linha branca descendo a frente do bico até a borda da saia, tampa
de alumínio escovado pequena, preto brilhante com facetas duras),
`image-e530dc5c` (contínuo: saia facetada/lobulada, tampa concêntrica
escovada, linha branca embutida em sulco descendo a lateral até a
saia, sombra projetada), `image-a1b14abd` e `image-d6783c60`
(rocker laranja: cunha alta, uma ponta erguida e a outra afundada
na fenda, sombra profunda na fenda/sob a ponta erguida — o estado
se lê pela silhueta), `image-13ccb98a` (os dois tipos de knob +
rockers vermelhos com ponta erguida sob luz lateral dramática) e
`image-3bdc8d7d` (Minimoog real frontal) contra
`painel-v0.7.2-3d.png` (1280×860), `-grande`, `-pequeno`, `-knobs.png`
(928×992, crop OSCILLATOR BANK), `-switches.png` (1568×1129, dois
estados lado a lado + MODE + GLIDE/DECAY/rodas) e `-plaqueta`/
`-knobs-teclado`. Método: abertura visual + medição PIL pontual no
MODE. Sem correção, sem push. Erros de IA do mockup seguem não
cobrados; onde foto e mockup divergem, vale a foto.

### Veredito do ciclo 4: REPROVADO pelos critérios do Gabriel — nota 7,0/10

Não é regressão: contra a régua do ciclo 3 (mockup/Dora) o painel
segue no nível aprovado (8,0) e o MODE, critério novo, passa com
folga. Reprova porque a régua subiu para as fotos e dois dos
quatro critérios explícitos não se cumprem: **o ON/OFF dos switches
não é inequívoco** (não há ponta erguida, fenda nem sombra que
denuncie o estado — é o mesmo rocker-pílula com sombreamento
sutilmente invertido) e **a linha branca dos knobs não existe como
nas fotos** (no contínuo é um tiquezinho na borda da saia; no
seletor, um fio na ponta do bico), com o chicken-head ainda lendo
"knob genérico com ponteiro" no tamanho normal. Iluminação é
intencional e quente, mas difusa/frontal — cinematográfica só em
parte. MODE aceso/apagado é o critério plenamente atendido.

### Critério a critério

**1. Knobs — PARCIAL (relevo presente, linha branca ausente).**
Contínuo/FREQUENCY (`-knobs.png`): a saia facetada/lobulada da foto
`e530dc5c` agora existe e a tampa ganhou círculos concêntricos —
avanço real sobre o domo liso dos ciclos 1–3. Mas a tampa segue
domo perolado com gradiente radial suave (a foto é disco plano de
alumínio escovado com cone de luz duro) e a **linha branca é só um
tique na borda superior da saia**, invisível no tamanho normal; na
foto ela desce em sulco pela lateral facetada até a saia — é ela
que marca a posição. Seletor RANGE/WAVEFORM: há um bico triangular,
mas estreito e curto sobre disco plano, sem a saia cônica larga e
brilhante nem o bico alto da foto `ae07bcca`; a linha branca é um
fio na ponta do bico, não a faixa que desce a frente dele. No
painel normal, seletor e contínuo quase se confundem — nas fotos
(`13ccb98a`) são objetos inconfundíveis. Sombra sob os knobs existe
e está na direção certa, porém macia/curta demais para o relevo
prometido.

**2. Switches ON/OFF — NÃO CUMPRE (P0).** O `-switches.png` traz
enfim os dois estados lado a lado (a captura que eu pedia desde o
ciclo 2) — e é ela que condena: azuis do MIXER, laranjas
FILTER/KEYBOARD, WHITE/PINK vertical e OSC.3 CONTROL são pílulas
arredondadas **sem fenda, sem ponta erguida/afundada e sem sombra
projetada**; entre os dois estados muda só um sombreamento interno
discreto, que exige comparar os dois lados para perceber. Contra
`a1b14abd`/`d6783c60`/`13ccb98a`, onde a cunha erguida projeta
sombra na fenda e o estado se lê pela silhueta a qualquer distância,
aqui um switch isolado não denuncia ON nem OFF — exatamente o que
o critério proíbe. GLIDE/DECAY seguem blocos branco-creme largos
encostados na borda, com "ON" parcialmente sob o bloco (P1 do
ciclo 3, aberto); jacks sem aro metálico legível.

**3. Iluminação cinematográfica — PARCIAL.** Há intenção: vinheta
quente, gradiente no painel, sheen na madeira, sombras de contato
sob knobs/plaqueta, teclado com gradiente — o clima "estúdio anos
70" do mockup está presente e melhor que nos ciclos 1–2. Mas a luz
é difusa e frontal, sem a direção lateral rasante das fotos
(`13ccb98a`, `a1b14abd`) que cria faceta clara/escura nos knobs e
sombra longa dos rockers; sem ela, os relevos do critério 1 e a
sombra do critério 2 não têm como aparecer. Perspectiva segue quase
ortográfica, cheeks em tiras, sem o fundo de estúdio com halo
central da régua. Ou seja: a iluminação atual **esconde** justamente
o que os critérios 1–2 pedem para mostrar.

**4. MODE — CUMPRE.** Botões planos, sem nenhum relevo de rocker;
aceso laranja saturado com texto branco contra apagado quase preto
com texto cinza, inequívoco no normal, no pequeno e nos dois
estados do `-switches.png` (MONO aceso × UNISON aceso). Medido
(mediana PIL): aceso ≈ `#E49B79`, apagado ≈ `#362E27`. É o modelo
de legibilidade que falta aos switches. Não mexer.

**Restante (sem mudança material desde o ciclo 3):** cores medidas,
posição/padrão do teclado, rodas creme em fenda, serigrafia correta
(persiste "OSCILLATOR-1 / FREQUENCY" sobre o vazio e títulos na
borda inferior), plaqueta ainda grande com "Versão: 0.7.2", madeira
lisa sem poros, piloto POWER vermelho saturado, barra de presets ok.

### P0 — impede aprovação pelos critérios do Gabriel

1. **Switches sem estado inequívoco.** Local: MIXER (azuis),
   FILTER MODULATION/KEYBOARD CONTROL/OSCILLATOR MODULATION/OSC.3
   CONTROL (laranjas), WHITE/PINK, MAIN OUTPUT/A-440, POWER.
   Correção: cunha tipo foto — ponta erguida com face clara, ponta
   afundada em fenda escura, sombra projetada da ponta erguida sobre
   a fenda/painel, invertendo com o estado; teste de aceitação: um
   switch isolado, sem o par ao lado e sem zoom, denuncia ON/OFF.
   Quem: **Vera** (sprite/geometria), **Luzia** (sombra).
2. **Linha branca dos knobs ausente como nas fotos.** Local: todos.
   Correção: contínuo — faixa branca em sulco descendo a lateral
   facetada até a borda da saia (foto `e530dc5c`), visível no
   tamanho normal; seletor — faixa branca descendo a frente do bico
   até a saia (foto `ae07bcca`). Quem: **Vera**.

### P1 — afasta das fotos, corrigir no mesmo ciclo

3. **Chicken-head subdimensionado.** Bico mais alto/largo, saia
   cônica larga e brilhante, tampa de alumínio menor e plana;
   seletor inconfundível com o contínuo no tamanho normal
   (`13ccb98a`). Quem: **Vera/Otto**.
4. **Tampa do contínuo ainda domo perolado.** Disco plano de
   alumínio escovado concêntrico com cone de luz duro e facetas da
   saia com claro/escuro marcados, não gradiente suave. Quem:
   **Vera/Luzia**.
5. **Luz difusa frontal.** Direção lateral intencional (uma fonte
   dominante) gerando facetas nos knobs e sombras projetadas dos
   switches/knobs; fundo de estúdio quente com halo. Quem:
   **Luzia**, integração **Ciro**.
6. **GLIDE/DECAY largos encostados na borda**, "ON" sob o bloco,
   jacks sem aro (aberto desde o ciclo 3). Quem: **Vera/Ciro**.

### P2 — acabamento

7. Plaqueta menor, versão menor/fora; tirar "FREQUENCY" sob
   OSCILLATOR-1 e subir títulos de seção; piloto POWER como lente
   escura; poros/veio da madeira; pretas com chanfro/especular
   quente e face frontal das brancas; banding das cheeks. Quem:
   **Ciro/Vera/Luzia/Otto**.

### O que está certo — não mexer

MODE aceso/apagado (critério 4, medido), saia facetada e tampa
concêntrica do contínuo (base do critério 1), cores, teclado,
rodas/fendas, serigrafia, hierarquia dos knobs, OUTPUT vintage sem
vermelhos, barra de presets, nome "Mr.M".

### Critério para re-julgamento

Aprovo quando, nas mesmas imagens: (a) um switch isolado denunciar
ON/OFF pela sombra/silhueta sem zoom e sem par de comparação;
(b) a linha branca descer a lateral do contínuo e a frente do
chicken-head, legível no tamanho normal; (c) a luz tiver direção
lateral visível nas facetas e sombras. MODE já cumpre e não deve
regredir. Cumpridos (a)–(c), a nota plausível é 8,5+; sem (a) e
(b), continua reprovado pelos critérios do Gabriel, por mais que o
conjunto agrade contra o mockup.

---

## Ciclo 5 — julgamento por tarefa (27/12/2026)

Regra nova do Gabriel: julgamento por frente concluída, não do conjunto.
Fora de julgamento: knobs e MODE (aprovados pelo Gabriel) e switches da
Vera (ainda em produção). Sem correção, sem push. Comparado:
`docs/3d-rodas-ciclo5-antes-depois.png`,
`docs/3d-fundo-ciclo5-antes-depois.png`, `docs/3d-fundo-preview.png`,
estado aprovado `.backup-ciclo4-aprovado/painel-v0.7.2-3d.png` e mockup
Exemplo 1. Medições próprias (PIL, medianas, caixas da cena 1280×824)
sobre o fundo do backup ciclo 4 × preview ciclo 5.

### 1. Rodas pitch/mod em perspectiva (Otto) — APROVADO, 9,0/10

Assentou e casou com a fenda. No "antes" o defeito do feedback do
Gabriel é visível sem zoom: vãos em cunha — topo encostado à esquerda
com triângulo preto largo à direita, embaixo o inverso; a roda reta
denunciava montagem sobre a cavidade inclinada (~4°). No "depois"
(shear −0,065, sem rotação) os vãos laterais correm **paralelos** dos
dois lados ao longo de todo o curso, nas duas rodas; as extremidades
afundam no escuro da fenda e as estrias seguem horizontais, como pede
a projeção da placa — a roda lê como peça dentro do buraco, não como
adesivo torto. Os números do Otto conferem com a imagem: vãos L/R
2–5 px de cena com variação ≤1 px ao longo do curso (antes: −1 a 8 px,
invertendo). Desenho aprovado intacto (creme, estrias, tamanho).

Condição de integração (não é reprovação da frente, é o que falta para
o aprovado aparecer no plugin): o "depois" já inclui o centro **+1,3 px
lógico em x** que o Ciro ainda precisa aplicar (pitch 80→81,3, mod
140→141,3), o ponto de referência acompanhando o shear
(`dotX = centreX − 0,070 × (dotY − centreY)`) e o hit-test inclinado.
Sem o +1,3 px a roda fica ~1,2 px de cena à esquerda do centro da
fenda — desalinhamento fino, não o "torto" original, mas o julgamento
acima vale para a composição com o deslocamento. Nada a ajustar na
cavidade do fundo.

### 2. Iluminação mais visível/artística (Luzia) — APROVADO, 8,0/10

Luz intencional percebível, sem lavar. Contra o estado aprovado, o
"depois" tem desenho de luz legível: poça quente cima-esquerda no
backdrop, queda para o canto inferior-direito, painel com direção
esquerda→direita e topo sombreado sob a testeira, faixa com sheen e
modelagem, sombras das pretas sobre as brancas com borda mais
definida, cheek direita separada do fundo. É o "um pouco mais visível
e artística" pedido, na mesma direção da chave aprovada — não virou
outra cena nem briga com os sprites aprovados.

Medições próprias (ciclo 4 → ciclo 5): painel meio `#2A2119` →
`#2E241B`, painel topo `#282018` → `#2A2118` (topo segue mais escuro
que o meio: sombra percebível, serigrafia mantém contraste), faixa
`#6F3A18` → `#7C421F`, branca `#E6D2C1` → `#E3CFBC` (**não estourou**),
fundo esq. `#37261C` → `#443020` × dir. `#2D2018` → `#2F2117` (halo
assimétrico legível). Contra o mockup: o ciclo 5 é mais quente e com
mais contraste de estúdio que o Exemplo 1 (fundo cinza-frio, luz mais
uniforme) — desvio na direção do pedido do Gabriel, julgado como
acerto, não como infidelidade.

Ressalvas (P2, não bloqueiam): (a) a faixa é o elemento que mais
clareou/esquentou e é onde mora o risco de "passou do ponto" — o veio
segue legível, mas se o Gabriel estranhar, o botão único já indicado
pela Luzia (chave 52→48 W) resolve sem redesenho; (b) o remendo claro
no topo da cheek interna esquerda (pré-existente no ciclo 4) ficou um
passo mais presente e lê como retângulo de luz colado; (c) o painel
esquerdo clareou o bastante para a textura/gradiente aparecer — ainda
longe de lavar, mas é o teto: mais um passo nessa direção começaria a
competir com a serigrafia.

### Resumo do ciclo 5 (por tarefa)

| Frente | Veredito | Nota |
|---|---|---|
| Rodas pitch/mod em perspectiva (Otto) | **APROVADO** (condicionado à integração do Ciro: centro +1,3 px, ponto com shear, hit-test inclinado) | 9,0/10 |
| Iluminação mais visível/artística (Luzia) | **APROVADO** (ressalvas P2: faixa no limite do quente, remendo da cheek esquerda) | 8,0/10 |
| Knobs / MODE | fora de julgamento (aprovados pelo Gabriel) | — |
| Switches (Vera) | não julgados (em produção) | — |

### 3. Switches gangorra — preview ciclo 5 (Vera) — NÃO LIBERAR render final ainda, 7,0/10

Julgado por tarefa: `docs/3d-switches-ciclo5-preview.png` (escala de
design, zoom 3×, A/B novo × ciclo 4 × foto), relato Ciclo 5 da Vera,
`docs/referencia-medida.md` §2, checklist e fotos `image-487634de.png`
(MIXER instalado) e `image-924c8fdf.png` (perfil). Sem correção, sem push.

**O que já está certo (não mexer):** a peça deixou de ser palheta —
crista transversal deslocada (pico de luminância f1 @0,61, f0
@0,35–0,38; geometria @0,645/0,355, faixa §2.1: 0,62–0,68/0,32–0,38),
estados como mesma malha espelhada, **sem metal, placa, pino ou
moldura** — só a parte colorida, como no MIXER de `4876`. Tamanho
mantido (opaco 95×43 contra 96×42 do ciclo 4; destino 90×42/42×90
inalterado) e cores na família aprovada (azul pálido, laranja sem
neon, branco-creme quente, preto quente). No zoom 3× o formato
gangorra lê: ponta levantada, crista fora do centro, ponta
pressionada baixa — contra o ciclo 4 do A/B, é outra peça, a certa.

**Por que não libera o render final (P1 — samples não corrigem):**

1. **O vão virou sola uniforme.** No zoom 3× e no A/B, sob toda a
   peça corre uma faixa escura granulada de espessura quase constante,
   de ponta a ponta. Isso lê como base/moldura em sombra — justamente
   o que devia sumir — e apaga o sinal principal do §2.2.2/§9: vão
   **triangular só sob a ponta levantada** (máx. 12–18% de H junto à
   ponta, afinando a zero em X≈0,50–0,58), parede da câmera em cunha
   (25–32% de H no braço pressionado, ≤40% disso na ponta levantada)
   e só fio de contato (≤0,02 L) sob a pressionada. Hoje a sombra não
   denuncia ON/OFF: ela está nos dois lados, nos dois frames; quem
   denuncia é só a silhueta da crista. Interior do vão tem de ser
   sombra profunda rente ao painel, não cinza-marrom granulado (o
   grão some com samples; a distribuição uniforme, não).
2. **ΔL de face não aparece no topo.** As medianas da Vera (Δ33–47)
   incluem a parede; no zoom, subida, topo pressionado e descida do
   braço levantado leem quase a mesma cor (azul e laranja
   principalmente), com só um fio de highlight na crista. O §2.2.1/
   §8.2 pede cor **por face**: subida p/ a crista mais clara, descida
   levantada ΔL 25–35 abaixo do topo pressionado, mesma matiz — sem
   voltar ao bicolor por metade do ciclo 4. Sem isso, em escala de
   design e no pequeno 0,65× o estado depende de um calombo de 2–3 px.
   Junto: achatar o topo do braço pressionado (≤3° do painel em
   0,00–0,30 L, §2.1) — hoje ele afunda em concavidade de rede entre
   crista e ponta, e a peça lê mole; subida reta 16–20° e crista com
   raio 0,04–0,06 L, topo da ponta levantada ≈ topo pressionado.
3. **Preto e pequeno não dizem o estado isolados.** No 0,65× o preto
   f0/f1 é o mesmo borrão escuro; no vertical de design a sombra
   continua embaixo nos dois frames (luz fixa, correto) e compete com
   a leitura da ponta levantada. Reforço é na cunha do vão + faixa
   clara da crista (item 1–2), **não** clarear o preto (§9). Azul:
   manter B−R ≥25 também na face clara (pressionado medido
   `#799291`, B−R=24, puxando p/ verde-azulado contra o azul
   cinza-azulado pálido de `4876`) sem mudar o L.

**P2 (junto do render final, não bloqueiam o preview corrigido):**
cauda de alfa horizontal 5–7 px mais larga que o ciclo 4 — apertar a
janela elíptica p/ o envelope ±2 px do §2.1; vertical opaco 40 px de
largura está dentro de W=0,42–0,45 L, não voltar aos 45 da moldura.

**Veredito:** conceito e formato aprovados; **render final não
liberado** até um novo preview leve (basta azul + preto, h/v, escala
de design + 0,65× + zoom 3×) mostrar (a) vão triangular escuro só sob
a ponta levantada, sem sola; (b) ΔL de face visível no topo com
pressionado plano; (c) preto isolado dizendo ON/OFF no pequeno.
Cumpridos (a)–(c), libera o render final sem novo julgamento de
formato. Nota do preview: **7,0/10**.

---

## Ciclo 5 — Julgamento do preview do ícone do standalone (Luzia) — Heitor (fidelidade)

Preview julgado: `docs/icone-preview.png` — A plaqueta/nogueira,
B mini-instrumento, C garra Yaguareté; tamanhos reais 64/32/16 px em
fundo escuro e claro + 32/16 ampliados nearest-neighbor. Baseline:
hoje não há ícone, qualquer conceito já é ganho. Lidos
`docs/referencia-medida.md` (§5.5 madeira, §6 plaqueta, §8 cores) e
`docs/checklist-visual.md` (plaqueta "Mr. M" legível; serigrafia
creme nítida). Sem correção, sem push — só julgamento e recomendação.

**Critério de fidelidade aplicado:** o ícone não precisa reproduzir o
instrumento peça a peça (knobs/switches congelados não cabem em
32 px), mas tem de carregar, sem inventar sinal trocado, os três
sinais que são do Mr. M e de mais ninguém: nogueira quente + painel/
plaqueta pretos + serigrafia creme (§5.5/§6/§8), o nome "Mr. M" como
plaqueta (não logo "moog", §6) e a marca Yaguareté Audio como
fabricante de uma linha de plugins separados — ou seja, o conceito
precisa funcionar de novo no próximo sintetizador, não só neste.

### A — Plaqueta / nogueira — 7,5/10

- **Espírito do plugin: 9/10.** É o mais literal e o mais fiel: a
  plaqueta preta sobre a faixa de nogueira é uma peça real do
  instrumento (§6, ~2,1:1, texto branco-creme), e o ícone é
  basicamente ela em close. Quem conhece o plugin reconhece a
  plaqueta na hora; quem não conhece lê "equipamento vintage de
  madeira", que é o clima certo.
- **Marca: 6/10.** "YAGUARETÉ AUDIO" embaixo está presente, mas é
  texto de rodapé, não sinal: some já em 64 px e não vira sistema
  para os próximos plugins.
- **Legibilidade:** 64 px excelente; 32 px ampliado lê "Mr.M"
  inteiro, com o "r" e o ponto separados — aprovado. Em 16 px o nome
  vira borrão branco sobre preto sobre marrom: não lê, e é o pior
  dos três nesse tamanho, porque a plaqueta dentro do ícone
  (ícone-dentro-de-ícone) rouba área do nome e a madeira de fundo
  compete com ela. Fundo claro/escuro: bem nos dois.
- **Ressalvas de fidelidade (P2, não bloqueiam):** os 4 parafusinhos
  nos cantos da plaqueta não constam da referência (§6: parafusos
  escuros só na testeira/painel esquerdo/rodas; plaqueta do mockup
  com parafuso grande é erro a não copiar) — aqui são pequenos e
  escuros, leem como fixação plausível, mas se o conceito vencer,
  encolher/apagar. A madeira está mais clara e avermelhada que a
  faixa medida (`#6F381B`–`#7C421F`, §8.1) e o veio, embora
  horizontal e sem "catedral", está pronunciado para fundo de ícone;
  em 16 px vira textura suja. Escurecer um passo aproxima da faixa
  real e devolve contraste à plaqueta.

### B — Mini-instrumento — 7,0/10

- **Espírito do plugin: 7,5/10.** Painel preto + faixa de madeira +
  teclado empilhados ecoam as alturas projetadas da frontal
  (§5.1) e dizem "sintetizador de teclado" num relance — em 16 px é
  o único que ainda diz alguma coisa (as listras do teclado
  sobrevivem quando o nome já morreu). Mas é o mais genérico dos
  três: sem knobs, sem switches coloridos, sem rodas, o painel vazio
  com o nome poderia ser qualquer piano/synth; o que faz o Mr. M ser
  o Mr. M (painel povoado, código laranja/azul) ficou de fora, e o
  teclado de ~15 brancas não é o 44 teclas F–F (§5.4) — como
  abstração de ícone é aceitável, como fidelidade é o mais fraco.
- **Marca: 3/10.** Sem Yaguareté em lugar nenhum; não constrói
  fabricante nem sistema para a linha.
- **Legibilidade:** 32 px lê "Mr.M" bem (nome grande, creme sobre
  preto); 16 px o nome some, mas o teclado mantém a identidade de
  "instrumento" — melhor reconhecimento a 16, pior leitura do nome
  junto com A. Fundo claro: o teclado creme encosta no fundo claro
  e a base do ícone perde o contorno (no preview real-fundo-claro
  isso aparece); fundo escuro, ótimo.
- **Ressalva:** detalhe de tecla em 32/16 px vira aliasing — as
  pretas viram risquinhos irregulares no ampliado. É charme em
  64+ px e ruído abaixo disso.

### C — Garra Yaguareté — 8,5/10

- **Espírito do plugin: 7,5/10.** Painel preto com serigrafia creme
  e rodapé de nogueira são os materiais certos (§5.5/§8), mas a
  madeira vira faixa-token e não há teclado nem plaqueta: sozinho,
  diz menos "Minimoog refeito" que A e B. A garra é invenção de
  marca, não peça do instrumento — aceitável num ícone (ícone é
  marca, não render), desde que não finja ser detalhe do original.
- **Marca: 9,5/10.** É o único com sinal próprio: três cortes
  laranja — na família do laranja de modulação dos switches
  (`#D46524`, §8.2), sem neon — que dizem "yaguareté" sem desenhar
  onça cartoon nem cair em garra de energético/esporte. E é o único
  que escala como sistema: garra + nome do plugin + rodapé de
  madeira funciona igual no próximo sintetizador da linha, trocando
  só o nome. Isso vale muito para uma fabricante que nasceu agora.
- **Legibilidade: a melhor dos três.** Nome maior, creme sobre preto
  chapado: 64 e 32 px leem "Mr.M" com folga, "r" e ponto limpos;
  16 px também não lê o nome (nenhum dos três lê — em 16 px o ponto
  funde e as hastes viram bloco), mas o bloco branco sobre preto é
  o de maior contraste e a silhueta do tile escuro com rodapé marrom
  continua distinguível nos dois fundos. A garra em 32 px vira três
  risquinhos laranja legíveis como marca; em 16 px é um borrão
  quente no canto — não atrapalha o nome, só deixa de significar.
- **Ressalvas (P2):** "YAGUARETÉ AUDIO" no rodapé some abaixo de
  64 px (mesmo problema de A) — em tamanho pequeno ele é ruído
  ocupando a faixa de madeira; e a garra poderia ser um fio mais
  grossa/curta para sobreviver a 32 px como corte, não como risco.

### Recomendação

**Adotar o C (garra Yaguareté) como conceito**, com dois ajustes de
finalização (para a Luzia, na geração dos formatos — não correção
deste preview): (1) variantes por tamanho — em 32/16 px, tirar o
texto "YAGUARETÉ AUDIO" do rodapé e engrossar a garra, mantendo só
"Mr.M" + garra + madeira; o texto da marca fica nos tamanhos
grandes (≥64 px), onde lê. (2) Rodapé de madeira um passo mais
escuro, na faixa medida `#6F381B`–`#7C421F`, para casar com a faixa
do instrumento e não brigar com o preto do painel.

Justificativa curta: A é o mais fiel ao instrumento, mas é
ícone-dentro-de-ícone, perde em 16 px e não constrói marca; B é o
mais simpático e o melhor a 16 px como "teclado", mas é genérico e
sem fabricante. C perde um pouco de literalidade e ganha o que um
ícone de standalone precisa: nome legível no tamanho em que ele vai
viver (32 px na barra de tarefas/dock), materiais do instrumento
(preto + creme + nogueira + laranja da casa) e um sinal de
fabricante reutilizável na linha Yaguareté Audio. Se o Gabriel
preferir fidelidade literal acima de marca, o plano B é o A com a
madeira escurecida e sem parafusos na plaqueta — mas a recomendação
deste juiz é o C.

**Notas:** A 7,5/10 · B 7,0/10 · C 8,5/10. Nenhum conceito reprova;
16 px não lê "Mr. M" em nenhum — tratar como limite do tamanho
(silhueta/contraste), não como defeito de desenho, e resolver com a
variante simplificada acima.

---

## Ciclo 5b — re-julgamento rápido dos switches gangorra (Vera, 27/12/2026)

Re-preview `docs/3d-switches-ciclo5-preview2.png` (azul/preto/branco,
h/v, design + 0,65× + zoom 3× + A/B f0/f1/f0/f1 com overlay), §5b da
Vera, meus três P1 do preview ciclo 5, `referencia-medida.md` §2 e
foto `image-487634de.png` (MIXER instalado). Sem correção, sem push.

### Veredito: LIBERADO o render final — nota 8,5/10 (era 7,0)

Os três critérios que travaram o preview anterior foram cumpridos:

1. **Vão sem sola — FECHOU.** Em escala de design a cunha escura
   aparece só sob a ponta levantada e troca de lado com o frame
   (azul/preto h f0 × f1; no vertical, banda escura na ponta
   levantada); sob a pressionada, só fio de contato. Medição da Vera
   confirma a distribuição: alfa abaixo do corpo mediana 89–99 sob a
   levantada × 0–4 sob a pressionada, interior liso RGB ~16/12/8.
   A faixa inferior que resta no zoom 3× é a parede da câmera com a
   matiz da peça (azul B−R=28 na parede), não base/moldura — como na
   parede frontal dos azuis do MIXER em `4876`. O grão residual dessa
   parede no zoom é o que os ~512 samples do render final tratam.
2. **ΔL de face + topo plano — FECHOU.** No zoom, subida/crista/
   descida leem por face nos três: crista deslocada visível
   (pico de luminância f1 0,638–0,649, f0 0,340 — faixa §2.1
   0,62–0,68/0,32–0,38), topo pressionado plano sem a concavidade de
   rede, ΔL de face azul 34/38, branco 30/34, preto 23/26 e ΔL de
   terços ≥21 nos oito estados. Sem voltar ao bicolor por metade.
3. **Preto e pequeno isolados — FECHOU.** Preto diz o estado pela
   crista clara + cunha preta sob a levantada, inclusive no 0,65×
   (ΔL terços −22/+26 h, −25/+28 v), sem clarear a cor além do alvo
   `#38322B`. Azul com B−R=42 na face clara (≥25 pedido), azul
   cinza-azulado pálido da foto, sem puxar p/ verde. Vertical sem
   salto: A/B na mesma posição e overlay f0+f1 com centros alinhados
   (opaco h 94×43 centro idêntico; v 39×96/98, centro ±1 px; alfa
   98×46 dentro do envelope) — o defeito do `sensor_fit` sumiu e a
   largura vertical de 39–40 px é a peça sem moldura, aceita.

**Condições do render final (não são novo julgamento de formato):**
(a) laranja não entrou no re-preview — renderizar com os mesmos
parâmetros e conferir ΔL/cunha/crista dele na folha A/B final;
(b) ~512 samples só nos rockers p/ o grão da parede em sombra;
(c) integração do Ciro segue devendo `invertRaised = true` em
OSC.3 CONTROL e POWER, senão a peça nova nasce com ON trocado
nesses dois. Ressalva menor: preto h f0 é o estado mais justo
(ΔL −21/23) — acima do piso, sem folga; se o final regredir nele,
reforço é cunha/crista, não cor.

---

## CICLO 5 — Rodada final integrada (painel montado) — Heitor

Julgado o painel montado, não as peças isoladas: `painel-v0.7.2-3d.png`
(1280×860), `-pequeno` (832×559), `-switches` (padrão × booleanos
invertidos), `-output`, `-rodas`, `-knobs`, `-plaqueta`,
`docs/3d-ciclo5-ab.png` (ciclo 4 aprovado × ciclo 5), contra
`docs/checklist-visual.md`, `docs/referencia-medida.md` (§1–§4, §6,
§8–§11), mockup Exemplo 1 (só clima de luz/fundo) e o critério das
fotos do Gabriel compilado na folha medida. Sem correção, sem push.

### 1. Switches gangorra — leitura ON/OFF montada: 7,5/10

- **Forma certa, leitura no limite.** Montados, os horizontais
  (azul do MIXER/OUTPUT, laranja de MODIFIERS) leem como alavanca
  ondulada com crista deslocada e parede em cunha — não são mais a
  palheta do ciclo 4 (A/B confirma) e não há metal/placa/pino.
  GLIDE/DECAY brancos são os que melhor dizem o estado: na folha
  padrão × flip a crista troca de lado sem ambiguidade, e no close
  das rodas a ponta levantada + vão escuro aparecem.
- **Onde perde:** na escala do painel (44 px) a cunha de sombra sob
  a ponta levantada, que no sprite isolado fechou o critério
  (8,5/10 no re-julgamento), quase some contra o painel escuro —
  o estado lê mais pela silhueta/crista que pela sombra. Na folha
  de switches, a inversão dos horizontais do painel principal é
  sutil a ponto de exigir comparação lado a lado; isolado, um azul
  do MIXER no tamanho pequeno vira retângulo azul e o POWER preto
  vira retângulo escuro — o checklist pede "sombra que denuncia
  ON/OFF num relance e no tamanho pequeno" e isso, montado, está
  cumprido só parcialmente. Não é regressão do sprite: é a peça
  aprovada na escala real, com o preto sendo o caso mais justo,
  como já registrado.
- **Verticais corretos:** OSC.3 CONTROL laranja e POWER preto com
  `invertRaised = true` integrados (conferido no código, linhas
  804–806) — ON com a inferior levantada, crista trocando de lado
  no flip, LED do POWER apagando junto. WHITE/PINK idem. Cores e
  tamanho aprovados mantidos: azul pálido acinzentado sem saturar,
  laranja sem neon, branco-creme quente, preto sem clarear.

### 2. Rodas na cavidade: 9,0/10

Assentadas e paralelas às bordas da fenda ao longo de todo o curso,
vãos escuros simétricos dos dois lados, extremidades afundando no
escuro sem corte quadrado, estrias horizontais rasas legíveis no
close e virando textura no pequeno — perspectiva aprovada no ciclo 5
sobreviveu à integração. Ponto de referência do PITCH centrado e
legível; o do MOD. está muito claro e quase some no close (ressalva
menor, P2 — o alvo é `#2A241D` sobre a crista). Face creme opaca,
sem a engrenagem amarela do mockup. GLIDE/DECAY e jacks acima
fecham o painel esquerdo sem invadir as teclas.

### 3. Luz cinematográfica: 8,5/10

O clima do Exemplo 1 está lá sem copiar os erros dele: key quente
acima-esquerda percebível, vinheta, poça de luz no fundo, sheen na
faixa de madeira, sombras curtas e macias para baixo-direita sob os
knobs, pretas com especular no topo e brancas creme sem estourar.
Serigrafia correta e nítida nos dois tamanhos julgados, sem lavar
nem esconder controle — o painel lê melhor que o mockup, que tem
texto gibberish. Ressalvas conhecidas seguem P2: faixa de madeira
no limite do quente e painel um fio chapado/marrom no meio; nenhum
dos dois quebra a leitura. É luz intencional, não fundo chapado.

### 4. Knob REVERB na seção OUTPUT: 9,0/10

Entrou como cidadão da seção: mesmo knob contínuo congelado do
VOLUME (saia facetada, tampa de alumínio, linha branca legível),
mesma escala 0–10, alinhado à coluna do VOLUME e espelhado com o
PHONES à direita, serigrafia "REVERB" no mesmo corpo dos demais
rótulos. No A/B ele ocupa o lugar do segundo VOLUME do ciclo 4 sem
apertar a seção nem deslocar MAIN OUTPUT/A-440/POWER. Nada nele
denuncia peça enxertada — que é o elogio certo para uma adição fora
do original.

### 5. Congelados intactos: knobs e MODE — 9,5/10

A/B ciclo 4 × ciclo 5 mostra os três tipos de knob idênticos:
seletor chicken-head com braço branco descendo o bico, FREQUENCY
com disco de alumínio dominante (OSCILLATOR-1 sem FREQUENCY, como
manda a referência), contínuo facetado com linha em sulco legível
a 1280×860 e não só no close. MODE plano, MONO aceso laranja ×
POLY/UNISON apagados, sem relevo de rocker, trocando o aceso no
flip (UNISON) sem mudar de forma. Plaqueta "Mr. M / Versão: 0.7.2"
legível no tamanho padrão e no pequeno, sombra curta sobre a faixa;
os parafusinhos de canto seguem como ressalva menor já registrada,
não bloqueiam.

### Nota final e veredito

**8,5/10 — APROVADO na rodada final integrada do ciclo 5.**

O painel montado é coerente: gangorras no formato das fotos, rodas
assentadas na cavidade, luz quente de estúdio anos 70 sem lavar a
serigrafia, REVERB integrado ao OUTPUT e os congelados (knobs/MODE)
intactos. A única ressalva de peso é a leitura ON/OFF dos switches
horizontais e do POWER no tamanho pequeno, que montados dependem da
crista/silhueta mais que da sombra — aceitável para fechar o ciclo
porque a peça isolada já provou o estado e tamanho/cores estão
congelados por decisão do Gabriel; se um dia ele quiser mais
leitura no pequeno, o botão é reforçar cunha/crista, nunca clarear
cor nem aumentar a peça. P2 menores: ponto do MOD. claro demais,
faixa de madeira no limite do quente. Nada aqui pede novo ciclo
antes de o Gabriel ver e decidir.

---

## Ciclo 5 — Switches, preview3 montado (Vera) — Heitor, julgamento rápido

Julgado: `docs/3d-switches-ciclo5-preview3.png` (azul MIXER, laranja
FILTER MODULATION e preto POWER vertical montados sobre recorte do
painel: antes × depois f0/f1, 0,65× e zoom 3× f1; 128 samples, assets
não sobrescritos) contra `docs/checklist-visual.md` (gangorra: só a
parte colorida, crista deslocada, sombra denunciando ON/OFF num
relance e no tamanho pequeno, tamanho/cores aprovados mantidos).
Sem correção, sem push.

### Veredito: LIBERAR o render final — nota 8,5/10

A ressalva que sobrou da rodada integrada (7,5/10 montado: a cunha
sumia contra o painel escuro e o estado lia só pela crista) fechou:

1. **Cunha/sombra montada — FECHOU.** No antes a cunha era zero no
   montado (L34 nos três terços = painel); no depois ela aparece sob
   a ponta levantada, reforçada baixo-direita como nos knobs, e troca
   de lado com o frame (terços levantado/centro/pressionado
   L13,5/14/22 em f0 e 23,7/14,1/13,5 em f1; ΔL cunha × painel ~20,
   × pressionada ~9), com só fio de contato sob a pressionada — sem
   sola uniforme. No zoom 3× azul e laranja a cunha triangular sob a
   ponta direita levantada (f1) é inequívoca; em escala de design e
   no 0,65× o lado da sombra + crista deslocada dizem o estado sem
   precisar do par ao lado (flip de um switch: 18,7% dos pixels
   >20 níveis no azul design, 19,3% no 0,65×; laranja 21,2%/21,9%).
   É a sombra denunciando ON/OFF que o checklist pede.
2. **Azul — FECHOU, no teto do claro.** Face pressionada
   134/160/162 (B−R=28) contra 123/153/157 do antes e alvo
   `#8FA9B1`/ciclo4 `#94A9A9`: clareou um passo na direção da
   família foto/ciclo4, sem saturar nem virar o azul de IA do
   mockup, e o ΔL face pressionada × descida (~30) se manteve.
   Montado lê azul pálido acinzentado; não clarear mais no final
   (G=B−2 já puxa um fio p/ ciano no zoom — em escala de design
   não incomoda, mas é o limite).
3. **Preto POWER — FECHOU.** Escureceu e perdeu o bicolor cinza-médio
   do antes: pressionada ~50/43/37, levantada/descida 22–31, sem
   fio de metal. O estado lê pela posição do bloco preto (f0
   superior × f1 inferior levantada/ON) também no 0,65× (flip
   14,6%/13,7%), e a borda contra a madeira define a peça onde ela
   funde com o painel à esquerda — preto de verdade, não cinza
   disfarçado. Ressalva menor (P2, conferir no A/B final montado,
   não bloqueia): em f1 a ponta inferior cobre parte do "ON" da
   serigrafia; o rótulo segue legível, mas se no final ele sumir, é
   posição/integração, não a peça.

**Envelope íntegro:** corpo inalterado, opaco 96×43 (+2 px da ponta
da sombra sobre os 94×43 anteriores) dentro da célula destino 90×42,
bounds/hit intactos — a cunha nova não pede reintegração de layout.
O grão da parede/cunha no zoom é dos 128 samples do preview; o
render final (~512 samples nos rockers, como já condicionado)
resolve sem redesenho.

**Condições do render final (conferência, não novo julgamento):**
(a) A/B final montado incluindo o branco-creme (GLIDE/DECAY), que
não entrou no preview3, com a mesma cunha; (b) azul sem clarear
além do preview3; (c) "ON" do POWER legível em f1 no montado.
Cumpridas, fecha a frente dos switches do ciclo 5.

---

## Ciclo 5 — Confirmação final, painel montado (Heitor)

Julgado: `painel-v0.7.2-3d*.png` (padrão, pequeno, grande e recortes
switches/rodas/output/plaqueta/knobs, 27/12 22h06), `docs/3d-ciclo5-ab.png`
(ciclo 4 aprovado × ciclo 5 novo, com detalhes OUTPUT + RODAS) contra
`docs/checklist-visual.md` e as três condições que deixei no preview3.
Sem correção, sem push.

### Conferência das condições do preview3

(a) **Branco-creme GLIDE/DECAY no A/B final montado — CUMPRIDA.**
Os dois brancos entraram com a mesma gangorra/cunha dos demais: no
recorte de switches (padrão × flip) a crista desloca e a sombra sob a
ponta levantada troca de lado, e no A/B eles leem como peça 3D
assentada, não como retângulo chapado do ciclo 4. Ressalva P2 já
conhecida: o "ON" do GLIDE fica parcialmente coberto pela peça (idem
o "ON" do MAIN OUTPUT no recorte OUTPUT) — rótulo ainda inferível
pelo par DECAY/A-440, não bloqueia; é posição/serigrafia, não a peça.

(b) **Azul sem clarear além do preview3 — CUMPRIDA.** Montado, o azul
do MIXER/OUTPUT segue pálido acinzentado, no teto do claro que
apontei, sem virar azul saturado/ciano de mockup. A cunha sob a ponta
levantada aparece no montado (visível no A-440 e nos azuis do MIXER
em padrão × flip) e o estado lê pela sombra + crista também no
tamanho pequeno, sem precisar do par ao lado.

(c) **"ON" do POWER legível em f1 no montado — CUMPRIDA.** No recorte
OUTPUT e no flip, o preto vertical escuro (sem o bicolor cinza do
antes) deixa o "ON" abaixo totalmente legível nos dois estados; o
estado lê pela posição do bloco + LED vermelho aceso/apagado.

### Checklist integrado

- **Knobs congelados intactos:** contínuo facetado, seletor
  chicken-head com braço branco e FREQUENCY com disco dominante
  idênticos ao ciclo 4 no A/B; linha branca legível no tamanho
  padrão (VOLUME/REVERB no recorte OUTPUT), não só no close.
- **MODE congelado:** MONO aceso × POLY/UNISON apagados, plano, sem
  relevo de rocker; no flip o aceso troca para UNISON sem mudar forma.
- **Rodas:** pitch/mod assentadas e paralelas às bordas da fenda,
  estrias horizontais, ponto do PITCH legível; ponto do MOD. segue
  claro demais (P2 já registrado, não bloqueia).
- **Luz:** key quente acima-esquerda percebível, vinheta e sheen na
  madeira, sombras curtas sem lavar a serigrafia — atmosfera de
  estúdio anos 70 mantida no montado e no pequeno.
- **Serigrafia/plaqueta:** nítida e correta nos tamanhos julgados;
  plaqueta "Mr. M / Versão: 0.7.2" legível no padrão e no pequeno.
- **REVERB no OUTPUT:** integrado como cidadão da seção (mesmo knob
  congelado, escala 0–10, alinhado ao VOLUME), sem apertar a seção.
- **A/B entregue:** ciclo 4 × ciclo 5 lado a lado com detalhes.

### Nota final e veredito

**8,5/10 — APROVADO / CONFIRMADO. Ciclo 5 fechado pelo Heitor.**

O render final cumpriu as três condições do preview3 e o painel
montado é coerente: gangorras com sombra denunciando ON/OFF também
no pequeno, rodas assentadas, luz intencional sem esconder
controles, REVERB integrado e congelados (knobs/MODE) intactos.
Ressalvas restantes são todas P2 e não pedem novo ciclo antes de o
Gabriel ver: "ON" parcialmente coberto no GLIDE e no MAIN OUTPUT,
ponto do MOD. claro demais, faixa de madeira no limite do quente.
Se um dia houver retoque, é serigrafia/ponto — nunca clarear cor,
aumentar peça ou tocar nos congelados.
